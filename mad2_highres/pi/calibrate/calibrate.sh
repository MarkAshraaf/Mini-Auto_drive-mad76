#!/bin/bash

build/create_board_charuco -d=0 -w=7 -h=5 -ml=500 -sl=800 board.jpg
build/create_board -w=10 -h=5 -d=0 -l=200 -s=50 markers.jpg

ros2 run camera_calibration cameracalibrator --pattern=charuco --size 7x5 --square 0.036 --charuco_marker_size 0.022 --aruco_dict '4x4_50' image:=/camera/image_raw camera:=/camera

