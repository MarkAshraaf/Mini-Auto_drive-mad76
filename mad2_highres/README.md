> **Branch `highres` (ceiling camera, projected track G):** see [README_highres.md](README_highres.md)

# Mini Auto Drive (MAD) in ROS2
* [MAD](https://asert.hs-heilbronn.de): automated driving system (SAE
levels 4 and 5) in 1:24 scale
* MODBAS-SAFE: software framework for fault-tolerant autonomous systems
* Contact frank.traenkle(at)hs-heilbronn.de for further information

## MAD Features
* configurable traffic scenarios with up to 8 vehicles
* mission control
* navigation
* traffic regulation
* path planning
* computer vision
* road map
* path following control
* adaptive cruise control, emergency braking, parking control
* vehicle dynamics simulation
* supports driving software development in C++, MATLAB(R)/Simulink(R)
* requires ROS2, LTTNG and MODBAS-SAFE

## MODBAS-SAFE Features
* dynamic systems modeling in C++
* modelbased software engineering in C++
* real-time tasks
* checkpoint monitoring
* health monitoring
* LTTNG tracing
* fault tolerance
* fault reaction

## Software Requirements
* Ubuntu [Bionic 18.04 64bit](https://ubuntu.com/download/desktop)
* Linux [RT preempt patch](https://rt.wiki.kernel.org/index.php/Main_Page)
* ROS2 [Dashing Diademata](https://index.ros.org/doc/ros2/Installation/Dashing/)
* sudo apt install lttng-tools liblttng-ust-dev liblttng-ctl-dev python3-babelfish

## Configuration, Build, First Run
1. git clone https://github.com/modbas/mad2
2. cd mad2/mad_ws
3. source /opt/ros/dashing/setup.bash
4. colcon build --symlink-install
5. source install/setup.bash
6. ros2 launch mbtestsystem test.py.launch
7. ros2 topic echo /diagnostics
