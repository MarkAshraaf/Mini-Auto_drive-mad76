import os
from launch import LaunchDescription
import launch_ros.actions
from ament_index_python.packages import get_package_share_directory
from launch_ros.substitutions import FindPackage
 
def generate_launch_description():
  return LaunchDescription([
   launch_ros.actions.Node(package='mbmadspinnaker', node_executable='cameranode', output='screen'
                           ,remappings = [ ( '/diagnostics', 'diagnostics' ) ]
                           ,parameters = [ { 'cameraSerial': 16466770 } ]
                          )
   ,launch_ros.actions.Node(package='mbmadvision', node_executable='visionnode', output='screen'
                           ,remappings = [ ( '/diagnostics', 'diagnostics' ) ]
                           ,parameters = [ { 'markerNWxPixels': 146.0 }
                                          ,{ 'markerNWyPixels': 38.0 }
                                          ,{ 'markerSExPixels': 1131.0 }
                                          ,{ 'markerSEyPixels': 857.0 } ]
   )
  ])
