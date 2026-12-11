import os
from launch import LaunchDescription
import launch_ros.actions
from ament_index_python.packages import get_package_share_directory
from launch_ros.substitutions import FindPackage
 
def generate_launch_description():
  return LaunchDescription([
   launch_ros.actions.Node(package='mbmadspinnaker', node_executable='cameranode', output='screen', node_namespace='/mad/camera0'
                           ,parameters = [ { 'cameraSerial': 18379224 } ]
                           ,remappings = [ ( '/diagnostics', 'diagnostics' ) ]
                           ),
    launch_ros.actions.Node(package='mbmadspinnaker', node_executable='cameranode', output='screen', node_namespace='/mad/camera1'
                           ,remappings = [ ( '/diagnostics', 'diagnostics' ) ]
                           ,parameters=[ { 'cameraSerial': 16466770 } ]
                           ),

    launch_ros.actions.Node(package='mbmadvision', node_executable='visionnode', output='screen', node_namespace='/mad/vision0'
                           ,remappings=[
                                      ( '/diagnostics', 'diagnostics' ),
                                      ('/mad/camera/image', '/mad/camera0/image'),
                                      ('/mad/camera/cameranode/describe_parameters', '/mad/camera0/cameranode/describe_parameters'),
                                      ('/mad/camera/cameranode/get_parameter_types', '/mad/camera0/cameranode/get_parameter_types'),
                                      ('/mad/camera/cameranode/get_parameters', '/mad/camera0/cameranode/get_parameters'),
                                      ('/mad/camera/cameranode/list_parameters', '/mad/camera0/cameranode/list_parameters'),
                                      ('/mad/camera/cameranode/set_parameters', '/mad/camera0/cameranode/set_parameters'),
                                      ('/mad/camera/cameranode/set_parameters_atomically', '/mad/camera0/cameranode/set_parameters_atomically')
                                      ]
                           )
    ,launch_ros.actions.Node(package='mbmadvision', node_executable='visionnode', output='screen', node_namespace='/mad/vision1'
                            ,parameters=[ { 'markerNWxPixels': 146.0 }
                                        ,{ 'markerNWyPixels': 38.0 }
                                        ,{ 'markerSExPixels': 1131.0 }
                                        ,{ 'markerSEyPixels': 857.0 } ]
                            ,remappings=[
                                      ( '/diagnostics', 'diagnostics' ),
                                      ('/mad/camera/image', '/mad/camera1/image'),
                                      ('/mad/camera/cameranode/describe_parameters', '/mad/camera1/cameranode/describe_parameters'),
                                      ('/mad/camera/cameranode/get_parameter_types', '/mad/camera1/cameranode/get_parameter_types'),
                                      ('/mad/camera/cameranode/get_parameters', '/mad/camera1/cameranode/get_parameters'),
                                      ('/mad/camera/cameranode/list_parameters', '/mad/camera1/cameranode/list_parameters'),
                                      ('/mad/camera/cameranode/set_parameters', '/mad/camera1/cameranode/set_parameters'),
                                      ('/mad/camera/cameranode/set_parameters_atomically', '/mad/camera1/cameranode/set_parameters_atomically')
                                      ]
                            )
     ,launch_ros.actions.Node(package='mbmadvisionswitch', node_executable='visionswitchnode', output='screen'
                            ,remappings=[( '/diagnostics', 'diagnostics' )]
                             )
     ])


