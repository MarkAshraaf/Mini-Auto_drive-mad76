# This Python file uses the following encoding: utf-8

import os
import sys
import time
import unittest
import uuid

import launch
import launch_ros
import launch_ros.actions
import launch_testing.actions
import launch_testing_ros

import pytest

import rclpy

import std_msgs.msg

import mbmadmsgs.msg

#extra reffered to vision2.launch.py
from ament_index_python.packages import get_package_share_directory
from launch_ros.substitutions import FindPackage

def generate_test_description():
    # Normally, talker publishes on the 'chatter' topic and listener listens on the
    # 'chatter' topic, but we want to show how to use remappings to munge the data so we
    # will remap these topics when we launch the nodes and insert our own node that can
    # change the data as it passes through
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
                            , parameters=[ { 'markerNWxPixels': 146.0 }
                                          ,{ 'markerNWyPixels': 38.0 }
                                          ,{ 'markerSExPixels': 1131.0 }
                                          ,{ 'markerSEyPixels': 857.0 } ]
                            , remappings=[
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
     ,launch_ros.actions.Node(package='mbmadvisionswitch', node_executable='visionswitchnode', output='screen')
  ])

'''
@pytest.mark.rostest
def generate_test_description():
    # Normally, talker publishes on the 'chatter' topic and listener listens on the
    # 'chatter' topic, but we want to show how to use remappings to munge the data so we
    # will remap these topics when we launch the nodes and insert our own node that can
    # change the data as it passes through
    path_to_test = os.path.dirname(__file__)

    VisionNode_node = launch_ros.actions.Node(
        executable=sys.executable,
        #arguments=[os.path.join(path_to_test, 'talker.py')],
        arguments=[os.path.join(path_to_test, 'VisionNode.cpp')],
        additional_env={'PYTHONUNBUFFERED': '1'},
        remappings=[('caroutputs', 'visionnode_caroutputs')]
    )

    VisionSwitchNode_node = launch_ros.actions.Node(
        executable=sys.executable,
        arguments=[os.path.join(path_to_test, 'VisionSwitchNode.cpp')],
        additional_env={'PYTHONUNBUFFERED': '1'},
        remappings=[('caroutputs', 'visionswitchnode_caroutputs')]
    )

    return (
        launch.LaunchDescription([
            VisionNode_node,
            VisionSwitchNode_node,
            # Start tests right away - no need to wait for anything
            launch_testing.actions.ReadyToTest(),
        ]),
        {
            'VisionNode': VisionNode_node,
            'VisionSwitchNode': VisionSwitchNode_node,
        }
    )'''


class TestVisionNodeVisionSwitchNodeLink(unittest.TestCase):

    @classmethod
    def setUpClass(cls):
        # Initialize the ROS context for the test node
        rclpy.init()

    @classmethod
    def tearDownClass(cls):
        # Shutdown the ROS context
        rclpy.shutdown()

    def setUp(self):
        # Create a ROS node for tests
        self.node = rclpy.create_node('test_visionnode_visionswitchnode_link')

    def tearDown(self):
        self.node.destroy_node()

    '''def test_visionnode_transmits(self, launch_service, visionnode, proc_output):
        # Expect the talker to publish strings on '/talker_chatter' and also write to stdout
        msgs_rx = []

        sub = self.node.create_subscription(
            mbmadmsgs.msg.carOutputsList,
            #std_msgs.msg.String,
            'visionnode_chatter',
            lambda msg: msgs_rx.append(msg),
            10
        )
        try:
            # Wait until the talker transmits two messages over the ROS topic
            end_time = time.time() + 10
            while time.time() < end_time:
                rclpy.spin_once(self.node, timeout_sec=0.1)
                if len(msgs_rx) > 2:
                    break

            self.assertGreater(len(msgs_rx), 2)

            # Make sure the talker also output the same data via stdout
            for msg in msgs_rx:
                proc_output.assertWaitFor(
                    expected_output=msg.data, process=visionnode
                )
        finally:
            self.node.destroy_subscription(sub)'''
'''
    def test_visionswitchnode_receives(self, launch_service, visionswitchnode, proc_output):
        pub = self.node.create_publisher(
            mbmadmsgs.msg.carOutputsList,
            #std_msgs.msg.String,
            'visionswichnode_chatter',
            10
        )
        try:
            # Publish a unique message on /chatter and verify that the listener
            # gets it and prints it
            msg = mbmadmsgs.msg.carOutputsList()
            #msg = std_msgs.msg.String()
            msg.data = str(uuid.uuid4()) #????
            for _ in range(10):
                pub.publish(msg)
                success = proc_output.waitFor(
                    expected_output=msg.data,
                    process=visionswitchnode,
                    timeout=1.0,
                )
                if success:
                    break
            assert success, 'Waiting for output timed out'
        finally:
            self.node.destroy_publisher(pub)'''

    def test_fuzzy_data(self, launch_service, visionswitchnode, proc_output):
        # This test shows how to insert a node in between the talker and the listener to
        # change the data.  Here we're going to change 'Hello World' to 'Aloha World'
        def data_mangler(msg):
            msg.data = msg.data.replace('Hello', 'Aloha') #?????
            return msg

        republisher = launch_testing_ros.DataRepublisher(
            self.node,
            ''
            'visionnode_chatter',
            'visionswitchnode_chatter',
            mbmadmsg.msg.carOutputsList
            #std_msgs.msg.String,
            data_mangler
        )
        try:
            # Spin for a few seconds until we've republished some mangled messages
            end_time = time.time() + 10
            while time.time() < end_time:
                rclpy.spin_once(self.node, timeout_sec=0.1)
                if republisher.get_num_republished() > 2:
                    break

            self.assertGreater(republisher.get_num_republished(), 2)

            # Sanity check that we're changing 'Hello World'
            proc_output.assertWaitFor('Aloha World') #?????

            # Check for the actual messages we sent
            for msg in republisher.get_republished():
                proc_output.assertWaitFor(msg.data, visionswitchnode)
        finally:
            republisher.shutdown()

# if__name__ == "__main__":
#     pass
