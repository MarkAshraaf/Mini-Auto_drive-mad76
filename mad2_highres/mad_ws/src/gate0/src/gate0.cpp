//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: gate0.cpp
//
// Code generated for Simulink model 'gate0'.
//
// Model version                  : 4.31
// Simulink Coder version         : 9.9 (R2023a) 19-Nov-2022
// C/C++ source code generated on : Wed Aug  9 11:13:18 2023
//
// Target selection: ert.tlc
// Embedded hardware selection: Intel->x86-64 (Linux 64)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#include "gate0.h"
#include "gate0_types.h"
#include "CheckpointSequenceMsg.h"
#include "rtwtypes.h"
#include "CheckpointMsg.h"
#include "rmw/qos_profiles.h"
#include "rmw/types.h"
#include <stddef.h>
#include "gate0_private.h"

// Function for MATLAB Function: '<S1>/MATLAB Function1'
MUTEX gate0::gate0_convert_to_enum_MUTEX(int32_T input)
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
void gate0::gate0_MATLABFunction1(const SL_Bus_mbsafemsgs_Token *rtu_rosmsg,
  const CHECKPOINTSEQUENCEMSG *rtu_cpseq, TOKEN *rty_msg)
{
  uint64_T tmp;
  rty_msg->cpseq = *rtu_cpseq;
  tmp = rtu_rosmsg->seqctr;
  if (rtu_rosmsg->seqctr > 255UL) {
    tmp = 255UL;
  }

  rty_msg->seqctr = static_cast<uint8_T>(tmp);
  rty_msg->mutex = gate0_convert_to_enum_MUTEX(static_cast<int32_T>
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
//    '<S22>/MATLAB Function1'
//    '<S22>/MATLAB Function2'
//    '<S22>/MATLAB Function3'
//    '<S22>/MATLAB Function4'
//    ...
//
void gate0::gate0_MATLABFunction1_n(uint64_T rtu_seqctr, const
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
void gate0::gate0_mbrt_checkpoint(const TOKEN *rtu_signalIn, uint64_T rtu_seqctr,
  const uint32_T rtu_array[8], TOKEN *rty_signalOut, CHECKPOINTMSG *rty_cp,
  uint64_T rtp_P_cp_id, B_mbrt_checkpoint_gate0_T *localB)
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

// Function for Chart: '<S31>/gate'
MUTEX gate0::gate0_convert_to_enum_MUTEX_i(int32_T input)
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

void gate0::gate0_SystemCore_setup(ros_slros2_internal_block_Sub_T *obj)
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
  Sub_gate0_2266.createSubscriber(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

void gate0::gate0_SystemCore_setup_j(ros_slros2_internal_block_Sub_T *obj)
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
  Sub_gate0_2291.createSubscriber(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

void gate0::gate0_SystemCore_setup_jfh4(ros_slros2_internal_block_Pub_T *obj)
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
  Pub_gate0_2323.createPublisher(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

void gate0::gate0_SystemCore_setup_jfh43(ros_slros2_internal_block_Pub_T *obj)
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
  Pub_gate0_2324.createPublisher(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

void gate0::gate0_SystemCore_setup_jfh(ros_slros2_internal_block_Pub_T *obj)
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
  Pub_gate0_2195.createPublisher(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

void gate0::gate0_SystemCore_setup_jf(ros_slros2_internal_block_Sub_T *obj)
{
  static const char_T tmp[24]{ '/', 'm', 'a', 'd', '/', 'c', 'a', 'r', '0', '/',
    's', 'u', 'p', '0', '/', 'c', 'a', 'r', 'i', 'n', 'p', 'u', 't', 's' };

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
    gate0_B.b_zeroDelimTopic[i] = tmp[i];
  }

  gate0_B.b_zeroDelimTopic[24] = '\x00';
  Sub_gate0_2177.createSubscriber(&gate0_B.b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

// Model step function
void gate0::step()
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

  // MATLABSystem: '<S62>/SourceBlock'
  rtb_AND = Sub_gate0_2177.getLatestMessage(&gate0_B.BusAssignment_b);

  // Outputs for Enabled SubSystem: '<S62>/Enabled Subsystem' incorporates:
  //   EnablePort: '<S69>/Enable'

  if (rtb_AND) {
    // SignalConversion generated from: '<S69>/In1'
    gate0_B.In1_e = gate0_B.BusAssignment_b;
  }

  // End of MATLABSystem: '<S62>/SourceBlock'
  // End of Outputs for SubSystem: '<S62>/Enabled Subsystem'

  // MATLAB Function: '<S59>/MATLAB Function'
  gate0_MATLABFunction1_n(gate0_B.In1_e.cpseq.cpseq[0].seqctr,
    &gate0_B.In1_e.cpseq.cpseq[0].time, &gate0_B.msg_b);

  // MATLAB Function: '<S59>/MATLAB Function1'
  gate0_MATLABFunction1_n(gate0_B.In1_e.cpseq.cpseq[1].seqctr,
    &gate0_B.In1_e.cpseq.cpseq[1].time, &gate0_B.msg_c4);

  // MATLAB Function: '<S59>/MATLAB Function2'
  gate0_MATLABFunction1_n(gate0_B.In1_e.cpseq.cpseq[2].seqctr,
    &gate0_B.In1_e.cpseq.cpseq[2].time, &gate0_B.msg_j);

  // MATLAB Function: '<S59>/MATLAB Function3'
  gate0_MATLABFunction1_n(gate0_B.In1_e.cpseq.cpseq[3].seqctr,
    &gate0_B.In1_e.cpseq.cpseq[3].time, &gate0_B.msg_n);

  // MATLAB Function: '<S59>/MATLAB Function4'
  gate0_MATLABFunction1_n(gate0_B.In1_e.cpseq.cpseq[4].seqctr,
    &gate0_B.In1_e.cpseq.cpseq[4].time, &gate0_B.msg_ad);

  // MATLAB Function: '<S59>/MATLAB Function5'
  gate0_MATLABFunction1_n(gate0_B.In1_e.cpseq.cpseq[5].seqctr,
    &gate0_B.In1_e.cpseq.cpseq[5].time, &gate0_B.msg_i);

  // BusCreator generated from: '<S4>/MATLAB Function' incorporates:
  //   Concatenate: '<S59>/Vector Concatenate'

  gate0_B.rtb_BusConversion_InsertedFor_m = gate0_B.msg_b;
  gate0_B.rtb_BusConversion_InsertedFo_cl = gate0_B.msg_c4;
  gate0_B.rtb_BusConversion_InsertedFor_k = gate0_B.msg_j;
  gate0_B.rtb_BusConversion_InsertedFo_cx = gate0_B.msg_n;
  gate0_B.rtb_BusConversion_InsertedFor_b = gate0_B.msg_ad;

  // Outputs for Atomic SubSystem: '<Root>/Subsystem'
  // MATLABSystem: '<S9>/SourceBlock'
  rtb_AND = Sub_gate0_2266.getLatestMessage(&gate0_B.BusAssignment);

  // Outputs for Enabled SubSystem: '<S9>/Enabled Subsystem' incorporates:
  //   EnablePort: '<S13>/Enable'

  if (rtb_AND) {
    // SignalConversion generated from: '<S13>/In1'
    gate0_B.In1_p = gate0_B.BusAssignment;
  }

  // End of MATLABSystem: '<S9>/SourceBlock'
  // End of Outputs for SubSystem: '<S9>/Enabled Subsystem'

  // MATLAB Function: '<S10>/MATLAB Function1'
  gate0_MATLABFunction1_n(gate0_B.In1_p.cpseq.cpseq[0].seqctr,
    &gate0_B.In1_p.cpseq.cpseq[0].time, &gate0_B.msg_i);

  // MATLAB Function: '<S10>/MATLAB Function2'
  gate0_MATLABFunction1_n(gate0_B.In1_p.cpseq.cpseq[1].seqctr,
    &gate0_B.In1_p.cpseq.cpseq[1].time, &gate0_B.msg_ad);

  // MATLAB Function: '<S10>/MATLAB Function3'
  gate0_MATLABFunction1_n(gate0_B.In1_p.cpseq.cpseq[2].seqctr,
    &gate0_B.In1_p.cpseq.cpseq[2].time, &gate0_B.msg_n);

  // MATLAB Function: '<S10>/MATLAB Function4'
  gate0_MATLABFunction1_n(gate0_B.In1_p.cpseq.cpseq[3].seqctr,
    &gate0_B.In1_p.cpseq.cpseq[3].time, &gate0_B.msg_j);

  // MATLAB Function: '<S10>/MATLAB Function5'
  gate0_MATLABFunction1_n(gate0_B.In1_p.cpseq.cpseq[4].seqctr,
    &gate0_B.In1_p.cpseq.cpseq[4].time, &gate0_B.msg_c4);

  // MATLAB Function: '<S10>/MATLAB Function6'
  gate0_MATLABFunction1_n(gate0_B.In1_p.cpseq.cpseq[5].seqctr,
    &gate0_B.In1_p.cpseq.cpseq[5].time, &gate0_B.msg_b);

  // BusCreator generated from: '<S1>/MATLAB Function1' incorporates:
  //   Concatenate: '<S10>/Vector Concatenate'

  gate0_B.BusConversion_InsertedFo_cc.cpseq[0] = gate0_B.msg_i;
  gate0_B.BusConversion_InsertedFo_cc.cpseq[1] = gate0_B.msg_ad;
  gate0_B.BusConversion_InsertedFo_cc.cpseq[2] = gate0_B.msg_n;
  gate0_B.BusConversion_InsertedFo_cc.cpseq[3] = gate0_B.msg_j;
  gate0_B.BusConversion_InsertedFo_cc.cpseq[4] = gate0_B.msg_c4;
  gate0_B.BusConversion_InsertedFo_cc.cpseq[5] = gate0_B.msg_b;
  gate0_B.BusConversion_InsertedFo_cc.health = gate0_B.In1_p.cpseq.health;

  // MATLAB Function: '<S1>/MATLAB Function1'
  gate0_MATLABFunction1(&gate0_B.In1_p, &gate0_B.BusConversion_InsertedFo_cc,
                        &gate0_B.msg_a);

  // Bias: '<S12>/Bias' incorporates:
  //   UnitDelay: '<S12>/Unit Delay'

  gate0_B.Bias = gate0_DW.UnitDelay_DSTATE + gate0_P.Bias_Bias;

  // MATLAB Function: '<S1>/Extract seqctr mutex' incorporates:
  //   Bias: '<S12>/Bias'

  tmp_1 = gate0_B.Bias;
  if (gate0_B.Bias > 4294967295UL) {
    tmp_1 = 4294967295UL;
  }

  gate0_B.y_a[0] = static_cast<uint32_T>(tmp_1);
  tmp_1 = static_cast<uint64_T>(gate0_B.msg_a.mutex);
  if (static_cast<uint64_T>(gate0_B.msg_a.mutex) > 4294967295UL) {
    tmp_1 = 4294967295UL;
  }

  gate0_B.y_a[1] = static_cast<uint32_T>(tmp_1);
  gate0_B.y_a[2] = 0U;
  gate0_B.y_a[3] = 0U;
  gate0_B.y_a[4] = 0U;
  gate0_B.y_a[5] = 0U;
  gate0_B.y_a[6] = 0U;
  gate0_B.y_a[7] = 0U;

  // End of MATLAB Function: '<S1>/Extract seqctr mutex'

  // Outputs for Atomic SubSystem: '<S1>/mbrt_checkpoint'
  // Outputs for Atomic SubSystem: '<S1>/mbrt_checkpoint'
  gate0_mbrt_checkpoint(&gate0_B.msg_a, gate0_B.Bias, gate0_B.y_a,
                        &gate0_B.signalIn, &gate0_B.BusCreator1,
                        gate0_P.mbrt_checkpoint_P_cp_id,
                        &gate0_B.mbrt_checkpoint);

  // End of Outputs for SubSystem: '<S1>/mbrt_checkpoint'
  // End of Outputs for SubSystem: '<S1>/mbrt_checkpoint'

  // Update for UnitDelay: '<S12>/Unit Delay' incorporates:
  //   Bias: '<S12>/Bias'

  gate0_DW.UnitDelay_DSTATE = gate0_B.Bias;

  // End of Outputs for SubSystem: '<Root>/Subsystem'

  // Outputs for Atomic SubSystem: '<Root>/Subsystem1'
  // MATLABSystem: '<S21>/SourceBlock'
  rtb_AND = Sub_gate0_2291.getLatestMessage(&gate0_B.BusAssignment);

  // Outputs for Enabled SubSystem: '<S21>/Enabled Subsystem' incorporates:
  //   EnablePort: '<S23>/Enable'

  if (rtb_AND) {
    // SignalConversion generated from: '<S23>/In1'
    gate0_B.In1 = gate0_B.BusAssignment;
  }

  // End of MATLABSystem: '<S21>/SourceBlock'
  // End of Outputs for SubSystem: '<S21>/Enabled Subsystem'

  // MATLAB Function: '<S22>/MATLAB Function1'
  gate0_MATLABFunction1_n(gate0_B.In1.cpseq.cpseq[0].seqctr,
    &gate0_B.In1.cpseq.cpseq[0].time, &gate0_B.msg_i);

  // MATLAB Function: '<S22>/MATLAB Function2'
  gate0_MATLABFunction1_n(gate0_B.In1.cpseq.cpseq[1].seqctr,
    &gate0_B.In1.cpseq.cpseq[1].time, &gate0_B.msg_ad);

  // MATLAB Function: '<S22>/MATLAB Function3'
  gate0_MATLABFunction1_n(gate0_B.In1.cpseq.cpseq[2].seqctr,
    &gate0_B.In1.cpseq.cpseq[2].time, &gate0_B.msg_n);

  // MATLAB Function: '<S22>/MATLAB Function4'
  gate0_MATLABFunction1_n(gate0_B.In1.cpseq.cpseq[3].seqctr,
    &gate0_B.In1.cpseq.cpseq[3].time, &gate0_B.msg_j);

  // MATLAB Function: '<S22>/MATLAB Function5'
  gate0_MATLABFunction1_n(gate0_B.In1.cpseq.cpseq[4].seqctr,
    &gate0_B.In1.cpseq.cpseq[4].time, &gate0_B.msg_c4);

  // MATLAB Function: '<S22>/MATLAB Function6'
  gate0_MATLABFunction1_n(gate0_B.In1.cpseq.cpseq[5].seqctr,
    &gate0_B.In1.cpseq.cpseq[5].time, &gate0_B.msg_b);

  // BusCreator generated from: '<S2>/MATLAB Function1' incorporates:
  //   Concatenate: '<S22>/Vector Concatenate'

  gate0_B.BusConversion_InsertedFo_cc.cpseq[0] = gate0_B.msg_i;
  gate0_B.BusConversion_InsertedFo_cc.cpseq[1] = gate0_B.msg_ad;
  gate0_B.BusConversion_InsertedFo_cc.cpseq[2] = gate0_B.msg_n;
  gate0_B.BusConversion_InsertedFo_cc.cpseq[3] = gate0_B.msg_j;
  gate0_B.BusConversion_InsertedFo_cc.cpseq[4] = gate0_B.msg_c4;
  gate0_B.BusConversion_InsertedFo_cc.cpseq[5] = gate0_B.msg_b;
  gate0_B.BusConversion_InsertedFo_cc.health = gate0_B.In1.cpseq.health;

  // MATLAB Function: '<S2>/MATLAB Function1'
  gate0_MATLABFunction1(&gate0_B.In1, &gate0_B.BusConversion_InsertedFo_cc,
                        &gate0_B.msg_c);

  // End of Outputs for SubSystem: '<Root>/Subsystem1'

  // Outputs for Atomic SubSystem: '<Root>/mbrt_gate_interface'
  // Logic: '<S30>/AND' incorporates:
  //   BusCreator generated from: '<S4>/MATLAB Function'
  //   UnitDelay: '<S30>/Unit Delay'

  rtb_AND = (gate0_B.In1_e.cpseq.health || gate0_DW.UnitDelay_DSTATE_f);

  // Outputs for Enabled SubSystem: '<S3>/gate' incorporates:
  //   EnablePort: '<S31>/Enable'

  if (rtb_AND) {
    gate0_DW.gate_MODE = true;

    // RelationalOperator: '<S46>/Relational Operator1' incorporates:
    //   UnitDelay: '<S30>/Unit Delay'
    //   UnitDelay: '<S46>/Unit Delay1'

    gate0_DW.UnitDelay_DSTATE_f = (gate0_DW.UnitDelay1_DSTATE_f !=
      gate0_B.signalIn.seqctr);

    // Math: '<S40>/Mod' incorporates:
    //   Constant: '<S40>/Constant'
    //   Sum: '<S40>/Add'
    //   Switch: '<S40>/Switch2'
    //   UnitDelay: '<S40>/Unit Delay1'
    //   UnitDelay: '<S40>/Unit Delay2'

    if (static_cast<uint8_T>(gate0_P.P_seqctr_max + 1) == 0) {
      // Switch: '<S40>/Switch2' incorporates:
      //   Constant: '<S40>/Constant1'
      //   Constant: '<S40>/Constant3'
      //   UnitDelay: '<S40>/Unit Delay1'

      if (gate0_DW.UnitDelay1_DSTATE_h) {
        tmp_2 = gate0_P.Constant1_Value_i;
      } else {
        tmp_2 = gate0_P.Constant3_Value;
      }

      gate0_DW.UnitDelay2_DSTATE = static_cast<uint8_T>(tmp_2 +
        gate0_DW.UnitDelay2_DSTATE);
    } else {
      if (gate0_DW.UnitDelay1_DSTATE_h) {
        // Switch: '<S40>/Switch2' incorporates:
        //   Constant: '<S40>/Constant1'

        tmp_2 = gate0_P.Constant1_Value_i;
      } else {
        // Switch: '<S40>/Switch2' incorporates:
        //   Constant: '<S40>/Constant3'

        tmp_2 = gate0_P.Constant3_Value;
      }

      gate0_DW.UnitDelay2_DSTATE = static_cast<uint8_T>(static_cast<uint8_T>
        (tmp_2 + gate0_DW.UnitDelay2_DSTATE) % static_cast<uint8_T>
        (gate0_P.P_seqctr_max + 1));
    }

    // End of Math: '<S40>/Mod'

    // Switch: '<S46>/Switch1' incorporates:
    //   Constant: '<S46>/Constant2'
    //   Constant: '<S46>/Constant6'
    //   Logic: '<S46>/OR'
    //   Logic: '<S46>/OR1'
    //   RelationalOperator: '<S46>/Relational Operator'
    //   UnitDelay: '<S30>/Unit Delay'
    //   UnitDelay: '<S40>/Unit Delay2'
    //   UnitDelay: '<S46>/Unit Delay'

    if (gate0_DW.UnitDelay_DSTATE_ga || (gate0_DW.UnitDelay_DSTATE_f &&
         (gate0_B.signalIn.seqctr == gate0_DW.UnitDelay2_DSTATE))) {
      rtb_Switch1 = gate0_P.Constant2_Value;
    } else {
      rtb_Switch1 = gate0_P.Constant6_Value;
    }

    // End of Switch: '<S46>/Switch1'

    // Logic: '<S49>/OR1' incorporates:
    //   Constant: '<S50>/Constant'
    //   Constant: '<S51>/Constant'
    //   Logic: '<S49>/AND'
    //   RelationalOperator: '<S50>/Compare'
    //   RelationalOperator: '<S51>/Compare'
    //   UnitDelay: '<S49>/Unit Delay1'
    //   UnitDelay: '<S49>/Unit Delay2'

    gate0_DW.UnitDelay2_DSTATE_d = (((gate0_DW.UnitDelay1_DSTATE ==
      gate0_P.CompareToConstant_const_o) && (rtb_Switch1 ==
      gate0_P.CompareToConstant1_const)) || gate0_DW.UnitDelay2_DSTATE_d);

    // Switch: '<S45>/Switch' incorporates:
    //   Bias: '<S45>/Bias'
    //   Constant: '<S45>/Constant'
    //   Constant: '<S47>/Constant'
    //   Logic: '<S45>/AND'
    //   RelationalOperator: '<S47>/Compare'
    //   UnitDelay: '<S45>/Unit Delay'
    //   UnitDelay: '<S49>/Unit Delay2'

    if (gate0_DW.UnitDelay2_DSTATE_d && (rtb_Switch1 ==
         gate0_P.CompareToConstant_const_a)) {
      gate0_DW.UnitDelay_DSTATE_g = static_cast<uint8_T>
        (gate0_DW.UnitDelay_DSTATE_g + gate0_P.Bias_Bias_o);
    } else {
      gate0_DW.UnitDelay_DSTATE_g = gate0_P.Constant_Value_k;
    }

    // End of Switch: '<S45>/Switch'

    // Switch: '<S45>/Switch1' incorporates:
    //   Constant: '<S45>/Constant1'
    //   Constant: '<S48>/Constant'
    //   RelationalOperator: '<S48>/Compare'
    //   UnitDelay: '<S45>/Unit Delay'

    if (gate0_DW.UnitDelay_DSTATE_g >= gate0_P.CompareToConstant1_const_a) {
      rtb_Switch1_j2 = gate0_P.Constant1_Value_c;
    } else {
      rtb_Switch1_j2 = rtb_Switch1;
    }

    // End of Switch: '<S45>/Switch1'

    // RelationalOperator: '<S53>/Relational Operator' incorporates:
    //   UnitDelay: '<S30>/Unit Delay'
    //   UnitDelay: '<S40>/Unit Delay2'

    gate0_DW.UnitDelay_DSTATE_f = (gate0_B.msg_c.seqctr ==
      gate0_DW.UnitDelay2_DSTATE);

    // Switch: '<S53>/Switch1' incorporates:
    //   Constant: '<S53>/Constant2'
    //   Constant: '<S53>/Constant6'
    //   Logic: '<S53>/OR'
    //   Logic: '<S53>/OR1'
    //   RelationalOperator: '<S53>/Relational Operator1'
    //   UnitDelay: '<S30>/Unit Delay'
    //   UnitDelay: '<S53>/Unit Delay'
    //   UnitDelay: '<S53>/Unit Delay1'

    if (gate0_DW.UnitDelay_DSTATE_j || ((gate0_DW.UnitDelay1_DSTATE_i !=
          gate0_B.msg_c.seqctr) && gate0_DW.UnitDelay_DSTATE_f)) {
      rtb_Switch1_m = gate0_P.Constant2_Value_p;
    } else {
      rtb_Switch1_m = gate0_P.Constant6_Value_b;
    }

    // End of Switch: '<S53>/Switch1'

    // Logic: '<S56>/OR1' incorporates:
    //   Constant: '<S57>/Constant'
    //   Constant: '<S58>/Constant'
    //   Logic: '<S56>/AND'
    //   RelationalOperator: '<S57>/Compare'
    //   RelationalOperator: '<S58>/Compare'
    //   UnitDelay: '<S56>/Unit Delay1'
    //   UnitDelay: '<S56>/Unit Delay2'

    gate0_DW.UnitDelay2_DSTATE_e = (((gate0_DW.UnitDelay1_DSTATE_c ==
      gate0_P.CompareToConstant_const_l) && (rtb_Switch1_m ==
      gate0_P.CompareToConstant1_const_e)) || gate0_DW.UnitDelay2_DSTATE_e);

    // Switch: '<S52>/Switch' incorporates:
    //   Bias: '<S52>/Bias'
    //   Constant: '<S52>/Constant'
    //   Constant: '<S54>/Constant'
    //   Logic: '<S52>/AND'
    //   RelationalOperator: '<S54>/Compare'
    //   UnitDelay: '<S52>/Unit Delay'
    //   UnitDelay: '<S56>/Unit Delay2'

    if (gate0_DW.UnitDelay2_DSTATE_e && (rtb_Switch1_m ==
         gate0_P.CompareToConstant_const_c)) {
      gate0_DW.UnitDelay_DSTATE_a = static_cast<uint8_T>
        (gate0_DW.UnitDelay_DSTATE_a + gate0_P.Bias_Bias_p);
    } else {
      gate0_DW.UnitDelay_DSTATE_a = gate0_P.Constant_Value_j3;
    }

    // End of Switch: '<S52>/Switch'

    // Switch: '<S52>/Switch1' incorporates:
    //   Constant: '<S52>/Constant1'
    //   Constant: '<S55>/Constant'
    //   RelationalOperator: '<S55>/Compare'
    //   UnitDelay: '<S52>/Unit Delay'

    if (gate0_DW.UnitDelay_DSTATE_a >= gate0_P.CompareToConstant1_const_ad) {
      rtb_Switch1_o = gate0_P.Constant1_Value_p;
    } else {
      rtb_Switch1_o = rtb_Switch1_m;
    }

    // End of Switch: '<S52>/Switch1'

    // MATLAB Function: '<S37>/token state'
    if ((rtb_Switch1_j2 == TOKENSTATE::NEW) || (rtb_Switch1_o == TOKENSTATE::NEW))
    {
      rtb_Switch1_o = TOKENSTATE::NEW;
    } else if ((rtb_Switch1_j2 == TOKENSTATE::LOSS) && (rtb_Switch1_o ==
                TOKENSTATE::LOSS)) {
      rtb_Switch1_o = TOKENSTATE::LOSS;
    } else {
      rtb_Switch1_o = TOKENSTATE::NONE;
    }

    // End of MATLAB Function: '<S37>/token state'

    // RelationalOperator: '<S32>/Compare' incorporates:
    //   Constant: '<S32>/Constant'

    gate0_B.Compare = (rtb_Switch1_o == gate0_P.CompareToConstant_const_d);

    // RelationalOperator: '<S44>/Compare' incorporates:
    //   Constant: '<S44>/Constant'
    //   UnitDelay: '<S40>/Unit Delay1'

    gate0_DW.UnitDelay1_DSTATE_h = (rtb_Switch1_o ==
      gate0_P.CompareToConstant_const_e);

    // Switch: '<S37>/Switch' incorporates:
    //   Constant: '<S39>/Constant'
    //   RelationalOperator: '<S39>/Compare'
    //   SignalConversion generated from: '<S11>/signalIn'

    if (rtb_Switch1_j2 == gate0_P.CompareToConstant_const_lf) {
      gate0_B.msg_a = gate0_B.signalIn;
    } else {
      gate0_B.msg_a = gate0_B.msg_c;
    }

    // End of Switch: '<S37>/Switch'

    // Chart: '<S31>/gate' incorporates:
    //   BusCreator generated from: '<S4>/MATLAB Function'
    //   Switch: '<S37>/Switch'

    if (gate0_DW.is_active_c24_mbrt_lib_level2 == 0U) {
      gate0_DW.is_active_c24_mbrt_lib_level2 = 1U;
      guard1 = false;
      guard2 = false;
      if (!gate0_P.gate_P_v.initEn) {
        if (gate0_B.In1_e.cpseq.health && (((gate0_B.msg_a.mutex == MUTEX::
               NOMUTEX) && (rtb_Switch1_o == TOKENSTATE::NEW)) || (rtb_Switch1_o
              == TOKENSTATE::LOSS))) {
          guard1 = true;
        } else {
          guard2 = true;
        }
      } else if (!gate0_B.In1_e.cpseq.health) {
        guard2 = true;
      } else {
        guard1 = true;
      }

      if (guard2) {
        gate0_B.mode = gateModeType::NoMutex;
        gate0_B.txToken = gate0_B.msg_a;
        if (gate0_B.txToken.mutex == gate0_convert_to_enum_MUTEX_i
            (static_cast<int32_T>(gate0_P.gate_P_v.ch))) {
          gate0_B.txToken.mutex = MUTEX::NOMUTEX;
        }

        tmp_0 = static_cast<int32_T>(gate0_B.txToken.seqctr + 1U);
        if (gate0_B.txToken.seqctr + 1U > 255U) {
          tmp_0 = 255;
        }

        tmp = static_cast<int32_T>(gate0_P.P_seqctr_max + 1U);
        if (gate0_P.P_seqctr_max + 1U > 255U) {
          tmp = 255;
        }

        gate0_B.txToken.seqctr = static_cast<uint8_T>(static_cast<uint8_T>(tmp_0)
          - static_cast<uint8_T>(static_cast<uint32_T>(static_cast<uint8_T>
          (tmp_0)) / static_cast<uint8_T>(tmp) * static_cast<uint8_T>(tmp)));
      }

      if (guard1) {
        gate0_B.mode = gateModeType::OwnsMutex;
        gate0_B.txToken = gate0_B.msg_a;
        tmp_0 = static_cast<int32_T>(gate0_B.txToken.seqctr + 1U);
        if (gate0_B.txToken.seqctr + 1U > 255U) {
          tmp_0 = 255;
        }

        tmp = static_cast<int32_T>(gate0_P.P_seqctr_max + 1U);
        if (gate0_P.P_seqctr_max + 1U > 255U) {
          tmp = 255;
        }

        gate0_B.txToken.seqctr = static_cast<uint8_T>(static_cast<uint8_T>(tmp_0)
          - static_cast<uint8_T>(static_cast<uint32_T>(static_cast<uint8_T>
          (tmp_0)) / static_cast<uint8_T>(tmp) * static_cast<uint8_T>(tmp)));
        gate0_B.txToken.mutex = gate0_convert_to_enum_MUTEX_i
          (static_cast<int32_T>(gate0_P.gate_P_v.ch));
      }
    } else if (gate0_B.mode == gateModeType::NoMutex) {
      if ((rtb_Switch1_o == TOKENSTATE::NEW) || (rtb_Switch1_o == TOKENSTATE::
           LOSS)) {
        if (gate0_B.In1_e.cpseq.health && (((gate0_B.msg_a.mutex == MUTEX::
               NOMUTEX) && (rtb_Switch1_o == TOKENSTATE::NEW)) || (rtb_Switch1_o
              == TOKENSTATE::LOSS))) {
          gate0_B.mode = gateModeType::OwnsMutex;
          gate0_B.txToken = gate0_B.msg_a;
          tmp_0 = static_cast<int32_T>(gate0_B.txToken.seqctr + 1U);
          if (gate0_B.txToken.seqctr + 1U > 255U) {
            tmp_0 = 255;
          }

          tmp = static_cast<int32_T>(gate0_P.P_seqctr_max + 1U);
          if (gate0_P.P_seqctr_max + 1U > 255U) {
            tmp = 255;
          }

          gate0_B.txToken.seqctr = static_cast<uint8_T>(static_cast<uint8_T>
            (tmp_0) - static_cast<uint8_T>(static_cast<uint32_T>(static_cast<
            uint8_T>(tmp_0)) / static_cast<uint8_T>(tmp) * static_cast<uint8_T>
            (tmp)));
          gate0_B.txToken.mutex = gate0_convert_to_enum_MUTEX_i
            (static_cast<int32_T>(gate0_P.gate_P_v.ch));
        } else {
          gate0_B.mode = gateModeType::NoMutex;
          gate0_B.txToken = gate0_B.msg_a;
          if (gate0_B.txToken.mutex == gate0_convert_to_enum_MUTEX_i(
               static_cast<int32_T>(gate0_P.gate_P_v.ch))) {
            gate0_B.txToken.mutex = MUTEX::NOMUTEX;
          }

          tmp_0 = static_cast<int32_T>(gate0_B.txToken.seqctr + 1U);
          if (gate0_B.txToken.seqctr + 1U > 255U) {
            tmp_0 = 255;
          }

          tmp = static_cast<int32_T>(gate0_P.P_seqctr_max + 1U);
          if (gate0_P.P_seqctr_max + 1U > 255U) {
            tmp = 255;
          }

          gate0_B.txToken.seqctr = static_cast<uint8_T>(static_cast<uint8_T>
            (tmp_0) - static_cast<uint8_T>(static_cast<uint32_T>(static_cast<
            uint8_T>(tmp_0)) / static_cast<uint8_T>(tmp) * static_cast<uint8_T>
            (tmp)));
        }
      }

      // State OwnsMutex
    } else if (rtb_Switch1_o == TOKENSTATE::NEW) {
      if (!gate0_B.In1_e.cpseq.health) {
        gate0_B.mode = gateModeType::NoMutex;
        gate0_B.txToken = gate0_B.msg_a;
        if (gate0_B.txToken.mutex == gate0_convert_to_enum_MUTEX_i
            (static_cast<int32_T>(gate0_P.gate_P_v.ch))) {
          gate0_B.txToken.mutex = MUTEX::NOMUTEX;
        }

        tmp_0 = static_cast<int32_T>(gate0_B.txToken.seqctr + 1U);
        if (gate0_B.txToken.seqctr + 1U > 255U) {
          tmp_0 = 255;
        }

        tmp = static_cast<int32_T>(gate0_P.P_seqctr_max + 1U);
        if (gate0_P.P_seqctr_max + 1U > 255U) {
          tmp = 255;
        }

        gate0_B.txToken.seqctr = static_cast<uint8_T>(static_cast<uint8_T>(tmp_0)
          - static_cast<uint8_T>(static_cast<uint32_T>(static_cast<uint8_T>
          (tmp_0)) / static_cast<uint8_T>(tmp) * static_cast<uint8_T>(tmp)));
      } else {
        gate0_B.mode = gateModeType::OwnsMutex;
        gate0_B.txToken = gate0_B.msg_a;
        tmp_0 = static_cast<int32_T>(gate0_B.txToken.seqctr + 1U);
        if (gate0_B.txToken.seqctr + 1U > 255U) {
          tmp_0 = 255;
        }

        tmp = static_cast<int32_T>(gate0_P.P_seqctr_max + 1U);
        if (gate0_P.P_seqctr_max + 1U > 255U) {
          tmp = 255;
        }

        gate0_B.txToken.seqctr = static_cast<uint8_T>(static_cast<uint8_T>(tmp_0)
          - static_cast<uint8_T>(static_cast<uint32_T>(static_cast<uint8_T>
          (tmp_0)) / static_cast<uint8_T>(tmp) * static_cast<uint8_T>(tmp)));
        gate0_B.txToken.mutex = gate0_convert_to_enum_MUTEX_i
          (static_cast<int32_T>(gate0_P.gate_P_v.ch));
      }
    }

    // End of Chart: '<S31>/gate'

    // Logic: '<S35>/AND1' incorporates:
    //   BusCreator generated from: '<S4>/MATLAB Function'
    //   Constant: '<S38>/Constant'
    //   RelationalOperator: '<S38>/Compare'
    //   RelationalOperator: '<S60>/FixPt Relational Operator'
    //   UnitDelay: '<S60>/Delay Input1'
    //
    //  Block description for '<S60>/Delay Input1':
    //
    //   Store in Global RAM

    gate0_B.AND1 = ((gate0_B.txToken.mutex == gate0_P.CompareToConstant_const) &&
                    gate0_B.In1_e.cpseq.health && (gate0_B.In1_e.cpseq.cpseq[2].
      seqctr != gate0_DW.DelayInput1_DSTATE));

    // Update for UnitDelay: '<S46>/Unit Delay' incorporates:
    //   Constant: '<S46>/Constant4'

    gate0_DW.UnitDelay_DSTATE_ga = gate0_P.Constant4_Value;

    // Update for UnitDelay: '<S46>/Unit Delay1'
    gate0_DW.UnitDelay1_DSTATE_f = gate0_B.signalIn.seqctr;

    // Update for UnitDelay: '<S49>/Unit Delay1'
    gate0_DW.UnitDelay1_DSTATE = rtb_Switch1;

    // Update for UnitDelay: '<S53>/Unit Delay' incorporates:
    //   Constant: '<S53>/Constant4'

    gate0_DW.UnitDelay_DSTATE_j = gate0_P.Constant4_Value_j;

    // Update for UnitDelay: '<S53>/Unit Delay1'
    gate0_DW.UnitDelay1_DSTATE_i = gate0_B.msg_c.seqctr;

    // Update for UnitDelay: '<S56>/Unit Delay1'
    gate0_DW.UnitDelay1_DSTATE_c = rtb_Switch1_m;
  } else if (gate0_DW.gate_MODE) {
    // Disable for Logic: '<S35>/AND1' incorporates:
    //   Outport: '<S31>/txMessageEn'

    gate0_B.AND1 = gate0_P.txMessageEn_Y0;

    // Disable for RelationalOperator: '<S32>/Compare' incorporates:
    //   Outport: '<S31>/txTokenEn'

    gate0_B.Compare = gate0_P.txTokenEn_Y0;
    gate0_DW.gate_MODE = false;
  }

  // End of Outputs for SubSystem: '<S3>/gate'

  // Update for UnitDelay: '<S30>/Unit Delay'
  gate0_DW.UnitDelay_DSTATE_f = rtb_AND;

  // End of Outputs for SubSystem: '<Root>/mbrt_gate_interface'

  // Outputs for Enabled SubSystem: '<Root>/send token' incorporates:
  //   EnablePort: '<S6>/Enable'

  if (gate0_B.Compare) {
    // MATLAB Function: '<S6>/Extract seqctr mutex'
    tmp_1 = gate0_B.BusCreator1.seqctr;
    if (gate0_B.BusCreator1.seqctr > 4294967295UL) {
      tmp_1 = 4294967295UL;
    }

    gate0_B.y[0] = static_cast<uint32_T>(tmp_1);
    tmp_1 = static_cast<uint64_T>(gate0_B.txToken.mutex);
    if (static_cast<uint64_T>(gate0_B.txToken.mutex) > 4294967295UL) {
      tmp_1 = 4294967295UL;
    }

    gate0_B.y[1] = static_cast<uint32_T>(tmp_1);
    gate0_B.y[2] = 0U;
    gate0_B.y[3] = 0U;
    gate0_B.y[4] = 0U;
    gate0_B.y[5] = 0U;
    gate0_B.y[6] = 0U;
    gate0_B.y[7] = 0U;

    // End of MATLAB Function: '<S6>/Extract seqctr mutex'

    // Outputs for Atomic SubSystem: '<S6>/mbrt_checkpoint'
    // Outputs for Atomic SubSystem: '<S6>/mbrt_checkpoint'
    gate0_mbrt_checkpoint(&gate0_B.txToken, gate0_B.BusCreator1.seqctr,
                          gate0_B.y, &gate0_B.signalIn, &gate0_B.msg_b,
                          gate0_P.mbrt_checkpoint_P_cp_id_k,
                          &gate0_B.mbrt_checkpoint_f);

    // End of Outputs for SubSystem: '<S6>/mbrt_checkpoint'
    // End of Outputs for SubSystem: '<S6>/mbrt_checkpoint'

    // BusAssignment: '<S96>/Bus Assignment' incorporates:
    //   BusAssignment: '<S80>/Bus Assignment'
    //   BusCreator: '<S11>/Bus Creator1'
    //   BusCreator: '<S89>/Bus Creator'
    //   Concatenate: '<S89>/Vector Concatenate'
    //   Constant: '<S102>/Constant'
    //   DataTypeConversion: '<S96>/Data Type Conversion4'

    gate0_B.BusAssignment_h = gate0_P.Constant_Value_o;
    gate0_B.BusAssignment_h.seqctr = gate0_B.BusCreator1.seqctr;
    gate0_B.BusAssignment_h.time.sec = gate0_B.BusCreator1.time.sec;
    gate0_B.BusAssignment_h.time.nanosec = static_cast<uint32_T>
      (gate0_B.BusCreator1.time.nsec);

    // BusAssignment: '<S97>/Bus Assignment' incorporates:
    //   BusAssignment: '<S79>/Bus Assignment'
    //   BusCreator: '<S89>/Bus Creator'
    //   BusCreator: '<S90>/Bus Creator1'
    //   Concatenate: '<S89>/Vector Concatenate'
    //   Constant: '<S103>/Constant'
    //   DataTypeConversion: '<S97>/Data Type Conversion4'

    gate0_B.BusAssignment_j = gate0_P.Constant_Value_nb;
    gate0_B.BusAssignment_j.seqctr = gate0_B.msg_b.seqctr;
    gate0_B.BusAssignment_j.time.sec = gate0_B.msg_b.time.sec;
    gate0_B.BusAssignment_j.time.nanosec = static_cast<uint32_T>
      (gate0_B.msg_b.time.nsec);

    // BusAssignment: '<S98>/Bus Assignment' incorporates:
    //   BusAssignment: '<S78>/Bus Assignment'
    //   BusCreator: '<S89>/Bus Creator'
    //   Concatenate: '<S89>/Vector Concatenate'
    //   Constant: '<S104>/Constant'
    //   Constant: '<S89>/Constant'
    //   DataTypeConversion: '<S98>/Data Type Conversion4'

    gate0_B.BusAssignment_m = gate0_P.Constant_Value_my;
    gate0_B.BusAssignment_m.seqctr = gate0_P.P_cp.seqctr;
    gate0_B.BusAssignment_m.time.sec = gate0_P.P_cp.time.sec;
    gate0_B.BusAssignment_m.time.nanosec = static_cast<uint32_T>
      (gate0_P.P_cp.time.nsec);

    // BusAssignment: '<S99>/Bus Assignment' incorporates:
    //   BusAssignment: '<S77>/Bus Assignment'
    //   BusAssignment: '<S98>/Bus Assignment'
    //   BusCreator: '<S89>/Bus Creator'
    //   Concatenate: '<S89>/Vector Concatenate'
    //   Constant: '<S105>/Constant'
    //   Constant: '<S89>/Constant'
    //   DataTypeConversion: '<S98>/Data Type Conversion4'

    gate0_B.BusAssignment_p = gate0_P.Constant_Value_ml;
    gate0_B.BusAssignment_p.seqctr = gate0_P.P_cp.seqctr;
    gate0_B.BusAssignment_p.time.sec = gate0_P.P_cp.time.sec;
    gate0_B.BusAssignment_p.time.nanosec = static_cast<uint32_T>
      (gate0_P.P_cp.time.nsec);

    // BusAssignment: '<S100>/Bus Assignment' incorporates:
    //   BusAssignment: '<S76>/Bus Assignment'
    //   BusAssignment: '<S98>/Bus Assignment'
    //   BusCreator: '<S89>/Bus Creator'
    //   Concatenate: '<S89>/Vector Concatenate'
    //   Constant: '<S106>/Constant'
    //   Constant: '<S89>/Constant'
    //   DataTypeConversion: '<S98>/Data Type Conversion4'

    gate0_B.BusAssignment_d = gate0_P.Constant_Value_f;
    gate0_B.BusAssignment_d.seqctr = gate0_P.P_cp.seqctr;
    gate0_B.BusAssignment_d.time.sec = gate0_P.P_cp.time.sec;
    gate0_B.BusAssignment_d.time.nanosec = static_cast<uint32_T>
      (gate0_P.P_cp.time.nsec);

    // BusAssignment: '<S101>/Bus Assignment' incorporates:
    //   BusAssignment: '<S75>/Bus Assignment'
    //   BusAssignment: '<S98>/Bus Assignment'
    //   BusCreator: '<S89>/Bus Creator'
    //   Concatenate: '<S89>/Vector Concatenate'
    //   Constant: '<S107>/Constant'
    //   Constant: '<S89>/Constant'
    //   DataTypeConversion: '<S98>/Data Type Conversion4'

    gate0_B.BusAssignment_jh = gate0_P.Constant_Value_b;
    gate0_B.BusAssignment_jh.seqctr = gate0_P.P_cp.seqctr;
    gate0_B.BusAssignment_jh.time.sec = gate0_P.P_cp.time.sec;
    gate0_B.BusAssignment_jh.time.nanosec = static_cast<uint32_T>
      (gate0_P.P_cp.time.nsec);

    // BusAssignment: '<S94>/Bus Assignment2' incorporates:
    //   BusAssignment: '<S73>/Bus Assignment2'
    //   BusAssignment: '<S75>/Bus Assignment'
    //   BusAssignment: '<S76>/Bus Assignment'
    //   BusAssignment: '<S77>/Bus Assignment'
    //   BusAssignment: '<S78>/Bus Assignment'
    //   BusAssignment: '<S79>/Bus Assignment'
    //   BusAssignment: '<S80>/Bus Assignment'
    //   Concatenate: '<S94>/Vector Concatenate'
    //   Constant: '<S94>/Constant'
    //   Constant: '<S94>/Constant1'
    //   Constant: '<S95>/Constant'

    gate0_B.BusAssignment2 = gate0_P.Constant_Value_gk;
    gate0_B.BusAssignment2.cpseq[0] = gate0_B.BusAssignment_h;
    gate0_B.BusAssignment2.cpseq[1] = gate0_B.BusAssignment_j;
    gate0_B.BusAssignment2.cpseq[2] = gate0_B.BusAssignment_m;
    gate0_B.BusAssignment2.cpseq[3] = gate0_B.BusAssignment_p;
    gate0_B.BusAssignment2.cpseq[4] = gate0_B.BusAssignment_d;
    gate0_B.BusAssignment2.cpseq[5] = gate0_B.BusAssignment_jh;
    gate0_B.BusAssignment2.cpseq_SL_Info.CurrentLength = gate0_ConstB.Width;
    gate0_B.BusAssignment2.cur_cpid = gate0_P.Constant1_Value_e;
    gate0_B.BusAssignment2.health = gate0_P.Constant_Value_c;

    // BusAssignment: '<S88>/Bus Assignment' incorporates:
    //   BusAssignment: '<S73>/Bus Assignment2'
    //   Constant: '<S91>/Constant'
    //   DataTypeConversion: '<S88>/Data Type Conversion'
    //   DataTypeConversion: '<S88>/Data Type Conversion1'

    gate0_B.BusAssignment = gate0_P.Constant_Value_d;
    gate0_B.BusAssignment.seqctr = gate0_B.signalIn.seqctr;
    gate0_B.BusAssignment.mutex = static_cast<uint8_T>(gate0_B.signalIn.mutex);
    gate0_B.BusAssignment.cpseq = gate0_B.BusAssignment2;

    // MATLABSystem: '<S92>/SinkBlock' incorporates:
    //   BusAssignment: '<S88>/Bus Assignment'

    Pub_gate0_2323.publish(&gate0_B.BusAssignment);

    // MATLABSystem: '<S93>/SinkBlock' incorporates:
    //   BusAssignment: '<S88>/Bus Assignment'

    Pub_gate0_2324.publish(&gate0_B.BusAssignment);
  }

  // End of Outputs for SubSystem: '<Root>/send token'

  // Outputs for Enabled SubSystem: '<Root>/send carinputs' incorporates:
  //   EnablePort: '<S5>/Enable'

  if (gate0_B.AND1) {
    // BusAssignment: '<S75>/Bus Assignment' incorporates:
    //   BusCreator generated from: '<S4>/MATLAB Function'
    //   Constant: '<S81>/Constant'
    //   DataTypeConversion: '<S75>/Data Type Conversion4'
    //   MATLAB Function: '<S4>/MATLAB Function'

    gate0_B.BusAssignment_jh = gate0_P.Constant_Value_g4;
    gate0_B.BusAssignment_jh.seqctr =
      gate0_B.rtb_BusConversion_InsertedFor_m.seqctr;
    gate0_B.BusAssignment_jh.time.sec =
      gate0_B.rtb_BusConversion_InsertedFor_m.time.sec;
    gate0_B.BusAssignment_jh.time.nanosec = static_cast<uint32_T>
      (gate0_B.rtb_BusConversion_InsertedFor_m.time.nsec);

    // BusAssignment: '<S76>/Bus Assignment' incorporates:
    //   BusCreator generated from: '<S4>/MATLAB Function'
    //   Constant: '<S82>/Constant'
    //   DataTypeConversion: '<S76>/Data Type Conversion4'
    //   MATLAB Function: '<S4>/MATLAB Function'

    gate0_B.BusAssignment_d = gate0_P.Constant_Value_do;
    gate0_B.BusAssignment_d.seqctr =
      gate0_B.rtb_BusConversion_InsertedFo_cl.seqctr;
    gate0_B.BusAssignment_d.time.sec =
      gate0_B.rtb_BusConversion_InsertedFo_cl.time.sec;
    gate0_B.BusAssignment_d.time.nanosec = static_cast<uint32_T>
      (gate0_B.rtb_BusConversion_InsertedFo_cl.time.nsec);

    // BusAssignment: '<S77>/Bus Assignment' incorporates:
    //   BusCreator generated from: '<S4>/MATLAB Function'
    //   Constant: '<S83>/Constant'
    //   DataTypeConversion: '<S77>/Data Type Conversion4'
    //   MATLAB Function: '<S4>/MATLAB Function'

    gate0_B.BusAssignment_p = gate0_P.Constant_Value_p;
    gate0_B.BusAssignment_p.seqctr =
      gate0_B.rtb_BusConversion_InsertedFor_k.seqctr;
    gate0_B.BusAssignment_p.time.sec =
      gate0_B.rtb_BusConversion_InsertedFor_k.time.sec;
    gate0_B.BusAssignment_p.time.nanosec = static_cast<uint32_T>
      (gate0_B.rtb_BusConversion_InsertedFor_k.time.nsec);

    // BusAssignment: '<S78>/Bus Assignment' incorporates:
    //   BusCreator generated from: '<S4>/MATLAB Function'
    //   Constant: '<S84>/Constant'
    //   DataTypeConversion: '<S78>/Data Type Conversion4'
    //   MATLAB Function: '<S4>/MATLAB Function'

    gate0_B.BusAssignment_m = gate0_P.Constant_Value_m;
    gate0_B.BusAssignment_m.seqctr =
      gate0_B.rtb_BusConversion_InsertedFo_cx.seqctr;
    gate0_B.BusAssignment_m.time.sec =
      gate0_B.rtb_BusConversion_InsertedFo_cx.time.sec;
    gate0_B.BusAssignment_m.time.nanosec = static_cast<uint32_T>
      (gate0_B.rtb_BusConversion_InsertedFo_cx.time.nsec);

    // BusAssignment: '<S79>/Bus Assignment' incorporates:
    //   BusCreator generated from: '<S4>/MATLAB Function'
    //   Constant: '<S85>/Constant'
    //   DataTypeConversion: '<S79>/Data Type Conversion4'
    //   MATLAB Function: '<S4>/MATLAB Function'

    gate0_B.BusAssignment_j = gate0_P.Constant_Value_j;
    gate0_B.BusAssignment_j.seqctr =
      gate0_B.rtb_BusConversion_InsertedFor_b.seqctr;
    gate0_B.BusAssignment_j.time.sec =
      gate0_B.rtb_BusConversion_InsertedFor_b.time.sec;
    gate0_B.BusAssignment_j.time.nanosec = static_cast<uint32_T>
      (gate0_B.rtb_BusConversion_InsertedFor_b.time.nsec);

    // BusAssignment: '<S80>/Bus Assignment' incorporates:
    //   BusAssignment: '<S79>/Bus Assignment'
    //   BusCreator generated from: '<S4>/MATLAB Function'
    //   Constant: '<S86>/Constant'
    //   DataTypeConversion: '<S79>/Data Type Conversion4'
    //   MATLAB Function: '<S4>/MATLAB Function'

    gate0_B.BusAssignment_h = gate0_P.Constant_Value_h;
    gate0_B.BusAssignment_h.seqctr =
      gate0_B.rtb_BusConversion_InsertedFor_b.seqctr;
    gate0_B.BusAssignment_h.time.sec =
      gate0_B.rtb_BusConversion_InsertedFor_b.time.sec;
    gate0_B.BusAssignment_h.time.nanosec = static_cast<uint32_T>
      (gate0_B.rtb_BusConversion_InsertedFor_b.time.nsec);

    // BusAssignment: '<S73>/Bus Assignment2' incorporates:
    //   BusAssignment: '<S75>/Bus Assignment'
    //   BusAssignment: '<S76>/Bus Assignment'
    //   BusAssignment: '<S77>/Bus Assignment'
    //   BusAssignment: '<S78>/Bus Assignment'
    //   BusAssignment: '<S79>/Bus Assignment'
    //   BusAssignment: '<S80>/Bus Assignment'
    //   Concatenate: '<S73>/Vector Concatenate'
    //   Constant: '<S73>/Constant'
    //   Constant: '<S73>/Constant1'
    //   Constant: '<S74>/Constant'

    gate0_B.BusAssignment2 = gate0_P.Constant_Value_a;
    gate0_B.BusAssignment2.cpseq[0] = gate0_B.BusAssignment_jh;
    gate0_B.BusAssignment2.cpseq[1] = gate0_B.BusAssignment_d;
    gate0_B.BusAssignment2.cpseq[2] = gate0_B.BusAssignment_p;
    gate0_B.BusAssignment2.cpseq[3] = gate0_B.BusAssignment_m;
    gate0_B.BusAssignment2.cpseq[4] = gate0_B.BusAssignment_j;
    gate0_B.BusAssignment2.cpseq[5] = gate0_B.BusAssignment_h;
    gate0_B.BusAssignment2.cpseq_SL_Info.CurrentLength = gate0_ConstB.Width_j;
    gate0_B.BusAssignment2.cur_cpid = gate0_P.Constant1_Value;
    gate0_B.BusAssignment2.health = gate0_P.Constant_Value_l;

    // BusAssignment: '<S70>/Bus Assignment' incorporates:
    //   BusAssignment: '<S73>/Bus Assignment2'
    //   Constant: '<S70>/carid'
    //   Constant: '<S71>/Constant'
    //   MATLAB Function: '<S4>/MATLAB Function'
    //   SignalConversion generated from: '<S69>/In1'

    gate0_B.BusAssignment_b = gate0_P.Constant_Value_n;
    gate0_B.BusAssignment_b.carid = gate0_P.carid_Value;
    gate0_B.BusAssignment_b.cmd = gate0_B.In1_e.cmd;
    gate0_B.BusAssignment_b.pedals = gate0_B.In1_e.pedals;
    gate0_B.BusAssignment_b.steering = gate0_B.In1_e.steering;
    gate0_B.BusAssignment_b.cpseq = gate0_B.BusAssignment2;

    // MATLABSystem: '<S72>/SinkBlock' incorporates:
    //   BusAssignment: '<S70>/Bus Assignment'

    Pub_gate0_2195.publish(&gate0_B.BusAssignment_b);
  }

  // End of Outputs for SubSystem: '<Root>/send carinputs'

  // Update for UnitDelay: '<S60>/Delay Input1'
  //
  //  Block description for '<S60>/Delay Input1':
  //
  //   Store in Global RAM

  gate0_DW.DelayInput1_DSTATE = gate0_B.In1_e.cpseq.cpseq[2].seqctr;
}

// Model initialize function
void gate0::initialize()
{
  {
    int32_T i;

    // InitializeConditions for UnitDelay: '<S60>/Delay Input1'
    //
    //  Block description for '<S60>/Delay Input1':
    //
    //   Store in Global RAM

    gate0_DW.DelayInput1_DSTATE = gate0_P.DetectChange_vinit;

    // SystemInitialize for Enabled SubSystem: '<S62>/Enabled Subsystem'
    // SystemInitialize for SignalConversion generated from: '<S69>/In1' incorporates:
    //   Outport: '<S69>/Out1'

    gate0_B.In1_e = gate0_P.Out1_Y0_d;

    // End of SystemInitialize for SubSystem: '<S62>/Enabled Subsystem'

    // SystemInitialize for Atomic SubSystem: '<Root>/Subsystem'
    // InitializeConditions for UnitDelay: '<S12>/Unit Delay'
    gate0_DW.UnitDelay_DSTATE = gate0_P.UnitDelay_InitialCondition;

    // SystemInitialize for Enabled SubSystem: '<S9>/Enabled Subsystem'
    // SystemInitialize for SignalConversion generated from: '<S13>/In1' incorporates:
    //   Outport: '<S13>/Out1'

    gate0_B.In1_p = gate0_P.Out1_Y0;

    // End of SystemInitialize for SubSystem: '<S9>/Enabled Subsystem'

    // Start for MATLABSystem: '<S9>/SourceBlock'
    gate0_DW.obj_k.isInitialized = 0;
    gate0_DW.obj_k.matlabCodegenIsDeleted = false;
    gate0_SystemCore_setup(&gate0_DW.obj_k);

    // End of SystemInitialize for SubSystem: '<Root>/Subsystem'

    // SystemInitialize for Atomic SubSystem: '<Root>/Subsystem1'
    // SystemInitialize for Enabled SubSystem: '<S21>/Enabled Subsystem'
    // SystemInitialize for SignalConversion generated from: '<S23>/In1' incorporates:
    //   Outport: '<S23>/Out1'

    gate0_B.In1 = gate0_P.Out1_Y0_m;

    // End of SystemInitialize for SubSystem: '<S21>/Enabled Subsystem'

    // Start for MATLABSystem: '<S21>/SourceBlock'
    gate0_DW.obj_c.isInitialized = 0;
    gate0_DW.obj_c.matlabCodegenIsDeleted = false;
    gate0_SystemCore_setup_j(&gate0_DW.obj_c);

    // End of SystemInitialize for SubSystem: '<Root>/Subsystem1'

    // SystemInitialize for Atomic SubSystem: '<Root>/mbrt_gate_interface'
    // InitializeConditions for UnitDelay: '<S30>/Unit Delay'
    gate0_DW.UnitDelay_DSTATE_f = gate0_P.UnitDelay_InitialCondition_n;

    // SystemInitialize for Enabled SubSystem: '<S3>/gate'
    // InitializeConditions for UnitDelay: '<S46>/Unit Delay'
    gate0_DW.UnitDelay_DSTATE_ga = gate0_P.UnitDelay_InitialCondition_c;

    // InitializeConditions for UnitDelay: '<S46>/Unit Delay1'
    gate0_DW.UnitDelay1_DSTATE_f = gate0_P.UnitDelay1_InitialCondition_k;

    // InitializeConditions for UnitDelay: '<S40>/Unit Delay1'
    gate0_DW.UnitDelay1_DSTATE_h = gate0_P.UnitDelay1_InitialCondition_l;

    // InitializeConditions for UnitDelay: '<S40>/Unit Delay2'
    gate0_DW.UnitDelay2_DSTATE = gate0_P.UnitDelay2_InitialCondition_b;

    // InitializeConditions for UnitDelay: '<S45>/Unit Delay'
    gate0_DW.UnitDelay_DSTATE_g = gate0_P.UnitDelay_InitialCondition_jk;

    // InitializeConditions for UnitDelay: '<S49>/Unit Delay1'
    gate0_DW.UnitDelay1_DSTATE = gate0_P.UnitDelay1_InitialCondition;

    // InitializeConditions for UnitDelay: '<S49>/Unit Delay2'
    gate0_DW.UnitDelay2_DSTATE_d = gate0_P.UnitDelay2_InitialCondition;

    // InitializeConditions for UnitDelay: '<S53>/Unit Delay'
    gate0_DW.UnitDelay_DSTATE_j = gate0_P.UnitDelay_InitialCondition_j;

    // InitializeConditions for UnitDelay: '<S53>/Unit Delay1'
    gate0_DW.UnitDelay1_DSTATE_i = gate0_P.UnitDelay1_InitialCondition_d;

    // InitializeConditions for UnitDelay: '<S52>/Unit Delay'
    gate0_DW.UnitDelay_DSTATE_a = gate0_P.UnitDelay_InitialCondition_g;

    // InitializeConditions for UnitDelay: '<S56>/Unit Delay1'
    gate0_DW.UnitDelay1_DSTATE_c = gate0_P.UnitDelay1_InitialCondition_e;

    // InitializeConditions for UnitDelay: '<S56>/Unit Delay2'
    gate0_DW.UnitDelay2_DSTATE_e = gate0_P.UnitDelay2_InitialCondition_j;

    // SystemInitialize for Chart: '<S31>/gate'
    gate0_B.txToken.seqctr = 0U;
    gate0_B.txToken.mutex = MUTEX::MUTEX0;
    gate0_B.struct_temp.seqctr = 0UL;
    gate0_B.struct_temp.cpId = 0UL;
    gate0_B.struct_temp.time.sec = 0;
    gate0_B.struct_temp.time.nsec = 0;
    for (i = 0; i < 6; i++) {
      gate0_B.txToken.cpseq.cpseq[i] = gate0_B.struct_temp;
    }

    gate0_B.txToken.cpseq.health = false;

    // End of SystemInitialize for Chart: '<S31>/gate'

    // SystemInitialize for Logic: '<S35>/AND1' incorporates:
    //   Outport: '<S31>/txMessageEn'

    gate0_B.AND1 = gate0_P.txMessageEn_Y0;

    // SystemInitialize for RelationalOperator: '<S32>/Compare' incorporates:
    //   Outport: '<S31>/txTokenEn'

    gate0_B.Compare = gate0_P.txTokenEn_Y0;

    // End of SystemInitialize for SubSystem: '<S3>/gate'
    // End of SystemInitialize for SubSystem: '<Root>/mbrt_gate_interface'

    // SystemInitialize for Enabled SubSystem: '<Root>/send token'
    // Start for MATLABSystem: '<S92>/SinkBlock'
    gate0_DW.obj_m.isInitialized = 0;
    gate0_DW.obj_m.matlabCodegenIsDeleted = false;
    gate0_SystemCore_setup_jfh4(&gate0_DW.obj_m);

    // Start for MATLABSystem: '<S93>/SinkBlock'
    gate0_DW.obj_c0.isInitialized = 0;
    gate0_DW.obj_c0.matlabCodegenIsDeleted = false;
    gate0_SystemCore_setup_jfh43(&gate0_DW.obj_c0);

    // End of SystemInitialize for SubSystem: '<Root>/send token'

    // SystemInitialize for Enabled SubSystem: '<Root>/send carinputs'
    // Start for MATLABSystem: '<S72>/SinkBlock'
    gate0_DW.obj_d.isInitialized = 0;
    gate0_DW.obj_d.matlabCodegenIsDeleted = false;
    gate0_SystemCore_setup_jfh(&gate0_DW.obj_d);

    // End of SystemInitialize for SubSystem: '<Root>/send carinputs'

    // Start for MATLABSystem: '<S62>/SourceBlock'
    gate0_DW.obj.isInitialized = 0;
    gate0_DW.obj.matlabCodegenIsDeleted = false;
    gate0_SystemCore_setup_jf(&gate0_DW.obj);
  }
}

// Model terminate function
void gate0::terminate()
{
  // Terminate for MATLABSystem: '<S62>/SourceBlock'
  if (!gate0_DW.obj.matlabCodegenIsDeleted) {
    gate0_DW.obj.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S62>/SourceBlock'

  // Terminate for Atomic SubSystem: '<Root>/Subsystem'
  // Terminate for MATLABSystem: '<S9>/SourceBlock'
  if (!gate0_DW.obj_k.matlabCodegenIsDeleted) {
    gate0_DW.obj_k.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S9>/SourceBlock'
  // End of Terminate for SubSystem: '<Root>/Subsystem'

  // Terminate for Atomic SubSystem: '<Root>/Subsystem1'
  // Terminate for MATLABSystem: '<S21>/SourceBlock'
  if (!gate0_DW.obj_c.matlabCodegenIsDeleted) {
    gate0_DW.obj_c.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S21>/SourceBlock'
  // End of Terminate for SubSystem: '<Root>/Subsystem1'

  // Terminate for Enabled SubSystem: '<Root>/send token'
  // Terminate for MATLABSystem: '<S92>/SinkBlock'
  if (!gate0_DW.obj_m.matlabCodegenIsDeleted) {
    gate0_DW.obj_m.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S92>/SinkBlock'

  // Terminate for MATLABSystem: '<S93>/SinkBlock'
  if (!gate0_DW.obj_c0.matlabCodegenIsDeleted) {
    gate0_DW.obj_c0.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S93>/SinkBlock'
  // End of Terminate for SubSystem: '<Root>/send token'

  // Terminate for Enabled SubSystem: '<Root>/send carinputs'
  // Terminate for MATLABSystem: '<S72>/SinkBlock'
  if (!gate0_DW.obj_d.matlabCodegenIsDeleted) {
    gate0_DW.obj_d.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S72>/SinkBlock'
  // End of Terminate for SubSystem: '<Root>/send carinputs'
}

// Constructor
gate0::gate0() :
  gate0_B(),
  gate0_DW(),
  gate0_M()
{
  // Currently there is no constructor body generated.
}

// Destructor
// Currently there is no destructor body generated.
gate0::~gate0() = default;

// Real-Time Model get method
RT_MODEL_gate0_T * gate0::getRTM()
{
  return (&gate0_M);
}

//
// File trailer for generated code.
//
// [EOF]
//
