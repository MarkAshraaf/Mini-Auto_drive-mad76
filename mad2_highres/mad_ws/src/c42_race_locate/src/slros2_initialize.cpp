// Copyright 2022-2024 The MathWorks, Inc.
// Generated 11-Jun-2025 16:13:25
#include "slros2_initialize.h"
const std::string SLROSNodeName("c42_race_locate");
// c42_race_locate/Motion Control and carinputs msg/Send carinputs/ROS2/ROS2 Publish/Publish
SimulinkPublisher<mbmadmsgs::msg::CarInputs,SL_Bus_mbmadmsgs_CarInputs> Pub_c42_race_locate_2034;
// c42_race_locate/Receive carobs/ROS2/Subscribe1
SimulinkSubscriber<mbmadmsgs::msg::CarObsList,SL_Bus_mbmadmsgs_CarObsList> Sub_c42_race_locate_1994;
// c42_race_locate/Receive maneuver/ROS2/Subscribe
SimulinkSubscriber<mbmadmsgs::msg::DriveManeuver,SL_Bus_mbmadmsgs_DriveManeuver> Sub_c42_race_locate_1974;
// For Block c42_race_locate/Get Parameter
SimulinkParameterGetter<int64_T,int64_t> ParamGet_c42_race_locate_2057;
