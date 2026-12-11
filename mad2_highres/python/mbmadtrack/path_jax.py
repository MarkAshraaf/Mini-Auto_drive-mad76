#!/usr/bin/env python3

#
# @brief JAX-native (jit/vmap-compatible) path spline evaluation and closest-point search
#
# Copyright (C) 2026, Frank Traenkle, Hochschule Heilbronn
#
# This file is part of MAD.
# MAD is free software: you can redistribute it and/or modify it under the terms
# of the GNU General Public License as published by the Free Software Foundation,
# either version 3 of the License, or (at your option) any later version.
# MAD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY
# without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICUL AR PURPOSE.
# See the GNU General Public License for more details.
# You should have received a copy of the GNU General Public License along with MAD.
# If not, see <https://www.gnu.org/licenses/>.
#

"""
Pure, jit/vmap-safe counterpart to mbmadtrack.path.Path.get_closest_point() and
CubicSpline evaluation. The (host-side, SciPy-based) Path class is left untouched
and remains the CPU/interactive-viewer entry point; PathJax is a plain-array
snapshot of its spline coefficients built once (from_scipy_path) and then reused
every simulation step inside jitted/vmapped code.

Only the periodic (closed-loop track) case is exercised by the current codebase
(Track.get_path() always builds Path(..., periodic=True)); the non-periodic case
is kept for parity with Path but is comparatively lightly used.
"""

from typing import NamedTuple

import numpy as np
import jax
import jax.numpy as jnp


class PathJax(NamedTuple):
    breakpoints: jnp.ndarray  # (n,) arc-length knots, same as Path.pp.x
    points: jnp.ndarray       # (n, 2) waypoints, i.e. Path.pp(Path.pp.x)
    coeffs: jnp.ndarray       # (4, n-1, 2) Path.pp.c
    dcoeffs: jnp.ndarray      # (3, n-1, 2) Path.ppd.c
    ddcoeffs: jnp.ndarray     # (2, n-1, 2) Path.ppdd.c


def from_scipy_path(path) -> PathJax:
    """
    Build a PathJax snapshot from an existing (host-side) mbmadtrack.path.Path.

    Call this once on host after Track.load_track()/get_path(); the result holds
    only plain jnp arrays and is safe to close over inside jax.jit/jax.vmap.

    :param path: a mbmadtrack.path.Path instance (periodic or not).
    :return: PathJax snapshot of its spline coefficients.
    """
    pp = path.pp
    points = np.asarray(pp(pp.x), dtype=np.float32)
    return PathJax(
        breakpoints=jnp.asarray(pp.x, dtype=jnp.float32),
        points=jnp.asarray(points),
        coeffs=jnp.asarray(pp.c, dtype=jnp.float32),
        dcoeffs=jnp.asarray(path.ppd.c, dtype=jnp.float32),
        ddcoeffs=jnp.asarray(path.ppdd.c, dtype=jnp.float32),
    )


def eval_spline(coeffs: jnp.ndarray, breakpoints: jnp.ndarray, x, periodic: bool = False):
    """
    Evaluate a piecewise-polynomial (value, or one of its derivatives) at arc length x.

    :param coeffs: (order, n-1, dim) PPoly-style coefficients, highest power first.
    :param breakpoints: (n,) arc-length knots.
    :param x: scalar arc length to evaluate at (may lie outside the knot range).
    :param periodic: if True, x is wrapped modulo the track length before evaluation,
        matching CubicSpline(..., bc_type='periodic')'s extrapolate='periodic' behavior.
    :return: (dim,) interpolated value.
    """
    n = breakpoints.shape[0]
    if periodic:
        span = breakpoints[-1] - breakpoints[0]
        x = breakpoints[0] + jnp.mod(x - breakpoints[0], span)
    idx = jnp.clip(jnp.searchsorted(breakpoints, x, side='right') - 1, 0, n - 2)
    dx = x - breakpoints[idx]
    order = coeffs.shape[0]
    y = coeffs[0, idx]
    for k in range(1, order):
        y = y * dx + coeffs[k, idx]
    return y


def _wrap_idx(idx, n):
    idx = jnp.where(idx < 0, idx + n - 1, idx)
    idx = jnp.where(idx >= n, idx - (n - 1), idx)
    return idx


def _golden_section_minimize(f, lower, upper, iters=32):
    """Fixed-iteration golden-section search, standing in for scipy.optimize.minimize_scalar
    (which relies on host-only, dynamic-length iteration and is not jit-traceable)."""
    gr = (jnp.sqrt(5.0) - 1.0) / 2.0

    def body(_, carry):
        a, b = carry
        c = b - gr * (b - a)
        d = a + gr * (b - a)
        take_left = f(c) < f(d)
        return (jnp.where(take_left, a, c), jnp.where(take_left, d, b))

    a, b = jax.lax.fori_loop(0, iters, body, (lower, upper))
    return 0.5 * (a + b)


def closest_point(path_jax: PathJax, s, periodic: bool, refine_iters: int = 32):
    """
    Find the arc length of the closest point on the path to position s.

    jit/vmap-safe reimplementation of Path.get_closest_point(): a coarse argmin
    over the knot points, followed by a bounded golden-section refinement (in
    place of SciPy's minimize_scalar) between the two closest neighboring knots.

    :param path_jax: PathJax snapshot (see from_scipy_path).
    :param s: (2,) position to project onto the path.
    :param periodic: whether the path is a closed loop (static, matches Path.periodic).
    :param refine_iters: number of golden-section iterations for the refinement step.
    :return: arc length (scalar) of the closest point.
    """
    n = path_jax.breakpoints.shape[0]
    distances = jnp.linalg.norm(path_jax.points - s, axis=1)
    idx_min1 = jnp.argmin(distances)

    if periodic:
        idx_min2 = _wrap_idx(idx_min1 - 1, n)
        idx_min3 = _wrap_idx(idx_min1 + 1, n)
        idx_min2 = jnp.where(distances[idx_min2] > distances[idx_min3], idx_min3, idx_min2)
        seam_a = (idx_min1 == 0) & (idx_min2 == n - 2)
        seam_b = (idx_min1 == n - 1) & (idx_min2 == 1)
        idx_lower = jnp.where(seam_a, n - 2, jnp.where(seam_b, 0, jnp.minimum(idx_min1, idx_min2)))
        idx_upper = jnp.where(seam_a, n - 1, jnp.where(seam_b, 1, jnp.maximum(idx_min1, idx_min2)))
    else:
        idx_min2 = jnp.clip(idx_min1 - 1, 0, n - 1)
        idx_min3 = jnp.clip(idx_min1 + 1, 0, n - 1)
        use_upper = distances[idx_min3] < distances[idx_min2]
        at_start = idx_min1 == 0
        at_end = idx_min1 == n - 1
        idx_lower = jnp.where(at_start, 0, jnp.where(at_end, n - 2, jnp.where(use_upper, idx_min1, idx_min1 - 1)))
        idx_upper = jnp.where(at_start, 1, jnp.where(at_end, n - 1, jnp.where(use_upper, idx_min1 + 1, idx_min1)))

    lower = path_jax.breakpoints[idx_lower]
    upper = path_jax.breakpoints[idx_upper]

    def sq_dist(x):
        pt = eval_spline(path_jax.coeffs, path_jax.breakpoints, x)
        return jnp.sum((pt - s) ** 2)

    return _golden_section_minimize(sq_dist, lower, upper, iters=refine_iters)
