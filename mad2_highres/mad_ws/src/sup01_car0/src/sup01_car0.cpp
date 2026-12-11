//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: sup01_car0.cpp
//
// Code generated for Simulink model 'sup01_car0'.
//
// Model version                  : 4.0
// Simulink Coder version         : 9.9 (R2023a) 19-Nov-2022
// C/C++ source code generated on : Wed Aug  9 11:12:36 2023
//
// Target selection: ert.tlc
// Embedded hardware selection: Intel->x86-64 (Linux 64)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#include "sup01_car0.h"
#include "rtwtypes.h"
#include "sup01_car0_types.h"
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
void sup01_car0::sup01_car0_MATLABFunction(real_T rtu_seqctr, const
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

void sup01_car0::sup01_car0_SystemCore_setup_d(ros_slros2_internal_block_Sub_T
  *obj)
{
  static const char_T tmp[23]{ '/', 'm', 'a', 'd', '/', 'c', 'a', 'r', '0', '/',
    'm', 'c', '0', '/', 'c', 'a', 'r', 'i', 'n', 'p', 'u', 't', 's' };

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
  Sub_sup01_car0_2063.createSubscriber(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

void sup01_car0::sup01_car0_SystemCore_setup_ds(ros_slros2_internal_block_Sub_T *
  obj)
{
  static const char_T tmp[27]{ '/', 'm', 'a', 'd', '/', 'c', 'a', 'r', '0', '/',
    'c', 'h', 'a', 'n', 'n', 'e', 'l', '0', '/', 'm', 'a', 'n', 'e', 'u', 'v',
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
  Sub_sup01_car0_2416.createSubscriber(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

void sup01_car0::sup01_car0_SystemCore_setup(ros_slros2_internal_block_Pub_T
  *obj)
{
  static const char_T tmp[24]{ '/', 'm', 'a', 'd', '/', 'c', 'a', 'r', '0', '/',
    's', 'u', 'p', '0', '/', 'c', 'a', 'r', 'i', 'n', 'p', 'u', 't', 's' };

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
  Pub_sup01_car0_2024.createPublisher(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

// Model step function
void sup01_car0::step()
{
  CHECKPOINTMSG rtb_cpseq_idx_4;
  CHECKPOINTMSG rtb_cpseq_idx_5;
  boolean_T b_varargout_1;

  // Outputs for Atomic SubSystem: '<Root>/Self Supervision'
  // MATLABSystem: '<S27>/SourceBlock'
  b_varargout_1 = Sub_sup01_car0_2063.getLatestMessage
    (&sup01_car0_B.BusAssignment);

  // Outputs for Enabled SubSystem: '<S27>/Enabled Subsystem' incorporates:
  //   EnablePort: '<S34>/Enable'

  if (b_varargout_1) {
    // SignalConversion generated from: '<S34>/In1'
    sup01_car0_B.In1_o = sup01_car0_B.BusAssignment;
  }

  // End of MATLABSystem: '<S27>/SourceBlock'
  // End of Outputs for SubSystem: '<S27>/Enabled Subsystem'

  // MATLAB Function: '<S24>/MATLAB Function'
  sup01_car0_MATLABFunction(sup01_car0_B.In1_o.cpseq.cpseq[0].seqctr,
    &sup01_car0_B.In1_o.cpseq.cpseq[0].time, &sup01_car0_B.msg_n);

  // MATLAB Function: '<S24>/MATLAB Function1'
  sup01_car0_MATLABFunction(sup01_car0_B.In1_o.cpseq.cpseq[1].seqctr,
    &sup01_car0_B.In1_o.cpseq.cpseq[1].time, &sup01_car0_B.msg_m);

  // MATLAB Function: '<S24>/MATLAB Function2'
  sup01_car0_MATLABFunction(sup01_car0_B.In1_o.cpseq.cpseq[2].seqctr,
    &sup01_car0_B.In1_o.cpseq.cpseq[2].time, &sup01_car0_B.msg_j);

  // MATLAB Function: '<S24>/MATLAB Function3'
  sup01_car0_MATLABFunction(sup01_car0_B.In1_o.cpseq.cpseq[3].seqctr,
    &sup01_car0_B.In1_o.cpseq.cpseq[3].time, &sup01_car0_B.msg_f);

  // MATLAB Function: '<S24>/MATLAB Function4'
  sup01_car0_MATLABFunction(sup01_car0_B.In1_o.cpseq.cpseq[4].seqctr,
    &sup01_car0_B.In1_o.cpseq.cpseq[4].time, &sup01_car0_B.msg_n4);

  // MATLAB Function: '<S24>/MATLAB Function5'
  sup01_car0_MATLABFunction(sup01_car0_B.In1_o.cpseq.cpseq[5].seqctr,
    &sup01_car0_B.In1_o.cpseq.cpseq[5].time, &sup01_car0_B.msg_bj);

  // Concatenate: '<S24>/Vector Concatenate'
  sup01_car0_B.rtb_cpseq_idx_0 = sup01_car0_B.msg_n;
  sup01_car0_B.rtb_cpseq_idx_1 = sup01_car0_B.msg_m;
  sup01_car0_B.rtb_cpseq_idx_2 = sup01_car0_B.msg_j;
  sup01_car0_B.rtb_cpseq_idx_3 = sup01_car0_B.msg_f;
  rtb_cpseq_idx_4 = sup01_car0_B.msg_n4;
  rtb_cpseq_idx_5 = sup01_car0_B.msg_bj;

  // MATLABSystem: '<S37>/SourceBlock'
  b_varargout_1 = Sub_sup01_car0_2416.getLatestMessage
    (&sup01_car0_B.b_varargout_2);

  // Outputs for Enabled SubSystem: '<S37>/Enabled Subsystem' incorporates:
  //   EnablePort: '<S39>/Enable'

  if (b_varargout_1) {
    // SignalConversion generated from: '<S39>/In1'
    sup01_car0_B.In1 = sup01_car0_B.b_varargout_2;
  }

  // End of MATLABSystem: '<S37>/SourceBlock'
  // End of Outputs for SubSystem: '<S37>/Enabled Subsystem'

  // MATLAB Function: '<S38>/MATLAB Function1'
  sup01_car0_MATLABFunction(sup01_car0_B.In1.cpseq.cpseq[0].seqctr,
    &sup01_car0_B.In1.cpseq.cpseq[0].time, &sup01_car0_B.msg_bj);

  // MATLAB Function: '<S38>/MATLAB Function2'
  sup01_car0_MATLABFunction(sup01_car0_B.In1.cpseq.cpseq[1].seqctr,
    &sup01_car0_B.In1.cpseq.cpseq[1].time, &sup01_car0_B.msg_n4);

  // MATLAB Function: '<S38>/MATLAB Function3'
  sup01_car0_MATLABFunction(sup01_car0_B.In1.cpseq.cpseq[2].seqctr,
    &sup01_car0_B.In1.cpseq.cpseq[2].time, &sup01_car0_B.msg_f);

  // MATLAB Function: '<S38>/MATLAB Function4'
  sup01_car0_MATLABFunction(sup01_car0_B.In1.cpseq.cpseq[3].seqctr,
    &sup01_car0_B.In1.cpseq.cpseq[3].time, &sup01_car0_B.msg_j);

  // MATLAB Function: '<S38>/MATLAB Function5'
  sup01_car0_MATLABFunction(sup01_car0_B.In1.cpseq.cpseq[4].seqctr,
    &sup01_car0_B.In1.cpseq.cpseq[4].time, &sup01_car0_B.msg_m);

  // MATLAB Function: '<S38>/MATLAB Function6'
  sup01_car0_MATLABFunction(sup01_car0_B.In1.cpseq.cpseq[5].seqctr,
    &sup01_car0_B.In1.cpseq.cpseq[5].time, &sup01_car0_B.msg_n);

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

  if (sup01_car0_B.In1.cpseq.cpseq[0].seqctr != sup01_car0_DW.DelayInput1_DSTATE)
  {
    sup01_car0_DW.UnitDelay_DSTATE = sup01_car0_P.Constant_Value_m;
  } else {
    sup01_car0_DW.UnitDelay_DSTATE += sup01_car0_P.Bias_Bias_d;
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

  sup01_car0_DW.DelayInput1_DSTATE = sup01_car0_DW.DelayInput1_DSTATE_b;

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

  if (sup01_car0_B.In1_o.cpseq.cpseq[3].seqctr !=
      sup01_car0_DW.DelayInput1_DSTATE) {
    sup01_car0_DW.UnitDelay_DSTATE_b = sup01_car0_P.Constant_Value_n;
  } else {
    sup01_car0_DW.UnitDelay_DSTATE_b += sup01_car0_P.Bias_Bias;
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

  sup01_car0_DW.DelayInput1_DSTATE = static_cast<real_T>
    (sup01_car0_B.rtb_cpseq_idx_0.seqctr);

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

  sup01_car0_B.BusAssignment_p = sup01_car0_P.Constant_Value_o;
  sup01_car0_B.BusAssignment_p.seqctr = sup01_car0_DW.DelayInput1_DSTATE;
  sup01_car0_B.BusAssignment_p.time.sec = sup01_car0_B.rtb_cpseq_idx_0.time.sec;
  sup01_car0_B.BusAssignment_p.time.nanosec = static_cast<uint32_T>
    (sup01_car0_B.rtb_cpseq_idx_0.time.nsec);

  // DataTypeConversion: '<S13>/Data Type Conversion1' incorporates:
  //   BusCreator generated from: '<S3>/MATLAB Function'
  //   Concatenate: '<S24>/Vector Concatenate'
  //   UnitDelay: '<S35>/Delay Input1'
  //
  //  Block description for '<S35>/Delay Input1':
  //
  //   Store in Global RAM

  sup01_car0_DW.DelayInput1_DSTATE = static_cast<real_T>
    (sup01_car0_B.rtb_cpseq_idx_1.seqctr);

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

  sup01_car0_B.BusAssignment_l = sup01_car0_P.Constant_Value_kv;
  sup01_car0_B.BusAssignment_l.seqctr = sup01_car0_DW.DelayInput1_DSTATE;
  sup01_car0_B.BusAssignment_l.time.sec = sup01_car0_B.rtb_cpseq_idx_1.time.sec;
  sup01_car0_B.BusAssignment_l.time.nanosec = static_cast<uint32_T>
    (sup01_car0_B.rtb_cpseq_idx_1.time.nsec);

  // DataTypeConversion: '<S14>/Data Type Conversion1' incorporates:
  //   BusCreator generated from: '<S3>/MATLAB Function'
  //   Concatenate: '<S24>/Vector Concatenate'
  //   UnitDelay: '<S35>/Delay Input1'
  //
  //  Block description for '<S35>/Delay Input1':
  //
  //   Store in Global RAM

  sup01_car0_DW.DelayInput1_DSTATE = static_cast<real_T>
    (sup01_car0_B.rtb_cpseq_idx_2.seqctr);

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

  sup01_car0_B.BusAssignment_j = sup01_car0_P.Constant_Value_p;
  sup01_car0_B.BusAssignment_j.seqctr = sup01_car0_DW.DelayInput1_DSTATE;
  sup01_car0_B.BusAssignment_j.time.sec = sup01_car0_B.rtb_cpseq_idx_2.time.sec;
  sup01_car0_B.BusAssignment_j.time.nanosec = static_cast<uint32_T>
    (sup01_car0_B.rtb_cpseq_idx_2.time.nsec);

  // DataTypeConversion: '<S15>/Data Type Conversion1' incorporates:
  //   BusCreator generated from: '<S3>/MATLAB Function'
  //   Concatenate: '<S24>/Vector Concatenate'
  //   UnitDelay: '<S35>/Delay Input1'
  //
  //  Block description for '<S35>/Delay Input1':
  //
  //   Store in Global RAM

  sup01_car0_DW.DelayInput1_DSTATE = static_cast<real_T>
    (sup01_car0_B.rtb_cpseq_idx_3.seqctr);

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

  sup01_car0_B.BusAssignment_n = sup01_car0_P.Constant_Value_e;
  sup01_car0_B.BusAssignment_n.seqctr = sup01_car0_DW.DelayInput1_DSTATE;
  sup01_car0_B.BusAssignment_n.time.sec = sup01_car0_B.rtb_cpseq_idx_3.time.sec;
  sup01_car0_B.BusAssignment_n.time.nanosec = static_cast<uint32_T>
    (sup01_car0_B.rtb_cpseq_idx_3.time.nsec);

  // DataTypeConversion: '<S16>/Data Type Conversion1' incorporates:
  //   BusCreator generated from: '<S3>/MATLAB Function'
  //   Concatenate: '<S24>/Vector Concatenate'
  //   UnitDelay: '<S35>/Delay Input1'
  //
  //  Block description for '<S35>/Delay Input1':
  //
  //   Store in Global RAM

  sup01_car0_DW.DelayInput1_DSTATE = static_cast<real_T>(rtb_cpseq_idx_4.seqctr);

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

  sup01_car0_B.BusAssignment_o = sup01_car0_P.Constant_Value_pn;
  sup01_car0_B.BusAssignment_o.seqctr = sup01_car0_DW.DelayInput1_DSTATE;
  sup01_car0_B.BusAssignment_o.time.sec = rtb_cpseq_idx_4.time.sec;
  sup01_car0_B.BusAssignment_o.time.nanosec = static_cast<uint32_T>
    (rtb_cpseq_idx_4.time.nsec);

  // DataTypeConversion: '<S17>/Data Type Conversion1' incorporates:
  //   BusCreator generated from: '<S3>/MATLAB Function'
  //   Concatenate: '<S24>/Vector Concatenate'
  //   UnitDelay: '<S35>/Delay Input1'
  //
  //  Block description for '<S35>/Delay Input1':
  //
  //   Store in Global RAM

  sup01_car0_DW.DelayInput1_DSTATE = static_cast<real_T>(rtb_cpseq_idx_5.seqctr);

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

  sup01_car0_B.BusAssignment_h = sup01_car0_P.Constant_Value_pv;
  sup01_car0_B.BusAssignment_h.seqctr = sup01_car0_DW.DelayInput1_DSTATE;
  sup01_car0_B.BusAssignment_h.time.sec = rtb_cpseq_idx_5.time.sec;
  sup01_car0_B.BusAssignment_h.time.nanosec = static_cast<uint32_T>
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

  sup01_car0_B.BusAssignment2 = sup01_car0_P.Constant_Value_h;
  sup01_car0_B.BusAssignment2.cpseq[0] = sup01_car0_B.BusAssignment_p;
  sup01_car0_B.BusAssignment2.cpseq[1] = sup01_car0_B.BusAssignment_l;
  sup01_car0_B.BusAssignment2.cpseq[2] = sup01_car0_B.BusAssignment_j;
  sup01_car0_B.BusAssignment2.cpseq[3] = sup01_car0_B.BusAssignment_n;
  sup01_car0_B.BusAssignment2.cpseq[4] = sup01_car0_B.BusAssignment_o;
  sup01_car0_B.BusAssignment2.cpseq[5] = sup01_car0_B.BusAssignment_h;
  sup01_car0_B.BusAssignment2.cpseq_SL_Info.CurrentLength = sup01_car0_B.Width;
  sup01_car0_B.BusAssignment2.cur_cpid = sup01_car0_P.Constant1_Value;
  sup01_car0_B.BusAssignment2.health = ((sup01_car0_DW.UnitDelay_DSTATE <=
    sup01_car0_P.CompareToConstant_const) && (sup01_car0_DW.UnitDelay_DSTATE_b <=
    sup01_car0_P.CompareToConstant_const_d));

  // BusAssignment: '<S7>/Bus Assignment' incorporates:
  //   Constant: '<S7>/carid'
  //   Constant: '<S8>/Constant'
  //   MATLAB Function: '<S3>/MATLAB Function'

  sup01_car0_B.BusAssignment = sup01_car0_P.Constant_Value_k;
  sup01_car0_B.BusAssignment.carid = sup01_car0_P.carid_Value;
  sup01_car0_B.BusAssignment.cmd = sup01_car0_B.In1_o.cmd;
  sup01_car0_B.BusAssignment.pedals = sup01_car0_B.In1_o.pedals;
  sup01_car0_B.BusAssignment.steering = sup01_car0_B.In1_o.steering;
  sup01_car0_B.BusAssignment.cpseq = sup01_car0_B.BusAssignment2;

  // MATLABSystem: '<S9>/SinkBlock'
  Pub_sup01_car0_2024.publish(&sup01_car0_B.BusAssignment);

  // Update for UnitDelay: '<S35>/Delay Input1'
  //
  //  Block description for '<S35>/Delay Input1':
  //
  //   Store in Global RAM

  sup01_car0_DW.DelayInput1_DSTATE = sup01_car0_B.In1.cpseq.cpseq[0].seqctr;

  // Update for UnitDelay: '<S25>/Delay Input1'
  //
  //  Block description for '<S25>/Delay Input1':
  //
  //   Store in Global RAM

  sup01_car0_DW.DelayInput1_DSTATE_b = sup01_car0_B.In1_o.cpseq.cpseq[3].seqctr;

  // End of Outputs for SubSystem: '<Root>/Self Supervision'

  // Outport: '<Root>/default' incorporates:
  //   Constant: '<S1>/Constant'

  sup01_car0_Y.default_l = sup01_car0_P.Constant_Value_c;
}

// Model initialize function
void sup01_car0::initialize()
{
  // SystemInitialize for Atomic SubSystem: '<Root>/Self Supervision'
  // Start for Width: '<S10>/Width'
  sup01_car0_B.Width = 6U;

  // InitializeConditions for UnitDelay: '<S35>/Delay Input1'
  //
  //  Block description for '<S35>/Delay Input1':
  //
  //   Store in Global RAM

  sup01_car0_DW.DelayInput1_DSTATE = sup01_car0_P.DetectChange_vinit;

  // InitializeConditions for UnitDelay: '<S6>/Unit Delay'
  sup01_car0_DW.UnitDelay_DSTATE = sup01_car0_P.UnitDelay_InitialCondition;

  // InitializeConditions for UnitDelay: '<S25>/Delay Input1'
  //
  //  Block description for '<S25>/Delay Input1':
  //
  //   Store in Global RAM

  sup01_car0_DW.DelayInput1_DSTATE_b = sup01_car0_P.DetectChange_vinit_a;

  // InitializeConditions for UnitDelay: '<S5>/Unit Delay'
  sup01_car0_DW.UnitDelay_DSTATE_b = sup01_car0_P.UnitDelay_InitialCondition_n;

  // SystemInitialize for Enabled SubSystem: '<S27>/Enabled Subsystem'
  // SystemInitialize for SignalConversion generated from: '<S34>/In1' incorporates:
  //   Outport: '<S34>/Out1'

  sup01_car0_B.In1_o = sup01_car0_P.Out1_Y0_i;

  // End of SystemInitialize for SubSystem: '<S27>/Enabled Subsystem'

  // SystemInitialize for Enabled SubSystem: '<S37>/Enabled Subsystem'
  // SystemInitialize for SignalConversion generated from: '<S39>/In1' incorporates:
  //   Outport: '<S39>/Out1'

  sup01_car0_B.In1 = sup01_car0_P.Out1_Y0;

  // End of SystemInitialize for SubSystem: '<S37>/Enabled Subsystem'

  // Start for MATLABSystem: '<S27>/SourceBlock'
  sup01_car0_DW.obj_i.isInitialized = 0;
  sup01_car0_DW.obj_i.matlabCodegenIsDeleted = false;
  sup01_car0_SystemCore_setup_d(&sup01_car0_DW.obj_i);

  // Start for MATLABSystem: '<S37>/SourceBlock'
  sup01_car0_DW.obj_a.isInitialized = 0;
  sup01_car0_DW.obj_a.matlabCodegenIsDeleted = false;
  sup01_car0_SystemCore_setup_ds(&sup01_car0_DW.obj_a);

  // Start for MATLABSystem: '<S9>/SinkBlock'
  sup01_car0_DW.obj.isInitialized = 0;
  sup01_car0_DW.obj.matlabCodegenIsDeleted = false;
  sup01_car0_SystemCore_setup(&sup01_car0_DW.obj);

  // End of SystemInitialize for SubSystem: '<Root>/Self Supervision'
}

// Model terminate function
void sup01_car0::terminate()
{
  // Terminate for Atomic SubSystem: '<Root>/Self Supervision'
  // Terminate for MATLABSystem: '<S27>/SourceBlock'
  if (!sup01_car0_DW.obj_i.matlabCodegenIsDeleted) {
    sup01_car0_DW.obj_i.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S27>/SourceBlock'

  // Terminate for MATLABSystem: '<S37>/SourceBlock'
  if (!sup01_car0_DW.obj_a.matlabCodegenIsDeleted) {
    sup01_car0_DW.obj_a.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S37>/SourceBlock'

  // Terminate for MATLABSystem: '<S9>/SinkBlock'
  if (!sup01_car0_DW.obj.matlabCodegenIsDeleted) {
    sup01_car0_DW.obj.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S9>/SinkBlock'
  // End of Terminate for SubSystem: '<Root>/Self Supervision'
}

// Constructor
sup01_car0::sup01_car0() :
  sup01_car0_Y(),
  sup01_car0_B(),
  sup01_car0_DW(),
  sup01_car0_M()
{
  // Currently there is no constructor body generated.
}

// Destructor
// Currently there is no destructor body generated.
sup01_car0::~sup01_car0() = default;

// Real-Time Model get method
RT_MODEL_sup01_car0_T * sup01_car0::getRTM()
{
  return (&sup01_car0_M);
}

//
// File trailer for generated code.
//
// [EOF]
//
