# Compute qnx_application package

## Description of the package

This package contains two C++ nodes that demonstrate how to use a ROS2 service.
A ROS2 Service is always composed of two parts: one server node that contains the code that must be
executed by the server, and a client node that will contact the server with a request.

In this package, we want the server to compute the scalar product of two vectors and the hamilton-product of two
quaternions on a request of the client node.

Since the service definition for computing a scalar product of two vectors does not exist, we need 
to create it. This is done by creating the definition file in the srv folder.

Next step, create the server node see "src/compute_scalar_product_server.cpp" code. 
Finally step, create the client node see "src/compute_product_client.cpp" code. 

The Client-Node will send every 500ms a request to the server-node.

All the following times will be saved in csv-files:
1. The time the response takes from node-1 to node-2
2. The time the server-node needs for the multiplications
3. The time the response takes from node-2 to node-1

## How to install

``` terminal
source /opt/ros/galactic/setup.bash
mkdir ws/src -p
unzip qnx_application.zip -d ws/src/
cd ws
colcon build --symlink-install --cmake-args -DCMAKE_BUILD_TYPE=Debug
source install/setup.bash
```

## How to run

Run the server

```terminal
ros2 run qnx_application compute_product_server
```

Open another terminal and run the client
```terminal
ros2 run qnx_application compute_product_client
```