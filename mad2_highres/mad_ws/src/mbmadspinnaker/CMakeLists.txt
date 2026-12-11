cmake_minimum_required(VERSION 3.5)
project(mbmadspinnaker)

# Default to C++14
if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 14)
endif()

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic -DBOOST_LOG_DYN_LINK=1)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(diagnostic_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(mbmad REQUIRED)
find_package(mbmadmsgs REQUIRED)
find_package(mbsafe REQUIRED)
find_package(mbsafemsgs REQUIRED)
find_package(Boost COMPONENTS system log REQUIRED)

#set(OpenCV_DIR /usr/local/OpenCV-3.4)

#find_package(OpenCV REQUIRED
#NO_MODULE # should be optional, tells CMake to use config mode
#PATHS /usr/local/OpenCV-3.4 # look here
#NO_DEFAULT_PATH) # and don't look anywhere else

#include_directories(/usr/include/spinnaker)
include_directories(/opt/spinnaker/include)

# targets
add_executable(cameranode src/CameraNode.cpp)
target_link_libraries(cameranode Spinnaker dl ${Boost_LIBRARIES}) # ${OpenCV_LIBRARIES})
ament_target_dependencies(cameranode
  rclcpp std_msgs diagnostic_msgs sensor_msgs
  mbsafe mbsafemsgs mbmad mbmadmsgs)

#ament_export_include_directories(include)

# install
install(TARGETS
  cameranode
  DESTINATION lib/${PROJECT_NAME}
)

#install(DIRECTORY
#  launch
#  DESTINATION share/${PROJECT_NAME})

#install(DIRECTORY
#  data
#  DESTINATION share/${PROJECT_NAME})

#install(
#  DIRECTORY include/
#  DESTINATION include
#)

ament_package()
