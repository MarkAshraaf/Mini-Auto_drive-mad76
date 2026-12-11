#!/bin/bash

DIRS="c01_car0 \
c01_car0_ft \
c01_car1 \
c02_car0_ft \
c07_car0 \
c11_car0 \
gate0 \
gate1 \
l01 \
l01_ft \
l02_ft \
mbmadbehavior \
mbmadfrenetplanner \
mbmadlocateekf \
mbmadlocatesmc \
mbmadlocatesmcfpga \
mbmadlocatesmcocl \
mbmadlocatesmcsycl \
mbmadpoly5 \
mbmadpoly5gpu \
mbmadrc \
mbmadrecorder \
mbmadspinnaker \
mbmadvision \
mbmadvisionswitch \
mbtestlatency \
mbtestsystem \
p01_car0 \
p01_car0_ft \
p01_car1 \
p02_car0_ft \
rust \
sup01_car0 \
sup01 \
sup02_car0 \
v01 \
v01_ft"

for d in $DIRS; do
	touch src/$d/COLCON_IGNORE
done

exit 0
