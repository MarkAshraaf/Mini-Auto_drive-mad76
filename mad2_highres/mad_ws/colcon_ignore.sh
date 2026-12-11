#!/bin/bash

DIRS="mbmadbehavior mbmadlocateekf mbmadvisioncolor mbmadfrenetplanner mbmadraspicam mbmadpoly5gpu mbmadvisionswitch mbmadlocatesmc mbmadlocatesmcsycl mbmadlocatesmcfpga mbmadrecorder mbtestlatency mbtestsystem mbmadlocatesmcocl rust sup01 sup01_car0 sup02_car0 c01_car0_ft  c02_car0_ft  l01_ft  l02_ft  p01_car0_ft  p02_car0_ft v01_ft gate0 gate1"

for d in $DIRS; do
	touch src/$d/COLCON_IGNORE
done

exit 0
