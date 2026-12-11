#!/usr/bin/env python3

#
# Parity tests: ctrlpathfollow_jax (Pid, SmithPredictor, Controller) vs. the
# reference NumPy/mbctrl implementations, driven by identical input sequences.
#

import unittest
import numpy as np
import jax.numpy as jnp

from mbctrl.pid import Pid
from mbctrl.smithpredictor import SmithPredictor
from mbmadcar.ctrlpathfollow import Controller
import mbmadcar.ctrlpathfollow_jax as cpfj
from mbmadtrack.path import Path
from mbmadtrack.path_jax import from_scipy_path


def make_circular_path(radius=1.0, n=41):
    angles = np.linspace(0.0, 2.0 * np.pi, n)
    s = np.column_stack((radius * np.cos(angles), radius * np.sin(angles)))
    x = radius * angles  # arc length
    return Path(x, s, periodic=True)


class TestPidJaxParity(unittest.TestCase):
    def test_matches_reference_pid(self):
        ref = Pid(kr=1.5, Ti=0.5, Td=0.0, umin=-1.0, umax=1.0, udeadneg=-0.05, udeadpos=0.05, dt=0.02)
        params = cpfj.PidParams(kr=1.5, Ti=0.5, Td=0.0, umin=-1.0, umax=1.0, udeadneg=-0.05, udeadpos=0.05, dt=0.02)
        state = cpfj.pid_init_state()
        for e in [0.1, 0.2, -0.05, 0.3, 1.5, -1.5, 0.0]:
            u_ref = ref.step(e)
            state, u = cpfj.pid_step(state, e, params)
            self.assertAlmostEqual(float(u), u_ref, places=6)


class TestSmithPredictorJaxParity(unittest.TestCase):
    def test_matches_reference_smithpredictor(self):
        d = cpfj.DELAYSTEPS
        ref = SmithPredictor(d=d, b1=0.3, a1=0.7)
        params = cpfj.SmithPredictorParams(b1=0.3, a1=0.7)
        state = cpfj.smithpredictor_init_state()
        for ukm1 in [0.0, 0.1, 0.15, 0.1, 0.05, 0.0, -0.05]:
            y_ref = ref.step(ukm1)
            state, y = cpfj.smithpredictor_step(state, ukm1, params)
            self.assertAlmostEqual(float(y), y_ref, places=6)


class TestControllerJaxParity(unittest.TestCase):
    def setUp(self):
        self.path = make_circular_path()
        self.path_jax = from_scipy_path(self.path)

    def test_matches_reference_controller(self):
        ref = Controller()
        params = cpfj.controller_init_params()
        state = cpfj.controller_init_state()
        vref = 0.1
        carx_sequence = [
            np.array([0.0, 1.0, 0.0, np.pi / 2]),
            np.array([0.02, 0.999, 0.02, np.pi / 2 + 0.01]),
            np.array([0.05, 0.99, 0.05, np.pi / 2 + 0.03]),
            np.array([0.08, 0.97, 0.09, np.pi / 2 + 0.05]),
        ]
        for carx in carx_sequence:
            un_ref, deltan_ref = ref.step(carx, vref, self.path)
            state, un, deltan = cpfj.controller_step(
                state, jnp.asarray(carx), vref, self.path_jax, params, periodic=True)
            self.assertAlmostEqual(float(un), un_ref, delta=1e-3)
            self.assertAlmostEqual(float(deltan), deltan_ref, delta=1e-2)


if __name__ == "__main__":
    unittest.main()
