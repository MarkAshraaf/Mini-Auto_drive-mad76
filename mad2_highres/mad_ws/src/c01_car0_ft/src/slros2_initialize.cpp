// Copyright 2022 The MathWorks, Inc.
// Generated 09-Aug-2023 11:11:53
#include "slros2_initialize.h"
// c01_car0_ft/Motion Control/Motion Control and carinputs msg/carinputs msg/ROS2 Publish/Publish
SimulinkPublisher<mbmadmsgs::msg::CarInputs,SL_Bus_mbmadmsgs_CarInputs> Pub_c01_car0_ft_1005;
// c01_car0_ft/Motion Control/caroutputsext msg/Subscribe1
SimulinkSubscriber<mbmadmsgs::msg::CarOutputsExtList,SL_Bus_mbmadmsgs_CarOutputsExtList> Sub_c01_car0_ft_1301;
// c01_car0_ft/Motion Control/faultinjection msg/Subscribe1
SimulinkSubscriber<mbsafemsgs::msg::FaultInjection,SL_Bus_mbsafemsgs_FaultInjection> Sub_c01_car0_ft_1464;
// c01_car0_ft/Motion Control/maneuver msg/Subscribe1
SimulinkSubscriber<mbmadmsgs::msg::DriveManeuver,SL_Bus_mbmadmsgs_DriveManeuver> Sub_c01_car0_ft_1326;
