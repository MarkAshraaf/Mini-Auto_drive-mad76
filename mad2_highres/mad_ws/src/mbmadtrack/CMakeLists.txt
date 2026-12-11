cmake_minimum_required(VERSION 3.5)
project(mbmadtrack)

option(MAD24 "Enable MAD in 1:24 scale" OFF)

# Default to C++14
if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 14)
endif()

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(diagnostic_msgs REQUIRED)
find_package(visualization_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(tf2 REQUIRED)
find_package(mbsafe REQUIRED)
find_package(mbsafemsgs REQUIRED)
find_package(mbmad REQUIRED)
find_package(mbmadmsgs REQUIRED)
find_package(jsoncpp REQUIRED)

#include_directories(include)

# Add this definition, if you want to export the track as JSON file (for later plotting)
# add_definitions(-DEXPORT_TRACK)

# targets

if(MAD24)
add_executable(tracknode src/TrackNode.cpp)
add_executable(tracknode_multilane_same_direction src/TrackNodeMultilaneSameDirection.cpp)
add_executable(tracknode_multilane_traffic_direction src/TrackNodeMultilaneTrafficDirection.cpp)
# add_executable(trackoval76node src/TrackOval76Node.cpp)
# add_executable(trackcenter76node src/TrackCenter76Node.cpp)

target_link_libraries(tracknode jsoncpp)

#target_link_libraries(tracknode dl)
ament_target_dependencies(tracknode
  rclcpp std_msgs visualization_msgs geometry_msgs tf2 diagnostic_msgs mbmad mbmadmsgs jsoncpp)

ament_target_dependencies(tracknode_multilane_same_direction
  rclcpp std_msgs visualization_msgs geometry_msgs tf2 diagnostic_msgs mbmad mbmadmsgs)

ament_target_dependencies(tracknode_multilane_traffic_direction
  rclcpp std_msgs visualization_msgs geometry_msgs tf2 diagnostic_msgs mbmad mbmadmsgs)

# ament_target_dependencies(trackoval76node
#   rclcpp std_msgs visualization_msgs geometry_msgs tf2 diagnostic_msgs mbmad mbmadmsgs jsoncpp)

# ament_target_dependencies(trackcenter76node
#   rclcpp std_msgs visualization_msgs geometry_msgs tf2 diagnostic_msgs mbmad mbmadmsgs jsoncpp)

#ament_export_include_directories(include)

# install
install(TARGETS
  tracknode tracknode_multilane_same_direction tracknode_multilane_traffic_direction # trackoval76node trackcenter76node
  DESTINATION lib/${PROJECT_NAME}
)

endif()

#install(DIRECTORY
#  launch
#  DESTINATION share/${PROJECT_NAME})

#install(
#  DIRECTORY include/
#  DESTINATION include
#)

ament_package()
