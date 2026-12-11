#!/usr/bin/env python3

#
# Parity test for path_jax: checks eval_spline()/closest_point() against the
# reference SciPy-based Path on a synthetic circular (periodic) track, and
# confirms closest_point() is jax.jit-traceable.
#

import unittest
import numpy as np
import jax
import jax.numpy as jnp

from mbmadtrack.path import Path
from mbmadtrack.path_jax import from_scipy_path, eval_spline, closest_point


def make_circular_path(radius=1.0, n=41):
    angles = np.linspace(0.0, 2.0 * np.pi, n)
    s = np.column_stack((radius * np.cos(angles), radius * np.sin(angles)))
    x = radius * angles  # arc length
    return Path(x, s, periodic=True)


class TestPathJaxParity(unittest.TestCase):
    def setUp(self):
        self.path = make_circular_path()
        self.path_jax = from_scipy_path(self.path)

    def test_eval_spline_matches_scipy(self):
        for x in np.linspace(self.path.pp.x[0], self.path.pp.x[-1], 25):
            expected = self.path.pp(x)
            actual = eval_spline(self.path_jax.coeffs, self.path_jax.breakpoints, x, periodic=True)
            np.testing.assert_allclose(np.asarray(actual), expected, atol=1e-4)

    def test_eval_spline_derivative_matches_scipy(self):
        for x in np.linspace(self.path.pp.x[0], self.path.pp.x[-1], 25):
            expected = self.path.ppd(x)
            actual = eval_spline(self.path_jax.dcoeffs, self.path_jax.breakpoints, x, periodic=True)
            np.testing.assert_allclose(np.asarray(actual), expected, atol=1e-4)

    def test_closest_point_matches_scipy(self):
        rng = np.random.default_rng(0)
        for _ in range(20):
            s = rng.uniform(-1.5, 1.5, size=2)
            expected = self.path.get_closest_point(s)
            actual = closest_point(self.path_jax, jnp.asarray(s), periodic=True)
            self.assertAlmostEqual(float(actual), float(expected), delta=1e-2)

    def test_closest_point_is_jittable(self):
        jit_closest_point = jax.jit(lambda s: closest_point(self.path_jax, s, periodic=True))
        result = jit_closest_point(jnp.array([0.7, 0.7]))
        self.assertFalse(np.isnan(float(result)))


if __name__ == "__main__":
    unittest.main()
