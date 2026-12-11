#!/usr/bin/env python3

#
# End-to-end parity test: carsys_track_ctrlpathfollow_jax vs. the reference
# CarsysTrackCtrlPathFollow, driving a car around a synthetic circular track
# with the same reference speed; also checks jax.jit on the full step().
#

import unittest
import types
import numpy as np
import jax
import jax.numpy as jnp

from mbmadcar.carsys_track_ctrlpathfollow import CarsysTrackCtrlPathFollow
import mbmadcar.carsys_track_ctrlpathfollow_jax as cstcpj
from mbmadtrack.path import Path
from mbmadtrack.path_jax import from_scipy_path

X0 = [0.0, 1.0, 0.0, np.pi / 2]
VREF = 0.1
NUM_STEPS = 30


def make_circular_track(radius=1.0, n=41):
    angles = np.linspace(0.0, 2.0 * np.pi, n)
    s = np.column_stack((radius * np.cos(angles), radius * np.sin(angles)))
    x = radius * angles  # arc length
    path = Path(x, s, periodic=True)
    # CarsysTrack only ever accesses track.center_path, so a plain namespace suffices
    # (avoids depending on Track's YAML loading / mujoco viewer for this test).
    return types.SimpleNamespace(center_path=path), path


class TestCarsysTrackCtrlPathFollowJaxParity(unittest.TestCase):
    def setUp(self):
        self.track, self.path = make_circular_track()
        self.path_jax = from_scipy_path(self.path)

    def test_matches_reference_trajectory(self):
        ref = CarsysTrackCtrlPathFollow(self.track, x0=X0, carid=0)
        params = cstcpj.init_params()
        state = cstcpj.init_state(X0)
        for _ in range(NUM_STEPS):
            ref.step(VREF, self.path)
            state, t = cstcpj.step(state, VREF, self.path_jax, params, periodic=True)
            np.testing.assert_allclose(np.asarray(state.vehicle.x), ref.carsys.vehdyn.x, atol=1e-2)
            self.assertAlmostEqual(float(t), ref.carsys.t, places=4)

    def test_full_step_is_jittable(self):
        params = cstcpj.init_params()
        state = cstcpj.init_state(X0)
        jit_step = jax.jit(lambda state, vref: cstcpj.step(state, vref, self.path_jax, params, periodic=True))
        for _ in range(NUM_STEPS):
            state, t = jit_step(state, jnp.asarray(VREF))
        self.assertFalse(np.any(np.isnan(np.asarray(state.vehicle.x))))


if __name__ == "__main__":
    unittest.main()
