//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: v01_ft.cpp
//
// Code generated for Simulink model 'v01_ft'.
//
// Model version                  : 4.2
// Simulink Coder version         : 9.9 (R2023a) 19-Nov-2022
// C/C++ source code generated on : Wed Aug  9 11:14:01 2023
//
// Target selection: ert.tlc
// Embedded hardware selection: Intel->x86-64 (Linux 64)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#include "v01_ft.h"
#include "v01_ft_types.h"
#include "rtwtypes.h"
#include "rmw/qos_profiles.h"
#include "rmw/types.h"
#include <stddef.h>

void v01_ft::v01_ft_SystemCore_setup(ros_slros2_internal_block_Sub_T *obj)
{
  static const char_T tmp[20]{ '/', 'm', 'a', 'd', '/', 'c', 'a', 'r', '0', '/',
    'c', 'a', 'r', 'o', 'u', 't', 'p', 'u', 't', 's' };

  rmw_qos_durability_policy_t durability;
  rmw_qos_history_policy_t history;
  rmw_qos_profile_t qos_profile;
  rmw_qos_reliability_policy_t reliability;
  char_T b_zeroDelimTopic[21];
  obj->isInitialized = 1;
  qos_profile = rmw_qos_profile_default;
  history = RMW_QOS_POLICY_HISTORY_KEEP_LAST;
  reliability = RMW_QOS_POLICY_RELIABILITY_RELIABLE;
  durability = RMW_QOS_POLICY_DURABILITY_VOLATILE;
  SET_QOS_VALUES(qos_profile, history, (size_t)1.0, durability, reliability);
  for (int32_T i{0}; i < 20; i++) {
    b_zeroDelimTopic[i] = tmp[i];
  }

  b_zeroDelimTopic[20] = '\x00';
  Sub_v01_ft_29.createSubscriber(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

void v01_ft::v01_ft_SystemCore_setup_n(ros_slros2_internal_block_Sub_T *obj)
{
  static const char_T tmp[20]{ '/', 'm', 'a', 'd', '/', 'c', 'a', 'r', '1', '/',
    'c', 'a', 'r', 'o', 'u', 't', 'p', 'u', 't', 's' };

  rmw_qos_durability_policy_t durability;
  rmw_qos_history_policy_t history;
  rmw_qos_profile_t qos_profile;
  rmw_qos_reliability_policy_t reliability;
  char_T b_zeroDelimTopic[21];
  obj->isInitialized = 1;
  qos_profile = rmw_qos_profile_default;
  history = RMW_QOS_POLICY_HISTORY_KEEP_LAST;
  reliability = RMW_QOS_POLICY_RELIABILITY_RELIABLE;
  durability = RMW_QOS_POLICY_DURABILITY_VOLATILE;
  SET_QOS_VALUES(qos_profile, history, (size_t)1.0, durability, reliability);
  for (int32_T i{0}; i < 20; i++) {
    b_zeroDelimTopic[i] = tmp[i];
  }

  b_zeroDelimTopic[20] = '\x00';
  Sub_v01_ft_86.createSubscriber(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

void v01_ft::v01_ft_SystemCore_setup_n1(ros_slros2_internal_block_Pub_T *obj)
{
  static const char_T tmp[23]{ '/', 'm', 'a', 'd', '/', 'v', 'i', 's', 'i', 'o',
    'n', '0', '/', 'c', 'a', 'r', 'o', 'u', 't', 'p', 'u', 't', 's' };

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
  Pub_v01_ft_18.createPublisher(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

void v01_ft::v01_ft_SystemCore_setup_n1o(ros_slros2_internal_block_Pub_T *obj)
{
  static const char_T tmp[23]{ '/', 'm', 'a', 'd', '/', 'v', 'i', 's', 'i', 'o',
    'n', '1', '/', 'c', 'a', 'r', 'o', 'u', 't', 'p', 'u', 't', 's' };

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
  Pub_v01_ft_107.createPublisher(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

// Model step function
void v01_ft::step()
{
  SL_Bus_mbmadmsgs_CarOutputs rtb_BusAssignment1;
  SL_Bus_mbmadmsgs_CarOutputs rtb_BusAssignment2;
  boolean_T b_varargout_1;

  // MATLABSystem: '<S4>/SourceBlock'
  b_varargout_1 = Sub_v01_ft_29.getLatestMessage(&rtb_BusAssignment1);

  // Outputs for Enabled SubSystem: '<S4>/Enabled Subsystem' incorporates:
  //   EnablePort: '<S5>/Enable'

  if (b_varargout_1) {
    // SignalConversion generated from: '<S5>/In1'
    v01_ft_B.In1_n = rtb_BusAssignment1;
  }

  // End of MATLABSystem: '<S4>/SourceBlock'
  // End of Outputs for SubSystem: '<S4>/Enabled Subsystem'

  // MATLABSystem: '<S6>/SourceBlock'
  b_varargout_1 = Sub_v01_ft_86.getLatestMessage(&rtb_BusAssignment1);

  // Outputs for Enabled SubSystem: '<S6>/Enabled Subsystem' incorporates:
  //   EnablePort: '<S7>/Enable'

  if (b_varargout_1) {
    // SignalConversion generated from: '<S7>/In1'
    v01_ft_B.In1 = rtb_BusAssignment1;
  }

  // End of MATLABSystem: '<S6>/SourceBlock'
  // End of Outputs for SubSystem: '<S6>/Enabled Subsystem'

  // BusAssignment: '<S3>/Bus Assignment1' incorporates:
  //   Concatenate: '<Root>/Vector Concatenate'
  //   Constant: '<S3>/Constant'
  //   Constant: '<S9>/Constant'

  rtb_BusAssignment1 = v01_ft_P.Constant_Value_e;
  rtb_BusAssignment1.carid = v01_ft_P.Constant_Value_pf;
  rtb_BusAssignment1.psi = v01_ft_B.In1_n.psi;

  // BusAssignment: '<S3>/Bus Assignment2' incorporates:
  //   Constant: '<S10>/Constant'
  //   Constant: '<S3>/Constant1'

  rtb_BusAssignment2 = v01_ft_P.Constant_Value_c;
  rtb_BusAssignment2.carid = v01_ft_P.Constant1_Value;

  // BusAssignment: '<S3>/Bus Assignment1' incorporates:
  //   Concatenate: '<Root>/Vector Concatenate'

  rtb_BusAssignment1.s[0] = v01_ft_B.In1_n.s[0];

  // BusAssignment: '<S3>/Bus Assignment2' incorporates:
  //   Concatenate: '<Root>/Vector Concatenate'

  rtb_BusAssignment2.s[0] = v01_ft_B.In1.s[0];

  // BusAssignment: '<S3>/Bus Assignment1' incorporates:
  //   Concatenate: '<Root>/Vector Concatenate'

  rtb_BusAssignment1.s[1] = v01_ft_B.In1_n.s[1];

  // BusAssignment: '<S3>/Bus Assignment2' incorporates:
  //   Concatenate: '<Root>/Vector Concatenate'

  rtb_BusAssignment2.s[1] = v01_ft_B.In1.s[1];
  rtb_BusAssignment2.psi = v01_ft_B.In1.psi;

  // BusAssignment: '<S3>/Bus Assignment' incorporates:
  //   Concatenate: '<S3>/Vector Concatenate'
  //   Constant: '<S3>/Constant2'
  //   Constant: '<S8>/Constant'

  v01_ft_B.BusAssignment = v01_ft_P.Constant_Value;
  v01_ft_B.BusAssignment.list[0] = rtb_BusAssignment1;
  v01_ft_B.BusAssignment.list[1] = rtb_BusAssignment2;
  v01_ft_B.BusAssignment.list_SL_Info.CurrentLength = v01_ft_P.P_car_cnt;
  v01_ft_B.BusAssignment.list_SL_Info.ReceivedLength = v01_ft_P.P_car_cnt;

  // MATLABSystem: '<S11>/SinkBlock' incorporates:
  //   BusAssignment: '<S3>/Bus Assignment'

  Pub_v01_ft_18.publish(&v01_ft_B.BusAssignment);

  // MATLABSystem: '<S12>/SinkBlock' incorporates:
  //   BusAssignment: '<S3>/Bus Assignment'

  Pub_v01_ft_107.publish(&v01_ft_B.BusAssignment);

  // Outport: '<Root>/default' incorporates:
  //   Constant: '<Root>/Constant'

  v01_ft_Y.default_a = v01_ft_P.Constant_Value_b;
}

// Model initialize function
void v01_ft::initialize()
{
  // SystemInitialize for Enabled SubSystem: '<S4>/Enabled Subsystem'
  // SystemInitialize for SignalConversion generated from: '<S5>/In1' incorporates:
  //   Outport: '<S5>/Out1'

  v01_ft_B.In1_n = v01_ft_P.Out1_Y0;

  // End of SystemInitialize for SubSystem: '<S4>/Enabled Subsystem'

  // SystemInitialize for Enabled SubSystem: '<S6>/Enabled Subsystem'
  // SystemInitialize for SignalConversion generated from: '<S7>/In1' incorporates:
  //   Outport: '<S7>/Out1'

  v01_ft_B.In1 = v01_ft_P.Out1_Y0_c;

  // End of SystemInitialize for SubSystem: '<S6>/Enabled Subsystem'

  // Start for MATLABSystem: '<S4>/SourceBlock'
  v01_ft_DW.obj_c.isInitialized = 0;
  v01_ft_DW.obj_c.matlabCodegenIsDeleted = false;
  v01_ft_SystemCore_setup(&v01_ft_DW.obj_c);

  // Start for MATLABSystem: '<S6>/SourceBlock'
  v01_ft_DW.obj.isInitialized = 0;
  v01_ft_DW.obj.matlabCodegenIsDeleted = false;
  v01_ft_SystemCore_setup_n(&v01_ft_DW.obj);

  // Start for MATLABSystem: '<S11>/SinkBlock'
  v01_ft_DW.obj_l.isInitialized = 0;
  v01_ft_DW.obj_l.matlabCodegenIsDeleted = false;
  v01_ft_SystemCore_setup_n1(&v01_ft_DW.obj_l);

  // Start for MATLABSystem: '<S12>/SinkBlock'
  v01_ft_DW.obj_d.isInitialized = 0;
  v01_ft_DW.obj_d.matlabCodegenIsDeleted = false;
  v01_ft_SystemCore_setup_n1o(&v01_ft_DW.obj_d);
}

// Model terminate function
void v01_ft::terminate()
{
  // Terminate for MATLABSystem: '<S4>/SourceBlock'
  if (!v01_ft_DW.obj_c.matlabCodegenIsDeleted) {
    v01_ft_DW.obj_c.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S4>/SourceBlock'

  // Terminate for MATLABSystem: '<S6>/SourceBlock'
  if (!v01_ft_DW.obj.matlabCodegenIsDeleted) {
    v01_ft_DW.obj.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S6>/SourceBlock'

  // Terminate for MATLABSystem: '<S11>/SinkBlock'
  if (!v01_ft_DW.obj_l.matlabCodegenIsDeleted) {
    v01_ft_DW.obj_l.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S11>/SinkBlock'

  // Terminate for MATLABSystem: '<S12>/SinkBlock'
  if (!v01_ft_DW.obj_d.matlabCodegenIsDeleted) {
    v01_ft_DW.obj_d.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S12>/SinkBlock'
}

// Constructor
v01_ft::v01_ft() :
  v01_ft_Y(),
  v01_ft_B(),
  v01_ft_DW(),
  v01_ft_M()
{
  // Currently there is no constructor body generated.
}

// Destructor
// Currently there is no destructor body generated.
v01_ft::~v01_ft() = default;

// Real-Time Model get method
RT_MODEL_v01_ft_T * v01_ft::getRTM()
{
  return (&v01_ft_M);
}

//
// File trailer for generated code.
//
// [EOF]
//
