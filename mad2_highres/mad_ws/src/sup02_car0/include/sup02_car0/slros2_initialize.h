// Copyright 2022 The MathWorks, Inc.
// Generated 09-Aug-2023 11:12:56
#ifndef _SLROS2_INITIALIZE_H_
#define _SLROS2_INITIALIZE_H_
#include "sup02_car0_types.h"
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
// sup02_car0/Self Supervision/carinputs msg/ROS Publish/Publish
extern SimulinkPublisher<mbmadmsgs::msg::CarInputs,SL_Bus_mbmadmsgs_CarInputs> Pub_sup02_car0_2466;
// sup02_car0/Self Supervision/carinputsmsg/Subscribe
extern SimulinkSubscriber<mbmadmsgs::msg::CarInputs,SL_Bus_mbmadmsgs_CarInputs> Sub_sup02_car0_2565;
// sup02_car0/Self Supervision/maneuver msg/Subscribe1
extern SimulinkSubscriber<mbmadmsgs::msg::DriveManeuver,SL_Bus_mbmadmsgs_DriveManeuver> Sub_sup02_car0_2628;
#endif
