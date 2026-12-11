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


// Conversions between SL_Bus_mbsafemsgs_Token and mbsafemsgs::msg::Token

void convertFromBus(mbsafemsgs::msg::Token& msgPtr, SL_Bus_mbsafemsgs_Token const* busPtr)
{
  const std::string rosMessageType("mbsafemsgs/Token");

  convertFromBus(msgPtr.cpseq, &busPtr->cpseq);
  convertFromBusFixedPrimitiveArray(msgPtr.functionhealths, busPtr->functionhealths);
  convertFromBusFixedPrimitiveArray(msgPtr.gatehealths, busPtr->gatehealths);
  msgPtr.mutex =  busPtr->mutex;
  msgPtr.seqctr =  busPtr->seqctr;
}

void convertToBus(SL_Bus_mbsafemsgs_Token* busPtr, const mbsafemsgs::msg::Token& msgPtr)
{
  const std::string rosMessageType("mbsafemsgs/Token");

  convertToBus(&busPtr->cpseq, msgPtr.cpseq);
  convertToBusFixedPrimitiveArray(busPtr->functionhealths, msgPtr.functionhealths, slros::NoopWarning());
  convertToBusFixedPrimitiveArray(busPtr->gatehealths, msgPtr.gatehealths, slros::NoopWarning());
  busPtr->mutex =  msgPtr.mutex;
  busPtr->seqctr =  msgPtr.seqctr;
}

