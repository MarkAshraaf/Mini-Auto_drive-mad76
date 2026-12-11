// Copyright 2022-2024 The MathWorks, Inc.
// Generated 27-Oct-2025 08:36:46
#include "slros2_initialize.h"
const std::string SLROSNodeName("c46_race_obsaction");
// c46_race_obsaction/Motion Control and carinputs msg/Send carinputs/ROS2/ROS2 Publish/Publish
SimulinkPublisher<mbmadmsgs::msg::CarInputs,SL_Bus_mbmadmsgs_CarInputs> Pub_c46_race_obsaction_2034;
// c46_race_obsaction/Receive carobs/ROS2/Subscribe1
SimulinkSubscriber<mbmadmsgs::msg::CarObsList,SL_Bus_mbmadmsgs_CarObsList> Sub_c46_race_obsaction_1994;
// c46_race_obsaction/Receive maneuver/ROS2/Subscribe
SimulinkSubscriber<mbmadmsgs::msg::DriveManeuver,SL_Bus_mbmadmsgs_DriveManeuver> Sub_c46_race_obsaction_1974;
// For Block c46_race_obsaction/Get Parameter
SimulinkParameterGetter<int64_T,int64_t> ParamGet_c46_race_obsaction_2057;
