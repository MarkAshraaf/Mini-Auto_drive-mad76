// Copyright 2022-2023 The MathWorks, Inc.
// Generated 11-Feb-2024 10:59:57
#ifndef _SLROS2_INITIALIZE_H_
#define _SLROS2_INITIALIZE_H_
#include "p01_car1_types.h"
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
// p01_car1/maneuver msg/Send maneuver/ROS2/ROS2 Publish/Publish
extern SimulinkPublisher<mbmadmsgs::msg::DriveManeuver,SL_Bus_mbmadmsgs_DriveManeuver> Pub_p01_car1_732;
// p01_car1/Receive caroutputsext/ROS2/Subscribe1
extern SimulinkSubscriber<mbmadmsgs::msg::CarOutputsExtList,SL_Bus_mbmadmsgs_CarOutputsExtList> Sub_p01_car1_650;
// p01_car1/Receive route/ROS2/Subscribe
extern SimulinkSubscriber<mbmadmsgs::msg::DriveRoute,SL_Bus_mbmadmsgs_DriveRoute> Sub_p01_car1_691;
#endif
