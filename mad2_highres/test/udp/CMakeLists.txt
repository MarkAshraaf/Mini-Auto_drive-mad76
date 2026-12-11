cmake_minimum_required(VERSION 2.8)

project(sender)
add_executable(sender sender.cpp)
target_link_libraries(sender rt)
