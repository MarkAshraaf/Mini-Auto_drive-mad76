from launch import LaunchDescription
import launch_ros.actions
 
def generate_launch_description():
    return LaunchDescription([
        launch_ros.actions.Node(
            package='mbtestlatency', node_executable='sender', output='screen'),
        launch_ros.actions.Node(
            package='mbtestlatency', node_executable='receiver', output='screen')
    ])
