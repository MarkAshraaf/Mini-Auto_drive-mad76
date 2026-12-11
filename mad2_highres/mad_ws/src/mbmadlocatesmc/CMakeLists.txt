cmake_minimum_required(VERSION 3.5)
project(mbmadlocatesmc)

if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 14)
endif()

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic -DBOOST_LOG_DYN_LINK=1)
endif()

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)
find_package(visualization_msgs REQUIRED)
find_package(diagnostic_msgs REQUIRED)
find_package(diagnostic_updater REQUIRED)
find_package(mbsafe REQUIRED)
find_package(mbsafemsgs REQUIRED)
find_package(mbmad REQUIRED)
find_package(mbmadmsgs REQUIRED)
find_package(Boost COMPONENTS system log REQUIRED)

add_executable(smcnode src/smc_node.cpp)
target_link_libraries(smcnode dl ${Boost_LIBRARIES} ${CMAKE_DL_LIBS} lttng-ust)
ament_target_dependencies(smcnode rclcpp visualization_msgs std_msgs diagnostic_msgs diagnostic_updater mbsafe mbsafemsgs mbmad mbmadmsgs)

# install
install(TARGETS
  smcnode
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()
