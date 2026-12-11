"""CasADi symbolic model matching ``mbmadcar.vehicledynamics``.

The symbolic state is ``[v, s1, s2, psi]`` and the control is
``[un, deltan]``. The discrete model applies the original actuator limits
and integrates one control interval using the same RK4 substeps.
"""

import casadi as ca
import numpy as np

from mbmadcar.carparameters import CarParameters as p


class PeriodicSpline:
	"""CasADi evaluator for a periodic cubic path parameterized by arc length."""

	def __init__(self, waypoints):
		waypoints = np.asarray(waypoints, dtype=float)
		if waypoints.ndim != 2 or waypoints.shape[1] != 2:
			raise ValueError("waypoints must have shape (n, 2)")
		if len(waypoints) > 1 and np.allclose(waypoints[0], waypoints[-1]):
			waypoints = waypoints[:-1]
		if len(waypoints) < 3:
			raise ValueError("a periodic cubic path requires at least three distinct waypoints")
		if np.any(np.linalg.norm(np.diff(waypoints, axis=0), axis=1) == 0.0):
			raise ValueError("consecutive waypoints must be distinct")

		closed_waypoints = np.vstack((waypoints, waypoints[0]))
		segment_lengths = np.linalg.norm(np.diff(closed_waypoints, axis=0), axis=1)
		self.knots = np.concatenate(([0.0], np.cumsum(segment_lengths)))
		self.length = float(self.knots[-1])
		self.unique_count = len(waypoints)
		self.arc_length_bounds = (-self.length, 2.0 * self.length)

		# Periodically extend the data so the interior spline is independent of
		# the B-spline interpolant's non-periodic boundary conditions.
		repeats = 2
		self.grid = np.concatenate(
			[self.knots[:-1] + offset * self.length
			 for offset in range(-repeats, repeats + 1)]
			+ [np.array([self.knots[-1] + repeats * self.length])]
		)
		values = np.concatenate(
			[waypoints for _ in range(2 * repeats + 1)] + [waypoints[:1]], axis=0
		)
		name = f"periodic_path_{id(self)}"
		self.interpolant = ca.interpolant(
			name,
			"bspline",
			[self.grid],
			values.reshape(-1, order="C"),
			{"degree": [3]},
		)
		arc_length = ca.MX.sym(f"{name}_s")
		position = self.interpolant(arc_length)
		self.derivative = ca.Function(
			f"{name}_derivative",
			[arc_length],
			[ca.jacobian(position, arc_length)],
		)

	def evaluate(self, arc_length):
		"""Evaluate position and first derivative at unwrapped arc length.

		The input must remain inside the padded interpolant domain. Keep the
		optimization variable unwrapped and constrain it to a local interval to
		avoid a nonsmooth modulo operation in the NLP.
		"""
		return self.interpolant(arc_length), self.derivative(arc_length)

	def tracking_terms(self, position, heading, arc_length):
		"""Return lateral error, heading error, and squared distance to the path."""
		reference, tangent = self.evaluate(arc_length)
		path_heading = ca.atan2(tangent[1], tangent[0])
		position_error = position - reference
		contouring_error = -ca.sin(path_heading) * position_error[0] + ca.cos(path_heading) * position_error[1]
		heading_error = ca.atan2(ca.sin(heading - path_heading), ca.cos(heading - path_heading))
		return contouring_error, heading_error, ca.sumsqr(position_error)


def ode(x, u):
	"""Return the continuous-time state derivative for state ``x`` and input ``u``."""
	deadzone_limit = p.kd0 + p.kd1 * ca.fabs(u[0] * u[1])
	deadzone = ca.fmin(ca.fmax(u[0], -deadzone_limit), deadzone_limit)
	steering_angle = u[1] * p.delta_max / p.deltan_max

	return ca.vertcat(
		(-x[0] + p.ku * (u[0] - deadzone)) / p.T,
		x[0] * ca.cos(x[3]),
		x[0] * ca.sin(x[3]),
		x[0]
		/ (p.l + p.EG * ca.sign(x[0]) * x[0] ** 2)
		* ca.tan(steering_angle),
	)


def rk4(x, u, dt):
	"""Integrate one RK4 substep of length ``dt``."""
	k1 = ode(x, u)
	k2 = ode(x + 0.5 * dt * k1, u)
	k3 = ode(x + 0.5 * dt * k2, u)
	k4 = ode(x + dt * k3, u)
	return x + dt * (k1 + 2.0 * k2 + 2.0 * k3 + k4) / 6.0


def step(x, u, path, arc_length):
	"""Advance one control interval and evaluate path errors at optimized arc length."""
	clipped_u = ca.vertcat(
		ca.fmin(ca.fmax(u[0], p.un_min), p.un_max),
		ca.fmin(ca.fmax(u[1], p.deltan_min), p.deltan_max),
	)
	next_x = x
	minorysteps = int(round(p.dt / p.dtsim))
	for _ in range(minorysteps):
		next_x = rk4(next_x, clipped_u, p.dtsim)
	contouring_error, heading_error, projection_cost = path.tracking_terms(
		next_x[1:3], next_x[3], arc_length
	)
	return next_x, arc_length, contouring_error, heading_error, projection_cost


def create_model(waypoints):
	"""Build vehicle functions with an optimized path coordinate as input.

	The discrete function takes ``u = [un, deltan, arc_length]`` and returns
	``(x_next, arc_length, ey, epsi, projection_cost)``. In acados, use the
	third input as a bounded stage decision variable, ``x_next`` as the discrete
	dynamics expression, and ``projection_cost`` as a stage cost. Bound the
	arc-length decision to a local interval inside ``path.arc_length_bounds``.
	Action delay and actuator noise are not modeled.
	"""
	path = PeriodicSpline(waypoints)
	x = ca.MX.sym("x", 4)
	u = ca.MX.sym("u", 2)
	u_augmented = ca.MX.sym("u_augmented", 3)
	arc_length = u_augmented[2]
	continuous = ca.Function("vehicle_ode", [x, u], [ode(x, u)], ["x", "u"], ["xdot"])
	state_next, arc_length, ey, epsi, projection_cost = step(
		x, u_augmented[:2], path, arc_length
	)
	discrete = ca.Function(
		"vehicle_step",
		[x, u_augmented],
		[state_next, arc_length, ey, epsi, projection_cost],
		["x", "u"],
		["x_next", "arc_length", "ey", "epsi", "projection_cost"],
	)
	return continuous, discrete
