cmake_minimum_required(VERSION 3.10)

# Set the project name
project(CruiseControl)

# Add the executable
add_executable(cc src/main.cpp)

# Add the executable for testing
add_executable(cctest src/maintest.cpp)

# Link Google Test to the test executable
target_link_libraries(cctest gtest gtest_main pthread)

# Specify the C++ standard
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED True)