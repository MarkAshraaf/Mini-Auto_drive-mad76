//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: c01_car1.cpp
//
// Code generated for Simulink model 'c01_car1'.
//
// Model version                  : 5.31
// Simulink Coder version         : 23.2 (R2023b) 01-Aug-2023
// C/C++ source code generated on : Sun Feb 11 10:59:00 2024
//
// Target selection: ert.tlc
// Embedded hardware selection: Intel->x86-64 (Linux 64)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#include "c01_car1.h"
#include "rtwtypes.h"
#include "c01_car1_types.h"
#include <cmath>
#include <cstring>
#include <xmmintrin.h>
#include "rmw/qos_profiles.h"
#include <stddef.h>
#include "rt_defines.h"
#include "c01_car1_private.h"

extern "C"
{

#include "rt_nonfinite.h"

}

// Named constants for Chart: '<S19>/FSM ACC'
const uint8_T c01__IN_FrontCollisionAvoidance{ 3U };

const uint8_T c01_ca_IN_AdaptiveCruiseControl{ 1U };

const uint8_T c01_car1_IN_BrakingDown{ 1U };

const uint8_T c01_car1_IN_BrakingDownBackward{ 1U };

const uint8_T c01_car1_IN_BrakingDownForward{ 2U };

const uint8_T c01_car1_IN_CruiseControl{ 2U };

const uint8_T c01_car1_IN_Halt{ 4U };

const uint8_T c01_car1_IN_HoldDistance{ 2U };

const uint8_T c01_car1_IN_Init{ 3U };

const uint8_T c01_car1_IN_KeepManeuverVmax{ 3U };

const uint8_T c01_car1_IN_NO_ACTIVE_CHILD{ 0U };

const uint8_T c01_car1_IN_Stop{ 4U };

// Named constants for Chart: '<S5>/Chart'
const uint8_T c01_car1_IN_NotReceived{ 1U };

const uint8_T c01_car1_IN_Received{ 2U };

//
// Output and update for atomic system:
//    '<S40>/MATLAB Function'
//    '<S48>/MATLAB Function'
//
void c01_car1::c01_car1_MATLABFunction(uint8_T rtu_elem1, uint8_T rtu_elem2,
  uint32_T rtu_elem3, uint8_T rty_uint32Array[8])
{
  uint32_T tmp;
  rty_uint32Array[0] = rtu_elem1;
  rty_uint32Array[1] = rtu_elem2;
  tmp = rtu_elem3;
  if (rtu_elem3 > 255U) {
    tmp = 255U;
  }

  rty_uint32Array[2] = static_cast<uint8_T>(tmp);
  tmp = rtu_elem3;
  if (rtu_elem3 > 255U) {
    tmp = 255U;
  }

  rty_uint32Array[3] = static_cast<uint8_T>(tmp);
  tmp = rtu_elem3;
  if (rtu_elem3 > 255U) {
    tmp = 255U;
  }

  rty_uint32Array[4] = static_cast<uint8_T>(tmp);
  tmp = rtu_elem3;
  if (rtu_elem3 > 255U) {
    tmp = 255U;
  }

  rty_uint32Array[5] = static_cast<uint8_T>(tmp);
  tmp = rtu_elem3;
  if (rtu_elem3 > 255U) {
    tmp = 255U;
  }

  rty_uint32Array[6] = static_cast<uint8_T>(tmp);
  tmp = rtu_elem3;
  if (rtu_elem3 > 255U) {
    tmp = 255U;
  }

  rty_uint32Array[7] = static_cast<uint8_T>(tmp);
}

// Function for MATLAB Function: '<S8>/Lead Localisation'
void c01_car1::c01_car1_mbc_ppval(uint32_T varargin_1, const real32_T
  varargin_2[200], const real32_T varargin_3[1600], real32_T varargin_4, int32_T
  varargin_5, real32_T y[2], real32_T yd[2], real32_T ydd[2], int32_T *pidx)
{
  *pidx = varargin_5;
  if (varargin_5 > 1073741823) {
    c01_car1_B.b_c = MAX_int32_T;
    c01_car1_B.b_c--;
  } else if (varargin_5 <= -1073741824) {
    c01_car1_B.b_c = MIN_int32_T;
  } else {
    c01_car1_B.b_c = varargin_5 << 1;
    c01_car1_B.b_c--;
  }

  for (c01_car1_B.y_tmp = 0; c01_car1_B.y_tmp < 4; c01_car1_B.y_tmp++) {
    c01_car1_B.c_tmp = 400 * c01_car1_B.y_tmp + c01_car1_B.b_c;
    c01_car1_B.c_tmp_f = c01_car1_B.y_tmp << 1;
    c01_car1_B.c_c[c01_car1_B.c_tmp_f] = varargin_3[c01_car1_B.c_tmp - 1];
    c01_car1_B.c_c[c01_car1_B.c_tmp_f + 1] = varargin_3[c01_car1_B.c_tmp];
  }

  c01_car1_B.dx_b = (varargin_4 - varargin_2[static_cast<int32_T>(varargin_1) -
                     1] * 0.0F) - varargin_2[varargin_5 - 1];
  c01_car1_B.y = c01_car1_B.c_c[0];
  c01_car1_B.y_p = c01_car1_B.c_c[1];
  for (c01_car1_B.b_c = 0; c01_car1_B.b_c < 3; c01_car1_B.b_c++) {
    c01_car1_B.y_tmp = (c01_car1_B.b_c + 1) << 1;
    c01_car1_B.y = c01_car1_B.y * c01_car1_B.dx_b +
      c01_car1_B.c_c[c01_car1_B.y_tmp];
    c01_car1_B.y_p = c01_car1_B.c_c[c01_car1_B.y_tmp + 1] + c01_car1_B.y_p *
      c01_car1_B.dx_b;
  }

  y[1] = c01_car1_B.y_p;
  y[0] = c01_car1_B.y;
  c01_car1_B.y = 2.0F * c01_car1_B.c_c[2];
  yd[0] = (3.0F * c01_car1_B.c_c[0] * c01_car1_B.dx_b + c01_car1_B.y) *
    c01_car1_B.dx_b + c01_car1_B.c_c[4];
  ydd[0] = 6.0F * c01_car1_B.c_c[0] * c01_car1_B.dx_b + c01_car1_B.y;
  c01_car1_B.y = 2.0F * c01_car1_B.c_c[3];
  yd[1] = (3.0F * c01_car1_B.c_c[1] * c01_car1_B.dx_b + c01_car1_B.y) *
    c01_car1_B.dx_b + c01_car1_B.c_c[5];
  ydd[1] = 6.0F * c01_car1_B.c_c[1] * c01_car1_B.dx_b + c01_car1_B.y;
}

real32_T c01_car1::c01_car1_rt_powf_snf(real32_T u0, real32_T u1)
{
  real32_T y;
  if (std::isnan(u0) || std::isnan(u1)) {
    y = (rtNaNF);
  } else {
    c01_car1_B.f = std::abs(u0);
    c01_car1_B.f1 = std::abs(u1);
    if (std::isinf(u1)) {
      if (c01_car1_B.f == 1.0F) {
        y = 1.0F;
      } else if (c01_car1_B.f > 1.0F) {
        if (u1 > 0.0F) {
          y = (rtInfF);
        } else {
          y = 0.0F;
        }
      } else if (u1 > 0.0F) {
        y = 0.0F;
      } else {
        y = (rtInfF);
      }
    } else if (c01_car1_B.f1 == 0.0F) {
      y = 1.0F;
    } else if (c01_car1_B.f1 == 1.0F) {
      if (u1 > 0.0F) {
        y = u0;
      } else {
        y = 1.0F / u0;
      }
    } else if (u1 == 2.0F) {
      y = u0 * u0;
    } else if ((u1 == 0.5F) && (u0 >= 0.0F)) {
      y = std::sqrt(u0);
    } else if ((u0 < 0.0F) && (u1 > std::floor(u1))) {
      y = (rtNaNF);
    } else {
      y = std::pow(u0, u1);
    }
  }

  return y;
}

real32_T c01_car1::c01_car1_rt_atan2f_snf(real32_T u0, real32_T u1)
{
  real32_T y;
  if (std::isnan(u0) || std::isnan(u1)) {
    y = (rtNaNF);
  } else if (std::isinf(u0) && std::isinf(u1)) {
    if (u0 > 0.0F) {
      c01_car1_B.i_g = 1;
    } else {
      c01_car1_B.i_g = -1;
    }

    if (u1 > 0.0F) {
      c01_car1_B.i1 = 1;
    } else {
      c01_car1_B.i1 = -1;
    }

    y = std::atan2(static_cast<real32_T>(c01_car1_B.i_g), static_cast<real32_T>
                   (c01_car1_B.i1));
  } else if (u1 == 0.0F) {
    if (u0 > 0.0F) {
      y = RT_PIF / 2.0F;
    } else if (u0 < 0.0F) {
      y = -(RT_PIF / 2.0F);
    } else {
      y = 0.0F;
    }
  } else {
    y = std::atan2(u0, u1);
  }

  return y;
}

void c01_car1::c01_car1_SystemCore_setup(ros_slros2_internal_block_Pub_T *obj)
{
  static const char_T b_zeroDelimTopic_0[20]{ "/mad/car1/carinputs" };

  rmw_qos_profile_t qos_profile;
  char_T b_zeroDelimTopic[20];

  // Start for MATLABSystem: '<S37>/SinkBlock'
  obj->isInitialized = 1;
  qos_profile = rmw_qos_profile_default;

  // Start for MATLABSystem: '<S37>/SinkBlock'
  SET_QOS_VALUES(qos_profile, RMW_QOS_POLICY_HISTORY_KEEP_LAST, (size_t)1.0,
                 RMW_QOS_POLICY_DURABILITY_VOLATILE,
                 RMW_QOS_POLICY_RELIABILITY_RELIABLE);
  for (int32_T i{0}; i < 20; i++) {
    // Start for MATLABSystem: '<S37>/SinkBlock'
    b_zeroDelimTopic[i] = b_zeroDelimTopic_0[i];
  }

  Pub_c01_car1_2034.createPublisher(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

void c01_car1::c01_car1_SystemCore_setup_h(ros_slros2_internal_block_Sub_T *obj)
{
  static const char_T b_zeroDelimTopic_0[26]{ "/mad/locate/caroutputsext" };

  rmw_qos_profile_t qos_profile;
  char_T b_zeroDelimTopic[26];

  // Start for MATLABSystem: '<S43>/SourceBlock'
  obj->isInitialized = 1;
  qos_profile = rmw_qos_profile_default;

  // Start for MATLABSystem: '<S43>/SourceBlock'
  SET_QOS_VALUES(qos_profile, RMW_QOS_POLICY_HISTORY_KEEP_LAST, (size_t)1.0,
                 RMW_QOS_POLICY_DURABILITY_VOLATILE,
                 RMW_QOS_POLICY_RELIABILITY_RELIABLE);
  for (int32_T i{0}; i < 26; i++) {
    // Start for MATLABSystem: '<S43>/SourceBlock'
    b_zeroDelimTopic[i] = b_zeroDelimTopic_0[i];
  }

  Sub_c01_car1_1994.createSubscriber(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

void c01_car1::c01_car1_SystemCore_setup_hm(ros_slros2_internal_block_Sub_T *obj)
{
  static const char_T b_zeroDelimTopic_0[19]{ "/mad/car1/maneuver" };

  rmw_qos_profile_t qos_profile;
  char_T b_zeroDelimTopic[19];

  // Start for MATLABSystem: '<S52>/SourceBlock'
  obj->isInitialized = 1;
  qos_profile = rmw_qos_profile_default;

  // Start for MATLABSystem: '<S52>/SourceBlock'
  SET_QOS_VALUES(qos_profile, RMW_QOS_POLICY_HISTORY_KEEP_LAST, (size_t)1.0,
                 RMW_QOS_POLICY_DURABILITY_VOLATILE,
                 RMW_QOS_POLICY_RELIABILITY_RELIABLE);
  for (int32_T i{0}; i < 19; i++) {
    // Start for MATLABSystem: '<S52>/SourceBlock'
    b_zeroDelimTopic[i] = b_zeroDelimTopic_0[i];
  }

  Sub_c01_car1_1974.createSubscriber(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

// Model step function
void c01_car1::step()
{
  __m128 tmp;
  __m128 tmp_0;
  __m128 tmp_1;
  __m128 tmp_2;
  boolean_T exitg1;

  // MATLABSystem: '<S43>/SourceBlock'
  c01_car1_B.b_varargout_1 = Sub_c01_car1_1994.getLatestMessage
    (&c01_car1_B.b_varargout_2_m);

  // Outputs for Enabled SubSystem: '<S43>/Enabled Subsystem' incorporates:
  //   EnablePort: '<S45>/Enable'

  // Start for MATLABSystem: '<S43>/SourceBlock'
  if (c01_car1_B.b_varargout_1) {
    // SignalConversion generated from: '<S45>/In1'
    c01_car1_B.In1_o = c01_car1_B.b_varargout_2_m;
  }

  // End of Outputs for SubSystem: '<S43>/Enabled Subsystem'

  // DataTypeConversion: '<S46>/Data Type Conversion' incorporates:
  //   BusAssignment: '<S46>/Bus Assignment'
  //   Selector: '<S46>/Selector'

  c01_car1_B.a_k = c01_car1_B.In1_o.cpseq.cpseq[static_cast<int32_T>
    (c01_car1_B.In1_o.cpseq.cur_cpid)].seqctr;
  c01_car1_B.b_a = std::floor(c01_car1_B.a_k);
  if (std::isnan(c01_car1_B.b_a) || std::isinf(c01_car1_B.b_a)) {
    c01_car1_B.b_a = 0.0;
  } else {
    c01_car1_B.b_a = std::fmod(c01_car1_B.b_a, 1.8446744073709552E+19);
  }

  if (c01_car1_B.b_a < 0.0) {
    // DataTypeConversion: '<S46>/Data Type Conversion'
    c01_car1_B.seqctr = static_cast<uint64_T>(-static_cast<int64_T>(static_cast<
      uint64_T>(-c01_car1_B.b_a)));
  } else {
    // DataTypeConversion: '<S46>/Data Type Conversion'
    c01_car1_B.seqctr = static_cast<uint64_T>(c01_car1_B.b_a);
  }

  // End of DataTypeConversion: '<S46>/Data Type Conversion'

  // MATLAB Function: '<S48>/MATLAB Function' incorporates:
  //   Constant: '<Root>/carid'
  //   Constant: '<S42>/channel'
  //   Constant: '<S48>/default'

  c01_car1_MATLABFunction(c01_car1_P.channel_Value_h, c01_car1_P.carid_Value,
    c01_car1_P.default_Value_i, c01_car1_B.uint32Array);
  for (c01_car1_B.i = 0; c01_car1_B.i < 8; c01_car1_B.i++) {
    // DataTypeConversion: '<S46>/Data Type Conversion2'
    c01_car1_B.DataTypeConversion2[c01_car1_B.i] =
      c01_car1_B.uint32Array[c01_car1_B.i];
  }

  // S-Function (mbrt_gettime_ext): '<S46>/mbrt_gettime_ext' incorporates:
  //   Constant: '<S46>/Constant'

  // S-Function Block: <S46>/mbrt_gettime_ext
  {
    uint64_T seqctr = c01_car1_B.seqctr;
    uint64_T cpId = c01_car1_P.Constant_Value_j;
    uint32_T uint32ArrayElem0 = c01_car1_B.DataTypeConversion2[0];
    uint32_T uint32ArrayElem1 = c01_car1_B.DataTypeConversion2[1];
    uint32_T uint32ArrayElem2 = c01_car1_B.DataTypeConversion2[2];
    uint32_T uint32ArrayElem3 = c01_car1_B.DataTypeConversion2[3];
    uint32_T uint32ArrayElem4 = c01_car1_B.DataTypeConversion2[4];
    uint32_T uint32ArrayElem5 = c01_car1_B.DataTypeConversion2[5];
    uint32_T uint32ArrayElem6 = c01_car1_B.DataTypeConversion2[6];
    uint32_T uint32ArrayElem7 = c01_car1_B.DataTypeConversion2[7];
    uint32_T uint32Array [UINT32_ARRAY_LEN] = { uint32ArrayElem0,
      uint32ArrayElem1, uint32ArrayElem2, uint32ArrayElem3, uint32ArrayElem4,
      uint32ArrayElem5, uint32ArrayElem6, uint32ArrayElem7 };

    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    c01_car1_B.mbrt_gettime_ext[0] = (int32_T)ts.tv_sec;
    c01_car1_B.mbrt_gettime_ext[1] = (int32_T)ts.tv_nsec;
    tracepoint(mbsafe, cp, seqctr, cpId, uint32Array);
  }

  // BusAssignment: '<S46>/Bus Assignment' incorporates:
  //   Constant: '<S47>/Constant'
  //   DataTypeConversion: '<S46>/Data Type Conversion5'

  c01_car1_B.Selector = c01_car1_P.Constant_Value_f;
  c01_car1_B.Selector.seqctr = c01_car1_B.a_k;
  c01_car1_B.Selector.time.sec = c01_car1_B.mbrt_gettime_ext[0];
  c01_car1_B.Selector.time.nanosec = static_cast<uint32_T>
    (c01_car1_B.mbrt_gettime_ext[1]);

  // Assignment: '<S46>/Assignment' incorporates:
  //   Constant: '<S46>/Constant1'
  //   SignalConversion generated from: '<S46>/Assignment'

  std::memcpy(&c01_car1_B.Assignment[0], &c01_car1_B.In1_o.cpseq.cpseq[0], 23U *
              sizeof(SL_Bus_mbsafemsgs_Checkpoint));
  c01_car1_B.Assignment[static_cast<int32_T>(c01_car1_P.Constant1_Value_e)] =
    c01_car1_B.Selector;

  // MATLABSystem: '<S52>/SourceBlock'
  c01_car1_B.recv = Sub_c01_car1_1974.getLatestMessage(&c01_car1_B.b_varargout_2);

  // Outputs for Enabled SubSystem: '<S52>/Enabled Subsystem' incorporates:
  //   EnablePort: '<S53>/Enable'

  // Start for MATLABSystem: '<S52>/SourceBlock'
  if (c01_car1_B.recv) {
    // SignalConversion generated from: '<S53>/In1'
    c01_car1_B.In1 = c01_car1_B.b_varargout_2;
  }

  // End of Outputs for SubSystem: '<S52>/Enabled Subsystem'

  // MATLAB Function: '<S50>/MATLAB Function' incorporates:
  //   Constant: '<S50>/Constant'
  //   MATLABSystem: '<S52>/SourceBlock'
  //
  c01_car1_B.msg.isnew = c01_car1_B.recv;
  c01_car1_B.msg.cpseq = c01_car1_P.P_cpseq;
  c01_car1_B.msg.vmax = c01_car1_B.In1.vmax;
  c01_car1_B.msg.type = c01_car1_B.In1.type;
  c01_car1_B.msg.xref = c01_car1_B.In1.xref;
  c01_car1_B.msg.lapCount = c01_car1_B.In1.lapcount;
  c01_car1_B.msg.disableLaneMonitor = false;
  c01_car1_B.msg.breakslen = c01_car1_B.In1.breaks_SL_Info.CurrentLength;
  for (c01_car1_B.lap = 0; c01_car1_B.lap < 200; c01_car1_B.lap++) {
    c01_car1_B.msg.points[3 * c01_car1_B.lap] =
      c01_car1_B.In1.breaks[c01_car1_B.lap];
    c01_car1_B.msg.points[3 * c01_car1_B.lap + 1] =
      c01_car1_B.In1.s1[c01_car1_B.lap];
    c01_car1_B.msg.points[3 * c01_car1_B.lap + 2] =
      c01_car1_B.In1.s2[c01_car1_B.lap];
  }

  std::memset(&c01_car1_B.msg.coefs[0], 0, 1600U * sizeof(real32_T));
  c01_car1_B.msg.periodic = c01_car1_B.In1.periodic;
  for (c01_car1_B.i = 0; c01_car1_B.i < 200; c01_car1_B.i++) {
    c01_car1_B.msg.segments[c01_car1_B.i] = c01_car1_B.In1.segments[c01_car1_B.i];
    c01_car1_B.lap = c01_car1_B.i << 2;
    c01_car1_B.iprev = c01_car1_B.i << 1;
    c01_car1_B.msg.coefs[c01_car1_B.iprev] =
      c01_car1_B.In1.spline_coefs1[c01_car1_B.lap];
    c01_car1_B.msg.coefs[c01_car1_B.iprev + 1] =
      c01_car1_B.In1.spline_coefs2[c01_car1_B.lap];
    c01_car1_B.msg.coefs[c01_car1_B.iprev + 400] =
      c01_car1_B.In1.spline_coefs1[c01_car1_B.lap + 1];
    c01_car1_B.msg.coefs[c01_car1_B.iprev + 401] =
      c01_car1_B.In1.spline_coefs2[c01_car1_B.lap + 1];
    c01_car1_B.msg.coefs[c01_car1_B.iprev + 800] =
      c01_car1_B.In1.spline_coefs1[c01_car1_B.lap + 2];
    c01_car1_B.msg.coefs[c01_car1_B.iprev + 801] =
      c01_car1_B.In1.spline_coefs2[c01_car1_B.lap + 2];
    c01_car1_B.msg.coefs[c01_car1_B.iprev + 1200] =
      c01_car1_B.In1.spline_coefs1[c01_car1_B.lap + 3];
    c01_car1_B.msg.coefs[c01_car1_B.iprev + 1201] =
      c01_car1_B.In1.spline_coefs2[c01_car1_B.lap + 3];
  }

  // End of MATLAB Function: '<S50>/MATLAB Function'

  // BusAssignment: '<S44>/Bus Assignment' incorporates:
  //   SignalConversion generated from: '<S44>/Bus Assignment'

  c01_car1_B.BusAssignment_b = c01_car1_B.In1_o.cpseq;
  std::memcpy(&c01_car1_B.BusAssignment_b.cpseq[0], &c01_car1_B.Assignment[0],
              23U * sizeof(SL_Bus_mbsafemsgs_Checkpoint));

  // Chart: '<S5>/Chart'
  if (c01_car1_DW.is_active_c13_c01_car1 == 0U) {
    c01_car1_DW.is_active_c13_c01_car1 = 1U;
    c01_car1_DW.is_c13_c01_car1 = c01_car1_IN_NotReceived;
    c01_car1_B.recv = false;
  } else if (c01_car1_DW.is_c13_c01_car1 == c01_car1_IN_NotReceived) {
    c01_car1_B.recv = false;
    if (c01_car1_B.msg.breakslen != 0U) {
      c01_car1_DW.is_c13_c01_car1 = c01_car1_IN_Received;
      c01_car1_B.recv = true;
    }
  } else {
    // case IN_Received:
    c01_car1_B.recv = true;
  }

  // End of Chart: '<S5>/Chart'

  // Logic: '<S42>/OR' incorporates:
  //   MATLABSystem: '<S43>/SourceBlock'
  //   UnitDelay: '<S42>/Unit Delay'
  //
  c01_car1_DW.UnitDelay_DSTATE_n = (c01_car1_DW.UnitDelay_DSTATE_n ||
    c01_car1_B.b_varargout_1);

  // Outputs for Enabled SubSystem: '<Root>/Motion Control and carinputs msg' incorporates:
  //   EnablePort: '<S1>/Enable'

  // Logic: '<Root>/AND' incorporates:
  //   Constant: '<S11>/Constant'
  //   Constant: '<S33>/Constant'
  //   Constant: '<S33>/Constant1'
  //   Constant: '<S33>/Constant2'
  //   Constant: '<S33>/Constant3'
  //   Logic: '<S31>/no windup'
  //   MATLAB Function: '<S24>/poly5_ff'
  //   RelationalOperator: '<S11>/Compare'
  //   UnitDelay: '<S16>/Loop Break'
  //   UnitDelay: '<S42>/Unit Delay'

  if (c01_car1_B.recv && c01_car1_DW.UnitDelay_DSTATE_n) {
    c01_car1_DW.MotionControlandcarinputsmsg_MO = true;

    // DataTypeConversion: '<S38>/Data Type Conversion' incorporates:
    //   BusAssignment: '<S38>/Bus Assignment'
    //   BusAssignment: '<S44>/Bus Assignment'
    //   Constant: '<S44>/Constant1'
    //   DataTypeConversion: '<S44>/Data Type Conversion'
    //   Selector: '<S38>/Selector'

    c01_car1_B.a_k = c01_car1_B.Assignment[static_cast<int32_T>
      (static_cast<real_T>(c01_car1_P.Constant1_Value_o))].seqctr;
    c01_car1_B.b_a = std::floor(c01_car1_B.a_k);
    if (std::isnan(c01_car1_B.b_a) || std::isinf(c01_car1_B.b_a)) {
      c01_car1_B.b_a = 0.0;
    } else {
      c01_car1_B.b_a = std::fmod(c01_car1_B.b_a, 1.8446744073709552E+19);
    }

    if (c01_car1_B.b_a < 0.0) {
      // DataTypeConversion: '<S38>/Data Type Conversion'
      c01_car1_B.seqctr_j = static_cast<uint64_T>(-static_cast<int64_T>(
        static_cast<uint64_T>(-c01_car1_B.b_a)));
    } else {
      // DataTypeConversion: '<S38>/Data Type Conversion'
      c01_car1_B.seqctr_j = static_cast<uint64_T>(c01_car1_B.b_a);
    }

    // End of DataTypeConversion: '<S38>/Data Type Conversion'

    // MATLAB Function: '<S40>/MATLAB Function' incorporates:
    //   Constant: '<Root>/carid'
    //   Constant: '<S33>/channel'
    //   Constant: '<S40>/default'

    c01_car1_MATLABFunction(c01_car1_P.channel_Value, c01_car1_P.carid_Value,
      c01_car1_P.default_Value, c01_car1_B.uint32Array);
    for (c01_car1_B.i = 0; c01_car1_B.i < 8; c01_car1_B.i++) {
      // DataTypeConversion: '<S38>/Data Type Conversion2'
      c01_car1_B.DataTypeConversion2_c[c01_car1_B.i] =
        c01_car1_B.uint32Array[c01_car1_B.i];
    }

    // S-Function (mbrt_gettime_ext): '<S38>/mbrt_gettime_ext' incorporates:
    //   Constant: '<S38>/Constant'

    // S-Function Block: <S38>/mbrt_gettime_ext
    {
      uint64_T seqctr = c01_car1_B.seqctr_j;
      uint64_T cpId = c01_car1_P.Constant_Value_l;
      uint32_T uint32ArrayElem0 = c01_car1_B.DataTypeConversion2_c[0];
      uint32_T uint32ArrayElem1 = c01_car1_B.DataTypeConversion2_c[1];
      uint32_T uint32ArrayElem2 = c01_car1_B.DataTypeConversion2_c[2];
      uint32_T uint32ArrayElem3 = c01_car1_B.DataTypeConversion2_c[3];
      uint32_T uint32ArrayElem4 = c01_car1_B.DataTypeConversion2_c[4];
      uint32_T uint32ArrayElem5 = c01_car1_B.DataTypeConversion2_c[5];
      uint32_T uint32ArrayElem6 = c01_car1_B.DataTypeConversion2_c[6];
      uint32_T uint32ArrayElem7 = c01_car1_B.DataTypeConversion2_c[7];
      uint32_T uint32Array [UINT32_ARRAY_LEN] = { uint32ArrayElem0,
        uint32ArrayElem1, uint32ArrayElem2, uint32ArrayElem3, uint32ArrayElem4,
        uint32ArrayElem5, uint32ArrayElem6, uint32ArrayElem7 };

      struct timespec ts;
      clock_gettime(CLOCK_MONOTONIC, &ts);
      c01_car1_B.mbrt_gettime_ext_l[0] = (int32_T)ts.tv_sec;
      c01_car1_B.mbrt_gettime_ext_l[1] = (int32_T)ts.tv_nsec;
      tracepoint(mbsafe, cp, seqctr, cpId, uint32Array);
    }

    // BusAssignment: '<S38>/Bus Assignment' incorporates:
    //   Constant: '<S39>/Constant'
    //   DataTypeConversion: '<S38>/Data Type Conversion5'

    c01_car1_B.Selector = c01_car1_P.Constant_Value_a;
    c01_car1_B.Selector.seqctr = c01_car1_B.a_k;
    c01_car1_B.Selector.time.sec = c01_car1_B.mbrt_gettime_ext_l[0];
    c01_car1_B.Selector.time.nanosec = static_cast<uint32_T>
      (c01_car1_B.mbrt_gettime_ext_l[1]);

    // BusAssignment: '<S35>/Bus Assignment' incorporates:
    //   Assignment: '<S38>/Assignment'
    //   BusAssignment: '<S44>/Bus Assignment'

    std::memcpy(&c01_car1_B.BusAssignment_b.cpseq[0], &c01_car1_B.Assignment[0],
                23U * sizeof(SL_Bus_mbsafemsgs_Checkpoint));

    // Assignment: '<S38>/Assignment' incorporates:
    //   BusAssignment: '<S35>/Bus Assignment'
    //   Constant: '<S38>/Constant1'

    c01_car1_B.BusAssignment_b.cpseq[static_cast<int32_T>
      (c01_car1_P.Constant1_Value_p)] = c01_car1_B.Selector;

    // BusAssignment: '<S35>/Bus Assignment' incorporates:
    //   Constant: '<S35>/Constant'
    //   Constant: '<S35>/Constant1'
    //   DataTypeConversion: '<S35>/Data Type Conversion'

    c01_car1_B.BusAssignment_b.cpseq_SL_Info.CurrentLength =
      c01_car1_ConstB.Width_n;
    c01_car1_B.BusAssignment_b.cur_cpid = static_cast<real_T>
      (c01_car1_P.Constant1_Value_l);
    c01_car1_B.BusAssignment_b.health = c01_car1_P.Constant_Value_a4;

    // Outputs for Atomic SubSystem: '<S1>/Motion Control'
    // Bias: '<S8>/Bias' incorporates:
    //   Constant: '<Root>/carid'

    c01_car1_B.lap = static_cast<int32_T>(static_cast<uint32_T>
      (c01_car1_P.carid_Value) + c01_car1_P.Bias_Bias);
    if (static_cast<uint32_T>(c01_car1_B.lap) > 255U) {
      c01_car1_B.lap = 255;
    }

    // BusCreator generated from: '<S8>/Lead Localisation'
    c01_car1_B.rtb_BusConversion_InsertedFor_g = c01_car1_B.msg.breakslen;
    c01_car1_B.b_varargout_1 = c01_car1_B.msg.periodic;

    // MATLAB Function: '<S8>/Ego Localisation' incorporates:
    //   BusCreator generated from: '<S8>/Lead Localisation'
    //   Constant: '<Root>/carid'
    //   Selector: '<S8>/Select Ego'

    c01_car1_B.u = c01_car1_B.msg.breakslen;
    if (c01_car1_B.msg.breakslen > 2147483647U) {
      c01_car1_B.u = 2147483647U;
    }

    c01_car1_B.n = static_cast<int32_T>(c01_car1_B.u);
    c01_car1_B.dmin = (rtInfF);
    c01_car1_B.bidx1 = -1;
    std::memset(&c01_car1_B.d[0], 0, 200U * sizeof(real32_T));
    for (c01_car1_B.i = 0; c01_car1_B.i < c01_car1_B.n; c01_car1_B.i++) {
      c01_car1_B.dist = c01_car1_B.msg.points[3 * c01_car1_B.i + 1] -
        c01_car1_B.In1_o.list[c01_car1_P.carid_Value].s[0];
      c01_car1_B.Add3 = c01_car1_B.msg.points[3 * c01_car1_B.i + 2] -
        c01_car1_B.In1_o.list[c01_car1_P.carid_Value].s[1];
      c01_car1_B.x12 = c01_car1_B.dist * c01_car1_B.dist + c01_car1_B.Add3 *
        c01_car1_B.Add3;
      c01_car1_B.d[c01_car1_B.i] = c01_car1_B.x12;
      if (c01_car1_B.x12 < c01_car1_B.dmin) {
        c01_car1_B.dmin = c01_car1_B.x12;
        c01_car1_B.bidx1 = c01_car1_B.i;
      }
    }

    c01_car1_B.iprev = c01_car1_B.bidx1 - 1;
    if (c01_car1_B.bidx1 + 1 > 2147483646) {
      c01_car1_B.i = MAX_int32_T;
    } else {
      c01_car1_B.i = c01_car1_B.bidx1 + 2;
    }

    if (c01_car1_B.msg.periodic) {
      if (c01_car1_B.bidx1 < 1) {
        c01_car1_B.iprev = static_cast<int32_T>(c01_car1_B.u) - 2;
      }

      if (c01_car1_B.i > static_cast<int32_T>(c01_car1_B.u)) {
        c01_car1_B.i = 2;
      }
    }

    if ((c01_car1_B.iprev + 1 < 1) || (c01_car1_B.iprev + 1 >
         static_cast<int32_T>(c01_car1_B.u))) {
      c01_car1_B.imin2 = c01_car1_B.i - 1;
    } else if (c01_car1_B.i > static_cast<int32_T>(c01_car1_B.u)) {
      c01_car1_B.imin2 = c01_car1_B.bidx1;
      c01_car1_B.bidx1 = c01_car1_B.iprev;
    } else if (c01_car1_B.d[c01_car1_B.iprev] < c01_car1_B.d[c01_car1_B.i - 1])
    {
      c01_car1_B.imin2 = c01_car1_B.bidx1;
      c01_car1_B.bidx1 = c01_car1_B.iprev;
    } else {
      c01_car1_B.imin2 = c01_car1_B.i - 1;
    }

    c01_car1_B.iprev = 3 * c01_car1_B.bidx1 + 1;
    c01_car1_B.d12[0] = c01_car1_B.msg.points[3 * c01_car1_B.imin2 + 1] -
      c01_car1_B.msg.points[c01_car1_B.iprev];
    c01_car1_B.i = 3 * c01_car1_B.bidx1 + 2;
    c01_car1_B.d12[1] = c01_car1_B.msg.points[3 * c01_car1_B.imin2 + 2] -
      c01_car1_B.msg.points[c01_car1_B.i];
    c01_car1_B.dmin = c01_car1_B.msg.points[3 * c01_car1_B.bidx1];
    c01_car1_B.x12 = c01_car1_B.msg.points[3 * c01_car1_B.imin2] -
      c01_car1_B.dmin;
    if (c01_car1_B.msg.periodic) {
      c01_car1_B.Min = c01_car1_B.msg.points[(static_cast<int32_T>
        (c01_car1_B.msg.breakslen) - 1) * 3];
      if (c01_car1_B.x12 > c01_car1_B.Min) {
        c01_car1_B.x12 -= c01_car1_B.Min;
      } else if (c01_car1_B.x12 < 0.0F) {
        c01_car1_B.x12 += c01_car1_B.Min;
      }
    }

    c01_car1_B.dx = ((c01_car1_B.In1_o.list[c01_car1_P.carid_Value].s[0] -
                      c01_car1_B.msg.points[c01_car1_B.iprev]) * c01_car1_B.d12
                     [0] + (c01_car1_B.In1_o.list[c01_car1_P.carid_Value].s[1] -
      c01_car1_B.msg.points[c01_car1_B.i]) * c01_car1_B.d12[1]) * c01_car1_B.x12
      / (c01_car1_B.d12[0] * c01_car1_B.d12[0] + c01_car1_B.d12[1] *
         c01_car1_B.d12[1]);
    if (c01_car1_B.dx < 0.0F) {
      c01_car1_B.dx -= c01_car1_B.dx;
    } else if (c01_car1_B.dx > c01_car1_B.x12) {
      c01_car1_B.dx = c01_car1_B.x12;
    }

    c01_car1_B.dx += c01_car1_B.dmin;
    c01_car1_B.cv_u_saturated = c01_car1_B.dx;
    c01_car1_B.i = 0;
    exitg1 = false;
    while ((!exitg1) && (c01_car1_B.i < 3)) {
      if (c01_car1_B.bidx1 + 1 > 1073741823) {
        c01_car1_B.b = MAX_int32_T;
      } else {
        c01_car1_B.b = (c01_car1_B.bidx1 + 1) << 1;
      }

      for (c01_car1_B.iprev = 0; c01_car1_B.iprev < 4; c01_car1_B.iprev++) {
        c01_car1_B.imin2 = 400 * c01_car1_B.iprev + c01_car1_B.b;
        c01_car1_B.n = c01_car1_B.iprev << 1;
        c01_car1_B.c[c01_car1_B.n] = c01_car1_B.msg.coefs[c01_car1_B.imin2 - 2];
        c01_car1_B.c[c01_car1_B.n + 1] = c01_car1_B.msg.coefs[c01_car1_B.imin2 -
          1];
      }

      c01_car1_B.b_dx = (c01_car1_B.cv_u_saturated - c01_car1_B.msg.points[(
        static_cast<int32_T>(c01_car1_B.msg.breakslen) - 1) * 3] * 0.0F) -
        c01_car1_B.dmin;
      c01_car1_B.Min = c01_car1_B.c[0];
      c01_car1_B.dist = c01_car1_B.c[1];
      for (c01_car1_B.imin2 = 0; c01_car1_B.imin2 < 3; c01_car1_B.imin2++) {
        c01_car1_B.iprev = (c01_car1_B.imin2 + 1) << 1;
        c01_car1_B.Min = c01_car1_B.Min * c01_car1_B.b_dx +
          c01_car1_B.c[c01_car1_B.iprev];
        c01_car1_B.dist = c01_car1_B.c[c01_car1_B.iprev + 1] + c01_car1_B.dist *
          c01_car1_B.b_dx;
      }

      c01_car1_B.sddv_c = 2.0F * c01_car1_B.c[2];
      c01_car1_B.sdv[0] = (3.0F * c01_car1_B.c[0] * c01_car1_B.b_dx +
                           c01_car1_B.sddv_c) * c01_car1_B.b_dx + c01_car1_B.c[4];
      c01_car1_B.ddd = 6.0F * c01_car1_B.c[0] * c01_car1_B.b_dx +
        c01_car1_B.sddv_c;
      c01_car1_B.sddv_c = 2.0F * c01_car1_B.c[3];
      c01_car1_B.deltax = c01_car1_B.In1_o.list[c01_car1_P.carid_Value].s[1] -
        c01_car1_B.dist;
      c01_car1_B.ddd_tmp = c01_car1_B.In1_o.list[c01_car1_P.carid_Value].s[0] -
        c01_car1_B.Min;
      c01_car1_B.ddd = ((1.0F - c01_car1_B.ddd_tmp * c01_car1_B.ddd) - (6.0F *
        c01_car1_B.c[1] * c01_car1_B.b_dx + c01_car1_B.sddv_c) *
                        c01_car1_B.deltax) * 2.0F;
      if (std::abs(c01_car1_B.ddd) < 0.001) {
        exitg1 = true;
      } else {
        c01_car1_B.deltax = -((((3.0F * c01_car1_B.c[1] * c01_car1_B.b_dx +
          c01_car1_B.sddv_c) * c01_car1_B.b_dx + c01_car1_B.c[5]) *
          c01_car1_B.deltax + c01_car1_B.ddd_tmp * c01_car1_B.sdv[0]) * -2.0F) /
          c01_car1_B.ddd;
        c01_car1_B.cv_u_saturated += c01_car1_B.deltax;
        if (std::abs(c01_car1_B.deltax) < 0.001) {
          exitg1 = true;
        } else {
          c01_car1_B.i++;
        }
      }
    }

    if (c01_car1_B.cv_u_saturated < c01_car1_B.dmin) {
      c01_car1_B.cv_u_saturated = c01_car1_B.dx;
    } else if (c01_car1_B.cv_u_saturated > c01_car1_B.dmin + c01_car1_B.x12) {
      c01_car1_B.cv_u_saturated = c01_car1_B.dx;
    }

    // MATLAB Function: '<S8>/Lead Localisation' incorporates:
    //   Bias: '<S8>/Bias'
    //   BusCreator generated from: '<S8>/Lead Localisation'
    //   MATLAB Function: '<S8>/Ego Localisation'

    c01_car1_B.Min = (rtInfF);
    c01_car1_B.b_dx = 0.0F;
    for (c01_car1_B.bidx1 = 0; c01_car1_B.bidx1 < 2; c01_car1_B.bidx1++) {
      if (c01_car1_B.bidx1 + 1 != static_cast<uint8_T>(c01_car1_B.lap)) {
        c01_car1_B.dist = c01_car1_B.In1_o.list[c01_car1_B.bidx1].s[0];
        c01_car1_B.Add3 = c01_car1_B.In1_o.list[c01_car1_B.bidx1].s[1];
        if (c01_car1_B.rtb_BusConversion_InsertedFor_g > 0U) {
          c01_car1_B.u = c01_car1_B.rtb_BusConversion_InsertedFor_g;
          if (c01_car1_B.rtb_BusConversion_InsertedFor_g > 2147483647U) {
            c01_car1_B.u = 2147483647U;
          }

          c01_car1_B.n = static_cast<int32_T>(c01_car1_B.u);
          c01_car1_B.dmin = (rtInfF);
          c01_car1_B.imin2 = -1;
          std::memset(&c01_car1_B.d[0], 0, 200U * sizeof(real32_T));
          for (c01_car1_B.i = 0; c01_car1_B.i < c01_car1_B.n; c01_car1_B.i++) {
            c01_car1_B.x12 = c01_car1_B.msg.points[3 * c01_car1_B.i + 1] -
              c01_car1_B.dist;
            c01_car1_B.dx = c01_car1_B.msg.points[3 * c01_car1_B.i + 2] -
              c01_car1_B.Add3;
            c01_car1_B.x12 = c01_car1_B.x12 * c01_car1_B.x12 + c01_car1_B.dx *
              c01_car1_B.dx;
            c01_car1_B.d[c01_car1_B.i] = c01_car1_B.x12;
            if (c01_car1_B.x12 < c01_car1_B.dmin) {
              c01_car1_B.dmin = c01_car1_B.x12;
              c01_car1_B.imin2 = c01_car1_B.i;
            }
          }

          c01_car1_B.iprev = c01_car1_B.imin2;
          if (c01_car1_B.imin2 + 1 > 2147483646) {
            c01_car1_B.i = MAX_int32_T;
          } else {
            c01_car1_B.i = c01_car1_B.imin2 + 2;
          }

          if (c01_car1_B.b_varargout_1) {
            if (c01_car1_B.imin2 < 1) {
              c01_car1_B.iprev = static_cast<int32_T>(c01_car1_B.u) - 1;
            }

            if (c01_car1_B.i > static_cast<int32_T>(c01_car1_B.u)) {
              c01_car1_B.i = 2;
            }
          }

          if ((c01_car1_B.iprev >= 1) && (c01_car1_B.iprev <=
               static_cast<int32_T>(c01_car1_B.u))) {
            if (c01_car1_B.i > static_cast<int32_T>(c01_car1_B.u)) {
              c01_car1_B.i = c01_car1_B.imin2 + 1;
              c01_car1_B.imin2 = c01_car1_B.iprev - 1;
            } else if (c01_car1_B.d[c01_car1_B.iprev - 1] <
                       c01_car1_B.d[c01_car1_B.i - 1]) {
              c01_car1_B.i = c01_car1_B.imin2 + 1;
              c01_car1_B.imin2 = c01_car1_B.iprev - 1;
            }
          }

          c01_car1_B.iprev = (c01_car1_B.i - 1) * 3;
          c01_car1_B.i = 3 * c01_car1_B.imin2 + 1;
          c01_car1_B.d12[0] = c01_car1_B.msg.points[c01_car1_B.iprev + 1] -
            c01_car1_B.msg.points[c01_car1_B.i];
          c01_car1_B.n = 3 * c01_car1_B.imin2 + 2;
          c01_car1_B.d12[1] = c01_car1_B.msg.points[c01_car1_B.iprev + 2] -
            c01_car1_B.msg.points[c01_car1_B.n];
          c01_car1_B.dmin = c01_car1_B.msg.points[3 * c01_car1_B.imin2];
          c01_car1_B.x12 = c01_car1_B.msg.points[c01_car1_B.iprev] -
            c01_car1_B.dmin;
          if (c01_car1_B.b_varargout_1) {
            c01_car1_B.iprev = (static_cast<int32_T>
                                (c01_car1_B.rtb_BusConversion_InsertedFor_g) - 1)
              * 3;
            if (c01_car1_B.x12 > c01_car1_B.msg.points[c01_car1_B.iprev]) {
              c01_car1_B.x12 -= c01_car1_B.msg.points[c01_car1_B.iprev];
            } else if (c01_car1_B.x12 < 0.0F) {
              c01_car1_B.x12 += c01_car1_B.msg.points[c01_car1_B.iprev];
            }
          }

          c01_car1_B.dx = ((c01_car1_B.dist - c01_car1_B.msg.points[c01_car1_B.i])
                           * c01_car1_B.d12[0] + (c01_car1_B.Add3 -
            c01_car1_B.msg.points[c01_car1_B.n]) * c01_car1_B.d12[1]) *
            c01_car1_B.x12 / (c01_car1_B.d12[0] * c01_car1_B.d12[0] +
                              c01_car1_B.d12[1] * c01_car1_B.d12[1]);
          if (c01_car1_B.dx < 0.0F) {
            c01_car1_B.dx -= c01_car1_B.dx;
          } else if (c01_car1_B.dx > c01_car1_B.x12) {
            c01_car1_B.dx = c01_car1_B.x12;
          }

          c01_car1_B.dx += c01_car1_B.dmin;
          c01_car1_B.wx = c01_car1_B.dx;
          c01_car1_B.i = 0;
          exitg1 = false;
          while ((!exitg1) && (c01_car1_B.i < 3)) {
            for (c01_car1_B.iprev = 0; c01_car1_B.iprev < 200; c01_car1_B.iprev
                 ++) {
              c01_car1_B.d[c01_car1_B.iprev] = c01_car1_B.msg.points[3 *
                c01_car1_B.iprev];
            }

            c01_car1_mbc_ppval(c01_car1_B.rtb_BusConversion_InsertedFor_g,
                               c01_car1_B.d, c01_car1_B.msg.coefs, c01_car1_B.wx,
                               c01_car1_B.imin2 + 1, c01_car1_B.d12,
                               c01_car1_B.sdv, c01_car1_B.sddv,
                               &c01_car1_B.iprev);
            c01_car1_B.deltax = c01_car1_B.dist - c01_car1_B.d12[0];
            c01_car1_B.ddd_tmp = c01_car1_B.Add3 - c01_car1_B.d12[1];
            c01_car1_B.ddd = ((1.0F - c01_car1_B.deltax * c01_car1_B.sddv[0]) -
                              c01_car1_B.ddd_tmp * c01_car1_B.sddv[1]) * 2.0F;
            if (std::abs(c01_car1_B.ddd) < 0.001) {
              exitg1 = true;
            } else {
              c01_car1_B.deltax = -((c01_car1_B.deltax * c01_car1_B.sdv[0] +
                c01_car1_B.ddd_tmp * c01_car1_B.sdv[1]) * -2.0F) /
                c01_car1_B.ddd;
              c01_car1_B.wx += c01_car1_B.deltax;
              if (std::abs(c01_car1_B.deltax) < 0.001) {
                exitg1 = true;
              } else {
                c01_car1_B.i++;
              }
            }
          }

          if (c01_car1_B.wx < c01_car1_B.dmin) {
            c01_car1_B.wx = c01_car1_B.dx;
          } else if (c01_car1_B.wx > c01_car1_B.dmin + c01_car1_B.x12) {
            c01_car1_B.wx = c01_car1_B.dx;
          }

          for (c01_car1_B.iprev = 0; c01_car1_B.iprev < 200; c01_car1_B.iprev++)
          {
            c01_car1_B.d[c01_car1_B.iprev] = c01_car1_B.msg.points[3 *
              c01_car1_B.iprev];
          }

          c01_car1_mbc_ppval(c01_car1_B.rtb_BusConversion_InsertedFor_g,
                             c01_car1_B.d, c01_car1_B.msg.coefs, c01_car1_B.wx,
                             c01_car1_B.imin2 + 1, c01_car1_B.d12,
                             c01_car1_B.sdv, c01_car1_B.sddv, &c01_car1_B.iprev);
          c01_car1_B.w[0] = c01_car1_B.wx;
          c01_car1_B.w[2] = c01_car1_B.d12[0];
          c01_car1_B.w[3] = c01_car1_B.d12[1];
        } else {
          for (c01_car1_B.i = 0; c01_car1_B.i < 5; c01_car1_B.i++) {
            c01_car1_B.w[c01_car1_B.i] = 0.0F;
          }
        }

        c01_car1_B.dist = c01_car1_B.w[2] -
          c01_car1_B.In1_o.list[c01_car1_B.bidx1].s[0];
        c01_car1_B.Add3 = c01_car1_B.w[3] -
          c01_car1_B.In1_o.list[c01_car1_B.bidx1].s[1];
        if (std::sqrt(c01_car1_B.dist * c01_car1_B.dist + c01_car1_B.Add3 *
                      c01_car1_B.Add3) <= c01_car1_P.P_lead_eymax) {
          c01_car1_B.dist = c01_car1_B.w[0] - c01_car1_B.cv_u_saturated;
          if (c01_car1_B.b_varargout_1) {
            c01_car1_B.iprev = (static_cast<int32_T>
                                (c01_car1_B.rtb_BusConversion_InsertedFor_g) - 1)
              * 3;
            if (c01_car1_B.dist < -c01_car1_B.msg.points[c01_car1_B.iprev] *
                0.5F) {
              c01_car1_B.dist += c01_car1_B.msg.points[c01_car1_B.iprev];
            } else if (c01_car1_B.dist > c01_car1_B.msg.points[c01_car1_B.iprev]
                       * 0.5F) {
              c01_car1_B.dist -= c01_car1_B.msg.points[c01_car1_B.iprev];
            }
          }

          if (c01_car1_B.msg.vmax < 0.0F) {
            c01_car1_B.dist = -c01_car1_B.dist;
          }

          if ((c01_car1_B.dist >= 0.0F) && (c01_car1_B.dist < c01_car1_B.Min)) {
            c01_car1_B.Min = c01_car1_B.dist;
            c01_car1_B.b_dx = c01_car1_B.In1_o.list[c01_car1_B.bidx1].v;
          }
        }
      }
    }

    // Selector: '<S8>/Select Ego' incorporates:
    //   Constant: '<Root>/carid'
    //   Selector: '<S6>/Selector'

    c01_car1_B.cv_u_saturated = c01_car1_B.In1_o.list[c01_car1_P.carid_Value].v;

    // MATLAB Function: '<S10>/Safe longitudinal distance' incorporates:
    //   Chart: '<S19>/FSM ACC'
    //   Selector: '<S8>/Select Ego'

    c01_car1_B.Add3 = std::abs(c01_car1_B.cv_u_saturated);
    c01_car1_B.dist = static_cast<real32_T>(c01_car1_P.P_cy_delta_Tt *
      c01_car1_P.P_acc_amax_accel) + c01_car1_B.Add3;
    c01_car1_B.x12 = std::abs(c01_car1_B.b_dx);
    c01_car1_B.dmin = std::abs(((static_cast<real32_T>(0.5 *
      c01_car1_P.P_acc_amax_accel * (c01_car1_P.P_cy_delta_Tt *
      c01_car1_P.P_cy_delta_Tt)) + c01_car1_B.Add3 * static_cast<real32_T>
      (c01_car1_P.P_cy_delta_Tt)) + c01_car1_B.dist * c01_car1_B.dist /
      static_cast<real32_T>(2.0 * c01_car1_P.P_acc_amin_brake)) - c01_car1_B.x12
      * c01_car1_B.x12 / static_cast<real32_T>(2.0 * c01_car1_P.P_acc_amax_brake))
      + static_cast<real32_T>(c01_car1_P.P_acc_xmin_anycase);

    // Chart: '<S19>/FSM ACC' incorporates:
    //   MATLAB Function: '<S10>/Safe longitudinal distance'
    //   MATLAB Function: '<S8>/Lead Localisation'

    switch (c01_car1_DW.is_c19_mad_lib) {
     case c01_ca_IN_AdaptiveCruiseControl:
      if (c01_car1_B.Min > c01_car1_B.dmin + static_cast<real32_T>
          (c01_car1_P.P_acc_xmin_accdeac)) {
        c01_car1_DW.is_AdaptiveCruiseControl = c01_car1_IN_NO_ACTIVE_CHILD;
        c01_car1_DW.is_c19_mad_lib = c01_car1_IN_CruiseControl;
      } else if ((c01_car1_B.Min <= c01_car1_B.dmin + static_cast<real32_T>
                  (c01_car1_P.P_acc_xmin_halt)) || (c01_car1_B.msg.type ==
                  c01_car1_P.ManeuverTypeBreakupLaneChange)) {
        c01_car1_DW.is_AdaptiveCruiseControl = c01_car1_IN_NO_ACTIVE_CHILD;
        c01_car1_DW.is_c19_mad_lib = c01_car1_IN_Halt;
      } else {
        switch (c01_car1_DW.is_AdaptiveCruiseControl) {
         case c01_car1_IN_BrakingDown:
          if ((c01_car1_B.Min <= (c01_car1_B.dmin + static_cast<real32_T>
                                  (c01_car1_P.P_acc_xon)) + static_cast<real32_T>
               (c01_car1_P.P_p_c_1)) && (c01_car1_B.x12 > 0.15)) {
            c01_car1_DW.is_AdaptiveCruiseControl = c01_car1_IN_HoldDistance;
          } else {
            c01_car1_B.b_dx = (c01_car1_B.msg.vmax - c01_car1_B.b_dx) /
              static_cast<real32_T>(c01_car1_P.P_acc_xactive);
            c01_car1_B.vacc = (c01_car1_B.msg.vmax - ((static_cast<real32_T>
              (c01_car1_P.P_acc_xactive) + c01_car1_B.dmin) +
              static_cast<real32_T>(c01_car1_P.P_acc_xon)) * c01_car1_B.b_dx) +
              c01_car1_B.b_dx * c01_car1_B.Min;
          }
          break;

         case c01_car1_IN_HoldDistance:
          if (c01_car1_B.x12 > std::abs(c01_car1_B.msg.vmax) +
              static_cast<real32_T>(c01_car1_P.P_acc_von)) {
            c01_car1_DW.is_AdaptiveCruiseControl = c01_car1_IN_KeepManeuverVmax;
          } else {
            c01_car1_B.vacc = c01_car1_B.b_dx;
          }
          break;

         default:
          // case IN_KeepManeuverVmax:
          if (c01_car1_B.x12 < std::abs(c01_car1_B.msg.vmax) - 0.1F) {
            c01_car1_DW.is_AdaptiveCruiseControl = c01_car1_IN_BrakingDown;
          } else {
            c01_car1_B.vacc = c01_car1_B.msg.vmax;
          }
          break;
        }
      }
      break;

     case c01_car1_IN_CruiseControl:
      if (c01_car1_B.msg.type == c01_car1_P.ManeuverTypeBreakupLaneChange) {
        c01_car1_DW.is_c19_mad_lib = c01_car1_IN_Halt;
      } else {
        if (c01_car1_B.Min <= c01_car1_B.dmin + static_cast<real32_T>
            (c01_car1_P.P_acc_xactive)) {
          if (((c01_car1_B.msg.vmax > 0.0F) && (c01_car1_B.b_dx > 0.0F)) ||
              ((c01_car1_B.msg.vmax < 0.0F) && (c01_car1_B.b_dx < 0.0F)) ||
              (c01_car1_B.x12 < 0.1)) {
            c01_car1_B.b_varargout_1 = (c01_car1_B.x12 < std::abs
              (c01_car1_B.msg.vmax));
          } else {
            c01_car1_B.b_varargout_1 = false;
          }
        } else {
          c01_car1_B.b_varargout_1 = false;
        }

        if (c01_car1_B.b_varargout_1) {
          c01_car1_DW.is_c19_mad_lib = c01_ca_IN_AdaptiveCruiseControl;
          c01_car1_DW.is_AdaptiveCruiseControl = c01_car1_IN_BrakingDown;
        } else if (((c01_car1_B.Min <= c01_car1_B.dmin) || (c01_car1_B.Min <=
                     c01_car1_P.P_emerg_xmin)) && (((c01_car1_B.msg.vmax > 0.0F)
          && (c01_car1_B.b_dx < 0.0F)) || ((c01_car1_B.msg.vmax < 0.0F) &&
                     (c01_car1_B.b_dx > 0.0F))) && (c01_car1_B.x12 > 0.2)) {
          c01_car1_DW.is_c19_mad_lib = c01__IN_FrontCollisionAvoidance;
          c01_car1_DW.is_FrontCollisionAvoidance = c01_car1_IN_Init;
        } else {
          c01_car1_B.vacc = c01_car1_B.msg.vmax;
        }
      }
      break;

     case c01__IN_FrontCollisionAvoidance:
      switch (c01_car1_DW.is_FrontCollisionAvoidance) {
       case c01_car1_IN_BrakingDownBackward:
        if (std::abs(c01_car1_B.vacc) < 0.1) {
          c01_car1_DW.is_FrontCollisionAvoidance = c01_car1_IN_Stop;
        } else {
          c01_car1_B.vacc += static_cast<real32_T>(c01_car1_P.P_acc_emerg_decel *
            c01_car1_P.P_dt);
        }
        break;

       case c01_car1_IN_BrakingDownForward:
        if (std::abs(c01_car1_B.vacc) < 0.1) {
          c01_car1_DW.is_FrontCollisionAvoidance = c01_car1_IN_Stop;
        } else {
          c01_car1_B.vacc += static_cast<real32_T>(-c01_car1_P.P_acc_emerg_decel
            * c01_car1_P.P_dt);
        }
        break;

       case c01_car1_IN_Init:
        if (c01_car1_B.vacc > 0.0F) {
          c01_car1_DW.is_FrontCollisionAvoidance =
            c01_car1_IN_BrakingDownForward;
        } else if (c01_car1_B.vacc < 0.0F) {
          c01_car1_DW.is_FrontCollisionAvoidance =
            c01_car1_IN_BrakingDownBackward;
        }
        break;

       default:
        // case IN_Stop:
        if ((std::abs(c01_car1_B.msg.vmax) > 0.0F) && (c01_car1_B.msg.type ==
             c01_car1_P.ManeuverTypeLaneChange)) {
          c01_car1_DW.is_FrontCollisionAvoidance = c01_car1_IN_NO_ACTIVE_CHILD;
          c01_car1_DW.is_c19_mad_lib = c01_car1_IN_CruiseControl;
        } else {
          c01_car1_B.vacc = 0.0F;
        }
        break;
      }
      break;

     default:
      // case IN_Halt:
      if ((c01_car1_B.Min > c01_car1_B.dmin + static_cast<real32_T>
           (c01_car1_P.P_cc_xactive)) && (c01_car1_B.msg.type !=
           c01_car1_P.ManeuverTypeBreakupLaneChange)) {
        c01_car1_DW.is_c19_mad_lib = c01_car1_IN_CruiseControl;
      } else {
        c01_car1_B.vacc = 0.0F;
      }
      break;
    }

    // Outputs for Enabled SubSystem: '<S6>/Position Control ' incorporates:
    //   EnablePort: '<S14>/Enable'

    if (c01_car1_B.msg.type == c01_car1_P.ManeuverTypePark) {
      if (!c01_car1_DW.PositionControl_MODE) {
        // SystemReset for Atomic SubSystem: '<S14>/Feed-Forward Control'
        // InitializeConditions for DiscreteIntegrator: '<S27>/int1'
        c01_car1_DW.int1_DSTATE = c01_car1_P.int1_IC;

        // SystemReset for MATLAB Function: '<S24>/poly5_ff'
        c01_car1_DW.c_not_empty = false;

        // End of SystemReset for SubSystem: '<S14>/Feed-Forward Control'
        c01_car1_DW.PositionControl_MODE = true;
      }

      // Outputs for Atomic SubSystem: '<S14>/Feed-Forward Control'
      // MATLAB Function: '<S24>/poly5_ff' incorporates:
      //   Delay: '<S6>/Delay'
      //   DiscreteIntegrator: '<S27>/int1'

      c01_car1_B.Min = c01_car1_DW.int1_DSTATE;
      if ((!c01_car1_DW.c_not_empty) || (c01_car1_DW.int1_DSTATE <
           2.22044605E-16F)) {
        c01_car1_DW.te = 15.0F * c01_car1_B.msg.xref / (8.0F * c01_car1_B.vacc);
        c01_car1_DW.c[0] = 65536.0F * c01_car1_rt_powf_snf(c01_car1_B.vacc, 5.0F)
          / (253125.0F * c01_car1_rt_powf_snf(c01_car1_B.msg.xref, 4.0F));
        c01_car1_DW.c[1] = -(4096.0F * c01_car1_rt_powf_snf(c01_car1_B.vacc,
          4.0F)) / (3375.0F * c01_car1_rt_powf_snf(c01_car1_B.msg.xref, 3.0F));
        c01_car1_DW.c[2] = 1024.0F * c01_car1_rt_powf_snf(c01_car1_B.vacc, 3.0F)
          / (c01_car1_B.msg.xref * c01_car1_B.msg.xref * 675.0F);
        c01_car1_DW.c[3] = 0.0F;
        c01_car1_DW.c[4] = 0.0F;
        c01_car1_DW.c[5] = c01_car1_DW.Delay_DSTATE;
        c01_car1_DW.c_not_empty = true;
        c01_car1_B.cd1[0] = 0.0F;
        c01_car1_B.cd1[1] = 5.0F * c01_car1_DW.c[0];
        c01_car1_B.cd1[2] = 4.0F * c01_car1_DW.c[1];
        c01_car1_B.cd1[3] = 3.0F * c01_car1_DW.c[2];
        c01_car1_B.cd1[4] = 0.0F;
        c01_car1_B.cd1[5] = 0.0F;
        c01_car1_B.cd2[0] = 0.0F;
        c01_car1_B.cd2[1] = 0.0F;
        c01_car1_B.cd2[2] = 4.0F * c01_car1_B.cd1[1];
        c01_car1_B.cd2[3] = 3.0F * c01_car1_B.cd1[2];
        c01_car1_B.cd2[4] = 2.0F * c01_car1_B.cd1[3];
        c01_car1_B.cd2[5] = 0.0F;
        c01_car1_B.a_tmp = c01_car1_P.poly5_ff_P_cv_kr *
          c01_car1_P.poly5_ff_P_p_k;
        c01_car1_B.a_k = c01_car1_P.P_cv_Ti * c01_car1_P.P_p_T
          * c01_car1_P.P_p_Tt / c01_car1_B.a_tmp;
        c01_car1_B.b_a = (c01_car1_P.P_p_T + c01_car1_P.P_p_Tt) *
          c01_car1_P.P_cv_Ti / c01_car1_B.a_tmp;
        c01_car1_B.a_tmp = (1.0 / c01_car1_B.a_tmp + 1.0) * c01_car1_P.P_cv_Ti;
        c01_car1_B.Add3 = static_cast<real32_T>(c01_car1_B.a_k) * 0.0F;
        c01_car1_B.a[0] = c01_car1_B.Add3;
        c01_car1_B.a[1] = c01_car1_B.Add3;
        c01_car1_B.a[2] = c01_car1_B.Add3;
        c01_car1_B.a[3] = 3.0F * c01_car1_B.cd2[2] * static_cast<real32_T>
          (c01_car1_B.a_k);
        c01_car1_B.a[4] = 2.0F * c01_car1_B.cd2[3] * static_cast<real32_T>
          (c01_car1_B.a_k);
        c01_car1_B.a[5] = static_cast<real32_T>(c01_car1_B.a_k) *
          c01_car1_B.cd2[4];
        for (c01_car1_B.lap = 0; c01_car1_B.lap <= 0; c01_car1_B.lap += 4) {
          tmp = _mm_loadu_ps(&c01_car1_B.cd2[c01_car1_B.lap]);
          tmp_0 = _mm_loadu_ps(&c01_car1_B.a[c01_car1_B.lap]);
          tmp_1 = _mm_loadu_ps(&c01_car1_B.cd1[c01_car1_B.lap]);
          tmp_2 = _mm_loadu_ps(&c01_car1_DW.c[c01_car1_B.lap]);
          _mm_storeu_ps(&c01_car1_DW.cff[c01_car1_B.lap], _mm_add_ps(_mm_add_ps
            (_mm_add_ps(_mm_mul_ps(_mm_set1_ps(static_cast<real32_T>
            (c01_car1_B.b_a)), tmp), tmp_0), _mm_mul_ps(_mm_set1_ps(static_cast<
            real32_T>(c01_car1_B.a_tmp)), tmp_1)), tmp_2));
        }

        for (c01_car1_B.lap = 4; c01_car1_B.lap < 6; c01_car1_B.lap++) {
          c01_car1_DW.cff[c01_car1_B.lap] = ((static_cast<real32_T>
            (c01_car1_B.b_a) * c01_car1_B.cd2[c01_car1_B.lap] +
            c01_car1_B.a[c01_car1_B.lap]) + static_cast<real32_T>
            (c01_car1_B.a_tmp) * c01_car1_B.cd1[c01_car1_B.lap]) +
            c01_car1_DW.c[c01_car1_B.lap];
        }
      }

      if (c01_car1_DW.int1_DSTATE > c01_car1_DW.te) {
        c01_car1_B.Min = c01_car1_DW.te;
      }

      c01_car1_B.b_dx = c01_car1_DW.c[0];
      c01_car1_B.dist = c01_car1_DW.cff[0];
      for (c01_car1_B.lap = 0; c01_car1_B.lap < 5; c01_car1_B.lap++) {
        c01_car1_B.b_dx = c01_car1_B.Min * c01_car1_B.b_dx +
          c01_car1_DW.c[c01_car1_B.lap + 1];
        c01_car1_B.dist = c01_car1_B.Min * c01_car1_B.dist +
          c01_car1_DW.cff[c01_car1_B.lap + 1];
      }

      // Outputs for Enabled SubSystem: '<S24>/Gvp1' incorporates:
      //   EnablePort: '<S25>/Enable'

      if (c01_car1_B.Min < c01_car1_DW.te) {
        if (!c01_car1_DW.Gvp1_MODE) {
          // InitializeConditions for UnitDelay: '<S25>/Unit Delay1'
          c01_car1_DW.UnitDelay1_DSTATE = c01_car1_P.UnitDelay1_InitialCondition;

          // InitializeConditions for UnitDelay: '<S25>/Unit Delay2'
          c01_car1_DW.UnitDelay2_DSTATE = c01_car1_P.UnitDelay2_InitialCondition;

          // InitializeConditions for UnitDelay: '<S25>/Unit Delay'
          c01_car1_DW.UnitDelay_DSTATE = c01_car1_P.UnitDelay_InitialCondition;
          c01_car1_DW.Gvp1_MODE = true;
        }

        // Switch: '<S25>/Switch' incorporates:
        //   Constant: '<S25>/Constant1'
        //   Sum: '<S25>/Subtract'
        //   UnitDelay: '<S25>/Unit Delay'
        //   UnitDelay: '<S25>/Unit Delay2'

        if (c01_car1_DW.UnitDelay2_DSTATE) {
          c01_car1_B.Min = c01_car1_P.Constant1_Value_os;
        } else {
          c01_car1_B.Min = c01_car1_B.dist - c01_car1_DW.UnitDelay_DSTATE;
        }

        // Gain: '<S25>/Gain1' incorporates:
        //   Gain: '<S25>/Gain'
        //   Gain: '<S25>/Gain2'
        //   Sum: '<S25>/Add'
        //   Switch: '<S25>/Switch'
        //   UnitDelay: '<S25>/Unit Delay1'

        c01_car1_B.Gain1 = (c01_car1_P.Gain_Gain * c01_car1_DW.UnitDelay1_DSTATE
                            + c01_car1_P.Gain2_Gain * c01_car1_B.Min) *
          c01_car1_P.Gain1_Gain;

        // Update for UnitDelay: '<S25>/Unit Delay1'
        c01_car1_DW.UnitDelay1_DSTATE = c01_car1_B.Gain1;

        // Update for UnitDelay: '<S25>/Unit Delay2' incorporates:
        //   Constant: '<S25>/Constant'

        c01_car1_DW.UnitDelay2_DSTATE = c01_car1_P.Constant_Value_k3;

        // Update for UnitDelay: '<S25>/Unit Delay'
        c01_car1_DW.UnitDelay_DSTATE = c01_car1_B.dist;
      } else if (c01_car1_DW.Gvp1_MODE) {
        // Disable for Gain: '<S25>/Gain1' incorporates:
        //   Outport: '<S25>/uvp'

        c01_car1_B.Gain1 = c01_car1_P.uvp_Y0;
        c01_car1_DW.Gvp1_MODE = false;
      }

      // End of Outputs for SubSystem: '<S24>/Gvp1'

      // Update for DiscreteIntegrator: '<S27>/int1' incorporates:
      //   Constant: '<S27>/Constant1'
      //   MATLAB Function: '<S24>/poly5_ff'

      c01_car1_DW.int1_DSTATE += c01_car1_P.int1_gainval *
        c01_car1_P.Constant1_Value_h;

      // End of Outputs for SubSystem: '<S14>/Feed-Forward Control'

      // ManualSwitch: '<S14>/Manual Switch' incorporates:
      //   Constant: '<S14>/Constant'

      if (c01_car1_P.ManualSwitch_CurrentSetting == 1) {
        c01_car1_B.Min = c01_car1_P.Constant_Value_jy;
      } else {
        c01_car1_B.Min = c01_car1_B.Gain1;
      }

      // Sum: '<S14>/Manipulation Signal' incorporates:
      //   Delay: '<S6>/Delay'
      //   Gain: '<S14>/Feed-Back Control'
      //   ManualSwitch: '<S14>/Manual Switch'
      //   Sum: '<S14>/Add'

      c01_car1_B.Saturation = (c01_car1_B.b_dx - c01_car1_DW.Delay_DSTATE) *
        c01_car1_P.P_cx_k + c01_car1_B.Min;

      // Saturate: '<S14>/Saturation'
      if (c01_car1_B.Saturation > c01_car1_P.Saturation_UpperSat) {
        // Sum: '<S14>/Manipulation Signal' incorporates:
        //   Saturate: '<S14>/Saturation'

        c01_car1_B.Saturation = c01_car1_P.Saturation_UpperSat;
      } else if (c01_car1_B.Saturation < c01_car1_P.Saturation_LowerSat) {
        // Sum: '<S14>/Manipulation Signal' incorporates:
        //   Saturate: '<S14>/Saturation'

        c01_car1_B.Saturation = c01_car1_P.Saturation_LowerSat;
      }

      // End of Saturate: '<S14>/Saturation'

      // Abs: '<S9>/Abs1' incorporates:
      //   Switch: '<S6>/Switch'

      c01_car1_B.b_dx = std::abs(c01_car1_B.vacc);

      // Abs: '<S9>/Abs' incorporates:
      //   Switch: '<S6>/Switch'

      c01_car1_B.dist = std::abs(c01_car1_B.Saturation);

      // MinMax: '<S9>/Min' incorporates:
      //   Switch: '<S6>/Switch'

      c01_car1_B.Min = std::fmin(c01_car1_B.dist, c01_car1_B.b_dx);

      // Switch: '<S9>/Switch' incorporates:
      //   Gain: '<S9>/Gain'
      //   Logic: '<S9>/OR'
      //   RelationalOperator: '<S9>/Relational Operator'
      //   RelationalOperator: '<S9>/Relational Operator1'
      //   Switch: '<S6>/Switch'
      //   Switch: '<S9>/Switch1'

      if ((c01_car1_B.dist == c01_car1_B.Min) || (c01_car1_B.b_dx ==
           c01_car1_B.Min)) {
        // Switch: '<S9>/Switch1' incorporates:
        //   Constant: '<S9>/Constant'
        //   Constant: '<S9>/Constant1'
        //   RelationalOperator: '<S9>/Relational Operator2'

        if (c01_car1_B.Min <= c01_car1_P.Constant1_Value) {
          c01_car1_B.Min = c01_car1_P.Constant_Value_i;
        }
      } else {
        c01_car1_B.Min *= c01_car1_P.Gain_Gain_f;
      }

      // End of Switch: '<S9>/Switch'
    } else {
      if (c01_car1_DW.PositionControl_MODE) {
        // Disable for Atomic SubSystem: '<S14>/Feed-Forward Control'
        // Disable for Enabled SubSystem: '<S24>/Gvp1'
        if (c01_car1_DW.Gvp1_MODE) {
          // Disable for Gain: '<S25>/Gain1' incorporates:
          //   Outport: '<S25>/uvp'

          c01_car1_B.Gain1 = c01_car1_P.uvp_Y0;
          c01_car1_DW.Gvp1_MODE = false;
        }

        // End of Disable for SubSystem: '<S24>/Gvp1'
        // End of Disable for SubSystem: '<S14>/Feed-Forward Control'
        c01_car1_DW.PositionControl_MODE = false;
      }

      // Switch: '<S6>/Switch'
      c01_car1_B.Min = c01_car1_B.vacc;
    }

    // End of Outputs for SubSystem: '<S6>/Position Control '

    // Outputs for Atomic SubSystem: '<S6>/Reference Path'
    // MATLAB Function: '<S15>/Target Course' incorporates:
    //   BusCreator generated from: '<S15>/Target Course'
    //   Constant: '<Root>/carid'
    //   Constant: '<S11>/Constant'
    //   MATLAB Function: '<S24>/poly5_ff'
    //   RelationalOperator: '<S11>/Compare'
    //   Selector: '<S6>/Selector'

    c01_car1_B.dist = c01_car1_B.In1_o.list[c01_car1_P.carid_Value].s[0];
    c01_car1_B.Add3 = c01_car1_B.In1_o.list[c01_car1_P.carid_Value].s[1];
    if (c01_car1_B.msg.breakslen > 0U) {
      c01_car1_B.u = c01_car1_B.msg.breakslen;
      if (c01_car1_B.msg.breakslen > 2147483647U) {
        c01_car1_B.u = 2147483647U;
      }

      c01_car1_B.n = static_cast<int32_T>(c01_car1_B.u);
      c01_car1_B.dmin = (rtInfF);
      c01_car1_B.imin2 = -1;
      std::memset(&c01_car1_B.d[0], 0, 200U * sizeof(real32_T));
      for (c01_car1_B.i = 0; c01_car1_B.i < c01_car1_B.n; c01_car1_B.i++) {
        c01_car1_B.x12 = c01_car1_B.msg.points[3 * c01_car1_B.i + 1] -
          c01_car1_B.dist;
        c01_car1_B.dx = c01_car1_B.msg.points[3 * c01_car1_B.i + 2] -
          c01_car1_B.Add3;
        c01_car1_B.x12 = c01_car1_B.x12 * c01_car1_B.x12 + c01_car1_B.dx *
          c01_car1_B.dx;
        c01_car1_B.d[c01_car1_B.i] = c01_car1_B.x12;
        if (c01_car1_B.x12 < c01_car1_B.dmin) {
          c01_car1_B.dmin = c01_car1_B.x12;
          c01_car1_B.imin2 = c01_car1_B.i;
        }
      }

      c01_car1_B.iprev = c01_car1_B.imin2;
      if (c01_car1_B.imin2 + 1 > 2147483646) {
        c01_car1_B.i = MAX_int32_T;
      } else {
        c01_car1_B.i = c01_car1_B.imin2 + 2;
      }

      if (c01_car1_B.msg.periodic) {
        if (c01_car1_B.imin2 < 1) {
          c01_car1_B.iprev = static_cast<int32_T>(c01_car1_B.u) - 1;
        }

        if (c01_car1_B.i > static_cast<int32_T>(c01_car1_B.u)) {
          c01_car1_B.i = 2;
        }
      }

      if ((c01_car1_B.iprev >= 1) && (c01_car1_B.iprev <= static_cast<int32_T>
           (c01_car1_B.u))) {
        if (c01_car1_B.i > static_cast<int32_T>(c01_car1_B.u)) {
          c01_car1_B.i = c01_car1_B.imin2 + 1;
          c01_car1_B.imin2 = c01_car1_B.iprev - 1;
        } else if (c01_car1_B.d[c01_car1_B.iprev - 1] <
                   c01_car1_B.d[c01_car1_B.i - 1]) {
          c01_car1_B.i = c01_car1_B.imin2 + 1;
          c01_car1_B.imin2 = c01_car1_B.iprev - 1;
        }
      }

      c01_car1_B.iprev = (c01_car1_B.i - 1) * 3;
      c01_car1_B.i = 3 * c01_car1_B.imin2 + 1;
      c01_car1_B.d12[0] = c01_car1_B.msg.points[c01_car1_B.iprev + 1] -
        c01_car1_B.msg.points[c01_car1_B.i];
      c01_car1_B.n = 3 * c01_car1_B.imin2 + 2;
      c01_car1_B.d12[1] = c01_car1_B.msg.points[c01_car1_B.iprev + 2] -
        c01_car1_B.msg.points[c01_car1_B.n];
      c01_car1_B.dmin = c01_car1_B.msg.points[3 * c01_car1_B.imin2];
      c01_car1_B.x12 = c01_car1_B.msg.points[c01_car1_B.iprev] - c01_car1_B.dmin;
      if (c01_car1_B.msg.periodic) {
        if (c01_car1_B.x12 > c01_car1_B.msg.points[(static_cast<int32_T>
             (c01_car1_B.msg.breakslen) - 1) * 3]) {
          c01_car1_B.x12 -= c01_car1_B.msg.points[(static_cast<int32_T>
            (c01_car1_B.msg.breakslen) - 1) * 3];
        } else if (c01_car1_B.x12 < 0.0F) {
          c01_car1_B.x12 += c01_car1_B.msg.points[(static_cast<int32_T>
            (c01_car1_B.msg.breakslen) - 1) * 3];
        }
      }

      c01_car1_B.dx = ((c01_car1_B.dist - c01_car1_B.msg.points[c01_car1_B.i]) *
                       c01_car1_B.d12[0] + (c01_car1_B.Add3 -
        c01_car1_B.msg.points[c01_car1_B.n]) * c01_car1_B.d12[1]) *
        c01_car1_B.x12 / (c01_car1_B.d12[0] * c01_car1_B.d12[0] +
                          c01_car1_B.d12[1] * c01_car1_B.d12[1]);
      if (c01_car1_B.dx < 0.0F) {
        c01_car1_B.dx -= c01_car1_B.dx;
      } else if (c01_car1_B.dx > c01_car1_B.x12) {
        c01_car1_B.dx = c01_car1_B.x12;
      }

      c01_car1_B.dx += c01_car1_B.dmin;
      c01_car1_B.wx = c01_car1_B.dx;
      c01_car1_B.i = 0;
      exitg1 = false;
      while ((!exitg1) && (c01_car1_B.i < 3)) {
        for (c01_car1_B.lap = 0; c01_car1_B.lap < 200; c01_car1_B.lap++) {
          c01_car1_B.d[c01_car1_B.lap] = c01_car1_B.msg.points[3 *
            c01_car1_B.lap];
        }

        c01_car1_mbc_ppval(c01_car1_B.msg.breakslen, c01_car1_B.d,
                           c01_car1_B.msg.coefs, c01_car1_B.wx, c01_car1_B.imin2
                           + 1, c01_car1_B.d12, c01_car1_B.sdv, c01_car1_B.sddv,
                           &c01_car1_B.iprev);
        c01_car1_B.deltax = c01_car1_B.dist - c01_car1_B.d12[0];
        c01_car1_B.ddd_tmp = c01_car1_B.Add3 - c01_car1_B.d12[1];
        c01_car1_B.ddd = ((1.0F - c01_car1_B.deltax * c01_car1_B.sddv[0]) -
                          c01_car1_B.ddd_tmp * c01_car1_B.sddv[1]) * 2.0F;
        if (std::abs(c01_car1_B.ddd) < 0.001) {
          exitg1 = true;
        } else {
          c01_car1_B.deltax = -((c01_car1_B.deltax * c01_car1_B.sdv[0] +
            c01_car1_B.ddd_tmp * c01_car1_B.sdv[1]) * -2.0F) / c01_car1_B.ddd;
          c01_car1_B.wx += c01_car1_B.deltax;
          if (std::abs(c01_car1_B.deltax) < 0.001) {
            exitg1 = true;
          } else {
            c01_car1_B.i++;
          }
        }
      }

      if (c01_car1_B.wx < c01_car1_B.dmin) {
        c01_car1_B.wx = c01_car1_B.dx;
      } else if (c01_car1_B.wx > c01_car1_B.dmin + c01_car1_B.x12) {
        c01_car1_B.wx = c01_car1_B.dx;
      }

      for (c01_car1_B.lap = 0; c01_car1_B.lap < 200; c01_car1_B.lap++) {
        c01_car1_B.d[c01_car1_B.lap] = c01_car1_B.msg.points[3 * c01_car1_B.lap];
      }

      c01_car1_mbc_ppval(c01_car1_B.msg.breakslen, c01_car1_B.d,
                         c01_car1_B.msg.coefs, c01_car1_B.wx, c01_car1_B.imin2 +
                         1, c01_car1_B.d12, c01_car1_B.sdv, c01_car1_B.sddv,
                         &c01_car1_B.iprev);
      c01_car1_B.b_dx = c01_car1_B.Min * static_cast<real32_T>
        (c01_car1_P.P_cy_delta_Tt) + c01_car1_B.wx;
      if (c01_car1_B.msg.periodic) {
        if (c01_car1_B.b_dx > c01_car1_B.msg.points[(static_cast<int32_T>
             (c01_car1_B.msg.breakslen) - 1) * 3]) {
          c01_car1_B.b_dx -= c01_car1_B.msg.points[(static_cast<int32_T>
            (c01_car1_B.msg.breakslen) - 1) * 3];
        } else if (c01_car1_B.wx < 0.0F) {
          c01_car1_B.b_dx += c01_car1_B.msg.points[(static_cast<int32_T>
            (c01_car1_B.msg.breakslen) - 1) * 3];
        }
      }

      c01_car1_B.lap = 0;
      if (c01_car1_B.b_dx > c01_car1_B.msg.points[(static_cast<int32_T>
           (c01_car1_B.msg.breakslen) - 1) * 3]) {
        c01_car1_B.lap = 1;
      }

      c01_car1_B.b_dx -= c01_car1_B.msg.points[(static_cast<int32_T>
        (c01_car1_B.msg.breakslen) - 1) * 3] * static_cast<real32_T>
        (c01_car1_B.lap);
      c01_car1_B.bidx1 = 1;
      c01_car1_B.u = c01_car1_B.msg.breakslen;
      if (c01_car1_B.msg.breakslen > 2147483647U) {
        c01_car1_B.u = 2147483647U;
      }

      c01_car1_B.imin2 = static_cast<int32_T>(c01_car1_B.u);
      while (c01_car1_B.bidx1 < c01_car1_B.imin2 - 1) {
        if ((c01_car1_B.bidx1 < 0) && (c01_car1_B.imin2 < MIN_int32_T
             - c01_car1_B.bidx1)) {
          c01_car1_B.lap = MIN_int32_T;
        } else if ((c01_car1_B.bidx1 > 0) && (c01_car1_B.imin2 > MAX_int32_T
                    - c01_car1_B.bidx1)) {
          c01_car1_B.lap = MAX_int32_T;
        } else {
          c01_car1_B.lap = c01_car1_B.bidx1 + c01_car1_B.imin2;
        }

        c01_car1_B.iprev = static_cast<int32_T>(std::floor(static_cast<real32_T>
          (c01_car1_B.lap) / 2.0F));
        c01_car1_B.lap = (c01_car1_B.iprev - 1) * 3;
        if (c01_car1_B.b_dx >= c01_car1_B.msg.points[c01_car1_B.lap]) {
          c01_car1_B.bidx1 = c01_car1_B.iprev;
        } else if (c01_car1_B.b_dx < c01_car1_B.msg.points[c01_car1_B.lap]) {
          c01_car1_B.imin2 = c01_car1_B.iprev;
        }
      }

      if (c01_car1_B.bidx1 > 1073741823) {
        c01_car1_B.b = MAX_int32_T;
        c01_car1_B.iprev = c01_car1_B.b - 1;
      } else if (c01_car1_B.bidx1 <= -1073741824) {
        c01_car1_B.iprev = MIN_int32_T;
      } else {
        c01_car1_B.b = c01_car1_B.bidx1 << 1;
        c01_car1_B.iprev = c01_car1_B.b - 1;
      }

      for (c01_car1_B.lap = 0; c01_car1_B.lap < 4; c01_car1_B.lap++) {
        c01_car1_B.imin2 = 400 * c01_car1_B.lap + c01_car1_B.iprev;
        c01_car1_B.n = c01_car1_B.lap << 1;
        c01_car1_B.c[c01_car1_B.n] = c01_car1_B.msg.coefs[c01_car1_B.imin2 - 1];
        c01_car1_B.c[c01_car1_B.n + 1] = c01_car1_B.msg.coefs[c01_car1_B.imin2];
      }

      c01_car1_B.b_dx -= c01_car1_B.msg.points[(c01_car1_B.bidx1 - 1) * 3];
      c01_car1_B.sddv_c = 2.0F * c01_car1_B.c[2];
      c01_car1_B.dist = (3.0F * c01_car1_B.c[0] * c01_car1_B.b_dx +
                         c01_car1_B.sddv_c) * c01_car1_B.b_dx + c01_car1_B.c[4];
      c01_car1_B.ddd = 6.0F * c01_car1_B.c[0] * c01_car1_B.b_dx +
        c01_car1_B.sddv_c;
      c01_car1_B.sddv_c = 2.0F * c01_car1_B.c[3];
      c01_car1_B.Add3 = (3.0F * c01_car1_B.c[1] * c01_car1_B.b_dx +
                         c01_car1_B.sddv_c) * c01_car1_B.b_dx + c01_car1_B.c[5];
      c01_car1_B.w[0] = c01_car1_B.wx;
      c01_car1_B.w[1] = c01_car1_rt_atan2f_snf(c01_car1_B.sdv[1],
        c01_car1_B.sdv[0]);
      c01_car1_B.w[2] = c01_car1_B.d12[0];
      c01_car1_B.w[3] = c01_car1_B.d12[1];
      c01_car1_B.w[4] = ((6.0F * c01_car1_B.c[1] * c01_car1_B.b_dx +
                          c01_car1_B.sddv_c) * c01_car1_B.dist - c01_car1_B.ddd *
                         c01_car1_B.Add3) / c01_car1_rt_powf_snf(std::sqrt
        (c01_car1_B.dist * c01_car1_B.dist + c01_car1_B.Add3 * c01_car1_B.Add3),
        3.0F);
    } else {
      for (c01_car1_B.i = 0; c01_car1_B.i < 5; c01_car1_B.i++) {
        c01_car1_B.w[c01_car1_B.i] = 0.0F;
      }
    }

    c01_car1_B.Add3 = c01_car1_B.w[2] -
      c01_car1_B.In1_o.list[c01_car1_P.carid_Value].s[0];
    c01_car1_B.b_dx = c01_car1_B.w[3] -
      c01_car1_B.In1_o.list[c01_car1_P.carid_Value].s[1];
    if (std::sqrt(c01_car1_B.Add3 * c01_car1_B.Add3 + c01_car1_B.b_dx *
                  c01_car1_B.b_dx) > 5.0 * c01_car1_P.TargetCourse_P_p_l) {
      c01_car1_B.w[1] = c01_car1_rt_atan2f_snf(c01_car1_B.b_dx, c01_car1_B.Add3);
      c01_car1_B.w[4] = 0.0F;
    }

    // End of MATLAB Function: '<S15>/Target Course'
    // End of Outputs for SubSystem: '<S6>/Reference Path'

    // Outputs for Atomic SubSystem: '<S6>/Lateral Control'
    // Sum: '<S13>/Add' incorporates:
    //   Constant: '<Root>/carid'
    //   Selector: '<S6>/Selector'

    c01_car1_B.dist = c01_car1_B.In1_o.list[c01_car1_P.carid_Value].psi -
      c01_car1_B.w[1];

    // Switch: '<S13>/Switch' incorporates:
    //   Saturate: '<S13>/Negative case'

    if (c01_car1_B.Min >= c01_car1_P.Switch_Threshold) {
      // Saturate: '<S13>/Positive case'
      if (c01_car1_B.Min > c01_car1_P.Positivecase_UpperSat) {
        c01_car1_B.b_dx = c01_car1_P.Positivecase_UpperSat;
      } else if (c01_car1_B.Min < c01_car1_P.P_cy_v_min) {
        c01_car1_B.b_dx = c01_car1_P.P_cy_v_min;
      } else {
        c01_car1_B.b_dx = c01_car1_B.Min;
      }
    } else if (c01_car1_B.Min > c01_car1_P.Negativecase_UpperSat) {
      // Saturate: '<S13>/Negative case' incorporates:
      //   Saturate: '<S13>/Positive case'

      c01_car1_B.b_dx = c01_car1_P.Negativecase_UpperSat;
    } else if (c01_car1_B.Min < c01_car1_P.Negativecase_LowerSat) {
      // Saturate: '<S13>/Negative case' incorporates:
      //   Saturate: '<S13>/Positive case'

      c01_car1_B.b_dx = c01_car1_P.Negativecase_LowerSat;
    } else {
      // Saturate: '<S13>/Negative case' incorporates:
      //   Saturate: '<S13>/Positive case'

      c01_car1_B.b_dx = c01_car1_B.Min;
    }

    // End of Switch: '<S13>/Switch'

    // Sum: '<S22>/Add3' incorporates:
    //   Constant: '<Root>/carid'
    //   Product: '<S22>/Product'
    //   Product: '<S22>/Product1'
    //   Selector: '<S6>/Selector'
    //   Sum: '<S22>/Add1'
    //   Sum: '<S22>/Add2'
    //   Trigonometry: '<S22>/Closest neighbor4'

    c01_car1_B.Add3 = (c01_car1_B.In1_o.list[c01_car1_P.carid_Value].s[1] -
                       c01_car1_B.w[3]) * std::cos(c01_car1_B.w[1]) -
      (c01_car1_B.In1_o.list[c01_car1_P.carid_Value].s[0] - c01_car1_B.w[2]) *
      std::sin(c01_car1_B.w[1]);

    // DiscreteIntegrator: '<S13>/Discrete-Time Integrator'
    c01_car1_DW.DiscreteTimeIntegrator_DSTATE +=
      c01_car1_P.DiscreteTimeIntegrator_gainval * c01_car1_B.Add3;

    // Sum: '<S13>/Add1' incorporates:
    //   Gain: '<S13>/kff'
    //   Gain: '<S13>/ki'
    //   Gain: '<S13>/kpsi'
    //   Gain: '<S13>/ky'
    //   MATLAB Function: '<S13>/Normalize circle'
    //   Product: '<S13>/Divide'
    //   Product: '<S13>/Divide1'
    //   Product: '<S13>/Product'
    //   Trigonometry: '<S13>/Trigonometric Function'

    c01_car1_B.dist = (((c01_car1_B.dist - std::floor(c01_car1_B.dist /
      6.28318548F + 0.5F) * 6.28318548F) * c01_car1_P.kpsi_Gain /
                        c01_car1_B.b_dx + std::atan(c01_car1_P.kff_Gain *
      c01_car1_B.w[4])) + c01_car1_P.ky_Gain * c01_car1_B.Add3 /
                       (c01_car1_B.b_dx * c01_car1_B.b_dx)) + c01_car1_P.ki_Gain
      * c01_car1_DW.DiscreteTimeIntegrator_DSTATE;

    // End of Outputs for SubSystem: '<S6>/Lateral Control'

    // MATLAB Function: '<S6>/Drive Comand'
    c01_car1_B.cmd_m = c01_car1_P.CarInputsCmdHalt;
    if (c01_car1_B.msg.type == c01_car1_P.ManeuverTypePark) {
      c01_car1_B.cmd_m = c01_car1_P.CarInputsCmdSlow;
    } else if ((c01_car1_B.msg.type == c01_car1_P.ManeuverTypePathFollow) ||
               (c01_car1_B.msg.type == c01_car1_P.ManeuverTypeLaneChange) ||
               (c01_car1_B.msg.type == c01_car1_P.ManeuverTypeBreakupLaneChange))
    {
      if (c01_car1_B.vacc >= 0.0F) {
        c01_car1_B.cmd_m = c01_car1_P.CarInputsCmdForward;
      } else {
        c01_car1_B.cmd_m = c01_car1_P.CarInputsCmdReverse;
      }
    }

    // End of MATLAB Function: '<S6>/Drive Comand'

    // Outputs for Atomic SubSystem: '<S6>/Speed Control'
    // Sum: '<S29>/e'
    c01_car1_B.Min -= c01_car1_B.cv_u_saturated;

    // Outputs for Enabled SubSystem: '<S31>/I' incorporates:
    //   EnablePort: '<S32>/Enable'

    if (!c01_car1_DW.LoopBreak_DSTATE) {
      // Sum: '<S32>/ui' incorporates:
      //   Gain: '<S32>/dt Ti'
      //   UnitDelay: '<S32>/uiold'

      c01_car1_B.ui = c01_car1_P.dtTi_Gain * c01_car1_B.Min +
        c01_car1_DW.uiold_DSTATE_g;

      // Update for UnitDelay: '<S32>/uiold'
      c01_car1_DW.uiold_DSTATE_g = c01_car1_B.ui;
    }

    // End of Outputs for SubSystem: '<S31>/I'

    // Gain: '<S29>/kp' incorporates:
    //   Gain: '<S30>/Td Ta'
    //   Logic: '<S31>/no windup'
    //   Sum: '<S29>/usum'
    //   Sum: '<S30>/Add'
    //   UnitDelay: '<S16>/Loop Break'
    //   UnitDelay: '<S30>/uiold'

    c01_car1_B.b_dx = ((c01_car1_B.Min - c01_car1_DW.uiold_DSTATE) *
                       c01_car1_P.TdTa_Gain + (c01_car1_B.Min + c01_car1_B.ui)) *
      c01_car1_P.kp_Gain;

    // Saturate: '<S16>/Saturation'
    if (c01_car1_B.b_dx > c01_car1_P.P_p_un_max) {
      c01_car1_B.cv_u_saturated = c01_car1_P.P_p_un_max;
    } else if (c01_car1_B.b_dx < c01_car1_P.P_p_un_min) {
      c01_car1_B.cv_u_saturated = c01_car1_P.P_p_un_min;
    } else {
      c01_car1_B.cv_u_saturated = c01_car1_B.b_dx;
    }

    // End of Saturate: '<S16>/Saturation'

    // RelationalOperator: '<S16>/Relational Operator' incorporates:
    //   UnitDelay: '<S16>/Loop Break'

    c01_car1_DW.LoopBreak_DSTATE = (c01_car1_B.cv_u_saturated != c01_car1_B.b_dx);

    // Update for UnitDelay: '<S30>/uiold'
    c01_car1_DW.uiold_DSTATE = c01_car1_B.Min;

    // End of Outputs for SubSystem: '<S6>/Speed Control'

    // Update for Delay: '<S6>/Delay'
    c01_car1_DW.Delay_DSTATE = c01_car1_B.w[0];

    // End of Outputs for SubSystem: '<S1>/Motion Control'

    // BusAssignment: '<S34>/Bus Assignment' incorporates:
    //   BusCreator: '<S6>/Bus Creator'
    //   Constant: '<Root>/carid'
    //   Constant: '<S36>/Constant'

    c01_car1_B.BusAssignment = c01_car1_P.Constant_Value_kq;
    c01_car1_B.BusAssignment.carid = c01_car1_P.carid_Value;

    // Outputs for Atomic SubSystem: '<S1>/Motion Control'
    c01_car1_B.BusAssignment.cmd = c01_car1_B.cmd_m;
    c01_car1_B.BusAssignment.pedals = c01_car1_B.cv_u_saturated;

    // Outputs for Atomic SubSystem: '<S6>/Lateral Control'
    // Saturate: '<S13>/Saturation'
    if (c01_car1_B.dist > c01_car1_P.P_p_delta_max) {
      c01_car1_B.dist = c01_car1_P.P_p_delta_max;
    } else if (c01_car1_B.dist < c01_car1_P.P_p_delta_min) {
      c01_car1_B.dist = c01_car1_P.P_p_delta_min;
    }

    // BusAssignment: '<S34>/Bus Assignment' incorporates:
    //   Gain: '<S13>/deltamax'
    //   Saturate: '<S13>/Saturation'

    c01_car1_B.BusAssignment.steering = c01_car1_P.deltamax_Gain *
      c01_car1_B.dist;

    // End of Outputs for SubSystem: '<S6>/Lateral Control'
    // End of Outputs for SubSystem: '<S1>/Motion Control'
    c01_car1_B.BusAssignment.cpseq = c01_car1_B.BusAssignment_b;

    // MATLABSystem: '<S37>/SinkBlock'
    Pub_c01_car1_2034.publish(&c01_car1_B.BusAssignment);
    c01_car1_Y.carinputs1.cmd = c01_car1_P.CarInputsCmdHalt;
    c01_car1_Y.carinputs1.pedals = c01_car1_P.Constant1_Value_n;
    c01_car1_Y.carinputs1.steering = c01_car1_P.Constant2_Value;
    c01_car1_Y.carinputs1.cpseq = c01_car1_P.P_cpseq;
  } else if (c01_car1_DW.MotionControlandcarinputsmsg_MO) {
    // Disable for Atomic SubSystem: '<S1>/Motion Control'
    // Disable for Enabled SubSystem: '<S6>/Position Control '
    if (c01_car1_DW.PositionControl_MODE) {
      // Disable for Atomic SubSystem: '<S14>/Feed-Forward Control'
      // Disable for Enabled SubSystem: '<S24>/Gvp1'
      if (c01_car1_DW.Gvp1_MODE) {
        // Disable for Gain: '<S25>/Gain1' incorporates:
        //   Outport: '<S25>/uvp'

        c01_car1_B.Gain1 = c01_car1_P.uvp_Y0;
        c01_car1_DW.Gvp1_MODE = false;
      }

      // End of Disable for SubSystem: '<S24>/Gvp1'
      // End of Disable for SubSystem: '<S14>/Feed-Forward Control'
      c01_car1_DW.PositionControl_MODE = false;
    }

    // End of Disable for SubSystem: '<S6>/Position Control '
    // End of Disable for SubSystem: '<S1>/Motion Control'
    c01_car1_DW.MotionControlandcarinputsmsg_MO = false;
  }

  // End of Logic: '<Root>/AND'
  // End of Outputs for SubSystem: '<Root>/Motion Control and carinputs msg'

  // Outport: '<Root>/default' incorporates:
  //   Inport: '<Root>/defaultin'

  c01_car1_Y.default_j = c01_car1_U.defaultin;
}

// Model initialize function
void c01_car1::initialize()
{
  // Registration code

  // initialize non-finites
  rt_InitInfAndNaN(sizeof(real_T));

  // non-finite (run-time) assignments
  c01_car1_P.Positivecase_UpperSat = rtInfF;
  c01_car1_P.Negativecase_LowerSat = rtMinusInfF;

  // InitializeConditions for UnitDelay: '<S42>/Unit Delay'
  c01_car1_DW.UnitDelay_DSTATE_n = c01_car1_P.UnitDelay_InitialCondition_g;

  // SystemInitialize for Enabled SubSystem: '<S43>/Enabled Subsystem'
  // SystemInitialize for SignalConversion generated from: '<S45>/In1' incorporates:
  //   Outport: '<S45>/Out1'

  c01_car1_B.In1_o = c01_car1_P.Out1_Y0_f;

  // End of SystemInitialize for SubSystem: '<S43>/Enabled Subsystem'

  // SystemInitialize for Enabled SubSystem: '<S52>/Enabled Subsystem'
  // SystemInitialize for SignalConversion generated from: '<S53>/In1' incorporates:
  //   Outport: '<S53>/Out1'

  c01_car1_B.In1 = c01_car1_P.Out1_Y0;

  // End of SystemInitialize for SubSystem: '<S52>/Enabled Subsystem'

  // SystemInitialize for Enabled SubSystem: '<Root>/Motion Control and carinputs msg' 
  // Start for Constant: '<S33>/Constant'
  c01_car1_Y.carinputs1.cmd = c01_car1_P.CarInputsCmdHalt;

  // Start for Constant: '<S33>/Constant1'
  c01_car1_Y.carinputs1.pedals = c01_car1_P.Constant1_Value_n;

  // Start for Constant: '<S33>/Constant2'
  c01_car1_Y.carinputs1.steering = c01_car1_P.Constant2_Value;

  // Start for Constant: '<S33>/Constant3'
  c01_car1_Y.carinputs1.cpseq = c01_car1_P.P_cpseq;

  // SystemInitialize for Atomic SubSystem: '<S1>/Motion Control'
  // InitializeConditions for Delay: '<S6>/Delay'
  c01_car1_DW.Delay_DSTATE = c01_car1_P.Delay_InitialCondition;

  // Chart: '<S19>/FSM ACC'
  c01_car1_DW.is_c19_mad_lib = c01_car1_IN_CruiseControl;

  // SystemInitialize for Enabled SubSystem: '<S6>/Position Control '
  // SystemInitialize for Atomic SubSystem: '<S14>/Feed-Forward Control'
  // InitializeConditions for DiscreteIntegrator: '<S27>/int1'
  c01_car1_DW.int1_DSTATE = c01_car1_P.int1_IC;

  // SystemInitialize for Enabled SubSystem: '<S24>/Gvp1'
  // InitializeConditions for UnitDelay: '<S25>/Unit Delay1'
  c01_car1_DW.UnitDelay1_DSTATE = c01_car1_P.UnitDelay1_InitialCondition;

  // InitializeConditions for UnitDelay: '<S25>/Unit Delay2'
  c01_car1_DW.UnitDelay2_DSTATE = c01_car1_P.UnitDelay2_InitialCondition;

  // InitializeConditions for UnitDelay: '<S25>/Unit Delay'
  c01_car1_DW.UnitDelay_DSTATE = c01_car1_P.UnitDelay_InitialCondition;

  // SystemInitialize for Gain: '<S25>/Gain1' incorporates:
  //   Outport: '<S25>/uvp'

  c01_car1_B.Gain1 = c01_car1_P.uvp_Y0;

  // End of SystemInitialize for SubSystem: '<S24>/Gvp1'
  // End of SystemInitialize for SubSystem: '<S14>/Feed-Forward Control'

  // SystemInitialize for Sum: '<S14>/Manipulation Signal' incorporates:
  //   Outport: '<S14>/u'
  //   Saturate: '<S14>/Saturation'

  c01_car1_B.Saturation = c01_car1_P.u_Y0;

  // End of SystemInitialize for SubSystem: '<S6>/Position Control '

  // SystemInitialize for Atomic SubSystem: '<S6>/Lateral Control'
  // InitializeConditions for DiscreteIntegrator: '<S13>/Discrete-Time Integrator' 
  c01_car1_DW.DiscreteTimeIntegrator_DSTATE =
    c01_car1_P.DiscreteTimeIntegrator_IC;

  // End of SystemInitialize for SubSystem: '<S6>/Lateral Control'

  // SystemInitialize for Atomic SubSystem: '<S6>/Speed Control'
  // InitializeConditions for UnitDelay: '<S30>/uiold'
  c01_car1_DW.uiold_DSTATE = c01_car1_P.uiold_InitialCondition_b;

  // InitializeConditions for UnitDelay: '<S16>/Loop Break'
  c01_car1_DW.LoopBreak_DSTATE = c01_car1_P.LoopBreak_InitialCondition;

  // SystemInitialize for Enabled SubSystem: '<S31>/I'
  // InitializeConditions for UnitDelay: '<S32>/uiold'
  c01_car1_DW.uiold_DSTATE_g = c01_car1_P.uiold_InitialCondition;

  // SystemInitialize for Sum: '<S32>/ui' incorporates:
  //   Outport: '<S32>/u'

  c01_car1_B.ui = c01_car1_P.u_Y0_m;

  // End of SystemInitialize for SubSystem: '<S31>/I'
  // End of SystemInitialize for SubSystem: '<S6>/Speed Control'
  // End of SystemInitialize for SubSystem: '<S1>/Motion Control'

  // Start for MATLABSystem: '<S37>/SinkBlock'
  c01_car1_SystemCore_setup(&c01_car1_DW.obj);

  // End of SystemInitialize for SubSystem: '<Root>/Motion Control and carinputs msg' 

  // Start for MATLABSystem: '<S43>/SourceBlock'
  c01_car1_SystemCore_setup_h(&c01_car1_DW.obj_i);

  // Start for MATLABSystem: '<S52>/SourceBlock'
  c01_car1_SystemCore_setup_hm(&c01_car1_DW.obj_d);
}

// Model terminate function
void c01_car1::terminate()
{
  // Terminate for MATLABSystem: '<S43>/SourceBlock'
  if (!c01_car1_DW.obj_i.matlabCodegenIsDeleted) {
    c01_car1_DW.obj_i.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S43>/SourceBlock'

  // Terminate for MATLABSystem: '<S52>/SourceBlock'
  if (!c01_car1_DW.obj_d.matlabCodegenIsDeleted) {
    c01_car1_DW.obj_d.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S52>/SourceBlock'

  // Terminate for Enabled SubSystem: '<Root>/Motion Control and carinputs msg'
  // Terminate for MATLABSystem: '<S37>/SinkBlock'
  if (!c01_car1_DW.obj.matlabCodegenIsDeleted) {
    c01_car1_DW.obj.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S37>/SinkBlock'
  // End of Terminate for SubSystem: '<Root>/Motion Control and carinputs msg'
}

// Constructor
c01_car1::c01_car1() :
  c01_car1_U(),
  c01_car1_Y(),
  c01_car1_B(),
  c01_car1_DW(),
  c01_car1_M()
{
  // Currently there is no constructor body generated.
}

// Destructor
// Currently there is no destructor body generated.
c01_car1::~c01_car1() = default;

// Real-Time Model get method
RT_MODEL_c01_car1_T * c01_car1::getRTM()
{
  return (&c01_car1_M);
}

//
// File trailer for generated code.
//
// [EOF]
//
