#!/bin/sh

bins="subpub01 subpub02"

for b in $bins ; do
    ros2 run $b $b
done
