#!/usr/bin/env python3

#
# MAD76 Car Parameters
#
# Copyright (C) 2024, Frank Traenkle
# frank.traenkle@hs-heilbronn.de
#

from dataclasses import dataclass, field
import numpy as np

# car parameters for TurboRacing 1:76 Mini Cooper
@dataclass
class CarParameters:
    dt: np.float32 = field(default=np.float32(25e-3)) # vision and control sampling time [ s ] 
    l: np.float32 = field(default=np.float32(32.5e-3)) # wheel base [ m ]
    lr: np.float32 = field(default=np.float32(16.25e-3)) # distance from CoG to rear axle [ m ]
    lf: np.float32 = field(default=np.float32(16.25e-3)) # distance from CoG to front axle [ m ]
    m: np.float32 = field(default=np.float32(13e-3)) # mass [ kg ]
    J: np.float32 = field(default=np.float32(3e-6)) # moment of inertia w.r.t. CoG [ kg m^2 ]
    # car0 
    deltan_max: np.float32 = field(default=np.float32(0.93)) # normalized delta max [ rad ]    
    delta_max: np.float32 = field(default=np.float32(22.0 / 180.0 * np.pi)) # delta max [ rad ]
    deltan_min: np.float32 = field(default=np.float32(-0.93)) # normalized delta max [ rad ]    
    delta_min: np.float32 = field(default=np.float32(-22.0 / 180.0 * np.pi)) # delta max [ rad ]
    # car1 
    # deltan_max: np.float32 = field(default=np.float32(0.93)) # normalized delta max [ rad ]    
    # delta_max: np.float32 = field(default=np.float32(21.3 / 180.0 * np.pi)) # delta max [ rad ]
    # deltan_min: np.float32 = field(default=np.float32(-0.93)) # normalized delta max [ rad ]    
    # delta_min: np.float32 = field(default=np.float32(-23.0 / 180.0 * np.pi)) # delta max [ rad ]
    

    # car0 left turn
    # EG= 0.01266670534240581 B= 0.05796164486588946
    # cf= 0.09203103304931323  cr= 0.11214312580806955

    # car0 right turn
    # EG= 0.013325871019517675 B= 0.05503500784765166
    # cf= 0.09508362297196488  cr= 0.1181066431430598

    # car1 left turn
    # EG= 0.02717260899373439 B= 0.04606233243222055
    # cf= 0.08875544795526316  cr= 0.1411131327707441

    # car1 right turn
    # EG= 0.019026754771599007 B= 0.05354583709998134
    # cf= 0.0895654938677133  cr= 0.12139132347676669
    
    _singleton = None
    
    def __new__(cls, *args, **kwargs):
        if cls._singleton is None:
            cls._singleton = super(CarParameters, cls).__new__(cls)
        return cls._singleton

