cmake_minimum_required(VERSION 3.5)
project(mbmadlocatesmcfpga)

if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 14)
endif()

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic -Wno-unknown-pragmas -DBOOST_LOG_DYN_LINK=1)
endif()

find_package(ament_cmake REQUIRED)
find_package(ament_vitis)
find_package(rclcpp REQUIRED)
find_package(vitis_common REQUIRED)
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
  
# set(CMAKE_CXX_FLAGS "")

include_directories(include)  
add_executable(smcfpganode src/smcfpganode.cpp)
target_link_libraries(smcfpganode dl ${Boost_LIBRARIES} ${OpenCL_LIBRARY})
ament_target_dependencies(smcfpganode vitis_common rclcpp visualization_msgs std_msgs diagnostic_msgs diagnostic_updater mbsafe mbsafemsgs mbmad mbmadmsgs)

if(ROS_ACCELERATION)
  # C simulation and synthesis
  vitis_hls_generate_tcl(
    PROJECT
      project_mbmadlocatesmcfpga
    SRC
      src/Smc.cpp
    HEADERS
      include
    # TESTBENCH
    #   src/testbench.cpp
    TOPFUNCTION
      sampleParticles
    CLOCK
      4
    SYNTHESIS
  )

  vitis_acceleration_kernel(
    NAME sampleParticles
    # FILE src/Smc.cl
    FILE src/Smc.cpp
    CONFIG src/kv260.cfg
    # CONFIG src/zcu102.cfg
    # CLOCK 100000000:vadd_accelerated
    INCLUDE
      include
    TYPE
      # sw_emu
      # hw_emu
      hw
    LINK 
    PACKAGE
  )

  # vitis_acceleration_kernel( 
  #   NAME genrand
  #   FILE src/Smc.cl
  #   CONFIG src/kv260.cfg
  #   # CONFIG src/zcu102.cfg
  #   #CLOCK 100000000:vadd_accelerated
  #   INCLUDE
  #     include
  #   TYPE
  #     # sw_emu
  #     # hw_emu
  #     hw
  #   LINK 
  #   PACKAGE
  # )

  # vitis_link_kernel(
  #   OUTPUT smc_accelerated  
  #   KERNELS sampleParticles #genrand
  #   CONFIG src/kv260.cfg
  # )
endif()
   
# install
install(TARGETS
  smcfpganode
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()
