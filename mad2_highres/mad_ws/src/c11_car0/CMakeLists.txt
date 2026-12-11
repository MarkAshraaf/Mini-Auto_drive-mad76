cmake_minimum_required(VERSION 3.5)
project(c11_car0)
set(CMAKE_VERBOSE_MAKEFILE ON)
# Set CMAKE_BUILD_TYPE
set(CMAKE_BUILD_TYPE Release)
# Default to C99
if(NOT CMAKE_C_STANDARD)
  set(CMAKE_C_STANDARD 99)
endif()
# Default to C++17
if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 17)
endif()
if(ALIAS_ROS2_TF2)
  add_definitions(-Dtf2=ros2_tf2)
  add_definitions(-Dtf2_ros=ros2_tf2_ros)
  add_definitions(-Dmessage_filters=ros2_message_filters)
endif()
# find dependencies
find_package(ament_cmake REQUIRED)
find_package(ament_cmake_ros REQUIRED)
find_package( mbmadmsgs REQUIRED)
find_package( mbsafemsgs REQUIRED)
find_package( rclcpp REQUIRED)
find_package( rclcpp_action REQUIRED)
include_directories("include/c11_car0//usr/local/cuda/include")
include_directories("include/c11_car0")
include_directories("../mbsafe/include")
include_directories("../mbsafe/include/mbsafe")
set (CMAKE_SKIP_BUILD_RPATH false)
set (CMAKE_BUILD_WITH_INSTALL_RPATH true)
set (CMAKE_INSTALL_RPATH "${CMAKE_INSTALL_PREFIX}/lib")
set (CMAKE_INSTALL_RPATH_USE_LINK_PATH TRUE)
# add_library(coder_custom_lib_1 UNKNOWN IMPORTED)
# set_property(TARGET coder_custom_lib_1 PROPERTY IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/src/libcudnn.so")
# add_library(coder_custom_lib_2 UNKNOWN IMPORTED)
# set_property(TARGET coder_custom_lib_2 PROPERTY IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/src/libcublas.so")
# add_library(coder_custom_lib_3 UNKNOWN IMPORTED)
# set_property(TARGET coder_custom_lib_3 PROPERTY IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/src/libcufft.so")
# add_library(coder_custom_lib_4 UNKNOWN IMPORTED)
# set_property(TARGET coder_custom_lib_4 PROPERTY IMPORTED_LOCATION "${PROJECT_SOURCE_DIR}/src/libcusolver.so")
link_directories("/usr/local/cuda/lib64")
# Node
add_executable(c11_car0 
src/MWCNNLayer.cpp
src/MWClippedReLULayer.cpp
src/MWClippedReLULayerImplKernel.cu
src/MWConvLayer.cpp
src/MWCudnnCNNLayerImpl.cu
src/MWCudnnClippedReLULayerImpl.cu
src/MWCudnnConvLayerImpl.cu
src/MWCudnnCustomLayerBase.cu
src/MWCudnnElementwiseAffineLayerImpl.cu
src/MWCudnnFCLayerImpl.cu
src/MWCudnnLayerImplFactory.cu
src/MWCudnnOutputLayerImpl.cu
src/MWCudnnTanhLayerImpl.cu
src/MWCudnnTargetNetworkImpl.cu
src/MWElementwiseAffineLayer.cpp
src/MWElementwiseAffineLayerImplKernel.cu
src/MWFCLayer.cpp
src/MWInputLayer.cpp
src/MWLaunchParametersUtilities.cpp
src/MWOutputLayer.cpp
src/MWTanhLayer.cpp
src/MWTensorBase.cpp
src/c11_car0.cu
src/c11_car0_data.cu
src/main.cpp
src/model0_c11_car00.cu
src/ros2nodeinterface.cpp
src/rtGetNaN.cu
src/rt_nonfinite.cu
src/slros2_initialize.cpp
src/slros_busmsg_conversion.cpp
../mbsafe/src/mbsafe-tp.cpp
../mbsafe/include/mbsafe/mbsafe-tp.hpp
)
if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
target_compile_options(c11_car0 PUBLIC 
  $<$<OR:$<COMPILE_LANGUAGE:CXX>,$<COMPILE_LANGUAGE:C>>:
  -Wall -Wextra -Wpedantic
  >)
endif()
target_compile_options(c11_car0 PRIVATE
  $<$<OR:$<COMPILE_LANGUAGE:CXX>,$<COMPILE_LANGUAGE:C>>:
  -DMW_DL_DATA_PATH=/home/ftraenkle/src/mad2/matlab/vertical2/vertical
  -DMW_CUDA_ARCH=350
  -DMODEL=c11_car0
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
  -DRT
  >
  $<$<COMPILE_LANGUAGE:CUDA>:
  -Xcompiler=
  -DMW_DL_DATA_PATH=/home/ftraenkle/src/mad2/matlab/vertical2/vertical
  -DMW_CUDA_ARCH=350
  -DMODEL=c11_car0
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
  -DRT
  >
  )
  # Declare CUDA Bins
  set(CUDA_BINS 
  cnn_model0_c11_car00_conv_b.bin
  cnn_model0_c11_car00_conv_w.bin
  cnn_model0_c11_car00_fc_1_b.bin
  cnn_model0_c11_car00_fc_1_w.bin
  cnn_model0_c11_car00_fc_2_b.bin
  cnn_model0_c11_car00_fc_2_w.bin
  cnn_model0_c11_car00_fc_3_b.bin
  cnn_model0_c11_car00_fc_3_w.bin
  cnn_model0_c11_car00_scaling_offset.bin
  cnn_model0_c11_car00_scaling_scale.bin
  networkParamsInfo_model0_c11_car00.bin
  )
enable_language(CUDA)
include_directories(${CMAKE_CUDA_TOOLKIT_INCLUDE_DIRECTORIES})
set_target_properties(c11_car0 PROPERTIES CUDA_SEPARABLE_COMPILATION ON)
if (MSVC)
  target_compile_options(c11_car0 PRIVATE $<$<COMPILE_LANGUAGE:CUDA>:-arch sm_35 -rdc=true -Xcudafe "--display_error_number --diag_suppress=unsigned_compare_with_zero --diag_suppress=field_without_dll_interface --diag_suppress=base_class_has_different_dll_interface" >)
else()
# target_compile_options(c11_car0 PRIVATE $<$<COMPILE_LANGUAGE:CUDA>:-arch sm_35 -rdc=true -Xcudafe "--display_error_number --diag_suppress=unsigned_compare_with_zero --diag_suppress=field_without_dll_interface --diag_suppress=base_class_has_different_dll_interface" -Xcompiler=-fPIC>)
target_compile_options(c11_car0 PRIVATE $<$<COMPILE_LANGUAGE:CUDA>: -rdc=true -Xcudafe "--display_error_number --diag_suppress=unsigned_compare_with_zero --diag_suppress=field_without_dll_interface --diag_suppress=base_class_has_different_dll_interface" -Xcompiler=-fPIC>)
endif()
ament_target_dependencies(
  c11_car0
  "mbmadmsgs"
  "mbsafemsgs"
  "rclcpp"
  "rclcpp_action"
)
target_include_directories(c11_car0 PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)
target_link_libraries(c11_car0 
    # coder_custom_lib_1
    # coder_custom_lib_2
    # coder_custom_lib_3
    # coder_custom_lib_4
    # # "/usr/local/MATLAB/R2024a/sys/os/glnxa64/orig/libstdc++.so.6" 
    cublas cudnn cufft curand cusolver cusparse
	${CMAKE_DL_LIBS}
  lttng-ust
    )
install(TARGETS c11_car0
  EXPORT export_${PROJECT_NAME}
  DESTINATION lib/${PROJECT_NAME})
ament_export_include_directories(
  include
)
foreach(file_i ${CUDA_BINS})
add_custom_command(
                   TARGET c11_car0
                   POST_BUILD
                   COMMAND ${CMAKE_COMMAND}
                   ARGS -E copy ${PROJECT_SOURCE_DIR}/src/${file_i} ${CMAKE_INSTALL_PREFIX}/c11_car0_ert_rtw/${file_i}
				   )
add_custom_command(
                   TARGET c11_car0
                   POST_BUILD
                   COMMAND ${CMAKE_COMMAND}
                   ARGS -E copy ${PROJECT_SOURCE_DIR}/src/${file_i} ${CMAKE_INSTALL_PREFIX}/codegen/exe/c11_car0/${file_i}
				   )				   
endforeach(file_i)
ament_package()
# Generated on Thu May 09 12:22:48 2024
