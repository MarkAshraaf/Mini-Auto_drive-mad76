#!/usr/bin/env python3

import os
from launch import LaunchDescription
import launch_ros.actions
from ament_index_python.packages import get_package_share_directory
from launch_ros.substitutions import FindPackage
 
def generate_launch_description():
  args = '-d' + os.path.join(get_package_share_directory('mbmadcar'), 'data', 'track.rviz')
  ocl_krnl_file = os.path.join(get_package_share_directory('mbmadlocatesmcocl'), 'src', 'Smc.cl')
  ocl_platform = 'Intel(R) OpenCL'       
  ocl_device = '12th Gen Intel(R) Core(TM) i7-12700K'
  return LaunchDescription([
    launch_ros.actions.Node(package='rviz2', executable='rviz2', output='screen', arguments=[args])
    ,launch_ros.actions.Node(package='mbmadtrack', executable='tracknode', output='screen')
    ,launch_ros.actions.Node(package='mbmadlocate', executable='locatenode', output='screen'
      ,remappings = [ ( '/diagnostics', 'diagnostics' ) ])
    ,launch_ros.actions.Node(package='mbmadcar', executable='visionsimnode', output='screen'
      ,remappings = [ ( '/diagnostics', 'diagnostics' ) ])
# car0
    ,launch_ros.actions.Node(package='mbmadcar', executable='carsimnode', namespace='/mad/car0', output='screen'
      ,parameters = [ { 'x0': [ 0.0, 0.4, 0.4, 0.0 ] }
    ])
    ,launch_ros.actions.Node(package='mbmadcar', executable='cardisplaynode', namespace='/mad/car0', output='screen'
      ,parameters = [ { 'colorRGB': [ 0.8, 0.8, 0.8 ] }
      ])
    ,launch_ros.actions.Node(package='mbmadcar', executable='carctrlnode', namespace='/mad/car0', output='screen'
      ,remappings = [ ( '/diagnostics', 'diagnostics' ) ])
    ,launch_ros.actions.Node(package='mbmadlocatesmcocl', executable='smcoclnode', namespace='/mad/locatesmc', output='screen'
      ,remappings = [ ( '/diagnostics', 'diagnostics' ) ], arguments=[ocl_krnl_file, ocl_platform, ocl_device])

  ])
