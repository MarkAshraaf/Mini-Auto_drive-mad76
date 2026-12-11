#!/usr/bin/env python3
from __future__ import annotations

import argparse
import bisect
import math
import time
from dataclasses import dataclass
from pathlib import Path
from typing import Any, List, Optional, Sequence, Tuple
import numpy as np
import yaml

# ============================================================================
# Helper Functions
# ============================================================================

def yaw_to_quat_wxyz(yaw: float) -> Tuple[float, float, float, float]:
	"""Converts a yaw angle to a quaternion in wxyz format.
	
	Args:
		yaw: Rotation angle in radians around the z-axis
	
	Returns:
		Quaternion as (w, x, y, z) where w is the scalar part
	"""
	half = 0.5 * yaw
	return math.cos(half), 0.0, 0.0, math.sin(half)


def _remove_duplicate_endpoint(points: Sequence[Tuple[float, float]]) -> List[Tuple[float, float]]:
	"""Removes the last point if it coincides with the first point (for closed loops)."""
	if len(points) > 1:
		first_x, first_y = points[0]
		last_x, last_y = points[-1]
		if math.isclose(first_x, last_x, rel_tol=0.0, abs_tol=1e-9) and math.isclose(first_y, last_y, rel_tol=0.0, abs_tol=1e-9):
			return list(points[:-1])
	return list(points)


def load_centerline_waypoints(yaml_path: str | Path) -> List[Tuple[float, float]]:
	"""Loads centerline waypoints from a YAML file.
	
	If the YAML contains 'sopt1' and 'sopt2' parameters, use them directly.
		Otherwise, compute the centerline as the midpoint between left and right boundaries.
	"""
	path = Path(yaml_path).expanduser()
	with path.open("r", encoding="utf-8") as handle:
		data = yaml.safe_load(handle)

	params = data["/mad/track"]["ros__parameters"]
	if "sopt1" in params and "sopt2" in params:
		# Use explicit centerline if available
		points = list(zip(params["sopt1"], params["sopt2"]))
	else:
		# Compute centerline as midpoint between track boundaries
		left = list(zip(params["sl1"], params["sl2"]))
		right = list(zip(params["sr1"], params["sr2"]))
		points = [((lx + rx) * 0.5, (ly + ry) * 0.5) for (lx, ly), (rx, ry) in zip(left, right)]
	return _remove_duplicate_endpoint(points)


def _solve_linear_system(matrix: List[List[float]], rhs: List[float]) -> List[float]:
	"""Solves a linear system Ax=b using Gaussian elimination with partial pivoting.
	
	Args:
		matrix: NxN coefficient matrix
		rhs: N-element right-hand side vector
	
	Returns:
		Solution vector x
	"""
	size = len(matrix)
	# Create augmented matrix [A | b]
	augmented = [row[:] + [rhs[index]] for index, row in enumerate(matrix)]

	# Gaussian elimination with partial pivoting
	for pivot_index in range(size):
		# Find pivot with largest absolute value for numerical stability
		best_row = max(range(pivot_index, size), key=lambda row: abs(augmented[row][pivot_index]))
		if abs(augmented[best_row][pivot_index]) < 1e-14:
			raise ValueError("Singular spline system")
		# Swap rows to move pivot to current position
		if best_row != pivot_index:
			augmented[pivot_index], augmented[best_row] = augmented[best_row], augmented[pivot_index]

		# Normalize pivot row
		pivot = augmented[pivot_index][pivot_index]
		for col in range(pivot_index, size + 1):
			augmented[pivot_index][col] /= pivot

		# Eliminate column entries below and above pivot
		for row in range(size):
			if row == pivot_index:
				continue
			factor = augmented[row][pivot_index]
			if factor == 0.0:
				continue
			for col in range(pivot_index, size + 1):
				augmented[row][col] -= factor * augmented[pivot_index][col]

	# Extract solution from final augmented matrix
	return [augmented[row][size] for row in range(size)]


# ============================================================================
# Data Classes
# ============================================================================

@dataclass(frozen=True)
class PathSample:
	"""Represents a point sampled from the reference path.
	
	Attributes:
		s: Arc length along the path
		x, y: Position coordinates
		dx, dy: First derivatives (position with respect to arc length)
		ddx, ddy: Second derivatives (curvature terms)
		yaw: Heading angle
		curvature: Path curvature
		tx, ty: Tangent vector components
		nx, ny: Normal vector components
	"""
	s: float
	x: float
	y: float
	dx: float
	dy: float
	ddx: float
	ddy: float
	yaw: float
	curvature: float
	tx: float
	ty: float
	nx: float
	ny: float


@dataclass(frozen=True)
class ReferencePoint:
	"""Represents a reference point for the MPC controller.
	
	Attributes:
		s: Arc length
		x, y: Position coordinates
		tx, ty: Tangent vector components
		yaw: Heading angle
		curvature: Path curvature at this point
		v_ref: Reference velocity for this point
	"""
	s: float
	x: float
	y: float
	tx: float
	ty: float
	yaw: float
	curvature: float
	v_ref: float


@dataclass
class PeriodicCubicSpline2D:
	"""A CasADi-backed path representation for a closed-loop track."""
	total_length: float
	s_nodes: np.ndarray
	x_fun: Any
	y_fun: Any
	tx_fun: Any
	ty_fun: Any
	yaw_fun: Any

	def _call_fun(self, fun: Any, arc_s: float) -> float:
		import casadi as ca
		return float(fun(ca.DM([arc_s]))[0])

	def evaluate(self, arc_s: float) -> PathSample:
		"""Evaluates the path at a given arc length using CasADi interpolants."""
		wrapped = arc_s % self.total_length
		if math.isclose(wrapped, self.total_length, rel_tol=0.0, abs_tol=1e-12):
			wrapped = 0.0

		x = self._call_fun(self.x_fun, wrapped)
		y = self._call_fun(self.y_fun, wrapped)
		tx = self._call_fun(self.tx_fun, wrapped)
		ty = self._call_fun(self.ty_fun, wrapped)
		yaw = self._call_fun(self.yaw_fun, wrapped)

		speed = math.hypot(tx, ty)
		if speed < 1e-12:
			tx = 1.0
			ty = 0.0
			speed = 1.0

		nx = -ty
		ny = tx
		return PathSample(wrapped, x, y, tx, ty, 0.0, 0.0, yaw, 0.0, tx, ty, nx, ny)

	def _distance_squared(self, arc_s: float, x: float, y: float) -> float:
		sample = self.evaluate(arc_s)
		return (sample.x - x) ** 2 + (sample.y - y) ** 2

	def _minimize_distance_on_interval(
		self,
		left: float,
		right: float,
		x: float,
		y: float,
		tolerance: float,
		max_iterations: int = 80,
	) -> Tuple[float, float]:
		"""Minimizes squared distance to the path on a bounded interval."""
		phi = (math.sqrt(5.0) - 1.0) * 0.5
		a = min(left, right)
		b = max(left, right)
		c = b - phi * (b - a)
		d = a + phi * (b - a)
		fc = self._distance_squared(c, x, y)
		fd = self._distance_squared(d, x, y)

		for _ in range(max_iterations):
			if abs(b - a) <= tolerance:
				break
			if fc <= fd:
				b = d
				d = c
				fd = fc
				c = b - phi * (b - a)
				fc = self._distance_squared(c, x, y)
			else:
				a = c
				c = d
				fc = fd
				d = a + phi * (b - a)
				fd = self._distance_squared(d, x, y)

		midpoint = 0.5 * (a + b)
		midpoint_distance = self._distance_squared(midpoint, x, y)
		candidates = [
			(a, self._distance_squared(a, x, y)),
			(b, self._distance_squared(b, x, y)),
			(c, fc),
			(d, fd),
			(midpoint, midpoint_distance),
		]
		return min(candidates, key=lambda item: item[1])

	def project(self, x: float, y: float, guess_s: Optional[float] = None, samples: int = 1500) -> float:
		"""Projects a point onto the path by minimizing squared Euclidean distance."""
		sample_count = max(256, samples)
		step = self.total_length / sample_count
		distances: List[float] = []
		best_index = 0
		best_distance = float("inf")

		for index in range(sample_count):
			arc_s = step * index
			distance = self._distance_squared(arc_s, x, y)
			distances.append(distance)
			if distance < best_distance:
				best_distance = distance
				best_index = index

		candidate_centers: List[float] = []
		for index, distance in enumerate(distances):
			prev_distance = distances[index - 1]
			next_distance = distances[(index + 1) % sample_count]
			if distance <= prev_distance and distance <= next_distance:
				candidate_centers.append(step * index)

		if not candidate_centers:
			candidate_centers.append(step * best_index)

		if guess_s is not None:
			wrapped_guess = guess_s % self.total_length
			candidate_centers.append(wrapped_guess)

		tolerance = max(1e-8, self.total_length * 1e-9)
		best_s = step * best_index

		for center in candidate_centers:
			candidate_s, candidate_distance = self._minimize_distance_on_interval(
				center - step,
				center + step,
				x,
				y,
				tolerance,
			)
			if candidate_distance < best_distance:
				best_distance = candidate_distance
				best_s = candidate_s

		return best_s % self.total_length


# ============================================================================
# Spline Construction
# ============================================================================

def build_periodic_cubic_spline(points: Sequence[Tuple[float, float]]) -> PeriodicCubicSpline2D:
	"""Builds a CasADi-backed periodic path from a sequence of 2D waypoints."""
	import casadi as ca

	cleaned = _remove_duplicate_endpoint(points)
	if len(cleaned) < 4:
		raise ValueError("Need at least four unique centerline waypoints to build a periodic spline")

	# Build a simple closed-loop polyline and sample it for CasADi interpolation
	xs = [point[0] for point in cleaned]
	ys = [point[1] for point in cleaned]
	coords = np.array(cleaned, dtype=float)
	path_length = 0.0
	segment_lengths: List[float] = []
	for index in range(len(coords)):
		x0, y0 = coords[index]
		x1, y1 = coords[(index + 1) % len(coords)]
		segment = math.hypot(x1 - x0, y1 - y0)
		if segment < 1e-9:
			raise ValueError("Consecutive spline waypoints must not coincide")
		segment_lengths.append(segment)
		path_length += segment

	s_nodes = np.linspace(0.0, path_length, len(coords), endpoint=False)
	s_nodes = np.append(s_nodes, path_length)

	x_vals = np.array(xs + [xs[0]], dtype=float)
	y_vals = np.array(ys + [ys[0]], dtype=float)
	# Tangent and heading are approximated from consecutive samples
	tx_vals = np.zeros_like(x_vals)
	ty_vals = np.zeros_like(y_vals)
	yaw_vals = np.zeros_like(x_vals)
	for idx in range(len(x_vals) - 1):
		dx = x_vals[idx + 1] - x_vals[idx]
		dy = y_vals[idx + 1] - y_vals[idx]
		speed = math.hypot(dx, dy)
		if speed > 1e-12:
			tx_vals[idx] = dx / speed
			ty_vals[idx] = dy / speed
			yaw_vals[idx] = math.atan2(dy, dx)
	# Close the loop
	tx_vals[-1] = tx_vals[0]
	ty_vals[-1] = ty_vals[0]
	yaw_vals[-1] = yaw_vals[0]

	x_fun = ca.interpolant("x_ref", "bspline", [s_nodes], x_vals)
	y_fun = ca.interpolant("y_ref", "bspline", [s_nodes], y_vals)
	tx_fun = ca.interpolant("tx_ref", "bspline", [s_nodes], tx_vals)
	ty_fun = ca.interpolant("ty_ref", "bspline", [s_nodes], ty_vals)
	yaw_fun = ca.interpolant("yaw_ref", "bspline", [s_nodes], yaw_vals)

	return PeriodicCubicSpline2D(path_length, s_nodes, x_fun, y_fun, tx_fun, ty_fun, yaw_fun)


@dataclass
class MPCConfig:
	"""Configuration parameters for the Contouring MPC controller.
	
	Attributes:
		horizon: Prediction horizon (number of steps)
		dt: Timestep duration [seconds]
		l: Vehicle wheelbase [meters]
		ku: Longitudinal gain
		T: Time constant
		unmax: Maximum motor signal
		deltanmax: Maximum steering signal
		deltamax: Maximum steering angle [radians]
		curvature_scale: Factor for curvature-based speed reduction
		q_lag: Cost weight for lag error (along-track)
		q_cte: Cost weight for cross-track error (lateral)
		q_yaw: Cost weight for heading error
		q_speed: Cost weight for speed tracking
		q_lag_terminal: Terminal cost weight for lag error
		q_cte_terminal: Terminal cost weight for cross-track error
		q_yaw_terminal: Terminal cost weight for heading error
	"""
	horizon: int = 40
	dt: float = 0.025
	l: float = 0.0325
	ku: float = 3.4
	T: float = 0.1
	unmax: float = 0.2
	deltanmax: float = 0.92
	deltamax: float = math.radians(22.0)
	curvature_scale: float = 4.0
	q_lag: float = 1.0
	q_cte: float = 1.0
	q_yaw: float = 1.0
	q_speed: float = 1.0
	q_lag_terminal: float = 1.0
	q_cte_terminal: float = 1.0
	q_yaw_terminal: float = 1.0
	q_speed_terminal: float = 1.0


# ============================================================================
# MPC Controller
# ============================================================================

class ContouringMPC:
	"""Model Predictive Controller for path contouring using Acados.
	
	This controller tracks a reference path by minimizing:
	- Lag error (distance along the path direction)
	- Contour error (distance perpendicular to path)
	- Heading error
	- Speed tracking error
	- Steering effort
	"""

	def __init__(self, path: PeriodicCubicSpline2D, config: MPCConfig):
		"""Initializes the MPC controller.
		
		Args:
			path: Periodic cubic spline representing the reference track
			config: Configuration parameters
		"""
		self.path = path
		self.config = config
		self.solver = self._build_solver()
		self.last_progress = 0.0  # Arc length of the last projected position

	def _build_solver(self) -> Any:
		"""Builds the Acados optimal control problem and solver.
		
		Defines the kinematic model, cost function, and constraints.
		"""
		try:
			import casadi as ca
			from acados_template import AcadosModel, AcadosOcp, AcadosOcpSolver
		except Exception as exc:  # pragma: no cover - depends on user environment
			raise RuntimeError("Acados/CasADi are required to build the MPC controller") from exc

		# Define symbolic variables
		model = AcadosModel()
		x = ca.SX.sym("x", 5)  # [v, s1, s2, psi, progress]
		u = ca.SX.sym("u", 3)  # [un, deltan, cxdot]
		params = ca.SX.sym("params", 1)  # [s_ref]
		xdot = ca.SX.sym("xdot", 5)  # State derivatives

		# Extract state variables
		v = x[0]
		s1 = x[1]
		s2 = x[2]
		psi = x[3]
		cx = x[4]
		# Extract control inputs
		un = u[0]
		deltan = u[1]
		cxdot = u[2]

		# Build CasADi interpolation functions for the reference path
		sample_count = 400
		s_nodes = np.linspace(0.0, self.path.total_length, sample_count, endpoint=False)
		path_samples = [self.path.evaluate(float(s)) for s in s_nodes]
		x_vals = np.array([sample.x for sample in path_samples], dtype=float)
		y_vals = np.array([sample.y for sample in path_samples], dtype=float)
		tx_vals = np.array([sample.tx for sample in path_samples], dtype=float)
		ty_vals = np.array([sample.ty for sample in path_samples], dtype=float)
		yaw_vals = np.array([sample.yaw for sample in path_samples], dtype=float)
		x_ref_fun = ca.interpolant("x_ref", "bspline", [s_nodes], x_vals)
		y_ref_fun = ca.interpolant("y_ref", "bspline", [s_nodes], y_vals)
		tx_ref_fun = ca.interpolant("tx_ref", "bspline", [s_nodes], tx_vals)
		ty_ref_fun = ca.interpolant("ty_ref", "bspline", [s_nodes], ty_vals)
		yaw_ref_fun = ca.interpolant("yaw_ref", "bspline", [s_nodes], yaw_vals)

		# Extract reference parameters (path arc length)
		cx_wrapped = ca.fmod(cx, self.path.total_length)
		s1_ref = x_ref_fun(cx_wrapped)
		s2_ref = y_ref_fun(cx_wrapped)
		t1 = tx_ref_fun(cx_wrapped)
		t2 = ty_ref_fun(cx_wrapped)
		psi_ref = yaw_ref_fun(cx_wrapped)
		
		# Compute error terms
		e1 = s1 - s1_ref
		e2 = s2 - s2_ref
		# Project error onto tangent direction (along-track/lag error)
		lag_error = t1 * e1 + t2 * e2
		# Project error onto normal direction (cross-track error)
		contour_error = -t2 * e1 + t1 * e2
		# Heading error (sine for small angle approximation)
		psidiff = psi - psi_ref
		yaw_error = ca.atan2(ca.sin(psidiff), ca.cos(psidiff)) # wrap to [-pi, pi]
		# Speed error
		speed_error = ca.fmax(1.0 - cxdot, 0.0)

		# Set up the model
		model.name = "reeds_shepp_contouring_mpc"
		model.x = x
		model.u = u
		model.p = params
		model.xdot = xdot
		# Bicycle kinematic model
		model.f_expl_expr = ca.vertcat(
			(-v + self.config.ku * un) / self.config.T,  # dv/dt
			un * ca.cos(psi),  # ds1/dt
			un * ca.sin(psi),  # ds2/dt
			un / self.config.l * ca.tan(deltan * self.config.deltamax / self.config.deltanmax),  # dpsi/dt
			cxdot
		)
		model.f_impl_expr = xdot - model.f_expl_expr
		# Define output functions (what we're optimizing over)
		model.cost_y_expr = ca.vertcat(
			lag_error,
			contour_error,
			yaw_error,
			speed_error
		)
		# Terminal cost (only trajectory errors, no control costs)
		model.cost_y_expr_e = ca.vertcat(
			lag_error,
			contour_error,
			yaw_error
		)

		# Set up optimal control problem
		ocp = AcadosOcp()
		ocp.model = model
		ocp.dims.N = self.config.horizon
		ocp.solver_options.tf = self.config.horizon * self.config.dt
		ocp.solver_options.integrator_type = "ERK"  # Explicit Runge-Kutta
		ocp.solver_options.nlp_solver_type = "SQP_RTI"  # Real-time iteration
		ocp.solver_options.qp_solver = "PARTIAL_CONDENSING_HPIPM"
		ocp.solver_options.hessian_approx = "GAUSS_NEWTON"

		# Set up cost function (nonlinear least squares)
		ocp.cost.cost_type = "NONLINEAR_LS"
		ocp.cost.cost_type_e = "NONLINEAR_LS"
		# Stage cost weight matrix (diagonal)
		ocp.cost.W = [
			[self.config.q_lag, 0.0, 0.0, 0.0],
			[0.0, self.config.q_cte, 0.0, 0.0],
			[0.0, 0.0, self.config.q_yaw, 0.0],
			[0.0, 0.0, 0.0, self.config.q_speed],			
		]
		# Terminal cost weight matrix
		ocp.cost.W_e = [
			[self.config.q_lag, 0.0, 0.0],
			[0.0, self.config.q_cte, 0.0],
			[0.0, 0.0, self.config.q_yaw],			
		]
		ocp.cost.yref = [0.0, 0.0, 0.0, 0.0]
		ocp.cost.yref_e = [0.0, 0.0, 0.0]

		# Set constraints
		ocp.constraints.x0 = [0.0, 0.0, 0.0, 0.0, 0.0]
		ocp.constraints.lbu = [0.0, -self.config.deltanmax, 0.0]
		ocp.constraints.ubu = [self.config.unmax, self.config.deltanmax, 1.0]
		ocp.constraints.idxbu = [0, 1, 2]  # Which inputs are bounded by lbu/ubu
		ocp.parameter_values = [0.0]

		return AcadosOcpSolver(ocp, json_file="acados_ocp_contouring.json")

	def solve(self, state: Tuple[float, float, float, float]) -> Tuple[float, float, List[Tuple[float, float, float]]]:
		"""Solves the MPC problem for the current state.
		
		Args:
			state: Current vehicle state (x, y, yaw)
		
		Returns:
			Tuple of (speed_command, steer_command, reference_trajectory)
		"""
		# Project current position onto the reference path
		progress = self.path.project(state[1], state[2], guess_s=self.last_progress)
		self.last_progress = progress

		# Set initial state constraints (x0 = current state plus projected progress)
		initial_state = np.asarray([state[0], state[1], state[2], state[3], progress], dtype=float)
		self.solver.set(0, "lbx", initial_state)
		self.solver.set(0, "ubx", initial_state)
		# Solve the OCP
		status = self.solver.solve()
		if status != 0:
			raise RuntimeError(f"acados returned status {status}")
		# Extract first optimal control input
		control = self.solver.get(0, "u")
		return float(control[0]), float(control[1]), []

		# except Exception:
		# 	# Fallback: if solver fails, do emergency halt
		# 	reference = references[0]
		# 	return 0.0, 0.0, references


# ============================================================================
# MuJoCo Simulation Utilities
# ============================================================================

def set_freejoint_pose(model: Any, data: Any, joint_name: str, x: float, y: float, z: float, yaw: float) -> None:
	"""Sets the pose of a free joint in MuJoCo.
	
	Args:
		model: MuJoCo model
		data: MuJoCo data
		joint_name: Name of the free joint to update
		x, y, z: Position coordinates
		yaw: Rotation angle around z-axis [radians]
	"""
	import mujoco

	# Find joint ID by name
	joint_id = mujoco.mj_name2id(model, mujoco.mjtObj.mjOBJ_JOINT, joint_name)
	if joint_id < 0:
		raise RuntimeError(f"Joint not found: {joint_name}")

	# Get the position address in qpos array for this joint
	qpos_adr = model.jnt_qposadr[joint_id]
	# Convert yaw to quaternion
	qw, qx, qy, qz = yaw_to_quat_wxyz(yaw)
	# Set position (x, y, z)
	data.qpos[qpos_adr + 0] = x
	data.qpos[qpos_adr + 1] = y
	data.qpos[qpos_adr + 2] = z
	# Set orientation (quaternion wxyz)
	data.qpos[qpos_adr + 3] = qw
	data.qpos[qpos_adr + 4] = qx
	data.qpos[qpos_adr + 5] = qy
	data.qpos[qpos_adr + 6] = qz
	# Zero out velocities
	data.qvel[:] = 0.0
	# Forward pass to update derived quantities
	mujoco.mj_forward(model, data)


# ============================================================================
# Main Simulation Loop
# ============================================================================

def run(viewer: bool, seconds: float, yaml_file: str) -> None:
	"""Runs the MPC contouring controller simulation.
	
	Args:
		viewer: If True, launch MuJoCo viewer; otherwise run headless
		seconds: Duration of simulation [seconds]
		yaml_file: Path to track parameters YAML file		
	"""
	# Load and build reference path
	centerline = load_centerline_waypoints(yaml_file)
	spline = build_periodic_cubic_spline(centerline)

	if viewer:
		# ===== Viewer Mode: Interactive MuJoCo Simulation =====
		from reedsshepp import CAR_XML, ReedsSheppCar, ReedsSheppParams, create_xml_with_track, load_track_params, setup_topview_camera
		import mujoco

		# Load track geometry and create simulation
		track_data = load_track_params(yaml_file)
		model_xml = create_xml_with_track(CAR_XML, track_data)
		model = mujoco.MjModel.from_xml_string(model_xml)
		data = mujoco.MjData(model)
		# Initialize vehicle parameters and state
		params = ReedsSheppParams()
		car = ReedsSheppCar(params=params)
		# Create MPC controller
		controller = ContouringMPC(
			spline,
			MPCConfig(),
		)

		# Initialize vehicle at start of track
		start_sample = spline.evaluate(0.0)
		car.x = (0.0, start_sample.x, start_sample.y, start_sample.yaw)
		set_freejoint_pose(model, data, "car_free", car.x[1], car.x[2], params.height, car.x[3])

		try:
			from mujoco import viewer as mjviewer
		except Exception as exc:  # pragma: no cover
			raise SystemExit(f"Failed to import mujoco.viewer: {exc}")

		steps = int(seconds / controller.config.dt)
		# Launch viewer and run main control loop
		with mjviewer.launch_passive(model, data) as vwr:
			setup_topview_camera(vwr, track_data=track_data)
			start_wall = time.time()
			for step in range(steps):
				if not vwr.is_running():
					break
				# Get current state
				state = (car.x[0], car.x[1], car.x[2], car.x[3])
				# Solve MPC and get control commands
				un, deltan, _ = controller.solve(state)
				# Apply control and advance vehicle state
				car.step(un=un, deltan=deltan, dt=controller.config.dt)
				# Update MuJoCo simulation
				set_freejoint_pose(model, data, "car_free", car.x[1], car.x[2], params.height, car.x[3])
				data.time = step * controller.config.dt
				vwr.sync()
				# Sleep to maintain real-time simulation
				target = start_wall + step * controller.config.dt
				now = time.time()
				if target > now:
					time.sleep(target - now)
			# Keep viewer open after simulation ends
			while vwr.is_running():
				vwr.sync()
				time.sleep(0.01)
	else:
		# ===== Headless Mode: Simulation without Visualization =====
		from reedsshepp import ReedsSheppCar, ReedsSheppParams

		# Initialize vehicle parameters and state
		params = ReedsSheppParams()
		car = ReedsSheppCar(params=params)
		# Create MPC controller
		controller = ContouringMPC(
			spline,
			MPCConfig(),
		)

		# Initialize vehicle at start of track
		start_sample = spline.evaluate(0.0)
		car.x = (0.0, start_sample.x, start_sample.y, start_sample.yaw)
		
		steps = int(seconds / controller.config.dt)
		# Run simulation loop
		for _ in range(steps):
			# Get current state
			state = car.x
			# Solve MPC and get control commands
			un, deltan, _ = controller.solve(state)
			# Apply control and advance vehicle state
			car.step(un=un, steer=deltan, dt=controller.config.dt)

		# Print final state
		print(f"final: x={car.x[1]:.3f} y={car.x[2]:.3f} yaw={math.degrees(car.x[3]):.1f}deg")


def main() -> None:
	"""Entry point: parses command-line arguments and runs simulation."""
	parser = argparse.ArgumentParser(
		description="MPC Contouring Controller for Vehicle Path Following"
	)
	parser.add_argument("--viewer", action="store_true", help="Open the MuJoCo viewer")
	parser.add_argument("--seconds", type=float, default=10.0, help="Simulation duration [seconds]")
	parser.add_argument(
		"--track",
		type=str,
		default="/home/ftraenkle/src/mad2/mad_ws/src/mbmadvisionaruco/data/trackparams.yaml",
		help="Path to trackparams.yaml",
	)
	args = parser.parse_args()
	run(bool(args.viewer), float(args.seconds), args.track)


if __name__ == "__main__":
	# Run the main simulation
	main()
