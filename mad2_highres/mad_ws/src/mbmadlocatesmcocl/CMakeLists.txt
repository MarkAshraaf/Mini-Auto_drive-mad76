cmake_minimum_required(VERSION 3.5)
project(mbmadlocatesmcocl)

if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 14)
endif()

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic -DBOOST_LOG_DYN_LINK=1)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(OpenCL REQUIRED)
find_package(std_msgs REQUIRED)
find_package(visualization_msgs REQUIRED)
find_package(diagnostic_msgs REQUIRED)
find_package(diagnostic_updater REQUIRED)
find_package(mbsafe REQUIRED)
find_package(mbsafemsgs REQUIRED)
find_package(mbmad REQUIRED)
find_package(mbmadmsgs REQUIRED)
find_package(Boost COMPONENTS system log REQUIRED)

add_executable(smcoclnode src/smcoclnode.cpp)
include_directories(include)
target_link_libraries(smcoclnode dl ${Boost_LIBRARIES} ${CMAKE_DL_LIBS} ${OpenCL_LIBRARY} lttng-ust)
ament_target_dependencies(smcoclnode rclcpp visualization_msgs std_msgs diagnostic_msgs diagnostic_updater mbsafe mbsafemsgs mbmad mbmadmsgs)

# install
install(TARGETS
  smcoclnode
  DESTINATION lib/${PROJECT_NAME}
) 

install(DIRECTORY
  src
  DESTINATION share/${PROJECT_NAME})

ament_package()
