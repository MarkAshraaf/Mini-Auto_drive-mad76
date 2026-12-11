//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: subpub01.cpp
//
// Code generated for Simulink model 'subpub01'.
//
// Model version                  : 1.34
// Simulink Coder version         : 9.8 (R2022b) 13-May-2022
// C/C++ source code generated on : Wed Nov 16 15:02:18 2022
//
// Target selection: ert.tlc
// Embedded hardware selection: Intel->x86-64 (Linux 64)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#include "subpub01.h"
#include "subpub01_types.h"
#include "rtwtypes.h"
#include "subpub01_private.h"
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

void subpub01::subpub01_SystemCore_setup(ros_slros2_internal_block_Pub_T *obj)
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
  Pub_subpub01_8.createPublisher(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

// Model step function
void subpub01::step()
{
  real_T tmp;

  // Bias: '<S3>/Bias' incorporates:
  //   UnitDelay: '<S3>/Unit Delay'

  subpub01_DW.UnitDelay_DSTATE += subpub01_P.Bias_Bias;

  // MATLAB Function: '<S4>/MATLAB Function' incorporates:
  //   Constant: '<S4>/default'
  //   UnitDelay: '<S3>/Unit Delay'

  tmp = rt_roundd_snf(subpub01_DW.UnitDelay_DSTATE);
  if (tmp < 4.294967296E+9) {
    if (tmp >= 0.0) {
      subpub01_B.uint32Array[0] = static_cast<uint32_T>(tmp);
    } else {
      subpub01_B.uint32Array[0] = 0U;
    }
  } else {
    subpub01_B.uint32Array[0] = MAX_uint32_T;
  }

  subpub01_B.uint32Array[1] = subpub01_P.default_Value;
  subpub01_B.uint32Array[2] = subpub01_P.default_Value;
  subpub01_B.uint32Array[3] = subpub01_P.default_Value;
  subpub01_B.uint32Array[4] = subpub01_P.default_Value;
  subpub01_B.uint32Array[5] = subpub01_P.default_Value;
  subpub01_B.uint32Array[6] = subpub01_P.default_Value;
  subpub01_B.uint32Array[7] = subpub01_P.default_Value;

  // End of MATLAB Function: '<S4>/MATLAB Function'

  // DataTypeConversion: '<S3>/Data Type Conversion' incorporates:
  //   UnitDelay: '<S3>/Unit Delay'

  tmp = floor(subpub01_DW.UnitDelay_DSTATE);
  if (rtIsNaN(tmp) || rtIsInf(tmp)) {
    tmp = 0.0;
  } else {
    tmp = fmod(tmp, 1.8446744073709552E+19);
  }

  // DataTypeConversion: '<S3>/Data Type Conversion'
  subpub01_B.seqctr = tmp < 0.0 ? static_cast<uint64_T>(-static_cast<int64_T>(
    static_cast<uint64_T>(-tmp))) : static_cast<uint64_T>(tmp);

  // DataTypeConversion: '<S3>/Data Type Conversion1' incorporates:
  //   Constant: '<S3>/Constant'

  tmp = floor(subpub01_P.mbrt_gettime_ext_P_cp_id);
  if (rtIsNaN(tmp) || rtIsInf(tmp)) {
    tmp = 0.0;
  } else {
    tmp = fmod(tmp, 1.8446744073709552E+19);
  }

  // DataTypeConversion: '<S3>/Data Type Conversion1'
  subpub01_B.cpId = tmp < 0.0 ? static_cast<uint64_T>(-static_cast<int64_T>(
    static_cast<uint64_T>(-tmp))) : static_cast<uint64_T>(tmp);

  // S-Function (mbrt_gettime_ext): '<S3>/mbrt_gettime_ext'
  // S-Function Block: <S3>/mbrt_gettime_ext
  {
    uint64_T seqctr = subpub01_B.seqctr;
    uint64_T cpId = subpub01_B.cpId;
    uint32_T uint32ArrayElem0 = subpub01_B.uint32Array[0];
    uint32_T uint32ArrayElem1 = subpub01_B.uint32Array[1];
    uint32_T uint32ArrayElem2 = subpub01_B.uint32Array[2];
    uint32_T uint32ArrayElem3 = subpub01_B.uint32Array[3];
    uint32_T uint32ArrayElem4 = subpub01_B.uint32Array[4];
    uint32_T uint32ArrayElem5 = subpub01_B.uint32Array[5];
    uint32_T uint32ArrayElem6 = subpub01_B.uint32Array[6];
    uint32_T uint32ArrayElem7 = subpub01_B.uint32Array[7];
    uint32_T uint32Array [UINT32_ARRAY_LEN] = { uint32ArrayElem0,
      uint32ArrayElem1, uint32ArrayElem2, uint32ArrayElem3, uint32ArrayElem4,
      uint32ArrayElem5, uint32ArrayElem6, uint32ArrayElem7 };

    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    subpub01_B.mbrt_gettime_ext[0] = (int32_T)ts.tv_sec;
    subpub01_B.mbrt_gettime_ext[1] = (int32_T)ts.tv_nsec;
    tracepoint(mbsafe, cp, seqctr, cpId, uint32Array);
  }

  // BusAssignment: '<Root>/Bus Assignment' incorporates:
  //   Constant: '<S1>/Constant'
  //   DataTypeConversion: '<Root>/Data Type Conversion'
  //   DataTypeConversion: '<Root>/Data Type Conversion1'
  //   DataTypeConversion: '<S3>/Data Type Conversion'

  subpub01_B.BusAssignment = subpub01_P.Constant_Value;
  subpub01_B.BusAssignment.seqctr = static_cast<real_T>(subpub01_B.seqctr);
  subpub01_B.BusAssignment.time.sec = subpub01_B.mbrt_gettime_ext[0];
  subpub01_B.BusAssignment.time.nanosec = static_cast<uint32_T>
    (subpub01_B.mbrt_gettime_ext[1]);

  // MATLABSystem: '<S2>/SinkBlock'
  Pub_subpub01_8.publish(&subpub01_B.BusAssignment);
}

// Model initialize function
void subpub01::initialize()
{
  // Registration code

  // initialize non-finites
  rt_InitInfAndNaN(sizeof(real_T));

  // InitializeConditions for UnitDelay: '<S3>/Unit Delay'
  subpub01_DW.UnitDelay_DSTATE = subpub01_P.UnitDelay_InitialCondition;

  // Start for MATLABSystem: '<S2>/SinkBlock'
  subpub01_DW.obj.isInitialized = 0;
  subpub01_DW.obj.matlabCodegenIsDeleted = false;
  subpub01_SystemCore_setup(&subpub01_DW.obj);
}

// Model terminate function
void subpub01::terminate()
{
  // Terminate for MATLABSystem: '<S2>/SinkBlock'
  if (!subpub01_DW.obj.matlabCodegenIsDeleted) {
    subpub01_DW.obj.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S2>/SinkBlock'
}

// Constructor
subpub01::subpub01() :
  subpub01_B(),
  subpub01_DW(),
  subpub01_M()
{
  // Currently there is no constructor body generated.
}

// Destructor
subpub01::~subpub01()
{
  // Currently there is no destructor body generated.
}

// Real-Time Model get method
RT_MODEL_subpub01_T * subpub01::getRTM()
{
  return (&subpub01_M);
}

//
// File trailer for generated code.
//
// [EOF]
//
