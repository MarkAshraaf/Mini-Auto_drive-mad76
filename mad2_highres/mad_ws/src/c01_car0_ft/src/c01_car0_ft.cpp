//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: c01_car0_ft.cpp
//
// Code generated for Simulink model 'c01_car0_ft'.
//
// Model version                  : 4.7
// Simulink Coder version         : 9.9 (R2023a) 19-Nov-2022
// C/C++ source code generated on : Wed Aug  9 11:11:49 2023
//
// Target selection: ert.tlc
// Embedded hardware selection: Intel->x86-64 (Linux 64)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#include "c01_car0_ft.h"
#include "rtwtypes.h"
#include "c01_car0_ft_types.h"
#include "CheckpointMsg.h"
#include <cstring>
#include <cmath>
#include <xmmintrin.h>
#include "rmw/qos_profiles.h"
#include "rmw/types.h"
#include <stddef.h>
#include "rt_defines.h"
#include "c01_car0_ft_private.h"

extern "C"
{

#include "rt_nonfinite.h"

}

// Named constants for Chart: '<S22>/FSM ACC'
const uint8_T c01__IN_FrontCollisionAvoidance{ 3U };

const uint8_T c01_ca_IN_AdaptiveCruiseControl{ 1U };

const uint8_T c01_car0_IN_BrakingDownBackward{ 1U };

const uint8_T c01_car0__IN_BrakingDownForward{ 2U };

const uint8_T c01_car0_ft_IN_BrakingDown{ 1U };

const uint8_T c01_car0_ft_IN_CruiseControl{ 2U };

const uint8_T c01_car0_ft_IN_Halt{ 4U };

const uint8_T c01_car0_ft_IN_HoldDistance{ 2U };

const uint8_T c01_car0_ft_IN_Init{ 3U };

const uint8_T c01_car0_ft_IN_KeepManeuverVmax{ 3U };

const uint8_T c01_car0_ft_IN_NO_ACTIVE_CHILD{ 0U };

const uint8_T c01_car0_ft_IN_Stop{ 4U };

// Named constants for Chart: '<S5>/Chart'
const uint8_T c01_car0_ft_IN_NotReceived{ 1U };

const uint8_T c01_car0_ft_IN_Received{ 2U };

//
// Output and update for atomic system:
//    '<S38>/Extract seqctr mutex'
//    '<S60>/Extract seqctr mutex'
//    '<S72>/Extract seqctr mutex'
//
void c01_car0_ft::c01_car0_ft_Extractseqctrmutex(uint64_T rtu_seqctr, uint32_T
  rty_y[8])
{
  uint64_T tmp;
  tmp = rtu_seqctr;
  if (rtu_seqctr > 4294967295UL) {
    tmp = 4294967295UL;
  }

  rty_y[0] = static_cast<uint32_T>(tmp);
  rty_y[1] = 0U;
  rty_y[2] = 0U;
  rty_y[3] = 0U;
  rty_y[4] = 0U;
  rty_y[5] = 0U;
  rty_y[6] = 0U;
  rty_y[7] = 0U;
}

//
// Output and update for atomic system:
//    '<S71>/MATLAB Function1'
//    '<S71>/MATLAB Function2'
//    '<S71>/MATLAB Function3'
//    '<S71>/MATLAB Function4'
//    '<S71>/MATLAB Function5'
//    '<S71>/MATLAB Function6'
//
void c01_car0_ft::c01_car0_ft_MATLABFunction1(uint64_T rtu_seqctr, const
  SL_Bus_builtin_interfaces_Time *rtu_time, CHECKPOINTMSG *rty_msg)
{
  uint32_T tmp;
  rty_msg->seqctr = rtu_seqctr;
  rty_msg->time.sec = rtu_time->sec;
  tmp = rtu_time->nanosec;
  if (rtu_time->nanosec > 2147483647U) {
    tmp = 2147483647U;
  }

  rty_msg->time.nsec = static_cast<int32_T>(tmp);
  rty_msg->cpId = 1UL;
}

// Function for MATLAB Function: '<S11>/Lead Localisation'
void c01_car0_ft::c01_car0_ft_mbc_ppval(uint32_T varargin_1, const real32_T
  varargin_2[200], const real32_T varargin_3[1600], real32_T varargin_4, int32_T
  varargin_5, real32_T y[2], real32_T yd[2], real32_T ydd[2], int32_T *pidx)
{
  *pidx = varargin_5;
  if (varargin_5 > 1073741823) {
    c01_car0_ft_B.b_g = MAX_int32_T;
  } else if (varargin_5 <= -1073741824) {
    c01_car0_ft_B.b_g = MIN_int32_T;
  } else {
    c01_car0_ft_B.b_g = varargin_5 << 1;
  }

  if (c01_car0_ft_B.b_g < -2147483647) {
    c01_car0_ft_B.b_g = MIN_int32_T;
  } else {
    c01_car0_ft_B.b_g--;
  }

  for (c01_car0_ft_B.y_tmp = 0; c01_car0_ft_B.y_tmp < 4; c01_car0_ft_B.y_tmp++)
  {
    c01_car0_ft_B.c_tmp = 400 * c01_car0_ft_B.y_tmp + c01_car0_ft_B.b_g;
    c01_car0_ft_B.c_tmp_g = c01_car0_ft_B.y_tmp << 1;
    c01_car0_ft_B.c_c[c01_car0_ft_B.c_tmp_g] = varargin_3[c01_car0_ft_B.c_tmp -
      1];
    c01_car0_ft_B.c_c[c01_car0_ft_B.c_tmp_g + 1] =
      varargin_3[c01_car0_ft_B.c_tmp];
  }

  c01_car0_ft_B.dx_p = (varargin_4 - varargin_2[static_cast<int32_T>(varargin_1)
                        - 1] * 0.0F) - varargin_2[varargin_5 - 1];
  c01_car0_ft_B.y_c = c01_car0_ft_B.c_c[0];
  c01_car0_ft_B.y_f = c01_car0_ft_B.c_c[1];
  for (c01_car0_ft_B.b_g = 0; c01_car0_ft_B.b_g < 3; c01_car0_ft_B.b_g++) {
    c01_car0_ft_B.y_tmp = (c01_car0_ft_B.b_g + 1) << 1;
    c01_car0_ft_B.y_c = c01_car0_ft_B.y_c * c01_car0_ft_B.dx_p +
      c01_car0_ft_B.c_c[c01_car0_ft_B.y_tmp];
    c01_car0_ft_B.y_f = c01_car0_ft_B.c_c[c01_car0_ft_B.y_tmp + 1] +
      c01_car0_ft_B.y_f * c01_car0_ft_B.dx_p;
  }

  y[1] = c01_car0_ft_B.y_f;
  y[0] = c01_car0_ft_B.y_c;
  c01_car0_ft_B.y_c = 2.0F * c01_car0_ft_B.c_c[2];
  yd[0] = (3.0F * c01_car0_ft_B.c_c[0] * c01_car0_ft_B.dx_p + c01_car0_ft_B.y_c)
    * c01_car0_ft_B.dx_p + c01_car0_ft_B.c_c[4];
  ydd[0] = 6.0F * c01_car0_ft_B.c_c[0] * c01_car0_ft_B.dx_p + c01_car0_ft_B.y_c;
  c01_car0_ft_B.y_c = 2.0F * c01_car0_ft_B.c_c[3];
  yd[1] = (3.0F * c01_car0_ft_B.c_c[1] * c01_car0_ft_B.dx_p + c01_car0_ft_B.y_c)
    * c01_car0_ft_B.dx_p + c01_car0_ft_B.c_c[5];
  ydd[1] = 6.0F * c01_car0_ft_B.c_c[1] * c01_car0_ft_B.dx_p + c01_car0_ft_B.y_c;
}

real32_T c01_car0_ft::c01_car0_ft_rt_powf_snf(real32_T u0, real32_T u1)
{
  real32_T y;
  if (std::isnan(u0) || std::isnan(u1)) {
    y = (rtNaNF);
  } else {
    c01_car0_ft_B.f = std::abs(u0);
    c01_car0_ft_B.f1 = std::abs(u1);
    if (std::isinf(u1)) {
      if (c01_car0_ft_B.f == 1.0F) {
        y = 1.0F;
      } else if (c01_car0_ft_B.f > 1.0F) {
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
    } else if (c01_car0_ft_B.f1 == 0.0F) {
      y = 1.0F;
    } else if (c01_car0_ft_B.f1 == 1.0F) {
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

real32_T c01_car0_ft::c01_car0_ft_rt_atan2f_snf(real32_T u0, real32_T u1)
{
  real32_T y;
  if (std::isnan(u0) || std::isnan(u1)) {
    y = (rtNaNF);
  } else if (std::isinf(u0) && std::isinf(u1)) {
    if (u0 > 0.0F) {
      c01_car0_ft_B.i_m = 1;
    } else {
      c01_car0_ft_B.i_m = -1;
    }

    if (u1 > 0.0F) {
      c01_car0_ft_B.i1 = 1;
    } else {
      c01_car0_ft_B.i1 = -1;
    }

    y = std::atan2(static_cast<real32_T>(c01_car0_ft_B.i_m),
                   static_cast<real32_T>(c01_car0_ft_B.i1));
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

void c01_car0_ft::c01_car0_ft_SystemCore_setup(ros_slros2_internal_block_Pub_T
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
  Pub_c01_car0_ft_1005.createPublisher(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

void c01_car0_ft::c01_car0_f_SystemCore_setup_acu
  (ros_slros2_internal_block_Sub_T *obj)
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
  Sub_c01_car0_ft_1326.createSubscriber(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

void c01_car0_ft::c01_car0_ft_SystemCore_setup_a(ros_slros2_internal_block_Sub_T
  *obj)
{
  static const char_T tmp[26]{ '/', 'm', 'a', 'd', '/', 'l', 'o', 'c', 'a', 't',
    'e', '0', '/', 'c', 'a', 'r', 'o', 'u', 't', 'p', 'u', 't', 's', 'e', 'x',
    't' };

  rmw_qos_durability_policy_t durability;
  rmw_qos_history_policy_t history;
  rmw_qos_profile_t qos_profile;
  rmw_qos_reliability_policy_t reliability;
  char_T b_zeroDelimTopic[27];
  obj->isInitialized = 1;
  qos_profile = rmw_qos_profile_default;
  history = RMW_QOS_POLICY_HISTORY_KEEP_LAST;
  reliability = RMW_QOS_POLICY_RELIABILITY_RELIABLE;
  durability = RMW_QOS_POLICY_DURABILITY_VOLATILE;
  SET_QOS_VALUES(qos_profile, history, (size_t)1.0, durability, reliability);
  for (int32_T i{0}; i < 26; i++) {
    b_zeroDelimTopic[i] = tmp[i];
  }

  b_zeroDelimTopic[26] = '\x00';
  Sub_c01_car0_ft_1301.createSubscriber(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

void c01_car0_ft::c01_car0_ft_SystemCore_setup_ac
  (ros_slros2_internal_block_Sub_T *obj)
{
  static const char_T tmp[33]{ '/', 'm', 'a', 'd', '/', 'c', 'a', 'r', '0', '/',
    'c', 'h', 'a', 'n', 'n', 'e', 'l', '0', '/', 'f', 'a', 'u', 'l', 't', 'i',
    'n', 'j', 'e', 'c', 't', 'i', 'o', 'n' };

  rmw_qos_durability_policy_t durability;
  rmw_qos_history_policy_t history;
  rmw_qos_profile_t qos_profile;
  rmw_qos_reliability_policy_t reliability;
  char_T b_zeroDelimTopic[34];
  obj->isInitialized = 1;
  qos_profile = rmw_qos_profile_default;
  history = RMW_QOS_POLICY_HISTORY_KEEP_LAST;
  reliability = RMW_QOS_POLICY_RELIABILITY_RELIABLE;
  durability = RMW_QOS_POLICY_DURABILITY_VOLATILE;
  SET_QOS_VALUES(qos_profile, history, (size_t)1.0, durability, reliability);
  for (int32_T i{0}; i < 33; i++) {
    b_zeroDelimTopic[i] = tmp[i];
  }

  b_zeroDelimTopic[33] = '\x00';
  Sub_c01_car0_ft_1464.createSubscriber(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

// Model step function
void c01_car0_ft::step()
{
  __m128 tmp;
  __m128 tmp_0;
  __m128 tmp_1;
  __m128 tmp_2;
  boolean_T exitg1;
  boolean_T guard1;
  boolean_T guard2;

  // Bias: '<S61>/Bias' incorporates:
  //   UnitDelay: '<S61>/Unit Delay'

  c01_car0_ft_B.Bias += c01_car0_ft_P.Bias_Bias;

  // MATLAB Function: '<S60>/Extract seqctr mutex'
  c01_car0_ft_Extractseqctrmutex(c01_car0_ft_B.Bias, c01_car0_ft_B.y_l);

  // MATLABSystem: '<S70>/SourceBlock'
  c01_car0_ft_B.b_varargout_1 = Sub_c01_car0_ft_1326.getLatestMessage
    (&c01_car0_ft_B.b_varargout_2);

  // Outputs for Enabled SubSystem: '<S70>/Enabled Subsystem' incorporates:
  //   EnablePort: '<S74>/Enable'

  if (c01_car0_ft_B.b_varargout_1) {
    // SignalConversion generated from: '<S74>/In1'
    c01_car0_ft_B.In1 = c01_car0_ft_B.b_varargout_2;
  }

  // End of Outputs for SubSystem: '<S70>/Enabled Subsystem'

  // MATLAB Function: '<S7>/MATLAB Function' incorporates:
  //   BusCreator generated from: '<S7>/MATLAB Function'
  //   MATLAB Function: '<S71>/MATLAB Function1'
  //   MATLAB Function: '<S71>/MATLAB Function2'
  //   MATLAB Function: '<S71>/MATLAB Function3'
  //   MATLAB Function: '<S71>/MATLAB Function4'
  //   MATLAB Function: '<S71>/MATLAB Function5'
  //   MATLAB Function: '<S71>/MATLAB Function6'
  //   MATLABSystem: '<S70>/SourceBlock'
  //   SignalConversion generated from: '<S74>/In1'

  c01_car0_ft_MATLABFunction1(c01_car0_ft_B.In1.cpseq.cpseq[0].seqctr,
    &c01_car0_ft_B.In1.cpseq.cpseq[0].time, &c01_car0_ft_B.msg.cpseq.cpseq[0]);
  c01_car0_ft_MATLABFunction1(c01_car0_ft_B.In1.cpseq.cpseq[1].seqctr,
    &c01_car0_ft_B.In1.cpseq.cpseq[1].time, &c01_car0_ft_B.msg.cpseq.cpseq[1]);
  c01_car0_ft_MATLABFunction1(c01_car0_ft_B.In1.cpseq.cpseq[2].seqctr,
    &c01_car0_ft_B.In1.cpseq.cpseq[2].time, &c01_car0_ft_B.msg.cpseq.cpseq[2]);
  c01_car0_ft_MATLABFunction1(c01_car0_ft_B.In1.cpseq.cpseq[3].seqctr,
    &c01_car0_ft_B.In1.cpseq.cpseq[3].time, &c01_car0_ft_B.msg.cpseq.cpseq[3]);
  c01_car0_ft_MATLABFunction1(c01_car0_ft_B.In1.cpseq.cpseq[4].seqctr,
    &c01_car0_ft_B.In1.cpseq.cpseq[4].time, &c01_car0_ft_B.msg.cpseq.cpseq[4]);
  c01_car0_ft_MATLABFunction1(c01_car0_ft_B.In1.cpseq.cpseq[5].seqctr,
    &c01_car0_ft_B.In1.cpseq.cpseq[5].time, &c01_car0_ft_B.msg.cpseq.cpseq[5]);
  c01_car0_ft_B.msg.isnew = c01_car0_ft_B.b_varargout_1;
  c01_car0_ft_B.msg.cpseq.health = c01_car0_ft_B.In1.cpseq.health;
  c01_car0_ft_B.msg.vmax = c01_car0_ft_B.In1.vmax;
  c01_car0_ft_B.msg.type = c01_car0_ft_B.In1.type;
  c01_car0_ft_B.msg.xref = c01_car0_ft_B.In1.xref;
  c01_car0_ft_B.msg.lapCount = c01_car0_ft_B.In1.lapcount;
  c01_car0_ft_B.msg.disableLaneMonitor = false;
  c01_car0_ft_B.msg.breakslen = c01_car0_ft_B.In1.breaks_SL_Info.CurrentLength;
  for (c01_car0_ft_B.lap = 0; c01_car0_ft_B.lap < 200; c01_car0_ft_B.lap++) {
    c01_car0_ft_B.msg.points[3 * c01_car0_ft_B.lap] =
      c01_car0_ft_B.In1.breaks[c01_car0_ft_B.lap];
    c01_car0_ft_B.msg.points[3 * c01_car0_ft_B.lap + 1] =
      c01_car0_ft_B.In1.s1[c01_car0_ft_B.lap];
    c01_car0_ft_B.msg.points[3 * c01_car0_ft_B.lap + 2] =
      c01_car0_ft_B.In1.s2[c01_car0_ft_B.lap];
  }

  std::memset(&c01_car0_ft_B.msg.coefs[0], 0, 1600U * sizeof(real32_T));
  c01_car0_ft_B.msg.periodic = c01_car0_ft_B.In1.periodic;
  for (c01_car0_ft_B.i = 0; c01_car0_ft_B.i < 200; c01_car0_ft_B.i++) {
    c01_car0_ft_B.msg.segments[c01_car0_ft_B.i] =
      c01_car0_ft_B.In1.segments[c01_car0_ft_B.i];
    c01_car0_ft_B.lap = c01_car0_ft_B.i << 2;
    c01_car0_ft_B.iprev = c01_car0_ft_B.i << 1;
    c01_car0_ft_B.msg.coefs[c01_car0_ft_B.iprev] =
      c01_car0_ft_B.In1.spline_coefs1[c01_car0_ft_B.lap];
    c01_car0_ft_B.msg.coefs[c01_car0_ft_B.iprev + 1] =
      c01_car0_ft_B.In1.spline_coefs2[c01_car0_ft_B.lap];
    c01_car0_ft_B.msg.coefs[c01_car0_ft_B.iprev + 400] =
      c01_car0_ft_B.In1.spline_coefs1[c01_car0_ft_B.lap + 1];
    c01_car0_ft_B.msg.coefs[c01_car0_ft_B.iprev + 401] =
      c01_car0_ft_B.In1.spline_coefs2[c01_car0_ft_B.lap + 1];
    c01_car0_ft_B.msg.coefs[c01_car0_ft_B.iprev + 800] =
      c01_car0_ft_B.In1.spline_coefs1[c01_car0_ft_B.lap + 2];
    c01_car0_ft_B.msg.coefs[c01_car0_ft_B.iprev + 801] =
      c01_car0_ft_B.In1.spline_coefs2[c01_car0_ft_B.lap + 2];
    c01_car0_ft_B.msg.coefs[c01_car0_ft_B.iprev + 1200] =
      c01_car0_ft_B.In1.spline_coefs1[c01_car0_ft_B.lap + 3];
    c01_car0_ft_B.msg.coefs[c01_car0_ft_B.iprev + 1201] =
      c01_car0_ft_B.In1.spline_coefs2[c01_car0_ft_B.lap + 3];
  }

  // End of MATLAB Function: '<S7>/MATLAB Function'

  // MATLAB Function: '<S72>/Extract seqctr mutex'
  c01_car0_ft_Extractseqctrmutex(c01_car0_ft_B.msg.cpseq.cpseq[1].seqctr,
    c01_car0_ft_B.y);

  // Outputs for Atomic SubSystem: '<S72>/mbrt_checkpoint'
  // S-Function (mbrt_gettime_ext): '<S82>/mbrt_gettime_ext' incorporates:
  //   Constant: '<S82>/Constant'

  // S-Function Block: <S82>/mbrt_gettime_ext
  {
    const uint64_T seqctr = c01_car0_ft_B.msg.cpseq.cpseq[1].seqctr;
    const uint64_T cpId = c01_car0_ft_P.P_C0.c01.cp1;
    const uint32_T uint32ArrayElem0 = c01_car0_ft_B.y[0];
    const uint32_T uint32ArrayElem1 = c01_car0_ft_B.y[1];
    const uint32_T uint32ArrayElem2 = c01_car0_ft_B.y[2];
    const uint32_T uint32ArrayElem3 = c01_car0_ft_B.y[3];
    const uint32_T uint32ArrayElem4 = c01_car0_ft_B.y[4];
    const uint32_T uint32ArrayElem5 = c01_car0_ft_B.y[5];
    const uint32_T uint32ArrayElem6 = c01_car0_ft_B.y[6];
    const uint32_T uint32ArrayElem7 = c01_car0_ft_B.y[7];
    uint32_T uint32Array[UINT32_ARRAY_LEN] = { uint32ArrayElem0,
      uint32ArrayElem1, uint32ArrayElem2, uint32ArrayElem3, uint32ArrayElem4,
      uint32ArrayElem5, uint32ArrayElem6, uint32ArrayElem7 };

    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    c01_car0_ft_B.mbrt_gettime_ext[0] = (int32_T)ts.tv_sec;
    c01_car0_ft_B.mbrt_gettime_ext[1] = (int32_T)ts.tv_nsec;
    tracepoint(mbsafe, cp, seqctr, cpId, uint32Array);
  }

  // BusCreator: '<S82>/Bus Creator1' incorporates:
  //   BusAssignment: '<S73>/Bus Assignment'
  //   Constant: '<S82>/Constant'

  c01_car0_ft_B.BusAssignment.cpseq[2].seqctr = c01_car0_ft_B.msg.cpseq.cpseq[1]
    .seqctr;
  c01_car0_ft_B.BusAssignment.cpseq[2].cpId = c01_car0_ft_P.P_C0.c01.cp1;
  c01_car0_ft_B.BusAssignment.cpseq[2].time.sec =
    c01_car0_ft_B.mbrt_gettime_ext[0];
  c01_car0_ft_B.BusAssignment.cpseq[2].time.nsec =
    c01_car0_ft_B.mbrt_gettime_ext[1];

  // SignalConversion generated from: '<S82>/signalIn'
  c01_car0_ft_B.rtb_signalIn_breakslen = c01_car0_ft_B.msg.breakslen;
  c01_car0_ft_B.rtb_signalIn_periodic = c01_car0_ft_B.msg.periodic;

  // End of Outputs for SubSystem: '<S72>/mbrt_checkpoint'

  // MATLABSystem: '<S59>/SourceBlock'
  c01_car0_ft_B.b_varargout_1 = Sub_c01_car0_ft_1301.getLatestMessage
    (&c01_car0_ft_B.b_varargout_2_m);

  // Outputs for Enabled SubSystem: '<S59>/Enabled Subsystem' incorporates:
  //   EnablePort: '<S62>/Enable'

  if (c01_car0_ft_B.b_varargout_1) {
    // SignalConversion generated from: '<S62>/In1'
    c01_car0_ft_B.In1_f = c01_car0_ft_B.b_varargout_2_m;
  }

  // End of MATLABSystem: '<S59>/SourceBlock'
  // End of Outputs for SubSystem: '<S59>/Enabled Subsystem'

  // Outputs for Atomic SubSystem: '<S60>/mbrt_checkpoint'
  // S-Function (mbrt_gettime_ext): '<S64>/mbrt_gettime_ext' incorporates:
  //   Constant: '<S64>/Constant'

  // S-Function Block: <S64>/mbrt_gettime_ext
  {
    const uint64_T seqctr = c01_car0_ft_B.Bias;
    const uint64_T cpId = c01_car0_ft_P.P_C0.c01.cp2;
    const uint32_T uint32ArrayElem0 = c01_car0_ft_B.y_l[0];
    const uint32_T uint32ArrayElem1 = c01_car0_ft_B.y_l[1];
    const uint32_T uint32ArrayElem2 = c01_car0_ft_B.y_l[2];
    const uint32_T uint32ArrayElem3 = c01_car0_ft_B.y_l[3];
    const uint32_T uint32ArrayElem4 = c01_car0_ft_B.y_l[4];
    const uint32_T uint32ArrayElem5 = c01_car0_ft_B.y_l[5];
    const uint32_T uint32ArrayElem6 = c01_car0_ft_B.y_l[6];
    const uint32_T uint32ArrayElem7 = c01_car0_ft_B.y_l[7];
    uint32_T uint32Array[UINT32_ARRAY_LEN] = { uint32ArrayElem0,
      uint32ArrayElem1, uint32ArrayElem2, uint32ArrayElem3, uint32ArrayElem4,
      uint32ArrayElem5, uint32ArrayElem6, uint32ArrayElem7 };

    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    c01_car0_ft_B.mbrt_gettime_ext_l[0] = (int32_T)ts.tv_sec;
    c01_car0_ft_B.mbrt_gettime_ext_l[1] = (int32_T)ts.tv_nsec;
    tracepoint(mbsafe, cp, seqctr, cpId, uint32Array);
  }

  // End of Outputs for SubSystem: '<S60>/mbrt_checkpoint'

  // Outputs for Atomic SubSystem: '<S72>/mbrt_checkpoint'
  // BusAssignment: '<S73>/Bus Assignment' incorporates:
  //   Concatenate: '<S73>/Vector Concatenate'
  //   Constant: '<S73>/Constant'
  //   SignalConversion generated from: '<S82>/signalIn'

  c01_car0_ft_B.BusAssignment.cpseq[0] = c01_car0_ft_B.msg.cpseq.cpseq[0];
  c01_car0_ft_B.BusAssignment.cpseq[1] = c01_car0_ft_B.msg.cpseq.cpseq[1];
  std::memcpy(&c01_car0_ft_B.BusAssignment.cpseq[3],
              &c01_car0_ft_B.msg.cpseq.cpseq[3], 3U * sizeof(CHECKPOINTMSG));

  // End of Outputs for SubSystem: '<S72>/mbrt_checkpoint'
  c01_car0_ft_B.BusAssignment.health = c01_car0_ft_P.Constant_Value_i2;

  // MATLABSystem: '<S66>/SourceBlock'
  c01_car0_ft_B.b_varargout_1 = Sub_c01_car0_ft_1464.getLatestMessage
    (&c01_car0_ft_B.b_varargout_2_k);

  // Outputs for Enabled SubSystem: '<S66>/Enabled Subsystem' incorporates:
  //   EnablePort: '<S67>/Enable'

  if (c01_car0_ft_B.b_varargout_1) {
    // SignalConversion generated from: '<S67>/In1'
    c01_car0_ft_B.In1_l = c01_car0_ft_B.b_varargout_2_k;
  }

  // End of MATLABSystem: '<S66>/SourceBlock'
  // End of Outputs for SubSystem: '<S66>/Enabled Subsystem'

  // Chart: '<S5>/Chart' incorporates:
  //   Constant: '<S14>/Constant'
  //   Logic: '<S34>/no windup'
  //   MATLAB Function: '<S27>/poly5_ff'
  //   RelationalOperator: '<S14>/Compare'
  //   SignalConversion generated from: '<S82>/signalIn'
  //   UnitDelay: '<S19>/Loop Break'

  guard1 = false;
  guard2 = false;
  if (c01_car0_ft_DW.is_active_c28_c01_car0_ft == 0U) {
    c01_car0_ft_DW.is_active_c28_c01_car0_ft = 1U;
    c01_car0_ft_DW.is_c28_c01_car0_ft = c01_car0_ft_IN_NotReceived;
    guard1 = true;
  } else if (c01_car0_ft_DW.is_c28_c01_car0_ft == c01_car0_ft_IN_NotReceived) {
    if (c01_car0_ft_B.msg.breakslen != 0U) {
      c01_car0_ft_DW.is_c28_c01_car0_ft = c01_car0_ft_IN_Received;
      guard2 = true;
    } else {
      guard1 = true;
    }
  } else {
    // case IN_Received:
    guard2 = true;
  }

  if (guard2) {
    // Outputs for Enabled SubSystem: '<S1>/Motion Control and carinputs msg' incorporates:
    //   EnablePort: '<S2>/Enable'

    c01_car0_ft_DW.MotionControlandcarinputsmsg_MO = true;

    // Outputs for Atomic SubSystem: '<S2>/Motion Control'
    // Bias: '<S11>/Bias' incorporates:
    //   Constant: '<S1>/carid'

    c01_car0_ft_B.lap = static_cast<int32_T>(static_cast<uint32_T>
      (c01_car0_ft_P.carid_Value) + c01_car0_ft_P.Bias_Bias_b);
    if (static_cast<uint32_T>(c01_car0_ft_B.lap) > 255U) {
      c01_car0_ft_B.lap = 255;
    }

    // Outputs for Atomic SubSystem: '<S72>/mbrt_checkpoint'
    // MATLAB Function: '<S11>/Ego Localisation' incorporates:
    //   Constant: '<S1>/carid'
    //   Selector: '<S11>/Select Ego'
    //   SignalConversion generated from: '<S64>/signalIn'
    //   SignalConversion generated from: '<S82>/signalIn'

    c01_car0_ft_B.u = c01_car0_ft_B.msg.breakslen;
    if (c01_car0_ft_B.msg.breakslen > 2147483647U) {
      c01_car0_ft_B.u = 2147483647U;
    }

    // End of Outputs for SubSystem: '<S72>/mbrt_checkpoint'
    c01_car0_ft_B.n = static_cast<int32_T>(c01_car0_ft_B.u);
    c01_car0_ft_B.dmin = (rtInfF);
    c01_car0_ft_B.bidx1 = -1;
    std::memset(&c01_car0_ft_B.d[0], 0, 200U * sizeof(real32_T));
    for (c01_car0_ft_B.i = 0; c01_car0_ft_B.i < c01_car0_ft_B.n; c01_car0_ft_B.i
         ++) {
      // Outputs for Atomic SubSystem: '<S72>/mbrt_checkpoint'
      // Outputs for Atomic SubSystem: '<S60>/mbrt_checkpoint'
      c01_car0_ft_B.uvp1 = c01_car0_ft_B.msg.points[3 * c01_car0_ft_B.i + 1] -
        c01_car0_ft_B.In1_f.list[c01_car0_ft_P.carid_Value].s[0];
      c01_car0_ft_B.x12 = c01_car0_ft_B.msg.points[3 * c01_car0_ft_B.i + 2] -
        c01_car0_ft_B.In1_f.list[c01_car0_ft_P.carid_Value].s[1];

      // End of Outputs for SubSystem: '<S60>/mbrt_checkpoint'
      // End of Outputs for SubSystem: '<S72>/mbrt_checkpoint'
      c01_car0_ft_B.x12 = c01_car0_ft_B.uvp1 * c01_car0_ft_B.uvp1 +
        c01_car0_ft_B.x12 * c01_car0_ft_B.x12;
      c01_car0_ft_B.d[c01_car0_ft_B.i] = c01_car0_ft_B.x12;
      if (c01_car0_ft_B.x12 < c01_car0_ft_B.dmin) {
        c01_car0_ft_B.dmin = c01_car0_ft_B.x12;
        c01_car0_ft_B.bidx1 = c01_car0_ft_B.i;
      }
    }

    c01_car0_ft_B.iprev = c01_car0_ft_B.bidx1 - 1;
    if (c01_car0_ft_B.bidx1 + 1 > 2147483646) {
      c01_car0_ft_B.i = MAX_int32_T;
    } else {
      c01_car0_ft_B.i = c01_car0_ft_B.bidx1 + 2;
    }

    // Outputs for Atomic SubSystem: '<S72>/mbrt_checkpoint'
    if (c01_car0_ft_B.msg.periodic) {
      if (c01_car0_ft_B.bidx1 < 1) {
        c01_car0_ft_B.iprev = static_cast<int32_T>(c01_car0_ft_B.u) - 2;
      }

      if (c01_car0_ft_B.i > static_cast<int32_T>(c01_car0_ft_B.u)) {
        c01_car0_ft_B.i = 2;
      }
    }

    // End of Outputs for SubSystem: '<S72>/mbrt_checkpoint'
    if ((c01_car0_ft_B.iprev + 1 < 1) || (c01_car0_ft_B.iprev + 1 >
         static_cast<int32_T>(c01_car0_ft_B.u))) {
      c01_car0_ft_B.imin2 = c01_car0_ft_B.i - 1;
    } else if (c01_car0_ft_B.i > static_cast<int32_T>(c01_car0_ft_B.u)) {
      c01_car0_ft_B.imin2 = c01_car0_ft_B.bidx1;
      c01_car0_ft_B.bidx1 = c01_car0_ft_B.iprev;
    } else if (c01_car0_ft_B.d[c01_car0_ft_B.iprev] <
               c01_car0_ft_B.d[c01_car0_ft_B.i - 1]) {
      c01_car0_ft_B.imin2 = c01_car0_ft_B.bidx1;
      c01_car0_ft_B.bidx1 = c01_car0_ft_B.iprev;
    } else {
      c01_car0_ft_B.imin2 = c01_car0_ft_B.i - 1;
    }

    c01_car0_ft_B.iprev = 3 * c01_car0_ft_B.bidx1 + 1;

    // Outputs for Atomic SubSystem: '<S72>/mbrt_checkpoint'
    c01_car0_ft_B.d12[0] = c01_car0_ft_B.msg.points[3 * c01_car0_ft_B.imin2 + 1]
      - c01_car0_ft_B.msg.points[c01_car0_ft_B.iprev];

    // End of Outputs for SubSystem: '<S72>/mbrt_checkpoint'
    c01_car0_ft_B.i = 3 * c01_car0_ft_B.bidx1 + 2;

    // Outputs for Atomic SubSystem: '<S72>/mbrt_checkpoint'
    c01_car0_ft_B.d12[1] = c01_car0_ft_B.msg.points[3 * c01_car0_ft_B.imin2 + 2]
      - c01_car0_ft_B.msg.points[c01_car0_ft_B.i];
    c01_car0_ft_B.dmin = c01_car0_ft_B.msg.points[3 * c01_car0_ft_B.bidx1];
    c01_car0_ft_B.x12 = c01_car0_ft_B.msg.points[3 * c01_car0_ft_B.imin2] -
      c01_car0_ft_B.dmin;
    if (c01_car0_ft_B.msg.periodic) {
      c01_car0_ft_B.b_dx = c01_car0_ft_B.msg.points[(static_cast<int32_T>
        (c01_car0_ft_B.msg.breakslen) - 1) * 3];
      if (c01_car0_ft_B.x12 > c01_car0_ft_B.b_dx) {
        c01_car0_ft_B.x12 -= c01_car0_ft_B.b_dx;
      } else if (c01_car0_ft_B.x12 < 0.0F) {
        c01_car0_ft_B.x12 += c01_car0_ft_B.b_dx;
      }
    }

    // Outputs for Atomic SubSystem: '<S60>/mbrt_checkpoint'
    c01_car0_ft_B.dx = ((c01_car0_ft_B.In1_f.list[c01_car0_ft_P.carid_Value].s[0]
                         - c01_car0_ft_B.msg.points[c01_car0_ft_B.iprev]) *
                        c01_car0_ft_B.d12[0] +
                        (c01_car0_ft_B.In1_f.list[c01_car0_ft_P.carid_Value].s[1]
                         - c01_car0_ft_B.msg.points[c01_car0_ft_B.i]) *
                        c01_car0_ft_B.d12[1]) * c01_car0_ft_B.x12 /
      (c01_car0_ft_B.d12[0] * c01_car0_ft_B.d12[0] + c01_car0_ft_B.d12[1] *
       c01_car0_ft_B.d12[1]);

    // End of Outputs for SubSystem: '<S60>/mbrt_checkpoint'
    // End of Outputs for SubSystem: '<S72>/mbrt_checkpoint'
    if (c01_car0_ft_B.dx < 0.0F) {
      c01_car0_ft_B.dx -= c01_car0_ft_B.dx;
    } else if (c01_car0_ft_B.dx > c01_car0_ft_B.x12) {
      c01_car0_ft_B.dx = c01_car0_ft_B.x12;
    }

    c01_car0_ft_B.xinit = c01_car0_ft_B.dmin + c01_car0_ft_B.dx;
    c01_car0_ft_B.m = c01_car0_ft_B.xinit;
    c01_car0_ft_B.i = 0;
    exitg1 = false;
    while ((!exitg1) && (c01_car0_ft_B.i < 3)) {
      if (c01_car0_ft_B.bidx1 + 1 > 1073741823) {
        c01_car0_ft_B.b = MAX_int32_T;
      } else {
        c01_car0_ft_B.b = (c01_car0_ft_B.bidx1 + 1) << 1;
      }

      for (c01_car0_ft_B.iprev = 0; c01_car0_ft_B.iprev < 4; c01_car0_ft_B.iprev
           ++) {
        c01_car0_ft_B.imin2 = 400 * c01_car0_ft_B.iprev + c01_car0_ft_B.b;
        c01_car0_ft_B.n = c01_car0_ft_B.iprev << 1;
        c01_car0_ft_B.c[c01_car0_ft_B.n] =
          c01_car0_ft_B.msg.coefs[c01_car0_ft_B.imin2 - 2];
        c01_car0_ft_B.c[c01_car0_ft_B.n + 1] =
          c01_car0_ft_B.msg.coefs[c01_car0_ft_B.imin2 - 1];
      }

      c01_car0_ft_B.b_dx = (c01_car0_ft_B.m - c01_car0_ft_B.msg.points[(
        static_cast<int32_T>(c01_car0_ft_B.rtb_signalIn_breakslen) - 1) * 3] *
                            0.0F) - c01_car0_ft_B.dmin;
      c01_car0_ft_B.dist = c01_car0_ft_B.c[0];
      c01_car0_ft_B.uvp1 = c01_car0_ft_B.c[1];
      for (c01_car0_ft_B.imin2 = 0; c01_car0_ft_B.imin2 < 3; c01_car0_ft_B.imin2
           ++) {
        c01_car0_ft_B.iprev = (c01_car0_ft_B.imin2 + 1) << 1;
        c01_car0_ft_B.dist = c01_car0_ft_B.dist * c01_car0_ft_B.b_dx +
          c01_car0_ft_B.c[c01_car0_ft_B.iprev];
        c01_car0_ft_B.uvp1 = c01_car0_ft_B.c[c01_car0_ft_B.iprev + 1] +
          c01_car0_ft_B.uvp1 * c01_car0_ft_B.b_dx;
      }

      c01_car0_ft_B.leadv = 2.0F * c01_car0_ft_B.c[2];
      c01_car0_ft_B.sdv[0] = (3.0F * c01_car0_ft_B.c[0] * c01_car0_ft_B.b_dx +
        c01_car0_ft_B.leadv) * c01_car0_ft_B.b_dx + c01_car0_ft_B.c[4];
      c01_car0_ft_B.ddd = 6.0F * c01_car0_ft_B.c[0] * c01_car0_ft_B.b_dx +
        c01_car0_ft_B.leadv;
      c01_car0_ft_B.leadv = 2.0F * c01_car0_ft_B.c[3];
      c01_car0_ft_B.deltax = c01_car0_ft_B.In1_f.list[c01_car0_ft_P.carid_Value]
        .s[1] - c01_car0_ft_B.uvp1;
      c01_car0_ft_B.ddd_tmp = c01_car0_ft_B.In1_f.list[c01_car0_ft_P.carid_Value]
        .s[0] - c01_car0_ft_B.dist;
      c01_car0_ft_B.ddd = ((1.0F - c01_car0_ft_B.ddd_tmp * c01_car0_ft_B.ddd) -
                           (6.0F * c01_car0_ft_B.c[1] * c01_car0_ft_B.b_dx +
                            c01_car0_ft_B.leadv) * c01_car0_ft_B.deltax) * 2.0F;
      if (std::abs(c01_car0_ft_B.ddd) < 0.001) {
        exitg1 = true;
      } else {
        c01_car0_ft_B.deltax = -((((3.0F * c01_car0_ft_B.c[1] *
          c01_car0_ft_B.b_dx + c01_car0_ft_B.leadv) * c01_car0_ft_B.b_dx +
          c01_car0_ft_B.c[5]) * c01_car0_ft_B.deltax + c01_car0_ft_B.ddd_tmp *
          c01_car0_ft_B.sdv[0]) * -2.0F) / c01_car0_ft_B.ddd;
        c01_car0_ft_B.m += c01_car0_ft_B.deltax;
        if (std::abs(c01_car0_ft_B.deltax) < 0.001) {
          exitg1 = true;
        } else {
          c01_car0_ft_B.i++;
        }
      }
    }

    if (c01_car0_ft_B.m < c01_car0_ft_B.dmin) {
      c01_car0_ft_B.m = c01_car0_ft_B.xinit;
    } else if (c01_car0_ft_B.m > c01_car0_ft_B.dmin + c01_car0_ft_B.x12) {
      c01_car0_ft_B.m = c01_car0_ft_B.xinit;
    }

    // MATLAB Function: '<S11>/Lead Localisation' incorporates:
    //   Bias: '<S11>/Bias'
    //   BusAssignment: '<S73>/Bus Assignment1'
    //   MATLAB Function: '<S11>/Ego Localisation'
    //   SignalConversion generated from: '<S64>/signalIn'
    //   SignalConversion generated from: '<S82>/signalIn'

    c01_car0_ft_B.b_dx = (rtInfF);
    c01_car0_ft_B.leadv = 0.0F;
    for (c01_car0_ft_B.bidx1 = 0; c01_car0_ft_B.bidx1 < 2; c01_car0_ft_B.bidx1++)
    {
      if (c01_car0_ft_B.bidx1 + 1 != static_cast<uint8_T>(c01_car0_ft_B.lap)) {
        // Outputs for Atomic SubSystem: '<S60>/mbrt_checkpoint'
        c01_car0_ft_B.dist = c01_car0_ft_B.In1_f.list[c01_car0_ft_B.bidx1].s[0];
        c01_car0_ft_B.uvp1 = c01_car0_ft_B.In1_f.list[c01_car0_ft_B.bidx1].s[1];

        // End of Outputs for SubSystem: '<S60>/mbrt_checkpoint'
        if (c01_car0_ft_B.rtb_signalIn_breakslen > 0U) {
          c01_car0_ft_B.u = c01_car0_ft_B.rtb_signalIn_breakslen;
          if (c01_car0_ft_B.rtb_signalIn_breakslen > 2147483647U) {
            c01_car0_ft_B.u = 2147483647U;
          }

          c01_car0_ft_B.n = static_cast<int32_T>(c01_car0_ft_B.u);
          c01_car0_ft_B.dmin = (rtInfF);
          c01_car0_ft_B.imin2 = -1;
          std::memset(&c01_car0_ft_B.d[0], 0, 200U * sizeof(real32_T));
          for (c01_car0_ft_B.i = 0; c01_car0_ft_B.i < c01_car0_ft_B.n;
               c01_car0_ft_B.i++) {
            // Outputs for Atomic SubSystem: '<S72>/mbrt_checkpoint'
            c01_car0_ft_B.x12 = c01_car0_ft_B.msg.points[3 * c01_car0_ft_B.i + 1]
              - c01_car0_ft_B.dist;
            c01_car0_ft_B.dx = c01_car0_ft_B.msg.points[3 * c01_car0_ft_B.i + 2]
              - c01_car0_ft_B.uvp1;

            // End of Outputs for SubSystem: '<S72>/mbrt_checkpoint'
            c01_car0_ft_B.x12 = c01_car0_ft_B.x12 * c01_car0_ft_B.x12 +
              c01_car0_ft_B.dx * c01_car0_ft_B.dx;
            c01_car0_ft_B.d[c01_car0_ft_B.i] = c01_car0_ft_B.x12;
            if (c01_car0_ft_B.x12 < c01_car0_ft_B.dmin) {
              c01_car0_ft_B.dmin = c01_car0_ft_B.x12;
              c01_car0_ft_B.imin2 = c01_car0_ft_B.i;
            }
          }

          c01_car0_ft_B.iprev = c01_car0_ft_B.imin2;
          if (c01_car0_ft_B.imin2 + 1 > 2147483646) {
            c01_car0_ft_B.i = MAX_int32_T;
          } else {
            c01_car0_ft_B.i = c01_car0_ft_B.imin2 + 2;
          }

          if (c01_car0_ft_B.rtb_signalIn_periodic) {
            if (c01_car0_ft_B.imin2 < 1) {
              c01_car0_ft_B.iprev = static_cast<int32_T>(c01_car0_ft_B.u) - 1;
            }

            if (c01_car0_ft_B.i > static_cast<int32_T>(c01_car0_ft_B.u)) {
              c01_car0_ft_B.i = 2;
            }
          }

          if ((c01_car0_ft_B.iprev >= 1) && (c01_car0_ft_B.iprev <=
               static_cast<int32_T>(c01_car0_ft_B.u))) {
            if (c01_car0_ft_B.i > static_cast<int32_T>(c01_car0_ft_B.u)) {
              c01_car0_ft_B.i = c01_car0_ft_B.imin2 + 1;
              c01_car0_ft_B.imin2 = c01_car0_ft_B.iprev - 1;
            } else if (c01_car0_ft_B.d[c01_car0_ft_B.iprev - 1] <
                       c01_car0_ft_B.d[c01_car0_ft_B.i - 1]) {
              c01_car0_ft_B.i = c01_car0_ft_B.imin2 + 1;
              c01_car0_ft_B.imin2 = c01_car0_ft_B.iprev - 1;
            }
          }

          c01_car0_ft_B.iprev = (c01_car0_ft_B.i - 1) * 3;
          c01_car0_ft_B.i = 3 * c01_car0_ft_B.imin2 + 1;

          // Outputs for Atomic SubSystem: '<S72>/mbrt_checkpoint'
          c01_car0_ft_B.d12[0] = c01_car0_ft_B.msg.points[c01_car0_ft_B.iprev +
            1] - c01_car0_ft_B.msg.points[c01_car0_ft_B.i];

          // End of Outputs for SubSystem: '<S72>/mbrt_checkpoint'
          c01_car0_ft_B.n = 3 * c01_car0_ft_B.imin2 + 2;

          // Outputs for Atomic SubSystem: '<S72>/mbrt_checkpoint'
          c01_car0_ft_B.d12[1] = c01_car0_ft_B.msg.points[c01_car0_ft_B.iprev +
            2] - c01_car0_ft_B.msg.points[c01_car0_ft_B.n];
          c01_car0_ft_B.dmin = c01_car0_ft_B.msg.points[3 * c01_car0_ft_B.imin2];
          c01_car0_ft_B.x12 = c01_car0_ft_B.msg.points[c01_car0_ft_B.iprev] -
            c01_car0_ft_B.dmin;

          // End of Outputs for SubSystem: '<S72>/mbrt_checkpoint'
          if (c01_car0_ft_B.rtb_signalIn_periodic) {
            c01_car0_ft_B.iprev = (static_cast<int32_T>
              (c01_car0_ft_B.rtb_signalIn_breakslen) - 1) * 3;

            // Outputs for Atomic SubSystem: '<S72>/mbrt_checkpoint'
            if (c01_car0_ft_B.x12 > c01_car0_ft_B.msg.points[c01_car0_ft_B.iprev])
            {
              c01_car0_ft_B.x12 -= c01_car0_ft_B.msg.points[c01_car0_ft_B.iprev];
            } else if (c01_car0_ft_B.x12 < 0.0F) {
              c01_car0_ft_B.x12 += c01_car0_ft_B.msg.points[c01_car0_ft_B.iprev];
            }

            // End of Outputs for SubSystem: '<S72>/mbrt_checkpoint'
          }

          // Outputs for Atomic SubSystem: '<S72>/mbrt_checkpoint'
          c01_car0_ft_B.dx = ((c01_car0_ft_B.dist -
                               c01_car0_ft_B.msg.points[c01_car0_ft_B.i]) *
                              c01_car0_ft_B.d12[0] + (c01_car0_ft_B.uvp1 -
            c01_car0_ft_B.msg.points[c01_car0_ft_B.n]) * c01_car0_ft_B.d12[1]) *
            c01_car0_ft_B.x12 / (c01_car0_ft_B.d12[0] * c01_car0_ft_B.d12[0] +
            c01_car0_ft_B.d12[1] * c01_car0_ft_B.d12[1]);

          // End of Outputs for SubSystem: '<S72>/mbrt_checkpoint'
          if (c01_car0_ft_B.dx < 0.0F) {
            c01_car0_ft_B.dx -= c01_car0_ft_B.dx;
          } else if (c01_car0_ft_B.dx > c01_car0_ft_B.x12) {
            c01_car0_ft_B.dx = c01_car0_ft_B.x12;
          }

          c01_car0_ft_B.xinit = c01_car0_ft_B.dmin + c01_car0_ft_B.dx;
          c01_car0_ft_B.dx = c01_car0_ft_B.xinit;
          c01_car0_ft_B.i = 0;
          exitg1 = false;
          while ((!exitg1) && (c01_car0_ft_B.i < 3)) {
            for (c01_car0_ft_B.iprev = 0; c01_car0_ft_B.iprev < 200;
                 c01_car0_ft_B.iprev++) {
              c01_car0_ft_B.d[c01_car0_ft_B.iprev] = c01_car0_ft_B.msg.points[3 *
                c01_car0_ft_B.iprev];
            }

            c01_car0_ft_mbc_ppval(c01_car0_ft_B.rtb_signalIn_breakslen,
                                  c01_car0_ft_B.d, c01_car0_ft_B.msg.coefs,
                                  c01_car0_ft_B.dx, c01_car0_ft_B.imin2 + 1,
                                  c01_car0_ft_B.d12, c01_car0_ft_B.sdv,
                                  c01_car0_ft_B.sddv, &c01_car0_ft_B.iprev);
            c01_car0_ft_B.deltax = c01_car0_ft_B.dist - c01_car0_ft_B.d12[0];
            c01_car0_ft_B.ddd_tmp = c01_car0_ft_B.uvp1 - c01_car0_ft_B.d12[1];
            c01_car0_ft_B.ddd = ((1.0F - c01_car0_ft_B.deltax *
                                  c01_car0_ft_B.sddv[0]) - c01_car0_ft_B.ddd_tmp
                                 * c01_car0_ft_B.sddv[1]) * 2.0F;
            if (std::abs(c01_car0_ft_B.ddd) < 0.001) {
              exitg1 = true;
            } else {
              c01_car0_ft_B.deltax = -((c01_car0_ft_B.deltax *
                c01_car0_ft_B.sdv[0] + c01_car0_ft_B.ddd_tmp *
                c01_car0_ft_B.sdv[1]) * -2.0F) / c01_car0_ft_B.ddd;
              c01_car0_ft_B.dx += c01_car0_ft_B.deltax;
              if (std::abs(c01_car0_ft_B.deltax) < 0.001) {
                exitg1 = true;
              } else {
                c01_car0_ft_B.i++;
              }
            }
          }

          if (c01_car0_ft_B.dx < c01_car0_ft_B.dmin) {
            c01_car0_ft_B.dx = c01_car0_ft_B.xinit;
          } else if (c01_car0_ft_B.dx > c01_car0_ft_B.dmin + c01_car0_ft_B.x12)
          {
            c01_car0_ft_B.dx = c01_car0_ft_B.xinit;
          }

          for (c01_car0_ft_B.iprev = 0; c01_car0_ft_B.iprev < 200;
               c01_car0_ft_B.iprev++) {
            // Outputs for Atomic SubSystem: '<S72>/mbrt_checkpoint'
            c01_car0_ft_B.d[c01_car0_ft_B.iprev] = c01_car0_ft_B.msg.points[3 *
              c01_car0_ft_B.iprev];

            // End of Outputs for SubSystem: '<S72>/mbrt_checkpoint'
          }

          // Outputs for Atomic SubSystem: '<S72>/mbrt_checkpoint'
          c01_car0_ft_mbc_ppval(c01_car0_ft_B.rtb_signalIn_breakslen,
                                c01_car0_ft_B.d, c01_car0_ft_B.msg.coefs,
                                c01_car0_ft_B.dx, c01_car0_ft_B.imin2 + 1,
                                c01_car0_ft_B.d12, c01_car0_ft_B.sdv,
                                c01_car0_ft_B.sddv, &c01_car0_ft_B.iprev);

          // End of Outputs for SubSystem: '<S72>/mbrt_checkpoint'
          c01_car0_ft_B.w[0] = c01_car0_ft_B.dx;
          c01_car0_ft_B.w[2] = c01_car0_ft_B.d12[0];
          c01_car0_ft_B.w[3] = c01_car0_ft_B.d12[1];
        } else {
          for (c01_car0_ft_B.i = 0; c01_car0_ft_B.i < 5; c01_car0_ft_B.i++) {
            c01_car0_ft_B.w[c01_car0_ft_B.i] = 0.0F;
          }
        }

        // Outputs for Atomic SubSystem: '<S60>/mbrt_checkpoint'
        c01_car0_ft_B.uvp1 = c01_car0_ft_B.w[2] -
          c01_car0_ft_B.In1_f.list[c01_car0_ft_B.bidx1].s[0];
        c01_car0_ft_B.x12 = c01_car0_ft_B.w[3] -
          c01_car0_ft_B.In1_f.list[c01_car0_ft_B.bidx1].s[1];

        // End of Outputs for SubSystem: '<S60>/mbrt_checkpoint'
        if (std::sqrt(c01_car0_ft_B.uvp1 * c01_car0_ft_B.uvp1 +
                      c01_car0_ft_B.x12 * c01_car0_ft_B.x12) <=
            c01_car0_ft_P.P_lead_eymax) {
          c01_car0_ft_B.dist = c01_car0_ft_B.w[0] - c01_car0_ft_B.m;
          if (c01_car0_ft_B.rtb_signalIn_periodic) {
            c01_car0_ft_B.iprev = (static_cast<int32_T>
              (c01_car0_ft_B.rtb_signalIn_breakslen) - 1) * 3;

            // Outputs for Atomic SubSystem: '<S72>/mbrt_checkpoint'
            if (c01_car0_ft_B.dist <
                -c01_car0_ft_B.msg.points[c01_car0_ft_B.iprev] * 0.5F) {
              c01_car0_ft_B.dist += c01_car0_ft_B.msg.points[c01_car0_ft_B.iprev];
            } else if (c01_car0_ft_B.dist >
                       c01_car0_ft_B.msg.points[c01_car0_ft_B.iprev] * 0.5F) {
              c01_car0_ft_B.dist -= c01_car0_ft_B.msg.points[c01_car0_ft_B.iprev];
            }

            // End of Outputs for SubSystem: '<S72>/mbrt_checkpoint'
          }

          // Outputs for Atomic SubSystem: '<S72>/mbrt_checkpoint'
          if (c01_car0_ft_B.msg.vmax < 0.0F) {
            c01_car0_ft_B.dist = -c01_car0_ft_B.dist;
          }

          // End of Outputs for SubSystem: '<S72>/mbrt_checkpoint'
          if ((c01_car0_ft_B.dist >= 0.0F) && (c01_car0_ft_B.dist <
               c01_car0_ft_B.b_dx)) {
            c01_car0_ft_B.b_dx = c01_car0_ft_B.dist;

            // Outputs for Atomic SubSystem: '<S60>/mbrt_checkpoint'
            c01_car0_ft_B.leadv = c01_car0_ft_B.In1_f.list[c01_car0_ft_B.bidx1].
              v;

            // End of Outputs for SubSystem: '<S60>/mbrt_checkpoint'
          }
        }
      }
    }

    // Outputs for Atomic SubSystem: '<S60>/mbrt_checkpoint'
    // MATLAB Function: '<S13>/Safe longitudinal distance' incorporates:
    //   Constant: '<S1>/carid'
    //   Selector: '<S11>/Select Ego'
    //   SignalConversion generated from: '<S64>/signalIn'

    if (((c01_car0_ft_B.leadv > 0.0F) &&
         (c01_car0_ft_B.In1_f.list[c01_car0_ft_P.carid_Value].v > 0.0F)) ||
        ((c01_car0_ft_B.leadv < 0.0F) &&
         (c01_car0_ft_B.In1_f.list[c01_car0_ft_P.carid_Value].v < 0.0F))) {
      c01_car0_ft_B.dist = std::abs
        (c01_car0_ft_B.In1_f.list[c01_car0_ft_P.carid_Value].v);
      c01_car0_ft_B.uvp1 = static_cast<real32_T>(c01_car0_ft_P.P_cy_delta_Tt *
        c01_car0_ft_P.P_acc_amax_accel) + c01_car0_ft_B.dist;
      c01_car0_ft_B.x12 = std::abs(c01_car0_ft_B.leadv);
      c01_car0_ft_B.dmin = std::abs(((static_cast<real32_T>(0.5 *
        c01_car0_ft_P.P_acc_amax_accel * (c01_car0_ft_P.P_cy_delta_Tt *
        c01_car0_ft_P.P_cy_delta_Tt)) + c01_car0_ft_B.dist *
        static_cast<real32_T>(c01_car0_ft_P.P_cy_delta_Tt)) + c01_car0_ft_B.uvp1
        * c01_car0_ft_B.uvp1 / static_cast<real32_T>(2.0 *
        c01_car0_ft_P.P_acc_amin_brake)) - c01_car0_ft_B.x12 * c01_car0_ft_B.x12
        / static_cast<real32_T>(2.0 * c01_car0_ft_P.P_acc_amax_brake));
    } else {
      c01_car0_ft_B.dmin = (c01_car0_ft_B.In1_f.list[c01_car0_ft_P.carid_Value].
                            v *
                            c01_car0_ft_B.In1_f.list[c01_car0_ft_P.carid_Value].
                            v + c01_car0_ft_B.leadv * c01_car0_ft_B.leadv) /
        static_cast<real32_T>(2.0 * c01_car0_ft_P.P_acc_emerg_decel) + (std::abs
        (c01_car0_ft_B.leadv) + std::abs
        (c01_car0_ft_B.In1_f.list[c01_car0_ft_P.carid_Value].v)) *
        static_cast<real32_T>(c01_car0_ft_P.P_acc_emerg_reactT);
    }

    // End of Outputs for SubSystem: '<S60>/mbrt_checkpoint'
    c01_car0_ft_B.dmin += static_cast<real32_T>(c01_car0_ft_P.P_acc_xmin_anycase);

    // End of MATLAB Function: '<S13>/Safe longitudinal distance'

    // Chart: '<S22>/FSM ACC' incorporates:
    //   MATLAB Function: '<S11>/Lead Localisation'
    //   SignalConversion generated from: '<S82>/signalIn'

    switch (c01_car0_ft_DW.is_c19_mad_lib) {
     case c01_ca_IN_AdaptiveCruiseControl:
      if (c01_car0_ft_B.b_dx > c01_car0_ft_B.dmin + static_cast<real32_T>
          (c01_car0_ft_P.P_acc_xmin_accdeac)) {
        c01_car0_ft_DW.is_AdaptiveCruiseControl = c01_car0_ft_IN_NO_ACTIVE_CHILD;
        c01_car0_ft_DW.is_c19_mad_lib = c01_car0_ft_IN_CruiseControl;

        // Outputs for Atomic SubSystem: '<S72>/mbrt_checkpoint'
      } else if ((c01_car0_ft_B.b_dx <= c01_car0_ft_B.dmin +
                  static_cast<real32_T>(c01_car0_ft_P.P_acc_xmin_halt)) ||
                 (c01_car0_ft_B.msg.type ==
                  c01_car0_ft_P.ManeuverTypeBreakupLaneChange)) {
        c01_car0_ft_DW.is_AdaptiveCruiseControl = c01_car0_ft_IN_NO_ACTIVE_CHILD;
        c01_car0_ft_DW.is_c19_mad_lib = c01_car0_ft_IN_Halt;
      } else {
        switch (c01_car0_ft_DW.is_AdaptiveCruiseControl) {
         case c01_car0_ft_IN_BrakingDown:
          if ((c01_car0_ft_B.b_dx <= (c01_car0_ft_B.dmin + static_cast<real32_T>
                (c01_car0_ft_P.P_acc_xon)) + static_cast<real32_T>
               (c01_car0_ft_P.P_p_c_1)) && (std::abs(c01_car0_ft_B.leadv) > 0.15))
          {
            c01_car0_ft_DW.is_AdaptiveCruiseControl =
              c01_car0_ft_IN_HoldDistance;
          } else {
            c01_car0_ft_B.m = (c01_car0_ft_B.msg.vmax - c01_car0_ft_B.leadv) /
              static_cast<real32_T>(c01_car0_ft_P.P_acc_xactive);
            c01_car0_ft_B.vacc = (c01_car0_ft_B.msg.vmax -
                                  ((static_cast<real32_T>
              (c01_car0_ft_P.P_acc_xactive) + c01_car0_ft_B.dmin) + static_cast<
              real32_T>(c01_car0_ft_P.P_acc_xon)) * c01_car0_ft_B.m) +
              c01_car0_ft_B.m * c01_car0_ft_B.b_dx;
          }
          break;

         case c01_car0_ft_IN_HoldDistance:
          if (std::abs(c01_car0_ft_B.leadv) > std::abs(c01_car0_ft_B.msg.vmax) +
              static_cast<real32_T>(c01_car0_ft_P.P_acc_von)) {
            c01_car0_ft_DW.is_AdaptiveCruiseControl =
              c01_car0_ft_IN_KeepManeuverVmax;
          } else {
            c01_car0_ft_B.vacc = c01_car0_ft_B.leadv;
          }
          break;

         default:
          // case IN_KeepManeuverVmax:
          if (std::abs(c01_car0_ft_B.leadv) < std::abs(c01_car0_ft_B.msg.vmax) -
              0.1F) {
            c01_car0_ft_DW.is_AdaptiveCruiseControl = c01_car0_ft_IN_BrakingDown;
          } else {
            c01_car0_ft_B.vacc = c01_car0_ft_B.msg.vmax;
          }
          break;
        }

        // End of Outputs for SubSystem: '<S72>/mbrt_checkpoint'
      }
      break;

     case c01_car0_ft_IN_CruiseControl:
      // Outputs for Atomic SubSystem: '<S72>/mbrt_checkpoint'
      if (c01_car0_ft_B.msg.type == c01_car0_ft_P.ManeuverTypeBreakupLaneChange)
      {
        c01_car0_ft_DW.is_c19_mad_lib = c01_car0_ft_IN_Halt;
      } else {
        c01_car0_ft_B.a_b = std::abs(c01_car0_ft_B.leadv);
        if ((c01_car0_ft_B.b_dx <= c01_car0_ft_B.dmin + static_cast<real32_T>
             (c01_car0_ft_P.P_acc_xactive)) && (((c01_car0_ft_B.msg.vmax > 0.0F)
              && (c01_car0_ft_B.leadv > 0.0F)) || ((c01_car0_ft_B.msg.vmax <
               0.0F) && (c01_car0_ft_B.leadv < 0.0F)) || (c01_car0_ft_B.a_b <
              0.1))) {
          c01_car0_ft_DW.is_c19_mad_lib = c01_ca_IN_AdaptiveCruiseControl;
          c01_car0_ft_DW.is_AdaptiveCruiseControl = c01_car0_ft_IN_BrakingDown;
        } else if (((c01_car0_ft_B.b_dx <= c01_car0_ft_B.dmin) ||
                    (c01_car0_ft_B.b_dx <= c01_car0_ft_P.P_emerg_xmin)) &&
                   (((c01_car0_ft_B.msg.vmax > 0.0F) && (c01_car0_ft_B.leadv <
                      0.0F)) || ((c01_car0_ft_B.msg.vmax < 0.0F) &&
                     (c01_car0_ft_B.leadv > 0.0F))) && (c01_car0_ft_B.a_b > 0.2))
        {
          c01_car0_ft_DW.is_c19_mad_lib = c01__IN_FrontCollisionAvoidance;
          c01_car0_ft_DW.is_FrontCollisionAvoidance = c01_car0_ft_IN_Init;
        } else {
          c01_car0_ft_B.vacc = c01_car0_ft_B.msg.vmax;
        }
      }

      // End of Outputs for SubSystem: '<S72>/mbrt_checkpoint'
      break;

     case c01__IN_FrontCollisionAvoidance:
      switch (c01_car0_ft_DW.is_FrontCollisionAvoidance) {
       case c01_car0_IN_BrakingDownBackward:
        if (std::abs(c01_car0_ft_B.vacc) < 0.1) {
          c01_car0_ft_DW.is_FrontCollisionAvoidance = c01_car0_ft_IN_Stop;
        } else {
          c01_car0_ft_B.vacc += static_cast<real32_T>
            (c01_car0_ft_P.P_acc_emerg_decel * c01_car0_ft_P.P_dt);
        }
        break;

       case c01_car0__IN_BrakingDownForward:
        if (std::abs(c01_car0_ft_B.vacc) < 0.1) {
          c01_car0_ft_DW.is_FrontCollisionAvoidance = c01_car0_ft_IN_Stop;
        } else {
          c01_car0_ft_B.vacc += static_cast<real32_T>
            (-c01_car0_ft_P.P_acc_emerg_decel * c01_car0_ft_P.P_dt);
        }
        break;

       case c01_car0_ft_IN_Init:
        if (c01_car0_ft_B.vacc > 0.0F) {
          c01_car0_ft_DW.is_FrontCollisionAvoidance =
            c01_car0__IN_BrakingDownForward;
        } else if (c01_car0_ft_B.vacc < 0.0F) {
          c01_car0_ft_DW.is_FrontCollisionAvoidance =
            c01_car0_IN_BrakingDownBackward;
        }
        break;

       default:
        // Outputs for Atomic SubSystem: '<S72>/mbrt_checkpoint'
        // case IN_Stop:
        if ((std::abs(c01_car0_ft_B.msg.vmax) > 0.0F) && (c01_car0_ft_B.msg.type
             == c01_car0_ft_P.ManeuverTypeLaneChange)) {
          c01_car0_ft_DW.is_FrontCollisionAvoidance =
            c01_car0_ft_IN_NO_ACTIVE_CHILD;
          c01_car0_ft_DW.is_c19_mad_lib = c01_car0_ft_IN_CruiseControl;
        } else {
          c01_car0_ft_B.vacc = 0.0F;
        }

        // End of Outputs for SubSystem: '<S72>/mbrt_checkpoint'
        break;
      }
      break;

     default:
      // Outputs for Atomic SubSystem: '<S72>/mbrt_checkpoint'
      // case IN_Halt:
      if ((c01_car0_ft_B.b_dx > c01_car0_ft_B.dmin + static_cast<real32_T>
           (c01_car0_ft_P.P_cc_xactive)) && (c01_car0_ft_B.msg.type !=
           c01_car0_ft_P.ManeuverTypeBreakupLaneChange)) {
        c01_car0_ft_DW.is_c19_mad_lib = c01_car0_ft_IN_CruiseControl;
      } else {
        c01_car0_ft_B.vacc = 0.0F;
      }

      // End of Outputs for SubSystem: '<S72>/mbrt_checkpoint'
      break;
    }

    // End of Chart: '<S22>/FSM ACC'

    // Outputs for Enabled SubSystem: '<S9>/Position Control ' incorporates:
    //   EnablePort: '<S17>/Enable'

    // Outputs for Atomic SubSystem: '<S72>/mbrt_checkpoint'
    if (c01_car0_ft_B.msg.type == c01_car0_ft_P.ManeuverTypePark) {
      if (!c01_car0_ft_DW.PositionControl_MODE) {
        // SystemReset for Atomic SubSystem: '<S17>/Feed-Forward Control'
        // InitializeConditions for DiscreteIntegrator: '<S30>/int1'
        c01_car0_ft_DW.int1_DSTATE = c01_car0_ft_P.int1_IC;

        // SystemReset for MATLAB Function: '<S27>/poly5_ff'
        c01_car0_ft_DW.c_not_empty = false;

        // End of SystemReset for SubSystem: '<S17>/Feed-Forward Control'
        c01_car0_ft_DW.PositionControl_MODE = true;
      }

      // Outputs for Atomic SubSystem: '<S17>/Feed-Forward Control'
      // MATLAB Function: '<S27>/poly5_ff' incorporates:
      //   Delay: '<S9>/Delay'
      //   DiscreteIntegrator: '<S30>/int1'

      c01_car0_ft_B.m = c01_car0_ft_DW.int1_DSTATE;
      if ((!c01_car0_ft_DW.c_not_empty) || (c01_car0_ft_DW.int1_DSTATE <
           2.22044605E-16F)) {
        c01_car0_ft_DW.te = 15.0F * c01_car0_ft_B.msg.xref / (8.0F *
          c01_car0_ft_B.vacc);
        c01_car0_ft_DW.c[0] = 65536.0F * c01_car0_ft_rt_powf_snf
          (c01_car0_ft_B.vacc, 5.0F) / (253125.0F * c01_car0_ft_rt_powf_snf
          (c01_car0_ft_B.msg.xref, 4.0F));
        c01_car0_ft_DW.c[1] = -(4096.0F * c01_car0_ft_rt_powf_snf
          (c01_car0_ft_B.vacc, 4.0F)) / (3375.0F * c01_car0_ft_rt_powf_snf
          (c01_car0_ft_B.msg.xref, 3.0F));
        c01_car0_ft_DW.c[2] = 1024.0F * c01_car0_ft_rt_powf_snf
          (c01_car0_ft_B.vacc, 3.0F) / (c01_car0_ft_B.msg.xref *
          c01_car0_ft_B.msg.xref * 675.0F);
        c01_car0_ft_DW.c[3] = 0.0F;
        c01_car0_ft_DW.c[4] = 0.0F;
        c01_car0_ft_DW.c[5] = c01_car0_ft_DW.Delay_DSTATE;
        c01_car0_ft_DW.c_not_empty = true;
        c01_car0_ft_B.cd1[0] = 0.0F;
        c01_car0_ft_B.cd1[1] = 5.0F * c01_car0_ft_DW.c[0];
        c01_car0_ft_B.cd1[2] = 4.0F * c01_car0_ft_DW.c[1];
        c01_car0_ft_B.cd1[3] = 3.0F * c01_car0_ft_DW.c[2];
        c01_car0_ft_B.cd1[4] = 0.0F;
        c01_car0_ft_B.cd1[5] = 0.0F;
        c01_car0_ft_B.cd2[0] = 0.0F;
        c01_car0_ft_B.cd2[1] = 0.0F;
        c01_car0_ft_B.cd2[2] = 4.0F * c01_car0_ft_B.cd1[1];
        c01_car0_ft_B.cd2[3] = 3.0F * c01_car0_ft_B.cd1[2];
        c01_car0_ft_B.cd2[4] = 2.0F * c01_car0_ft_B.cd1[3];
        c01_car0_ft_B.cd2[5] = 0.0F;
        c01_car0_ft_B.a_tmp = c01_car0_ft_P.poly5_ff_P_cv_kr *
          c01_car0_ft_P.poly5_ff_P_p_k;
        c01_car0_ft_B.a_b = c01_car0_ft_P.P_cv_Ti * c01_car0_ft_P.P_p_T
          * c01_car0_ft_P.P_p_Tt / c01_car0_ft_B.a_tmp;
        c01_car0_ft_B.b_a = (c01_car0_ft_P.P_p_T + c01_car0_ft_P.P_p_Tt) *
          c01_car0_ft_P.P_cv_Ti / c01_car0_ft_B.a_tmp;
        c01_car0_ft_B.a_tmp = (1.0 / c01_car0_ft_B.a_tmp + 1.0) *
          c01_car0_ft_P.P_cv_Ti;
        c01_car0_ft_B.dist = static_cast<real32_T>(c01_car0_ft_B.a_b) * 0.0F;
        c01_car0_ft_B.a[0] = c01_car0_ft_B.dist;
        c01_car0_ft_B.a[1] = c01_car0_ft_B.dist;
        c01_car0_ft_B.a[2] = c01_car0_ft_B.dist;
        c01_car0_ft_B.a[3] = 3.0F * c01_car0_ft_B.cd2[2] * static_cast<real32_T>
          (c01_car0_ft_B.a_b);
        c01_car0_ft_B.a[4] = 2.0F * c01_car0_ft_B.cd2[3] * static_cast<real32_T>
          (c01_car0_ft_B.a_b);
        c01_car0_ft_B.a[5] = static_cast<real32_T>(c01_car0_ft_B.a_b) *
          c01_car0_ft_B.cd2[4];
        for (c01_car0_ft_B.lap = 0; c01_car0_ft_B.lap <= 0; c01_car0_ft_B.lap +=
             4) {
          tmp = _mm_loadu_ps(&c01_car0_ft_B.cd2[c01_car0_ft_B.lap]);
          tmp_0 = _mm_loadu_ps(&c01_car0_ft_B.a[c01_car0_ft_B.lap]);
          tmp_1 = _mm_loadu_ps(&c01_car0_ft_B.cd1[c01_car0_ft_B.lap]);
          tmp_2 = _mm_loadu_ps(&c01_car0_ft_DW.c[c01_car0_ft_B.lap]);
          _mm_storeu_ps(&c01_car0_ft_DW.cff[c01_car0_ft_B.lap], _mm_add_ps
                        (_mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_set1_ps(
            static_cast<real32_T>(c01_car0_ft_B.b_a)), tmp), tmp_0), _mm_mul_ps
            (_mm_set1_ps(static_cast<real32_T>(c01_car0_ft_B.a_tmp)), tmp_1)),
                         tmp_2));
        }

        for (c01_car0_ft_B.lap = 4; c01_car0_ft_B.lap < 6; c01_car0_ft_B.lap++)
        {
          c01_car0_ft_DW.cff[c01_car0_ft_B.lap] = ((static_cast<real32_T>
            (c01_car0_ft_B.b_a) * c01_car0_ft_B.cd2[c01_car0_ft_B.lap] +
            c01_car0_ft_B.a[c01_car0_ft_B.lap]) + static_cast<real32_T>
            (c01_car0_ft_B.a_tmp) * c01_car0_ft_B.cd1[c01_car0_ft_B.lap]) +
            c01_car0_ft_DW.c[c01_car0_ft_B.lap];
        }
      }

      if (c01_car0_ft_DW.int1_DSTATE > c01_car0_ft_DW.te) {
        c01_car0_ft_B.m = c01_car0_ft_DW.te;
      }

      c01_car0_ft_B.dist = c01_car0_ft_DW.c[0];
      c01_car0_ft_B.uvp1 = c01_car0_ft_DW.cff[0];
      for (c01_car0_ft_B.lap = 0; c01_car0_ft_B.lap < 5; c01_car0_ft_B.lap++) {
        c01_car0_ft_B.dist = c01_car0_ft_B.m * c01_car0_ft_B.dist +
          c01_car0_ft_DW.c[c01_car0_ft_B.lap + 1];
        c01_car0_ft_B.uvp1 = c01_car0_ft_B.m * c01_car0_ft_B.uvp1 +
          c01_car0_ft_DW.cff[c01_car0_ft_B.lap + 1];
      }

      // Outputs for Enabled SubSystem: '<S27>/Gvp1' incorporates:
      //   EnablePort: '<S28>/Enable'

      if (c01_car0_ft_B.m < c01_car0_ft_DW.te) {
        if (!c01_car0_ft_DW.Gvp1_MODE) {
          // InitializeConditions for UnitDelay: '<S28>/Unit Delay1'
          c01_car0_ft_DW.UnitDelay1_DSTATE =
            c01_car0_ft_P.UnitDelay1_InitialCondition;

          // InitializeConditions for UnitDelay: '<S28>/Unit Delay2'
          c01_car0_ft_DW.UnitDelay2_DSTATE =
            c01_car0_ft_P.UnitDelay2_InitialCondition;

          // InitializeConditions for UnitDelay: '<S28>/Unit Delay'
          c01_car0_ft_DW.UnitDelay_DSTATE_p =
            c01_car0_ft_P.UnitDelay_InitialCondition_c;
          c01_car0_ft_DW.Gvp1_MODE = true;
        }

        // Switch: '<S28>/Switch' incorporates:
        //   Constant: '<S28>/Constant1'
        //   Sum: '<S28>/Subtract'
        //   UnitDelay: '<S28>/Unit Delay'
        //   UnitDelay: '<S28>/Unit Delay2'

        if (c01_car0_ft_DW.UnitDelay2_DSTATE) {
          c01_car0_ft_B.b_dx = c01_car0_ft_P.Constant1_Value_l;
        } else {
          c01_car0_ft_B.b_dx = c01_car0_ft_B.uvp1 -
            c01_car0_ft_DW.UnitDelay_DSTATE_p;
        }

        // Gain: '<S28>/Gain1' incorporates:
        //   Gain: '<S28>/Gain'
        //   Gain: '<S28>/Gain2'
        //   Sum: '<S28>/Add'
        //   Switch: '<S28>/Switch'
        //   UnitDelay: '<S28>/Unit Delay1'

        c01_car0_ft_B.Gain1 = (c01_car0_ft_P.Gain_Gain *
          c01_car0_ft_DW.UnitDelay1_DSTATE + c01_car0_ft_P.Gain2_Gain *
          c01_car0_ft_B.b_dx) * c01_car0_ft_P.Gain1_Gain;

        // Update for UnitDelay: '<S28>/Unit Delay1'
        c01_car0_ft_DW.UnitDelay1_DSTATE = c01_car0_ft_B.Gain1;

        // Update for UnitDelay: '<S28>/Unit Delay2' incorporates:
        //   Constant: '<S28>/Constant'

        c01_car0_ft_DW.UnitDelay2_DSTATE = c01_car0_ft_P.Constant_Value_ia;

        // Update for UnitDelay: '<S28>/Unit Delay'
        c01_car0_ft_DW.UnitDelay_DSTATE_p = c01_car0_ft_B.uvp1;
      } else if (c01_car0_ft_DW.Gvp1_MODE) {
        // Disable for Gain: '<S28>/Gain1' incorporates:
        //   Outport: '<S28>/uvp'

        c01_car0_ft_B.Gain1 = c01_car0_ft_P.uvp_Y0;
        c01_car0_ft_DW.Gvp1_MODE = false;
      }

      // End of Outputs for SubSystem: '<S27>/Gvp1'

      // Update for DiscreteIntegrator: '<S30>/int1' incorporates:
      //   Constant: '<S30>/Constant1'
      //   MATLAB Function: '<S27>/poly5_ff'

      c01_car0_ft_DW.int1_DSTATE += c01_car0_ft_P.int1_gainval *
        c01_car0_ft_P.Constant1_Value_ld;

      // End of Outputs for SubSystem: '<S17>/Feed-Forward Control'

      // ManualSwitch: '<S17>/Manual Switch' incorporates:
      //   Constant: '<S17>/Constant'

      if (c01_car0_ft_P.ManualSwitch_CurrentSetting == 1) {
        c01_car0_ft_B.b_dx = c01_car0_ft_P.Constant_Value_c;
      } else {
        c01_car0_ft_B.b_dx = c01_car0_ft_B.Gain1;
      }

      // Sum: '<S17>/Manipulation Signal' incorporates:
      //   Delay: '<S9>/Delay'
      //   Gain: '<S17>/Feed-Back Control'
      //   ManualSwitch: '<S17>/Manual Switch'
      //   Sum: '<S17>/Add'

      c01_car0_ft_B.Saturation = (c01_car0_ft_B.dist -
        c01_car0_ft_DW.Delay_DSTATE) * c01_car0_ft_P.P_cx_k + c01_car0_ft_B.b_dx;

      // Saturate: '<S17>/Saturation'
      if (c01_car0_ft_B.Saturation > c01_car0_ft_P.Saturation_UpperSat) {
        // Sum: '<S17>/Manipulation Signal' incorporates:
        //   Saturate: '<S17>/Saturation'

        c01_car0_ft_B.Saturation = c01_car0_ft_P.Saturation_UpperSat;
      } else if (c01_car0_ft_B.Saturation < c01_car0_ft_P.Saturation_LowerSat) {
        // Sum: '<S17>/Manipulation Signal' incorporates:
        //   Saturate: '<S17>/Saturation'

        c01_car0_ft_B.Saturation = c01_car0_ft_P.Saturation_LowerSat;
      }

      // End of Saturate: '<S17>/Saturation'

      // Abs: '<S12>/Abs1' incorporates:
      //   Switch: '<S9>/Switch'

      c01_car0_ft_B.b_dx = std::abs(c01_car0_ft_B.vacc);

      // Abs: '<S12>/Abs' incorporates:
      //   Switch: '<S9>/Switch'

      c01_car0_ft_B.dist = std::abs(c01_car0_ft_B.Saturation);

      // MinMax: '<S12>/Min' incorporates:
      //   Switch: '<S9>/Switch'

      c01_car0_ft_B.m = std::fmin(c01_car0_ft_B.dist, c01_car0_ft_B.b_dx);

      // Switch: '<S12>/Switch' incorporates:
      //   Gain: '<S12>/Gain'
      //   Logic: '<S12>/OR'
      //   RelationalOperator: '<S12>/Relational Operator'
      //   RelationalOperator: '<S12>/Relational Operator1'
      //   Switch: '<S9>/Switch'

      if ((c01_car0_ft_B.dist == c01_car0_ft_B.m) || (c01_car0_ft_B.b_dx ==
           c01_car0_ft_B.m)) {
        // Switch: '<S12>/Switch1' incorporates:
        //   Constant: '<S12>/Constant'
        //   Constant: '<S12>/Constant1'
        //   RelationalOperator: '<S12>/Relational Operator2'

        if (c01_car0_ft_B.m <= c01_car0_ft_P.Constant1_Value) {
          c01_car0_ft_B.m = c01_car0_ft_P.Constant_Value_at;
        }

        // End of Switch: '<S12>/Switch1'
      } else {
        c01_car0_ft_B.m *= c01_car0_ft_P.Gain_Gain_k;
      }

      // End of Switch: '<S12>/Switch'
    } else {
      if (c01_car0_ft_DW.PositionControl_MODE) {
        // Disable for Atomic SubSystem: '<S17>/Feed-Forward Control'
        // Disable for Enabled SubSystem: '<S27>/Gvp1'
        if (c01_car0_ft_DW.Gvp1_MODE) {
          // Disable for Gain: '<S28>/Gain1' incorporates:
          //   Outport: '<S28>/uvp'

          c01_car0_ft_B.Gain1 = c01_car0_ft_P.uvp_Y0;
          c01_car0_ft_DW.Gvp1_MODE = false;
        }

        // End of Disable for SubSystem: '<S27>/Gvp1'
        // End of Disable for SubSystem: '<S17>/Feed-Forward Control'
        c01_car0_ft_DW.PositionControl_MODE = false;
      }

      // Switch: '<S9>/Switch'
      c01_car0_ft_B.m = c01_car0_ft_B.vacc;
    }

    // End of Outputs for SubSystem: '<S72>/mbrt_checkpoint'
    // End of Outputs for SubSystem: '<S9>/Position Control '

    // Outputs for Atomic SubSystem: '<S9>/Reference Path'
    // Outputs for Atomic SubSystem: '<S60>/mbrt_checkpoint'
    // MATLAB Function: '<S18>/Target Course' incorporates:
    //   Constant: '<S14>/Constant'
    //   Constant: '<S1>/carid'
    //   MATLAB Function: '<S27>/poly5_ff'
    //   RelationalOperator: '<S14>/Compare'
    //   Selector: '<S9>/Selector'
    //   SignalConversion generated from: '<S64>/signalIn'
    //   SignalConversion generated from: '<S82>/signalIn'

    c01_car0_ft_B.dist = c01_car0_ft_B.In1_f.list[c01_car0_ft_P.carid_Value].s[0];
    c01_car0_ft_B.uvp1 = c01_car0_ft_B.In1_f.list[c01_car0_ft_P.carid_Value].s[1];

    // End of Outputs for SubSystem: '<S60>/mbrt_checkpoint'

    // Outputs for Atomic SubSystem: '<S72>/mbrt_checkpoint'
    if (c01_car0_ft_B.msg.breakslen > 0U) {
      c01_car0_ft_B.u = c01_car0_ft_B.msg.breakslen;
      if (c01_car0_ft_B.msg.breakslen > 2147483647U) {
        c01_car0_ft_B.u = 2147483647U;
      }

      c01_car0_ft_B.n = static_cast<int32_T>(c01_car0_ft_B.u);
      c01_car0_ft_B.dmin = (rtInfF);
      c01_car0_ft_B.imin2 = -1;
      std::memset(&c01_car0_ft_B.d[0], 0, 200U * sizeof(real32_T));
      for (c01_car0_ft_B.i = 0; c01_car0_ft_B.i < c01_car0_ft_B.n;
           c01_car0_ft_B.i++) {
        c01_car0_ft_B.x12 = c01_car0_ft_B.msg.points[3 * c01_car0_ft_B.i + 1] -
          c01_car0_ft_B.dist;
        c01_car0_ft_B.dx = c01_car0_ft_B.msg.points[3 * c01_car0_ft_B.i + 2] -
          c01_car0_ft_B.uvp1;
        c01_car0_ft_B.x12 = c01_car0_ft_B.x12 * c01_car0_ft_B.x12 +
          c01_car0_ft_B.dx * c01_car0_ft_B.dx;
        c01_car0_ft_B.d[c01_car0_ft_B.i] = c01_car0_ft_B.x12;
        if (c01_car0_ft_B.x12 < c01_car0_ft_B.dmin) {
          c01_car0_ft_B.dmin = c01_car0_ft_B.x12;
          c01_car0_ft_B.imin2 = c01_car0_ft_B.i;
        }
      }

      c01_car0_ft_B.iprev = c01_car0_ft_B.imin2;
      if (c01_car0_ft_B.imin2 + 1 > 2147483646) {
        c01_car0_ft_B.i = MAX_int32_T;
      } else {
        c01_car0_ft_B.i = c01_car0_ft_B.imin2 + 2;
      }

      if (c01_car0_ft_B.msg.periodic) {
        if (c01_car0_ft_B.imin2 < 1) {
          c01_car0_ft_B.iprev = static_cast<int32_T>(c01_car0_ft_B.u) - 1;
        }

        if (c01_car0_ft_B.i > static_cast<int32_T>(c01_car0_ft_B.u)) {
          c01_car0_ft_B.i = 2;
        }
      }

      if ((c01_car0_ft_B.iprev >= 1) && (c01_car0_ft_B.iprev <=
           static_cast<int32_T>(c01_car0_ft_B.u))) {
        if (c01_car0_ft_B.i > static_cast<int32_T>(c01_car0_ft_B.u)) {
          c01_car0_ft_B.i = c01_car0_ft_B.imin2 + 1;
          c01_car0_ft_B.imin2 = c01_car0_ft_B.iprev - 1;
        } else if (c01_car0_ft_B.d[c01_car0_ft_B.iprev - 1] <
                   c01_car0_ft_B.d[c01_car0_ft_B.i - 1]) {
          c01_car0_ft_B.i = c01_car0_ft_B.imin2 + 1;
          c01_car0_ft_B.imin2 = c01_car0_ft_B.iprev - 1;
        }
      }

      c01_car0_ft_B.iprev = (c01_car0_ft_B.i - 1) * 3;
      c01_car0_ft_B.i = 3 * c01_car0_ft_B.imin2 + 1;
      c01_car0_ft_B.d12[0] = c01_car0_ft_B.msg.points[c01_car0_ft_B.iprev + 1] -
        c01_car0_ft_B.msg.points[c01_car0_ft_B.i];
      c01_car0_ft_B.n = 3 * c01_car0_ft_B.imin2 + 2;
      c01_car0_ft_B.d12[1] = c01_car0_ft_B.msg.points[c01_car0_ft_B.iprev + 2] -
        c01_car0_ft_B.msg.points[c01_car0_ft_B.n];
      c01_car0_ft_B.dmin = c01_car0_ft_B.msg.points[3 * c01_car0_ft_B.imin2];
      c01_car0_ft_B.x12 = c01_car0_ft_B.msg.points[c01_car0_ft_B.iprev] -
        c01_car0_ft_B.dmin;
      if (c01_car0_ft_B.msg.periodic) {
        c01_car0_ft_B.b_dx = c01_car0_ft_B.msg.points[(static_cast<int32_T>
          (c01_car0_ft_B.msg.breakslen) - 1) * 3];
        if (c01_car0_ft_B.x12 > c01_car0_ft_B.b_dx) {
          c01_car0_ft_B.x12 -= c01_car0_ft_B.b_dx;
        } else if (c01_car0_ft_B.x12 < 0.0F) {
          c01_car0_ft_B.x12 += c01_car0_ft_B.b_dx;
        }
      }

      c01_car0_ft_B.dx = ((c01_car0_ft_B.dist -
                           c01_car0_ft_B.msg.points[c01_car0_ft_B.i]) *
                          c01_car0_ft_B.d12[0] + (c01_car0_ft_B.uvp1 -
        c01_car0_ft_B.msg.points[c01_car0_ft_B.n]) * c01_car0_ft_B.d12[1]) *
        c01_car0_ft_B.x12 / (c01_car0_ft_B.d12[0] * c01_car0_ft_B.d12[0] +
        c01_car0_ft_B.d12[1] * c01_car0_ft_B.d12[1]);
      if (c01_car0_ft_B.dx < 0.0F) {
        c01_car0_ft_B.dx -= c01_car0_ft_B.dx;
      } else if (c01_car0_ft_B.dx > c01_car0_ft_B.x12) {
        c01_car0_ft_B.dx = c01_car0_ft_B.x12;
      }

      c01_car0_ft_B.xinit = c01_car0_ft_B.dmin + c01_car0_ft_B.dx;
      c01_car0_ft_B.dx = c01_car0_ft_B.xinit;
      c01_car0_ft_B.i = 0;
      exitg1 = false;
      while ((!exitg1) && (c01_car0_ft_B.i < 3)) {
        for (c01_car0_ft_B.lap = 0; c01_car0_ft_B.lap < 200; c01_car0_ft_B.lap++)
        {
          c01_car0_ft_B.d[c01_car0_ft_B.lap] = c01_car0_ft_B.msg.points[3 *
            c01_car0_ft_B.lap];
        }

        c01_car0_ft_mbc_ppval(c01_car0_ft_B.rtb_signalIn_breakslen,
                              c01_car0_ft_B.d, c01_car0_ft_B.msg.coefs,
                              c01_car0_ft_B.dx, c01_car0_ft_B.imin2 + 1,
                              c01_car0_ft_B.d12, c01_car0_ft_B.sdv,
                              c01_car0_ft_B.sddv, &c01_car0_ft_B.iprev);
        c01_car0_ft_B.deltax = c01_car0_ft_B.dist - c01_car0_ft_B.d12[0];
        c01_car0_ft_B.ddd_tmp = c01_car0_ft_B.uvp1 - c01_car0_ft_B.d12[1];
        c01_car0_ft_B.ddd = ((1.0F - c01_car0_ft_B.deltax * c01_car0_ft_B.sddv[0])
                             - c01_car0_ft_B.ddd_tmp * c01_car0_ft_B.sddv[1]) *
          2.0F;
        if (std::abs(c01_car0_ft_B.ddd) < 0.001) {
          exitg1 = true;
        } else {
          c01_car0_ft_B.deltax = -((c01_car0_ft_B.deltax * c01_car0_ft_B.sdv[0]
            + c01_car0_ft_B.ddd_tmp * c01_car0_ft_B.sdv[1]) * -2.0F) /
            c01_car0_ft_B.ddd;
          c01_car0_ft_B.dx += c01_car0_ft_B.deltax;
          if (std::abs(c01_car0_ft_B.deltax) < 0.001) {
            exitg1 = true;
          } else {
            c01_car0_ft_B.i++;
          }
        }
      }

      if (c01_car0_ft_B.dx < c01_car0_ft_B.dmin) {
        c01_car0_ft_B.dx = c01_car0_ft_B.xinit;
      } else if (c01_car0_ft_B.dx > c01_car0_ft_B.dmin + c01_car0_ft_B.x12) {
        c01_car0_ft_B.dx = c01_car0_ft_B.xinit;
      }

      for (c01_car0_ft_B.lap = 0; c01_car0_ft_B.lap < 200; c01_car0_ft_B.lap++)
      {
        c01_car0_ft_B.d[c01_car0_ft_B.lap] = c01_car0_ft_B.msg.points[3 *
          c01_car0_ft_B.lap];
      }

      c01_car0_ft_mbc_ppval(c01_car0_ft_B.msg.breakslen, c01_car0_ft_B.d,
                            c01_car0_ft_B.msg.coefs, c01_car0_ft_B.dx,
                            c01_car0_ft_B.imin2 + 1, c01_car0_ft_B.d12,
                            c01_car0_ft_B.sdv, c01_car0_ft_B.sddv,
                            &c01_car0_ft_B.iprev);
      c01_car0_ft_B.dist = c01_car0_ft_B.m * static_cast<real32_T>
        (c01_car0_ft_P.P_cy_delta_Tt) + c01_car0_ft_B.dx;
      if (c01_car0_ft_B.msg.periodic) {
        c01_car0_ft_B.b_dx = c01_car0_ft_B.msg.points[(static_cast<int32_T>
          (c01_car0_ft_B.msg.breakslen) - 1) * 3];
        if (c01_car0_ft_B.dist > c01_car0_ft_B.b_dx) {
          c01_car0_ft_B.dist -= c01_car0_ft_B.b_dx;
        } else if (c01_car0_ft_B.dx < 0.0F) {
          c01_car0_ft_B.dist += c01_car0_ft_B.b_dx;
        }
      }

      c01_car0_ft_B.lap = 0;
      c01_car0_ft_B.b_dx = c01_car0_ft_B.msg.points[(static_cast<int32_T>
        (c01_car0_ft_B.msg.breakslen) - 1) * 3];
      if (c01_car0_ft_B.dist > c01_car0_ft_B.b_dx) {
        c01_car0_ft_B.lap = 1;
      }

      c01_car0_ft_B.b_dx = c01_car0_ft_B.dist - c01_car0_ft_B.b_dx *
        static_cast<real32_T>(c01_car0_ft_B.lap);
      c01_car0_ft_B.bidx1 = 1;
      c01_car0_ft_B.u = c01_car0_ft_B.msg.breakslen;
      if (c01_car0_ft_B.msg.breakslen > 2147483647U) {
        c01_car0_ft_B.u = 2147483647U;
      }

      c01_car0_ft_B.imin2 = static_cast<int32_T>(c01_car0_ft_B.u);
      while (c01_car0_ft_B.bidx1 < c01_car0_ft_B.imin2 - 1) {
        if ((c01_car0_ft_B.bidx1 < 0) && (c01_car0_ft_B.imin2 < MIN_int32_T
             - c01_car0_ft_B.bidx1)) {
          c01_car0_ft_B.lap = MIN_int32_T;
        } else if ((c01_car0_ft_B.bidx1 > 0) && (c01_car0_ft_B.imin2 >
                    MAX_int32_T - c01_car0_ft_B.bidx1)) {
          c01_car0_ft_B.lap = MAX_int32_T;
        } else {
          c01_car0_ft_B.lap = c01_car0_ft_B.bidx1 + c01_car0_ft_B.imin2;
        }

        c01_car0_ft_B.iprev = static_cast<int32_T>(std::floor
          (static_cast<real32_T>(c01_car0_ft_B.lap) / 2.0F));
        c01_car0_ft_B.lap = (c01_car0_ft_B.iprev - 1) * 3;
        if (c01_car0_ft_B.b_dx >= c01_car0_ft_B.msg.points[c01_car0_ft_B.lap]) {
          c01_car0_ft_B.bidx1 = c01_car0_ft_B.iprev;
        } else if (c01_car0_ft_B.b_dx <
                   c01_car0_ft_B.msg.points[c01_car0_ft_B.lap]) {
          c01_car0_ft_B.imin2 = c01_car0_ft_B.iprev;
        }
      }

      if (c01_car0_ft_B.bidx1 > 1073741823) {
        c01_car0_ft_B.b = MAX_int32_T;
      } else if (c01_car0_ft_B.bidx1 <= -1073741824) {
        c01_car0_ft_B.b = MIN_int32_T;
      } else {
        c01_car0_ft_B.b = c01_car0_ft_B.bidx1 << 1;
      }

      if (c01_car0_ft_B.b < -2147483647) {
        c01_car0_ft_B.iprev = MIN_int32_T;
      } else {
        c01_car0_ft_B.iprev = c01_car0_ft_B.b - 1;
      }

      for (c01_car0_ft_B.lap = 0; c01_car0_ft_B.lap < 4; c01_car0_ft_B.lap++) {
        c01_car0_ft_B.imin2 = 400 * c01_car0_ft_B.lap + c01_car0_ft_B.iprev;
        c01_car0_ft_B.n = c01_car0_ft_B.lap << 1;
        c01_car0_ft_B.c[c01_car0_ft_B.n] =
          c01_car0_ft_B.msg.coefs[c01_car0_ft_B.imin2 - 1];
        c01_car0_ft_B.c[c01_car0_ft_B.n + 1] =
          c01_car0_ft_B.msg.coefs[c01_car0_ft_B.imin2];
      }

      c01_car0_ft_B.b_dx -= c01_car0_ft_B.msg.points[(c01_car0_ft_B.bidx1 - 1) *
        3];
      c01_car0_ft_B.leadv = 2.0F * c01_car0_ft_B.c[2];
      c01_car0_ft_B.dist = (3.0F * c01_car0_ft_B.c[0] * c01_car0_ft_B.b_dx +
                            c01_car0_ft_B.leadv) * c01_car0_ft_B.b_dx +
        c01_car0_ft_B.c[4];
      c01_car0_ft_B.ddd = 6.0F * c01_car0_ft_B.c[0] * c01_car0_ft_B.b_dx +
        c01_car0_ft_B.leadv;
      c01_car0_ft_B.leadv = 2.0F * c01_car0_ft_B.c[3];
      c01_car0_ft_B.uvp1 = (3.0F * c01_car0_ft_B.c[1] * c01_car0_ft_B.b_dx +
                            c01_car0_ft_B.leadv) * c01_car0_ft_B.b_dx +
        c01_car0_ft_B.c[5];
      c01_car0_ft_B.w[0] = c01_car0_ft_B.dx;
      c01_car0_ft_B.w[1] = c01_car0_ft_rt_atan2f_snf(c01_car0_ft_B.sdv[1],
        c01_car0_ft_B.sdv[0]);
      c01_car0_ft_B.w[2] = c01_car0_ft_B.d12[0];
      c01_car0_ft_B.w[3] = c01_car0_ft_B.d12[1];
      c01_car0_ft_B.w[4] = ((6.0F * c01_car0_ft_B.c[1] * c01_car0_ft_B.b_dx +
        c01_car0_ft_B.leadv) * c01_car0_ft_B.dist - c01_car0_ft_B.ddd *
                            c01_car0_ft_B.uvp1) / c01_car0_ft_rt_powf_snf(std::
        sqrt(c01_car0_ft_B.dist * c01_car0_ft_B.dist + c01_car0_ft_B.uvp1 *
             c01_car0_ft_B.uvp1), 3.0F);
    } else {
      for (c01_car0_ft_B.i = 0; c01_car0_ft_B.i < 5; c01_car0_ft_B.i++) {
        c01_car0_ft_B.w[c01_car0_ft_B.i] = 0.0F;
      }
    }

    // End of Outputs for SubSystem: '<S72>/mbrt_checkpoint'

    // Outputs for Atomic SubSystem: '<S60>/mbrt_checkpoint'
    c01_car0_ft_B.dist = c01_car0_ft_B.w[2] -
      c01_car0_ft_B.In1_f.list[c01_car0_ft_P.carid_Value].s[0];
    c01_car0_ft_B.b_dx = c01_car0_ft_B.w[3] -
      c01_car0_ft_B.In1_f.list[c01_car0_ft_P.carid_Value].s[1];

    // End of Outputs for SubSystem: '<S60>/mbrt_checkpoint'
    if (std::sqrt(c01_car0_ft_B.dist * c01_car0_ft_B.dist + c01_car0_ft_B.b_dx *
                  c01_car0_ft_B.b_dx) > 5.0 * c01_car0_ft_P.TargetCourse_P_p_l)
    {
      c01_car0_ft_B.w[1] = c01_car0_ft_rt_atan2f_snf(c01_car0_ft_B.b_dx,
        c01_car0_ft_B.dist);
      c01_car0_ft_B.w[4] = 0.0F;
    }

    // End of MATLAB Function: '<S18>/Target Course'
    // End of Outputs for SubSystem: '<S9>/Reference Path'

    // Outputs for Atomic SubSystem: '<S9>/Lateral Control'
    // Outputs for Atomic SubSystem: '<S60>/mbrt_checkpoint'
    // Sum: '<S16>/Add' incorporates:
    //   Constant: '<S1>/carid'
    //   Selector: '<S9>/Selector'
    //   SignalConversion generated from: '<S64>/signalIn'

    c01_car0_ft_B.dist = c01_car0_ft_B.In1_f.list[c01_car0_ft_P.carid_Value].psi
      - c01_car0_ft_B.w[1];

    // End of Outputs for SubSystem: '<S60>/mbrt_checkpoint'

    // Switch: '<S16>/Switch' incorporates:
    //   Saturate: '<S16>/Negative case'

    if (c01_car0_ft_B.m >= c01_car0_ft_P.Switch_Threshold) {
      // Saturate: '<S16>/Positive case'
      if (c01_car0_ft_B.m > c01_car0_ft_P.Positivecase_UpperSat) {
        c01_car0_ft_B.b_dx = c01_car0_ft_P.Positivecase_UpperSat;
      } else if (c01_car0_ft_B.m < c01_car0_ft_P.P_cy_v_min) {
        c01_car0_ft_B.b_dx = c01_car0_ft_P.P_cy_v_min;
      } else {
        c01_car0_ft_B.b_dx = c01_car0_ft_B.m;
      }

      // End of Saturate: '<S16>/Positive case'
    } else if (c01_car0_ft_B.m > c01_car0_ft_P.Negativecase_UpperSat) {
      // Saturate: '<S16>/Negative case'
      c01_car0_ft_B.b_dx = c01_car0_ft_P.Negativecase_UpperSat;
    } else if (c01_car0_ft_B.m < c01_car0_ft_P.Negativecase_LowerSat) {
      // Saturate: '<S16>/Negative case'
      c01_car0_ft_B.b_dx = c01_car0_ft_P.Negativecase_LowerSat;
    } else {
      // Saturate: '<S16>/Negative case'
      c01_car0_ft_B.b_dx = c01_car0_ft_B.m;
    }

    // End of Switch: '<S16>/Switch'

    // Outputs for Atomic SubSystem: '<S60>/mbrt_checkpoint'
    // Sum: '<S25>/Add3' incorporates:
    //   Constant: '<S1>/carid'
    //   Product: '<S25>/Product'
    //   Product: '<S25>/Product1'
    //   Selector: '<S9>/Selector'
    //   SignalConversion generated from: '<S64>/signalIn'
    //   Sum: '<S25>/Add1'
    //   Sum: '<S25>/Add2'
    //   Trigonometry: '<S25>/Closest neighbor4'

    c01_car0_ft_B.uvp1 = (c01_car0_ft_B.In1_f.list[c01_car0_ft_P.carid_Value].s
                          [1] - c01_car0_ft_B.w[3]) * std::cos(c01_car0_ft_B.w[1])
      - (c01_car0_ft_B.In1_f.list[c01_car0_ft_P.carid_Value].s[0] -
         c01_car0_ft_B.w[2]) * std::sin(c01_car0_ft_B.w[1]);

    // End of Outputs for SubSystem: '<S60>/mbrt_checkpoint'

    // DiscreteIntegrator: '<S16>/Discrete-Time Integrator'
    c01_car0_ft_DW.DiscreteTimeIntegrator_DSTATE +=
      c01_car0_ft_P.DiscreteTimeIntegrator_gainval * c01_car0_ft_B.uvp1;

    // Sum: '<S16>/Add1' incorporates:
    //   Gain: '<S16>/kff'
    //   Gain: '<S16>/ki'
    //   Gain: '<S16>/kpsi'
    //   Gain: '<S16>/ky'
    //   MATLAB Function: '<S16>/Normalize circle'
    //   Product: '<S16>/Divide'
    //   Product: '<S16>/Divide1'
    //   Product: '<S16>/Product'
    //   Trigonometry: '<S16>/Trigonometric Function'

    c01_car0_ft_B.dist = (((c01_car0_ft_B.dist - std::floor(c01_car0_ft_B.dist /
      6.28318548F + 0.5F) * 6.28318548F) * c01_car0_ft_P.kpsi_Gain /
      c01_car0_ft_B.b_dx + std::atan(c01_car0_ft_P.kff_Gain * c01_car0_ft_B.w[4]))
                          + c01_car0_ft_P.ky_Gain * c01_car0_ft_B.uvp1 /
                          (c01_car0_ft_B.b_dx * c01_car0_ft_B.b_dx)) +
      c01_car0_ft_P.ki_Gain * c01_car0_ft_DW.DiscreteTimeIntegrator_DSTATE;

    // End of Outputs for SubSystem: '<S9>/Lateral Control'

    // MATLAB Function: '<S9>/Drive Comand' incorporates:
    //   SignalConversion generated from: '<S82>/signalIn'

    c01_car0_ft_B.cmd = c01_car0_ft_P.CarInputsCmdHalt;

    // Outputs for Atomic SubSystem: '<S72>/mbrt_checkpoint'
    if (c01_car0_ft_B.msg.type == c01_car0_ft_P.ManeuverTypePark) {
      c01_car0_ft_B.cmd = c01_car0_ft_P.CarInputsCmdSlow;
    } else if ((c01_car0_ft_B.msg.type == c01_car0_ft_P.ManeuverTypePathFollow) ||
               (c01_car0_ft_B.msg.type == c01_car0_ft_P.ManeuverTypeLaneChange) ||
               (c01_car0_ft_B.msg.type ==
                c01_car0_ft_P.ManeuverTypeBreakupLaneChange)) {
      if (c01_car0_ft_B.vacc >= 0.0F) {
        c01_car0_ft_B.cmd = c01_car0_ft_P.CarInputsCmdForward;
      } else {
        c01_car0_ft_B.cmd = c01_car0_ft_P.CarInputsCmdReverse;
      }
    }

    // End of MATLAB Function: '<S9>/Drive Comand'
    // End of Outputs for SubSystem: '<S72>/mbrt_checkpoint'

    // Outputs for Atomic SubSystem: '<S9>/Speed Control'
    // Outputs for Atomic SubSystem: '<S60>/mbrt_checkpoint'
    // Sum: '<S32>/e' incorporates:
    //   Constant: '<S1>/carid'
    //   Selector: '<S9>/Selector'
    //   SignalConversion generated from: '<S64>/signalIn'

    c01_car0_ft_B.uvp1 = c01_car0_ft_B.m -
      c01_car0_ft_B.In1_f.list[c01_car0_ft_P.carid_Value].v;

    // End of Outputs for SubSystem: '<S60>/mbrt_checkpoint'

    // Outputs for Enabled SubSystem: '<S34>/I' incorporates:
    //   EnablePort: '<S35>/Enable'

    if (!c01_car0_ft_DW.LoopBreak_DSTATE) {
      // Sum: '<S35>/ui' incorporates:
      //   Gain: '<S35>/dt Ti'
      //   UnitDelay: '<S35>/uiold'

      c01_car0_ft_B.ui = c01_car0_ft_P.dtTi_Gain * c01_car0_ft_B.uvp1 +
        c01_car0_ft_DW.uiold_DSTATE_g;

      // Update for UnitDelay: '<S35>/uiold'
      c01_car0_ft_DW.uiold_DSTATE_g = c01_car0_ft_B.ui;
    }

    // End of Outputs for SubSystem: '<S34>/I'

    // Gain: '<S32>/kp' incorporates:
    //   Gain: '<S33>/Td Ta'
    //   Logic: '<S34>/no windup'
    //   Sum: '<S32>/usum'
    //   Sum: '<S33>/Add'
    //   UnitDelay: '<S19>/Loop Break'
    //   UnitDelay: '<S33>/uiold'

    c01_car0_ft_B.b_dx = ((c01_car0_ft_B.uvp1 - c01_car0_ft_DW.uiold_DSTATE) *
                          c01_car0_ft_P.TdTa_Gain + (c01_car0_ft_B.uvp1 +
      c01_car0_ft_B.ui)) * c01_car0_ft_P.kp_Gain;

    // Saturate: '<S19>/Saturation'
    if (c01_car0_ft_B.b_dx > c01_car0_ft_P.P_p_un_max) {
      c01_car0_ft_B.m = c01_car0_ft_P.P_p_un_max;
    } else if (c01_car0_ft_B.b_dx < c01_car0_ft_P.P_p_un_min) {
      c01_car0_ft_B.m = c01_car0_ft_P.P_p_un_min;
    } else {
      c01_car0_ft_B.m = c01_car0_ft_B.b_dx;
    }

    // End of Saturate: '<S19>/Saturation'

    // RelationalOperator: '<S19>/Relational Operator' incorporates:
    //   UnitDelay: '<S19>/Loop Break'

    c01_car0_ft_DW.LoopBreak_DSTATE = (c01_car0_ft_B.m != c01_car0_ft_B.b_dx);

    // Update for UnitDelay: '<S33>/uiold'
    c01_car0_ft_DW.uiold_DSTATE = c01_car0_ft_B.uvp1;

    // End of Outputs for SubSystem: '<S9>/Speed Control'

    // Update for Delay: '<S9>/Delay'
    c01_car0_ft_DW.Delay_DSTATE = c01_car0_ft_B.w[0];

    // End of Outputs for SubSystem: '<S2>/Motion Control'

    // MATLAB Function: '<S2>/MATLAB Function' incorporates:
    //   BusCreator: '<S6>/Bus Creator'

    if (c01_car0_ft_B.In1_l.type == 0) {
      // Outputs for Enabled SubSystem: '<S2>/carinputs msg' incorporates:
      //   EnablePort: '<S10>/Enable'

      // MATLAB Function: '<S38>/Extract seqctr mutex'
      c01_car0_ft_Extractseqctrmutex(c01_car0_ft_B.BusAssignment.cpseq[2].seqctr,
        c01_car0_ft_B.y_m);

      // Outputs for Atomic SubSystem: '<S38>/mbrt_checkpoint'
      // S-Function (mbrt_gettime_ext): '<S56>/mbrt_gettime_ext' incorporates:
      //   Constant: '<S56>/Constant'

      // S-Function Block: <S56>/mbrt_gettime_ext
      {
        const uint64_T seqctr = c01_car0_ft_B.BusAssignment.cpseq[2].seqctr;
        const uint64_T cpId = c01_car0_ft_P.P_C0.c01.cp3;
        const uint32_T uint32ArrayElem0 = c01_car0_ft_B.y_m[0];
        const uint32_T uint32ArrayElem1 = c01_car0_ft_B.y_m[1];
        const uint32_T uint32ArrayElem2 = c01_car0_ft_B.y_m[2];
        const uint32_T uint32ArrayElem3 = c01_car0_ft_B.y_m[3];
        const uint32_T uint32ArrayElem4 = c01_car0_ft_B.y_m[4];
        const uint32_T uint32ArrayElem5 = c01_car0_ft_B.y_m[5];
        const uint32_T uint32ArrayElem6 = c01_car0_ft_B.y_m[6];
        const uint32_T uint32ArrayElem7 = c01_car0_ft_B.y_m[7];
        uint32_T uint32Array[UINT32_ARRAY_LEN] = { uint32ArrayElem0,
          uint32ArrayElem1, uint32ArrayElem2, uint32ArrayElem3, uint32ArrayElem4,
          uint32ArrayElem5, uint32ArrayElem6, uint32ArrayElem7 };

        struct timespec ts;
        clock_gettime(CLOCK_MONOTONIC, &ts);
        c01_car0_ft_B.mbrt_gettime_ext_li[0] = (int32_T)ts.tv_sec;
        c01_car0_ft_B.mbrt_gettime_ext_li[1] = (int32_T)ts.tv_nsec;
        tracepoint(mbsafe, cp, seqctr, cpId, uint32Array);
      }

      // End of Outputs for SubSystem: '<S38>/mbrt_checkpoint'

      // BusAssignment: '<S43>/Bus Assignment' incorporates:
      //   BusAssignment: '<S37>/Bus Assignment'
      //   BusAssignment: '<S73>/Bus Assignment'
      //   BusCreator: '<S9>/Bus Creator'
      //   Concatenate: '<S37>/Vector Concatenate'
      //   Constant: '<S49>/Constant'
      //   DataTypeConversion: '<S43>/Data Type Conversion4'

      c01_car0_ft_B.BusAssignment_g = c01_car0_ft_P.Constant_Value_d;

      // Outputs for Atomic SubSystem: '<S2>/Motion Control'
      c01_car0_ft_B.BusAssignment_g.seqctr = c01_car0_ft_B.BusAssignment.cpseq[0]
        .seqctr;
      c01_car0_ft_B.BusAssignment_g.time.sec =
        c01_car0_ft_B.BusAssignment.cpseq[0].time.sec;
      c01_car0_ft_B.BusAssignment_g.time.nanosec = static_cast<uint32_T>
        (c01_car0_ft_B.BusAssignment.cpseq[0].time.nsec);

      // End of Outputs for SubSystem: '<S2>/Motion Control'

      // BusAssignment: '<S44>/Bus Assignment' incorporates:
      //   BusAssignment: '<S37>/Bus Assignment'
      //   BusAssignment: '<S73>/Bus Assignment'
      //   BusCreator: '<S9>/Bus Creator'
      //   Concatenate: '<S37>/Vector Concatenate'
      //   Constant: '<S50>/Constant'
      //   DataTypeConversion: '<S44>/Data Type Conversion4'

      c01_car0_ft_B.BusAssignment_e = c01_car0_ft_P.Constant_Value_k;

      // Outputs for Atomic SubSystem: '<S2>/Motion Control'
      c01_car0_ft_B.BusAssignment_e.seqctr = c01_car0_ft_B.BusAssignment.cpseq[1]
        .seqctr;
      c01_car0_ft_B.BusAssignment_e.time.sec =
        c01_car0_ft_B.BusAssignment.cpseq[1].time.sec;
      c01_car0_ft_B.BusAssignment_e.time.nanosec = static_cast<uint32_T>
        (c01_car0_ft_B.BusAssignment.cpseq[1].time.nsec);

      // End of Outputs for SubSystem: '<S2>/Motion Control'

      // BusAssignment: '<S45>/Bus Assignment' incorporates:
      //   BusAssignment: '<S37>/Bus Assignment'
      //   BusAssignment: '<S73>/Bus Assignment'
      //   BusCreator: '<S9>/Bus Creator'
      //   Concatenate: '<S37>/Vector Concatenate'
      //   Constant: '<S51>/Constant'
      //   DataTypeConversion: '<S45>/Data Type Conversion4'

      c01_car0_ft_B.BusAssignment_n = c01_car0_ft_P.Constant_Value_n;

      // Outputs for Atomic SubSystem: '<S2>/Motion Control'
      c01_car0_ft_B.BusAssignment_n.seqctr = c01_car0_ft_B.BusAssignment.cpseq[2]
        .seqctr;
      c01_car0_ft_B.BusAssignment_n.time.sec =
        c01_car0_ft_B.BusAssignment.cpseq[2].time.sec;
      c01_car0_ft_B.BusAssignment_n.time.nanosec = static_cast<uint32_T>
        (c01_car0_ft_B.BusAssignment.cpseq[2].time.nsec);

      // End of Outputs for SubSystem: '<S2>/Motion Control'

      // BusAssignment: '<S46>/Bus Assignment' incorporates:
      //   Bias: '<S61>/Bias'
      //   BusCreator: '<S64>/Bus Creator1'
      //   Constant: '<S52>/Constant'
      //   DataTypeConversion: '<S46>/Data Type Conversion4'
      //
      c01_car0_ft_B.BusAssignment_l = c01_car0_ft_P.Constant_Value_b2;

      // Outputs for Atomic SubSystem: '<S60>/mbrt_checkpoint'
      c01_car0_ft_B.BusAssignment_l.seqctr = c01_car0_ft_B.Bias;
      c01_car0_ft_B.BusAssignment_l.time.sec = c01_car0_ft_B.mbrt_gettime_ext_l
        [0];
      c01_car0_ft_B.BusAssignment_l.time.nanosec = static_cast<uint32_T>
        (c01_car0_ft_B.mbrt_gettime_ext_l[1]);

      // End of Outputs for SubSystem: '<S60>/mbrt_checkpoint'

      // BusAssignment: '<S47>/Bus Assignment' incorporates:
      //   BusAssignment: '<S45>/Bus Assignment'
      //   BusAssignment: '<S73>/Bus Assignment'
      //   BusCreator generated from: '<S56>/Bus Creator1'
      //   BusCreator: '<S9>/Bus Creator'
      //   Concatenate: '<S37>/Vector Concatenate'
      //   Constant: '<S53>/Constant'
      //   DataTypeConversion: '<S47>/Data Type Conversion4'

      c01_car0_ft_B.BusAssignment_gx = c01_car0_ft_P.Constant_Value_i;

      // Outputs for Atomic SubSystem: '<S2>/Motion Control'
      c01_car0_ft_B.BusAssignment_gx.seqctr = c01_car0_ft_B.BusAssignment.cpseq
        [2].seqctr;

      // End of Outputs for SubSystem: '<S2>/Motion Control'

      // Outputs for Atomic SubSystem: '<S38>/mbrt_checkpoint'
      c01_car0_ft_B.BusAssignment_gx.time.sec =
        c01_car0_ft_B.mbrt_gettime_ext_li[0];
      c01_car0_ft_B.BusAssignment_gx.time.nanosec = static_cast<uint32_T>
        (c01_car0_ft_B.mbrt_gettime_ext_li[1]);

      // End of Outputs for SubSystem: '<S38>/mbrt_checkpoint'

      // BusAssignment: '<S48>/Bus Assignment' incorporates:
      //   BusAssignment: '<S45>/Bus Assignment'
      //   BusAssignment: '<S73>/Bus Assignment'
      //   BusCreator generated from: '<S56>/Bus Creator1'
      //   BusCreator: '<S9>/Bus Creator'
      //   Concatenate: '<S37>/Vector Concatenate'
      //   Constant: '<S54>/Constant'
      //   DataTypeConversion: '<S48>/Data Type Conversion4'

      c01_car0_ft_B.BusAssignment_k = c01_car0_ft_P.Constant_Value_j;

      // Outputs for Atomic SubSystem: '<S2>/Motion Control'
      c01_car0_ft_B.BusAssignment_k.seqctr = c01_car0_ft_B.BusAssignment.cpseq[2]
        .seqctr;

      // End of Outputs for SubSystem: '<S2>/Motion Control'

      // Outputs for Atomic SubSystem: '<S38>/mbrt_checkpoint'
      c01_car0_ft_B.BusAssignment_k.time.sec =
        c01_car0_ft_B.mbrt_gettime_ext_li[0];
      c01_car0_ft_B.BusAssignment_k.time.nanosec = static_cast<uint32_T>
        (c01_car0_ft_B.mbrt_gettime_ext_li[1]);

      // End of Outputs for SubSystem: '<S38>/mbrt_checkpoint'

      // BusAssignment: '<S41>/Bus Assignment2' incorporates:
      //   BusAssignment: '<S43>/Bus Assignment'
      //   BusAssignment: '<S44>/Bus Assignment'
      //   BusAssignment: '<S45>/Bus Assignment'
      //   BusAssignment: '<S46>/Bus Assignment'
      //   BusAssignment: '<S47>/Bus Assignment'
      //   BusAssignment: '<S48>/Bus Assignment'
      //   Concatenate: '<S41>/Vector Concatenate'
      //   Constant: '<S41>/Constant'
      //   Constant: '<S41>/Constant1'
      //   Constant: '<S42>/Constant'

      c01_car0_ft_B.BusAssignment2 = c01_car0_ft_P.Constant_Value_o;
      c01_car0_ft_B.BusAssignment2.cpseq[0] = c01_car0_ft_B.BusAssignment_g;
      c01_car0_ft_B.BusAssignment2.cpseq[1] = c01_car0_ft_B.BusAssignment_e;
      c01_car0_ft_B.BusAssignment2.cpseq[2] = c01_car0_ft_B.BusAssignment_n;
      c01_car0_ft_B.BusAssignment2.cpseq[3] = c01_car0_ft_B.BusAssignment_l;
      c01_car0_ft_B.BusAssignment2.cpseq[4] = c01_car0_ft_B.BusAssignment_gx;
      c01_car0_ft_B.BusAssignment2.cpseq[5] = c01_car0_ft_B.BusAssignment_k;
      c01_car0_ft_B.BusAssignment2.cpseq_SL_Info.CurrentLength =
        c01_car0_ft_ConstB.Width;
      c01_car0_ft_B.BusAssignment2.cur_cpid = c01_car0_ft_P.Constant1_Value_i;
      c01_car0_ft_B.BusAssignment2.health = c01_car0_ft_P.Constant_Value_ic;

      // BusAssignment: '<S36>/Bus Assignment' incorporates:
      //   BusCreator: '<S9>/Bus Creator'
      //   Constant: '<S36>/Constant'
      //   Constant: '<S39>/Constant'

      c01_car0_ft_B.BusAssignment_c = c01_car0_ft_P.Constant_Value_m;
      c01_car0_ft_B.BusAssignment_c.carid = c01_car0_ft_P.Constant_Value_oq;

      // Outputs for Atomic SubSystem: '<S2>/Motion Control'
      c01_car0_ft_B.BusAssignment_c.cmd = c01_car0_ft_B.cmd;
      c01_car0_ft_B.BusAssignment_c.pedals = c01_car0_ft_B.m;

      // End of Outputs for SubSystem: '<S2>/carinputs msg'

      // Outputs for Atomic SubSystem: '<S9>/Lateral Control'
      // Saturate: '<S16>/Saturation'
      if (c01_car0_ft_B.dist > c01_car0_ft_P.P_p_delta_max) {
        c01_car0_ft_B.dist = c01_car0_ft_P.P_p_delta_max;
      } else if (c01_car0_ft_B.dist < c01_car0_ft_P.P_p_delta_min) {
        c01_car0_ft_B.dist = c01_car0_ft_P.P_p_delta_min;
      }

      // Outputs for Enabled SubSystem: '<S2>/carinputs msg' incorporates:
      //   EnablePort: '<S10>/Enable'

      // BusAssignment: '<S36>/Bus Assignment' incorporates:
      //   BusAssignment: '<S41>/Bus Assignment2'
      //   Gain: '<S16>/deltamax'
      //   Saturate: '<S16>/Saturation'

      c01_car0_ft_B.BusAssignment_c.steering = c01_car0_ft_P.deltamax_Gain *
        c01_car0_ft_B.dist;

      // End of Outputs for SubSystem: '<S9>/Lateral Control'
      // End of Outputs for SubSystem: '<S2>/Motion Control'
      c01_car0_ft_B.BusAssignment_c.cpseq = c01_car0_ft_B.BusAssignment2;

      // MATLABSystem: '<S40>/SinkBlock' incorporates:
      //   BusAssignment: '<S36>/Bus Assignment'

      Pub_c01_car0_ft_1005.publish(&c01_car0_ft_B.BusAssignment_c);

      // End of Outputs for SubSystem: '<S2>/carinputs msg'
    } else {
      c01_car0_ft_DW.P_iter_out = 0.0;
    }

    // End of MATLAB Function: '<S2>/MATLAB Function'
    // End of Outputs for SubSystem: '<S1>/Motion Control and carinputs msg'
  }

  if (guard1) {
    // Outputs for Enabled SubSystem: '<S1>/Motion Control and carinputs msg' incorporates:
    //   EnablePort: '<S2>/Enable'

    if (c01_car0_ft_DW.MotionControlandcarinputsmsg_MO) {
      // Disable for Atomic SubSystem: '<S2>/Motion Control'
      // Disable for Enabled SubSystem: '<S9>/Position Control '
      if (c01_car0_ft_DW.PositionControl_MODE) {
        // Disable for Atomic SubSystem: '<S17>/Feed-Forward Control'
        // Disable for Enabled SubSystem: '<S27>/Gvp1'
        if (c01_car0_ft_DW.Gvp1_MODE) {
          // Disable for Gain: '<S28>/Gain1' incorporates:
          //   Outport: '<S28>/uvp'

          c01_car0_ft_B.Gain1 = c01_car0_ft_P.uvp_Y0;
          c01_car0_ft_DW.Gvp1_MODE = false;
        }

        // End of Disable for SubSystem: '<S27>/Gvp1'
        // End of Disable for SubSystem: '<S17>/Feed-Forward Control'
        c01_car0_ft_DW.PositionControl_MODE = false;
      }

      // End of Disable for SubSystem: '<S9>/Position Control '
      // End of Disable for SubSystem: '<S2>/Motion Control'
      c01_car0_ft_DW.MotionControlandcarinputsmsg_MO = false;
    }

    // End of Outputs for SubSystem: '<S1>/Motion Control and carinputs msg'
  }

  // End of Chart: '<S5>/Chart'

  // Outport: '<Root>/default' incorporates:
  //   Constant: '<Root>/Constant'

  c01_car0_ft_Y.default_c = c01_car0_ft_P.Constant_Value_br;
}

// Model initialize function
void c01_car0_ft::initialize()
{
  // Registration code

  // initialize non-finites
  rt_InitInfAndNaN(sizeof(real_T));

  // non-finite (run-time) assignments
  c01_car0_ft_P.Positivecase_UpperSat = rtInfF;
  c01_car0_ft_P.Negativecase_LowerSat = rtMinusInfF;

  // InitializeConditions for UnitDelay: '<S61>/Unit Delay'
  c01_car0_ft_B.Bias = c01_car0_ft_P.UnitDelay_InitialCondition;

  // SystemInitialize for Enabled SubSystem: '<S70>/Enabled Subsystem'
  // SystemInitialize for SignalConversion generated from: '<S74>/In1' incorporates:
  //   Outport: '<S74>/Out1'

  c01_car0_ft_B.In1 = c01_car0_ft_P.Out1_Y0;

  // End of SystemInitialize for SubSystem: '<S70>/Enabled Subsystem'

  // SystemInitialize for Enabled SubSystem: '<S59>/Enabled Subsystem'
  // SystemInitialize for SignalConversion generated from: '<S62>/In1' incorporates:
  //   Outport: '<S62>/Out1'

  c01_car0_ft_B.In1_f = c01_car0_ft_P.Out1_Y0_l;

  // End of SystemInitialize for SubSystem: '<S59>/Enabled Subsystem'

  // SystemInitialize for Enabled SubSystem: '<S66>/Enabled Subsystem'
  // SystemInitialize for SignalConversion generated from: '<S67>/In1' incorporates:
  //   Outport: '<S67>/Out1'

  c01_car0_ft_B.In1_l = c01_car0_ft_P.Out1_Y0_h;

  // End of SystemInitialize for SubSystem: '<S66>/Enabled Subsystem'

  // SystemInitialize for Enabled SubSystem: '<S1>/Motion Control and carinputs msg' 
  // SystemInitialize for Atomic SubSystem: '<S2>/Motion Control'
  // InitializeConditions for Delay: '<S9>/Delay'
  c01_car0_ft_DW.Delay_DSTATE = c01_car0_ft_P.Delay_InitialCondition;

  // Chart: '<S22>/FSM ACC'
  c01_car0_ft_DW.is_c19_mad_lib = c01_car0_ft_IN_CruiseControl;

  // SystemInitialize for Enabled SubSystem: '<S9>/Position Control '
  // SystemInitialize for Atomic SubSystem: '<S17>/Feed-Forward Control'
  // InitializeConditions for DiscreteIntegrator: '<S30>/int1'
  c01_car0_ft_DW.int1_DSTATE = c01_car0_ft_P.int1_IC;

  // SystemInitialize for Enabled SubSystem: '<S27>/Gvp1'
  // InitializeConditions for UnitDelay: '<S28>/Unit Delay1'
  c01_car0_ft_DW.UnitDelay1_DSTATE = c01_car0_ft_P.UnitDelay1_InitialCondition;

  // InitializeConditions for UnitDelay: '<S28>/Unit Delay2'
  c01_car0_ft_DW.UnitDelay2_DSTATE = c01_car0_ft_P.UnitDelay2_InitialCondition;

  // InitializeConditions for UnitDelay: '<S28>/Unit Delay'
  c01_car0_ft_DW.UnitDelay_DSTATE_p = c01_car0_ft_P.UnitDelay_InitialCondition_c;

  // SystemInitialize for Gain: '<S28>/Gain1' incorporates:
  //   Outport: '<S28>/uvp'

  c01_car0_ft_B.Gain1 = c01_car0_ft_P.uvp_Y0;

  // End of SystemInitialize for SubSystem: '<S27>/Gvp1'
  // End of SystemInitialize for SubSystem: '<S17>/Feed-Forward Control'

  // SystemInitialize for Sum: '<S17>/Manipulation Signal' incorporates:
  //   Outport: '<S17>/u'
  //   Saturate: '<S17>/Saturation'

  c01_car0_ft_B.Saturation = c01_car0_ft_P.u_Y0;

  // End of SystemInitialize for SubSystem: '<S9>/Position Control '

  // SystemInitialize for Atomic SubSystem: '<S9>/Lateral Control'
  // InitializeConditions for DiscreteIntegrator: '<S16>/Discrete-Time Integrator' 
  c01_car0_ft_DW.DiscreteTimeIntegrator_DSTATE =
    c01_car0_ft_P.DiscreteTimeIntegrator_IC;

  // End of SystemInitialize for SubSystem: '<S9>/Lateral Control'

  // SystemInitialize for Atomic SubSystem: '<S9>/Speed Control'
  // InitializeConditions for UnitDelay: '<S33>/uiold'
  c01_car0_ft_DW.uiold_DSTATE = c01_car0_ft_P.uiold_InitialCondition_j;

  // InitializeConditions for UnitDelay: '<S19>/Loop Break'
  c01_car0_ft_DW.LoopBreak_DSTATE = c01_car0_ft_P.LoopBreak_InitialCondition;

  // SystemInitialize for Enabled SubSystem: '<S34>/I'
  // InitializeConditions for UnitDelay: '<S35>/uiold'
  c01_car0_ft_DW.uiold_DSTATE_g = c01_car0_ft_P.uiold_InitialCondition;

  // SystemInitialize for Sum: '<S35>/ui' incorporates:
  //   Outport: '<S35>/u'

  c01_car0_ft_B.ui = c01_car0_ft_P.u_Y0_d;

  // End of SystemInitialize for SubSystem: '<S34>/I'
  // End of SystemInitialize for SubSystem: '<S9>/Speed Control'
  // End of SystemInitialize for SubSystem: '<S2>/Motion Control'

  // SystemInitialize for Enabled SubSystem: '<S2>/carinputs msg'
  // Start for MATLABSystem: '<S40>/SinkBlock'
  c01_car0_ft_DW.obj.isInitialized = 0;
  c01_car0_ft_DW.obj.matlabCodegenIsDeleted = false;
  c01_car0_ft_SystemCore_setup(&c01_car0_ft_DW.obj);

  // End of SystemInitialize for SubSystem: '<S2>/carinputs msg'
  // End of SystemInitialize for SubSystem: '<S1>/Motion Control and carinputs msg' 

  // Start for MATLABSystem: '<S70>/SourceBlock'
  c01_car0_ft_DW.obj_m.isInitialized = 0;
  c01_car0_ft_DW.obj_m.matlabCodegenIsDeleted = false;
  c01_car0_f_SystemCore_setup_acu(&c01_car0_ft_DW.obj_m);

  // Start for MATLABSystem: '<S59>/SourceBlock'
  c01_car0_ft_DW.obj_n.isInitialized = 0;
  c01_car0_ft_DW.obj_n.matlabCodegenIsDeleted = false;
  c01_car0_ft_SystemCore_setup_a(&c01_car0_ft_DW.obj_n);

  // Start for MATLABSystem: '<S66>/SourceBlock'
  c01_car0_ft_DW.obj_e.isInitialized = 0;
  c01_car0_ft_DW.obj_e.matlabCodegenIsDeleted = false;
  c01_car0_ft_SystemCore_setup_ac(&c01_car0_ft_DW.obj_e);
}

// Model terminate function
void c01_car0_ft::terminate()
{
  // Terminate for MATLABSystem: '<S70>/SourceBlock'
  if (!c01_car0_ft_DW.obj_m.matlabCodegenIsDeleted) {
    c01_car0_ft_DW.obj_m.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S70>/SourceBlock'

  // Terminate for MATLABSystem: '<S59>/SourceBlock'
  if (!c01_car0_ft_DW.obj_n.matlabCodegenIsDeleted) {
    c01_car0_ft_DW.obj_n.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S59>/SourceBlock'

  // Terminate for MATLABSystem: '<S66>/SourceBlock'
  if (!c01_car0_ft_DW.obj_e.matlabCodegenIsDeleted) {
    c01_car0_ft_DW.obj_e.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S66>/SourceBlock'

  // Terminate for Enabled SubSystem: '<S1>/Motion Control and carinputs msg'
  // Terminate for Enabled SubSystem: '<S2>/carinputs msg'
  // Terminate for MATLABSystem: '<S40>/SinkBlock'
  if (!c01_car0_ft_DW.obj.matlabCodegenIsDeleted) {
    c01_car0_ft_DW.obj.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S40>/SinkBlock'
  // End of Terminate for SubSystem: '<S2>/carinputs msg'
  // End of Terminate for SubSystem: '<S1>/Motion Control and carinputs msg'
}

// Constructor
c01_car0_ft::c01_car0_ft() :
  c01_car0_ft_Y(),
  c01_car0_ft_B(),
  c01_car0_ft_DW(),
  c01_car0_ft_M()
{
  // Currently there is no constructor body generated.
}

// Destructor
// Currently there is no destructor body generated.
c01_car0_ft::~c01_car0_ft() = default;

// Real-Time Model get method
RT_MODEL_c01_car0_ft_T * c01_car0_ft::getRTM()
{
  return (&c01_car0_ft_M);
}

//
// File trailer for generated code.
//
// [EOF]
//
