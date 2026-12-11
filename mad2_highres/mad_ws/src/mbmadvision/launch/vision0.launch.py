import os
from launch import LaunchDescription
import launch_ros.actions
from ament_index_python.packages import get_package_share_directory
from launch_ros.substitutions import FindPackage
 
def generate_launch_description():
  return LaunchDescription([
   launch_ros.actions.Node(package='mbmadspinnaker', node_executable='cameranode', output='screen'
                           ,remappings = [ ( '/diagnostics', 'diagnostics' ) ]
                           ,parameters = [ { 'cameraSerial': 18379224 } ]
                          )
   ,launch_ros.actions.Node(package='mbmadvision', node_executable='visionnode', output='screen'
                           ,remappings = [ ( '/diagnostics', 'diagnostics' ) ]
   )
  ])
