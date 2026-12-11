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
    ,launch_ros.actions.Node(package='mbmadspinnaker', executable='cameranode', output='screen', namespace='/mad/camera0'
                                ,remappings = [ ( '/diagnostics', 'diagnostics' ) ]
                                #,parameters = [ { 'cameraSerial': 16466770 } ]
                                ,parameters = [ { 'cameraSerial': 18379224, 'gain': 18.0 } ]
                                #,parameters=[ { 'gain': 18.0 } ]
                                )

    ,launch_ros.actions.Node(package='mbmadspinnaker', executable='cameranode', output='screen', namespace='/mad/camera1'
                                ,remappings = [ ( '/diagnostics', 'diagnostics' ) ]
                                ,parameters = [ { 'cameraSerial': 16466770, 'gain': 18.0 } ]
                                )


    ,launch_ros.actions.Node(package='mbmadvision', executable='visionnode', output='screen', namespace='/mad/vision0'
                             ,remappings = [ ( '/diagnostics', 'diagnostics' ) ]
           , parameters=[ { 'markerNWxPixels': 136.0 }
                                           ,{ 'markerNWyPixels': 99.0 }
                                           ,{ 'markerSExPixels': 1120.0 }
                                           ,{ 'markerSEyPixels': 924.0 } ]
                        )

    ,launch_ros.actions.Node(package='mbmadvision', executable='visionnode', output='screen', namespace='/mad/vision1'
                             ,remappings = [ ( '/diagnostics', 'diagnostics' ) ]
           , parameters=[ { 'markerNWxPixels': 146.0 }
                                           ,{ 'markerNWyPixels': 38.0 }
                                           ,{ 'markerSExPixels': 1131.0 }
                                           ,{ 'markerSEyPixels': 857.0 } ]
                        )

    ,launch_ros.actions.Node(package='mbmadlocate', executable='locatenode', output='screen', namespace='/mad/locate0'
                             ,remappings = [ ( '/diagnostics', 'diagnostics' ) ])

    ,launch_ros.actions.Node(package='mbmadlocate', executable='locatenode', output='screen', namespace='/mad/locate1'
                             ,remappings = [ ( '/diagnostics', 'diagnostics' ) ])

    ,launch_ros.actions.Node(package='mbmadrc', executable='rcnode', output='screen'
                             ,remappings = [ ( '/diagnostics', 'diagnostics' ) ])

    ,launch_ros.actions.Node(package='mbmadcar', executable='cardisplaynode', namespace='/mad/car0/channel0', output='screen'
                             ,parameters = [ { 'colorRGB': [ 1.0, 1.0, 1.0 ] }
                            ])

    ,launch_ros.actions.Node(package='mbmadcar', executable='cardisplaynode', namespace='/mad/car1/channel0', output='screen'
                             ,parameters = [ { 'colorRGB': [ 0.0, 0.0, 1.0 ] }
                            ])

    ,launch_ros.actions.Node(package='mbmadcar', executable='cardisplaynode', namespace='/mad/car0/channel1', output='screen'
                             ,parameters = [ { 'colorRGB': [ 1.0, 1.0, 1.0 ] }
                            ])

    ,launch_ros.actions.Node(package='mbmadcar', executable='cardisplaynode', namespace='/mad/car1/channel1', output='screen'
                             ,parameters = [ { 'colorRGB': [ 0.0, 0.0, 1.0 ] }
                            ])

    ,launch_ros.actions.Node(package='p01_car0_ft', executable='p01_car0_ft', namespace='/mad/car0', output='screen'
                            ,remappings = [ ( '/diagnostics', 'diagnostics' ) ])

    ,launch_ros.actions.Node(package='p02_car0_ft', executable='p02_car0_ft', namespace='/mad/car0', output='screen'
                            ,remappings = [ ( '/diagnostics', 'diagnostics' ) ])

    ,launch_ros.actions.Node(package='c01_car0_ft', executable='c01_car0_ft', namespace='/mad/car0', output='screen'
                            ,remappings = [ ( '/diagnostics', 'diagnostics' ) ])

    ,launch_ros.actions.Node(package='c02_car0_ft', executable='c02_car0_ft', namespace='/mad/car0', output='screen'
                            ,remappings = [ ( '/diagnostics', 'diagnostics' ) ])

    ,launch_ros.actions.Node(package='sup01_car0', executable='sup01_car0' , namespace='/mad/car0', output='screen'
                            ,remappings = [ ( '/diagnostics', 'diagnostics' ) ])

    ,launch_ros.actions.Node(package='sup02_car0', executable='sup02_car0' , namespace='/mad/car0', output='screen'
                            ,remappings = [ ( '/diagnostics', 'diagnostics' ) ])

    ,launch_ros.actions.Node(package='gate0', executable='gate0' , namespace='/mad/car0', output='screen'
                            ,remappings = [ ( '/diagnostics', 'diagnostics' ) ])

    ,launch_ros.actions.Node(package='gate1', executable='gate1' , namespace='/mad/car0', output='screen'
                            ,remappings = [ ( '/diagnostics', 'diagnostics' ) ])

    ,launch_ros.actions.Node(package='c01_car1', executable='c01_car1', namespace='/mad/car1', output='screen'
                            ,remappings = [ ( '/diagnostics', 'diagnostics' ) ])

    ,launch_ros.actions.Node(package='p01_car1', executable='p01_car1', namespace='/mad/car1', output='screen'
                            ,remappings = [ ( '/diagnostics', 'diagnostics' ) ])
  ])

