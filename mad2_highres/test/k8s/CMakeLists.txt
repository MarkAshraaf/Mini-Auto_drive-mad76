cmake_minimum_required(VERSION 3.16)

# Project name and version
project(k8s VERSION 1.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Add source files
add_executable(ctrl
    src/ctrl.cpp
    src/ctrl-tp.cpp
)

# Include directories
target_include_directories(ctrl PRIVATE src)

# Add any required libraries
target_link_libraries(ctrl lttng-ust dl)
