// Copyright 2022 The MathWorks, Inc.
// Generated 09-Aug-2023 11:14:04
#ifndef _SLROS2_INITIALIZE_H_
#define _SLROS2_INITIALIZE_H_
#include "v01_ft_types.h"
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
// v01_ft/caroutsputslist msg/Publish
extern SimulinkPublisher<mbmadmsgs::msg::CarOutputsList,SL_Bus_mbmadmsgs_CarOutputsList> Pub_v01_ft_18;
// v01_ft/caroutsputslist msg/Publish1
extern SimulinkPublisher<mbmadmsgs::msg::CarOutputsList,SL_Bus_mbmadmsgs_CarOutputsList> Pub_v01_ft_107;
// v01_ft/caroutputs car0 msg/Subscribe
extern SimulinkSubscriber<mbmadmsgs::msg::CarOutputs,SL_Bus_mbmadmsgs_CarOutputs> Sub_v01_ft_29;
// v01_ft/caroutputs car1 msg/Subscribe
extern SimulinkSubscriber<mbmadmsgs::msg::CarOutputs,SL_Bus_mbmadmsgs_CarOutputs> Sub_v01_ft_86;
#endif
