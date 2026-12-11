#!/bin/bash

source /opt/ros/galactic/setup.bash
colcon build --symlink-install --cmake-args -DCMAKE_BUILD_TYPE=Release -DCMAKE_BUILD_FLAGS="-lpthread"
source install/setup.bash