#!/usr/bin/env python3

#
# Unit test for VehicleDynamics yaw rate response.
# Drives the model with a sequence of normalized steering signal (deltan) steps
# at constant un and checks the resulting yaw rate step responses; optionally plots them.
#

import unittest
import numpy as np
import matplotlib.pyplot as plt

from mbmadcar.vehicledynamics import VehicleDynamics
from carparameters import CarParameters as p

# constant normalized motor signal held throughout the test (within [un_min, un_max])
UN_CONST = 0.15

# sequence of (deltan, duration [s]) steps applied at un = UN_CONST
# deltan values stay within [deltan_min, deltan_max]
STEP_SEQUENCE = [
    (0.0, 1.0),
    (0.3, 1.0),
    (0.6, 1.0),
    (-0.3, 1.0),
    (0.0, 1.0),
]


def delta_from_deltan(deltan):
    return deltan * p.delta_max / p.deltan_max


def steady_state_speed(un, deltan):
    """Analytical PT1 steady-state speed for constant un, deltan (matches VehicleDynamics.ode)."""
    d0 = p.kd0 + p.kd1 * np.abs(un * deltan)
    d = np.clip(un, -d0, d0)
    return p.ku * (un - d)


def yaw_rate(v, deltan):
    """Analytical yaw rate for given speed v and deltan (matches VehicleDynamics.ode xd[3])."""
    delta = delta_from_deltan(deltan)
    return v / (p.l + p.EG * np.sign(v) * v ** 2) * np.tan(delta)


def steady_state_yaw_rate(un, deltan):
    v = steady_state_speed(un, deltan)
    return yaw_rate(v, deltan)


def simulate_step_response(steps=STEP_SEQUENCE, un=UN_CONST, dt=None):
    """
    Simulate the yaw dynamics for a sequence of deltan steps at constant un.

    :param steps: list of (deltan, duration [s]) tuples
    :param un: constant normalized motor signal [ 1 ]
    :param dt: simulation time step [ s ], defaults to CarParameters.dt
    :return: (t, v, psi, deltan_signal, segment_end_indices)
    """
    if dt is None:
        dt = p.dt
    vd = VehicleDynamics([0.0, 0.0, 0.0, 0.0], delaysteps=int(0))
    t_list = [0.0]
    v_list = [vd.x[0]]
    psi_list = [vd.x[3]]
    deltan_list = [steps[0][0]]
    segment_end_indices = []
    t = 0.0
    for deltan, duration in steps:
        n_samples = int(round(duration / dt))
        for _ in range(n_samples):
            vd.step(un, deltan)
            t += dt
            t_list.append(t)
            v_list.append(vd.x[0])
            psi_list.append(vd.x[3])
            deltan_list.append(deltan)
        segment_end_indices.append(len(v_list) - 1)
    return (np.array(t_list), np.array(v_list), np.array(psi_list),
            np.array(deltan_list), segment_end_indices)


class TestYawRateStepResponse(unittest.TestCase):
    def setUp(self):
        self.t, self.v, self.psi, self.deltan, self.segment_end_indices = simulate_step_response()
        self.yaw_rate = yaw_rate(self.v, self.deltan)

    def test_reaches_expected_yaw_rate_per_step(self):
        for (deltan, _duration), idx in zip(STEP_SEQUENCE, self.segment_end_indices):
            expected = steady_state_yaw_rate(UN_CONST, deltan)
            self.assertAlmostEqual(float(self.yaw_rate[idx]), float(expected), delta=0.1)

    def test_yaw_rate_sign_matches_steering_sign(self):
        for (deltan, _duration), idx in zip(STEP_SEQUENCE, self.segment_end_indices):
            if deltan == 0.0:
                self.assertAlmostEqual(float(self.yaw_rate[idx]), 0.0, delta=1e-3)
            else:
                self.assertEqual(np.sign(float(self.yaw_rate[idx])), np.sign(deltan))

    def test_psi_accumulates_consistently_with_yaw_rate(self):
        idx = 0
        for (deltan, _duration), end_idx in zip(STEP_SEQUENCE, self.segment_end_indices):
            psi_change = self.psi[end_idx] - self.psi[idx]
            expected_sign = np.sign(steady_state_yaw_rate(UN_CONST, deltan))
            if expected_sign == 0:
                self.assertAlmostEqual(float(psi_change), 0.0, delta=1e-2)
            else:
                self.assertEqual(np.sign(float(psi_change)), expected_sign)
            idx = end_idx


def plot_step_response(t, v, psi, deltan, yaw_rate_signal):
    fig, axes = plt.subplots(3, 1, sharex=True, figsize=(9, 8))
    axes[0].plot(t, yaw_rate_signal, label="psi_dot (yaw rate) [rad/s]")
    axes[0].set_ylabel("psi_dot [rad/s]")
    axes[0].grid(True)
    axes[0].legend()
    axes[1].plot(t, psi, color="tab:green", label="psi (yaw angle) [rad]")
    axes[1].set_ylabel("psi [rad]")
    axes[1].grid(True)
    axes[1].legend()
    axes[2].step(t, deltan, where="post", color="tab:orange", label="deltan (normalized steering signal)")
    axes[2].set_xlabel("t [s]")
    axes[2].set_ylabel("deltan [1]")
    axes[2].grid(True)
    axes[2].legend()
    fig.suptitle(f"VehicleDynamics yaw rate: step response sequence (un = {UN_CONST})")
    fig.tight_layout()
    plt.show()


if __name__ == "__main__":
    unittest.main(exit=False)
    t, v, psi, deltan, _segment_end_indices = simulate_step_response()
    plot_step_response(t, v, psi, deltan, yaw_rate(v, deltan))
