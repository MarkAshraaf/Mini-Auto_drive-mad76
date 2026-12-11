// Copyright 2022 The MathWorks, Inc.
// Generated 09-Aug-2023 11:13:22
#ifndef _SLROS2_INITIALIZE_H_
#define _SLROS2_INITIALIZE_H_
#include "gate0_types.h"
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
// gate0/send carinputs/ROS Publish/Publish
extern SimulinkPublisher<mbmadmsgs::msg::CarInputs,SL_Bus_mbmadmsgs_CarInputs> Pub_gate0_2195;
// gate0/send token/ROS Publish/Publish
extern SimulinkPublisher<mbsafemsgs::msg::Token,SL_Bus_mbsafemsgs_Token> Pub_gate0_2323;
// gate0/send token/ROS Publish/Publish1
extern SimulinkPublisher<mbsafemsgs::msg::Token,SL_Bus_mbsafemsgs_Token> Pub_gate0_2324;
// gate0/Subsystem/Subscribe
extern SimulinkSubscriber<mbsafemsgs::msg::Token,SL_Bus_mbsafemsgs_Token> Sub_gate0_2266;
// gate0/Subsystem1/Subscribe
extern SimulinkSubscriber<mbsafemsgs::msg::Token,SL_Bus_mbsafemsgs_Token> Sub_gate0_2291;
// gate0/receive carinputs/Subscribe
extern SimulinkSubscriber<mbmadmsgs::msg::CarInputs,SL_Bus_mbmadmsgs_CarInputs> Sub_gate0_2177;
#endif
