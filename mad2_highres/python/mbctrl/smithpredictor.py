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

from collections import deque

class SmithPredictor:
    def __init__(self, d: int, b1: float, a1: float):
        self.b1 = float(b1)
        self.a1 = float(a1)
        self.ykm1 = 0.0
        self.y_queue = deque([0.0] * d)

    def step(self, ukm1: float) -> float:
        # yk = b1 * ukm1 + a1 * ykm1
        yk = self.b1 * ukm1 + self.a1 * self.ykm1
        self.ykm1 = yk

        # delayed output from the queue
        y_delayed = self.y_queue[-1]
        self.y_queue.pop()
        self.y_queue.appendleft(yk)

        # loopback signal
        return yk - y_delayed
    