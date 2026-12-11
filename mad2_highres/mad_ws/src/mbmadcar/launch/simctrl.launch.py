#!/usr/bin/env python3

import os
from launch import LaunchDescription
import launch_ros.actions
from ament_index_python.packages import get_package_share_directory
from launch_ros.substitutions import FindPackage
 
def generate_launch_description():
  args = '-d' + os.path.join(get_package_share_directory('mbmadcar'), 'data', 'track.rviz')
  return LaunchDescription([
    launch_ros.actions.Node(package='rviz2', executable='rviz2', output='screen', arguments=[args])
    ,launch_ros.actions.Node(package='mbmadtrack', executable='tracknode', output='screen')
    #,launch_ros.actions.Node(package='mbmadtrack', executable='tracknode_multilane_traffic_direction', output='screen')
    #,launch_ros.actions.Node(package='mbmadtrack', executable='tracknode_multilane_same_direction', output='screen')
    ,launch_ros.actions.Node(package='mbmadlocate', executable='locatenode', output='screen'
      ,remappings = [ ( '/diagnostics', 'diagnostics' ) ])
    #,launch_ros.actions.Node(package='mbmadlocateekf', executable='locatenode', output='screen'
    #  ,remappings = [ ( '/diagnostics', 'diagnostics' ) ])
    ,launch_ros.actions.Node(package='mbmadcar', executable='visionsimnode', output='screen'
      ,remappings = [ ( '/diagnostics', 'diagnostics' ) ])
# car0
    ,launch_ros.actions.Node(package='mbmadcar', executable='carsimnode', namespace='/mad/car0', output='screen'
    ,parameters = [ { 'x0': [ 0.0, 0.4, 0.4, 0.0 ] }
    ])
    ,launch_ros.actions.Node(package='mbmadcar', executable='cardisplaynode', namespace='/mad/car0', output='screen'
      ,parameters = [ { 'colorRGB': [ 0.8, 0.8, 0.8 ] }
      ])
#      ,launch_ros.actions.Node(package='mbmadcar_rust', executable='carctrl_rust_node', namespace='/mad/car0', output='screen'
#      ,remappings = [ ( '/diagnostics', 'diagnostics' ) ])
     ,launch_ros.actions.Node(package='mbmadcar', executable='carctrlnode', namespace='/mad/car0', output='screen'
       ,remappings = [ ( '/diagnostics', 'diagnostics' ) ])
    # ,launch_ros.actions.Node(package='c07_car0', executable='c07_car0', namespace='/mad/car0', output='screen'
      # ,remappings = [ ( '/diagnostics', 'diagnostics' ) ])
    #,launch_ros.actions.Node(package='c11_car0', executable='c11_car0', namespace='/mad/car0', output='screen'
    #  ,remappings = [ ( '/diagnostics', 'diagnostics' ) ])

#  ,launch_ros.actions.Node(package='mbmadbehavior', executable='localplannernode',  namespace='/mad/car0', output='screen'
#     ,remappings = [ ( '/diagnostics', 'diagnostics' ) ])
      #,parameters = [ { 'plannerType': 'frenet' } ])
#      ,launch_ros.actions.Node(package='mbmadpoly5', executable='localplannernode',  namespace='/mad/car0', output='screen'
#    ,remappings = [ ( '/diagnostics', 'diagnostics' ) ])
#    ,launch_ros.actions.Node(package='mbmadpoly5gpu', executable='localplannernode',  namespace='/mad/car0', output='screen'
#    ,remappings = [ ( '/diagnostics', 'diagnostics' ) ])
# car1
    # ,launch_ros.actions.Node(package='mbmadcar', executable='carsimnode', namespace='/mad/car1', output='screen'
    #    ,parameters = [ { 'x0': [ 0.0, 1.4, 0.2, 0.0 ] }
    #    ])
    # ,launch_ros.actions.Node(package='mbmadcar', executable='cardisplaynode', namespace='/mad/car1', output='screen'
    #   ,parameters = [ { 'x0': [ 0.0, 1.0, 0.3, 0.0 ] }, { 'colorRGB': [ 0.0, 0.2, 1.0 ] }
    #   ])
    #,launch_ros.actions.Node(package='mbmadcar', executable='carctrlnode', namespace='/mad/car1', output='screen'
    #  ,remappings = [ ( '/diagnostics', 'diagnostics' ) ])
#    ,launch_ros.actions.Node(package='mbmadbehavior', executable='localplannernode',  namespace='/mad/car1', output='screen'
#      ,remappings = [ ( '/diagnostics', 'diagnostics' ) ])
# particle filter
    # ,launch_ros.actions.Node(package='mbmadlocatesmc', executable='smcnode', output='screen'
    #  ,remappings = [ ( '/diagnostics', 'diagnostics' ) ])
  ])
