#!/usr/bin/env python3

#
# Parity test: vehicledynamics_jax vs. the reference NumPy VehicleDynamics
# model, driven by the same un/deltan sequence; also checks jax.jit/jax.vmap.
#

import unittest
import numpy as np
import jax
import jax.numpy as jnp

from mbmadcar.vehicledynamics import VehicleDynamics
import mbmadcar.vehicledynamics_jax as vdj

X0 = [0.0, 0.4, 0.1, np.pi]
STEPS = [(0.1, 0.0)] * 5 + [(0.15, -0.3)] * 10 + [(-0.1, 0.5)] * 10


class TestVehicleDynamicsJaxParity(unittest.TestCase):
    def test_matches_reference_trajectory(self):
        ref = VehicleDynamics(x0=X0)
        state = vdj.init_state(X0)
        for un, deltan in STEPS:
            ref.step(un, deltan)
            state = vdj.step(state, un, deltan)
            np.testing.assert_allclose(np.asarray(state.x), ref.x, atol=1e-4)
            self.assertAlmostEqual(float(state.t), ref.t, places=5)

    def test_jit_matches_eager(self):
        jit_step = jax.jit(vdj.step)
        eager_state = vdj.init_state(X0)
        jit_state = vdj.init_state(X0)
        for un, deltan in STEPS:
            eager_state = vdj.step(eager_state, un, deltan)
            jit_state = jit_step(jit_state, un, deltan)
        np.testing.assert_allclose(np.asarray(jit_state.x), np.asarray(eager_state.x), atol=1e-6)

    def test_vmap_batches_independent_instances(self):
        single = vdj.init_state(X0)
        batch = jax.tree.map(lambda a: jnp.broadcast_to(a, (2,) + a.shape), single)
        vmapped_step = jax.vmap(vdj.step, in_axes=(0, 0, 0))
        uns = jnp.array([0.1, -0.1])
        deltans = jnp.array([0.0, 0.2])
        # step past the action delay (vdj.DELAYSTEPS) so the differing un/deltan
        # actually reach the vehicle state
        for _ in range(vdj.DELAYSTEPS + 1):
            batch = vmapped_step(batch, uns, deltans)
        self.assertEqual(batch.x.shape, (2, 4))
        self.assertFalse(np.allclose(np.asarray(batch.x[0]), np.asarray(batch.x[1])))


if __name__ == "__main__":
    unittest.main()
