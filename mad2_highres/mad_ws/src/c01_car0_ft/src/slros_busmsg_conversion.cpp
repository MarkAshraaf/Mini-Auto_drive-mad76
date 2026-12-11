#include "slros_busmsg_conversion.h"


// Conversions between SL_Bus_builtin_interfaces_Time and builtin_interfaces::msg::Time

void convertFromBus(builtin_interfaces::msg::Time& msgPtr, SL_Bus_builtin_interfaces_Time const* busPtr)
{
  const std::string rosMessageType("builtin_interfaces/Time");

  msgPtr.nanosec =  busPtr->nanosec;
  msgPtr.sec =  busPtr->sec;
}

void convertToBus(SL_Bus_builtin_interfaces_Time* busPtr, const builtin_interfaces::msg::Time& msgPtr)
{
  const std::string rosMessageType("builtin_interfaces/Time");

  busPtr->nanosec =  msgPtr.nanosec;
  busPtr->sec =  msgPtr.sec;
}


// Conversions between SL_Bus_mbmadmsgs_CarInputs and mbmadmsgs::msg::CarInputs

void convertFromBus(mbmadmsgs::msg::CarInputs& msgPtr, SL_Bus_mbmadmsgs_CarInputs const* busPtr)
{
  const std::string rosMessageType("mbmadmsgs/CarInputs");

  msgPtr.carid =  busPtr->carid;
  msgPtr.cmd =  busPtr->cmd;
  convertFromBus(msgPtr.cpseq, &busPtr->cpseq);
  msgPtr.opmode =  busPtr->opmode;
  msgPtr.pedals =  busPtr->pedals;
  msgPtr.steering =  busPtr->steering;
}

void convertToBus(SL_Bus_mbmadmsgs_CarInputs* busPtr, const mbmadmsgs::msg::CarInputs& msgPtr)
{
  const std::string rosMessageType("mbmadmsgs/CarInputs");

  busPtr->carid =  msgPtr.carid;
  busPtr->cmd =  msgPtr.cmd;
  convertToBus(&busPtr->cpseq, msgPtr.cpseq);
  busPtr->opmode =  msgPtr.opmode;
  busPtr->pedals =  msgPtr.pedals;
  busPtr->steering =  msgPtr.steering;
}


// Conversions between SL_Bus_mbmadmsgs_CarOutputsExt and mbmadmsgs::msg::CarOutputsExt

void convertFromBus(mbmadmsgs::msg::CarOutputsExt& msgPtr, SL_Bus_mbmadmsgs_CarOutputsExt const* busPtr)
{
  const std::string rosMessageType("mbmadmsgs/CarOutputsExt");

  msgPtr.beta =  busPtr->beta;
  msgPtr.carid =  busPtr->carid;
  msgPtr.prob =  busPtr->prob;
  msgPtr.psi =  busPtr->psi;
  convertFromBusFixedPrimitiveArray(msgPtr.s, busPtr->s);
  convertFromBus(msgPtr.time, &busPtr->time);
  msgPtr.v =  busPtr->v;
  msgPtr.x =  busPtr->x;
}

void convertToBus(SL_Bus_mbmadmsgs_CarOutputsExt* busPtr, const mbmadmsgs::msg::CarOutputsExt& msgPtr)
{
  const std::string rosMessageType("mbmadmsgs/CarOutputsExt");

  busPtr->beta =  msgPtr.beta;
  busPtr->carid =  msgPtr.carid;
  busPtr->prob =  msgPtr.prob;
  busPtr->psi =  msgPtr.psi;
  convertToBusFixedPrimitiveArray(busPtr->s, msgPtr.s, slros::NoopWarning());
  convertToBus(&busPtr->time, msgPtr.time);
  busPtr->v =  msgPtr.v;
  busPtr->x =  msgPtr.x;
}


// Conversions between SL_Bus_mbmadmsgs_CarOutputsExtList and mbmadmsgs::msg::CarOutputsExtList

void convertFromBus(mbmadmsgs::msg::CarOutputsExtList& msgPtr, SL_Bus_mbmadmsgs_CarOutputsExtList const* busPtr)
{
  const std::string rosMessageType("mbmadmsgs/CarOutputsExtList");

  convertFromBus(msgPtr.cpseq, &busPtr->cpseq);
  convertFromBusVariableNestedArray(msgPtr.list, busPtr->list, busPtr->list_SL_Info);
}

void convertToBus(SL_Bus_mbmadmsgs_CarOutputsExtList* busPtr, const mbmadmsgs::msg::CarOutputsExtList& msgPtr)
{
  const std::string rosMessageType("mbmadmsgs/CarOutputsExtList");

  convertToBus(&busPtr->cpseq, msgPtr.cpseq);
  convertToBusVariableNestedArray(busPtr->list, busPtr->list_SL_Info, msgPtr.list, slros::DisabledWarning());
}


// Conversions between SL_Bus_mbmadmsgs_DriveManeuver and mbmadmsgs::msg::DriveManeuver

void convertFromBus(mbmadmsgs::msg::DriveManeuver& msgPtr, SL_Bus_mbmadmsgs_DriveManeuver const* busPtr)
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

void convertToBus(SL_Bus_mbmadmsgs_DriveManeuver* busPtr, const mbmadmsgs::msg::DriveManeuver& msgPtr)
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

void convertFromBus(mbsafemsgs::msg::Checkpoint& msgPtr, SL_Bus_mbsafemsgs_Checkpoint const* busPtr)
{
  const std::string rosMessageType("mbsafemsgs/Checkpoint");

  convertFromBusVariablePrimitiveArray(msgPtr.nodename, busPtr->nodename, busPtr->nodename_SL_Info);
  msgPtr.seqctr =  busPtr->seqctr;
  convertFromBus(msgPtr.time, &busPtr->time);
}

void convertToBus(SL_Bus_mbsafemsgs_Checkpoint* busPtr, const mbsafemsgs::msg::Checkpoint& msgPtr)
{
  const std::string rosMessageType("mbsafemsgs/Checkpoint");

  convertToBusVariablePrimitiveArray(busPtr->nodename, busPtr->nodename_SL_Info, msgPtr.nodename, slros::DisabledWarning());
  busPtr->seqctr =  msgPtr.seqctr;
  convertToBus(&busPtr->time, msgPtr.time);
}


// Conversions between SL_Bus_mbsafemsgs_CheckpointSequence and mbsafemsgs::msg::CheckpointSequence

void convertFromBus(mbsafemsgs::msg::CheckpointSequence& msgPtr, SL_Bus_mbsafemsgs_CheckpointSequence const* busPtr)
{
  const std::string rosMessageType("mbsafemsgs/CheckpointSequence");

  convertFromBusVariableNestedArray(msgPtr.cpseq, busPtr->cpseq, busPtr->cpseq_SL_Info);
  msgPtr.cur_cpid =  busPtr->cur_cpid;
  msgPtr.health =  busPtr->health;
}

void convertToBus(SL_Bus_mbsafemsgs_CheckpointSequence* busPtr, const mbsafemsgs::msg::CheckpointSequence& msgPtr)
{
  const std::string rosMessageType("mbsafemsgs/CheckpointSequence");

  convertToBusVariableNestedArray(busPtr->cpseq, busPtr->cpseq_SL_Info, msgPtr.cpseq, slros::DisabledWarning());
  busPtr->cur_cpid =  msgPtr.cur_cpid;
  busPtr->health =  msgPtr.health;
}


// Conversions between SL_Bus_mbsafemsgs_FaultInjection and mbsafemsgs::msg::FaultInjection

void convertFromBus(mbsafemsgs::msg::FaultInjection& msgPtr, SL_Bus_mbsafemsgs_FaultInjection const* busPtr)
{
  const std::string rosMessageType("mbsafemsgs/FaultInjection");

  convertFromBus(msgPtr.cpseq, &busPtr->cpseq);
  msgPtr.type =  busPtr->type;
}

void convertToBus(SL_Bus_mbsafemsgs_FaultInjection* busPtr, const mbsafemsgs::msg::FaultInjection& msgPtr)
{
  const std::string rosMessageType("mbsafemsgs/FaultInjection");

  convertToBus(&busPtr->cpseq, msgPtr.cpseq);
  busPtr->type =  msgPtr.type;
}

