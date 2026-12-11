cmake_minimum_required(VERSION 3.5)
project(mbtestlatency)

set(CMAKE_VERBOSE_MAKEFILE ON)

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
find_package(mbsafe REQUIRED)
find_package(mbsafemsgs REQUIRED)
find_package(Boost COMPONENTS system log REQUIRED)

#include_directories(include)

# targets
add_executable(sender src/Sender.cpp)
target_link_libraries(sender dl ${Boost_LIBRARIES})
ament_target_dependencies(sender rclcpp std_msgs diagnostic_msgs mbsafe mbsafemsgs)

add_executable(receiver src/Receiver.cpp)
target_link_libraries(receiver dl ${Boost_LIBRARIES})
ament_target_dependencies(receiver rclcpp std_msgs diagnostic_msgs mbsafe mbsafemsgs)

#ament_export_include_directories(include)

# install
install(TARGETS
  sender
  receiver
  DESTINATION lib/${PROJECT_NAME}
)

install(DIRECTORY
  launch
  DESTINATION share/${PROJECT_NAME})

#install(
#  DIRECTORY include/
#  DESTINATION include
#)

ament_package()
