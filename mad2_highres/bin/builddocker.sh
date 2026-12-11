#!/bin/bash

rm -Rf mad_ws/install mad_ws/build
cd mad_ws
source /opt/ros/dashing/setup.bash
colcon build --cmake-args -DCMAKE_BUILD_TYPE=Release
cd ..
docker build -t ftraenkle/mad2 .
exit 0

# docker run -it --network host --ulimit rtprio=98 ftraenkle/mad2
# export ROS_DOMAIN_ID=220
# source /home/mad_ws/install/setup.bash
# ros2 launch mbmadcar simplectrl.launch.py
