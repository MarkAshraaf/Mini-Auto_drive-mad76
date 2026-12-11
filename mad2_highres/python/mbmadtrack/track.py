#!/usr/bin/env python3

#
# @brief Track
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

import os
from contourpy import LineType
import yaml
import numpy as np
import mujoco
import mujoco.viewer
from scipy.interpolate import CubicSpline
from mbmadtrack.trackparameters import TrackParameters as p
from mbmadtrack.path import Path

class Track:
    class LineType:
        LEFT = 0
        RIGHT = 1
        OPT = 2

    def __init__(self):
        self.line_points = None
        self.right_points = None
        self._opt_points = None
        self.center_path = None

    def load_track(self, track_file):
        """
        Load the left and right curb points from a ROS2 parameter YAML file
        (e.g. trackparams.yaml), with sl1/sl2 the x/y coordinates of the left
        curb and sr1/sr2 the x/y coordinates of the right curb.

        :param track_file: Path to the track YAML file.
        """
        with open(os.path.expanduser(track_file), 'r') as f:
            params = yaml.safe_load(f)
        data = next(iter(params.values()))['ros__parameters']
        self.left_points = np.column_stack((data['sl1'], data['sl2'])).astype(np.float32)
        self.right_points = np.column_stack((data['sr1'], data['sr2'])).astype(np.float32)
        self._opt_points = np.column_stack((data['sopt1'], data['sopt2'])).astype(np.float32)
        self.left_path = self.get_path(alpha=1.0)
        self.right_path = self.get_path(alpha=0.0)
        self.center_path = self.get_path(alpha=0.5)

    def get_path(self, alpha=0.5):
        """
        Compute cubic spline interpolations for the left and right curb lines.

        :param alpha: Smoothing factor for the spline (0 < alpha <= 1).
        :return: Tuple of (left_spline, right_spline) where each is a CubicSpline object.
        """
        if self.left_points is None or self.right_points is None:
            raise ValueError("Track points not loaded. Call load_track() first.")

        if alpha < 0.0:
            s = self._opt_points            
        else:
            s = alpha * self.left_points + (1 - alpha) * self.right_points
                    
        x = [ 0.0 ]
        for i in range(len(s)-1):
            x.append(np.sqrt((s[i+1,0] - s[i,0])**2 + (s[i+1,1] - s[i,1])**2) + x[i])
        # spline at non-equidistant points
        pp = CubicSpline(x, s, bc_type='periodic')
        # new spline at equidistant points
        newx = np.linspace(0.0, x[-1], len(x))
        news = pp(newx)
        path = Path(newx, news, periodic=True)
        return path

    def get_next_points(self, s, curb=LineType.LEFT, num_points=20):
        """
        Get the next points on the spline starting from position s.

        :param s: Starting point on the track.
        :param num_points: Number of points to return.
        :return: List of points on the spline.
        """
        if curb == self.LineType.LEFT:
            points = self.left_points
        elif curb == self.LineType.RIGHT:
            points = self.right_points
        elif curb == LineType.OPT:
            points = self._opt_points
        else:
            raise ValueError("Invalid curb value. Use LineType.LEFT, LineType.RIGHT, or LineType.OPT.")
        n = len(points)
        distances = np.linalg.norm(points - s, axis=1)
        idx_min = np.argmin(distances) # closest idx
        idx_range = np.arange(idx_min, idx_min + num_points) % (n - 1)  # wrap around if periodic

        return points[idx_range]
         

    def render_line(self, points, viewer=None, color=[1.0, 1.0, 1.0, 1.0]):
        """
        Draw a line into a mujoco viewer.

        :param points: List of points to render.
        :param viewer: An already-open mujoco passive viewer to draw into, shared
            e.g. with render(). If None, a new viewer is opened and owned
            exclusively by this call until it is closed.
        :param num_points: Number of points to sample along the spline for rendering.
        :param color: RGBA color for the spline line.
        """
        if viewer is not None:
            self._add_polyline(viewer.user_scn, points, color)
            self._add_points(viewer.user_scn, points, color)
            return

    def render(self, viewer=None):
        """
        Draw the left and right curb lines (and the optimal line, if loaded)
        into a mujoco viewer, viewed from directly above (2D top-down view).

        :param viewer: An already-open mujoco passive viewer to draw into, shared
            e.g. with render_spline(). If None, a new viewer is opened and owned
            exclusively by this call until it is closed.
        """
        lines = [(self.left_points, [0.0, 1.0, 0.0, 1.0]),
                 (self.right_points, [1.0, 0.0, 0.0, 1.0]),
                 (self._opt_points, [0.0, 0.0, 1.0, 1.0])]
           
        if viewer is not None:
            for pts, rgba in lines:
                if pts is not None:
                    self.render_line(pts, viewer=viewer, color=rgba)

    def open_viewer(self):
        """Launch a mujoco passive viewer with a top-down camera framing the given points."""
        points = np.vstack((self.left_points, self.right_points))            
        model = mujoco.MjModel.from_xml_string('<mujoco/>')
        data = mujoco.MjData(model)
        viewer = mujoco.viewer.launch_passive(model, data)
        center = points.mean(axis=0)
        extent = np.max(np.linalg.norm(points - center, axis=1))
        viewer.cam.lookat[:] = [center[0], center[1], 0.0]
        viewer.cam.distance = 2.0 * extent
        viewer.cam.elevation = -90.0  # look straight down for a 2D top-down view
        viewer.cam.azimuth = 90.0
        return viewer

    def _add_polyline(self, scn, points, rgba, width=3.0, z=0.0):
        """Add line segments connecting consecutive (x, y) points to a mujoco scene."""
        for i in range(len(points) - 1):
            geom = scn.geoms[scn.ngeom]
            mujoco.mjv_initGeom(geom, mujoco.mjtGeom.mjGEOM_LINE, np.zeros(3),
                                 np.zeros(3), np.eye(3).flatten(), np.array(rgba, dtype=np.float32))
            p0 = np.array([points[i, 0], points[i, 1], z])
            p1 = np.array([points[i + 1, 0], points[i + 1, 1], z])
            mujoco.mjv_connector(geom, mujoco.mjtGeom.mjGEOM_LINE, width, p0, p1)
            scn.ngeom += 1

    def _add_points(self, scn, points, rgba, radius=0.005, z=0.0, width=1.5, segments=12):
        """Add a small non-filled circle outline (drawn as a line loop) at each waypoint."""
        angles = np.linspace(0.0, 2.0 * np.pi, segments + 1)
        ring = np.column_stack((radius * np.cos(angles), radius * np.sin(angles)))
        for i in range(len(points)):
            for j in range(segments):
                geom = scn.geoms[scn.ngeom]
                mujoco.mjv_initGeom(geom, mujoco.mjtGeom.mjGEOM_LINE, np.zeros(3),
                                     np.zeros(3), np.eye(3).flatten(), np.array(rgba, dtype=np.float32))
                p0 = np.array([points[i, 0] + ring[j, 0], points[i, 1] + ring[j, 1], z])
                p1 = np.array([points[i, 0] + ring[j + 1, 0], points[i, 1] + ring[j + 1, 1], z])
                mujoco.mjv_connector(geom, mujoco.mjtGeom.mjGEOM_LINE, width, p0, p1)
                scn.ngeom += 1

if __name__ == "__main__":
    track = Track()
    track.load_track("~/src/mad2/mad_ws/src/mbmadvisionaruco/data/trackparams.yaml")  # Replace with your actual track JSON file path
    path = track.get_path(alpha=0.5)
    with track.open_viewer() as viewer:
        while viewer.is_running():
            viewer.user_scn.ngeom = 0
            track.render(viewer)
            track.render_line(path.pp, viewer)
            viewer.sync()