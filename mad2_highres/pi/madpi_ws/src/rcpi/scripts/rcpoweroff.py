#!/usr/bin/env python3

"""
rcpoweroff.py
---------

Switch off power for all RCs.

Copyright (C) 2025, Frank Traenkle, Hochschule Heilbronn
 
This file is part of MAD.
MAD is free software: you can redistribute it and/or modify it under the terms 
of the GNU General Public License as published by the Free Software Foundation,
either version 3 of the License, or (at your option) any later version.
MAD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY 
without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
See the GNU General Public License for more details.
You should have received a copy of the GNU General Public License along with MAD.
If not, see <https://www.gnu.org/licenses/>.
"""

import sys
import mbmadrclib as rc

if __name__ == "__main__":
    rc.initialize_gpio()

    for carid in range(rc.CAR_CNT):
        # switch off power for each car
        rc.switchoff_rcpower(carid)
    
    # exit cleanly
    sys.exit(0)