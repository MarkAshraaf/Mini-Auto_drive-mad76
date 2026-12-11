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

    launch_ros.actions.Node(package='mbmadspinnaker', executable='cameranode', output='screen', namespace='/mad/camera1'
                                ,remappings = [ ( '/diagnostics', 'diagnostics' ) ]
                                ,parameters = [ { 'cameraSerial': 16466770, 'gain': 18.0 } ]
                                )

    ,launch_ros.actions.Node(package='mbmadvision', executable='visionnode', output='screen', namespace='/mad/vision1'
                             ,remappings = [ ( '/diagnostics', 'diagnostics' ) ]
           , parameters=[ { 'markerNWxPixels': 146.0 }
                                           ,{ 'markerNWyPixels': 38.0 }
                                           ,{ 'markerSExPixels': 1131.0 }
                                           ,{ 'markerSEyPixels': 857.0 } ]
                        )

    ,launch_ros.actions.Node(package='mbmadlocate', executable='locatenode', output='screen', namespace='/mad/locate1'
                             ,remappings = [ ( '/diagnostics', 'diagnostics' ) ])

    ,launch_ros.actions.Node(package='mbmadcar', executable='cardisplaynode', namespace='/mad/car0/channel1', output='screen'
                             ,parameters = [ { 'colorRGB': [ 1.0, 1.0, 1.0 ] }
                            ])

    ,launch_ros.actions.Node(package='mbmadcar', executable='cardisplaynode', namespace='/mad/car1/channel1', output='screen'
                             ,parameters = [ { 'colorRGB': [ 0.0, 0.0, 1.0 ] }
                            ])

    ,launch_ros.actions.Node(package='c02_car0_ft', executable='c02_car0_ft', namespace='/mad/car0', output='screen'
                            ,remappings = [ ( '/diagnostics', 'diagnostics' ) ])

    ,launch_ros.actions.Node(package='p02_car0_ft', executable='p02_car0_ft', namespace='/mad/car0', output='screen'
                            ,remappings = [ ( '/diagnostics', 'diagnostics' ) ])

    ,launch_ros.actions.Node(package='sup02_car0', executable='sup02_car0' , namespace='/mad/car0', output='screen'
                            ,remappings = [ ( '/diagnostics', 'diagnostics' ) ])

    ,launch_ros.actions.Node(package='gate1', executable='gate1' , namespace='/mad/car0', output='screen'
                            ,remappings = [ ( '/diagnostics', 'diagnostics' ) ])

  ])

