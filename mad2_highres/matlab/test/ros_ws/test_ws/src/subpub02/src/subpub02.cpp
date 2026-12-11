//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: subpub02.cpp
//
// Code generated for Simulink model 'subpub02'.
//
// Model version                  : 1.42
// Simulink Coder version         : 9.8 (R2022b) 13-May-2022
// C/C++ source code generated on : Thu Nov 17 09:14:06 2022
//
// Target selection: ert.tlc
// Embedded hardware selection: Intel->x86-64 (Linux 64)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#include "subpub02.h"
#include "subpub02_types.h"
#include "rtwtypes.h"
#include "subpub02_private.h"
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

void subpub02::subpub02_SystemCore_setup_l(ros_slros2_internal_block_Sub_T *obj)
{
  rmw_qos_durability_policy_t durability;
  rmw_qos_history_policy_t history;
  rmw_qos_profile_t qos_profile;
  rmw_qos_reliability_policy_t reliability;
  char_T b_zeroDelimTopic[18];
  static const char_T tmp[17] = { '/', 't', 'e', 's', 't', '/', 'c', 'h', 'e',
    'c', 'k', 'p', 'o', 'i', 'n', 't', '1' };

  obj->isInitialized = 1;
  qos_profile = rmw_qos_profile_default;
  history = RMW_QOS_POLICY_HISTORY_KEEP_LAST;
  reliability = RMW_QOS_POLICY_RELIABILITY_RELIABLE;
  durability = RMW_QOS_POLICY_DURABILITY_VOLATILE;
  SET_QOS_VALUES(qos_profile, history, (size_t)1.0, durability, reliability);
  for (int32_T i = 0; i < 17; i++) {
    b_zeroDelimTopic[i] = tmp[i];
  }

  b_zeroDelimTopic[17] = '\x00';
  Sub_subpub02_2.createSubscriber(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

void subpub02::subpub02_SystemCore_setup(ros_slros2_internal_block_Pub_T *obj)
{
  rmw_qos_durability_policy_t durability;
  rmw_qos_history_policy_t history;
  rmw_qos_profile_t qos_profile;
  rmw_qos_reliability_policy_t reliability;
  char_T b_zeroDelimTopic[18];
  static const char_T tmp[17] = { '/', 't', 'e', 's', 't', '/', 'c', 'h', 'e',
    'c', 'k', 'p', 'o', 'i', 'n', 't', '2' };

  obj->isInitialized = 1;
  qos_profile = rmw_qos_profile_default;
  history = RMW_QOS_POLICY_HISTORY_KEEP_LAST;
  reliability = RMW_QOS_POLICY_RELIABILITY_RELIABLE;
  durability = RMW_QOS_POLICY_DURABILITY_VOLATILE;
  SET_QOS_VALUES(qos_profile, history, (size_t)1.0, durability, reliability);
  for (int32_T i = 0; i < 17; i++) {
    b_zeroDelimTopic[i] = tmp[i];
  }

  b_zeroDelimTopic[17] = '\x00';
  Pub_subpub02_8.createPublisher(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

// Model step function
void subpub02::step()
{
  real_T tmp;
  boolean_T b_varargout_1;

  // MATLABSystem: '<S3>/SourceBlock'
  b_varargout_1 = Sub_subpub02_2.getLatestMessage(&subpub02_B.BusAssignment);

  // Outputs for Enabled SubSystem: '<S3>/Enabled Subsystem' incorporates:
  //   EnablePort: '<S5>/Enable'

  if (b_varargout_1) {
    // SignalConversion generated from: '<S5>/In1'
    subpub02_B.In1 = subpub02_B.BusAssignment;
  }

  // End of MATLABSystem: '<S3>/SourceBlock'
  // End of Outputs for SubSystem: '<S3>/Enabled Subsystem'

  // MATLAB Function: '<S6>/MATLAB Function' incorporates:
  //   Constant: '<S6>/default'

  tmp = rt_roundd_snf(subpub02_B.In1.seqctr);
  if (tmp < 4.294967296E+9) {
    if (tmp >= 0.0) {
      subpub02_B.uint32Array[0] = static_cast<uint32_T>(tmp);
    } else {
      subpub02_B.uint32Array[0] = 0U;
    }
  } else {
    subpub02_B.uint32Array[0] = MAX_uint32_T;
  }

  subpub02_B.uint32Array[1] = subpub02_P.default_Value;
  subpub02_B.uint32Array[2] = subpub02_P.default_Value;
  subpub02_B.uint32Array[3] = subpub02_P.default_Value;
  subpub02_B.uint32Array[4] = subpub02_P.default_Value;
  subpub02_B.uint32Array[5] = subpub02_P.default_Value;
  subpub02_B.uint32Array[6] = subpub02_P.default_Value;
  subpub02_B.uint32Array[7] = subpub02_P.default_Value;

  // End of MATLAB Function: '<S6>/MATLAB Function'

  // DataTypeConversion: '<S4>/Data Type Conversion'
  tmp = floor(subpub02_B.In1.seqctr);
  if (rtIsNaN(tmp) || rtIsInf(tmp)) {
    tmp = 0.0;
  } else {
    tmp = fmod(tmp, 1.8446744073709552E+19);
  }

  // DataTypeConversion: '<S4>/Data Type Conversion'
  subpub02_B.seqctr = tmp < 0.0 ? static_cast<uint64_T>(-static_cast<int64_T>(
    static_cast<uint64_T>(-tmp))) : static_cast<uint64_T>(tmp);

  // DataTypeConversion: '<S4>/Data Type Conversion1' incorporates:
  //   Constant: '<S4>/Constant'

  tmp = floor(subpub02_P.mbrt_gettime_ext_P_cp_id);
  if (rtIsNaN(tmp) || rtIsInf(tmp)) {
    tmp = 0.0;
  } else {
    tmp = fmod(tmp, 1.8446744073709552E+19);
  }

  // DataTypeConversion: '<S4>/Data Type Conversion1'
  subpub02_B.cpId = tmp < 0.0 ? static_cast<uint64_T>(-static_cast<int64_T>(
    static_cast<uint64_T>(-tmp))) : static_cast<uint64_T>(tmp);

  // S-Function (mbrt_gettime_ext): '<S4>/mbrt_gettime_ext'
  // S-Function Block: <S4>/mbrt_gettime_ext
  {
    uint64_T seqctr = subpub02_B.seqctr;
    uint64_T cpId = subpub02_B.cpId;
    uint32_T uint32ArrayElem0 = subpub02_B.uint32Array[0];
    uint32_T uint32ArrayElem1 = subpub02_B.uint32Array[1];
    uint32_T uint32ArrayElem2 = subpub02_B.uint32Array[2];
    uint32_T uint32ArrayElem3 = subpub02_B.uint32Array[3];
    uint32_T uint32ArrayElem4 = subpub02_B.uint32Array[4];
    uint32_T uint32ArrayElem5 = subpub02_B.uint32Array[5];
    uint32_T uint32ArrayElem6 = subpub02_B.uint32Array[6];
    uint32_T uint32ArrayElem7 = subpub02_B.uint32Array[7];
    uint32_T uint32Array [UINT32_ARRAY_LEN] = { uint32ArrayElem0,
      uint32ArrayElem1, uint32ArrayElem2, uint32ArrayElem3, uint32ArrayElem4,
      uint32ArrayElem5, uint32ArrayElem6, uint32ArrayElem7 };

    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    subpub02_B.mbrt_gettime_ext[0] = (int32_T)ts.tv_sec;
    subpub02_B.mbrt_gettime_ext[1] = (int32_T)ts.tv_nsec;
    tracepoint(mbsafe, cp, seqctr, cpId, uint32Array);
  }

  // BusAssignment: '<Root>/Bus Assignment' incorporates:
  //   Constant: '<S1>/Constant'
  //   DataTypeConversion: '<Root>/Data Type Conversion'
  //   DataTypeConversion: '<Root>/Data Type Conversion1'
  //   DataTypeConversion: '<S4>/Data Type Conversion'

  subpub02_B.BusAssignment = subpub02_P.Constant_Value_l;
  subpub02_B.BusAssignment.seqctr = static_cast<real_T>(subpub02_B.seqctr);
  subpub02_B.BusAssignment.time.sec = subpub02_B.mbrt_gettime_ext[0];
  subpub02_B.BusAssignment.time.nanosec = static_cast<uint32_T>
    (subpub02_B.mbrt_gettime_ext[1]);

  // MATLABSystem: '<S2>/SinkBlock'
  Pub_subpub02_8.publish(&subpub02_B.BusAssignment);
}

// Model initialize function
void subpub02::initialize()
{
  // Registration code

  // initialize non-finites
  rt_InitInfAndNaN(sizeof(real_T));

  // SystemInitialize for Enabled SubSystem: '<S3>/Enabled Subsystem'
  // SystemInitialize for SignalConversion generated from: '<S5>/In1' incorporates:
  //   Outport: '<S5>/Out1'

  subpub02_B.In1 = subpub02_P.Out1_Y0;

  // End of SystemInitialize for SubSystem: '<S3>/Enabled Subsystem'

  // Start for MATLABSystem: '<S3>/SourceBlock'
  subpub02_DW.obj_g.isInitialized = 0;
  subpub02_DW.obj_g.matlabCodegenIsDeleted = false;
  subpub02_SystemCore_setup_l(&subpub02_DW.obj_g);

  // Start for MATLABSystem: '<S2>/SinkBlock'
  subpub02_DW.obj.isInitialized = 0;
  subpub02_DW.obj.matlabCodegenIsDeleted = false;
  subpub02_SystemCore_setup(&subpub02_DW.obj);
}

// Model terminate function
void subpub02::terminate()
{
  // Terminate for MATLABSystem: '<S3>/SourceBlock'
  if (!subpub02_DW.obj_g.matlabCodegenIsDeleted) {
    subpub02_DW.obj_g.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S3>/SourceBlock'

  // Terminate for MATLABSystem: '<S2>/SinkBlock'
  if (!subpub02_DW.obj.matlabCodegenIsDeleted) {
    subpub02_DW.obj.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S2>/SinkBlock'
}

// Constructor
subpub02::subpub02() :
  subpub02_B(),
  subpub02_DW(),
  subpub02_M()
{
  // Currently there is no constructor body generated.
}

// Destructor
subpub02::~subpub02()
{
  // Currently there is no destructor body generated.
}

// Real-Time Model get method
RT_MODEL_subpub02_T * subpub02::getRTM()
{
  return (&subpub02_M);
}

//
// File trailer for generated code.
//
// [EOF]
//
