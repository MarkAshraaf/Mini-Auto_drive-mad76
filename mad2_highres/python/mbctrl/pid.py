#!/usr/bin/env python3

#
# @brief PID controller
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

class Pid:
    def __init__(self, kr=0.0, Ti=0.0, Td=0.0, umin=-1.0, umax=1.0, udeadneg=0.0, udeadpos=0.0, dt=0.01):
        self.kr = kr
        self.Ti = Ti
        self.Td = Td
        self.umin = umin
        self.umax = umax
        self.udeadneg = udeadneg
        self.udeadpos = udeadpos
        self.dt = dt
        self.ui = 0.0
        self.windup = False
        self.emk1 = 0.0

    def step(self, e):
        if not self.windup:
            self.ui += e * self.dt / self.Ti # backward differences
        ud = self.Td * (e - self.emk1) / self.dt
        u = self.kr * (e + self.ui + ud)
        if u > 0.0:
            u += self.udeadpos
        elif u < 0.0:
            u += self.udeadneg
        if u < self.umin:
            u = self.umin
            self.windup = True
        elif u > self.umax:
            u = self.umax
            self.windup = True
        else:
            self.windup = False
        self.emk1 = e
        return u