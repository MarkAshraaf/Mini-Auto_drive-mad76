//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: c07_car0.cpp
//
// Code generated for Simulink model 'c07_car0'.
//
// Model version                  : 5.37
// Simulink Coder version         : 24.1 (R2024a) 19-Nov-2023
// C/C++ source code generated on : Thu May  9 11:19:53 2024
//
// Target selection: ert.tlc
// Embedded hardware selection: Intel->x86-64 (Linux 64)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#include "c07_car0.h"
#include "rtwtypes.h"
#include "c07_car0_types.h"
#include <cmath>
#include <cstring>
#include <xmmintrin.h>
#include "rmw/qos_profiles.h"
#include <stddef.h>
#include "rt_defines.h"
#include "c07_car0_private.h"
#include "cmath"

static void rate_scheduler(RT_MODEL_c07_car0_T *const c07_car0_M);

//
//         This function updates active task flag for each subrate.
//         The function is called at model base rate, hence the
//         generated code self-manages all its subrates.
//
static void rate_scheduler(RT_MODEL_c07_car0_T *const c07_car0_M)
{
  // Compute which subrates run during the next base time step.  Subrates
  //  are an integer multiple of the base rate counter.  Therefore, the subtask
  //  counter is reset when it reaches its limit (zero means run).

  (c07_car0_M->Timing.TaskCounters.TID[1])++;
  if ((c07_car0_M->Timing.TaskCounters.TID[1]) > 10) {// Sample time: [0.022s, 0.0s] 
    c07_car0_M->Timing.TaskCounters.TID[1] = 0;
  }
}

//
// Output and update for atomic system:
//    '<S31>/MATLAB Function'
//    '<S40>/MATLAB Function'
//
void c07_car0::c07_car0_MATLABFunction(uint8_T rtu_elem1, uint8_T rtu_elem2,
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

real32_T c07_car0::c07_car0_rt_powf_snf(real32_T u0, real32_T u1)
{
  real32_T y;
  if (std::isnan(u0) || std::isnan(u1)) {
    y = (rtNaNF);
  } else {
    c07_car0_B.f = std::abs(u0);
    c07_car0_B.f1 = std::abs(u1);
    if (std::isinf(u1)) {
      if (c07_car0_B.f == 1.0F) {
        y = 1.0F;
      } else if (c07_car0_B.f > 1.0F) {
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
    } else if (c07_car0_B.f1 == 0.0F) {
      y = 1.0F;
    } else if (c07_car0_B.f1 == 1.0F) {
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

// Function for MATLAB Function: '<S11>/Target Course'
void c07_car0::c07_car0_mbc_ppval(uint32_T varargin_1, const real32_T
  varargin_2[200], const real32_T varargin_3[1600], real32_T varargin_4, int32_T
  varargin_5, real32_T y[2], real32_T yd[2], real32_T ydd[2], int32_T *pidx)
{
  *pidx = varargin_5;
  if (varargin_5 > 1073741823) {
    c07_car0_B.b = MAX_int32_T;
    c07_car0_B.b--;
  } else if (varargin_5 <= -1073741824) {
    c07_car0_B.b = MIN_int32_T;
  } else {
    c07_car0_B.b = varargin_5 << 1;
    c07_car0_B.b--;
  }

  for (c07_car0_B.y_tmp = 0; c07_car0_B.y_tmp < 4; c07_car0_B.y_tmp++) {
    c07_car0_B.c_tmp_m = 400 * c07_car0_B.y_tmp + c07_car0_B.b;
    c07_car0_B.c_tmp_n = c07_car0_B.y_tmp << 1;
    c07_car0_B.c_k[c07_car0_B.c_tmp_n] = varargin_3[c07_car0_B.c_tmp_m - 1];
    c07_car0_B.c_k[c07_car0_B.c_tmp_n + 1] = varargin_3[c07_car0_B.c_tmp_m];
  }

  c07_car0_B.dx_f = (varargin_4 - varargin_2[static_cast<int32_T>(varargin_1) -
                     1] * 0.0F) - varargin_2[varargin_5 - 1];
  c07_car0_B.y = c07_car0_B.c_k[0];
  c07_car0_B.y_g = c07_car0_B.c_k[1];
  for (c07_car0_B.b = 0; c07_car0_B.b < 3; c07_car0_B.b++) {
    c07_car0_B.y_tmp = (c07_car0_B.b + 1) << 1;
    c07_car0_B.y = c07_car0_B.y * c07_car0_B.dx_f +
      c07_car0_B.c_k[c07_car0_B.y_tmp];
    c07_car0_B.y_g = c07_car0_B.c_k[c07_car0_B.y_tmp + 1] + c07_car0_B.y_g *
      c07_car0_B.dx_f;
  }

  y[1] = c07_car0_B.y_g;
  y[0] = c07_car0_B.y;
  c07_car0_B.y = 2.0F * c07_car0_B.c_k[2];
  yd[0] = (3.0F * c07_car0_B.c_k[0] * c07_car0_B.dx_f + c07_car0_B.y) *
    c07_car0_B.dx_f + c07_car0_B.c_k[4];
  ydd[0] = 6.0F * c07_car0_B.c_k[0] * c07_car0_B.dx_f + c07_car0_B.y;
  c07_car0_B.y = 2.0F * c07_car0_B.c_k[3];
  yd[1] = (3.0F * c07_car0_B.c_k[1] * c07_car0_B.dx_f + c07_car0_B.y) *
    c07_car0_B.dx_f + c07_car0_B.c_k[5];
  ydd[1] = 6.0F * c07_car0_B.c_k[1] * c07_car0_B.dx_f + c07_car0_B.y;
}

real32_T c07_car0::c07_car0_rt_atan2f_snf(real32_T u0, real32_T u1)
{
  real32_T y;
  if (std::isnan(u0) || std::isnan(u1)) {
    y = (rtNaNF);
  } else if (std::isinf(u0) && std::isinf(u1)) {
    if (u0 > 0.0F) {
      c07_car0_B.i_p = 1;
    } else {
      c07_car0_B.i_p = -1;
    }

    if (u1 > 0.0F) {
      c07_car0_B.i1 = 1;
    } else {
      c07_car0_B.i1 = -1;
    }

    y = std::atan2(static_cast<real32_T>(c07_car0_B.i_p), static_cast<real32_T>
                   (c07_car0_B.i1));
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

void c07_car0::c07_car0_Publisher_setupImpl(const
  ros_slros2_internal_block_Pub_T *obj)
{
  static const char_T b_zeroDelimTopic[20]{ "/mad/car0/carinputs" };

  rmw_qos_profile_t qos_profile;
  sJ4ih70VmKcvCeguWN0mNVF deadline;
  sJ4ih70VmKcvCeguWN0mNVF lifespan;
  sJ4ih70VmKcvCeguWN0mNVF liveliness_lease_duration;
  qos_profile = rmw_qos_profile_default;

  // Start for MATLABSystem: '<S28>/SinkBlock'
  deadline.sec = 0.0;
  deadline.nsec = 0.0;
  lifespan.sec = 0.0;
  lifespan.nsec = 0.0;
  liveliness_lease_duration.sec = 0.0;
  liveliness_lease_duration.nsec = 0.0;
  SET_QOS_VALUES(qos_profile, RMW_QOS_POLICY_HISTORY_KEEP_LAST, (size_t)1.0,
                 RMW_QOS_POLICY_DURABILITY_VOLATILE,
                 RMW_QOS_POLICY_RELIABILITY_RELIABLE, deadline, lifespan,
                 RMW_QOS_POLICY_LIVELINESS_AUTOMATIC, liveliness_lease_duration,
                 (bool)obj->QOSAvoidROSNamespaceConventions);
  for (int32_T i{0}; i < 20; i++) {
    // Start for MATLABSystem: '<S28>/SinkBlock'
    c07_car0_B.b_zeroDelimTopic_b[i] = b_zeroDelimTopic[i];
  }

  Pub_c07_car0_2034.createPublisher(&c07_car0_B.b_zeroDelimTopic_b[0],
    qos_profile);
}

void c07_car0::c07_car0_Subscriber_setupImpl(const
  ros_slros2_internal_block_Sub_T *obj)
{
  static const char_T b_zeroDelimTopic[26]{ "/mad/locate/caroutputsext" };

  rmw_qos_profile_t qos_profile;
  sJ4ih70VmKcvCeguWN0mNVF deadline;
  sJ4ih70VmKcvCeguWN0mNVF lifespan;
  sJ4ih70VmKcvCeguWN0mNVF liveliness_lease_duration;
  qos_profile = rmw_qos_profile_default;

  // Start for MATLABSystem: '<S35>/SourceBlock'
  deadline.sec = 0.0;
  deadline.nsec = 0.0;
  lifespan.sec = 0.0;
  lifespan.nsec = 0.0;
  liveliness_lease_duration.sec = 0.0;
  liveliness_lease_duration.nsec = 0.0;
  SET_QOS_VALUES(qos_profile, RMW_QOS_POLICY_HISTORY_KEEP_LAST, (size_t)1.0,
                 RMW_QOS_POLICY_DURABILITY_VOLATILE,
                 RMW_QOS_POLICY_RELIABILITY_RELIABLE, deadline, lifespan,
                 RMW_QOS_POLICY_LIVELINESS_AUTOMATIC, liveliness_lease_duration,
                 (bool)obj->QOSAvoidROSNamespaceConventions);
  for (int32_T i{0}; i < 26; i++) {
    // Start for MATLABSystem: '<S35>/SourceBlock'
    c07_car0_B.b_zeroDelimTopic[i] = b_zeroDelimTopic[i];
  }

  Sub_c07_car0_1994.createSubscriber(&c07_car0_B.b_zeroDelimTopic[0],
    qos_profile);
}

void c07_car0::c07_car0_Subscriber_setupImpl_n(const
  ros_slros2_internal_block_Sub_T *obj)
{
  static const char_T b_zeroDelimTopic[19]{ "/mad/car0/maneuver" };

  rmw_qos_profile_t qos_profile;
  sJ4ih70VmKcvCeguWN0mNVF deadline;
  sJ4ih70VmKcvCeguWN0mNVF lifespan;
  sJ4ih70VmKcvCeguWN0mNVF liveliness_lease_duration;
  qos_profile = rmw_qos_profile_default;

  // Start for MATLABSystem: '<S44>/SourceBlock'
  deadline.sec = 0.0;
  deadline.nsec = 0.0;
  lifespan.sec = 0.0;
  lifespan.nsec = 0.0;
  liveliness_lease_duration.sec = 0.0;
  liveliness_lease_duration.nsec = 0.0;
  SET_QOS_VALUES(qos_profile, RMW_QOS_POLICY_HISTORY_KEEP_LAST, (size_t)1.0,
                 RMW_QOS_POLICY_DURABILITY_TRANSIENT_LOCAL,
                 RMW_QOS_POLICY_RELIABILITY_RELIABLE, deadline, lifespan,
                 RMW_QOS_POLICY_LIVELINESS_AUTOMATIC, liveliness_lease_duration,
                 (bool)obj->QOSAvoidROSNamespaceConventions);
  for (int32_T i{0}; i < 19; i++) {
    // Start for MATLABSystem: '<S44>/SourceBlock'
    c07_car0_B.b_zeroDelimTopic_p[i] = b_zeroDelimTopic[i];
  }

  Sub_c07_car0_1974.createSubscriber(&c07_car0_B.b_zeroDelimTopic_p[0],
    qos_profile);
}

void c07_car0::c07_car0_Publisher_setupImpl_n(const
  ros_slros2_internal_block_Pub_T *obj)
{
  static const char_T b_zeroDelimTopic[24]{ "/mad/car0/caroutputsext" };

  rmw_qos_profile_t qos_profile;
  sJ4ih70VmKcvCeguWN0mNVF deadline;
  sJ4ih70VmKcvCeguWN0mNVF lifespan;
  sJ4ih70VmKcvCeguWN0mNVF liveliness_lease_duration;
  qos_profile = rmw_qos_profile_default;

  // Start for MATLABSystem: '<S34>/SinkBlock'
  deadline.sec = 0.0;
  deadline.nsec = 0.0;
  lifespan.sec = 0.0;
  lifespan.nsec = 0.0;
  liveliness_lease_duration.sec = 0.0;
  liveliness_lease_duration.nsec = 0.0;
  SET_QOS_VALUES(qos_profile, RMW_QOS_POLICY_HISTORY_KEEP_LAST, (size_t)1.0,
                 RMW_QOS_POLICY_DURABILITY_VOLATILE,
                 RMW_QOS_POLICY_RELIABILITY_RELIABLE, deadline, lifespan,
                 RMW_QOS_POLICY_LIVELINESS_AUTOMATIC, liveliness_lease_duration,
                 (bool)obj->QOSAvoidROSNamespaceConventions);
  for (int32_T i{0}; i < 24; i++) {
    // Start for MATLABSystem: '<S34>/SinkBlock'
    c07_car0_B.b_zeroDelimTopic_c[i] = b_zeroDelimTopic[i];
  }

  Pub_c07_car0_2052.createPublisher(&c07_car0_B.b_zeroDelimTopic_c[0],
    qos_profile);
}

// Model step function
void c07_car0::step()
{
  __m128 tmp;
  __m128 tmp_0;
  __m128 tmp_1;
  __m128 tmp_2;
  boolean_T exitg1;
  if ((&c07_car0_M)->Timing.TaskCounters.TID[1] == 0) {
    // MATLABSystem: '<S35>/SourceBlock'
    c07_car0_B.b_varargout_1 = Sub_c07_car0_1994.getLatestMessage
      (&c07_car0_B.rtb_SourceBlock_o2_f_c);

    // Outputs for Enabled SubSystem: '<S35>/Enabled Subsystem' incorporates:
    //   EnablePort: '<S37>/Enable'

    // Start for MATLABSystem: '<S35>/SourceBlock'
    if (c07_car0_B.b_varargout_1) {
      // SignalConversion generated from: '<S37>/In1'
      c07_car0_B.In1_o = c07_car0_B.rtb_SourceBlock_o2_f_c;
    }

    // End of Outputs for SubSystem: '<S35>/Enabled Subsystem'

    // DataTypeConversion: '<S38>/Data Type Conversion' incorporates:
    //   BusAssignment: '<S38>/Bus Assignment'
    //   Selector: '<S38>/Selector'

    c07_car0_B.a_c = c07_car0_B.In1_o.cpseq.cpseq[static_cast<int32_T>
      (c07_car0_B.In1_o.cpseq.cur_cpid)].seqctr;
    c07_car0_B.b_a = std::floor(c07_car0_B.a_c);
    if (std::isnan(c07_car0_B.b_a) || std::isinf(c07_car0_B.b_a)) {
      c07_car0_B.b_a = 0.0;
    } else {
      c07_car0_B.b_a = std::fmod(c07_car0_B.b_a, 1.8446744073709552E+19);
    }

    if (c07_car0_B.b_a < 0.0) {
      // DataTypeConversion: '<S38>/Data Type Conversion'
      c07_car0_B.seqctr = static_cast<uint64_T>(-static_cast<int64_T>(
        static_cast<uint64_T>(-c07_car0_B.b_a)));
    } else {
      // DataTypeConversion: '<S38>/Data Type Conversion'
      c07_car0_B.seqctr = static_cast<uint64_T>(c07_car0_B.b_a);
    }

    // End of DataTypeConversion: '<S38>/Data Type Conversion'

    // MATLAB Function: '<S40>/MATLAB Function' incorporates:
    //   Constant: '<Root>/carid'
    //   Constant: '<S33>/channel'
    //   Constant: '<S40>/default'

    c07_car0_MATLABFunction(c07_car0_P.channel_Value_h, c07_car0_P.carid_Value,
      c07_car0_P.default_Value_i, c07_car0_B.uint32Array);
    for (c07_car0_B.i = 0; c07_car0_B.i < 8; c07_car0_B.i++) {
      // DataTypeConversion: '<S38>/Data Type Conversion2'
      c07_car0_B.DataTypeConversion2[c07_car0_B.i] =
        c07_car0_B.uint32Array[c07_car0_B.i];
    }

    // S-Function (mbrt_gettime_ext): '<S38>/mbrt_gettime_ext' incorporates:
    //   Constant: '<S38>/Constant'

    // S-Function Block: <S38>/mbrt_gettime_ext
    {
      uint64_T seqctr = c07_car0_B.seqctr;
      uint64_T cpId = c07_car0_P.Constant_Value_j;
      uint32_T uint32ArrayElem0 = c07_car0_B.DataTypeConversion2[0];
      uint32_T uint32ArrayElem1 = c07_car0_B.DataTypeConversion2[1];
      uint32_T uint32ArrayElem2 = c07_car0_B.DataTypeConversion2[2];
      uint32_T uint32ArrayElem3 = c07_car0_B.DataTypeConversion2[3];
      uint32_T uint32ArrayElem4 = c07_car0_B.DataTypeConversion2[4];
      uint32_T uint32ArrayElem5 = c07_car0_B.DataTypeConversion2[5];
      uint32_T uint32ArrayElem6 = c07_car0_B.DataTypeConversion2[6];
      uint32_T uint32ArrayElem7 = c07_car0_B.DataTypeConversion2[7];
      uint32_T uint32Array [UINT32_ARRAY_LEN] = { uint32ArrayElem0,
        uint32ArrayElem1, uint32ArrayElem2, uint32ArrayElem3, uint32ArrayElem4,
        uint32ArrayElem5, uint32ArrayElem6, uint32ArrayElem7 };

      struct timespec ts;
      clock_gettime(CLOCK_MONOTONIC, &ts);
      c07_car0_B.mbrt_gettime_ext[0] = (int32_T)ts.tv_sec;
      c07_car0_B.mbrt_gettime_ext[1] = (int32_T)ts.tv_nsec;
      tracepoint(mbsafe, cp, seqctr, cpId, uint32Array);
    }

    // BusAssignment: '<S38>/Bus Assignment' incorporates:
    //   Constant: '<S39>/Constant'
    //   DataTypeConversion: '<S38>/Data Type Conversion5'

    c07_car0_B.Selector = c07_car0_P.Constant_Value_f;
    c07_car0_B.Selector.seqctr = c07_car0_B.a_c;
    c07_car0_B.Selector.time.sec = c07_car0_B.mbrt_gettime_ext[0];
    c07_car0_B.Selector.time.nanosec = static_cast<uint32_T>
      (c07_car0_B.mbrt_gettime_ext[1]);

    // Assignment: '<S38>/Assignment' incorporates:
    //   Constant: '<S38>/Constant1'
    //   SignalConversion generated from: '<S38>/Assignment'

    std::memcpy(&c07_car0_B.Assignment[0], &c07_car0_B.In1_o.cpseq.cpseq[0], 23U
                * sizeof(SL_Bus_mbsafemsgs_Checkpoint));
    c07_car0_B.Assignment[static_cast<int32_T>(c07_car0_P.Constant1_Value_e)] =
      c07_car0_B.Selector;

    // MATLABSystem: '<S44>/SourceBlock'
    c07_car0_B.b_varargout_1_j = Sub_c07_car0_1974.getLatestMessage
      (&c07_car0_B.rtb_SourceBlock_o2_m);

    // Outputs for Enabled SubSystem: '<S44>/Enabled Subsystem' incorporates:
    //   EnablePort: '<S45>/Enable'

    // Start for MATLABSystem: '<S44>/SourceBlock'
    if (c07_car0_B.b_varargout_1_j) {
      // SignalConversion generated from: '<S45>/In1'
      c07_car0_B.In1 = c07_car0_B.rtb_SourceBlock_o2_m;
    }

    // End of Outputs for SubSystem: '<S44>/Enabled Subsystem'

    // MATLAB Function: '<S42>/MATLAB Function'
    for (c07_car0_B.i = 0; c07_car0_B.i < 200; c07_car0_B.i++) {
      c07_car0_B.rtb_msg_points[3 * c07_car0_B.i] =
        c07_car0_B.In1.breaks[c07_car0_B.i];
      c07_car0_B.rtb_msg_points[3 * c07_car0_B.i + 1] =
        c07_car0_B.In1.s1[c07_car0_B.i];
      c07_car0_B.rtb_msg_points[3 * c07_car0_B.i + 2] =
        c07_car0_B.In1.s2[c07_car0_B.i];
    }

    std::memset(&c07_car0_B.rtb_msg_coefs[0], 0, 1600U * sizeof(real32_T));
    for (c07_car0_B.i = 0; c07_car0_B.i < 200; c07_car0_B.i++) {
      c07_car0_B.bidx1 = c07_car0_B.i << 2;
      c07_car0_B.n = c07_car0_B.i << 1;
      c07_car0_B.rtb_msg_coefs[c07_car0_B.n] =
        c07_car0_B.In1.spline_coefs1[c07_car0_B.bidx1];
      c07_car0_B.rtb_msg_coefs[c07_car0_B.n + 1] =
        c07_car0_B.In1.spline_coefs2[c07_car0_B.bidx1];
      c07_car0_B.rtb_msg_coefs[c07_car0_B.n + 400] =
        c07_car0_B.In1.spline_coefs1[c07_car0_B.bidx1 + 1];
      c07_car0_B.rtb_msg_coefs[c07_car0_B.n + 401] =
        c07_car0_B.In1.spline_coefs2[c07_car0_B.bidx1 + 1];
      c07_car0_B.rtb_msg_coefs[c07_car0_B.n + 800] =
        c07_car0_B.In1.spline_coefs1[c07_car0_B.bidx1 + 2];
      c07_car0_B.rtb_msg_coefs[c07_car0_B.n + 801] =
        c07_car0_B.In1.spline_coefs2[c07_car0_B.bidx1 + 2];
      c07_car0_B.rtb_msg_coefs[c07_car0_B.n + 1200] =
        c07_car0_B.In1.spline_coefs1[c07_car0_B.bidx1 + 3];
      c07_car0_B.rtb_msg_coefs[c07_car0_B.n + 1201] =
        c07_car0_B.In1.spline_coefs2[c07_car0_B.bidx1 + 3];
    }

    // BusAssignment: '<S36>/Bus Assignment' incorporates:
    //   SignalConversion generated from: '<S36>/Bus Assignment'

    c07_car0_B.BusAssignment_b = c07_car0_B.In1_o.cpseq;
    std::memcpy(&c07_car0_B.BusAssignment_b.cpseq[0], &c07_car0_B.Assignment[0],
                23U * sizeof(SL_Bus_mbsafemsgs_Checkpoint));

    // Logic: '<S42>/OR' incorporates:
    //   MATLABSystem: '<S44>/SourceBlock'
    //   UnitDelay: '<S42>/Unit Delay'
    //
    c07_car0_DW.UnitDelay_DSTATE_l = (c07_car0_DW.UnitDelay_DSTATE_l ||
      c07_car0_B.b_varargout_1_j);

    // Logic: '<S33>/OR' incorporates:
    //   MATLABSystem: '<S35>/SourceBlock'
    //   UnitDelay: '<S33>/Unit Delay'
    //
    c07_car0_DW.UnitDelay_DSTATE_n = (c07_car0_DW.UnitDelay_DSTATE_n ||
      c07_car0_B.b_varargout_1);

    // Outputs for Enabled SubSystem: '<Root>/Motion Control and carinputs msg' incorporates:
    //   EnablePort: '<S1>/Enable'

    // Logic: '<Root>/AND' incorporates:
    //   Constant: '<S24>/Constant'
    //   Constant: '<S24>/Constant1'
    //   Constant: '<S24>/Constant2'
    //   Constant: '<S24>/Constant3'
    //   Constant: '<S7>/Constant'
    //   Logic: '<S22>/no windup'
    //   MATLAB Function: '<S15>/poly5_ff'
    //   MATLAB Function: '<S42>/MATLAB Function'
    //   RelationalOperator: '<S7>/Compare'
    //   UnitDelay: '<S12>/Loop Break'
    //   UnitDelay: '<S33>/Unit Delay'
    //   UnitDelay: '<S42>/Unit Delay'

    if (c07_car0_DW.UnitDelay_DSTATE_l && c07_car0_DW.UnitDelay_DSTATE_n) {
      c07_car0_DW.MotionControlandcarinputsmsg_MO = true;

      // DataTypeConversion: '<S29>/Data Type Conversion' incorporates:
      //   BusAssignment: '<S29>/Bus Assignment'
      //   BusAssignment: '<S36>/Bus Assignment'
      //   Constant: '<S36>/Constant1'
      //   DataTypeConversion: '<S36>/Data Type Conversion'
      //   Selector: '<S29>/Selector'

      c07_car0_B.a_c = c07_car0_B.Assignment[static_cast<int32_T>
        (static_cast<real_T>(c07_car0_P.Constant1_Value_o))].seqctr;
      c07_car0_B.b_a = std::floor(c07_car0_B.a_c);
      if (std::isnan(c07_car0_B.b_a) || std::isinf(c07_car0_B.b_a)) {
        c07_car0_B.b_a = 0.0;
      } else {
        c07_car0_B.b_a = std::fmod(c07_car0_B.b_a, 1.8446744073709552E+19);
      }

      if (c07_car0_B.b_a < 0.0) {
        // DataTypeConversion: '<S29>/Data Type Conversion'
        c07_car0_B.seqctr_j = static_cast<uint64_T>(-static_cast<int64_T>(
          static_cast<uint64_T>(-c07_car0_B.b_a)));
      } else {
        // DataTypeConversion: '<S29>/Data Type Conversion'
        c07_car0_B.seqctr_j = static_cast<uint64_T>(c07_car0_B.b_a);
      }

      // End of DataTypeConversion: '<S29>/Data Type Conversion'

      // MATLAB Function: '<S31>/MATLAB Function' incorporates:
      //   Constant: '<Root>/carid'
      //   Constant: '<S24>/channel'
      //   Constant: '<S31>/default'

      c07_car0_MATLABFunction(c07_car0_P.channel_Value, c07_car0_P.carid_Value,
        c07_car0_P.default_Value, c07_car0_B.uint32Array);
      for (c07_car0_B.i = 0; c07_car0_B.i < 8; c07_car0_B.i++) {
        // DataTypeConversion: '<S29>/Data Type Conversion2'
        c07_car0_B.DataTypeConversion2_c[c07_car0_B.i] =
          c07_car0_B.uint32Array[c07_car0_B.i];
      }

      // S-Function (mbrt_gettime_ext): '<S29>/mbrt_gettime_ext' incorporates:
      //   Constant: '<S29>/Constant'

      // S-Function Block: <S29>/mbrt_gettime_ext
      {
        uint64_T seqctr = c07_car0_B.seqctr_j;
        uint64_T cpId = c07_car0_P.Constant_Value_l;
        uint32_T uint32ArrayElem0 = c07_car0_B.DataTypeConversion2_c[0];
        uint32_T uint32ArrayElem1 = c07_car0_B.DataTypeConversion2_c[1];
        uint32_T uint32ArrayElem2 = c07_car0_B.DataTypeConversion2_c[2];
        uint32_T uint32ArrayElem3 = c07_car0_B.DataTypeConversion2_c[3];
        uint32_T uint32ArrayElem4 = c07_car0_B.DataTypeConversion2_c[4];
        uint32_T uint32ArrayElem5 = c07_car0_B.DataTypeConversion2_c[5];
        uint32_T uint32ArrayElem6 = c07_car0_B.DataTypeConversion2_c[6];
        uint32_T uint32ArrayElem7 = c07_car0_B.DataTypeConversion2_c[7];
        uint32_T uint32Array [UINT32_ARRAY_LEN] = { uint32ArrayElem0,
          uint32ArrayElem1, uint32ArrayElem2, uint32ArrayElem3, uint32ArrayElem4,
          uint32ArrayElem5, uint32ArrayElem6, uint32ArrayElem7 };

        struct timespec ts;
        clock_gettime(CLOCK_MONOTONIC, &ts);
        c07_car0_B.mbrt_gettime_ext_l[0] = (int32_T)ts.tv_sec;
        c07_car0_B.mbrt_gettime_ext_l[1] = (int32_T)ts.tv_nsec;
        tracepoint(mbsafe, cp, seqctr, cpId, uint32Array);
      }

      // BusAssignment: '<S29>/Bus Assignment' incorporates:
      //   Constant: '<S30>/Constant'
      //   DataTypeConversion: '<S29>/Data Type Conversion5'

      c07_car0_B.Selector = c07_car0_P.Constant_Value_a;
      c07_car0_B.Selector.seqctr = c07_car0_B.a_c;
      c07_car0_B.Selector.time.sec = c07_car0_B.mbrt_gettime_ext_l[0];
      c07_car0_B.Selector.time.nanosec = static_cast<uint32_T>
        (c07_car0_B.mbrt_gettime_ext_l[1]);

      // BusAssignment: '<S26>/Bus Assignment' incorporates:
      //   Assignment: '<S29>/Assignment'
      //   BusAssignment: '<S36>/Bus Assignment'

      std::memcpy(&c07_car0_B.BusAssignment_b.cpseq[0], &c07_car0_B.Assignment[0],
                  23U * sizeof(SL_Bus_mbsafemsgs_Checkpoint));

      // Assignment: '<S29>/Assignment' incorporates:
      //   BusAssignment: '<S26>/Bus Assignment'
      //   Constant: '<S29>/Constant1'

      c07_car0_B.BusAssignment_b.cpseq[static_cast<int32_T>
        (c07_car0_P.Constant1_Value)] = c07_car0_B.Selector;

      // BusAssignment: '<S26>/Bus Assignment' incorporates:
      //   Constant: '<S26>/Constant'
      //   Constant: '<S26>/Constant1'
      //   DataTypeConversion: '<S26>/Data Type Conversion'

      c07_car0_B.BusAssignment_b.cpseq_SL_Info.CurrentLength =
        c07_car0_ConstB.Width_n;
      c07_car0_B.BusAssignment_b.cur_cpid = static_cast<real_T>
        (c07_car0_P.Constant1_Value_l);
      c07_car0_B.BusAssignment_b.health = c07_car0_P.Constant_Value_a4;

      // Outputs for Atomic SubSystem: '<S1>/Motion Control No ACC'
      // MATLAB Function: '<S5>/Drive Comand' incorporates:
      //   MATLAB Function: '<S42>/MATLAB Function'

      c07_car0_B.cmd_l = c07_car0_P.CarInputsCmdHalt;
      if (c07_car0_B.In1.type == c07_car0_P.ManeuverTypePark) {
        c07_car0_B.cmd_l = c07_car0_P.CarInputsCmdSlow;
      } else if ((c07_car0_B.In1.type == c07_car0_P.ManeuverTypePathFollow) ||
                 (c07_car0_B.In1.type == c07_car0_P.ManeuverTypeLaneChange) ||
                 (c07_car0_B.In1.type ==
                  c07_car0_P.ManeuverTypeBreakupLaneChange)) {
        if (c07_car0_B.In1.vmax >= 0.0F) {
          c07_car0_B.cmd_l = c07_car0_P.CarInputsCmdForward;
        } else {
          c07_car0_B.cmd_l = c07_car0_P.CarInputsCmdReverse;
        }
      }

      // End of MATLAB Function: '<S5>/Drive Comand'

      // Outputs for Enabled SubSystem: '<S5>/Position Control ' incorporates:
      //   EnablePort: '<S10>/Enable'

      if (c07_car0_B.In1.type == c07_car0_P.ManeuverTypePark) {
        if (!c07_car0_DW.PositionControl_MODE) {
          // InitializeConditions for DiscreteIntegrator: '<S10>/Discrete-Time Integrator' 
          c07_car0_DW.DiscreteTimeIntegrator_DSTATE =
            c07_car0_P.DiscreteTimeIntegrator_IC_g;

          // SystemReset for Atomic SubSystem: '<S10>/Feed-Forward Control'
          // InitializeConditions for DiscreteIntegrator: '<S18>/int1'
          c07_car0_DW.int1_DSTATE = c07_car0_P.int1_IC;

          // SystemReset for MATLAB Function: '<S15>/poly5_ff'
          c07_car0_DW.c_not_empty = false;

          // End of SystemReset for SubSystem: '<S10>/Feed-Forward Control'
          c07_car0_DW.PositionControl_MODE = true;
        }

        // Outputs for Atomic SubSystem: '<S10>/Feed-Forward Control'
        // MATLAB Function: '<S15>/poly5_ff' incorporates:
        //   DiscreteIntegrator: '<S10>/Discrete-Time Integrator'
        //   DiscreteIntegrator: '<S18>/int1'

        c07_car0_B.t = c07_car0_DW.int1_DSTATE;
        if ((!c07_car0_DW.c_not_empty) || (c07_car0_DW.int1_DSTATE <
             2.22044605E-16F)) {
          c07_car0_DW.te = 15.0F * c07_car0_B.In1.xref / (8.0F *
            c07_car0_B.In1.vmax);
          c07_car0_DW.c[0] = 65536.0F * c07_car0_rt_powf_snf(c07_car0_B.In1.vmax,
            5.0F) / (253125.0F * c07_car0_rt_powf_snf(c07_car0_B.In1.xref, 4.0F));
          c07_car0_DW.c[1] = -(4096.0F * c07_car0_rt_powf_snf
                               (c07_car0_B.In1.vmax, 4.0F)) / (3375.0F *
            c07_car0_rt_powf_snf(c07_car0_B.In1.xref, 3.0F));
          c07_car0_DW.c[2] = 1024.0F * c07_car0_rt_powf_snf(c07_car0_B.In1.vmax,
            3.0F) / (c07_car0_B.In1.xref * c07_car0_B.In1.xref * 675.0F);
          c07_car0_DW.c[3] = 0.0F;
          c07_car0_DW.c[4] = 0.0F;
          c07_car0_DW.c[5] = c07_car0_DW.DiscreteTimeIntegrator_DSTATE;
          c07_car0_DW.c_not_empty = true;
          c07_car0_B.cd1[0] = 0.0F;
          c07_car0_B.cd1[1] = 5.0F * c07_car0_DW.c[0];
          c07_car0_B.cd1[2] = 4.0F * c07_car0_DW.c[1];
          c07_car0_B.cd1[3] = 3.0F * c07_car0_DW.c[2];
          c07_car0_B.cd1[4] = 0.0F;
          c07_car0_B.cd1[5] = 0.0F;
          c07_car0_B.cd2[0] = 0.0F;
          c07_car0_B.cd2[1] = 0.0F;
          c07_car0_B.cd2[2] = 4.0F * c07_car0_B.cd1[1];
          c07_car0_B.cd2[3] = 3.0F * c07_car0_B.cd1[2];
          c07_car0_B.cd2[4] = 2.0F * c07_car0_B.cd1[3];
          c07_car0_B.cd2[5] = 0.0F;
          c07_car0_B.a_tmp = c07_car0_P.poly5_ff_P_cv_kr *
            c07_car0_P.poly5_ff_P_p_k;
          c07_car0_B.a_c = c07_car0_P.P_cv_Ti * c07_car0_P.P_p_T
            * c07_car0_P.P_p_Tt / c07_car0_B.a_tmp;
          c07_car0_B.b_a = (c07_car0_P.P_p_T + c07_car0_P.P_p_Tt) *
            c07_car0_P.P_cv_Ti / c07_car0_B.a_tmp;
          c07_car0_B.a_tmp = (1.0 / c07_car0_B.a_tmp + 1.0) * c07_car0_P.P_cv_Ti;
          c07_car0_B.Switch = static_cast<real32_T>(c07_car0_B.a_c) * 0.0F;
          c07_car0_B.a[0] = c07_car0_B.Switch;
          c07_car0_B.a[1] = c07_car0_B.Switch;
          c07_car0_B.a[2] = c07_car0_B.Switch;
          c07_car0_B.a[3] = 3.0F * c07_car0_B.cd2[2] * static_cast<real32_T>
            (c07_car0_B.a_c);
          c07_car0_B.a[4] = 2.0F * c07_car0_B.cd2[3] * static_cast<real32_T>
            (c07_car0_B.a_c);
          c07_car0_B.a[5] = static_cast<real32_T>(c07_car0_B.a_c) *
            c07_car0_B.cd2[4];
          for (c07_car0_B.i = 0; c07_car0_B.i <= 0; c07_car0_B.i += 4) {
            tmp = _mm_loadu_ps(&c07_car0_B.cd2[c07_car0_B.i]);
            tmp_0 = _mm_loadu_ps(&c07_car0_B.a[c07_car0_B.i]);
            tmp_1 = _mm_loadu_ps(&c07_car0_B.cd1[c07_car0_B.i]);
            tmp_2 = _mm_loadu_ps(&c07_car0_DW.c[c07_car0_B.i]);
            _mm_storeu_ps(&c07_car0_DW.cff[c07_car0_B.i], _mm_add_ps(_mm_add_ps
              (_mm_add_ps(_mm_mul_ps(_mm_set1_ps(static_cast<real32_T>
              (c07_car0_B.b_a)), tmp), tmp_0), _mm_mul_ps(_mm_set1_ps(
              static_cast<real32_T>(c07_car0_B.a_tmp)), tmp_1)), tmp_2));
          }

          for (c07_car0_B.i = 4; c07_car0_B.i < 6; c07_car0_B.i++) {
            c07_car0_DW.cff[c07_car0_B.i] = ((static_cast<real32_T>
              (c07_car0_B.b_a) * c07_car0_B.cd2[c07_car0_B.i] +
              c07_car0_B.a[c07_car0_B.i]) + static_cast<real32_T>
              (c07_car0_B.a_tmp) * c07_car0_B.cd1[c07_car0_B.i]) +
              c07_car0_DW.c[c07_car0_B.i];
          }
        }

        if (c07_car0_DW.int1_DSTATE > c07_car0_DW.te) {
          c07_car0_B.t = c07_car0_DW.te;
        }

        c07_car0_B.wp = c07_car0_DW.c[0];
        c07_car0_B.w = c07_car0_DW.cff[0];
        for (c07_car0_B.i = 0; c07_car0_B.i < 5; c07_car0_B.i++) {
          c07_car0_B.wp = c07_car0_B.t * c07_car0_B.wp +
            c07_car0_DW.c[c07_car0_B.i + 1];
          c07_car0_B.w = c07_car0_B.t * c07_car0_B.w +
            c07_car0_DW.cff[c07_car0_B.i + 1];
        }

        // Outputs for Enabled SubSystem: '<S15>/Gvp1' incorporates:
        //   EnablePort: '<S16>/Enable'

        if (c07_car0_B.t < c07_car0_DW.te) {
          if (!c07_car0_DW.Gvp1_MODE) {
            // InitializeConditions for UnitDelay: '<S16>/Unit Delay1'
            c07_car0_DW.UnitDelay1_DSTATE =
              c07_car0_P.UnitDelay1_InitialCondition;

            // InitializeConditions for UnitDelay: '<S16>/Unit Delay2'
            c07_car0_DW.UnitDelay2_DSTATE =
              c07_car0_P.UnitDelay2_InitialCondition;

            // InitializeConditions for UnitDelay: '<S16>/Unit Delay'
            c07_car0_DW.UnitDelay_DSTATE = c07_car0_P.UnitDelay_InitialCondition;
            c07_car0_DW.Gvp1_MODE = true;
          }

          // Switch: '<S16>/Switch' incorporates:
          //   Constant: '<S16>/Constant1'
          //   Sum: '<S16>/Subtract'
          //   UnitDelay: '<S16>/Unit Delay'
          //   UnitDelay: '<S16>/Unit Delay2'

          if (c07_car0_DW.UnitDelay2_DSTATE) {
            c07_car0_B.dx = c07_car0_P.Constant1_Value_m;
          } else {
            c07_car0_B.dx = c07_car0_B.w - c07_car0_DW.UnitDelay_DSTATE;
          }

          // Gain: '<S16>/Gain1' incorporates:
          //   Gain: '<S16>/Gain'
          //   Gain: '<S16>/Gain2'
          //   Sum: '<S16>/Add'
          //   Switch: '<S16>/Switch'
          //   UnitDelay: '<S16>/Unit Delay1'

          c07_car0_B.Gain1 = (c07_car0_P.Gain_Gain *
                              c07_car0_DW.UnitDelay1_DSTATE +
                              c07_car0_P.Gain2_Gain * c07_car0_B.dx) *
            c07_car0_P.Gain1_Gain;

          // Update for UnitDelay: '<S16>/Unit Delay1'
          c07_car0_DW.UnitDelay1_DSTATE = c07_car0_B.Gain1;

          // Update for UnitDelay: '<S16>/Unit Delay2' incorporates:
          //   Constant: '<S16>/Constant'

          c07_car0_DW.UnitDelay2_DSTATE = c07_car0_P.Constant_Value_i;

          // Update for UnitDelay: '<S16>/Unit Delay'
          c07_car0_DW.UnitDelay_DSTATE = c07_car0_B.w;
        } else if (c07_car0_DW.Gvp1_MODE) {
          // Disable for Gain: '<S16>/Gain1' incorporates:
          //   Outport: '<S16>/uvp'

          c07_car0_B.Gain1 = c07_car0_P.uvp_Y0;
          c07_car0_DW.Gvp1_MODE = false;
        }

        // End of Outputs for SubSystem: '<S15>/Gvp1'

        // Update for DiscreteIntegrator: '<S18>/int1' incorporates:
        //   Constant: '<S18>/Constant1'
        //   MATLAB Function: '<S15>/poly5_ff'

        c07_car0_DW.int1_DSTATE += c07_car0_P.int1_gainval *
          c07_car0_P.Constant1_Value_mz;

        // End of Outputs for SubSystem: '<S10>/Feed-Forward Control'

        // ManualSwitch: '<S10>/Manual Switch' incorporates:
        //   Constant: '<S10>/Constant'

        if (c07_car0_P.ManualSwitch_CurrentSetting == 1) {
          c07_car0_B.dx = c07_car0_P.Constant_Value_e;
        } else {
          c07_car0_B.dx = c07_car0_B.Gain1;
        }

        // Sum: '<S10>/Manipulation Signal' incorporates:
        //   DiscreteIntegrator: '<S10>/Discrete-Time Integrator'
        //   Gain: '<S10>/Feed-Back Control'
        //   ManualSwitch: '<S10>/Manual Switch'
        //   Sum: '<S10>/Add'

        c07_car0_B.Saturation = (c07_car0_B.wp -
          c07_car0_DW.DiscreteTimeIntegrator_DSTATE) * c07_car0_P.P_cx_k +
          c07_car0_B.dx;

        // Saturate: '<S10>/Saturation'
        if (c07_car0_B.Saturation > c07_car0_P.Saturation_UpperSat) {
          // Sum: '<S10>/Manipulation Signal' incorporates:
          //   Saturate: '<S10>/Saturation'

          c07_car0_B.Saturation = c07_car0_P.Saturation_UpperSat;
        } else if (c07_car0_B.Saturation < c07_car0_P.Saturation_LowerSat) {
          // Sum: '<S10>/Manipulation Signal' incorporates:
          //   Saturate: '<S10>/Saturation'

          c07_car0_B.Saturation = c07_car0_P.Saturation_LowerSat;
        }

        // End of Saturate: '<S10>/Saturation'

        // Switch: '<S5>/Switch'
        c07_car0_B.w = c07_car0_B.Saturation;
      } else {
        if (c07_car0_DW.PositionControl_MODE) {
          // Disable for Atomic SubSystem: '<S10>/Feed-Forward Control'
          // Disable for Enabled SubSystem: '<S15>/Gvp1'
          if (c07_car0_DW.Gvp1_MODE) {
            // Disable for Gain: '<S16>/Gain1' incorporates:
            //   Outport: '<S16>/uvp'

            c07_car0_B.Gain1 = c07_car0_P.uvp_Y0;
            c07_car0_DW.Gvp1_MODE = false;
          }

          // End of Disable for SubSystem: '<S15>/Gvp1'
          // End of Disable for SubSystem: '<S10>/Feed-Forward Control'
          c07_car0_DW.PositionControl_MODE = false;
        }

        // Switch: '<S5>/Switch'
        c07_car0_B.w = c07_car0_B.In1.vmax;
      }

      // End of Outputs for SubSystem: '<S5>/Position Control '

      // Selector: '<S5>/Selector' incorporates:
      //   Constant: '<Root>/carid'
      //   Constant: '<S7>/Constant'
      //   MATLAB Function: '<S15>/poly5_ff'
      //   MATLAB Function: '<S42>/MATLAB Function'
      //   RelationalOperator: '<S7>/Compare'

      c07_car0_B.t = c07_car0_B.In1_o.list[c07_car0_P.carid_Value].v;

      // Outputs for Atomic SubSystem: '<S5>/Speed Control'
      // Sum: '<S20>/e' incorporates:
      //   Selector: '<S5>/Selector'

      c07_car0_B.e = c07_car0_B.w - c07_car0_B.t;

      // Outputs for Enabled SubSystem: '<S22>/I' incorporates:
      //   EnablePort: '<S23>/Enable'

      if (!c07_car0_DW.LoopBreak_DSTATE) {
        // Sum: '<S23>/ui' incorporates:
        //   Gain: '<S23>/dt Ti'
        //   UnitDelay: '<S23>/uiold'

        c07_car0_B.ui = c07_car0_P.dtTi_Gain * c07_car0_B.e +
          c07_car0_DW.uiold_DSTATE_b;

        // Update for UnitDelay: '<S23>/uiold'
        c07_car0_DW.uiold_DSTATE_b = c07_car0_B.ui;
      }

      // End of Outputs for SubSystem: '<S22>/I'

      // Gain: '<S20>/kp' incorporates:
      //   Gain: '<S21>/Td Ta'
      //   Logic: '<S22>/no windup'
      //   Sum: '<S20>/usum'
      //   Sum: '<S21>/Add'
      //   UnitDelay: '<S12>/Loop Break'
      //   UnitDelay: '<S21>/uiold'

      c07_car0_B.Switch = ((c07_car0_B.e - c07_car0_DW.uiold_DSTATE) *
                           c07_car0_P.TdTa_Gain + (c07_car0_B.e + c07_car0_B.ui))
        * c07_car0_P.kp_Gain;

      // Saturate: '<S12>/Saturation'
      if (c07_car0_B.Switch > c07_car0_P.P_p_un_max) {
        c07_car0_B.wp = c07_car0_P.P_p_un_max;
      } else if (c07_car0_B.Switch < c07_car0_P.P_p_un_min) {
        c07_car0_B.wp = c07_car0_P.P_p_un_min;
      } else {
        c07_car0_B.wp = c07_car0_B.Switch;
      }

      // End of Saturate: '<S12>/Saturation'

      // RelationalOperator: '<S12>/Relational Operator' incorporates:
      //   UnitDelay: '<S12>/Loop Break'

      c07_car0_DW.LoopBreak_DSTATE = (c07_car0_B.wp != c07_car0_B.Switch);

      // Update for UnitDelay: '<S21>/uiold'
      c07_car0_DW.uiold_DSTATE = c07_car0_B.e;

      // End of Outputs for SubSystem: '<S5>/Speed Control'

      // Outputs for Atomic SubSystem: '<S5>/Reference Path'
      // MATLAB Function: '<S11>/Target Course' incorporates:
      //   BusCreator generated from: '<S11>/Target Course'
      //   Constant: '<Root>/carid'
      //   MATLAB Function: '<S42>/MATLAB Function'
      //   Selector: '<S5>/Selector'

      c07_car0_B.Switch = c07_car0_B.In1_o.list[c07_car0_P.carid_Value].s[0];
      c07_car0_B.e = c07_car0_B.In1_o.list[c07_car0_P.carid_Value].s[1];
      if (c07_car0_B.In1.breaks_SL_Info.CurrentLength > 0U) {
        c07_car0_B.u = c07_car0_B.In1.breaks_SL_Info.CurrentLength;
        if (c07_car0_B.In1.breaks_SL_Info.CurrentLength > 2147483647U) {
          c07_car0_B.u = 2147483647U;
        }

        c07_car0_B.n = static_cast<int32_T>(c07_car0_B.u);
        c07_car0_B.dmin = (rtInfF);
        c07_car0_B.bidx1 = -1;
        std::memset(&c07_car0_B.d[0], 0, 200U * sizeof(real32_T));
        for (c07_car0_B.i = 0; c07_car0_B.i < c07_car0_B.n; c07_car0_B.i++) {
          c07_car0_B.x12 = c07_car0_B.rtb_msg_points[3 * c07_car0_B.i + 1] -
            c07_car0_B.Switch;
          c07_car0_B.dx = c07_car0_B.rtb_msg_points[3 * c07_car0_B.i + 2] -
            c07_car0_B.e;
          c07_car0_B.x12 = c07_car0_B.x12 * c07_car0_B.x12 + c07_car0_B.dx *
            c07_car0_B.dx;
          c07_car0_B.d[c07_car0_B.i] = c07_car0_B.x12;
          if (c07_car0_B.x12 < c07_car0_B.dmin) {
            c07_car0_B.dmin = c07_car0_B.x12;
            c07_car0_B.bidx1 = c07_car0_B.i;
          }
        }

        c07_car0_B.i = c07_car0_B.bidx1;
        if (c07_car0_B.bidx1 + 1 > 2147483646) {
          c07_car0_B.n = MAX_int32_T;
        } else {
          c07_car0_B.n = c07_car0_B.bidx1 + 2;
        }

        if (c07_car0_B.In1.periodic) {
          if (c07_car0_B.bidx1 < 1) {
            c07_car0_B.i = static_cast<int32_T>(c07_car0_B.u) - 1;
          }

          if (c07_car0_B.n > static_cast<int32_T>(c07_car0_B.u)) {
            c07_car0_B.n = 2;
          }
        }

        if ((c07_car0_B.i >= 1) && (c07_car0_B.i <= static_cast<int32_T>
             (c07_car0_B.u))) {
          if (c07_car0_B.n > static_cast<int32_T>(c07_car0_B.u)) {
            c07_car0_B.n = c07_car0_B.bidx1 + 1;
            c07_car0_B.bidx1 = c07_car0_B.i - 1;
          } else if (c07_car0_B.d[c07_car0_B.i - 1] < c07_car0_B.d[c07_car0_B.n
                     - 1]) {
            c07_car0_B.n = c07_car0_B.bidx1 + 1;
            c07_car0_B.bidx1 = c07_car0_B.i - 1;
          }
        }

        c07_car0_B.i = (c07_car0_B.n - 1) * 3;
        c07_car0_B.d12_tmp = c07_car0_B.rtb_msg_points[3 * c07_car0_B.bidx1 + 1];
        c07_car0_B.d12[0] = c07_car0_B.rtb_msg_points[c07_car0_B.i + 1] -
          c07_car0_B.d12_tmp;
        c07_car0_B.deltax = c07_car0_B.rtb_msg_points[3 * c07_car0_B.bidx1 + 2];
        c07_car0_B.d12[1] = c07_car0_B.rtb_msg_points[c07_car0_B.i + 2] -
          c07_car0_B.deltax;
        c07_car0_B.dmin = c07_car0_B.rtb_msg_points[3 * c07_car0_B.bidx1];
        c07_car0_B.x12 = c07_car0_B.rtb_msg_points[c07_car0_B.i] -
          c07_car0_B.dmin;
        if (c07_car0_B.In1.periodic) {
          c07_car0_B.dx = c07_car0_B.rtb_msg_points[(static_cast<int32_T>
            (c07_car0_B.In1.breaks_SL_Info.CurrentLength) - 1) * 3];
          if (c07_car0_B.x12 > c07_car0_B.dx) {
            c07_car0_B.x12 -= c07_car0_B.dx;
          } else if (c07_car0_B.x12 < 0.0F) {
            c07_car0_B.x12 += c07_car0_B.dx;
          }
        }

        c07_car0_B.dx = ((c07_car0_B.Switch - c07_car0_B.d12_tmp) *
                         c07_car0_B.d12[0] + (c07_car0_B.e - c07_car0_B.deltax) *
                         c07_car0_B.d12[1]) * c07_car0_B.x12 / (c07_car0_B.d12[0]
          * c07_car0_B.d12[0] + c07_car0_B.d12[1] * c07_car0_B.d12[1]);
        if (c07_car0_B.dx < 0.0F) {
          c07_car0_B.dx -= c07_car0_B.dx;
        } else if (c07_car0_B.dx > c07_car0_B.x12) {
          c07_car0_B.dx = c07_car0_B.x12;
        }

        c07_car0_B.dx += c07_car0_B.dmin;
        c07_car0_B.d12_tmp = c07_car0_B.dx;
        c07_car0_B.n = 0;
        exitg1 = false;
        while ((!exitg1) && (c07_car0_B.n < 3)) {
          for (c07_car0_B.i = 0; c07_car0_B.i < 200; c07_car0_B.i++) {
            c07_car0_B.d[c07_car0_B.i] = c07_car0_B.rtb_msg_points[3 *
              c07_car0_B.i];
          }

          c07_car0_mbc_ppval(c07_car0_B.In1.breaks_SL_Info.CurrentLength,
                             c07_car0_B.d, c07_car0_B.rtb_msg_coefs,
                             c07_car0_B.d12_tmp, c07_car0_B.bidx1 + 1,
                             c07_car0_B.d12, c07_car0_B.sdv, c07_car0_B.sddv,
                             &c07_car0_B.i);
          c07_car0_B.deltax = c07_car0_B.Switch - c07_car0_B.d12[0];
          c07_car0_B.ddd_tmp = c07_car0_B.e - c07_car0_B.d12[1];
          c07_car0_B.ddd = ((1.0F - c07_car0_B.deltax * c07_car0_B.sddv[0]) -
                            c07_car0_B.ddd_tmp * c07_car0_B.sddv[1]) * 2.0F;
          if (std::abs(c07_car0_B.ddd) < 0.001) {
            exitg1 = true;
          } else {
            c07_car0_B.deltax = -((c07_car0_B.deltax * c07_car0_B.sdv[0] +
              c07_car0_B.ddd_tmp * c07_car0_B.sdv[1]) * -2.0F) / c07_car0_B.ddd;
            c07_car0_B.d12_tmp += c07_car0_B.deltax;
            if (std::abs(c07_car0_B.deltax) < 0.001) {
              exitg1 = true;
            } else {
              c07_car0_B.n++;
            }
          }
        }

        if (c07_car0_B.d12_tmp < c07_car0_B.dmin) {
          c07_car0_B.d12_tmp = c07_car0_B.dx;
        } else if (c07_car0_B.d12_tmp > c07_car0_B.dmin + c07_car0_B.x12) {
          c07_car0_B.d12_tmp = c07_car0_B.dx;
        }

        for (c07_car0_B.i = 0; c07_car0_B.i < 200; c07_car0_B.i++) {
          c07_car0_B.d[c07_car0_B.i] = c07_car0_B.rtb_msg_points[3 *
            c07_car0_B.i];
        }

        c07_car0_mbc_ppval(c07_car0_B.In1.breaks_SL_Info.CurrentLength,
                           c07_car0_B.d, c07_car0_B.rtb_msg_coefs,
                           c07_car0_B.d12_tmp, c07_car0_B.bidx1 + 1,
                           c07_car0_B.d12, c07_car0_B.sdv, c07_car0_B.sddv,
                           &c07_car0_B.i);
        c07_car0_B.Switch = c07_car0_B.w * static_cast<real32_T>
          (c07_car0_P.P_cy_delta_Tt) + c07_car0_B.d12_tmp;
        if (c07_car0_B.In1.periodic) {
          c07_car0_B.dx = c07_car0_B.rtb_msg_points[(static_cast<int32_T>
            (c07_car0_B.In1.breaks_SL_Info.CurrentLength) - 1) * 3];
          if (c07_car0_B.Switch > c07_car0_B.dx) {
            c07_car0_B.Switch -= c07_car0_B.dx;
          } else if (c07_car0_B.d12_tmp < 0.0F) {
            c07_car0_B.Switch += c07_car0_B.dx;
          }
        }

        c07_car0_B.i = 0;
        c07_car0_B.dx = c07_car0_B.rtb_msg_points[(static_cast<int32_T>
          (c07_car0_B.In1.breaks_SL_Info.CurrentLength) - 1) * 3];
        if (c07_car0_B.Switch > c07_car0_B.dx) {
          c07_car0_B.i = 1;
        }

        c07_car0_B.Switch -= c07_car0_B.dx * static_cast<real32_T>(c07_car0_B.i);
        c07_car0_B.bidx1 = 1;
        c07_car0_B.u = c07_car0_B.In1.breaks_SL_Info.CurrentLength;
        if (c07_car0_B.In1.breaks_SL_Info.CurrentLength > 2147483647U) {
          c07_car0_B.u = 2147483647U;
        }

        c07_car0_B.n = static_cast<int32_T>(c07_car0_B.u);
        while (c07_car0_B.bidx1 < c07_car0_B.n - 1) {
          if ((c07_car0_B.bidx1 < 0) && (c07_car0_B.n < MIN_int32_T
               - c07_car0_B.bidx1)) {
            c07_car0_B.i = MIN_int32_T;
          } else if ((c07_car0_B.bidx1 > 0) && (c07_car0_B.n > MAX_int32_T
                      - c07_car0_B.bidx1)) {
            c07_car0_B.i = MAX_int32_T;
          } else {
            c07_car0_B.i = c07_car0_B.bidx1 + c07_car0_B.n;
          }

          c07_car0_B.i = static_cast<int32_T>(std::floor(static_cast<real32_T>
            (c07_car0_B.i) / 2.0F));
          c07_car0_B.dx = c07_car0_B.rtb_msg_points[(c07_car0_B.i - 1) * 3];
          if (c07_car0_B.Switch >= c07_car0_B.dx) {
            c07_car0_B.bidx1 = c07_car0_B.i;
          } else if (c07_car0_B.Switch < c07_car0_B.dx) {
            c07_car0_B.n = c07_car0_B.i;
          }
        }

        if (c07_car0_B.bidx1 > 1073741823) {
          c07_car0_B.i = MAX_int32_T;
          c07_car0_B.n = c07_car0_B.i - 1;
        } else if (c07_car0_B.bidx1 <= -1073741824) {
          c07_car0_B.n = MIN_int32_T;
        } else {
          c07_car0_B.i = c07_car0_B.bidx1 << 1;
          c07_car0_B.n = c07_car0_B.i - 1;
        }

        for (c07_car0_B.i = 0; c07_car0_B.i < 4; c07_car0_B.i++) {
          c07_car0_B.c_tmp = 400 * c07_car0_B.i + c07_car0_B.n;
          c07_car0_B.c_tmp_g = c07_car0_B.i << 1;
          c07_car0_B.c[c07_car0_B.c_tmp_g] =
            c07_car0_B.rtb_msg_coefs[c07_car0_B.c_tmp - 1];
          c07_car0_B.c[c07_car0_B.c_tmp_g + 1] =
            c07_car0_B.rtb_msg_coefs[c07_car0_B.c_tmp];
        }

        c07_car0_B.dmin = c07_car0_B.Switch - c07_car0_B.rtb_msg_points
          [(c07_car0_B.bidx1 - 1) * 3];
        c07_car0_B.x12 = 2.0F * c07_car0_B.c[2];
        c07_car0_B.Switch = (3.0F * c07_car0_B.c[0] * c07_car0_B.dmin +
                             c07_car0_B.x12) * c07_car0_B.dmin + c07_car0_B.c[4];
        c07_car0_B.dx = 6.0F * c07_car0_B.c[0] * c07_car0_B.dmin +
          c07_car0_B.x12;
        c07_car0_B.x12 = 2.0F * c07_car0_B.c[3];
        c07_car0_B.e = (3.0F * c07_car0_B.c[1] * c07_car0_B.dmin +
                        c07_car0_B.x12) * c07_car0_B.dmin + c07_car0_B.c[5];
        c07_car0_B.w_e[1] = c07_car0_rt_atan2f_snf(c07_car0_B.sdv[1],
          c07_car0_B.sdv[0]);
        c07_car0_B.w_e[2] = c07_car0_B.d12[0];
        c07_car0_B.w_e[3] = c07_car0_B.d12[1];
        c07_car0_B.w_e[4] = ((6.0F * c07_car0_B.c[1] * c07_car0_B.dmin +
                              c07_car0_B.x12) * c07_car0_B.Switch -
                             c07_car0_B.dx * c07_car0_B.e) /
          c07_car0_rt_powf_snf(std::sqrt(c07_car0_B.Switch * c07_car0_B.Switch +
          c07_car0_B.e * c07_car0_B.e), 3.0F);
      } else {
        for (c07_car0_B.i = 0; c07_car0_B.i < 5; c07_car0_B.i++) {
          c07_car0_B.w_e[c07_car0_B.i] = 0.0F;
        }
      }

      c07_car0_B.Switch = c07_car0_B.w_e[2] -
        c07_car0_B.In1_o.list[c07_car0_P.carid_Value].s[0];
      c07_car0_B.e = c07_car0_B.w_e[3] -
        c07_car0_B.In1_o.list[c07_car0_P.carid_Value].s[1];
      if (std::sqrt(c07_car0_B.Switch * c07_car0_B.Switch + c07_car0_B.e *
                    c07_car0_B.e) > 5.0 * c07_car0_P.TargetCourse_P_p_l) {
        c07_car0_B.w_e[1] = c07_car0_rt_atan2f_snf(c07_car0_B.e,
          c07_car0_B.Switch);
        c07_car0_B.w_e[4] = 0.0F;
      }

      // End of MATLAB Function: '<S11>/Target Course'
      // End of Outputs for SubSystem: '<S5>/Reference Path'

      // Outputs for Atomic SubSystem: '<S5>/Lateral Control'
      // Sum: '<S9>/Add' incorporates:
      //   Constant: '<Root>/carid'
      //   Selector: '<S5>/Selector'

      c07_car0_B.e = c07_car0_B.In1_o.list[c07_car0_P.carid_Value].psi -
        c07_car0_B.w_e[1];

      // Switch: '<S9>/Switch' incorporates:
      //   Saturate: '<S9>/Negative case'

      if (c07_car0_B.w >= c07_car0_P.Switch_Threshold) {
        // Saturate: '<S9>/Positive case'
        if (c07_car0_B.w > c07_car0_P.Positivecase_UpperSat) {
          c07_car0_B.Switch = c07_car0_P.Positivecase_UpperSat;
        } else if (c07_car0_B.w < c07_car0_P.P_cy_v_min) {
          c07_car0_B.Switch = c07_car0_P.P_cy_v_min;
        } else {
          c07_car0_B.Switch = c07_car0_B.w;
        }
      } else if (c07_car0_B.w > c07_car0_P.Negativecase_UpperSat) {
        // Saturate: '<S9>/Negative case' incorporates:
        //   Saturate: '<S9>/Positive case'

        c07_car0_B.Switch = c07_car0_P.Negativecase_UpperSat;
      } else if (c07_car0_B.w < c07_car0_P.Negativecase_LowerSat) {
        // Saturate: '<S9>/Negative case' incorporates:
        //   Saturate: '<S9>/Positive case'

        c07_car0_B.Switch = c07_car0_P.Negativecase_LowerSat;
      } else {
        // Saturate: '<S9>/Negative case' incorporates:
        //   Saturate: '<S9>/Positive case'

        c07_car0_B.Switch = c07_car0_B.w;
      }

      // End of Switch: '<S9>/Switch'

      // Sum: '<S13>/Add3' incorporates:
      //   Constant: '<Root>/carid'
      //   Product: '<S13>/Product'
      //   Product: '<S13>/Product1'
      //   Selector: '<S5>/Selector'
      //   Sum: '<S13>/Add1'
      //   Sum: '<S13>/Add2'
      //   Trigonometry: '<S13>/Closest neighbor4'

      c07_car0_B.w = (c07_car0_B.In1_o.list[c07_car0_P.carid_Value].s[1] -
                      c07_car0_B.w_e[3]) * std::cos(c07_car0_B.w_e[1]) -
        (c07_car0_B.In1_o.list[c07_car0_P.carid_Value].s[0] - c07_car0_B.w_e[2])
        * std::sin(c07_car0_B.w_e[1]);

      // DiscreteIntegrator: '<S9>/Discrete-Time Integrator'
      c07_car0_DW.DiscreteTimeIntegrator_DSTATE_g +=
        c07_car0_P.DiscreteTimeIntegrator_gainval * c07_car0_B.w;

      // End of Outputs for SubSystem: '<S5>/Lateral Control'

      // Update for Enabled SubSystem: '<S5>/Position Control ' incorporates:
      //   EnablePort: '<S10>/Enable'

      if (c07_car0_DW.PositionControl_MODE) {
        // Update for DiscreteIntegrator: '<S10>/Discrete-Time Integrator'
        c07_car0_DW.DiscreteTimeIntegrator_DSTATE +=
          c07_car0_P.DiscreteTimeIntegrator_gainva_a * c07_car0_B.t;
      }

      // End of Update for SubSystem: '<S5>/Position Control '
      // End of Outputs for SubSystem: '<S1>/Motion Control No ACC'

      // BusAssignment: '<S25>/Bus Assignment' incorporates:
      //   BusCreator: '<S5>/Bus Creator'
      //   Constant: '<Root>/carid'
      //   Constant: '<S27>/Constant'

      c07_car0_B.BusAssignment = c07_car0_P.Constant_Value_kq;
      c07_car0_B.BusAssignment.carid = c07_car0_P.carid_Value;

      // Outputs for Atomic SubSystem: '<S1>/Motion Control No ACC'
      c07_car0_B.BusAssignment.cmd = c07_car0_B.cmd_l;
      c07_car0_B.BusAssignment.pedals = c07_car0_B.wp;

      // Outputs for Atomic SubSystem: '<S5>/Lateral Control'
      // Sum: '<S9>/Add1' incorporates:
      //   Gain: '<S9>/kff'
      //   Gain: '<S9>/ki'
      //   Gain: '<S9>/kpsi'
      //   Gain: '<S9>/ky'
      //   MATLAB Function: '<S9>/Normalize circle'
      //   Product: '<S9>/Divide'
      //   Product: '<S9>/Divide1'
      //   Product: '<S9>/Product'
      //   Trigonometry: '<S9>/Trigonometric Function'

      c07_car0_B.t = (((c07_car0_B.e - std::floor(c07_car0_B.e / 6.28318548F +
        0.5F) * 6.28318548F) * c07_car0_P.kpsi_Gain / c07_car0_B.Switch + std::
                       atan(c07_car0_P.kff_Gain * c07_car0_B.w_e[4])) +
                      c07_car0_P.ky_Gain * c07_car0_B.w / (c07_car0_B.Switch *
        c07_car0_B.Switch)) + c07_car0_P.ki_Gain *
        c07_car0_DW.DiscreteTimeIntegrator_DSTATE_g;

      // Saturate: '<S9>/Saturation'
      if (c07_car0_B.t > c07_car0_P.P_p_delta_max) {
        c07_car0_B.t = c07_car0_P.P_p_delta_max;
      } else if (c07_car0_B.t < c07_car0_P.P_p_delta_min) {
        c07_car0_B.t = c07_car0_P.P_p_delta_min;
      }

      // BusAssignment: '<S25>/Bus Assignment' incorporates:
      //   Gain: '<S9>/deltamax'
      //   Saturate: '<S9>/Saturation'

      c07_car0_B.BusAssignment.steering = c07_car0_P.deltamax_Gain *
        c07_car0_B.t;

      // End of Outputs for SubSystem: '<S5>/Lateral Control'
      // End of Outputs for SubSystem: '<S1>/Motion Control No ACC'
      c07_car0_B.BusAssignment.cpseq = c07_car0_B.BusAssignment_b;

      // MATLABSystem: '<S28>/SinkBlock'
      Pub_c07_car0_2034.publish(&c07_car0_B.BusAssignment);
      c07_car0_B.cmd = c07_car0_P.CarInputsCmdHalt;
      c07_car0_B.pedals = c07_car0_P.Constant1_Value_n;
      c07_car0_B.steering = c07_car0_P.Constant2_Value;
      c07_car0_B.cpseq = c07_car0_P.P_cpseq;
    } else if (c07_car0_DW.MotionControlandcarinputsmsg_MO) {
      // Disable for Atomic SubSystem: '<S1>/Motion Control No ACC'
      // Disable for Enabled SubSystem: '<S5>/Position Control '
      if (c07_car0_DW.PositionControl_MODE) {
        // Disable for Atomic SubSystem: '<S10>/Feed-Forward Control'
        // Disable for Enabled SubSystem: '<S15>/Gvp1'
        if (c07_car0_DW.Gvp1_MODE) {
          // Disable for Gain: '<S16>/Gain1' incorporates:
          //   Outport: '<S16>/uvp'

          c07_car0_B.Gain1 = c07_car0_P.uvp_Y0;
          c07_car0_DW.Gvp1_MODE = false;
        }

        // End of Disable for SubSystem: '<S15>/Gvp1'
        // End of Disable for SubSystem: '<S10>/Feed-Forward Control'
        c07_car0_DW.PositionControl_MODE = false;
      }

      // End of Disable for SubSystem: '<S5>/Position Control '
      // End of Disable for SubSystem: '<S1>/Motion Control No ACC'
      c07_car0_DW.MotionControlandcarinputsmsg_MO = false;
    }

    // End of Logic: '<Root>/AND'
    // End of Outputs for SubSystem: '<Root>/Motion Control and carinputs msg'

    // Outport: '<Root>/carinputs1' incorporates:
    //   BusCreator generated from: '<Root>/carinputs1'
    //   Constant: '<S24>/Constant3'

    c07_car0_Y.carinputs1.cmd = c07_car0_B.cmd;
    c07_car0_Y.carinputs1.pedals = c07_car0_B.pedals;
    c07_car0_Y.carinputs1.steering = c07_car0_B.steering;
    c07_car0_Y.carinputs1.cpseq = c07_car0_B.cpseq;

    // MATLABSystem: '<S34>/SinkBlock' incorporates:
    //   Constant: '<Root>/carid'
    //   Selector: '<S33>/Selector'

    Pub_c07_car0_2052.publish(&c07_car0_B.In1_o.list[c07_car0_P.carid_Value]);

    // Outport: '<Root>/default' incorporates:
    //   Constant: '<Root>/Constant'

    c07_car0_Y.default_j = c07_car0_P.Constant_Value_fm;
  }

  rate_scheduler((&c07_car0_M));
}

// Model initialize function
void c07_car0::initialize()
{
  // InitializeConditions for UnitDelay: '<S42>/Unit Delay'
  c07_car0_DW.UnitDelay_DSTATE_l = c07_car0_P.UnitDelay_InitialCondition_l;

  // InitializeConditions for UnitDelay: '<S33>/Unit Delay'
  c07_car0_DW.UnitDelay_DSTATE_n = c07_car0_P.UnitDelay_InitialCondition_g;

  // SystemInitialize for Enabled SubSystem: '<S35>/Enabled Subsystem'
  // SystemInitialize for SignalConversion generated from: '<S37>/In1' incorporates:
  //   Outport: '<S37>/Out1'

  c07_car0_B.In1_o = c07_car0_P.Out1_Y0_f;

  // End of SystemInitialize for SubSystem: '<S35>/Enabled Subsystem'

  // SystemInitialize for Enabled SubSystem: '<S44>/Enabled Subsystem'
  // SystemInitialize for SignalConversion generated from: '<S45>/In1' incorporates:
  //   Outport: '<S45>/Out1'

  c07_car0_B.In1 = c07_car0_P.Out1_Y0;

  // End of SystemInitialize for SubSystem: '<S44>/Enabled Subsystem'

  // SystemInitialize for Enabled SubSystem: '<Root>/Motion Control and carinputs msg' 
  // Start for Constant: '<S24>/Constant'
  c07_car0_B.cmd = c07_car0_P.CarInputsCmdHalt;

  // Start for Constant: '<S24>/Constant1'
  c07_car0_B.pedals = c07_car0_P.Constant1_Value_n;

  // Start for Constant: '<S24>/Constant2'
  c07_car0_B.steering = c07_car0_P.Constant2_Value;

  // Start for Constant: '<S24>/Constant3'
  c07_car0_B.cpseq = c07_car0_P.P_cpseq;

  // SystemInitialize for Atomic SubSystem: '<S1>/Motion Control No ACC'
  // SystemInitialize for Enabled SubSystem: '<S5>/Position Control '
  // InitializeConditions for DiscreteIntegrator: '<S10>/Discrete-Time Integrator' 
  c07_car0_DW.DiscreteTimeIntegrator_DSTATE =
    c07_car0_P.DiscreteTimeIntegrator_IC_g;

  // SystemInitialize for Atomic SubSystem: '<S10>/Feed-Forward Control'
  // InitializeConditions for DiscreteIntegrator: '<S18>/int1'
  c07_car0_DW.int1_DSTATE = c07_car0_P.int1_IC;

  // SystemInitialize for Enabled SubSystem: '<S15>/Gvp1'
  // InitializeConditions for UnitDelay: '<S16>/Unit Delay1'
  c07_car0_DW.UnitDelay1_DSTATE = c07_car0_P.UnitDelay1_InitialCondition;

  // InitializeConditions for UnitDelay: '<S16>/Unit Delay2'
  c07_car0_DW.UnitDelay2_DSTATE = c07_car0_P.UnitDelay2_InitialCondition;

  // InitializeConditions for UnitDelay: '<S16>/Unit Delay'
  c07_car0_DW.UnitDelay_DSTATE = c07_car0_P.UnitDelay_InitialCondition;

  // SystemInitialize for Gain: '<S16>/Gain1' incorporates:
  //   Outport: '<S16>/uvp'

  c07_car0_B.Gain1 = c07_car0_P.uvp_Y0;

  // End of SystemInitialize for SubSystem: '<S15>/Gvp1'
  // End of SystemInitialize for SubSystem: '<S10>/Feed-Forward Control'

  // SystemInitialize for Sum: '<S10>/Manipulation Signal' incorporates:
  //   Outport: '<S10>/u'
  //   Saturate: '<S10>/Saturation'

  c07_car0_B.Saturation = c07_car0_P.u_Y0;

  // End of SystemInitialize for SubSystem: '<S5>/Position Control '

  // SystemInitialize for Atomic SubSystem: '<S5>/Speed Control'
  // InitializeConditions for UnitDelay: '<S21>/uiold'
  c07_car0_DW.uiold_DSTATE = c07_car0_P.uiold_InitialCondition_d;

  // InitializeConditions for UnitDelay: '<S12>/Loop Break'
  c07_car0_DW.LoopBreak_DSTATE = c07_car0_P.LoopBreak_InitialCondition;

  // SystemInitialize for Enabled SubSystem: '<S22>/I'
  // InitializeConditions for UnitDelay: '<S23>/uiold'
  c07_car0_DW.uiold_DSTATE_b = c07_car0_P.uiold_InitialCondition;

  // SystemInitialize for Sum: '<S23>/ui' incorporates:
  //   Outport: '<S23>/u'

  c07_car0_B.ui = c07_car0_P.u_Y0_p;

  // End of SystemInitialize for SubSystem: '<S22>/I'
  // End of SystemInitialize for SubSystem: '<S5>/Speed Control'

  // SystemInitialize for Atomic SubSystem: '<S5>/Lateral Control'
  // InitializeConditions for DiscreteIntegrator: '<S9>/Discrete-Time Integrator' 
  c07_car0_DW.DiscreteTimeIntegrator_DSTATE_g =
    c07_car0_P.DiscreteTimeIntegrator_IC;

  // End of SystemInitialize for SubSystem: '<S5>/Lateral Control'
  // End of SystemInitialize for SubSystem: '<S1>/Motion Control No ACC'

  // Start for MATLABSystem: '<S28>/SinkBlock'
  c07_car0_DW.obj_g.QOSAvoidROSNamespaceConventions = false;
  c07_car0_DW.obj_g.matlabCodegenIsDeleted = false;
  c07_car0_DW.obj_g.isSetupComplete = false;
  c07_car0_DW.obj_g.isInitialized = 1;
  c07_car0_Publisher_setupImpl(&c07_car0_DW.obj_g);
  c07_car0_DW.obj_g.isSetupComplete = true;

  // End of SystemInitialize for SubSystem: '<Root>/Motion Control and carinputs msg' 

  // Start for MATLABSystem: '<S35>/SourceBlock'
  c07_car0_DW.obj_i.QOSAvoidROSNamespaceConventions = false;
  c07_car0_DW.obj_i.matlabCodegenIsDeleted = false;
  c07_car0_DW.obj_i.isSetupComplete = false;
  c07_car0_DW.obj_i.isInitialized = 1;
  c07_car0_Subscriber_setupImpl(&c07_car0_DW.obj_i);
  c07_car0_DW.obj_i.isSetupComplete = true;

  // Start for MATLABSystem: '<S44>/SourceBlock'
  c07_car0_DW.obj_d.QOSAvoidROSNamespaceConventions = false;
  c07_car0_DW.obj_d.matlabCodegenIsDeleted = false;
  c07_car0_DW.obj_d.isSetupComplete = false;
  c07_car0_DW.obj_d.isInitialized = 1;
  c07_car0_Subscriber_setupImpl_n(&c07_car0_DW.obj_d);
  c07_car0_DW.obj_d.isSetupComplete = true;

  // Start for MATLABSystem: '<S34>/SinkBlock'
  c07_car0_DW.obj.QOSAvoidROSNamespaceConventions = false;
  c07_car0_DW.obj.matlabCodegenIsDeleted = false;
  c07_car0_DW.obj.isSetupComplete = false;
  c07_car0_DW.obj.isInitialized = 1;
  c07_car0_Publisher_setupImpl_n(&c07_car0_DW.obj);
  c07_car0_DW.obj.isSetupComplete = true;
}

// Model terminate function
void c07_car0::terminate()
{
  // Terminate for MATLABSystem: '<S35>/SourceBlock'
  if (!c07_car0_DW.obj_i.matlabCodegenIsDeleted) {
    c07_car0_DW.obj_i.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S35>/SourceBlock'

  // Terminate for MATLABSystem: '<S44>/SourceBlock'
  if (!c07_car0_DW.obj_d.matlabCodegenIsDeleted) {
    c07_car0_DW.obj_d.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S44>/SourceBlock'

  // Terminate for Enabled SubSystem: '<Root>/Motion Control and carinputs msg'
  // Terminate for MATLABSystem: '<S28>/SinkBlock'
  if (!c07_car0_DW.obj_g.matlabCodegenIsDeleted) {
    c07_car0_DW.obj_g.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S28>/SinkBlock'
  // End of Terminate for SubSystem: '<Root>/Motion Control and carinputs msg'

  // Terminate for MATLABSystem: '<S34>/SinkBlock'
  if (!c07_car0_DW.obj.matlabCodegenIsDeleted) {
    c07_car0_DW.obj.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S34>/SinkBlock'
}

// Constructor
c07_car0::c07_car0() :
  c07_car0_U(),
  c07_car0_Y(),
  c07_car0_B(),
  c07_car0_DW(),
  c07_car0_M()
{
  // Currently there is no constructor body generated.
}

// Destructor
// Currently there is no destructor body generated.
c07_car0::~c07_car0() = default;

// Real-Time Model get method
RT_MODEL_c07_car0_T * c07_car0::getRTM()
{
  return (&c07_car0_M);
}

//
// File trailer for generated code.
//
// [EOF]
//
