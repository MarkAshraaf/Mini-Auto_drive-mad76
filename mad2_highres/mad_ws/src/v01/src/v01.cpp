//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: v01.cpp
//
// Code generated for Simulink model 'v01'.
//
// Model version                  : 5.2
// Simulink Coder version         : 23.2 (R2023b) 01-Aug-2023
// C/C++ source code generated on : Sun Feb 11 11:00:05 2024
//
// Target selection: ert.tlc
// Embedded hardware selection: Intel->x86-64 (Linux 64)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#include "v01.h"
#include "v01_types.h"
#include "rtwtypes.h"
#include "rmw/qos_profiles.h"
#include <stddef.h>

void v01::v01_SystemCore_setup(ros_slros2_internal_block_Sub_T *obj)
{
  static const char_T b_zeroDelimTopic_0[21]{ "/mad/car0/caroutputs" };

  rmw_qos_profile_t qos_profile;
  char_T b_zeroDelimTopic[21];

  // Start for MATLABSystem: '<S4>/SourceBlock'
  obj->isInitialized = 1;
  qos_profile = rmw_qos_profile_default;

  // Start for MATLABSystem: '<S4>/SourceBlock'
  SET_QOS_VALUES(qos_profile, RMW_QOS_POLICY_HISTORY_KEEP_LAST, (size_t)1.0,
                 RMW_QOS_POLICY_DURABILITY_VOLATILE,
                 RMW_QOS_POLICY_RELIABILITY_RELIABLE);
  for (int32_T i{0}; i < 21; i++) {
    // Start for MATLABSystem: '<S4>/SourceBlock'
    b_zeroDelimTopic[i] = b_zeroDelimTopic_0[i];
  }

  Sub_v01_29.createSubscriber(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

void v01::v01_SystemCore_setup_p(ros_slros2_internal_block_Sub_T *obj)
{
  static const char_T b_zeroDelimTopic_0[21]{ "/mad/car1/caroutputs" };

  rmw_qos_profile_t qos_profile;
  char_T b_zeroDelimTopic[21];

  // Start for MATLABSystem: '<S6>/SourceBlock'
  obj->isInitialized = 1;
  qos_profile = rmw_qos_profile_default;

  // Start for MATLABSystem: '<S6>/SourceBlock'
  SET_QOS_VALUES(qos_profile, RMW_QOS_POLICY_HISTORY_KEEP_LAST, (size_t)1.0,
                 RMW_QOS_POLICY_DURABILITY_VOLATILE,
                 RMW_QOS_POLICY_RELIABILITY_RELIABLE);
  for (int32_T i{0}; i < 21; i++) {
    // Start for MATLABSystem: '<S6>/SourceBlock'
    b_zeroDelimTopic[i] = b_zeroDelimTopic_0[i];
  }

  Sub_v01_86.createSubscriber(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

void v01::v01_SystemCore_setup_pi(ros_slros2_internal_block_Pub_T *obj)
{
  static const char_T b_zeroDelimTopic_0[23]{ "/mad/vision/caroutputs" };

  rmw_qos_profile_t qos_profile;
  char_T b_zeroDelimTopic[23];

  // Start for MATLABSystem: '<S11>/SinkBlock'
  obj->isInitialized = 1;
  qos_profile = rmw_qos_profile_default;

  // Start for MATLABSystem: '<S11>/SinkBlock'
  SET_QOS_VALUES(qos_profile, RMW_QOS_POLICY_HISTORY_KEEP_LAST, (size_t)1.0,
                 RMW_QOS_POLICY_DURABILITY_VOLATILE,
                 RMW_QOS_POLICY_RELIABILITY_RELIABLE);
  for (int32_T i{0}; i < 23; i++) {
    // Start for MATLABSystem: '<S11>/SinkBlock'
    b_zeroDelimTopic[i] = b_zeroDelimTopic_0[i];
  }

  Pub_v01_18.createPublisher(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

// Model step function
void v01::step()
{
  SL_Bus_mbmadmsgs_CarOutputs rtb_BusAssignment1;
  SL_Bus_mbmadmsgs_CarOutputs rtb_BusAssignment2;
  boolean_T b_varargout_1;

  // BusAssignment: '<S3>/Bus Assignment2' incorporates:
  //   Constant: '<S10>/Constant'

  rtb_BusAssignment2 = v01_P.Constant_Value_c;

  // BusAssignment: '<S3>/Bus Assignment' incorporates:
  //   Constant: '<S8>/Constant'

  v01_B.BusAssignment = v01_P.Constant_Value;

  // MATLABSystem: '<S4>/SourceBlock'
  b_varargout_1 = Sub_v01_29.getLatestMessage(&rtb_BusAssignment1);

  // Outputs for Enabled SubSystem: '<S4>/Enabled Subsystem' incorporates:
  //   EnablePort: '<S5>/Enable'

  // Start for MATLABSystem: '<S4>/SourceBlock'
  if (b_varargout_1) {
    // SignalConversion generated from: '<S5>/In1'
    v01_B.In1_n = rtb_BusAssignment1;
  }

  // End of Start for MATLABSystem: '<S4>/SourceBlock'
  // End of Outputs for SubSystem: '<S4>/Enabled Subsystem'

  // MATLABSystem: '<S6>/SourceBlock'
  b_varargout_1 = Sub_v01_86.getLatestMessage(&rtb_BusAssignment1);

  // Outputs for Enabled SubSystem: '<S6>/Enabled Subsystem' incorporates:
  //   EnablePort: '<S7>/Enable'

  // Start for MATLABSystem: '<S6>/SourceBlock'
  if (b_varargout_1) {
    // SignalConversion generated from: '<S7>/In1'
    v01_B.In1 = rtb_BusAssignment1;
  }

  // End of Start for MATLABSystem: '<S6>/SourceBlock'
  // End of Outputs for SubSystem: '<S6>/Enabled Subsystem'

  // BusAssignment: '<S3>/Bus Assignment' incorporates:
  //   BusAssignment: '<S3>/Bus Assignment1'
  //   Constant: '<S9>/Constant'

  v01_B.BusAssignment.list[0] = v01_P.Constant_Value_e;

  // BusAssignment: '<S3>/Bus Assignment1' incorporates:
  //   BusAssignment: '<S3>/Bus Assignment'
  //   Concatenate: '<Root>/Vector Concatenate'
  //   Constant: '<S3>/Constant'

  v01_B.BusAssignment.list[0].carid = v01_P.Constant_Value_pf;
  v01_B.BusAssignment.list[0].psi = v01_B.In1_n.psi;

  // BusAssignment: '<S3>/Bus Assignment2' incorporates:
  //   Constant: '<S3>/Constant1'

  rtb_BusAssignment2.carid = v01_P.Constant1_Value;

  // BusAssignment: '<S3>/Bus Assignment1' incorporates:
  //   BusAssignment: '<S3>/Bus Assignment'
  //   Concatenate: '<Root>/Vector Concatenate'

  v01_B.BusAssignment.list[0].s[0] = v01_B.In1_n.s[0];

  // BusAssignment: '<S3>/Bus Assignment2' incorporates:
  //   Concatenate: '<Root>/Vector Concatenate'

  rtb_BusAssignment2.s[0] = v01_B.In1.s[0];

  // BusAssignment: '<S3>/Bus Assignment1' incorporates:
  //   BusAssignment: '<S3>/Bus Assignment'
  //   Concatenate: '<Root>/Vector Concatenate'

  v01_B.BusAssignment.list[0].s[1] = v01_B.In1_n.s[1];

  // BusAssignment: '<S3>/Bus Assignment2' incorporates:
  //   Concatenate: '<Root>/Vector Concatenate'

  rtb_BusAssignment2.s[1] = v01_B.In1.s[1];
  rtb_BusAssignment2.psi = v01_B.In1.psi;

  // BusAssignment: '<S3>/Bus Assignment' incorporates:
  //   Concatenate: '<S3>/Vector Concatenate'
  //   Constant: '<S3>/Constant2'

  v01_B.BusAssignment.list[1] = rtb_BusAssignment2;
  v01_B.BusAssignment.list_SL_Info.CurrentLength = v01_P.P_car_cnt;
  v01_B.BusAssignment.list_SL_Info.ReceivedLength = v01_P.P_car_cnt;

  // MATLABSystem: '<S11>/SinkBlock'
  Pub_v01_18.publish(&v01_B.BusAssignment);

  // Outport: '<Root>/default' incorporates:
  //   Constant: '<Root>/Constant'

  v01_Y.default_a = v01_P.Constant_Value_b;
}

// Model initialize function
void v01::initialize()
{
  // SystemInitialize for Enabled SubSystem: '<S4>/Enabled Subsystem'
  // SystemInitialize for SignalConversion generated from: '<S5>/In1' incorporates:
  //   Outport: '<S5>/Out1'

  v01_B.In1_n = v01_P.Out1_Y0;

  // End of SystemInitialize for SubSystem: '<S4>/Enabled Subsystem'

  // SystemInitialize for Enabled SubSystem: '<S6>/Enabled Subsystem'
  // SystemInitialize for SignalConversion generated from: '<S7>/In1' incorporates:
  //   Outport: '<S7>/Out1'

  v01_B.In1 = v01_P.Out1_Y0_c;

  // End of SystemInitialize for SubSystem: '<S6>/Enabled Subsystem'

  // Start for MATLABSystem: '<S4>/SourceBlock'
  v01_SystemCore_setup(&v01_DW.obj_c);

  // Start for MATLABSystem: '<S6>/SourceBlock'
  v01_SystemCore_setup_p(&v01_DW.obj);

  // Start for MATLABSystem: '<S11>/SinkBlock'
  v01_SystemCore_setup_pi(&v01_DW.obj_l);
}

// Model terminate function
void v01::terminate()
{
  // Terminate for MATLABSystem: '<S4>/SourceBlock'
  if (!v01_DW.obj_c.matlabCodegenIsDeleted) {
    v01_DW.obj_c.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S4>/SourceBlock'

  // Terminate for MATLABSystem: '<S6>/SourceBlock'
  if (!v01_DW.obj.matlabCodegenIsDeleted) {
    v01_DW.obj.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S6>/SourceBlock'

  // Terminate for MATLABSystem: '<S11>/SinkBlock'
  if (!v01_DW.obj_l.matlabCodegenIsDeleted) {
    v01_DW.obj_l.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S11>/SinkBlock'
}

// Constructor
v01::v01() :
  v01_Y(),
  v01_B(),
  v01_DW(),
  v01_M()
{
  // Currently there is no constructor body generated.
}

// Destructor
// Currently there is no destructor body generated.
v01::~v01() = default;

// Real-Time Model get method
RT_MODEL_v01_T * v01::getRTM()
{
  return (&v01_M);
}

//
// File trailer for generated code.
//
// [EOF]
//
