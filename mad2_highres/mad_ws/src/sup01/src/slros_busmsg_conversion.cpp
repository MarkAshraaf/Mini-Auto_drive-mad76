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

  convertToBusVariablePrimitiveArray(busPtr->nodename, busPtr->nodename_SL_Info, msgPtr.nodename, slros::DisabledWarning());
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

  convertToBusVariableNestedArray(busPtr->cpseq, busPtr->cpseq_SL_Info, msgPtr.cpseq, slros::DisabledWarning());
  busPtr->cur_cpid = (real_T) msgPtr.cur_cpid;
  busPtr->health =  msgPtr.health;
}

