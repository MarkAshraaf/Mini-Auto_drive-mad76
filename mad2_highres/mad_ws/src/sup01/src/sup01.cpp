//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: sup01.cpp
//
// Code generated for Simulink model 'sup01'.
//
// Model version                  : 3.156
// Simulink Coder version         : 9.8 (R2022b) 13-May-2022
// C/C++ source code generated on : Fri Feb 24 11:24:26 2023
//
// Target selection: ert.tlc
// Embedded hardware selection: ARM Compatible->ARM 64-bit (LP64)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#include "sup01.h"
#include "rtwtypes.h"
#include "sup01_types.h"
#include "CheckpointMsg.h"
#include <cmath>
#include "rmw/qos_profiles.h"
#include "rmw/types.h"
#include <stddef.h>

//
// Output and update for atomic system:
//    '<S25>/MATLAB Function'
//    '<S25>/MATLAB Function1'
//    '<S25>/MATLAB Function2'
//    '<S25>/MATLAB Function3'
//    '<S25>/MATLAB Function4'
//    '<S25>/MATLAB Function5'
//
void sup01::sup01_MATLABFunction(real_T rtu_seqctr, const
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

void sup01::sup01_SystemCore_setup_m(ros_slros2_internal_block_Sub_T *obj)
{
  static const char_T tmp[32]{ '/', 'm', 'a', 'd', '/', 'c', 'a', 'r', '0', '/',
    's', 'u', 'p', '/', 'c', 'h', 'a', 'n', 'n', 'e', 'l', '0', '/', 'c', 'a',
    'r', 'i', 'n', 'p', 'u', 't', 's' };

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
  for (int32_T i{0}; i < 32; i++) {
    sup01_B.b_zeroDelimTopic[i] = tmp[i];
  }

  sup01_B.b_zeroDelimTopic[32] = '\x00';
  Sub_sup01_2063.createSubscriber(&sup01_B.b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

void sup01::sup01_SystemCore_setup(ros_slros2_internal_block_Pub_T *obj)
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
  Pub_sup01_2024.createPublisher(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

// Model step function
void sup01::step()
{
  CHECKPOINTMSG rtb_msg_k0;
  real32_T rtb_BusAssignment_e_pedals;
  real32_T rtb_BusAssignment_e_steering;
  uint8_T rtb_BusAssignment_e_cmd;
  boolean_T rtb_Switch_b;

  // MATLABSystem: '<S28>/SourceBlock'
  rtb_Switch_b = Sub_sup01_2063.getLatestMessage(&sup01_B.BusAssignment);

  // Outputs for Enabled SubSystem: '<S28>/Enabled Subsystem' incorporates:
  //   EnablePort: '<S35>/Enable'

  if (rtb_Switch_b) {
    // SignalConversion generated from: '<S35>/In1'
    sup01_B.In1 = sup01_B.BusAssignment;
  }

  // End of MATLABSystem: '<S28>/SourceBlock'
  // End of Outputs for SubSystem: '<S28>/Enabled Subsystem'

  // MATLAB Function: '<S25>/MATLAB Function'
  sup01_MATLABFunction(sup01_B.In1.cpseq.cpseq[0].seqctr,
                       &sup01_B.In1.cpseq.cpseq[0].time, &sup01_B.msg_dy);

  // MATLAB Function: '<S25>/MATLAB Function1'
  sup01_MATLABFunction(sup01_B.In1.cpseq.cpseq[1].seqctr,
                       &sup01_B.In1.cpseq.cpseq[1].time, &sup01_B.msg_g);

  // MATLAB Function: '<S25>/MATLAB Function2'
  sup01_MATLABFunction(sup01_B.In1.cpseq.cpseq[2].seqctr,
                       &sup01_B.In1.cpseq.cpseq[2].time, &sup01_B.msg_i);

  // MATLAB Function: '<S25>/MATLAB Function3'
  sup01_MATLABFunction(sup01_B.In1.cpseq.cpseq[3].seqctr,
                       &sup01_B.In1.cpseq.cpseq[3].time, &sup01_B.msg_m);

  // MATLAB Function: '<S25>/MATLAB Function4'
  sup01_MATLABFunction(sup01_B.In1.cpseq.cpseq[4].seqctr,
                       &sup01_B.In1.cpseq.cpseq[4].time, &sup01_B.msg_d);

  // MATLAB Function: '<S25>/MATLAB Function5'
  sup01_MATLABFunction(sup01_B.In1.cpseq.cpseq[5].seqctr,
                       &sup01_B.In1.cpseq.cpseq[5].time, &rtb_msg_k0);

  // Switch: '<S7>/Switch' incorporates:
  //   Bias: '<S7>/Bias'
  //   Constant: '<S7>/Constant'
  //   RelationalOperator: '<S26>/FixPt Relational Operator'
  //   UnitDelay: '<S26>/Delay Input1'
  //   UnitDelay: '<S7>/Unit Delay'
  //
  //  Block description for '<S26>/Delay Input1':
  //
  //   Store in Global RAM

  if (sup01_B.In1.cpseq.cpseq[2].seqctr != sup01_DW.DelayInput1_DSTATE) {
    sup01_DW.UnitDelay_DSTATE = sup01_P.Constant_Value_n;
  } else {
    sup01_DW.UnitDelay_DSTATE += sup01_P.Bias_Bias;
  }

  // End of Switch: '<S7>/Switch'

  // Sum: '<S6>/Add' incorporates:
  //   Constant: '<S6>/Constant'
  //   Delay: '<S6>/Delay'

  sup01_DW.Delay_DSTATE += sup01_P.Constant_Value_p;

  // Logic: '<S1>/AND' incorporates:
  //   Constant: '<S38>/Constant'
  //   Constant: '<S39>/Constant'
  //   Delay: '<S6>/Delay'
  //   RelationalOperator: '<S38>/Compare'
  //   RelationalOperator: '<S39>/Compare'
  //   UnitDelay: '<S7>/Unit Delay'

  rtb_Switch_b = ((sup01_DW.UnitDelay_DSTATE <= sup01_P.CompareToConstant_const)
                  && (sup01_DW.Delay_DSTATE <= sup01_P.P_C0.sup01.P_health));

  // Switch: '<S5>/Switch' incorporates:
  //   CombinatorialLogic: '<S37>/Logic'
  //   Constant: '<S36>/Constant'
  //   Constant: '<S5>/Constant'
  //   Memory: '<S37>/Memory'
  //   RelationalOperator: '<S36>/Compare'

  sup01_DW.Memory_PreviousInput = sup01_P.Logic_table[(((static_cast<uint32_T>
    (rtb_Switch_b == sup01_P.CompareToConstant_const_i) << 1) + false) << 1) +
    sup01_DW.Memory_PreviousInput];
  if (sup01_DW.Memory_PreviousInput) {
    rtb_Switch_b = sup01_P.Constant_Value_km;
  }

  // End of Switch: '<S5>/Switch'

  // BusCreator: '<S4>/Bus Creator' incorporates:
  //   BusAssignment: '<S2>/Bus Assignment'
  //   Constant: '<S4>/Constant'
  //   Constant: '<S4>/Constant1'
  //   MATLAB Function: '<S3>/MATLAB Function'

  rtb_BusAssignment_e_cmd = sup01_P.CarInputsCmdHalt;
  rtb_BusAssignment_e_pedals = sup01_P.Constant1_Value_m;
  rtb_BusAssignment_e_steering = sup01_B.In1.steering;

  // Switch: '<S1>/Switch' incorporates:
  //   BusAssignment: '<S2>/Bus Assignment'
  //   MATLAB Function: '<S3>/MATLAB Function'

  if (rtb_Switch_b) {
    rtb_BusAssignment_e_cmd = sup01_B.In1.cmd;
    rtb_BusAssignment_e_pedals = sup01_B.In1.pedals;
    rtb_BusAssignment_e_steering = sup01_B.In1.steering;
  }

  // End of Switch: '<S1>/Switch'

  // DataTypeConversion: '<S13>/Data Type Conversion1' incorporates:
  //   Concatenate: '<S25>/Vector Concatenate'
  //   UnitDelay: '<S26>/Delay Input1'
  //
  //  Block description for '<S26>/Delay Input1':
  //
  //   Store in Global RAM

  sup01_DW.DelayInput1_DSTATE = static_cast<real_T>(sup01_B.msg_dy.seqctr);

  // BusAssignment: '<S13>/Bus Assignment' incorporates:
  //   Concatenate: '<S25>/Vector Concatenate'
  //   Constant: '<S19>/Constant'
  //   DataTypeConversion: '<S13>/Data Type Conversion4'
  //   UnitDelay: '<S26>/Delay Input1'
  //
  //  Block description for '<S26>/Delay Input1':
  //
  //   Store in Global RAM

  sup01_B.BusAssignment_o = sup01_P.Constant_Value_j;
  sup01_B.BusAssignment_o.seqctr = sup01_DW.DelayInput1_DSTATE;
  sup01_B.BusAssignment_o.time.sec = sup01_B.msg_dy.time.sec;
  sup01_B.BusAssignment_o.time.nanosec = static_cast<uint32_T>
    (sup01_B.msg_dy.time.nsec);

  // DataTypeConversion: '<S14>/Data Type Conversion1' incorporates:
  //   Concatenate: '<S25>/Vector Concatenate'
  //   UnitDelay: '<S26>/Delay Input1'
  //
  //  Block description for '<S26>/Delay Input1':
  //
  //   Store in Global RAM

  sup01_DW.DelayInput1_DSTATE = static_cast<real_T>(sup01_B.msg_g.seqctr);

  // BusAssignment: '<S14>/Bus Assignment' incorporates:
  //   Concatenate: '<S25>/Vector Concatenate'
  //   Constant: '<S20>/Constant'
  //   DataTypeConversion: '<S14>/Data Type Conversion4'
  //   UnitDelay: '<S26>/Delay Input1'
  //
  //  Block description for '<S26>/Delay Input1':
  //
  //   Store in Global RAM

  sup01_B.BusAssignment_eb = sup01_P.Constant_Value_o;
  sup01_B.BusAssignment_eb.seqctr = sup01_DW.DelayInput1_DSTATE;
  sup01_B.BusAssignment_eb.time.sec = sup01_B.msg_g.time.sec;
  sup01_B.BusAssignment_eb.time.nanosec = static_cast<uint32_T>
    (sup01_B.msg_g.time.nsec);

  // DataTypeConversion: '<S15>/Data Type Conversion1' incorporates:
  //   Concatenate: '<S25>/Vector Concatenate'
  //   UnitDelay: '<S26>/Delay Input1'
  //
  //  Block description for '<S26>/Delay Input1':
  //
  //   Store in Global RAM

  sup01_DW.DelayInput1_DSTATE = static_cast<real_T>(sup01_B.msg_i.seqctr);

  // BusAssignment: '<S15>/Bus Assignment' incorporates:
  //   Concatenate: '<S25>/Vector Concatenate'
  //   Constant: '<S21>/Constant'
  //   DataTypeConversion: '<S15>/Data Type Conversion4'
  //   UnitDelay: '<S26>/Delay Input1'
  //
  //  Block description for '<S26>/Delay Input1':
  //
  //   Store in Global RAM

  sup01_B.BusAssignment_f = sup01_P.Constant_Value_m;
  sup01_B.BusAssignment_f.seqctr = sup01_DW.DelayInput1_DSTATE;
  sup01_B.BusAssignment_f.time.sec = sup01_B.msg_i.time.sec;
  sup01_B.BusAssignment_f.time.nanosec = static_cast<uint32_T>
    (sup01_B.msg_i.time.nsec);

  // DataTypeConversion: '<S16>/Data Type Conversion1' incorporates:
  //   Concatenate: '<S25>/Vector Concatenate'
  //   UnitDelay: '<S26>/Delay Input1'
  //
  //  Block description for '<S26>/Delay Input1':
  //
  //   Store in Global RAM

  sup01_DW.DelayInput1_DSTATE = static_cast<real_T>(sup01_B.msg_m.seqctr);

  // BusAssignment: '<S16>/Bus Assignment' incorporates:
  //   Concatenate: '<S25>/Vector Concatenate'
  //   Constant: '<S22>/Constant'
  //   DataTypeConversion: '<S16>/Data Type Conversion4'
  //   UnitDelay: '<S26>/Delay Input1'
  //
  //  Block description for '<S26>/Delay Input1':
  //
  //   Store in Global RAM

  sup01_B.BusAssignment_l = sup01_P.Constant_Value_b5;
  sup01_B.BusAssignment_l.seqctr = sup01_DW.DelayInput1_DSTATE;
  sup01_B.BusAssignment_l.time.sec = sup01_B.msg_m.time.sec;
  sup01_B.BusAssignment_l.time.nanosec = static_cast<uint32_T>
    (sup01_B.msg_m.time.nsec);

  // DataTypeConversion: '<S17>/Data Type Conversion1' incorporates:
  //   Concatenate: '<S25>/Vector Concatenate'
  //   UnitDelay: '<S26>/Delay Input1'
  //
  //  Block description for '<S26>/Delay Input1':
  //
  //   Store in Global RAM

  sup01_DW.DelayInput1_DSTATE = static_cast<real_T>(sup01_B.msg_d.seqctr);

  // BusAssignment: '<S17>/Bus Assignment' incorporates:
  //   Concatenate: '<S25>/Vector Concatenate'
  //   Constant: '<S23>/Constant'
  //   DataTypeConversion: '<S17>/Data Type Conversion4'
  //   UnitDelay: '<S26>/Delay Input1'
  //
  //  Block description for '<S26>/Delay Input1':
  //
  //   Store in Global RAM

  sup01_B.BusAssignment_k = sup01_P.Constant_Value_bt;
  sup01_B.BusAssignment_k.seqctr = sup01_DW.DelayInput1_DSTATE;
  sup01_B.BusAssignment_k.time.sec = sup01_B.msg_d.time.sec;
  sup01_B.BusAssignment_k.time.nanosec = static_cast<uint32_T>
    (sup01_B.msg_d.time.nsec);

  // DataTypeConversion: '<S18>/Data Type Conversion1' incorporates:
  //   Concatenate: '<S25>/Vector Concatenate'
  //   UnitDelay: '<S26>/Delay Input1'
  //
  //  Block description for '<S26>/Delay Input1':
  //
  //   Store in Global RAM

  sup01_DW.DelayInput1_DSTATE = static_cast<real_T>(rtb_msg_k0.seqctr);

  // BusAssignment: '<S18>/Bus Assignment' incorporates:
  //   Concatenate: '<S25>/Vector Concatenate'
  //   Constant: '<S24>/Constant'
  //   DataTypeConversion: '<S18>/Data Type Conversion4'
  //   UnitDelay: '<S26>/Delay Input1'
  //
  //  Block description for '<S26>/Delay Input1':
  //
  //   Store in Global RAM

  sup01_B.BusAssignment_j = sup01_P.Constant_Value_l;
  sup01_B.BusAssignment_j.seqctr = sup01_DW.DelayInput1_DSTATE;
  sup01_B.BusAssignment_j.time.sec = rtb_msg_k0.time.sec;
  sup01_B.BusAssignment_j.time.nanosec = static_cast<uint32_T>
    (rtb_msg_k0.time.nsec);

  // BusAssignment: '<S11>/Bus Assignment2' incorporates:
  //   BusAssignment: '<S2>/Bus Assignment'
  //   Concatenate: '<S11>/Vector Concatenate'
  //   Constant: '<S11>/Constant1'
  //   Constant: '<S12>/Constant'

  sup01_B.BusAssignment2 = sup01_P.Constant_Value_b;
  sup01_B.BusAssignment2.cpseq[0] = sup01_B.BusAssignment_o;
  sup01_B.BusAssignment2.cpseq[1] = sup01_B.BusAssignment_eb;
  sup01_B.BusAssignment2.cpseq[2] = sup01_B.BusAssignment_f;
  sup01_B.BusAssignment2.cpseq[3] = sup01_B.BusAssignment_l;
  sup01_B.BusAssignment2.cpseq[4] = sup01_B.BusAssignment_k;
  sup01_B.BusAssignment2.cpseq[5] = sup01_B.BusAssignment_j;
  sup01_B.BusAssignment2.cpseq_SL_Info.CurrentLength = sup01_ConstB.Width;
  sup01_B.BusAssignment2.cur_cpid = sup01_P.Constant1_Value;
  sup01_B.BusAssignment2.health = rtb_Switch_b;

  // BusAssignment: '<S8>/Bus Assignment' incorporates:
  //   BusAssignment: '<S2>/Bus Assignment'
  //   Constant: '<S8>/carid'
  //   Constant: '<S9>/Constant'

  sup01_B.BusAssignment = sup01_P.Constant_Value_k;
  sup01_B.BusAssignment.carid = sup01_P.carid_Value;
  sup01_B.BusAssignment.cmd = rtb_BusAssignment_e_cmd;
  sup01_B.BusAssignment.pedals = rtb_BusAssignment_e_pedals;
  sup01_B.BusAssignment.steering = rtb_BusAssignment_e_steering;
  sup01_B.BusAssignment.cpseq = sup01_B.BusAssignment2;

  // MATLABSystem: '<S10>/SinkBlock'
  Pub_sup01_2024.publish(&sup01_B.BusAssignment);

  // Outport: '<Root>/default' incorporates:
  //   Constant: '<S1>/Constant'

  sup01_Y.default_l = sup01_P.Constant_Value_c;

  // Update for UnitDelay: '<S26>/Delay Input1'
  //
  //  Block description for '<S26>/Delay Input1':
  //
  //   Store in Global RAM

  sup01_DW.DelayInput1_DSTATE = sup01_B.In1.cpseq.cpseq[2].seqctr;
}

// Model initialize function
void sup01::initialize()
{
  // InitializeConditions for UnitDelay: '<S26>/Delay Input1'
  //
  //  Block description for '<S26>/Delay Input1':
  //
  //   Store in Global RAM

  sup01_DW.DelayInput1_DSTATE = sup01_P.DetectChange_vinit;

  // InitializeConditions for UnitDelay: '<S7>/Unit Delay'
  sup01_DW.UnitDelay_DSTATE = sup01_P.UnitDelay_InitialCondition;

  // InitializeConditions for Delay: '<S6>/Delay'
  sup01_DW.Delay_DSTATE = sup01_P.Delay_InitialCondition;

  // InitializeConditions for Switch: '<S5>/Switch' incorporates:
  //   Memory: '<S37>/Memory'

  sup01_DW.Memory_PreviousInput = sup01_P.SRFlipFlop_initial_condition;

  // SystemInitialize for Enabled SubSystem: '<S28>/Enabled Subsystem'
  // SystemInitialize for SignalConversion generated from: '<S35>/In1' incorporates:
  //   Outport: '<S35>/Out1'

  sup01_B.In1 = sup01_P.Out1_Y0;

  // End of SystemInitialize for SubSystem: '<S28>/Enabled Subsystem'

  // Start for MATLABSystem: '<S28>/SourceBlock'
  sup01_DW.obj_i.isInitialized = 0;
  sup01_DW.obj_i.matlabCodegenIsDeleted = false;
  sup01_SystemCore_setup_m(&sup01_DW.obj_i);

  // Start for MATLABSystem: '<S10>/SinkBlock'
  sup01_DW.obj.isInitialized = 0;
  sup01_DW.obj.matlabCodegenIsDeleted = false;
  sup01_SystemCore_setup(&sup01_DW.obj);
}

// Model terminate function
void sup01::terminate()
{
  // Terminate for MATLABSystem: '<S28>/SourceBlock'
  if (!sup01_DW.obj_i.matlabCodegenIsDeleted) {
    sup01_DW.obj_i.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S28>/SourceBlock'

  // Terminate for MATLABSystem: '<S10>/SinkBlock'
  if (!sup01_DW.obj.matlabCodegenIsDeleted) {
    sup01_DW.obj.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S10>/SinkBlock'
}

// Constructor
sup01::sup01() :
  sup01_Y(),
  sup01_B(),
  sup01_DW(),
  sup01_M()
{
  // Currently there is no constructor body generated.
}

// Destructor
sup01::~sup01()
{
  // Currently there is no destructor body generated.
}

// Real-Time Model get method
RT_MODEL_sup01_T * sup01::getRTM()
{
  return (&sup01_M);
}

//
// File trailer for generated code.
//
// [EOF]
//
