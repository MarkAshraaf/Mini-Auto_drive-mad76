// Copyright 2022 The MathWorks, Inc.
// Generated 09-Aug-2023 11:11:53
#ifndef _SLROS2_INITIALIZE_H_
#define _SLROS2_INITIALIZE_H_
#include "c01_car0_ft_types.h"
// Generic pub-sub header
#include "slros2_generic_pubsub.h"
// Generic service header
#include "slros2_generic_service.h"
extern rclcpp::Node::SharedPtr SLROSNodePtr;
#ifndef SET_QOS_VALUES
#define SET_QOS_VALUES(qosStruct, hist, dep, dur, rel)  \
    {                                                   \
        qosStruct.history = hist;                       \
        qosStruct.depth = dep;                          \
        qosStruct.durability = dur;                     \
        qosStruct.reliability = rel;                    \
    }
#endif
inline rclcpp::QoS getQOSSettingsFromRMW(const rmw_qos_profile_t& qosProfile) {
    rclcpp::QoS qos(rclcpp::QoSInitialization::from_rmw(qosProfile));
    if (RMW_QOS_POLICY_DURABILITY_TRANSIENT_LOCAL == qosProfile.durability) {
        qos.transient_local();
    } else {
        qos.durability_volatile();
    }
    if (RMW_QOS_POLICY_RELIABILITY_RELIABLE == qosProfile.reliability) {
        qos.reliable();
    } else {
        qos.best_effort();
    }
    return qos;
}
// c01_car0_ft/Motion Control/Motion Control and carinputs msg/carinputs msg/ROS2 Publish/Publish
extern SimulinkPublisher<mbmadmsgs::msg::CarInputs,SL_Bus_mbmadmsgs_CarInputs> Pub_c01_car0_ft_1005;
// c01_car0_ft/Motion Control/caroutputsext msg/Subscribe1
extern SimulinkSubscriber<mbmadmsgs::msg::CarOutputsExtList,SL_Bus_mbmadmsgs_CarOutputsExtList> Sub_c01_car0_ft_1301;
// c01_car0_ft/Motion Control/faultinjection msg/Subscribe1
extern SimulinkSubscriber<mbsafemsgs::msg::FaultInjection,SL_Bus_mbsafemsgs_FaultInjection> Sub_c01_car0_ft_1464;
// c01_car0_ft/Motion Control/maneuver msg/Subscribe1
extern SimulinkSubscriber<mbmadmsgs::msg::DriveManeuver,SL_Bus_mbmadmsgs_DriveManeuver> Sub_c01_car0_ft_1326;
#endif
