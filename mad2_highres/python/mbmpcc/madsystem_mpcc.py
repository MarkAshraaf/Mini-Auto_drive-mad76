#!/usr/bin/env python3
"""acados MPCC simulation for the MAD vehicle and a track centerline."""

import argparse
import time

import casadi as ca
import numpy as np

from mbmadcar.carsys_track import load_track
from mbmadcar.carparameters import CarParameters as p
from mbmadcar.vehicledynamics import VehicleDynamics
from mbmpcc.vehicledynamics_casadi import PeriodicSpline, ode, rk4


def build_mpcc_ocp(waypoints, initial_state, horizon=30, progress_speed_max=0.7):
	"""Create the MPCC OCP and periodic spline.

	Args:
		waypoints: Centerline points used to construct the periodic spline.
		initial_state: Initial [speed, x, y, heading, spline progress] state.
		horizon: Number of shooting intervals in the prediction horizon.
		progress_speed_max: Upper bound and cost reference for spline progress rate.
	"""
	try:
		from acados_template import AcadosModel, AcadosOcp
	except ImportError as exc:
		raise ImportError(
			"acados_template is required. Activate the venv where the acados Python "
			"interface is installed and set ACADOS_SOURCE_DIR."
		) from exc

	path = PeriodicSpline(waypoints)
	model = AcadosModel()
	model.name = "mad_vehicle_mpcc"

	state = ca.MX.sym("x", 5)
	control = ca.MX.sym("u", 3)
	vehicle_state = state[:4]
	actuator_control = control[:2]
	progress_rate = control[2]

	vehicle_next = vehicle_state  # Start integrating from the current vehicle state.
	for _ in range(int(round(p.dt / p.dtsim))):  # Match one control interval with simulator-sized RK4 steps.
		vehicle_next = rk4(vehicle_next, actuator_control, p.dtsim)  # Advance the vehicle dynamics by one substep.
	next_state = ca.vertcat(vehicle_next, state[4] + p.dt * progress_rate)  # Append the integrated spline progress coordinate.
	model.x = state  # Register the five-element state vector with acados.
	model.u = control  # Register vehicle inputs and progress rate as controls.
	model.disc_dyn_expr = next_state  # Supply the one-step discrete state transition.

	contouring_error, heading_error, _ = path.tracking_terms(  # Get lateral and heading errors relative to the centerline.
		state[1:3], state[3], state[4]  # Evaluate using position, vehicle heading, and spline progress.
	)  # Finish constructing the tracking-error expressions.
	progress_consistency = progress_rate - vehicle_state[0] * ca.cos(heading_error)  # Limit progress to tangent-projected vehicle speed.
	model.con_h_expr = progress_consistency  # Apply consistency constraint at ordinary prediction stages.
	model.con_h_expr_0 = progress_consistency  # Apply the same consistency constraint at the initial stage.
	reference, tangent = path.evaluate(state[4])  # Find centerline position and tangent at current progress.
	path_heading = ca.atan2(tangent[1], tangent[0])  # Convert the centerline tangent into its heading angle.
	position_error = state[1:3] - reference  # Express vehicle position relative to the centerline point.
	lag_error = ca.cos(path_heading) * position_error[0] + ca.sin(path_heading) * position_error[1]  # Project position error along the track direction.

	# Relative tracking penalties; expressions are scaled by sqrt(weight) below.
	q_contour = 80.0  # Weight deviation across the track from its centerline.
	q_lag = 2.0  # Weight displacement along the track from the reference point.
	q_heading = 0.5  # Weight vehicle heading misalignment with the centerline.
	# Penalize control effort and deviation from the requested progress rate.
	r_motor = 0.08  # Weight the squared motor-command effort.
	r_steering = 0.15  # Weight the squared steering-command effort.
	q_progress = 1.0  # Weight deviation of progress rate from its target.
	model.cost_y_expr = ca.vertcat(  # Assemble the six residuals used at each running stage.
		ca.sqrt(q_contour) * contouring_error,  # Penalize weighted contouring error.
		ca.sqrt(q_lag) * lag_error,  # Penalize weighted lag error.
		ca.sqrt(q_heading) * heading_error,  # Penalize weighted heading error.
		ca.sqrt(r_motor) * actuator_control[0],  # Penalize weighted motor effort.
		ca.sqrt(r_steering) * actuator_control[1],  # Penalize weighted steering effort.
		ca.sqrt(q_progress) * (progress_rate - progress_speed_max),  # Encourage progress at the requested rate.
	)  # Close the running-cost residual vector.
	model.cost_y_expr_e = ca.vertcat(  # Assemble terminal residuals without control-effort terms.
		ca.sqrt(q_contour) * contouring_error,  # Penalize terminal contouring error.
		ca.sqrt(q_lag) * lag_error,  # Penalize terminal lag error.
		ca.sqrt(q_heading) * heading_error,  # Penalize terminal heading error.
	)  # Close the terminal-cost residual vector.

	ocp = AcadosOcp()  # Create the acados optimal-control problem container.
	ocp.model = model  # Attach the vehicle and tracking model.
	# Prediction duration is horizon * sample time; dynamics are already discretized by RK4.
	ocp.solver_options.N_horizon = horizon  # Set the number of prediction intervals.
	ocp.solver_options.tf = horizon * float(p.dt)  # Set total prediction time from interval count and sample time.
	ocp.solver_options.integrator_type = "DISCRETE"  # Use the supplied discrete RK4 transition directly.
	# Real-time SQP with Gauss-Newton curvature; keep generated functions unexpanded.
	ocp.solver_options.nlp_solver_type = "SQP_RTI"  # Select the real-time iteration SQP method.
	ocp.solver_options.hessian_approx = "GAUSS_NEWTON"  # Approximate curvature using the least-squares Gauss-Newton Hessian.
	# Leave external dynamics, cost, and constraint functions unexpanded in generated code.
	ocp.solver_options.ext_fun_expand_dyn = False  # Keep the external dynamics function unexpanded.
	ocp.solver_options.ext_fun_expand_cost = False  # Keep the external cost function unexpanded.
	ocp.solver_options.ext_fun_expand_constr = False  # Keep the external constraint function unexpanded.

	ocp.cost.cost_type = "NONLINEAR_LS"  # Use nonlinear least-squares for running stages.
	ocp.cost.cost_type_e = "NONLINEAR_LS"  # Use nonlinear least-squares for the terminal stage.
	# The residuals are pre-weighted in cost_y_expr, so use identity LS matrices and zero targets.
	ocp.cost.W = np.eye(6)  # Give each of the six running residuals unit matrix weight.
	ocp.cost.yref = np.zeros(6)  # Set all running-cost residual targets to zero.
	ocp.cost.W_e = np.eye(3)  # Give each terminal residual unit matrix weight.
	ocp.cost.yref_e = np.zeros(3)  # Set all terminal residual targets to zero.
	# Require progress rate not to exceed speed projected onto the track tangent.
	ocp.constraints.lh = np.array([-1e15])  # Make the running constraint's lower bound effectively inactive.
	ocp.constraints.uh = np.array([0.0])  # Enforce nonpositive progress-consistency residual at running stages.
	ocp.constraints.lh_0 = np.array([-1e15])  # Make the initial-stage constraint's lower bound effectively inactive.
	ocp.constraints.uh_0 = np.array([0.0])  # Enforce nonpositive progress-consistency residual initially.

	# Control order is [motor command, steering command, spline progress rate].
	ocp.constraints.idxbu = np.arange(3, dtype=np.int64)  # Apply control bounds to all three control components.
	minimum_forward_throttle = p.kd0 + 0.02  # Keep throttle slightly above the vehicle's drag-compensation value.
	# Use vehicle actuator limits and keep progress nonnegative and below its requested cap.
	ocp.constraints.lbu = np.array([minimum_forward_throttle, p.deltan_min, 0.0], dtype=float)  # Set minimum throttle, steering, and progress rate.
	ocp.constraints.ubu = np.array([p.un_max, p.deltan_max, progress_speed_max], dtype=float)  # Set maximum throttle, steering, and progress rate.
	# Bound only the spline coordinate to the spline's padded interpolation domain.
	ocp.constraints.idxbx = np.array([4], dtype=np.int64)  # Select state index four, the spline progress coordinate.
	ocp.constraints.lbx = np.array([path.arc_length_bounds[0]], dtype=float)  # Set its lower bound at running stages.
	ocp.constraints.ubx = np.array([path.arc_length_bounds[1]], dtype=float)  # Set its upper bound at running stages.
	ocp.constraints.idxbx_e = np.array([4], dtype=np.int64)  # Apply the same state selection at the terminal stage.
	ocp.constraints.lbx_e = np.array([path.arc_length_bounds[0]], dtype=float)  # Set terminal progress's lower bound.
	ocp.constraints.ubx_e = np.array([path.arc_length_bounds[1]], dtype=float)  # Set terminal progress's upper bound.
	# Fix the first predicted state to the supplied initial condition.
	ocp.constraints.x0 = np.asarray(initial_state, dtype=float)  # Convert and assign the fixed initial state.

	return ocp, path


def closest_spline_coordinate(path, position):
	"""Coarsely initialize progress from the nearest centerline spline knot."""
	waypoint_positions = np.asarray([
		np.asarray(path.interpolant(float(knot))).reshape(2)
		for knot in path.knots[:-1]
	])
	nearest_index = int(np.argmin(np.sum((waypoint_positions - position) ** 2, axis=1)))
	return float(path.knots[nearest_index])


def simulate_mpcc(track_file=None, steps=2000, horizon=30, x0=None):
	"""Build and run the MPCC while visualizing the car and centerline in MuJoCo."""
	track = load_track(track_file)
	waypoints = np.asarray(track.center_path.points, dtype=float)
	if x0 is None:
		x0 = np.array([0.0, 0.3, 0.3, 0.0], dtype=float)
	else:
		x0 = np.asarray(x0, dtype=float)
	if x0.shape != (4,):
		raise ValueError("x0 must be [v, x, y, psi]")

	path = PeriodicSpline(waypoints)
	s0 = closest_spline_coordinate(path, x0[1:3])
	initial_state = np.r_[x0, s0]
	ocp, _ = build_mpcc_ocp(waypoints, initial_state, horizon=horizon)
	try:
		from acados_template import AcadosOcpSolver
	except ImportError as exc:
		raise ImportError("acados_template is required to create the MPCC solver") from exc
	solver = AcadosOcpSolver(ocp, json_file="mad_vehicle_mpcc.json")

	car = VehicleDynamics(x0=x0, delaysteps=0)
	state = initial_state.copy()
	step_time = float(p.dt)
	seed_control = np.array([0.12, 0.0, 0.20], dtype=float)
	seed_state = state.copy()
	for stage in range(horizon):
		seed_control[2] = min(0.20, max(0.0, seed_state[0] * 0.9))
		solver.set(stage, "x", seed_state)
		solver.set(stage, "u", seed_control)
		for _ in range(car.minorysteps):
			seed_state[:4] = car._rk4(seed_state[:4], seed_control[:2], p.dtsim)
		seed_state[4] += p.dt * seed_control[2]
	solver.set(horizon, "x", seed_state)

	with track.open_viewer() as viewer:
		viewer.user_scn.ngeom = 0
		track.render(viewer)
		track.render_line(track.center_path.points, viewer, color=[0.0, 0.0, 1.0, 1.0])
		base_geom_count = viewer.user_scn.ngeom
		car.render(viewer)
		viewer.sync()

		for step_index in range(steps):
			if not viewer.is_running():
				break
			step_started_at = time.perf_counter()
			solver.set(0, "lbx", state)
			solver.set(0, "ubx", state)
			status = solver.solve()
			if status != 0:
				raise RuntimeError(f"acados failed at simulation step {step_index}: status {status}")

			control = np.asarray(solver.get(0, "u"), dtype=float)
			predicted_state = np.asarray(solver.get(1, "x"), dtype=float)
			vehicle_control = np.clip(
				control[:2],
				[p.un_min, p.deltan_min],
				[p.un_max, p.deltan_max],
			)
			for _ in range(int(round(p.dt / p.dtsim))):
				car.x = car._rk4(car.x, vehicle_control, p.dtsim)
			car.t += p.dt
			car._corners_update()
			state = np.r_[car.x.astype(float), predicted_state[4]]
			viewer.user_scn.ngeom = base_geom_count
			car.render(viewer)
			viewer.sync()

			# Keep the spline coordinate within its padded interpolation domain.
			if state[4] > 1.5 * path.length:
				state[4] -= path.length
				for stage in range(horizon + 1):
					warm_state = np.asarray(solver.get(stage, "x"), dtype=float)
					warm_state[4] -= path.length
					solver.set(stage, "x", warm_state)
			elif state[4] < -0.5 * path.length:
				state[4] += path.length
				for stage in range(horizon + 1):
					warm_state = np.asarray(solver.get(stage, "x"), dtype=float)
					warm_state[4] += path.length
					solver.set(stage, "x", warm_state)

			if step_index % 40 == 0:
				print(
					f"step={step_index:5d} t={step_index * step_time:6.2f}s "
					f"v={state[0]:.3f} s={state[4]:.3f} "
					f"un={control[0]:+.3f} deltan={control[1]:+.3f}"
				)
			sleep_time = step_time - (time.perf_counter() - step_started_at)
			if sleep_time > 0.0:
				time.sleep(sleep_time)


def main():
	parser = argparse.ArgumentParser(description="Run an acados MPCC on the MAD track.")
	parser.add_argument("--track-file", default=None, help="Track YAML; defaults to the CarsysTrack track.")
	parser.add_argument("--steps", type=int, default=2000, help="Maximum simulation control steps.")
	parser.add_argument("--horizon", type=int, default=30, help="acados shooting intervals.")
	parser.add_argument("--x0", type=float, nargs=4, default=None, metavar=("V", "X", "Y", "PSI"))
	args = parser.parse_args()
	simulate_mpcc(args.track_file, args.steps, args.horizon, args.x0)


if __name__ == "__main__":
	main()