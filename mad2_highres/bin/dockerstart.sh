#!/bin/bash

launchf=$LAUNCH_FILE

export ROS_DOMAIN_ID=220
source install/setup.bash
#ros2 launch mbmadcar simplectrl2.launch.py
#ros2 launch mbmadcar locate.launch.py
ros2 launch mbmadcar $launchf

