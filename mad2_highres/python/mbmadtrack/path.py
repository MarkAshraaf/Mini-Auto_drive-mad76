#!/usr/bin/env python3

#
# @brief Path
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

import numpy as np
from scipy.interpolate import CubicSpline
from scipy.optimize import minimize_scalar

class Path:
    def __init__(self, x, s, periodic=False):
        pp = CubicSpline(x, s, bc_type='periodic' if periodic else 'natural')
        self.points = s
        self.pp = pp  # CubicSpline object representing the path
        self.ppd = pp.derivative()  # First derivative of the spline
        self.ppdd = self.ppd.derivative()  # Second derivative of the spline
        self.dx = pp.x[1] - pp.x[0]  # Step size of arc length parameterization
        self.xe = pp.x[-1] # Total length of the path (arc length)
        self.periodic = periodic
        self.n = len(pp.x)  # Number of waypoints in the spline

    def get_closest_point(self, s):
        """
        Get the closest point (arc length) on spline for given position s.

        First finds a coarse estimate via argmin over a dense set of sampled
        points, then refines it with numeric optimization for high precision.

        :param s: point s on track.
        :param num_points: number of dense samples used for the coarse search.
        :return: arclength of the closest point on the spline.
        """
        distances = np.linalg.norm(self.pp(self.pp.x) - s, axis=1)
        idx_min1 = np.argmin(distances) # closest idx
        if self.periodic:
            # one of the two neighbors is the second closest point
            idx_min2 = self._wrap_idx(idx_min1 - 1)
            idx_min3 = self._wrap_idx(idx_min1 + 1)
            if distances[idx_min2] > distances[idx_min3]:
                idx_min2 = idx_min3
            if idx_min1 == 0 and idx_min2 == self.n - 2:
                idx_lower = self.n - 2
                idx_upper = self.n - 1
            elif idx_min1 == self.n - 1 and idx_min2 == 1:
                idx_lower = 0
                idx_upper = 1 
            else:
                idx_lower = min(idx_min1, idx_min2)
                idx_upper = max(idx_min1, idx_min2)
        else:
            if idx_min1 == 0:
                idx_lower = idx_min1
                idx_upper = idx_min1 + 1
            elif idx_min1 == self.n - 1:
                idx_lower = idx_min1 -1 
                idx_upper = idx_min1
            else:
                if distances[idx_min1 - 1] > distances[idx_min1 + 1]:
                    idx_lower = idx_min1
                    idx_upper = idx_min1 + 1
                else:
                    idx_lower = idx_min1 - 1
                    idx_upper = idx_min1
        
        # Refinement step: numeric optimization around the coarse estimate
        lower = self.pp.x[idx_lower]
        upper = self.pp.x[idx_upper]
        sq_dist = lambda arc_length: np.sum((self.pp(arc_length) - s) ** 2)
        result = minimize_scalar(sq_dist, bounds=(lower, upper), method='bounded')

        return result.x

    def pathreference(self, xref):
        """
        Compute the reference point on the path closest to the vehicle's current position.
        """
        # Find the closest point on the path to the vehicle's current position
        sref = self.pp(xref)
        sdref = self.ppd(xref)
        sddref = self.ppdd(xref)
        psiref = np.arctan2(sdref[1], sdref[0])
        kapparef = (sdref[0] * sddref[1] - sdref[1] * sddref[0]) / (sdref[0]**2 + sdref[1]**2)**1.5
        return sref, psiref, kapparef

    def transform_f2w(self, sf):
        """
        Transform one or more points from Fresnel coordinates to world coordinates.

        :param sf: Point(s) in Fresnel coordinates, shape (3,) or (N, 3)
        :return: Point(s) in world coordinates, same shape as sf
        """
        s, psi, _ = self.pathreference(sf[0])  # Get the reference point on the path
        sw = np.array([
                s[0] + sf[1] * (-np.sin(psi)),  # Adjust s based on lateral offset
                s[1] + sf[1] * np.cos(psi),
                psi + sf[2]
            ],
            dtype=np.float32
        )
        return sw

    
    def contourerror(self, carx, sref, psiref):
        """
        Compute the contouring error based on the vehicle's current state and the reference point on the path.
        """
        # Compute the contouring error
        e = np.array([carx[1] - sref[0], carx[2] - sref[1]])
        ey = -np.sin(psiref) * e[0] + np.cos(psiref) * e[1]
        epsi = carx[3] - psiref
        # wrap epsi to [-pi, pi]
        epsi = (epsi + np.pi) % (2 * np.pi) - np.pi
        return ey, epsi
        
    def reference_contourerror(self, carx):
        xref = self.get_closest_point(carx[1:3])
        sref, psiref, kapparef = self.pathreference(xref)
        ey, epsi = self.contourerror(carx, sref, psiref)
        return xref, sref, psiref, kapparef, ey, epsi
    
    def _wrap_idx(self, idx):
        """
        Wrap the idx to ensure it is within the valid range of the spline's x values.

        :param idx: The idx to wrap.
        :return: The wrapped idx.
        """
        if idx < 0:
            wrapped_idx = idx + self.n - 1
        elif idx >= self.n:
            wrapped_idx = idx - (self.n - 1)
        else:         
            wrapped_idx = idx
        return wrapped_idx    
    