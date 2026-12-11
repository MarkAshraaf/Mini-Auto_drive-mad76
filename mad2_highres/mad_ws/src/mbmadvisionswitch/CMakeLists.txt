cmake_minimum_required(VERSION 3.5)
project(mbmadvisionswitch)

# Default to C++14
if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 14)
endif()

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic -DBOOST_LOG_DYN_LINK=1)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(ament_cmake_gtest REQUIRED)
find_package(launch_testing_ament_cmake)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(diagnostic_msgs REQUIRED)
find_package(mbmad REQUIRED)
find_package(mbmadmsgs REQUIRED)
find_package(mbsafe REQUIRED)
find_package(mbsafemsgs REQUIRED)

find_package(Boost COMPONENTS system log REQUIRED)
#find_package(message_filters REQUIRED)

#include_directories(include)

# targets
add_executable(visionswitchnode src/VisionSwitchNode.cpp)

#add_launch_test(test/talker_listener_launch_test.py) #add_launch_test(test/name_of_test.test.py)

target_link_libraries(visionswitchnode dl ${Boost_LIBRARIES})
ament_target_dependencies(visionswitchnode rclcpp std_msgs diagnostic_msgs mbmad mbmadmsgs mbsafe mbsafemsgs) #message_filters)

ament_add_gtest(visionswitchtest test/visionswitchtest.cpp test/VisionSwitchTestFixture.cpp)
#target_include_directories()
target_link_libraries(visionswitchtest dl ${Boost_LIBRARIES})
ament_target_dependencies(visionswitchtest rclcpp std_msgs diagnostic_msgs mbmad mbmadmsgs mbsafe mbsafemsgs) #message_filters)

#ament_export_include_directories(include)


# install
install(TARGETS
  visionswitchnode
  visionswitchtest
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
