#!/usr/bin/env python3


#
# @brief Vehicle dynamics model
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
import mujoco
from carparameters import CarParameters as p

class VehicleDynamics:
    def __init__(self, x0=None, delaysteps=int(round(p.Tt / p.dt)), carid=0):
        """
        Initialize the vehicle dynamics model with the initial state.
        
        :param x0: Initial state vector [v, s1, s2, psi]
        """

        self.cornersc = np.array([
            [-p.boxsize[0] * 0.5,  p.boxsize[0] * 0.5, p.boxsize[0] * 0.5, -p.boxsize[0] * 0.5],
            [-p.boxsize[1] * 0.5, -p.boxsize[1] * 0.5, p.boxsize[1] * 0.5, p.boxsize[1] * 0.5 ]
        ], dtype=np.float32)  # Car corners in car frame
        self.cornersi = np.zeros((2, 4), dtype=np.float32)  # Car corners in world frame, updated in step()
        self.Ric = np.array([[1.0, 0.0], [0.0, 1.0]], dtype=np.float32)  # Rotation from car to world frame
        self.xi = np.zeros((2, 1), dtype=np.float32)  # Car center in world frame, updated in step()
        self.rendercollision = False # collision flag for rendering

        self.carid = carid
        self.delaysteps = delaysteps  # Number of samples for action delay
        self.minorysteps = int(round(p.dt / p.dtsim))  # Number of minor simulation steps per control step
        if delaysteps > 0:
            self.u_fifo = np.zeros((delaysteps, 2), dtype=np.float32)  # FIFO buffer for delayed control inputs
        self.reset(x0)
        
    def reset(self, x0=None):
        """
        Reset the vehicle dynamics model to the initial state.
        
        :param x0: New initial state vector [v, s1, s2, psi]
        """
        if x0 is not None:
            self.x = np.array(x0, dtype=np.float32)
        else:
            self.x = np.zeros(4, dtype=np.float32)  # Default to zero state if no x0 provided
        self.t = 0.0  # Reset simulation time
        self._geom_id = None  # Scene geom index reserved for this car's box, set on first render()
        self._vel_geom_id = None  # Scene geom index reserved for this car's velocity vector, set on first render()
        if self.delaysteps > 0:
            self.u_fifo.fill(0.0)  # Clear the FIFO buffer for delayed control inputs      
        self._corners_update()  # Update car corners in world frame for collision detection
   
    def step(self, u):
        """
        Compute one simulation step
        
        :param u: Control input vector [un, deltan]
        :param dt: Time step [ s ]
        """
        # randomize the control input to simulate noise in the actuators
        u = np.array(u, dtype=np.float32)
        u += np.random.normal(0, (p.un_noise_std, p.deltan_noise_std), size=u.shape)  # Add Gaussian noise
        uclipped = np.clip(u, [p.un_min, p.deltan_min], [p.un_max, p.deltan_max])
        #print(f"VehicleDynamics.step: u={u}, uclipped={uclipped}, delaysteps={self.delaysteps}")
        if self.delaysteps > 0:
            udelayed = self.u_fifo[0, :]  # Get the oldest control input from the FIFO
            self.u_fifo = np.roll(self.u_fifo, -1, axis=0)
            self.u_fifo[-1, :] = uclipped  # Add the new control input to the FIFO
        else:
            udelayed = uclipped
        for _ in range(self.minorysteps):
            self.x = self._rk4(self.x, udelayed, p.dtsim)
        self.t += p.dt  # Update simulation time

        self._corners_update()  # Update car corners in world frame for collision detection

        return self.t

    def _corners_update(self):
        # Car center and corners in world frame
        cpsi = np.cos(self.x[3]);
        spsi = np.sin(self.x[3]);
        self.Ric = np.array([[cpsi, -spsi], [spsi, cpsi]], dtype=np.float32) # rotation car to world frame
        self.xi = np.array([ [ self.x[1] + p.lr * cpsi ],
                    [ self.x[2] + p.lr * spsi  ] ], dtype=np.float32) # car center in world frame
        self.cornersi = self.Ric @ self.cornersc + self.xi  # corners in world frame                                
                
    def ode(self, x, u):
        """
        Calculates the RHS of the state space model of the vehicle dynamics.
        
        :param x: State vector [v, s1, s2, psi]
        :param u: Control input vector [un, deltan]
        :return: Derivative of the state vector
        """
        d0 = p.kd0 + p.kd1 * np.abs(u[0] * u[1])
        if u[0] > d0:
            d = d0
        elif u[0] < -d0:
            d = -d0
        else:
            d = u[0]
        delta = u[1] * p.delta_max / p.deltan_max
        xd = np.array([
            (-x[0] + p.ku * (u[0] - d)) / p.T,
            x[0] * np.cos(x[3]),
            x[0] * np.sin(x[3]),
            x[0] / (p.l + p.EG * np.sign(x[0]) * x[0]**2) * np.tan(delta)
        ], dtype=np.float32)
        return xd

    def _rk4(self, x, u, dt):
        """
        Perform one step of the Runge-Kutta 4th order integration method.
        
        :param u: Control input vector [un, deltan]
        :param dt: Time step [ s ]
        :return: Updated state vector after time step dt
        """
        k1 = self.ode(x, u)
        k2 = self.ode(x + 0.5 * dt * k1, u)
        k3 = self.ode(x + 0.5 * dt * k2, u)
        k4 = self.ode(x + dt * k3, u)
        return x + dt * (k1 + 2*k2 + 2*k3 + k4) / 6.0

    def detect_collision(self, other):
        collision = self._collision_geometry(other)
        self.rendercollision = collision
        other.rendercollision = collision
        return collision

    def _collision_geometry(self, other):
        collision = True
        tolerance = np.float32(1e-6)
        axes = np.column_stack((self.Ric[:, 0], self.Ric[:, 1], other.Ric[:, 0], other.Ric[:, 1]))
        for axis in axes.T:
            self_projection = axis @ self.cornersi
            other_projection = axis @ other.cornersi
            if (np.max(self_projection) < np.min(other_projection) - tolerance
                    or np.max(other_projection) < np.min(self_projection) - tolerance):
                collision = False
                break
        return collision

    def render(self, viewer=None):
        """
        Render the vehicle in the given viewer.
        
        :param viewer: An already-open mujoco passive viewer to draw into.
        """
        # Render car as a box with the current position and orientation
        # The car's position is given by (s1, s2) and orientation by psi
        # The car's dimensions are given by p.boxsize

        if viewer is None:
            return

        size = np.asarray(p.boxsize, dtype=np.float64).reshape(-1)
        if size.size != 3:
            raise ValueError("p.boxsize must contain [length, width, height]")

        half_size = size / 2.0
        psi = float(self.x[3])
        c, s = np.cos(psi), np.sin(psi)
        rotation = np.array(
            [[c, -s, 0.0], [s, c, 0.0], [0.0, 0.0, 1.0]],
            dtype=np.float32,
        )
        base_position = np.array([self.x[1], self.x[2], 0.0], dtype=np.float32)
        position = base_position + rotation @ np.array([p.lr, 0.0, half_size[2]], dtype=np.float32)

        init_box = self._geom_id is None
        if init_box:
            self._geom_id = viewer.user_scn.ngeom
        viewer.user_scn.ngeom = max(viewer.user_scn.ngeom, self._geom_id + 1)

        geom = viewer.user_scn.geoms[self._geom_id]
        color = np.array(
            [1.0, 0.0, 0.0, 1.0]
            if self.rendercollision
            else p.boxcolors[self.carid],
            dtype=np.float32,
        )
        if init_box or geom.type != mujoco.mjtGeom.mjGEOM_BOX:
            mujoco.mjv_initGeom(
                geom,
                mujoco.mjtGeom.mjGEOM_BOX,
                half_size,
                position,
                rotation.flatten(),
                color,
            )
            geom.emission = 1.0  # self-illuminate: scene has no lights
        else:
            geom.pos[:] = position
            geom.mat[:] = rotation
        geom.rgba[:] = color

        # Velocity vector: starts at the car's position, points along heading self.x[3],
        # length proportional to speed self.x[0].
        vel_scale = 0.3  # arrow length per unit speed [ s ]
        start = np.array([self.x[1], self.x[2], p.boxsize[2]], dtype=np.float64)
        end = start + float(self.x[0]) * vel_scale * np.array([np.cos(psi), np.sin(psi), 0.0], dtype=np.float64)

        init_vel = self._vel_geom_id is None
        if init_vel:
            self._vel_geom_id = viewer.user_scn.ngeom
        viewer.user_scn.ngeom = max(viewer.user_scn.ngeom, self._vel_geom_id + 1)

        vel_geom = viewer.user_scn.geoms[self._vel_geom_id]
        if init_vel or vel_geom.type != mujoco.mjtGeom.mjGEOM_ARROW:
            mujoco.mjv_initGeom(
                vel_geom,
                mujoco.mjtGeom.mjGEOM_ARROW,
                np.zeros(3),
                np.zeros(3),
                np.eye(3).flatten(),
                np.array([1.0, 1.0, 0.0, 1.0], dtype=np.float32),
            )
            vel_geom.emission = 1.0  # self-illuminate: scene has no lights
        mujoco.mjv_connector(
            vel_geom,
            mujoco.mjtGeom.mjGEOM_ARROW,
            0.001,
            start,
            end,
        )
        