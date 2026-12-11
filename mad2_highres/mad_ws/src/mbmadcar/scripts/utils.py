#!/usr/bin/env python3

#
# MAD76 Car Parameters
#
# Copyright (C) 2024, Frank Traenkle
# frank.traenkle@hs-heilbronn.de
#

import numpy as np

def subtractAngles(a, b):
    d = (a - b) % (2.0 * np.pi)
    if d > np.pi:
      d = d - 2.0 * np.pi
    return d
