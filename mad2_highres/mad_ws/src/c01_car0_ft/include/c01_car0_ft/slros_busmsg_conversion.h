#ifndef _SLROS_BUSMSG_CONVERSION_H_
#define _SLROS_BUSMSG_CONVERSION_H_

#include "rclcpp/rclcpp.hpp"
#include <builtin_interfaces/msg/time.hpp>
#include <mbmadmsgs/msg/car_inputs.hpp>
#include <mbmadmsgs/msg/car_outputs_ext.hpp>
#include <mbmadmsgs/msg/car_outputs_ext_list.hpp>
#include <mbmadmsgs/msg/drive_maneuver.hpp>
#include <mbsafemsgs/msg/checkpoint.hpp>
#include <mbsafemsgs/msg/checkpoint_sequence.hpp>
#include <mbsafemsgs/msg/fault_injection.hpp>
#include "c01_car0_ft_types.h"
#include "slros_msgconvert_utils.h"


void convertFromBus(builtin_interfaces::msg::Time& msgPtr, SL_Bus_builtin_interfaces_Time const* busPtr);
void convertToBus(SL_Bus_builtin_interfaces_Time* busPtr, const builtin_interfaces::msg::Time& msgPtr);

void convertFromBus(mbmadmsgs::msg::CarInputs& msgPtr, SL_Bus_mbmadmsgs_CarInputs const* busPtr);
void convertToBus(SL_Bus_mbmadmsgs_CarInputs* busPtr, const mbmadmsgs::msg::CarInputs& msgPtr);

void convertFromBus(mbmadmsgs::msg::CarOutputsExt& msgPtr, SL_Bus_mbmadmsgs_CarOutputsExt const* busPtr);
void convertToBus(SL_Bus_mbmadmsgs_CarOutputsExt* busPtr, const mbmadmsgs::msg::CarOutputsExt& msgPtr);

void convertFromBus(mbmadmsgs::msg::CarOutputsExtList& msgPtr, SL_Bus_mbmadmsgs_CarOutputsExtList const* busPtr);
void convertToBus(SL_Bus_mbmadmsgs_CarOutputsExtList* busPtr, const mbmadmsgs::msg::CarOutputsExtList& msgPtr);

void convertFromBus(mbmadmsgs::msg::DriveManeuver& msgPtr, SL_Bus_mbmadmsgs_DriveManeuver const* busPtr);
void convertToBus(SL_Bus_mbmadmsgs_DriveManeuver* busPtr, const mbmadmsgs::msg::DriveManeuver& msgPtr);

void convertFromBus(mbsafemsgs::msg::Checkpoint& msgPtr, SL_Bus_mbsafemsgs_Checkpoint const* busPtr);
void convertToBus(SL_Bus_mbsafemsgs_Checkpoint* busPtr, const mbsafemsgs::msg::Checkpoint& msgPtr);

void convertFromBus(mbsafemsgs::msg::CheckpointSequence& msgPtr, SL_Bus_mbsafemsgs_CheckpointSequence const* busPtr);
void convertToBus(SL_Bus_mbsafemsgs_CheckpointSequence* busPtr, const mbsafemsgs::msg::CheckpointSequence& msgPtr);

void convertFromBus(mbsafemsgs::msg::FaultInjection& msgPtr, SL_Bus_mbsafemsgs_FaultInjection const* busPtr);
void convertToBus(SL_Bus_mbsafemsgs_FaultInjection* busPtr, const mbsafemsgs::msg::FaultInjection& msgPtr);


#endif
