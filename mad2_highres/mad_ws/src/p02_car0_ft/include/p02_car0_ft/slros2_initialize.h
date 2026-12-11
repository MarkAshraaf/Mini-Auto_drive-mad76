// Copyright 2022 The MathWorks, Inc.
// Generated 09-Aug-2023 11:11:24
#ifndef _SLROS2_INITIALIZE_H_
#define _SLROS2_INITIALIZE_H_
#include "p02_car0_ft_types.h"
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
// p02_car0_ft/Planner/codegen/Polyplanner without Delay (codegen)/triggered poly planner with message creation/maneuver msg/ROS2 Publish/Publish
extern SimulinkPublisher<mbmadmsgs::msg::DriveManeuver,SL_Bus_mbmadmsgs_DriveManeuver> Pub_p02_car0_ft_235_11193;
// p02_car0_ft/caroutputslist msg/Subscribe
extern SimulinkSubscriber<mbmadmsgs::msg::CarOutputsExtList,SL_Bus_mbmadmsgs_CarOutputsExtList> Sub_p02_car0_ft_127;
// p02_car0_ft/route msg/Subscribe
extern SimulinkSubscriber<mbmadmsgs::msg::DriveRoute,SL_Bus_mbmadmsgs_DriveRoute> Sub_p02_car0_ft_119;
#endif
