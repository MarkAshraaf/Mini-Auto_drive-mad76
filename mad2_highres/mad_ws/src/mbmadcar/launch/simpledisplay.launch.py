#!/usr/bin/env python3

import os
from launch import LaunchDescription
import launch_ros.actions
from ament_index_python.packages import get_package_share_directory
from launch_ros.substitutions import FindPackage
 
def generate_launch_description():
  args = '-d' + os.path.join(get_package_share_directory('mbmadcar'), 'data', 'track.rviz')
  return LaunchDescription([
    launch_ros.actions.Node(package='rviz2', node_executable='rviz2', output='screen', arguments=[args])
    ,launch_ros.actions.Node(package='mbmadcar', node_executable='cardisplaynode', node_namespace='/mad/car0', output='screen'
     ,parameters = [ { 'colorRGB': [ 0.8, 0.8, 0.8 ] } ] )
  ])
