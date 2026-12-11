//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: subpub.cpp
//
// Code generated for Simulink model 'subpub'.
//
// Model version                  : 1.30
// Simulink Coder version         : 9.8 (R2022b) 13-May-2022
// C/C++ source code generated on : Wed Nov 16 10:33:27 2022
//
// Target selection: ert.tlc
// Embedded hardware selection: Intel->x86-64 (Linux 64)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#include "subpub.h"
#include "subpub_types.h"
#include "rtwtypes.h"
#include "subpub_private.h"
#include <math.h>

extern "C"
{

#include "rt_nonfinite.h"

}

#include "rmw/qos_profiles.h"
#include "rmw/types.h"
#include <stddef.h>

real_T rt_roundd_snf(real_T u)
{
  real_T y;
  if (fabs(u) < 4.503599627370496E+15) {
    if (u >= 0.5) {
      y = floor(u + 0.5);
    } else if (u > -0.5) {
      y = u * 0.0;
    } else {
      y = ceil(u - 0.5);
    }
  } else {
    y = u;
  }

  return y;
}

void subpub::subpub_SystemCore_setup_f0(ros_slros2_internal_block_Sub_T *obj)
{
  rmw_qos_durability_policy_t durability;
  rmw_qos_history_policy_t history;
  rmw_qos_profile_t qos_profile;
  rmw_qos_reliability_policy_t reliability;
  char_T b_zeroDelimTopic[9];
  static const char_T tmp[8] = { '/', 't', 'e', 's', 't', '/', 'i', 'n' };

  obj->isInitialized = 1;
  qos_profile = rmw_qos_profile_default;
  history = RMW_QOS_POLICY_HISTORY_KEEP_LAST;
  reliability = RMW_QOS_POLICY_RELIABILITY_RELIABLE;
  durability = RMW_QOS_POLICY_DURABILITY_VOLATILE;
  SET_QOS_VALUES(qos_profile, history, (size_t)1.0, durability, reliability);
  for (int32_T i = 0; i < 8; i++) {
    b_zeroDelimTopic[i] = tmp[i];
  }

  b_zeroDelimTopic[8] = '\x00';
  Sub_subpub_2.createSubscriber(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

void subpub::subpub_SystemCore_setup(ros_slros2_internal_block_Pub_T *obj)
{
  rmw_qos_durability_policy_t durability;
  rmw_qos_history_policy_t history;
  rmw_qos_profile_t qos_profile;
  rmw_qos_reliability_policy_t reliability;
  char_T b_zeroDelimTopic[10];
  static const char_T tmp[9] = { '/', 't', 'e', 's', 't', '/', 'o', 'u', 't' };

  obj->isInitialized = 1;
  qos_profile = rmw_qos_profile_default;
  history = RMW_QOS_POLICY_HISTORY_KEEP_LAST;
  reliability = RMW_QOS_POLICY_RELIABILITY_RELIABLE;
  durability = RMW_QOS_POLICY_DURABILITY_VOLATILE;
  SET_QOS_VALUES(qos_profile, history, (size_t)1.0, durability, reliability);
  for (int32_T i = 0; i < 9; i++) {
    b_zeroDelimTopic[i] = tmp[i];
  }

  b_zeroDelimTopic[9] = '\x00';
  Pub_subpub_3.createPublisher(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

void subpub::subpub_SystemCore_setup_f(ros_slros2_internal_block_Pub_T *obj)
{
  rmw_qos_durability_policy_t durability;
  rmw_qos_history_policy_t history;
  rmw_qos_profile_t qos_profile;
  rmw_qos_reliability_policy_t reliability;
  char_T b_zeroDelimTopic[12];
  static const char_T tmp[11] = { '/', 't', 'e', 's', 't', '/', 'i', 's', 'n',
    'e', 'w' };

  obj->isInitialized = 1;
  qos_profile = rmw_qos_profile_default;
  history = RMW_QOS_POLICY_HISTORY_KEEP_LAST;
  reliability = RMW_QOS_POLICY_RELIABILITY_RELIABLE;
  durability = RMW_QOS_POLICY_DURABILITY_VOLATILE;
  SET_QOS_VALUES(qos_profile, history, (size_t)1.0, durability, reliability);
  for (int32_T i = 0; i < 11; i++) {
    b_zeroDelimTopic[i] = tmp[i];
  }

  b_zeroDelimTopic[11] = '\x00';
  Pub_subpub_8.createPublisher(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

// Model step function
void subpub::step()
{
  SL_Bus_std_msgs_Bool rtb_BusAssignment;
  SL_Bus_std_msgs_Float32 b_varargout_2;
  real_T tmp;
  boolean_T b_varargout_1;

  // Bias: '<S5>/Bias' incorporates:
  //   UnitDelay: '<S5>/Unit Delay'

  subpub_DW.UnitDelay_DSTATE += subpub_P.Bias_Bias;

  // MATLAB Function: '<S7>/MATLAB Function' incorporates:
  //   Constant: '<S7>/default'
  //   UnitDelay: '<S5>/Unit Delay'

  tmp = rt_roundd_snf(subpub_DW.UnitDelay_DSTATE);
  if (tmp < 4.294967296E+9) {
    if (tmp >= 0.0) {
      subpub_B.uint32Array[0] = static_cast<uint32_T>(tmp);
    } else {
      subpub_B.uint32Array[0] = 0U;
    }
  } else {
    subpub_B.uint32Array[0] = MAX_uint32_T;
  }

  subpub_B.uint32Array[1] = subpub_P.default_Value;
  subpub_B.uint32Array[2] = subpub_P.default_Value;
  subpub_B.uint32Array[3] = subpub_P.default_Value;
  subpub_B.uint32Array[4] = subpub_P.default_Value;
  subpub_B.uint32Array[5] = subpub_P.default_Value;
  subpub_B.uint32Array[6] = subpub_P.default_Value;
  subpub_B.uint32Array[7] = subpub_P.default_Value;

  // End of MATLAB Function: '<S7>/MATLAB Function'

  // DataTypeConversion: '<S5>/Data Type Conversion' incorporates:
  //   UnitDelay: '<S5>/Unit Delay'

  tmp = floor(subpub_DW.UnitDelay_DSTATE);
  if (rtIsNaN(tmp) || rtIsInf(tmp)) {
    tmp = 0.0;
  } else {
    tmp = fmod(tmp, 1.8446744073709552E+19);
  }

  // DataTypeConversion: '<S5>/Data Type Conversion'
  subpub_B.DataTypeConversion = tmp < 0.0 ? static_cast<uint64_T>(-static_cast<
    int64_T>(static_cast<uint64_T>(-tmp))) : static_cast<uint64_T>(tmp);

  // DataTypeConversion: '<S5>/Data Type Conversion1' incorporates:
  //   Constant: '<Root>/Constant'

  tmp = floor(subpub_P.Constant_Value_i);
  if (rtIsNaN(tmp) || rtIsInf(tmp)) {
    tmp = 0.0;
  } else {
    tmp = fmod(tmp, 1.8446744073709552E+19);
  }

  // DataTypeConversion: '<S5>/Data Type Conversion1'
  subpub_B.DataTypeConversion1 = tmp < 0.0 ? static_cast<uint64_T>(-static_cast<
    int64_T>(static_cast<uint64_T>(-tmp))) : static_cast<uint64_T>(tmp);

  // S-Function (mbrt_gettime_ext): '<S5>/S-Function'
  // S-Function Block: <S5>/S-Function
  {
    uint64_T seqctr = subpub_B.DataTypeConversion;
    uint64_T cpId = subpub_B.DataTypeConversion1;
    uint32_T uint32ArrayElem0 = subpub_B.uint32Array[0];
    uint32_T uint32ArrayElem1 = subpub_B.uint32Array[1];
    uint32_T uint32ArrayElem2 = subpub_B.uint32Array[2];
    uint32_T uint32ArrayElem3 = subpub_B.uint32Array[3];
    uint32_T uint32ArrayElem4 = subpub_B.uint32Array[4];
    uint32_T uint32ArrayElem5 = subpub_B.uint32Array[5];
    uint32_T uint32ArrayElem6 = subpub_B.uint32Array[6];
    uint32_T uint32ArrayElem7 = subpub_B.uint32Array[7];
    uint32_T uint32Array [UINT32_ARRAY_LEN] = { uint32ArrayElem0,
      uint32ArrayElem1, uint32ArrayElem2, uint32ArrayElem3, uint32ArrayElem4,
      uint32ArrayElem5, uint32ArrayElem6, uint32ArrayElem7 };

    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    subpub_B.SFunction[0] = (int32_T)ts.tv_sec;
    subpub_B.SFunction[1] = (int32_T)ts.tv_nsec;
    tracepoint(mbsafe, cp, seqctr, cpId, uint32Array);
  }

  // MATLABSystem: '<S4>/SourceBlock'
  b_varargout_1 = Sub_subpub_2.getLatestMessage(&b_varargout_2);

  // Outputs for Enabled SubSystem: '<S4>/Enabled Subsystem' incorporates:
  //   EnablePort: '<S6>/Enable'

  if (b_varargout_1) {
    // SignalConversion generated from: '<S6>/In1'
    subpub_B.In1 = b_varargout_2;
  }

  // End of Outputs for SubSystem: '<S4>/Enabled Subsystem'

  // MATLABSystem: '<S2>/SinkBlock'
  Pub_subpub_3.publish(&subpub_B.In1);

  // BusAssignment: '<Root>/Bus Assignment' incorporates:
  //   MATLABSystem: '<S4>/SourceBlock'

  rtb_BusAssignment.data = b_varargout_1;

  // MATLABSystem: '<S3>/SinkBlock'
  Pub_subpub_8.publish(&rtb_BusAssignment);
}

// Model initialize function
void subpub::initialize()
{
  // Registration code

  // initialize non-finites
  rt_InitInfAndNaN(sizeof(real_T));

  // InitializeConditions for UnitDelay: '<S5>/Unit Delay'
  subpub_DW.UnitDelay_DSTATE = subpub_P.UnitDelay_InitialCondition;

  // SystemInitialize for Enabled SubSystem: '<S4>/Enabled Subsystem'
  // SystemInitialize for SignalConversion generated from: '<S6>/In1' incorporates:
  //   Outport: '<S6>/Out1'

  subpub_B.In1 = subpub_P.Out1_Y0;

  // End of SystemInitialize for SubSystem: '<S4>/Enabled Subsystem'

  // Start for MATLABSystem: '<S4>/SourceBlock'
  subpub_DW.obj_g.isInitialized = 0;
  subpub_DW.obj_g.matlabCodegenIsDeleted = false;
  subpub_SystemCore_setup_f0(&subpub_DW.obj_g);

  // Start for MATLABSystem: '<S2>/SinkBlock'
  subpub_DW.obj_h.isInitialized = 0;
  subpub_DW.obj_h.matlabCodegenIsDeleted = false;
  subpub_SystemCore_setup(&subpub_DW.obj_h);

  // Start for MATLABSystem: '<S3>/SinkBlock'
  subpub_DW.obj.isInitialized = 0;
  subpub_DW.obj.matlabCodegenIsDeleted = false;
  subpub_SystemCore_setup_f(&subpub_DW.obj);
}

// Model terminate function
void subpub::terminate()
{
  // Terminate for MATLABSystem: '<S4>/SourceBlock'
  if (!subpub_DW.obj_g.matlabCodegenIsDeleted) {
    subpub_DW.obj_g.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S4>/SourceBlock'

  // Terminate for MATLABSystem: '<S2>/SinkBlock'
  if (!subpub_DW.obj_h.matlabCodegenIsDeleted) {
    subpub_DW.obj_h.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S2>/SinkBlock'

  // Terminate for MATLABSystem: '<S3>/SinkBlock'
  if (!subpub_DW.obj.matlabCodegenIsDeleted) {
    subpub_DW.obj.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S3>/SinkBlock'
}

// Constructor
subpub::subpub() :
  subpub_B(),
  subpub_DW(),
  subpub_M()
{
  // Currently there is no constructor body generated.
}

// Destructor
subpub::~subpub()
{
  // Currently there is no destructor body generated.
}

// Real-Time Model get method
RT_MODEL_subpub_T * subpub::getRTM()
{
  return (&subpub_M);
}

//
// File trailer for generated code.
//
// [EOF]
//
