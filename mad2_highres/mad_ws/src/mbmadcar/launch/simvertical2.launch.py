# This Python file uses the following encoding: utf-8

# if__name__ == "__main__":
#     pass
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

    ,launch_ros.actions.Node(package='v01', executable='v01', output='screen'
                             ,remappings = [ ( '/diagnostics', 'diagnostics' ) ]
           , parameters=[ { 'markerNWxPixels': 146.0 }
                                           ,{ 'markerNWyPixels': 38.0 }
                                           ,{ 'markerSExPixels': 1131.0 }
                                           ,{ 'markerSEyPixels': 857.0 } ]
                        )

    ,launch_ros.actions.Node(package='l01', executable='l01', output='screen'
                             ,remappings = [ ( '/diagnostics', 'diagnostics' )
                             ])

    ,launch_ros.actions.Node(package='mbmadcar', executable='cardisplaynode', namespace='/mad/car0', output='screen'
                             ,parameters = [ { 'colorRGB': [ 1.0, 1.0, 1.0 ] }
                            ])

    ,launch_ros.actions.Node(package='mbmadcar', executable='cardisplaynode', namespace='/mad/car1', output='screen'
                             ,parameters = [ { 'colorRGB': [ 0.0, 0.0, 0.8 ] }
                            ])

    ,launch_ros.actions.Node(package='mbmadcar', executable='cardisplaynode', namespace='/mad/car2', output='screen'
                            ,parameters = [ { 'colorRGB': [ 0.0, 1.0, 0.0 ] }
                            ])


    ,launch_ros.actions.Node(package='mbmadcar', executable='carsimnode2', namespace='/mad/car0', output='screen'
                            ,parameters = [ { 'x0': [ 0.0, 1.3, 1.65, 3.14] } ]
                            ,remappings = [ ( '/diagnostics', 'diagnostics' ) ]
                            )

    ,launch_ros.actions.Node(package='mbmadcar', executable='carsimnode2', namespace='/mad/car1', output='screen'
                            ,parameters = [ { 'x0': [ 0.0, 1.3, 0.15, 0.0 ] }]
                            ,remappings = [ ( '/diagnostics', 'diagnostics' ) ]
                            )

    ,launch_ros.actions.Node(package='c01_car0', executable='c01_car0', namespace='/mad/car0', output='screen'
                            ,remappings = [ ( '/diagnostics', 'diagnostics' ) ])

    ,launch_ros.actions.Node(package='p01_car0', executable='p01_car0', namespace='/mad/car0', output='screen'
                            ,remappings = [ ( '/diagnostics', 'diagnostics' ) ])

    ,launch_ros.actions.Node(package='c01_car1', executable='c01_car1' , namespace='/mad/car1',  output='screen'
                           ,remappings = [ ( '/diagnostics', 'diagnostics' ) ])

    ,launch_ros.actions.Node(package='p01_car1', executable='p01_car1' , namespace='/mad/car1', output='screen'
                           ,remappings = [ ( '/diagnostics', 'diagnostics' ) ])
  ])
