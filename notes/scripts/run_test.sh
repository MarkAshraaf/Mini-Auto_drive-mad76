#!/bin/bash
source ~/src/mad2/mad_ws/install/setup.bash; export ROS_DOMAIN_ID=221
taskset -c 0 ros2 run camera_ros camera_node --ros-args -r __ns:=/mad -r __node:=camera \
  -p FrameDurationLimits:="[25000,25000]" -p role:=viewfinder -p width:=800 -p height:=600 \
  -p format:=XBGR8888 -p ExposureTimeMode:=1 -p ExposureTime:=2000 -p AnalogueGainMode:=1 -p AnalogueGain:=6.0 &
until ros2 topic list | grep -q /mad/camera/image_raw; do sleep 1; done
ros2 param set /mad/camera ExposureTime 2000
taskset -c 1,2 ros2 run mbmadvisionaruco visionnode --ros-args -r __node:=vision \
  -p Undistort:=false -p DisplayImage:=false -p HeightCompensation:="[0.0,0.0,0.0,0.0]" -r /diagnostics:=diagnostics &
wait
