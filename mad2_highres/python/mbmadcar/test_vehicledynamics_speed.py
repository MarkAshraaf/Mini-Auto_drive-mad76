#!/usr/bin/env python3

#
# Unit test for VehicleDynamics longitudinal (speed) PT1 dynamics.
# Drives the model with a sequence of normalized motor signal (un) steps
# and checks the resulting speed step responses; optionally plots them.
#

import unittest
import numpy as np
import matplotlib.pyplot as plt

from mbmadcar.vehicledynamics import VehicleDynamics
from carparameters import CarParameters as p

# sequence of (un, duration [s]) steps applied with deltan = 0 (straight driving)
# un values stay within [un_min, un_max] = [-0.2, 0.2]
STEP_SEQUENCE = [
    (0.0, 1.0),
    (0.1, 2.0),
    (0.2, 2.0),
    (-0.1, 2.0),
    (0.0, 2.0),
]


def deadzone(un):
    """Static breakaway dead-zone applied to un when deltan = 0 (d0 = kd0)."""
    d0 = p.kd0
    return np.clip(un, -d0, d0)


def steady_state_speed(un):
    """Analytical PT1 steady-state speed for a constant un with deltan = 0."""
    un = np.clip(un, p.un_min, p.un_max)  # VehicleDynamics.step() clamps un likewise
    return p.ku * (un - deadzone(un))


def simulate_step_response(steps=STEP_SEQUENCE):
    """
    Simulate the speed dynamics for a sequence of un steps.

    :param steps: list of (un, duration [s]) tuples
    return: (t, v, un_signal, segment_end_indices) where segment_end_indices[i]
             is the sample index of the last point of steps[i]
    """
    dt = p.dt
    vd = VehicleDynamics([0.0, 0.0, 0.0, 0.0])
    t_list = [0.0]
    v_list = [vd.x[0]]
    un_list = [steps[0][0]]
    segment_end_indices = []
    t = 0.0
    for un, duration in steps:
        n_samples = int(round(duration / dt))
        for _ in range(n_samples):
            vd.step(un, 0.0)
            t += dt
            t_list.append(t)
            v_list.append(vd.x[0])
            un_list.append(un)
        segment_end_indices.append(len(v_list) - 1)
    return np.array(t_list), np.array(v_list), np.array(un_list), segment_end_indices


class TestSpeedStepResponse(unittest.TestCase):
    def setUp(self):
        self.t, self.v, self.un, self.segment_end_indices = simulate_step_response()

    def test_reaches_expected_steady_state_per_step(self):
        for (un, _duration), idx in zip(STEP_SEQUENCE, self.segment_end_indices):
            expected = steady_state_speed(un)
            self.assertAlmostEqual(float(self.v[idx]), float(expected), delta=0.05)

    def test_response_is_monotonic_within_each_step(self):
        idx = 0
        for (un, _duration), end_idx in zip(STEP_SEQUENCE, self.segment_end_indices):
            segment = self.v[idx:end_idx + 1]
            diffs = np.diff(segment)
            target = steady_state_speed(un) - segment[0]
            if target >= 0:
                self.assertTrue(np.all(diffs >= -1e-6))
            else:
                self.assertTrue(np.all(diffs <= 1e-6))
            idx = end_idx

    def test_time_constant_matches_T(self):
        # first step: 0.0 -> 0.3, verify value at t = T after the step is ~63.2% settled
        un0 = STEP_SEQUENCE[0][0]
        un1 = STEP_SEQUENCE[1][0]
        step_start_idx = self.segment_end_indices[0]
        n_samples_T = int(round(float(p.T) / float(p.dt)))
        idx = min(step_start_idx + n_samples_T, len(self.v) - 1)
        v0 = steady_state_speed(un0)
        v_target = steady_state_speed(un1)
        expected = v0 + 0.632 * (v_target - v0)
        self.assertAlmostEqual(float(self.v[idx]), float(expected), delta=0.1)


def plot_step_response(t, v, un):
    fig, (ax_v, ax_un) = plt.subplots(2, 1, sharex=True, figsize=(9, 6))
    ax_v.plot(t, v, label="v (speed) [m/s]")
    ax_v.set_ylabel("v [m/s]")
    ax_v.grid(True)
    ax_v.legend()
    ax_un.step(t, un, where="post", color="tab:orange", label="un (normalized motor signal)")
    ax_un.set_xlabel("t [s]")
    ax_un.set_ylabel("un [1]")
    ax_un.grid(True)
    ax_un.legend()
    fig.suptitle("VehicleDynamics speed dynamics: step response sequence")
    fig.tight_layout()
    plt.show()


if __name__ == "__main__":
    unittest.main(exit=False)
    t, v, un, _segment_end_indices = simulate_step_response()
    plot_step_response(t, v, un)
