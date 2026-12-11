cmake_minimum_required(VERSION 3.5)
project(c07_car0)
set(CMAKE_VERBOSE_MAKEFILE ON)
# Set CMAKE_BUILD_TYPE
set(CMAKE_BUILD_TYPE Release)
# Default to C99
if(NOT CMAKE_C_STANDARD)
  set(CMAKE_C_STANDARD 99)
endif()
# Default to C++14
if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 14)
endif()
# find dependencies
find_package(ament_cmake REQUIRED)
find_package(ament_cmake_ros REQUIRED)
find_package( mbmadmsgs REQUIRED)
find_package( rclcpp REQUIRED)
# find_package( mbsafe REQUIRED)
include_directories("include/c07_car0")
include_directories("../mbsafe/include")
include_directories("../mbsafe/include/mbsafe")
set (CMAKE_SKIP_BUILD_RPATH false)
set (CMAKE_BUILD_WITH_INSTALL_RPATH true)
set (CMAKE_INSTALL_RPATH "${CMAKE_INSTALL_PREFIX}/lib")
set (CMAKE_INSTALL_RPATH_USE_LINK_PATH TRUE)
# Node
if (CMAKE_SYSTEM_NAME STREQUAL "QNX")
add_executable(c07_car0 
src/main.cpp
src/c07_car0.cpp
src/c07_car0_data.cpp
src/ros2nodeinterface.cpp
src/rtGetInf.cpp
src/rtGetNaN.cpp
src/rt_nonfinite.cpp
src/slros_busmsg_conversion.cpp
src/slros2_initialize.cpp
../mbsafe/include/mbsafe/time_logger.hpp
)
else()
add_executable(c07_car0
src/main.cpp
src/c07_car0.cpp
src/c07_car0_data.cpp
src/ros2nodeinterface.cpp
src/rtGetInf.cpp
src/rtGetNaN.cpp
src/rt_nonfinite.cpp
src/slros_busmsg_conversion.cpp
src/slros2_initialize.cpp
../mbsafe/src/mbsafe-tp.cpp
../mbsafe/include/mbsafe/mbsafe-tp.hpp
)
endif()
if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
target_compile_options(c07_car0 PUBLIC 
  $<$<OR:$<COMPILE_LANGUAGE:CXX>,$<COMPILE_LANGUAGE:C>>:
  -Wall -Wextra -Wpedantic
  >)
endif()
target_compile_options(c07_car0 PUBLIC
  $<$<OR:$<COMPILE_LANGUAGE:CXX>,$<COMPILE_LANGUAGE:C>>:
  -DMODEL=c07_car0
  -DNUMST=1
  -DNCSTATES=0
  -DHAVESTDIO
  -DMODEL_HAS_DYNAMICALLY_LOADED_SFCNS=0
  -DCLASSIC_INTERFACE=0
  -DALLOCATIONFCN=0
  -DTID01EQ=0
  -DTERMFCN=1
  -DONESTEPFCN=1
  -DMAT_FILE=0
  -DMULTI_INSTANCE_CODE=1
  -DINTEGER_CODE=0
  -DMT=0
  -DROS2_PROJECT
  -DSTACK_SIZE=64
  -D__MW_TARGET_USE_HARDWARE_RESOURCES_H__
  -DRT=RT
  -fpermissive  >
  )
ament_target_dependencies(
  c07_car0
  "mbmadmsgs"
  "mbsafemsgs"
  "rclcpp"
)
target_include_directories(c07_car0 PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)
if (CMAKE_SYSTEM_NAME STREQUAL "QNX")
target_link_libraries(c07_car0
        libslog2.so
    )
else()
target_link_libraries(c07_car0 
	${CMAKE_DL_LIBS}
	lttng-ust
    )
endif()
install(TARGETS c07_car0
  EXPORT export_${PROJECT_NAME}
  DESTINATION lib/${PROJECT_NAME})
ament_export_include_directories(
  include
)
foreach(file_i ${CUDA_BINS})
add_custom_command(
                   TARGET c07_car0
                   POST_BUILD
                   COMMAND ${CMAKE_COMMAND}
                   ARGS -E copy ${PROJECT_SOURCE_DIR}/src/${file_i} ${CMAKE_INSTALL_PREFIX}/c07_car0_ert_rtw/${file_i}
				   )
endforeach(file_i)
ament_package()
# Generated on Tue May 10 12:14:02 2022
