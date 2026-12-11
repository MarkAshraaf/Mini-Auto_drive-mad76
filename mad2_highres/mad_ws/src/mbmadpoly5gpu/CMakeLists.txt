
cmake_minimum_required(VERSION 3.5)
project(mbmadpoly5gpu)

# Default to C++14
if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 17)
endif()

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic -DBOOST_LOG_DYN_LINK=1)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(diagnostic_msgs REQUIRED)
find_package(nav_msgs REQUIRED)
find_package(visualization_msgs REQUIRED)
find_package(mbsafe REQUIRED)
find_package(mbsafemsgs REQUIRED)
find_package(mbmad REQUIRED)
find_package(mbmadmsgs REQUIRED)
find_package(Boost COMPONENTS system log REQUIRED)

#include_directories(include)
add_subdirectory(src/cudaCode)
include_directories(src/cudaCode)

# targets
add_executable(localplannernode src/LocalPlannerNode.cpp)
target_link_libraries(localplannernode dl ${Boost_LIBRARIES})
ament_target_dependencies(localplannernode rclcpp std_msgs diagnostic_msgs
  nav_msgs visualization_msgs mbsafe mbsafemsgs mbmad mbmadmsgs)

target_link_libraries(
	localplannernode
	isgridValid)

#ament_export_include_directories(include)

# install
install(TARGETS
  localplannernode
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
