cmake_minimum_required(VERSION 3.10) # Specify the minimum version for CMake

project(MadPwmTest VERSION 1.0) # Define project and set version number

# Set the C++ standard to C++11
set(CMAKE_CXX_STANDARD 11)

# Add an executable target called "MadPwmTest" to be built from the source files listed in the command invocation
add_executable(MadPwmTest src/madpwmtest.cpp) 

# If MadPwmChannel.cpp is not in the same directory, you can specify the path like this:
# add_executable(MadPwmTest madpwmtest.cpp path/to/MadPwmChannel.cpp) 