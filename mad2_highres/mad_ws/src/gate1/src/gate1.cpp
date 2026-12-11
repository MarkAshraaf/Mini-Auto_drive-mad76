//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: gate1.cpp
//
// Code generated for Simulink model 'gate1'.
//
// Model version                  : 4.23
// Simulink Coder version         : 9.9 (R2023a) 19-Nov-2022
// C/C++ source code generated on : Wed Aug  9 11:13:44 2023
//
// Target selection: ert.tlc
// Embedded hardware selection: Intel->x86-64 (Linux 64)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#include "gate1.h"
#include "gate1_types.h"
#include "CheckpointSequenceMsg.h"
#include "rtwtypes.h"
#include "CheckpointMsg.h"
#include "rmw/qos_profiles.h"
#include "rmw/types.h"
#include <stddef.h>
#include "gate1_private.h"

// Function for MATLAB Function: '<S1>/MATLAB Function1'
MUTEX gate1::gate1_convert_to_enum_MUTEX(int32_T input)
{
  MUTEX output;

  // Initialize output value to default value for MUTEX (MUTEX0)
  output = MUTEX::MUTEX0;
  if ((input >= 0) && (input <= 2)) {
    // Set output value to input value if it is a member of MUTEX
    output = static_cast<MUTEX>(input);
  }

  return output;
}

//
// Output and update for atomic system:
//    '<S1>/MATLAB Function1'
//    '<S2>/MATLAB Function1'
//
void gate1::gate1_MATLABFunction1(const SL_Bus_mbsafemsgs_Token *rtu_rosmsg,
  const CHECKPOINTSEQUENCEMSG *rtu_cpseq, TOKEN *rty_msg)
{
  uint64_T tmp;
  rty_msg->cpseq = *rtu_cpseq;
  tmp = rtu_rosmsg->seqctr;
  if (rtu_rosmsg->seqctr > 255UL) {
    tmp = 255UL;
  }

  rty_msg->seqctr = static_cast<uint8_T>(tmp);
  rty_msg->mutex = gate1_convert_to_enum_MUTEX(static_cast<int32_T>
    (rtu_rosmsg->mutex));
}

//
// Output and update for atomic system:
//    '<S10>/MATLAB Function1'
//    '<S10>/MATLAB Function2'
//    '<S10>/MATLAB Function3'
//    '<S10>/MATLAB Function4'
//    '<S10>/MATLAB Function5'
//    '<S10>/MATLAB Function6'
//    '<S21>/MATLAB Function1'
//    '<S21>/MATLAB Function2'
//    '<S21>/MATLAB Function3'
//    '<S21>/MATLAB Function4'
//    ...
//
void gate1::gate1_MATLABFunction1_n(uint64_T rtu_seqctr, const
  SL_Bus_builtin_interfaces_Time *rtu_time, CHECKPOINTMSG *rty_msg)
{
  uint32_T tmp;
  rty_msg->seqctr = rtu_seqctr;
  rty_msg->time.sec = rtu_time->sec;
  tmp = rtu_time->nanosec;
  if (rtu_time->nanosec > 2147483647U) {
    tmp = 2147483647U;
  }

  rty_msg->time.nsec = static_cast<int32_T>(tmp);
  rty_msg->cpId = 1UL;
}

//
// Output and update for atomic system:
//    '<S1>/mbrt_checkpoint'
//    '<S6>/mbrt_checkpoint'
//
void gate1::gate1_mbrt_checkpoint(const TOKEN *rtu_signalIn, uint64_T rtu_seqctr,
  const uint32_T rtu_array[8], TOKEN *rty_signalOut, CHECKPOINTMSG *rty_cp,
  uint64_T rtp_P_cp_id, B_mbrt_checkpoint_gate1_T *localB)
{
  // S-Function (mbrt_gettime_ext): '<S11>/mbrt_gettime_ext' incorporates:
  //   Constant: '<S11>/Constant'

  // S-Function Block: <S11>/mbrt_gettime_ext
  {
    const uint64_T seqctr = rtu_seqctr;
    const uint64_T cpId = rtp_P_cp_id;
    const uint32_T uint32ArrayElem0 = rtu_array[0];
    const uint32_T uint32ArrayElem1 = rtu_array[1];
    const uint32_T uint32ArrayElem2 = rtu_array[2];
    const uint32_T uint32ArrayElem3 = rtu_array[3];
    const uint32_T uint32ArrayElem4 = rtu_array[4];
    const uint32_T uint32ArrayElem5 = rtu_array[5];
    const uint32_T uint32ArrayElem6 = rtu_array[6];
    const uint32_T uint32ArrayElem7 = rtu_array[7];
    uint32_T uint32Array[UINT32_ARRAY_LEN] = { uint32ArrayElem0,
      uint32ArrayElem1, uint32ArrayElem2, uint32ArrayElem3, uint32ArrayElem4,
      uint32ArrayElem5, uint32ArrayElem6, uint32ArrayElem7 };

    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    localB->mbrt_gettime_ext[0] = (int32_T)ts.tv_sec;
    localB->mbrt_gettime_ext[1] = (int32_T)ts.tv_nsec;
    tracepoint(mbsafe, cp, seqctr, cpId, uint32Array);
  }

  // BusCreator: '<S11>/Bus Creator1' incorporates:
  //   Constant: '<S11>/Constant'

  rty_cp->seqctr = rtu_seqctr;
  rty_cp->cpId = rtp_P_cp_id;
  rty_cp->time.sec = localB->mbrt_gettime_ext[0];
  rty_cp->time.nsec = localB->mbrt_gettime_ext[1];

  // SignalConversion generated from: '<S11>/signalIn'
  *rty_signalOut = *rtu_signalIn;
}

// Function for Chart: '<S30>/gate'
MUTEX gate1::gate1_convert_to_enum_MUTEX_i(int32_T input)
{
  MUTEX output;

  // Initialize output value to default value for MUTEX (MUTEX0)
  output = MUTEX::MUTEX0;
  if ((input >= 0) && (input <= 2)) {
    // Set output value to input value if it is a member of MUTEX
    output = static_cast<MUTEX>(input);
  }

  return output;
}

void gate1::gate1_SystemCore_setup(ros_slros2_internal_block_Sub_T *obj)
{
  static const char_T tmp[22]{ '/', 'm', 'a', 'd', '/', 'c', 'a', 'r', '0', '/',
    'g', 'a', 't', 'e', '0', '/', 't', 'o', 'k', 'e', 'n', '0' };

  rmw_qos_durability_policy_t durability;
  rmw_qos_history_policy_t history;
  rmw_qos_profile_t qos_profile;
  rmw_qos_reliability_policy_t reliability;
  char_T b_zeroDelimTopic[23];
  obj->isInitialized = 1;
  qos_profile = rmw_qos_profile_default;
  history = RMW_QOS_POLICY_HISTORY_KEEP_LAST;
  reliability = RMW_QOS_POLICY_RELIABILITY_BEST_EFFORT;
  durability = RMW_QOS_POLICY_DURABILITY_VOLATILE;
  SET_QOS_VALUES(qos_profile, history, (size_t)1.0, durability, reliability);
  for (int32_T i{0}; i < 22; i++) {
    b_zeroDelimTopic[i] = tmp[i];
  }

  b_zeroDelimTopic[22] = '\x00';
  Sub_gate1_2266.createSubscriber(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

void gate1::gate1_SystemCore_setup_i(ros_slros2_internal_block_Sub_T *obj)
{
  static const char_T tmp[22]{ '/', 'm', 'a', 'd', '/', 'c', 'a', 'r', '0', '/',
    'g', 'a', 't', 'e', '0', '/', 't', 'o', 'k', 'e', 'n', '1' };

  rmw_qos_durability_policy_t durability;
  rmw_qos_history_policy_t history;
  rmw_qos_profile_t qos_profile;
  rmw_qos_reliability_policy_t reliability;
  char_T b_zeroDelimTopic[23];
  obj->isInitialized = 1;
  qos_profile = rmw_qos_profile_default;
  history = RMW_QOS_POLICY_HISTORY_KEEP_LAST;
  reliability = RMW_QOS_POLICY_RELIABILITY_BEST_EFFORT;
  durability = RMW_QOS_POLICY_DURABILITY_VOLATILE;
  SET_QOS_VALUES(qos_profile, history, (size_t)1.0, durability, reliability);
  for (int32_T i{0}; i < 22; i++) {
    b_zeroDelimTopic[i] = tmp[i];
  }

  b_zeroDelimTopic[22] = '\x00';
  Sub_gate1_2291.createSubscriber(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

void gate1::gate1_SystemCore_setup_idvm(ros_slros2_internal_block_Pub_T *obj)
{
  static const char_T tmp[22]{ '/', 'm', 'a', 'd', '/', 'c', 'a', 'r', '0', '/',
    'g', 'a', 't', 'e', '1', '/', 't', 'o', 'k', 'e', 'n', '0' };

  rmw_qos_durability_policy_t durability;
  rmw_qos_history_policy_t history;
  rmw_qos_profile_t qos_profile;
  rmw_qos_reliability_policy_t reliability;
  char_T b_zeroDelimTopic[23];
  obj->isInitialized = 1;
  qos_profile = rmw_qos_profile_default;
  history = RMW_QOS_POLICY_HISTORY_KEEP_LAST;
  reliability = RMW_QOS_POLICY_RELIABILITY_BEST_EFFORT;
  durability = RMW_QOS_POLICY_DURABILITY_VOLATILE;
  SET_QOS_VALUES(qos_profile, history, (size_t)1.0, durability, reliability);
  for (int32_T i{0}; i < 22; i++) {
    b_zeroDelimTopic[i] = tmp[i];
  }

  b_zeroDelimTopic[22] = '\x00';
  Pub_gate1_2323.createPublisher(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

void gate1::gate1_SystemCore_setup_idvmn(ros_slros2_internal_block_Pub_T *obj)
{
  static const char_T tmp[22]{ '/', 'm', 'a', 'd', '/', 'c', 'a', 'r', '0', '/',
    'g', 'a', 't', 'e', '1', '/', 't', 'o', 'k', 'e', 'n', '1' };

  rmw_qos_durability_policy_t durability;
  rmw_qos_history_policy_t history;
  rmw_qos_profile_t qos_profile;
  rmw_qos_reliability_policy_t reliability;
  char_T b_zeroDelimTopic[23];
  obj->isInitialized = 1;
  qos_profile = rmw_qos_profile_default;
  history = RMW_QOS_POLICY_HISTORY_KEEP_LAST;
  reliability = RMW_QOS_POLICY_RELIABILITY_BEST_EFFORT;
  durability = RMW_QOS_POLICY_DURABILITY_VOLATILE;
  SET_QOS_VALUES(qos_profile, history, (size_t)1.0, durability, reliability);
  for (int32_T i{0}; i < 22; i++) {
    b_zeroDelimTopic[i] = tmp[i];
  }

  b_zeroDelimTopic[22] = '\x00';
  Pub_gate1_2324.createPublisher(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

void gate1::gate1_SystemCore_setup_idv(ros_slros2_internal_block_Pub_T *obj)
{
  static const char_T tmp[19]{ '/', 'm', 'a', 'd', '/', 'c', 'a', 'r', '0', '/',
    'c', 'a', 'r', 'i', 'n', 'p', 'u', 't', 's' };

  rmw_qos_durability_policy_t durability;
  rmw_qos_history_policy_t history;
  rmw_qos_profile_t qos_profile;
  rmw_qos_reliability_policy_t reliability;
  char_T b_zeroDelimTopic[20];
  obj->isInitialized = 1;
  qos_profile = rmw_qos_profile_default;
  history = RMW_QOS_POLICY_HISTORY_KEEP_LAST;
  reliability = RMW_QOS_POLICY_RELIABILITY_RELIABLE;
  durability = RMW_QOS_POLICY_DURABILITY_VOLATILE;
  SET_QOS_VALUES(qos_profile, history, (size_t)1.0, durability, reliability);
  for (int32_T i{0}; i < 19; i++) {
    b_zeroDelimTopic[i] = tmp[i];
  }

  b_zeroDelimTopic[19] = '\x00';
  Pub_gate1_2195.createPublisher(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

void gate1::gate1_SystemCore_setup_id(ros_slros2_internal_block_Sub_T *obj)
{
  static const char_T tmp[24]{ '/', 'm', 'a', 'd', '/', 'c', 'a', 'r', '0', '/',
    's', 'u', 'p', '1', '/', 'c', 'a', 'r', 'i', 'n', 'p', 'u', 't', 's' };

  rmw_qos_durability_policy_t durability;
  rmw_qos_history_policy_t history;
  rmw_qos_profile_t qos_profile;
  rmw_qos_reliability_policy_t reliability;
  obj->isInitialized = 1;
  qos_profile = rmw_qos_profile_default;
  history = RMW_QOS_POLICY_HISTORY_KEEP_LAST;
  reliability = RMW_QOS_POLICY_RELIABILITY_RELIABLE;
  durability = RMW_QOS_POLICY_DURABILITY_VOLATILE;
  SET_QOS_VALUES(qos_profile, history, (size_t)1.0, durability, reliability);
  for (int32_T i{0}; i < 24; i++) {
    gate1_B.b_zeroDelimTopic[i] = tmp[i];
  }

  gate1_B.b_zeroDelimTopic[24] = '\x00';
  Sub_gate1_2177.createSubscriber(&gate1_B.b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

// Model step function
void gate1::step()
{
  uint64_T tmp_1;
  int32_T tmp;
  int32_T tmp_0;
  uint8_T tmp_2;
  boolean_T guard1;
  boolean_T guard2;
  boolean_T rtb_AND;
  TOKENSTATE rtb_Switch1;
  TOKENSTATE rtb_Switch1_j2;
  TOKENSTATE rtb_Switch1_m;
  TOKENSTATE rtb_Switch1_o;

  // MATLABSystem: '<S61>/SourceBlock'
  rtb_AND = Sub_gate1_2177.getLatestMessage(&gate1_B.BusAssignment_b);

  // Outputs for Enabled SubSystem: '<S61>/Enabled Subsystem' incorporates:
  //   EnablePort: '<S68>/Enable'

  if (rtb_AND) {
    // SignalConversion generated from: '<S68>/In1'
    gate1_B.In1_e = gate1_B.BusAssignment_b;
  }

  // End of MATLABSystem: '<S61>/SourceBlock'
  // End of Outputs for SubSystem: '<S61>/Enabled Subsystem'

  // MATLAB Function: '<S58>/MATLAB Function'
  gate1_MATLABFunction1_n(gate1_B.In1_e.cpseq.cpseq[0].seqctr,
    &gate1_B.In1_e.cpseq.cpseq[0].time, &gate1_B.msg_b);

  // MATLAB Function: '<S58>/MATLAB Function1'
  gate1_MATLABFunction1_n(gate1_B.In1_e.cpseq.cpseq[1].seqctr,
    &gate1_B.In1_e.cpseq.cpseq[1].time, &gate1_B.msg_c4);

  // MATLAB Function: '<S58>/MATLAB Function2'
  gate1_MATLABFunction1_n(gate1_B.In1_e.cpseq.cpseq[2].seqctr,
    &gate1_B.In1_e.cpseq.cpseq[2].time, &gate1_B.msg_j);

  // MATLAB Function: '<S58>/MATLAB Function3'
  gate1_MATLABFunction1_n(gate1_B.In1_e.cpseq.cpseq[3].seqctr,
    &gate1_B.In1_e.cpseq.cpseq[3].time, &gate1_B.msg_n);

  // MATLAB Function: '<S58>/MATLAB Function4'
  gate1_MATLABFunction1_n(gate1_B.In1_e.cpseq.cpseq[4].seqctr,
    &gate1_B.In1_e.cpseq.cpseq[4].time, &gate1_B.msg_a);

  // MATLAB Function: '<S58>/MATLAB Function5'
  gate1_MATLABFunction1_n(gate1_B.In1_e.cpseq.cpseq[5].seqctr,
    &gate1_B.In1_e.cpseq.cpseq[5].time, &gate1_B.msg_i);

  // BusCreator generated from: '<S4>/MATLAB Function' incorporates:
  //   Concatenate: '<S58>/Vector Concatenate'

  gate1_B.rtb_BusConversion_InsertedFor_m = gate1_B.msg_b;
  gate1_B.rtb_BusConversion_InsertedFo_cl = gate1_B.msg_c4;
  gate1_B.rtb_BusConversion_InsertedFor_k = gate1_B.msg_j;
  gate1_B.rtb_BusConversion_InsertedFo_cx = gate1_B.msg_n;
  gate1_B.rtb_BusConversion_InsertedFor_b = gate1_B.msg_a;

  // Outputs for Atomic SubSystem: '<Root>/Subsystem'
  // MATLABSystem: '<S9>/SourceBlock'
  rtb_AND = Sub_gate1_2266.getLatestMessage(&gate1_B.BusAssignment);

  // Outputs for Enabled SubSystem: '<S9>/Enabled Subsystem' incorporates:
  //   EnablePort: '<S12>/Enable'

  if (rtb_AND) {
    // SignalConversion generated from: '<S12>/In1'
    gate1_B.In1_p = gate1_B.BusAssignment;
  }

  // End of MATLABSystem: '<S9>/SourceBlock'
  // End of Outputs for SubSystem: '<S9>/Enabled Subsystem'

  // MATLAB Function: '<S10>/MATLAB Function1'
  gate1_MATLABFunction1_n(gate1_B.In1_p.cpseq.cpseq[0].seqctr,
    &gate1_B.In1_p.cpseq.cpseq[0].time, &gate1_B.msg_i);

  // MATLAB Function: '<S10>/MATLAB Function2'
  gate1_MATLABFunction1_n(gate1_B.In1_p.cpseq.cpseq[1].seqctr,
    &gate1_B.In1_p.cpseq.cpseq[1].time, &gate1_B.msg_a);

  // MATLAB Function: '<S10>/MATLAB Function3'
  gate1_MATLABFunction1_n(gate1_B.In1_p.cpseq.cpseq[2].seqctr,
    &gate1_B.In1_p.cpseq.cpseq[2].time, &gate1_B.msg_n);

  // MATLAB Function: '<S10>/MATLAB Function4'
  gate1_MATLABFunction1_n(gate1_B.In1_p.cpseq.cpseq[3].seqctr,
    &gate1_B.In1_p.cpseq.cpseq[3].time, &gate1_B.msg_j);

  // MATLAB Function: '<S10>/MATLAB Function5'
  gate1_MATLABFunction1_n(gate1_B.In1_p.cpseq.cpseq[4].seqctr,
    &gate1_B.In1_p.cpseq.cpseq[4].time, &gate1_B.msg_c4);

  // MATLAB Function: '<S10>/MATLAB Function6'
  gate1_MATLABFunction1_n(gate1_B.In1_p.cpseq.cpseq[5].seqctr,
    &gate1_B.In1_p.cpseq.cpseq[5].time, &gate1_B.msg_b);

  // BusCreator generated from: '<S1>/MATLAB Function1' incorporates:
  //   Concatenate: '<S10>/Vector Concatenate'

  gate1_B.BusConversion_InsertedFo_cc.cpseq[0] = gate1_B.msg_i;
  gate1_B.BusConversion_InsertedFo_cc.cpseq[1] = gate1_B.msg_a;
  gate1_B.BusConversion_InsertedFo_cc.cpseq[2] = gate1_B.msg_n;
  gate1_B.BusConversion_InsertedFo_cc.cpseq[3] = gate1_B.msg_j;
  gate1_B.BusConversion_InsertedFo_cc.cpseq[4] = gate1_B.msg_c4;
  gate1_B.BusConversion_InsertedFo_cc.cpseq[5] = gate1_B.msg_b;
  gate1_B.BusConversion_InsertedFo_cc.health = gate1_B.In1_p.cpseq.health;

  // MATLAB Function: '<S1>/MATLAB Function1'
  gate1_MATLABFunction1(&gate1_B.In1_p, &gate1_B.BusConversion_InsertedFo_cc,
                        &gate1_B.msg);

  // MATLAB Function: '<S1>/Extract seqctr mutex'
  tmp_1 = gate1_B.msg.cpseq.cpseq[1].seqctr;
  if (gate1_B.msg.cpseq.cpseq[1].seqctr > 4294967295UL) {
    tmp_1 = 4294967295UL;
  }

  gate1_B.y_a[0] = static_cast<uint32_T>(tmp_1);
  tmp_1 = static_cast<uint64_T>(gate1_B.msg.mutex);
  if (static_cast<uint64_T>(gate1_B.msg.mutex) > 4294967295UL) {
    tmp_1 = 4294967295UL;
  }

  gate1_B.y_a[1] = static_cast<uint32_T>(tmp_1);
  gate1_B.y_a[2] = 0U;
  gate1_B.y_a[3] = 0U;
  gate1_B.y_a[4] = 0U;
  gate1_B.y_a[5] = 0U;
  gate1_B.y_a[6] = 0U;
  gate1_B.y_a[7] = 0U;

  // End of MATLAB Function: '<S1>/Extract seqctr mutex'

  // Outputs for Atomic SubSystem: '<S1>/mbrt_checkpoint'
  // Outputs for Atomic SubSystem: '<S1>/mbrt_checkpoint'
  gate1_mbrt_checkpoint(&gate1_B.msg, gate1_B.msg.cpseq.cpseq[1].seqctr,
                        gate1_B.y_a, &gate1_B.signalIn, &gate1_B.BusCreator1,
                        gate1_P.mbrt_checkpoint_P_cp_id,
                        &gate1_B.mbrt_checkpoint);

  // End of Outputs for SubSystem: '<S1>/mbrt_checkpoint'
  // End of Outputs for SubSystem: '<S1>/mbrt_checkpoint'
  // End of Outputs for SubSystem: '<Root>/Subsystem'

  // Outputs for Atomic SubSystem: '<Root>/Subsystem1'
  // MATLABSystem: '<S20>/SourceBlock'
  rtb_AND = Sub_gate1_2291.getLatestMessage(&gate1_B.BusAssignment);

  // Outputs for Enabled SubSystem: '<S20>/Enabled Subsystem' incorporates:
  //   EnablePort: '<S22>/Enable'

  if (rtb_AND) {
    // SignalConversion generated from: '<S22>/In1'
    gate1_B.In1 = gate1_B.BusAssignment;
  }

  // End of MATLABSystem: '<S20>/SourceBlock'
  // End of Outputs for SubSystem: '<S20>/Enabled Subsystem'

  // MATLAB Function: '<S21>/MATLAB Function1'
  gate1_MATLABFunction1_n(gate1_B.In1.cpseq.cpseq[0].seqctr,
    &gate1_B.In1.cpseq.cpseq[0].time, &gate1_B.msg_i);

  // MATLAB Function: '<S21>/MATLAB Function2'
  gate1_MATLABFunction1_n(gate1_B.In1.cpseq.cpseq[1].seqctr,
    &gate1_B.In1.cpseq.cpseq[1].time, &gate1_B.msg_a);

  // MATLAB Function: '<S21>/MATLAB Function3'
  gate1_MATLABFunction1_n(gate1_B.In1.cpseq.cpseq[2].seqctr,
    &gate1_B.In1.cpseq.cpseq[2].time, &gate1_B.msg_n);

  // MATLAB Function: '<S21>/MATLAB Function4'
  gate1_MATLABFunction1_n(gate1_B.In1.cpseq.cpseq[3].seqctr,
    &gate1_B.In1.cpseq.cpseq[3].time, &gate1_B.msg_j);

  // MATLAB Function: '<S21>/MATLAB Function5'
  gate1_MATLABFunction1_n(gate1_B.In1.cpseq.cpseq[4].seqctr,
    &gate1_B.In1.cpseq.cpseq[4].time, &gate1_B.msg_c4);

  // MATLAB Function: '<S21>/MATLAB Function6'
  gate1_MATLABFunction1_n(gate1_B.In1.cpseq.cpseq[5].seqctr,
    &gate1_B.In1.cpseq.cpseq[5].time, &gate1_B.msg_b);

  // BusCreator generated from: '<S2>/MATLAB Function1' incorporates:
  //   Concatenate: '<S21>/Vector Concatenate'

  gate1_B.BusConversion_InsertedFo_cc.cpseq[0] = gate1_B.msg_i;
  gate1_B.BusConversion_InsertedFo_cc.cpseq[1] = gate1_B.msg_a;
  gate1_B.BusConversion_InsertedFo_cc.cpseq[2] = gate1_B.msg_n;
  gate1_B.BusConversion_InsertedFo_cc.cpseq[3] = gate1_B.msg_j;
  gate1_B.BusConversion_InsertedFo_cc.cpseq[4] = gate1_B.msg_c4;
  gate1_B.BusConversion_InsertedFo_cc.cpseq[5] = gate1_B.msg_b;
  gate1_B.BusConversion_InsertedFo_cc.health = gate1_B.In1.cpseq.health;

  // MATLAB Function: '<S2>/MATLAB Function1'
  gate1_MATLABFunction1(&gate1_B.In1, &gate1_B.BusConversion_InsertedFo_cc,
                        &gate1_B.msg_c);

  // End of Outputs for SubSystem: '<Root>/Subsystem1'

  // Outputs for Atomic SubSystem: '<Root>/mbrt_gate_interface'
  // Logic: '<S29>/AND' incorporates:
  //   BusCreator generated from: '<S4>/MATLAB Function'
  //   UnitDelay: '<S29>/Unit Delay'

  rtb_AND = (gate1_B.In1_e.cpseq.health || gate1_DW.UnitDelay_DSTATE_f);

  // Outputs for Enabled SubSystem: '<S3>/gate' incorporates:
  //   EnablePort: '<S30>/Enable'

  if (rtb_AND) {
    gate1_DW.gate_MODE = true;

    // RelationalOperator: '<S45>/Relational Operator1' incorporates:
    //   UnitDelay: '<S29>/Unit Delay'
    //   UnitDelay: '<S45>/Unit Delay1'

    gate1_DW.UnitDelay_DSTATE_f = (gate1_DW.UnitDelay1_DSTATE_f !=
      gate1_B.signalIn.seqctr);

    // Math: '<S39>/Mod' incorporates:
    //   Constant: '<S39>/Constant'
    //   Sum: '<S39>/Add'
    //   Switch: '<S39>/Switch2'
    //   UnitDelay: '<S39>/Unit Delay1'
    //   UnitDelay: '<S39>/Unit Delay2'

    if (static_cast<uint8_T>(gate1_P.P_seqctr_max + 1) == 0) {
      // Switch: '<S39>/Switch2' incorporates:
      //   Constant: '<S39>/Constant1'
      //   Constant: '<S39>/Constant3'
      //   UnitDelay: '<S39>/Unit Delay1'

      if (gate1_DW.UnitDelay1_DSTATE_h) {
        tmp_2 = gate1_P.Constant1_Value_i;
      } else {
        tmp_2 = gate1_P.Constant3_Value;
      }

      gate1_DW.UnitDelay2_DSTATE = static_cast<uint8_T>(tmp_2 +
        gate1_DW.UnitDelay2_DSTATE);
    } else {
      if (gate1_DW.UnitDelay1_DSTATE_h) {
        // Switch: '<S39>/Switch2' incorporates:
        //   Constant: '<S39>/Constant1'

        tmp_2 = gate1_P.Constant1_Value_i;
      } else {
        // Switch: '<S39>/Switch2' incorporates:
        //   Constant: '<S39>/Constant3'

        tmp_2 = gate1_P.Constant3_Value;
      }

      gate1_DW.UnitDelay2_DSTATE = static_cast<uint8_T>(static_cast<uint8_T>
        (tmp_2 + gate1_DW.UnitDelay2_DSTATE) % static_cast<uint8_T>
        (gate1_P.P_seqctr_max + 1));
    }

    // End of Math: '<S39>/Mod'

    // Switch: '<S45>/Switch1' incorporates:
    //   Constant: '<S45>/Constant2'
    //   Constant: '<S45>/Constant6'
    //   Logic: '<S45>/OR'
    //   Logic: '<S45>/OR1'
    //   RelationalOperator: '<S45>/Relational Operator'
    //   UnitDelay: '<S29>/Unit Delay'
    //   UnitDelay: '<S39>/Unit Delay2'
    //   UnitDelay: '<S45>/Unit Delay'

    if (gate1_DW.UnitDelay_DSTATE_g || (gate1_DW.UnitDelay_DSTATE_f &&
         (gate1_B.signalIn.seqctr == gate1_DW.UnitDelay2_DSTATE))) {
      rtb_Switch1 = gate1_P.Constant2_Value;
    } else {
      rtb_Switch1 = gate1_P.Constant6_Value;
    }

    // End of Switch: '<S45>/Switch1'

    // Logic: '<S48>/OR1' incorporates:
    //   Constant: '<S49>/Constant'
    //   Constant: '<S50>/Constant'
    //   Logic: '<S48>/AND'
    //   RelationalOperator: '<S49>/Compare'
    //   RelationalOperator: '<S50>/Compare'
    //   UnitDelay: '<S48>/Unit Delay1'
    //   UnitDelay: '<S48>/Unit Delay2'

    gate1_DW.UnitDelay2_DSTATE_d = (((gate1_DW.UnitDelay1_DSTATE ==
      gate1_P.CompareToConstant_const_o) && (rtb_Switch1 ==
      gate1_P.CompareToConstant1_const)) || gate1_DW.UnitDelay2_DSTATE_d);

    // Switch: '<S44>/Switch' incorporates:
    //   Bias: '<S44>/Bias'
    //   Constant: '<S44>/Constant'
    //   Constant: '<S46>/Constant'
    //   Logic: '<S44>/AND'
    //   RelationalOperator: '<S46>/Compare'
    //   UnitDelay: '<S44>/Unit Delay'
    //   UnitDelay: '<S48>/Unit Delay2'

    if (gate1_DW.UnitDelay2_DSTATE_d && (rtb_Switch1 ==
         gate1_P.CompareToConstant_const_a)) {
      gate1_DW.UnitDelay_DSTATE = static_cast<uint8_T>(gate1_DW.UnitDelay_DSTATE
        + gate1_P.Bias_Bias);
    } else {
      gate1_DW.UnitDelay_DSTATE = gate1_P.Constant_Value_k;
    }

    // End of Switch: '<S44>/Switch'

    // Switch: '<S44>/Switch1' incorporates:
    //   Constant: '<S44>/Constant1'
    //   Constant: '<S47>/Constant'
    //   RelationalOperator: '<S47>/Compare'
    //   UnitDelay: '<S44>/Unit Delay'

    if (gate1_DW.UnitDelay_DSTATE >= gate1_P.CompareToConstant1_const_a) {
      rtb_Switch1_j2 = gate1_P.Constant1_Value_c;
    } else {
      rtb_Switch1_j2 = rtb_Switch1;
    }

    // End of Switch: '<S44>/Switch1'

    // RelationalOperator: '<S52>/Relational Operator' incorporates:
    //   UnitDelay: '<S29>/Unit Delay'
    //   UnitDelay: '<S39>/Unit Delay2'

    gate1_DW.UnitDelay_DSTATE_f = (gate1_B.msg_c.seqctr ==
      gate1_DW.UnitDelay2_DSTATE);

    // Switch: '<S52>/Switch1' incorporates:
    //   Constant: '<S52>/Constant2'
    //   Constant: '<S52>/Constant6'
    //   Logic: '<S52>/OR'
    //   Logic: '<S52>/OR1'
    //   RelationalOperator: '<S52>/Relational Operator1'
    //   UnitDelay: '<S29>/Unit Delay'
    //   UnitDelay: '<S52>/Unit Delay'
    //   UnitDelay: '<S52>/Unit Delay1'

    if (gate1_DW.UnitDelay_DSTATE_j || ((gate1_DW.UnitDelay1_DSTATE_i !=
          gate1_B.msg_c.seqctr) && gate1_DW.UnitDelay_DSTATE_f)) {
      rtb_Switch1_m = gate1_P.Constant2_Value_p;
    } else {
      rtb_Switch1_m = gate1_P.Constant6_Value_b;
    }

    // End of Switch: '<S52>/Switch1'

    // Logic: '<S55>/OR1' incorporates:
    //   Constant: '<S56>/Constant'
    //   Constant: '<S57>/Constant'
    //   Logic: '<S55>/AND'
    //   RelationalOperator: '<S56>/Compare'
    //   RelationalOperator: '<S57>/Compare'
    //   UnitDelay: '<S55>/Unit Delay1'
    //   UnitDelay: '<S55>/Unit Delay2'

    gate1_DW.UnitDelay2_DSTATE_e = (((gate1_DW.UnitDelay1_DSTATE_c ==
      gate1_P.CompareToConstant_const_l) && (rtb_Switch1_m ==
      gate1_P.CompareToConstant1_const_e)) || gate1_DW.UnitDelay2_DSTATE_e);

    // Switch: '<S51>/Switch' incorporates:
    //   Bias: '<S51>/Bias'
    //   Constant: '<S51>/Constant'
    //   Constant: '<S53>/Constant'
    //   Logic: '<S51>/AND'
    //   RelationalOperator: '<S53>/Compare'
    //   UnitDelay: '<S51>/Unit Delay'
    //   UnitDelay: '<S55>/Unit Delay2'

    if (gate1_DW.UnitDelay2_DSTATE_e && (rtb_Switch1_m ==
         gate1_P.CompareToConstant_const_c)) {
      gate1_DW.UnitDelay_DSTATE_a = static_cast<uint8_T>
        (gate1_DW.UnitDelay_DSTATE_a + gate1_P.Bias_Bias_p);
    } else {
      gate1_DW.UnitDelay_DSTATE_a = gate1_P.Constant_Value_j3;
    }

    // End of Switch: '<S51>/Switch'

    // Switch: '<S51>/Switch1' incorporates:
    //   Constant: '<S51>/Constant1'
    //   Constant: '<S54>/Constant'
    //   RelationalOperator: '<S54>/Compare'
    //   UnitDelay: '<S51>/Unit Delay'

    if (gate1_DW.UnitDelay_DSTATE_a >= gate1_P.CompareToConstant1_const_ad) {
      rtb_Switch1_o = gate1_P.Constant1_Value_p;
    } else {
      rtb_Switch1_o = rtb_Switch1_m;
    }

    // End of Switch: '<S51>/Switch1'

    // MATLAB Function: '<S36>/token state'
    if ((rtb_Switch1_j2 == TOKENSTATE::NEW) || (rtb_Switch1_o == TOKENSTATE::NEW))
    {
      rtb_Switch1_o = TOKENSTATE::NEW;
    } else if ((rtb_Switch1_j2 == TOKENSTATE::LOSS) && (rtb_Switch1_o ==
                TOKENSTATE::LOSS)) {
      rtb_Switch1_o = TOKENSTATE::LOSS;
    } else {
      rtb_Switch1_o = TOKENSTATE::NONE;
    }

    // End of MATLAB Function: '<S36>/token state'

    // RelationalOperator: '<S31>/Compare' incorporates:
    //   Constant: '<S31>/Constant'

    gate1_B.Compare = (rtb_Switch1_o == gate1_P.CompareToConstant_const_d);

    // RelationalOperator: '<S43>/Compare' incorporates:
    //   Constant: '<S43>/Constant'
    //   UnitDelay: '<S39>/Unit Delay1'

    gate1_DW.UnitDelay1_DSTATE_h = (rtb_Switch1_o ==
      gate1_P.CompareToConstant_const_e);

    // Switch: '<S36>/Switch' incorporates:
    //   Constant: '<S38>/Constant'
    //   RelationalOperator: '<S38>/Compare'
    //   SignalConversion generated from: '<S11>/signalIn'

    if (rtb_Switch1_j2 == gate1_P.CompareToConstant_const_lf) {
      gate1_B.Switch = gate1_B.signalIn;
    } else {
      gate1_B.Switch = gate1_B.msg_c;
    }

    // End of Switch: '<S36>/Switch'

    // Chart: '<S30>/gate' incorporates:
    //   BusCreator generated from: '<S4>/MATLAB Function'
    //   Switch: '<S36>/Switch'

    if (gate1_DW.is_active_c24_mbrt_lib_level2 == 0U) {
      gate1_DW.is_active_c24_mbrt_lib_level2 = 1U;
      guard1 = false;
      guard2 = false;
      if (!gate1_P.gate_P_v.initEn) {
        if (gate1_B.In1_e.cpseq.health && (((gate1_B.Switch.mutex == MUTEX::
               NOMUTEX) && (rtb_Switch1_o == TOKENSTATE::NEW)) || (rtb_Switch1_o
              == TOKENSTATE::LOSS))) {
          guard1 = true;
        } else {
          guard2 = true;
        }
      } else if (!gate1_B.In1_e.cpseq.health) {
        guard2 = true;
      } else {
        guard1 = true;
      }

      if (guard2) {
        gate1_B.mode = gateModeType::NoMutex;
        gate1_B.txToken = gate1_B.Switch;
        if (gate1_B.txToken.mutex == gate1_convert_to_enum_MUTEX_i
            (static_cast<int32_T>(gate1_P.gate_P_v.ch))) {
          gate1_B.txToken.mutex = MUTEX::NOMUTEX;
        }

        tmp_0 = static_cast<int32_T>(gate1_B.txToken.seqctr + 1U);
        if (gate1_B.txToken.seqctr + 1U > 255U) {
          tmp_0 = 255;
        }

        tmp = static_cast<int32_T>(gate1_P.P_seqctr_max + 1U);
        if (gate1_P.P_seqctr_max + 1U > 255U) {
          tmp = 255;
        }

        gate1_B.txToken.seqctr = static_cast<uint8_T>(static_cast<uint8_T>(tmp_0)
          - static_cast<uint8_T>(static_cast<uint32_T>(static_cast<uint8_T>
          (tmp_0)) / static_cast<uint8_T>(tmp) * static_cast<uint8_T>(tmp)));
      }

      if (guard1) {
        gate1_B.mode = gateModeType::OwnsMutex;
        gate1_B.txToken = gate1_B.Switch;
        tmp_0 = static_cast<int32_T>(gate1_B.txToken.seqctr + 1U);
        if (gate1_B.txToken.seqctr + 1U > 255U) {
          tmp_0 = 255;
        }

        tmp = static_cast<int32_T>(gate1_P.P_seqctr_max + 1U);
        if (gate1_P.P_seqctr_max + 1U > 255U) {
          tmp = 255;
        }

        gate1_B.txToken.seqctr = static_cast<uint8_T>(static_cast<uint8_T>(tmp_0)
          - static_cast<uint8_T>(static_cast<uint32_T>(static_cast<uint8_T>
          (tmp_0)) / static_cast<uint8_T>(tmp) * static_cast<uint8_T>(tmp)));
        gate1_B.txToken.mutex = gate1_convert_to_enum_MUTEX_i
          (static_cast<int32_T>(gate1_P.gate_P_v.ch));
      }
    } else if (gate1_B.mode == gateModeType::NoMutex) {
      if ((rtb_Switch1_o == TOKENSTATE::NEW) || (rtb_Switch1_o == TOKENSTATE::
           LOSS)) {
        if (gate1_B.In1_e.cpseq.health && (((gate1_B.Switch.mutex == MUTEX::
               NOMUTEX) && (rtb_Switch1_o == TOKENSTATE::NEW)) || (rtb_Switch1_o
              == TOKENSTATE::LOSS))) {
          gate1_B.mode = gateModeType::OwnsMutex;
          gate1_B.txToken = gate1_B.Switch;
          tmp_0 = static_cast<int32_T>(gate1_B.txToken.seqctr + 1U);
          if (gate1_B.txToken.seqctr + 1U > 255U) {
            tmp_0 = 255;
          }

          tmp = static_cast<int32_T>(gate1_P.P_seqctr_max + 1U);
          if (gate1_P.P_seqctr_max + 1U > 255U) {
            tmp = 255;
          }

          gate1_B.txToken.seqctr = static_cast<uint8_T>(static_cast<uint8_T>
            (tmp_0) - static_cast<uint8_T>(static_cast<uint32_T>(static_cast<
            uint8_T>(tmp_0)) / static_cast<uint8_T>(tmp) * static_cast<uint8_T>
            (tmp)));
          gate1_B.txToken.mutex = gate1_convert_to_enum_MUTEX_i
            (static_cast<int32_T>(gate1_P.gate_P_v.ch));
        } else {
          gate1_B.mode = gateModeType::NoMutex;
          gate1_B.txToken = gate1_B.Switch;
          if (gate1_B.txToken.mutex == gate1_convert_to_enum_MUTEX_i(
               static_cast<int32_T>(gate1_P.gate_P_v.ch))) {
            gate1_B.txToken.mutex = MUTEX::NOMUTEX;
          }

          tmp_0 = static_cast<int32_T>(gate1_B.txToken.seqctr + 1U);
          if (gate1_B.txToken.seqctr + 1U > 255U) {
            tmp_0 = 255;
          }

          tmp = static_cast<int32_T>(gate1_P.P_seqctr_max + 1U);
          if (gate1_P.P_seqctr_max + 1U > 255U) {
            tmp = 255;
          }

          gate1_B.txToken.seqctr = static_cast<uint8_T>(static_cast<uint8_T>
            (tmp_0) - static_cast<uint8_T>(static_cast<uint32_T>(static_cast<
            uint8_T>(tmp_0)) / static_cast<uint8_T>(tmp) * static_cast<uint8_T>
            (tmp)));
        }
      }

      // State OwnsMutex
    } else if (rtb_Switch1_o == TOKENSTATE::NEW) {
      if (!gate1_B.In1_e.cpseq.health) {
        gate1_B.mode = gateModeType::NoMutex;
        gate1_B.txToken = gate1_B.Switch;
        if (gate1_B.txToken.mutex == gate1_convert_to_enum_MUTEX_i
            (static_cast<int32_T>(gate1_P.gate_P_v.ch))) {
          gate1_B.txToken.mutex = MUTEX::NOMUTEX;
        }

        tmp_0 = static_cast<int32_T>(gate1_B.txToken.seqctr + 1U);
        if (gate1_B.txToken.seqctr + 1U > 255U) {
          tmp_0 = 255;
        }

        tmp = static_cast<int32_T>(gate1_P.P_seqctr_max + 1U);
        if (gate1_P.P_seqctr_max + 1U > 255U) {
          tmp = 255;
        }

        gate1_B.txToken.seqctr = static_cast<uint8_T>(static_cast<uint8_T>(tmp_0)
          - static_cast<uint8_T>(static_cast<uint32_T>(static_cast<uint8_T>
          (tmp_0)) / static_cast<uint8_T>(tmp) * static_cast<uint8_T>(tmp)));
      } else {
        gate1_B.mode = gateModeType::OwnsMutex;
        gate1_B.txToken = gate1_B.Switch;
        tmp_0 = static_cast<int32_T>(gate1_B.txToken.seqctr + 1U);
        if (gate1_B.txToken.seqctr + 1U > 255U) {
          tmp_0 = 255;
        }

        tmp = static_cast<int32_T>(gate1_P.P_seqctr_max + 1U);
        if (gate1_P.P_seqctr_max + 1U > 255U) {
          tmp = 255;
        }

        gate1_B.txToken.seqctr = static_cast<uint8_T>(static_cast<uint8_T>(tmp_0)
          - static_cast<uint8_T>(static_cast<uint32_T>(static_cast<uint8_T>
          (tmp_0)) / static_cast<uint8_T>(tmp) * static_cast<uint8_T>(tmp)));
        gate1_B.txToken.mutex = gate1_convert_to_enum_MUTEX_i
          (static_cast<int32_T>(gate1_P.gate_P_v.ch));
      }
    }

    // End of Chart: '<S30>/gate'

    // Logic: '<S34>/AND1' incorporates:
    //   BusCreator generated from: '<S4>/MATLAB Function'
    //   Constant: '<S37>/Constant'
    //   DataTypeConversion: '<S87>/Data Type Conversion'
    //   RelationalOperator: '<S37>/Compare'
    //   RelationalOperator: '<S59>/FixPt Relational Operator'
    //   UnitDelay: '<S59>/Delay Input1'
    //
    //  Block description for '<S59>/Delay Input1':
    //
    //   Store in Global RAM

    gate1_B.AND1 = ((gate1_B.txToken.mutex == gate1_P.CompareToConstant_const) &&
                    gate1_B.In1_e.cpseq.health && (gate1_B.In1_e.cpseq.cpseq[2].
      seqctr != gate1_DW.DelayInput1_DSTATE));

    // Update for UnitDelay: '<S45>/Unit Delay' incorporates:
    //   Constant: '<S45>/Constant4'

    gate1_DW.UnitDelay_DSTATE_g = gate1_P.Constant4_Value;

    // Update for UnitDelay: '<S45>/Unit Delay1'
    gate1_DW.UnitDelay1_DSTATE_f = gate1_B.signalIn.seqctr;

    // Update for UnitDelay: '<S48>/Unit Delay1'
    gate1_DW.UnitDelay1_DSTATE = rtb_Switch1;

    // Update for UnitDelay: '<S52>/Unit Delay' incorporates:
    //   Constant: '<S52>/Constant4'

    gate1_DW.UnitDelay_DSTATE_j = gate1_P.Constant4_Value_j;

    // Update for UnitDelay: '<S52>/Unit Delay1'
    gate1_DW.UnitDelay1_DSTATE_i = gate1_B.msg_c.seqctr;

    // Update for UnitDelay: '<S55>/Unit Delay1'
    gate1_DW.UnitDelay1_DSTATE_c = rtb_Switch1_m;
  } else if (gate1_DW.gate_MODE) {
    // Disable for Logic: '<S34>/AND1' incorporates:
    //   Outport: '<S30>/txMessageEn'

    gate1_B.AND1 = gate1_P.txMessageEn_Y0;

    // Disable for RelationalOperator: '<S31>/Compare' incorporates:
    //   Outport: '<S30>/txTokenEn'

    gate1_B.Compare = gate1_P.txTokenEn_Y0;
    gate1_DW.gate_MODE = false;
  }

  // End of Outputs for SubSystem: '<S3>/gate'

  // Update for UnitDelay: '<S29>/Unit Delay'
  gate1_DW.UnitDelay_DSTATE_f = rtb_AND;

  // End of Outputs for SubSystem: '<Root>/mbrt_gate_interface'

  // Outputs for Enabled SubSystem: '<Root>/send token' incorporates:
  //   EnablePort: '<S6>/Enable'

  if (gate1_B.Compare) {
    // MATLAB Function: '<S6>/Extract seqctr mutex'
    tmp_1 = gate1_B.BusCreator1.seqctr;
    if (gate1_B.BusCreator1.seqctr > 4294967295UL) {
      tmp_1 = 4294967295UL;
    }

    gate1_B.y[0] = static_cast<uint32_T>(tmp_1);
    tmp_1 = static_cast<uint64_T>(gate1_B.txToken.mutex);
    if (static_cast<uint64_T>(gate1_B.txToken.mutex) > 4294967295UL) {
      tmp_1 = 4294967295UL;
    }

    gate1_B.y[1] = static_cast<uint32_T>(tmp_1);
    gate1_B.y[2] = 0U;
    gate1_B.y[3] = 0U;
    gate1_B.y[4] = 0U;
    gate1_B.y[5] = 0U;
    gate1_B.y[6] = 0U;
    gate1_B.y[7] = 0U;

    // End of MATLAB Function: '<S6>/Extract seqctr mutex'

    // Outputs for Atomic SubSystem: '<S6>/mbrt_checkpoint'
    // Outputs for Atomic SubSystem: '<S6>/mbrt_checkpoint'
    gate1_mbrt_checkpoint(&gate1_B.txToken, gate1_B.BusCreator1.seqctr,
                          gate1_B.y, &gate1_B.signalIn, &gate1_B.msg_b,
                          gate1_P.mbrt_checkpoint_P_cp_id_k,
                          &gate1_B.mbrt_checkpoint_f);

    // End of Outputs for SubSystem: '<S6>/mbrt_checkpoint'
    // End of Outputs for SubSystem: '<S6>/mbrt_checkpoint'

    // BusAssignment: '<S95>/Bus Assignment' incorporates:
    //   BusAssignment: '<S79>/Bus Assignment'
    //   BusCreator: '<S11>/Bus Creator1'
    //   BusCreator: '<S88>/Bus Creator'
    //   Concatenate: '<S88>/Vector Concatenate'
    //   Constant: '<S101>/Constant'
    //   DataTypeConversion: '<S95>/Data Type Conversion4'

    gate1_B.BusAssignment_h = gate1_P.Constant_Value_o;
    gate1_B.BusAssignment_h.seqctr = gate1_B.BusCreator1.seqctr;
    gate1_B.BusAssignment_h.time.sec = gate1_B.BusCreator1.time.sec;
    gate1_B.BusAssignment_h.time.nanosec = static_cast<uint32_T>
      (gate1_B.BusCreator1.time.nsec);

    // BusAssignment: '<S96>/Bus Assignment' incorporates:
    //   BusAssignment: '<S78>/Bus Assignment'
    //   BusCreator: '<S88>/Bus Creator'
    //   BusCreator: '<S89>/Bus Creator1'
    //   Concatenate: '<S88>/Vector Concatenate'
    //   Constant: '<S102>/Constant'
    //   DataTypeConversion: '<S96>/Data Type Conversion4'

    gate1_B.BusAssignment_j = gate1_P.Constant_Value_nb;
    gate1_B.BusAssignment_j.seqctr = gate1_B.msg_b.seqctr;
    gate1_B.BusAssignment_j.time.sec = gate1_B.msg_b.time.sec;
    gate1_B.BusAssignment_j.time.nanosec = static_cast<uint32_T>
      (gate1_B.msg_b.time.nsec);

    // BusAssignment: '<S97>/Bus Assignment' incorporates:
    //   BusAssignment: '<S77>/Bus Assignment'
    //   BusCreator: '<S88>/Bus Creator'
    //   Concatenate: '<S88>/Vector Concatenate'
    //   Constant: '<S103>/Constant'
    //   Constant: '<S88>/Constant'
    //   DataTypeConversion: '<S97>/Data Type Conversion4'

    gate1_B.BusAssignment_m = gate1_P.Constant_Value_my;
    gate1_B.BusAssignment_m.seqctr = gate1_P.P_cp.seqctr;
    gate1_B.BusAssignment_m.time.sec = gate1_P.P_cp.time.sec;
    gate1_B.BusAssignment_m.time.nanosec = static_cast<uint32_T>
      (gate1_P.P_cp.time.nsec);

    // BusAssignment: '<S98>/Bus Assignment' incorporates:
    //   BusAssignment: '<S76>/Bus Assignment'
    //   BusAssignment: '<S97>/Bus Assignment'
    //   BusCreator: '<S88>/Bus Creator'
    //   Concatenate: '<S88>/Vector Concatenate'
    //   Constant: '<S104>/Constant'
    //   Constant: '<S88>/Constant'
    //   DataTypeConversion: '<S97>/Data Type Conversion4'

    gate1_B.BusAssignment_p = gate1_P.Constant_Value_ml;
    gate1_B.BusAssignment_p.seqctr = gate1_P.P_cp.seqctr;
    gate1_B.BusAssignment_p.time.sec = gate1_P.P_cp.time.sec;
    gate1_B.BusAssignment_p.time.nanosec = static_cast<uint32_T>
      (gate1_P.P_cp.time.nsec);

    // BusAssignment: '<S99>/Bus Assignment' incorporates:
    //   BusAssignment: '<S75>/Bus Assignment'
    //   BusAssignment: '<S97>/Bus Assignment'
    //   BusCreator: '<S88>/Bus Creator'
    //   Concatenate: '<S88>/Vector Concatenate'
    //   Constant: '<S105>/Constant'
    //   Constant: '<S88>/Constant'
    //   DataTypeConversion: '<S97>/Data Type Conversion4'

    gate1_B.BusAssignment_d = gate1_P.Constant_Value_f;
    gate1_B.BusAssignment_d.seqctr = gate1_P.P_cp.seqctr;
    gate1_B.BusAssignment_d.time.sec = gate1_P.P_cp.time.sec;
    gate1_B.BusAssignment_d.time.nanosec = static_cast<uint32_T>
      (gate1_P.P_cp.time.nsec);

    // BusAssignment: '<S100>/Bus Assignment' incorporates:
    //   BusAssignment: '<S74>/Bus Assignment'
    //   BusAssignment: '<S97>/Bus Assignment'
    //   BusCreator: '<S88>/Bus Creator'
    //   Concatenate: '<S88>/Vector Concatenate'
    //   Constant: '<S106>/Constant'
    //   Constant: '<S88>/Constant'
    //   DataTypeConversion: '<S97>/Data Type Conversion4'

    gate1_B.BusAssignment_jh = gate1_P.Constant_Value_b;
    gate1_B.BusAssignment_jh.seqctr = gate1_P.P_cp.seqctr;
    gate1_B.BusAssignment_jh.time.sec = gate1_P.P_cp.time.sec;
    gate1_B.BusAssignment_jh.time.nanosec = static_cast<uint32_T>
      (gate1_P.P_cp.time.nsec);

    // BusAssignment: '<S93>/Bus Assignment2' incorporates:
    //   BusAssignment: '<S72>/Bus Assignment2'
    //   BusAssignment: '<S74>/Bus Assignment'
    //   BusAssignment: '<S75>/Bus Assignment'
    //   BusAssignment: '<S76>/Bus Assignment'
    //   BusAssignment: '<S77>/Bus Assignment'
    //   BusAssignment: '<S78>/Bus Assignment'
    //   BusAssignment: '<S79>/Bus Assignment'
    //   Concatenate: '<S93>/Vector Concatenate'
    //   Constant: '<S93>/Constant'
    //   Constant: '<S93>/Constant1'
    //   Constant: '<S94>/Constant'

    gate1_B.BusAssignment2 = gate1_P.Constant_Value_gk;
    gate1_B.BusAssignment2.cpseq[0] = gate1_B.BusAssignment_h;
    gate1_B.BusAssignment2.cpseq[1] = gate1_B.BusAssignment_j;
    gate1_B.BusAssignment2.cpseq[2] = gate1_B.BusAssignment_m;
    gate1_B.BusAssignment2.cpseq[3] = gate1_B.BusAssignment_p;
    gate1_B.BusAssignment2.cpseq[4] = gate1_B.BusAssignment_d;
    gate1_B.BusAssignment2.cpseq[5] = gate1_B.BusAssignment_jh;
    gate1_B.BusAssignment2.cpseq_SL_Info.CurrentLength = gate1_ConstB.Width;
    gate1_B.BusAssignment2.cur_cpid = gate1_P.Constant1_Value_e;
    gate1_B.BusAssignment2.health = gate1_P.Constant_Value_c;

    // DataTypeConversion: '<S87>/Data Type Conversion' incorporates:
    //   UnitDelay: '<S59>/Delay Input1'
    //
    //  Block description for '<S59>/Delay Input1':
    //
    //   Store in Global RAM

    gate1_DW.DelayInput1_DSTATE = gate1_B.signalIn.seqctr;

    // BusAssignment: '<S87>/Bus Assignment' incorporates:
    //   BusAssignment: '<S72>/Bus Assignment2'
    //   Constant: '<S90>/Constant'
    //   DataTypeConversion: '<S87>/Data Type Conversion'
    //   DataTypeConversion: '<S87>/Data Type Conversion1'
    //   UnitDelay: '<S59>/Delay Input1'
    //
    //  Block description for '<S59>/Delay Input1':
    //
    //   Store in Global RAM

    gate1_B.BusAssignment = gate1_P.Constant_Value_d;
    gate1_B.BusAssignment.seqctr = gate1_DW.DelayInput1_DSTATE;
    gate1_B.BusAssignment.mutex = static_cast<uint8_T>(gate1_B.signalIn.mutex);
    gate1_B.BusAssignment.cpseq = gate1_B.BusAssignment2;

    // MATLABSystem: '<S91>/SinkBlock' incorporates:
    //   BusAssignment: '<S87>/Bus Assignment'

    Pub_gate1_2323.publish(&gate1_B.BusAssignment);

    // MATLABSystem: '<S92>/SinkBlock' incorporates:
    //   BusAssignment: '<S87>/Bus Assignment'

    Pub_gate1_2324.publish(&gate1_B.BusAssignment);
  }

  // End of Outputs for SubSystem: '<Root>/send token'

  // Outputs for Enabled SubSystem: '<Root>/send carinputs' incorporates:
  //   EnablePort: '<S5>/Enable'

  if (gate1_B.AND1) {
    // BusAssignment: '<S74>/Bus Assignment' incorporates:
    //   BusCreator generated from: '<S4>/MATLAB Function'
    //   Constant: '<S80>/Constant'
    //   DataTypeConversion: '<S74>/Data Type Conversion4'
    //   MATLAB Function: '<S4>/MATLAB Function'

    gate1_B.BusAssignment_jh = gate1_P.Constant_Value_g4;
    gate1_B.BusAssignment_jh.seqctr =
      gate1_B.rtb_BusConversion_InsertedFor_m.seqctr;
    gate1_B.BusAssignment_jh.time.sec =
      gate1_B.rtb_BusConversion_InsertedFor_m.time.sec;
    gate1_B.BusAssignment_jh.time.nanosec = static_cast<uint32_T>
      (gate1_B.rtb_BusConversion_InsertedFor_m.time.nsec);

    // BusAssignment: '<S75>/Bus Assignment' incorporates:
    //   BusCreator generated from: '<S4>/MATLAB Function'
    //   Constant: '<S81>/Constant'
    //   DataTypeConversion: '<S75>/Data Type Conversion4'
    //   MATLAB Function: '<S4>/MATLAB Function'

    gate1_B.BusAssignment_d = gate1_P.Constant_Value_do;
    gate1_B.BusAssignment_d.seqctr =
      gate1_B.rtb_BusConversion_InsertedFo_cl.seqctr;
    gate1_B.BusAssignment_d.time.sec =
      gate1_B.rtb_BusConversion_InsertedFo_cl.time.sec;
    gate1_B.BusAssignment_d.time.nanosec = static_cast<uint32_T>
      (gate1_B.rtb_BusConversion_InsertedFo_cl.time.nsec);

    // BusAssignment: '<S76>/Bus Assignment' incorporates:
    //   BusCreator generated from: '<S4>/MATLAB Function'
    //   Constant: '<S82>/Constant'
    //   DataTypeConversion: '<S76>/Data Type Conversion4'
    //   MATLAB Function: '<S4>/MATLAB Function'

    gate1_B.BusAssignment_p = gate1_P.Constant_Value_p;
    gate1_B.BusAssignment_p.seqctr =
      gate1_B.rtb_BusConversion_InsertedFor_k.seqctr;
    gate1_B.BusAssignment_p.time.sec =
      gate1_B.rtb_BusConversion_InsertedFor_k.time.sec;
    gate1_B.BusAssignment_p.time.nanosec = static_cast<uint32_T>
      (gate1_B.rtb_BusConversion_InsertedFor_k.time.nsec);

    // BusAssignment: '<S77>/Bus Assignment' incorporates:
    //   BusCreator generated from: '<S4>/MATLAB Function'
    //   Constant: '<S83>/Constant'
    //   DataTypeConversion: '<S77>/Data Type Conversion4'
    //   MATLAB Function: '<S4>/MATLAB Function'

    gate1_B.BusAssignment_m = gate1_P.Constant_Value_m;
    gate1_B.BusAssignment_m.seqctr =
      gate1_B.rtb_BusConversion_InsertedFo_cx.seqctr;
    gate1_B.BusAssignment_m.time.sec =
      gate1_B.rtb_BusConversion_InsertedFo_cx.time.sec;
    gate1_B.BusAssignment_m.time.nanosec = static_cast<uint32_T>
      (gate1_B.rtb_BusConversion_InsertedFo_cx.time.nsec);

    // BusAssignment: '<S78>/Bus Assignment' incorporates:
    //   BusCreator generated from: '<S4>/MATLAB Function'
    //   Constant: '<S84>/Constant'
    //   DataTypeConversion: '<S78>/Data Type Conversion4'
    //   MATLAB Function: '<S4>/MATLAB Function'

    gate1_B.BusAssignment_j = gate1_P.Constant_Value_j;
    gate1_B.BusAssignment_j.seqctr =
      gate1_B.rtb_BusConversion_InsertedFor_b.seqctr;
    gate1_B.BusAssignment_j.time.sec =
      gate1_B.rtb_BusConversion_InsertedFor_b.time.sec;
    gate1_B.BusAssignment_j.time.nanosec = static_cast<uint32_T>
      (gate1_B.rtb_BusConversion_InsertedFor_b.time.nsec);

    // BusAssignment: '<S79>/Bus Assignment' incorporates:
    //   BusAssignment: '<S78>/Bus Assignment'
    //   BusCreator generated from: '<S4>/MATLAB Function'
    //   Constant: '<S85>/Constant'
    //   DataTypeConversion: '<S78>/Data Type Conversion4'
    //   MATLAB Function: '<S4>/MATLAB Function'

    gate1_B.BusAssignment_h = gate1_P.Constant_Value_h;
    gate1_B.BusAssignment_h.seqctr =
      gate1_B.rtb_BusConversion_InsertedFor_b.seqctr;
    gate1_B.BusAssignment_h.time.sec =
      gate1_B.rtb_BusConversion_InsertedFor_b.time.sec;
    gate1_B.BusAssignment_h.time.nanosec = static_cast<uint32_T>
      (gate1_B.rtb_BusConversion_InsertedFor_b.time.nsec);

    // BusAssignment: '<S72>/Bus Assignment2' incorporates:
    //   BusAssignment: '<S74>/Bus Assignment'
    //   BusAssignment: '<S75>/Bus Assignment'
    //   BusAssignment: '<S76>/Bus Assignment'
    //   BusAssignment: '<S77>/Bus Assignment'
    //   BusAssignment: '<S78>/Bus Assignment'
    //   BusAssignment: '<S79>/Bus Assignment'
    //   Concatenate: '<S72>/Vector Concatenate'
    //   Constant: '<S72>/Constant'
    //   Constant: '<S72>/Constant1'
    //   Constant: '<S73>/Constant'

    gate1_B.BusAssignment2 = gate1_P.Constant_Value_a;
    gate1_B.BusAssignment2.cpseq[0] = gate1_B.BusAssignment_jh;
    gate1_B.BusAssignment2.cpseq[1] = gate1_B.BusAssignment_d;
    gate1_B.BusAssignment2.cpseq[2] = gate1_B.BusAssignment_p;
    gate1_B.BusAssignment2.cpseq[3] = gate1_B.BusAssignment_m;
    gate1_B.BusAssignment2.cpseq[4] = gate1_B.BusAssignment_j;
    gate1_B.BusAssignment2.cpseq[5] = gate1_B.BusAssignment_h;
    gate1_B.BusAssignment2.cpseq_SL_Info.CurrentLength = gate1_ConstB.Width_j;
    gate1_B.BusAssignment2.cur_cpid = gate1_P.Constant1_Value;
    gate1_B.BusAssignment2.health = gate1_P.Constant_Value_l;

    // BusAssignment: '<S69>/Bus Assignment' incorporates:
    //   BusAssignment: '<S72>/Bus Assignment2'
    //   Constant: '<S69>/carid'
    //   Constant: '<S70>/Constant'
    //   MATLAB Function: '<S4>/MATLAB Function'
    //   SignalConversion generated from: '<S68>/In1'

    gate1_B.BusAssignment_b = gate1_P.Constant_Value_n;
    gate1_B.BusAssignment_b.carid = gate1_P.carid_Value;
    gate1_B.BusAssignment_b.cmd = gate1_B.In1_e.cmd;
    gate1_B.BusAssignment_b.pedals = gate1_B.In1_e.pedals;
    gate1_B.BusAssignment_b.steering = gate1_B.In1_e.steering;
    gate1_B.BusAssignment_b.cpseq = gate1_B.BusAssignment2;

    // MATLABSystem: '<S71>/SinkBlock' incorporates:
    //   BusAssignment: '<S69>/Bus Assignment'

    Pub_gate1_2195.publish(&gate1_B.BusAssignment_b);
  }

  // End of Outputs for SubSystem: '<Root>/send carinputs'

  // Update for UnitDelay: '<S59>/Delay Input1'
  //
  //  Block description for '<S59>/Delay Input1':
  //
  //   Store in Global RAM

  gate1_DW.DelayInput1_DSTATE = gate1_B.In1_e.cpseq.cpseq[2].seqctr;
}

// Model initialize function
void gate1::initialize()
{
  {
    int32_T i;

    // InitializeConditions for UnitDelay: '<S59>/Delay Input1'
    //
    //  Block description for '<S59>/Delay Input1':
    //
    //   Store in Global RAM

    gate1_DW.DelayInput1_DSTATE = gate1_P.DetectChange_vinit;

    // SystemInitialize for Enabled SubSystem: '<S61>/Enabled Subsystem'
    // SystemInitialize for SignalConversion generated from: '<S68>/In1' incorporates:
    //   Outport: '<S68>/Out1'

    gate1_B.In1_e = gate1_P.Out1_Y0_d;

    // End of SystemInitialize for SubSystem: '<S61>/Enabled Subsystem'

    // SystemInitialize for Atomic SubSystem: '<Root>/Subsystem'
    // SystemInitialize for Enabled SubSystem: '<S9>/Enabled Subsystem'
    // SystemInitialize for SignalConversion generated from: '<S12>/In1' incorporates:
    //   Outport: '<S12>/Out1'

    gate1_B.In1_p = gate1_P.Out1_Y0;

    // End of SystemInitialize for SubSystem: '<S9>/Enabled Subsystem'

    // Start for MATLABSystem: '<S9>/SourceBlock'
    gate1_DW.obj_k.isInitialized = 0;
    gate1_DW.obj_k.matlabCodegenIsDeleted = false;
    gate1_SystemCore_setup(&gate1_DW.obj_k);

    // End of SystemInitialize for SubSystem: '<Root>/Subsystem'

    // SystemInitialize for Atomic SubSystem: '<Root>/Subsystem1'
    // SystemInitialize for Enabled SubSystem: '<S20>/Enabled Subsystem'
    // SystemInitialize for SignalConversion generated from: '<S22>/In1' incorporates:
    //   Outport: '<S22>/Out1'

    gate1_B.In1 = gate1_P.Out1_Y0_m;

    // End of SystemInitialize for SubSystem: '<S20>/Enabled Subsystem'

    // Start for MATLABSystem: '<S20>/SourceBlock'
    gate1_DW.obj_c.isInitialized = 0;
    gate1_DW.obj_c.matlabCodegenIsDeleted = false;
    gate1_SystemCore_setup_i(&gate1_DW.obj_c);

    // End of SystemInitialize for SubSystem: '<Root>/Subsystem1'

    // SystemInitialize for Atomic SubSystem: '<Root>/mbrt_gate_interface'
    // InitializeConditions for UnitDelay: '<S29>/Unit Delay'
    gate1_DW.UnitDelay_DSTATE_f = gate1_P.UnitDelay_InitialCondition_n;

    // SystemInitialize for Enabled SubSystem: '<S3>/gate'
    // InitializeConditions for UnitDelay: '<S45>/Unit Delay'
    gate1_DW.UnitDelay_DSTATE_g = gate1_P.UnitDelay_InitialCondition;

    // InitializeConditions for UnitDelay: '<S45>/Unit Delay1'
    gate1_DW.UnitDelay1_DSTATE_f = gate1_P.UnitDelay1_InitialCondition_k;

    // InitializeConditions for UnitDelay: '<S39>/Unit Delay1'
    gate1_DW.UnitDelay1_DSTATE_h = gate1_P.UnitDelay1_InitialCondition_l;

    // InitializeConditions for UnitDelay: '<S39>/Unit Delay2'
    gate1_DW.UnitDelay2_DSTATE = gate1_P.UnitDelay2_InitialCondition_b;

    // InitializeConditions for UnitDelay: '<S44>/Unit Delay'
    gate1_DW.UnitDelay_DSTATE = gate1_P.UnitDelay_InitialCondition_jk;

    // InitializeConditions for UnitDelay: '<S48>/Unit Delay1'
    gate1_DW.UnitDelay1_DSTATE = gate1_P.UnitDelay1_InitialCondition;

    // InitializeConditions for UnitDelay: '<S48>/Unit Delay2'
    gate1_DW.UnitDelay2_DSTATE_d = gate1_P.UnitDelay2_InitialCondition;

    // InitializeConditions for UnitDelay: '<S52>/Unit Delay'
    gate1_DW.UnitDelay_DSTATE_j = gate1_P.UnitDelay_InitialCondition_j;

    // InitializeConditions for UnitDelay: '<S52>/Unit Delay1'
    gate1_DW.UnitDelay1_DSTATE_i = gate1_P.UnitDelay1_InitialCondition_d;

    // InitializeConditions for UnitDelay: '<S51>/Unit Delay'
    gate1_DW.UnitDelay_DSTATE_a = gate1_P.UnitDelay_InitialCondition_g;

    // InitializeConditions for UnitDelay: '<S55>/Unit Delay1'
    gate1_DW.UnitDelay1_DSTATE_c = gate1_P.UnitDelay1_InitialCondition_e;

    // InitializeConditions for UnitDelay: '<S55>/Unit Delay2'
    gate1_DW.UnitDelay2_DSTATE_e = gate1_P.UnitDelay2_InitialCondition_j;

    // SystemInitialize for Chart: '<S30>/gate'
    gate1_B.txToken.seqctr = 0U;
    gate1_B.txToken.mutex = MUTEX::MUTEX0;
    gate1_B.struct_temp.seqctr = 0UL;
    gate1_B.struct_temp.cpId = 0UL;
    gate1_B.struct_temp.time.sec = 0;
    gate1_B.struct_temp.time.nsec = 0;
    for (i = 0; i < 6; i++) {
      gate1_B.txToken.cpseq.cpseq[i] = gate1_B.struct_temp;
    }

    gate1_B.txToken.cpseq.health = false;

    // End of SystemInitialize for Chart: '<S30>/gate'

    // SystemInitialize for Logic: '<S34>/AND1' incorporates:
    //   Outport: '<S30>/txMessageEn'

    gate1_B.AND1 = gate1_P.txMessageEn_Y0;

    // SystemInitialize for RelationalOperator: '<S31>/Compare' incorporates:
    //   Outport: '<S30>/txTokenEn'

    gate1_B.Compare = gate1_P.txTokenEn_Y0;

    // End of SystemInitialize for SubSystem: '<S3>/gate'
    // End of SystemInitialize for SubSystem: '<Root>/mbrt_gate_interface'

    // SystemInitialize for Enabled SubSystem: '<Root>/send token'
    // Start for MATLABSystem: '<S91>/SinkBlock'
    gate1_DW.obj_m.isInitialized = 0;
    gate1_DW.obj_m.matlabCodegenIsDeleted = false;
    gate1_SystemCore_setup_idvm(&gate1_DW.obj_m);

    // Start for MATLABSystem: '<S92>/SinkBlock'
    gate1_DW.obj_c0.isInitialized = 0;
    gate1_DW.obj_c0.matlabCodegenIsDeleted = false;
    gate1_SystemCore_setup_idvmn(&gate1_DW.obj_c0);

    // End of SystemInitialize for SubSystem: '<Root>/send token'

    // SystemInitialize for Enabled SubSystem: '<Root>/send carinputs'
    // Start for MATLABSystem: '<S71>/SinkBlock'
    gate1_DW.obj_d.isInitialized = 0;
    gate1_DW.obj_d.matlabCodegenIsDeleted = false;
    gate1_SystemCore_setup_idv(&gate1_DW.obj_d);

    // End of SystemInitialize for SubSystem: '<Root>/send carinputs'

    // Start for MATLABSystem: '<S61>/SourceBlock'
    gate1_DW.obj.isInitialized = 0;
    gate1_DW.obj.matlabCodegenIsDeleted = false;
    gate1_SystemCore_setup_id(&gate1_DW.obj);
  }
}

// Model terminate function
void gate1::terminate()
{
  // Terminate for MATLABSystem: '<S61>/SourceBlock'
  if (!gate1_DW.obj.matlabCodegenIsDeleted) {
    gate1_DW.obj.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S61>/SourceBlock'

  // Terminate for Atomic SubSystem: '<Root>/Subsystem'
  // Terminate for MATLABSystem: '<S9>/SourceBlock'
  if (!gate1_DW.obj_k.matlabCodegenIsDeleted) {
    gate1_DW.obj_k.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S9>/SourceBlock'
  // End of Terminate for SubSystem: '<Root>/Subsystem'

  // Terminate for Atomic SubSystem: '<Root>/Subsystem1'
  // Terminate for MATLABSystem: '<S20>/SourceBlock'
  if (!gate1_DW.obj_c.matlabCodegenIsDeleted) {
    gate1_DW.obj_c.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S20>/SourceBlock'
  // End of Terminate for SubSystem: '<Root>/Subsystem1'

  // Terminate for Enabled SubSystem: '<Root>/send token'
  // Terminate for MATLABSystem: '<S91>/SinkBlock'
  if (!gate1_DW.obj_m.matlabCodegenIsDeleted) {
    gate1_DW.obj_m.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S91>/SinkBlock'

  // Terminate for MATLABSystem: '<S92>/SinkBlock'
  if (!gate1_DW.obj_c0.matlabCodegenIsDeleted) {
    gate1_DW.obj_c0.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S92>/SinkBlock'
  // End of Terminate for SubSystem: '<Root>/send token'

  // Terminate for Enabled SubSystem: '<Root>/send carinputs'
  // Terminate for MATLABSystem: '<S71>/SinkBlock'
  if (!gate1_DW.obj_d.matlabCodegenIsDeleted) {
    gate1_DW.obj_d.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S71>/SinkBlock'
  // End of Terminate for SubSystem: '<Root>/send carinputs'
}

// Constructor
gate1::gate1() :
  gate1_B(),
  gate1_DW(),
  gate1_M()
{
  // Currently there is no constructor body generated.
}

// Destructor
// Currently there is no destructor body generated.
gate1::~gate1() = default;

// Real-Time Model get method
RT_MODEL_gate1_T * gate1::getRTM()
{
  return (&gate1_M);
}

//
// File trailer for generated code.
//
// [EOF]
//
