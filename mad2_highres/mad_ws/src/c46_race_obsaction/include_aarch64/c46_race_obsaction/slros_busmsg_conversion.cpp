#ifndef _SLROS_BUSMSG_CONVERSION_H_
#define _SLROS_BUSMSG_CONVERSION_H_

#include "rclcpp/rclcpp.hpp"
#include <builtin_interfaces/msg/time.hpp>
#include <mbmadmsgs/msg/car_inputs.hpp>
#include <mbmadmsgs/msg/car_obs.hpp>
#include <mbmadmsgs/msg/car_obs_list.hpp>
#include <mbmadmsgs/msg/drive_maneuver.hpp>
#include <mbsafemsgs/msg/checkpoint.hpp>
#include <mbsafemsgs/msg/checkpoint_sequence.hpp>
#include "c46_race_obsaction_types.h"
#include "slros_msgconvert_utils.h"


[[maybe_unused]] static void convertFromBus(builtin_interfaces::msg::Time& msgPtr, SL_Bus_builtin_interfaces_Time const* busPtr);
[[maybe_unused]] static void convertToBus(SL_Bus_builtin_interfaces_Time* busPtr, const builtin_interfaces::msg::Time& msgPtr);

[[maybe_unused]] static void convertFromBus(mbmadmsgs::msg::CarInputs& msgPtr, SL_Bus_mbmadmsgs_CarInputs const* busPtr);
[[maybe_unused]] static void convertToBus(SL_Bus_mbmadmsgs_CarInputs* busPtr, const mbmadmsgs::msg::CarInputs& msgPtr);

[[maybe_unused]] static void convertFromBus(mbmadmsgs::msg::CarObs& msgPtr, SL_Bus_mbmadmsgs_CarObs const* busPtr);
[[maybe_unused]] static void convertToBus(SL_Bus_mbmadmsgs_CarObs* busPtr, const mbmadmsgs::msg::CarObs& msgPtr);

[[maybe_unused]] static void convertFromBus(mbmadmsgs::msg::CarObsList& msgPtr, SL_Bus_mbmadmsgs_CarObsList const* busPtr);
[[maybe_unused]] static void convertToBus(SL_Bus_mbmadmsgs_CarObsList* busPtr, const mbmadmsgs::msg::CarObsList& msgPtr);

[[maybe_unused]] static void convertFromBus(mbmadmsgs::msg::DriveManeuver& msgPtr, SL_Bus_mbmadmsgs_DriveManeuver const* busPtr);
[[maybe_unused]] static void convertToBus(SL_Bus_mbmadmsgs_DriveManeuver* busPtr, const mbmadmsgs::msg::DriveManeuver& msgPtr);

[[maybe_unused]] static void convertFromBus(mbsafemsgs::msg::Checkpoint& msgPtr, SL_Bus_mbsafemsgs_Checkpoint const* busPtr);
[[maybe_unused]] static void convertToBus(SL_Bus_mbsafemsgs_Checkpoint* busPtr, const mbsafemsgs::msg::Checkpoint& msgPtr);

[[maybe_unused]] static void convertFromBus(mbsafemsgs::msg::CheckpointSequence& msgPtr, SL_Bus_mbsafemsgs_CheckpointSequence const* busPtr);
[[maybe_unused]] static void convertToBus(SL_Bus_mbsafemsgs_CheckpointSequence* busPtr, const mbsafemsgs::msg::CheckpointSequence& msgPtr);



// Conversions between SL_Bus_builtin_interfaces_Time and builtin_interfaces::msg::Time

[[maybe_unused]] static void convertFromBus(builtin_interfaces::msg::Time& msgPtr, SL_Bus_builtin_interfaces_Time const* busPtr)
{
  const std::string rosMessageType("builtin_interfaces/Time");

  msgPtr.nanosec =  busPtr->nanosec;
  msgPtr.sec =  busPtr->sec;
}

[[maybe_unused]] static void convertToBus(SL_Bus_builtin_interfaces_Time* busPtr, const builtin_interfaces::msg::Time& msgPtr)
{
  const std::string rosMessageType("builtin_interfaces/Time");

  busPtr->nanosec =  msgPtr.nanosec;
  busPtr->sec =  msgPtr.sec;
}


// Conversions between SL_Bus_mbmadmsgs_CarInputs and mbmadmsgs::msg::CarInputs

[[maybe_unused]] static void convertFromBus(mbmadmsgs::msg::CarInputs& msgPtr, SL_Bus_mbmadmsgs_CarInputs const* busPtr)
{
  const std::string rosMessageType("mbmadmsgs/CarInputs");

  msgPtr.carid =  busPtr->carid;
  msgPtr.cmd =  busPtr->cmd;
  convertFromBus(msgPtr.cpseq, &busPtr->cpseq);
  msgPtr.opmode =  busPtr->opmode;
  msgPtr.pedals =  busPtr->pedals;
  msgPtr.steering =  busPtr->steering;
}

[[maybe_unused]] static void convertToBus(SL_Bus_mbmadmsgs_CarInputs* busPtr, const mbmadmsgs::msg::CarInputs& msgPtr)
{
  const std::string rosMessageType("mbmadmsgs/CarInputs");

  busPtr->carid =  msgPtr.carid;
  busPtr->cmd =  msgPtr.cmd;
  convertToBus(&busPtr->cpseq, msgPtr.cpseq);
  busPtr->opmode =  msgPtr.opmode;
  busPtr->pedals =  msgPtr.pedals;
  busPtr->steering =  msgPtr.steering;
}


// Conversions between SL_Bus_mbmadmsgs_CarObs and mbmadmsgs::msg::CarObs

[[maybe_unused]] static void convertFromBus(mbmadmsgs::msg::CarObs& msgPtr, SL_Bus_mbmadmsgs_CarObs const* busPtr)
{
  const std::string rosMessageType("mbmadmsgs/CarObs");

  msgPtr.beta =  busPtr->beta;
  msgPtr.cepsi =  busPtr->cepsi;
  msgPtr.cey =  busPtr->cey;
  msgPtr.ckappa =  busPtr->ckappa;
  msgPtr.cx =  busPtr->cx;
  msgPtr.cxd =  busPtr->cxd;
  msgPtr.cxe =  busPtr->cxe;
  msgPtr.ley =  busPtr->ley;
  msgPtr.prob =  busPtr->prob;
  msgPtr.psi =  busPtr->psi;
  msgPtr.rey =  busPtr->rey;
  convertFromBusFixedPrimitiveArray(msgPtr.s, busPtr->s);
  msgPtr.v =  busPtr->v;
}

[[maybe_unused]] static void convertToBus(SL_Bus_mbmadmsgs_CarObs* busPtr, const mbmadmsgs::msg::CarObs& msgPtr)
{
  const std::string rosMessageType("mbmadmsgs/CarObs");

  busPtr->beta =  msgPtr.beta;
  busPtr->cepsi =  msgPtr.cepsi;
  busPtr->cey =  msgPtr.cey;
  busPtr->ckappa =  msgPtr.ckappa;
  busPtr->cx =  msgPtr.cx;
  busPtr->cxd =  msgPtr.cxd;
  busPtr->cxe =  msgPtr.cxe;
  busPtr->ley =  msgPtr.ley;
  busPtr->prob =  msgPtr.prob;
  busPtr->psi =  msgPtr.psi;
  busPtr->rey =  msgPtr.rey;
  convertToBusFixedPrimitiveArray(busPtr->s, msgPtr.s, slros::NoopWarning());
  busPtr->v =  msgPtr.v;
}


// Conversions between SL_Bus_mbmadmsgs_CarObsList and mbmadmsgs::msg::CarObsList

[[maybe_unused]] static void convertFromBus(mbmadmsgs::msg::CarObsList& msgPtr, SL_Bus_mbmadmsgs_CarObsList const* busPtr)
{
  const std::string rosMessageType("mbmadmsgs/CarObsList");

  convertFromBus(msgPtr.cpseq, &busPtr->cpseq);
  convertFromBusVariableNestedArray(msgPtr.list, busPtr->list, busPtr->list_SL_Info);
}

[[maybe_unused]] static void convertToBus(SL_Bus_mbmadmsgs_CarObsList* busPtr, const mbmadmsgs::msg::CarObsList& msgPtr)
{
  const std::string rosMessageType("mbmadmsgs/CarObsList");

  convertToBus(&busPtr->cpseq, msgPtr.cpseq);
  convertToBusVariableNestedArray(busPtr->list, busPtr->list_SL_Info, msgPtr.list, slros::DisabledWarning());
}


// Conversions between SL_Bus_mbmadmsgs_DriveManeuver and mbmadmsgs::msg::DriveManeuver

[[maybe_unused]] static void convertFromBus(mbmadmsgs::msg::DriveManeuver& msgPtr, SL_Bus_mbmadmsgs_DriveManeuver const* busPtr)
{
  const std::string rosMessageType("mbmadmsgs/DriveManeuver");

  convertFromBusVariablePrimitiveArray(msgPtr.breaks, busPtr->breaks, busPtr->breaks_SL_Info);
  msgPtr.carid =  busPtr->carid;
  convertFromBus(msgPtr.cpseq, &busPtr->cpseq);
  msgPtr.lapcount =  busPtr->lapcount;
  msgPtr.periodic =  busPtr->periodic;
  convertFromBusVariablePrimitiveArray(msgPtr.s1, busPtr->s1, busPtr->s1_SL_Info);
  convertFromBusVariablePrimitiveArray(msgPtr.s2, busPtr->s2, busPtr->s2_SL_Info);
  convertFromBusVariablePrimitiveArray(msgPtr.segments, busPtr->segments, busPtr->segments_SL_Info);
  convertFromBusVariablePrimitiveArray(msgPtr.spline_coefs1, busPtr->spline_coefs1, busPtr->spline_coefs1_SL_Info);
  convertFromBusVariablePrimitiveArray(msgPtr.spline_coefs2, busPtr->spline_coefs2, busPtr->spline_coefs2_SL_Info);
  msgPtr.type =  busPtr->type;
  msgPtr.vmax =  busPtr->vmax;
  msgPtr.xref =  busPtr->xref;
}

[[maybe_unused]] static void convertToBus(SL_Bus_mbmadmsgs_DriveManeuver* busPtr, const mbmadmsgs::msg::DriveManeuver& msgPtr)
{
  const std::string rosMessageType("mbmadmsgs/DriveManeuver");

  convertToBusVariablePrimitiveArray(busPtr->breaks, busPtr->breaks_SL_Info, msgPtr.breaks, slros::DisabledWarning());
  busPtr->carid =  msgPtr.carid;
  convertToBus(&busPtr->cpseq, msgPtr.cpseq);
  busPtr->lapcount =  msgPtr.lapcount;
  busPtr->periodic =  msgPtr.periodic;
  convertToBusVariablePrimitiveArray(busPtr->s1, busPtr->s1_SL_Info, msgPtr.s1, slros::DisabledWarning());
  convertToBusVariablePrimitiveArray(busPtr->s2, busPtr->s2_SL_Info, msgPtr.s2, slros::DisabledWarning());
  convertToBusVariablePrimitiveArray(busPtr->segments, busPtr->segments_SL_Info, msgPtr.segments, slros::DisabledWarning());
  convertToBusVariablePrimitiveArray(busPtr->spline_coefs1, busPtr->spline_coefs1_SL_Info, msgPtr.spline_coefs1, slros::DisabledWarning());
  convertToBusVariablePrimitiveArray(busPtr->spline_coefs2, busPtr->spline_coefs2_SL_Info, msgPtr.spline_coefs2, slros::DisabledWarning());
  busPtr->type =  msgPtr.type;
  busPtr->vmax =  msgPtr.vmax;
  busPtr->xref =  msgPtr.xref;
}


// Conversions between SL_Bus_mbsafemsgs_Checkpoint and mbsafemsgs::msg::Checkpoint

[[maybe_unused]] static void convertFromBus(mbsafemsgs::msg::Checkpoint& msgPtr, SL_Bus_mbsafemsgs_Checkpoint const* busPtr)
{
  const std::string rosMessageType("mbsafemsgs/Checkpoint");

  convertFromBusVariablePrimitiveArray(msgPtr.nodename, busPtr->nodename, busPtr->nodename_SL_Info);
  msgPtr.seqctr = (uint64_t) busPtr->seqctr;
  convertFromBus(msgPtr.time, &busPtr->time);
}

[[maybe_unused]] static void convertToBus(SL_Bus_mbsafemsgs_Checkpoint* busPtr, const mbsafemsgs::msg::Checkpoint& msgPtr)
{
  const std::string rosMessageType("mbsafemsgs/Checkpoint");

  convertToBusVariablePrimitiveArray(busPtr->nodename, busPtr->nodename_SL_Info, msgPtr.nodename, slros::DisabledWarning());
  busPtr->seqctr = (real_T) msgPtr.seqctr;
  convertToBus(&busPtr->time, msgPtr.time);
}


// Conversions between SL_Bus_mbsafemsgs_CheckpointSequence and mbsafemsgs::msg::CheckpointSequence

[[maybe_unused]] static void convertFromBus(mbsafemsgs::msg::CheckpointSequence& msgPtr, SL_Bus_mbsafemsgs_CheckpointSequence const* busPtr)
{
  const std::string rosMessageType("mbsafemsgs/CheckpointSequence");

  convertFromBusVariableNestedArray(msgPtr.cpseq, busPtr->cpseq, busPtr->cpseq_SL_Info);
  msgPtr.cur_cpid = (uint64_t) busPtr->cur_cpid;
  msgPtr.health =  busPtr->health;
}

[[maybe_unused]] static void convertToBus(SL_Bus_mbsafemsgs_CheckpointSequence* busPtr, const mbsafemsgs::msg::CheckpointSequence& msgPtr)
{
  const std::string rosMessageType("mbsafemsgs/CheckpointSequence");

  convertToBusVariableNestedArray(busPtr->cpseq, busPtr->cpseq_SL_Info, msgPtr.cpseq, slros::DisabledWarning());
  busPtr->cur_cpid = (real_T) msgPtr.cur_cpid;
  busPtr->health =  msgPtr.health;
}



#endif
