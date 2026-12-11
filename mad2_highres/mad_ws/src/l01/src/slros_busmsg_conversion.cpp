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


// Conversions between SL_Bus_mbmadmsgs_CarOutputs and mbmadmsgs::msg::CarOutputs

void convertFromBus(mbmadmsgs::msg::CarOutputs& msgPtr, SL_Bus_mbmadmsgs_CarOutputs const* busPtr)
{
  const std::string rosMessageType("mbmadmsgs/CarOutputs");

  msgPtr.carid =  busPtr->carid;
  msgPtr.prob =  busPtr->prob;
  msgPtr.psi =  busPtr->psi;
  convertFromBusFixedPrimitiveArray(msgPtr.s, busPtr->s);
}

void convertToBus(SL_Bus_mbmadmsgs_CarOutputs* busPtr, const mbmadmsgs::msg::CarOutputs& msgPtr)
{
  const std::string rosMessageType("mbmadmsgs/CarOutputs");

  busPtr->carid =  msgPtr.carid;
  busPtr->prob =  msgPtr.prob;
  busPtr->psi =  msgPtr.psi;
  convertToBusFixedPrimitiveArray(busPtr->s, msgPtr.s, slros::NoopWarning());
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
  convertToBusVariableNestedArray(busPtr->list, busPtr->list_SL_Info, msgPtr.list, slros::EnabledWarning(rosMessageType, "list"));
}


// Conversions between SL_Bus_mbmadmsgs_CarOutputsList and mbmadmsgs::msg::CarOutputsList

void convertFromBus(mbmadmsgs::msg::CarOutputsList& msgPtr, SL_Bus_mbmadmsgs_CarOutputsList const* busPtr)
{
  const std::string rosMessageType("mbmadmsgs/CarOutputsList");

  convertFromBus(msgPtr.cpseq, &busPtr->cpseq);
  convertFromBusVariableNestedArray(msgPtr.list, busPtr->list, busPtr->list_SL_Info);
  convertFromBusVariablePrimitiveArray(msgPtr.source, busPtr->source, busPtr->source_SL_Info);
}

void convertToBus(SL_Bus_mbmadmsgs_CarOutputsList* busPtr, const mbmadmsgs::msg::CarOutputsList& msgPtr)
{
  const std::string rosMessageType("mbmadmsgs/CarOutputsList");

  convertToBus(&busPtr->cpseq, msgPtr.cpseq);
  convertToBusVariableNestedArray(busPtr->list, busPtr->list_SL_Info, msgPtr.list, slros::EnabledWarning(rosMessageType, "list"));
  convertToBusVariablePrimitiveArray(busPtr->source, busPtr->source_SL_Info, msgPtr.source, slros::EnabledWarning(rosMessageType, "source"));
}


// Conversions between SL_Bus_mbsafemsgs_Checkpoint and mbsafemsgs::msg::Checkpoint

void convertFromBus(mbsafemsgs::msg::Checkpoint& msgPtr, SL_Bus_mbsafemsgs_Checkpoint const* busPtr)
{
  const std::string rosMessageType("mbsafemsgs/Checkpoint");

  convertFromBusVariablePrimitiveArray(msgPtr.nodename, busPtr->nodename, busPtr->nodename_SL_Info);
  msgPtr.seqctr = (uint64_t) busPtr->seqctr;
  convertFromBus(msgPtr.time, &busPtr->time);
}

void convertToBus(SL_Bus_mbsafemsgs_Checkpoint* busPtr, const mbsafemsgs::msg::Checkpoint& msgPtr)
{
  const std::string rosMessageType("mbsafemsgs/Checkpoint");

  convertToBusVariablePrimitiveArray(busPtr->nodename, busPtr->nodename_SL_Info, msgPtr.nodename, slros::EnabledWarning(rosMessageType, "nodename"));
  busPtr->seqctr = (real_T) msgPtr.seqctr;
  convertToBus(&busPtr->time, msgPtr.time);
}


// Conversions between SL_Bus_mbsafemsgs_CheckpointSequence and mbsafemsgs::msg::CheckpointSequence

void convertFromBus(mbsafemsgs::msg::CheckpointSequence& msgPtr, SL_Bus_mbsafemsgs_CheckpointSequence const* busPtr)
{
  const std::string rosMessageType("mbsafemsgs/CheckpointSequence");

  convertFromBusVariableNestedArray(msgPtr.cpseq, busPtr->cpseq, busPtr->cpseq_SL_Info);
  msgPtr.cur_cpid = (uint64_t) busPtr->cur_cpid;
  msgPtr.health =  busPtr->health;
}

void convertToBus(SL_Bus_mbsafemsgs_CheckpointSequence* busPtr, const mbsafemsgs::msg::CheckpointSequence& msgPtr)
{
  const std::string rosMessageType("mbsafemsgs/CheckpointSequence");

  convertToBusVariableNestedArray(busPtr->cpseq, busPtr->cpseq_SL_Info, msgPtr.cpseq, slros::EnabledWarning(rosMessageType, "cpseq"));
  busPtr->cur_cpid = (real_T) msgPtr.cur_cpid;
  busPtr->health =  msgPtr.health;
}

