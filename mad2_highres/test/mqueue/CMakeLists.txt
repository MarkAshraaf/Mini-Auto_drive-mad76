cmake_minimum_required(VERSION 2.8)

project(mqueue)
add_executable(receiver receiver.cpp)
target_link_libraries(receiver rt)
add_executable(sender sender.cpp)
target_link_libraries(sender rt)
add_executable(sendreceive sendreceive.cpp)
target_link_libraries(sendreceive rt pthread)
