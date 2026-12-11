#!/usr/bin/env python3

#
# @brief Vehicle dynamics parameters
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


from dataclasses import dataclass, field
import numpy as np

# car parameters for TurboRacing 1:76 Mini Cooper
@dataclass
class CarParameters:
    dt: np.float32 = field(default=np.float32(25e-3)) # vision and control sampling time [ s ]
    dtsim: np.float32 = field(default=np.float32(5e-3)) # simulation stepsize [ s ]
    l: np.float32 = field(default=np.float32(32.5e-3)) # wheel base [ m ]
    lr: np.float32 = field(default=np.float32(16.25e-3)) # distance from CoG to rear axle [ m ]
    lf: np.float32 = field(default=np.float32(16.25e-3)) # distance from CoG to front axle [ m ]
    EG: np.float32 = field(default=np.float32(0.02)) # understeering gradient [ s^2/m ]
    ku: np.float32 = field(default=np.float32(3.4)) # longitudinal PT1 gain [ m/s ]
    kd0: np.float32 = field(default=np.float32(0.04)) # breakaway torque [ 1 ]
    kd1: np.float32 = field(default=np.float32(0.15)) # cornering friction [ 1 ]
    T: np.float32 = field(default=np.float32(0.120)) # longitudinal PT1 time constant [ s ]
    Tt: np.float32 = field(default=np.float32(0.100)) # action delay [ s ]
    un_max: np.float32 = field(default=np.float32(0.2)) # normalized max motor signal [ 1 ]
    un_min: np.float32 = field(default=np.float32(-0.2)) # normalized min motor signal [ 1 ]
    deltan_max: np.float32 = field(default=np.float32(0.93)) # normalized max steering signal [ 1 ]        
    delta_max: np.float32 = field(default=np.float32(22.0 / 180.0 * np.pi)) # delta max [ rad ]
    deltan_min: np.float32 = field(default=np.float32(-0.93)) # normalized min steering signal [ 1 ]
    delta_min: np.float32 = field(default=np.float32(-22.0 / 180.0 * np.pi)) # delta max [ rad ]
    un_noise_std: np.float32 = field(default=np.float32(0.001)) # standard deviation of noise in the motor signal [ 1 ]
    deltan_noise_std: np.float32 = field(default=np.float32(0.02)) # standard deviation of noise in the steering signal [ 1 ]
    boxsize: tuple = field(default=(0.049, 0.022, 0.020)) # bounding box size [ m ]
    boxcolors: tuple = field(default=(( 1.0, 0.2, 0.0, 1.0 ), ( 0.8, 1.0, 0.0, 1.0 ), ( 0.0, 1.0, 0.0, 1.0 ), ( 0.0, 0.0, 1.0, 1.0 ))) # bounding box color [ RGB ]
    Tw_speed: np.float32 = field(default=np.float32(0.200)) # time constant speed control loop [ s ]
    Tw_lateral: np.float32 = field(default=np.float32(0.300)) # time constant lateral control loop [ s ]
    path_num_next_points: int = field(default=20) # number of next path points on curbs  [ 1 ]
    sac_tanh_factor: np.float32 = field(default=np.float32(1.1)) # action scaling for tanh compensation[ 1 ]
    reward_cxd_max: np.float32 = field(default=np.float32(5.0)) # max speed of center line point due to shortcuts [ m/s ]
    reward_offtrack_ey_soft: np.float32 = field(default=np.float32(0.0)) # off track limits [ m ]
    reward_offtrack_soft: np.float32 = field(default=np.float32(-1.0)) # reward for off-track driving [ 1 ]
    reward_offtrack_ey_hard: np.float32 = field(default=np.float32(10.0e-3)) # off track limits [ m ]
    reward_offtrack_hard: np.float32 = field(default=np.float32(-2.0)) # reward for off-track driving [ 1 ]
    reward_collision: np.float32 = field(default=np.float32(-2.0)) # reward for collision [ 1 ]
    pos_ex_max: np.float32 = field(default=np.float32(0.05)) # max longitudinal position error for reward [ m ]
    pos_ex_min: np.float32 = field(default=np.float32(-0.3)) # min longitudinal position error for reward [ m ]
    pos_ey_max: np.float32 = field(default=np.float32(0.3)) # max lateral postion error for reward [ m ]
    pos_epsi_max: np.float32 = field(default=np.float32(np.pi * 0.5)) # max angular position error for reward [ rad ]
    dist_other_max: np.float32 = field(default=np.float32(0.3)) # max distance to other cars for observation [ m ]

    _singleton = None
    
    def __new__(cls, *args, **kwargs):
        if cls._singleton is None:
            cls._singleton = super(CarParameters, cls).__new__(cls)
        return cls._singleton

