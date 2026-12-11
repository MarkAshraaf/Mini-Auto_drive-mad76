//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: sup02_car0.cpp
//
// Code generated for Simulink model 'sup02_car0'.
//
// Model version                  : 4.0
// Simulink Coder version         : 9.9 (R2023a) 19-Nov-2022
// C/C++ source code generated on : Wed Aug  9 11:12:53 2023
//
// Target selection: ert.tlc
// Embedded hardware selection: ARM Compatible->ARM 64-bit (LP64)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#include "sup02_car0.h"
#include "rtwtypes.h"
#include "sup02_car0_types.h"
#include "CheckpointMsg.h"
#include <cmath>
#include "rmw/qos_profiles.h"
#include "rmw/types.h"
#include <stddef.h>

//
// Output and update for atomic system:
//    '<S24>/MATLAB Function'
//    '<S24>/MATLAB Function1'
//    '<S24>/MATLAB Function2'
//    '<S24>/MATLAB Function3'
//    '<S24>/MATLAB Function4'
//    '<S24>/MATLAB Function5'
//
void sup02_car0::sup02_car0_MATLABFunction(real_T rtu_seqctr, const
  SL_Bus_builtin_interfaces_Time *rtu_time, CHECKPOINTMSG *rty_msg)
{
  real_T tmp;
  uint32_T tmp_0;
  rty_msg->time.sec = rtu_time->sec;
  tmp_0 = rtu_time->nanosec;
  if (rtu_time->nanosec > 2147483647U) {
    tmp_0 = 2147483647U;
  }

  rty_msg->time.nsec = static_cast<int32_T>(tmp_0);
  tmp = std::round(rtu_seqctr);
  if (tmp < 1.8446744073709552E+19) {
    if (tmp >= 0.0) {
      rty_msg->seqctr = static_cast<uint64_T>(tmp);
    } else {
      rty_msg->seqctr = 0UL;
    }
  } else {
    rty_msg->seqctr = MAX_uint64_T;
  }

  rty_msg->cpId = 1UL;
}

void sup02_car0::sup02_car0_SystemCore_setup_g(ros_slros2_internal_block_Sub_T
  *obj)
{
  static const char_T tmp[23]{ '/', 'm', 'a', 'd', '/', 'c', 'a', 'r', '0', '/',
    'm', 'c', '1', '/', 'c', 'a', 'r', 'i', 'n', 'p', 'u', 't', 's' };

  rmw_qos_durability_policy_t durability;
  rmw_qos_history_policy_t history;
  rmw_qos_profile_t qos_profile;
  rmw_qos_reliability_policy_t reliability;
  char_T b_zeroDelimTopic[24];
  obj->isInitialized = 1;
  qos_profile = rmw_qos_profile_default;
  history = RMW_QOS_POLICY_HISTORY_KEEP_LAST;
  reliability = RMW_QOS_POLICY_RELIABILITY_RELIABLE;
  durability = RMW_QOS_POLICY_DURABILITY_VOLATILE;
  SET_QOS_VALUES(qos_profile, history, (size_t)1.0, durability, reliability);
  for (int32_T i{0}; i < 23; i++) {
    b_zeroDelimTopic[i] = tmp[i];
  }

  b_zeroDelimTopic[23] = '\x00';
  Sub_sup02_car0_2565.createSubscriber(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

void sup02_car0::sup02_car0_SystemCore_setup_gs(ros_slros2_internal_block_Sub_T *
  obj)
{
  static const char_T tmp[27]{ '/', 'm', 'a', 'd', '/', 'c', 'a', 'r', '0', '/',
    'c', 'h', 'a', 'n', 'n', 'e', 'l', '1', '/', 'm', 'a', 'n', 'e', 'u', 'v',
    'e', 'r' };

  rmw_qos_durability_policy_t durability;
  rmw_qos_history_policy_t history;
  rmw_qos_profile_t qos_profile;
  rmw_qos_reliability_policy_t reliability;
  char_T b_zeroDelimTopic[28];
  obj->isInitialized = 1;
  qos_profile = rmw_qos_profile_default;
  history = RMW_QOS_POLICY_HISTORY_KEEP_LAST;
  reliability = RMW_QOS_POLICY_RELIABILITY_RELIABLE;
  durability = RMW_QOS_POLICY_DURABILITY_VOLATILE;
  SET_QOS_VALUES(qos_profile, history, (size_t)1.0, durability, reliability);
  for (int32_T i{0}; i < 27; i++) {
    b_zeroDelimTopic[i] = tmp[i];
  }

  b_zeroDelimTopic[27] = '\x00';
  Sub_sup02_car0_2628.createSubscriber(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

void sup02_car0::sup02_car0_SystemCore_setup(ros_slros2_internal_block_Pub_T
  *obj)
{
  static const char_T tmp[24]{ '/', 'm', 'a', 'd', '/', 'c', 'a', 'r', '0', '/',
    's', 'u', 'p', '1', '/', 'c', 'a', 'r', 'i', 'n', 'p', 'u', 't', 's' };

  rmw_qos_durability_policy_t durability;
  rmw_qos_history_policy_t history;
  rmw_qos_profile_t qos_profile;
  rmw_qos_reliability_policy_t reliability;
  char_T b_zeroDelimTopic[25];
  obj->isInitialized = 1;
  qos_profile = rmw_qos_profile_default;
  history = RMW_QOS_POLICY_HISTORY_KEEP_LAST;
  reliability = RMW_QOS_POLICY_RELIABILITY_RELIABLE;
  durability = RMW_QOS_POLICY_DURABILITY_VOLATILE;
  SET_QOS_VALUES(qos_profile, history, (size_t)1.0, durability, reliability);
  for (int32_T i{0}; i < 24; i++) {
    b_zeroDelimTopic[i] = tmp[i];
  }

  b_zeroDelimTopic[24] = '\x00';
  Pub_sup02_car0_2466.createPublisher(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

// Model step function
void sup02_car0::step()
{
  CHECKPOINTMSG rtb_cpseq_idx_4;
  CHECKPOINTMSG rtb_cpseq_idx_5;
  boolean_T b_varargout_1;

  // Outputs for Atomic SubSystem: '<Root>/Self Supervision'
  // MATLABSystem: '<S27>/SourceBlock'
  b_varargout_1 = Sub_sup02_car0_2565.getLatestMessage
    (&sup02_car0_B.BusAssignment);

  // Outputs for Enabled SubSystem: '<S27>/Enabled Subsystem' incorporates:
  //   EnablePort: '<S34>/Enable'

  if (b_varargout_1) {
    // SignalConversion generated from: '<S34>/In1'
    sup02_car0_B.In1_a = sup02_car0_B.BusAssignment;
  }

  // End of MATLABSystem: '<S27>/SourceBlock'
  // End of Outputs for SubSystem: '<S27>/Enabled Subsystem'

  // MATLAB Function: '<S24>/MATLAB Function'
  sup02_car0_MATLABFunction(sup02_car0_B.In1_a.cpseq.cpseq[0].seqctr,
    &sup02_car0_B.In1_a.cpseq.cpseq[0].time, &sup02_car0_B.msg_l);

  // MATLAB Function: '<S24>/MATLAB Function1'
  sup02_car0_MATLABFunction(sup02_car0_B.In1_a.cpseq.cpseq[1].seqctr,
    &sup02_car0_B.In1_a.cpseq.cpseq[1].time, &sup02_car0_B.msg_lh);

  // MATLAB Function: '<S24>/MATLAB Function2'
  sup02_car0_MATLABFunction(sup02_car0_B.In1_a.cpseq.cpseq[2].seqctr,
    &sup02_car0_B.In1_a.cpseq.cpseq[2].time, &sup02_car0_B.msg_h);

  // MATLAB Function: '<S24>/MATLAB Function3'
  sup02_car0_MATLABFunction(sup02_car0_B.In1_a.cpseq.cpseq[3].seqctr,
    &sup02_car0_B.In1_a.cpseq.cpseq[3].time, &sup02_car0_B.msg_g);

  // MATLAB Function: '<S24>/MATLAB Function4'
  sup02_car0_MATLABFunction(sup02_car0_B.In1_a.cpseq.cpseq[4].seqctr,
    &sup02_car0_B.In1_a.cpseq.cpseq[4].time, &sup02_car0_B.msg_m);

  // MATLAB Function: '<S24>/MATLAB Function5'
  sup02_car0_MATLABFunction(sup02_car0_B.In1_a.cpseq.cpseq[5].seqctr,
    &sup02_car0_B.In1_a.cpseq.cpseq[5].time, &sup02_car0_B.msg_ma);

  // Concatenate: '<S24>/Vector Concatenate'
  sup02_car0_B.rtb_cpseq_idx_0 = sup02_car0_B.msg_l;
  sup02_car0_B.rtb_cpseq_idx_1 = sup02_car0_B.msg_lh;
  sup02_car0_B.rtb_cpseq_idx_2 = sup02_car0_B.msg_h;
  sup02_car0_B.rtb_cpseq_idx_3 = sup02_car0_B.msg_g;
  rtb_cpseq_idx_4 = sup02_car0_B.msg_m;
  rtb_cpseq_idx_5 = sup02_car0_B.msg_ma;

  // MATLABSystem: '<S37>/SourceBlock'
  b_varargout_1 = Sub_sup02_car0_2628.getLatestMessage
    (&sup02_car0_B.b_varargout_2);

  // Outputs for Enabled SubSystem: '<S37>/Enabled Subsystem' incorporates:
  //   EnablePort: '<S39>/Enable'

  if (b_varargout_1) {
    // SignalConversion generated from: '<S39>/In1'
    sup02_car0_B.In1 = sup02_car0_B.b_varargout_2;
  }

  // End of MATLABSystem: '<S37>/SourceBlock'
  // End of Outputs for SubSystem: '<S37>/Enabled Subsystem'

  // MATLAB Function: '<S38>/MATLAB Function1'
  sup02_car0_MATLABFunction(sup02_car0_B.In1.cpseq.cpseq[0].seqctr,
    &sup02_car0_B.In1.cpseq.cpseq[0].time, &sup02_car0_B.msg_ma);

  // MATLAB Function: '<S38>/MATLAB Function2'
  sup02_car0_MATLABFunction(sup02_car0_B.In1.cpseq.cpseq[1].seqctr,
    &sup02_car0_B.In1.cpseq.cpseq[1].time, &sup02_car0_B.msg_m);

  // MATLAB Function: '<S38>/MATLAB Function3'
  sup02_car0_MATLABFunction(sup02_car0_B.In1.cpseq.cpseq[2].seqctr,
    &sup02_car0_B.In1.cpseq.cpseq[2].time, &sup02_car0_B.msg_g);

  // MATLAB Function: '<S38>/MATLAB Function4'
  sup02_car0_MATLABFunction(sup02_car0_B.In1.cpseq.cpseq[3].seqctr,
    &sup02_car0_B.In1.cpseq.cpseq[3].time, &sup02_car0_B.msg_h);

  // MATLAB Function: '<S38>/MATLAB Function5'
  sup02_car0_MATLABFunction(sup02_car0_B.In1.cpseq.cpseq[4].seqctr,
    &sup02_car0_B.In1.cpseq.cpseq[4].time, &sup02_car0_B.msg_lh);

  // MATLAB Function: '<S38>/MATLAB Function6'
  sup02_car0_MATLABFunction(sup02_car0_B.In1.cpseq.cpseq[5].seqctr,
    &sup02_car0_B.In1.cpseq.cpseq[5].time, &sup02_car0_B.msg_l);

  // Switch: '<S6>/Switch' incorporates:
  //   Bias: '<S6>/Bias'
  //   Constant: '<S6>/Constant'
  //   RelationalOperator: '<S35>/FixPt Relational Operator'
  //   UnitDelay: '<S35>/Delay Input1'
  //   UnitDelay: '<S6>/Unit Delay'
  //
  //  Block description for '<S35>/Delay Input1':
  //
  //   Store in Global RAM

  if (sup02_car0_B.In1.cpseq.cpseq[0].seqctr != sup02_car0_DW.DelayInput1_DSTATE)
  {
    sup02_car0_DW.UnitDelay_DSTATE = sup02_car0_P.Constant_Value_ef;
  } else {
    sup02_car0_DW.UnitDelay_DSTATE += sup02_car0_P.Bias_Bias_g;
  }

  // End of Switch: '<S6>/Switch'

  // UnitDelay: '<S25>/Delay Input1' incorporates:
  //   UnitDelay: '<S35>/Delay Input1'
  //
  //  Block description for '<S25>/Delay Input1':
  //
  //   Store in Global RAM
  //
  //  Block description for '<S35>/Delay Input1':
  //
  //   Store in Global RAM

  sup02_car0_DW.DelayInput1_DSTATE = sup02_car0_DW.DelayInput1_DSTATE_d;

  // Switch: '<S5>/Switch' incorporates:
  //   Bias: '<S5>/Bias'
  //   Constant: '<S5>/Constant'
  //   RelationalOperator: '<S25>/FixPt Relational Operator'
  //   UnitDelay: '<S35>/Delay Input1'
  //   UnitDelay: '<S5>/Unit Delay'
  //
  //  Block description for '<S35>/Delay Input1':
  //
  //   Store in Global RAM

  if (sup02_car0_B.In1_a.cpseq.cpseq[3].seqctr !=
      sup02_car0_DW.DelayInput1_DSTATE) {
    sup02_car0_DW.UnitDelay_DSTATE_b = sup02_car0_P.Constant_Value_az;
  } else {
    sup02_car0_DW.UnitDelay_DSTATE_b += sup02_car0_P.Bias_Bias;
  }

  // End of Switch: '<S5>/Switch'

  // DataTypeConversion: '<S12>/Data Type Conversion1' incorporates:
  //   BusCreator generated from: '<S3>/MATLAB Function'
  //   Concatenate: '<S24>/Vector Concatenate'
  //   UnitDelay: '<S35>/Delay Input1'
  //
  //  Block description for '<S35>/Delay Input1':
  //
  //   Store in Global RAM

  sup02_car0_DW.DelayInput1_DSTATE = static_cast<real_T>
    (sup02_car0_B.rtb_cpseq_idx_0.seqctr);

  // BusAssignment: '<S12>/Bus Assignment' incorporates:
  //   BusCreator generated from: '<S3>/MATLAB Function'
  //   Concatenate: '<S24>/Vector Concatenate'
  //   Constant: '<S18>/Constant'
  //   DataTypeConversion: '<S12>/Data Type Conversion4'
  //   UnitDelay: '<S35>/Delay Input1'
  //
  //  Block description for '<S35>/Delay Input1':
  //
  //   Store in Global RAM

  sup02_car0_B.BusAssignment_g = sup02_car0_P.Constant_Value_p;
  sup02_car0_B.BusAssignment_g.seqctr = sup02_car0_DW.DelayInput1_DSTATE;
  sup02_car0_B.BusAssignment_g.time.sec = sup02_car0_B.rtb_cpseq_idx_0.time.sec;
  sup02_car0_B.BusAssignment_g.time.nanosec = static_cast<uint32_T>
    (sup02_car0_B.rtb_cpseq_idx_0.time.nsec);

  // DataTypeConversion: '<S13>/Data Type Conversion1' incorporates:
  //   BusCreator generated from: '<S3>/MATLAB Function'
  //   Concatenate: '<S24>/Vector Concatenate'
  //   UnitDelay: '<S35>/Delay Input1'
  //
  //  Block description for '<S35>/Delay Input1':
  //
  //   Store in Global RAM

  sup02_car0_DW.DelayInput1_DSTATE = static_cast<real_T>
    (sup02_car0_B.rtb_cpseq_idx_1.seqctr);

  // BusAssignment: '<S13>/Bus Assignment' incorporates:
  //   BusCreator generated from: '<S3>/MATLAB Function'
  //   Concatenate: '<S24>/Vector Concatenate'
  //   Constant: '<S19>/Constant'
  //   DataTypeConversion: '<S13>/Data Type Conversion4'
  //   UnitDelay: '<S35>/Delay Input1'
  //
  //  Block description for '<S35>/Delay Input1':
  //
  //   Store in Global RAM

  sup02_car0_B.BusAssignment_d = sup02_car0_P.Constant_Value_c;
  sup02_car0_B.BusAssignment_d.seqctr = sup02_car0_DW.DelayInput1_DSTATE;
  sup02_car0_B.BusAssignment_d.time.sec = sup02_car0_B.rtb_cpseq_idx_1.time.sec;
  sup02_car0_B.BusAssignment_d.time.nanosec = static_cast<uint32_T>
    (sup02_car0_B.rtb_cpseq_idx_1.time.nsec);

  // DataTypeConversion: '<S14>/Data Type Conversion1' incorporates:
  //   BusCreator generated from: '<S3>/MATLAB Function'
  //   Concatenate: '<S24>/Vector Concatenate'
  //   UnitDelay: '<S35>/Delay Input1'
  //
  //  Block description for '<S35>/Delay Input1':
  //
  //   Store in Global RAM

  sup02_car0_DW.DelayInput1_DSTATE = static_cast<real_T>
    (sup02_car0_B.rtb_cpseq_idx_2.seqctr);

  // BusAssignment: '<S14>/Bus Assignment' incorporates:
  //   BusCreator generated from: '<S3>/MATLAB Function'
  //   Concatenate: '<S24>/Vector Concatenate'
  //   Constant: '<S20>/Constant'
  //   DataTypeConversion: '<S14>/Data Type Conversion4'
  //   UnitDelay: '<S35>/Delay Input1'
  //
  //  Block description for '<S35>/Delay Input1':
  //
  //   Store in Global RAM

  sup02_car0_B.BusAssignment_e = sup02_car0_P.Constant_Value_d;
  sup02_car0_B.BusAssignment_e.seqctr = sup02_car0_DW.DelayInput1_DSTATE;
  sup02_car0_B.BusAssignment_e.time.sec = sup02_car0_B.rtb_cpseq_idx_2.time.sec;
  sup02_car0_B.BusAssignment_e.time.nanosec = static_cast<uint32_T>
    (sup02_car0_B.rtb_cpseq_idx_2.time.nsec);

  // DataTypeConversion: '<S15>/Data Type Conversion1' incorporates:
  //   BusCreator generated from: '<S3>/MATLAB Function'
  //   Concatenate: '<S24>/Vector Concatenate'
  //   UnitDelay: '<S35>/Delay Input1'
  //
  //  Block description for '<S35>/Delay Input1':
  //
  //   Store in Global RAM

  sup02_car0_DW.DelayInput1_DSTATE = static_cast<real_T>
    (sup02_car0_B.rtb_cpseq_idx_3.seqctr);

  // BusAssignment: '<S15>/Bus Assignment' incorporates:
  //   BusCreator generated from: '<S3>/MATLAB Function'
  //   Concatenate: '<S24>/Vector Concatenate'
  //   Constant: '<S21>/Constant'
  //   DataTypeConversion: '<S15>/Data Type Conversion4'
  //   UnitDelay: '<S35>/Delay Input1'
  //
  //  Block description for '<S35>/Delay Input1':
  //
  //   Store in Global RAM

  sup02_car0_B.BusAssignment_e1 = sup02_car0_P.Constant_Value_a;
  sup02_car0_B.BusAssignment_e1.seqctr = sup02_car0_DW.DelayInput1_DSTATE;
  sup02_car0_B.BusAssignment_e1.time.sec = sup02_car0_B.rtb_cpseq_idx_3.time.sec;
  sup02_car0_B.BusAssignment_e1.time.nanosec = static_cast<uint32_T>
    (sup02_car0_B.rtb_cpseq_idx_3.time.nsec);

  // DataTypeConversion: '<S16>/Data Type Conversion1' incorporates:
  //   BusCreator generated from: '<S3>/MATLAB Function'
  //   Concatenate: '<S24>/Vector Concatenate'
  //   UnitDelay: '<S35>/Delay Input1'
  //
  //  Block description for '<S35>/Delay Input1':
  //
  //   Store in Global RAM

  sup02_car0_DW.DelayInput1_DSTATE = static_cast<real_T>(rtb_cpseq_idx_4.seqctr);

  // BusAssignment: '<S16>/Bus Assignment' incorporates:
  //   BusCreator generated from: '<S3>/MATLAB Function'
  //   Concatenate: '<S24>/Vector Concatenate'
  //   Constant: '<S22>/Constant'
  //   DataTypeConversion: '<S16>/Data Type Conversion4'
  //   UnitDelay: '<S35>/Delay Input1'
  //
  //  Block description for '<S35>/Delay Input1':
  //
  //   Store in Global RAM

  sup02_car0_B.BusAssignment_a = sup02_car0_P.Constant_Value_h;
  sup02_car0_B.BusAssignment_a.seqctr = sup02_car0_DW.DelayInput1_DSTATE;
  sup02_car0_B.BusAssignment_a.time.sec = rtb_cpseq_idx_4.time.sec;
  sup02_car0_B.BusAssignment_a.time.nanosec = static_cast<uint32_T>
    (rtb_cpseq_idx_4.time.nsec);

  // DataTypeConversion: '<S17>/Data Type Conversion1' incorporates:
  //   BusCreator generated from: '<S3>/MATLAB Function'
  //   Concatenate: '<S24>/Vector Concatenate'
  //   UnitDelay: '<S35>/Delay Input1'
  //
  //  Block description for '<S35>/Delay Input1':
  //
  //   Store in Global RAM

  sup02_car0_DW.DelayInput1_DSTATE = static_cast<real_T>(rtb_cpseq_idx_5.seqctr);

  // BusAssignment: '<S17>/Bus Assignment' incorporates:
  //   BusCreator generated from: '<S3>/MATLAB Function'
  //   Concatenate: '<S24>/Vector Concatenate'
  //   Constant: '<S23>/Constant'
  //   DataTypeConversion: '<S17>/Data Type Conversion4'
  //   UnitDelay: '<S35>/Delay Input1'
  //
  //  Block description for '<S35>/Delay Input1':
  //
  //   Store in Global RAM

  sup02_car0_B.BusAssignment_e4 = sup02_car0_P.Constant_Value_g;
  sup02_car0_B.BusAssignment_e4.seqctr = sup02_car0_DW.DelayInput1_DSTATE;
  sup02_car0_B.BusAssignment_e4.time.sec = rtb_cpseq_idx_5.time.sec;
  sup02_car0_B.BusAssignment_e4.time.nanosec = static_cast<uint32_T>
    (rtb_cpseq_idx_5.time.nsec);

  // BusAssignment: '<S10>/Bus Assignment2' incorporates:
  //   Concatenate: '<S10>/Vector Concatenate'
  //   Constant: '<S10>/Constant1'
  //   Constant: '<S11>/Constant'
  //   Constant: '<S46>/Constant'
  //   Constant: '<S47>/Constant'
  //   Logic: '<S1>/AND'
  //   RelationalOperator: '<S46>/Compare'
  //   RelationalOperator: '<S47>/Compare'
  //   UnitDelay: '<S5>/Unit Delay'
  //   UnitDelay: '<S6>/Unit Delay'

  sup02_car0_B.BusAssignment2 = sup02_car0_P.Constant_Value_b;
  sup02_car0_B.BusAssignment2.cpseq[0] = sup02_car0_B.BusAssignment_g;
  sup02_car0_B.BusAssignment2.cpseq[1] = sup02_car0_B.BusAssignment_d;
  sup02_car0_B.BusAssignment2.cpseq[2] = sup02_car0_B.BusAssignment_e;
  sup02_car0_B.BusAssignment2.cpseq[3] = sup02_car0_B.BusAssignment_e1;
  sup02_car0_B.BusAssignment2.cpseq[4] = sup02_car0_B.BusAssignment_a;
  sup02_car0_B.BusAssignment2.cpseq[5] = sup02_car0_B.BusAssignment_e4;
  sup02_car0_B.BusAssignment2.cpseq_SL_Info.CurrentLength = sup02_car0_B.Width;
  sup02_car0_B.BusAssignment2.cur_cpid = sup02_car0_P.Constant1_Value;
  sup02_car0_B.BusAssignment2.health = ((sup02_car0_DW.UnitDelay_DSTATE <=
    sup02_car0_P.CompareToConstant_const) && (sup02_car0_DW.UnitDelay_DSTATE_b <=
    sup02_car0_P.CompareToConstant_const_b));

  // BusAssignment: '<S7>/Bus Assignment' incorporates:
  //   Constant: '<S7>/carid'
  //   Constant: '<S8>/Constant'
  //   MATLAB Function: '<S3>/MATLAB Function'

  sup02_car0_B.BusAssignment = sup02_car0_P.Constant_Value_e;
  sup02_car0_B.BusAssignment.carid = sup02_car0_P.carid_Value;
  sup02_car0_B.BusAssignment.cmd = sup02_car0_B.In1_a.cmd;
  sup02_car0_B.BusAssignment.pedals = sup02_car0_B.In1_a.pedals;
  sup02_car0_B.BusAssignment.steering = sup02_car0_B.In1_a.steering;
  sup02_car0_B.BusAssignment.cpseq = sup02_car0_B.BusAssignment2;

  // MATLABSystem: '<S9>/SinkBlock'
  Pub_sup02_car0_2466.publish(&sup02_car0_B.BusAssignment);

  // Update for UnitDelay: '<S35>/Delay Input1'
  //
  //  Block description for '<S35>/Delay Input1':
  //
  //   Store in Global RAM

  sup02_car0_DW.DelayInput1_DSTATE = sup02_car0_B.In1.cpseq.cpseq[0].seqctr;

  // Update for UnitDelay: '<S25>/Delay Input1'
  //
  //  Block description for '<S25>/Delay Input1':
  //
  //   Store in Global RAM

  sup02_car0_DW.DelayInput1_DSTATE_d = sup02_car0_B.In1_a.cpseq.cpseq[3].seqctr;

  // End of Outputs for SubSystem: '<Root>/Self Supervision'

  // Outport: '<Root>/default' incorporates:
  //   Constant: '<S1>/Constant'

  sup02_car0_Y.default_e = sup02_car0_P.Constant_Value_ib;
}

// Model initialize function
void sup02_car0::initialize()
{
  // SystemInitialize for Atomic SubSystem: '<Root>/Self Supervision'
  // Start for Width: '<S10>/Width'
  sup02_car0_B.Width = 6U;

  // InitializeConditions for UnitDelay: '<S35>/Delay Input1'
  //
  //  Block description for '<S35>/Delay Input1':
  //
  //   Store in Global RAM

  sup02_car0_DW.DelayInput1_DSTATE = sup02_car0_P.DetectChange_vinit;

  // InitializeConditions for UnitDelay: '<S6>/Unit Delay'
  sup02_car0_DW.UnitDelay_DSTATE = sup02_car0_P.UnitDelay_InitialCondition;

  // InitializeConditions for UnitDelay: '<S25>/Delay Input1'
  //
  //  Block description for '<S25>/Delay Input1':
  //
  //   Store in Global RAM

  sup02_car0_DW.DelayInput1_DSTATE_d = sup02_car0_P.DetectChange_vinit_h;

  // InitializeConditions for UnitDelay: '<S5>/Unit Delay'
  sup02_car0_DW.UnitDelay_DSTATE_b = sup02_car0_P.UnitDelay_InitialCondition_k;

  // SystemInitialize for Enabled SubSystem: '<S27>/Enabled Subsystem'
  // SystemInitialize for SignalConversion generated from: '<S34>/In1' incorporates:
  //   Outport: '<S34>/Out1'

  sup02_car0_B.In1_a = sup02_car0_P.Out1_Y0_i;

  // End of SystemInitialize for SubSystem: '<S27>/Enabled Subsystem'

  // SystemInitialize for Enabled SubSystem: '<S37>/Enabled Subsystem'
  // SystemInitialize for SignalConversion generated from: '<S39>/In1' incorporates:
  //   Outport: '<S39>/Out1'

  sup02_car0_B.In1 = sup02_car0_P.Out1_Y0;

  // End of SystemInitialize for SubSystem: '<S37>/Enabled Subsystem'

  // Start for MATLABSystem: '<S27>/SourceBlock'
  sup02_car0_DW.obj_j.isInitialized = 0;
  sup02_car0_DW.obj_j.matlabCodegenIsDeleted = false;
  sup02_car0_SystemCore_setup_g(&sup02_car0_DW.obj_j);

  // Start for MATLABSystem: '<S37>/SourceBlock'
  sup02_car0_DW.obj_a.isInitialized = 0;
  sup02_car0_DW.obj_a.matlabCodegenIsDeleted = false;
  sup02_car0_SystemCore_setup_gs(&sup02_car0_DW.obj_a);

  // Start for MATLABSystem: '<S9>/SinkBlock'
  sup02_car0_DW.obj.isInitialized = 0;
  sup02_car0_DW.obj.matlabCodegenIsDeleted = false;
  sup02_car0_SystemCore_setup(&sup02_car0_DW.obj);

  // End of SystemInitialize for SubSystem: '<Root>/Self Supervision'
}

// Model terminate function
void sup02_car0::terminate()
{
  // Terminate for Atomic SubSystem: '<Root>/Self Supervision'
  // Terminate for MATLABSystem: '<S27>/SourceBlock'
  if (!sup02_car0_DW.obj_j.matlabCodegenIsDeleted) {
    sup02_car0_DW.obj_j.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S27>/SourceBlock'

  // Terminate for MATLABSystem: '<S37>/SourceBlock'
  if (!sup02_car0_DW.obj_a.matlabCodegenIsDeleted) {
    sup02_car0_DW.obj_a.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S37>/SourceBlock'

  // Terminate for MATLABSystem: '<S9>/SinkBlock'
  if (!sup02_car0_DW.obj.matlabCodegenIsDeleted) {
    sup02_car0_DW.obj.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S9>/SinkBlock'
  // End of Terminate for SubSystem: '<Root>/Self Supervision'
}

// Constructor
sup02_car0::sup02_car0() :
  sup02_car0_Y(),
  sup02_car0_B(),
  sup02_car0_DW(),
  sup02_car0_M()
{
  // Currently there is no constructor body generated.
}

// Destructor
// Currently there is no destructor body generated.
sup02_car0::~sup02_car0() = default;

// Real-Time Model get method
RT_MODEL_sup02_car0_T * sup02_car0::getRTM()
{
  return (&sup02_car0_M);
}

//
// File trailer for generated code.
//
// [EOF]
//
