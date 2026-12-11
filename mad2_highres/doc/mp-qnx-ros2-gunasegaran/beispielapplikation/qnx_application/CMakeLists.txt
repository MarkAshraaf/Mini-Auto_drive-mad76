cmake_minimum_required(VERSION 3.8)
project(qnx_application)

# Default to C99
if (NOT CMAKE_C_STANDARD)
    set(CMAKE_C_STANDARD 99)
endif ()

# Default to C++14
if (NOT CMAKE_CXX_STANDARD)
    set(CMAKE_CXX_STANDARD 14)
endif ()

if (CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    add_compile_options(-Wall -Wextra -Wpedantic)
endif ()

# =====================
# Dependencies
# =====================
# Ament cmake used to compile ros2 c++ project
find_package(ament_cmake REQUIRED)
# rclcpp needed to create a ros2 node
find_package(rclcpp REQUIRED)
find_package(geometry_msgs REQUIRED)

# The following introduction are needed to compile the service definition
find_package(rosidl_default_generators REQUIRED)
rosidl_generate_interfaces(${PROJECT_NAME}
        "srv/ComputeScalarProduct.srv"
        "srv/ComputeQuaternionProduct.srv"
        DEPENDENCIES geometry_msgs
        )
ament_export_dependencies(rosidl_default_runtime)

# =================
# Executables
# =================

# Server node --
# exec
add_executable(compute_product_server src/compute_product_server.cpp)
# link against service definition
rosidl_target_interfaces(compute_product_server ${PROJECT_NAME} "rosidl_typesupport_cpp")
# link against rclcpp
ament_target_dependencies(compute_product_server rclcpp)
# install exec in lib folder so it can be found by `ros2 run`
install(TARGETS
        compute_product_server
        DESTINATION lib/${PROJECT_NAME})

# Client node --
# exec
add_executable(compute_product_client src/compute_product_client.cpp src/time_csv_logger.cpp)
# link against service definition
rosidl_target_interfaces(compute_product_client ${PROJECT_NAME} "rosidl_typesupport_cpp")
# link against rclcpp
ament_target_dependencies(compute_product_client rclcpp)
# install exec in lib folder so it can be found by `ros2 run`
install(TARGETS
        compute_product_client
        DESTINATION lib/${PROJECT_NAME})

if (BUILD_TESTING)
    find_package(ament_lint_auto REQUIRED)
    ament_lint_auto_find_test_dependencies()
endif ()

ament_package()
