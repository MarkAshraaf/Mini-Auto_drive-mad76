//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: l01.cpp
//
// Code generated for Simulink model 'l01'.
//
// Model version                  : 5.16
// Simulink Coder version         : 23.2 (R2023b) 01-Aug-2023
// C/C++ source code generated on : Sun Feb 11 11:00:15 2024
//
// Target selection: ert.tlc
// Embedded hardware selection: Intel->x86-64 (Linux 64)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#include "l01.h"
#include "rtwtypes.h"
#include "l01_types.h"
#include <cmath>
#include "l01_private.h"
#include <cstring>
#include "rmw/qos_profiles.h"
#include <stddef.h>

extern "C"
{

#include "rt_nonfinite.h"

}

#include "rt_defines.h"

// Named constants for Chart: '<S6>/CheckFirstROS2MsgRecv'
const uint8_T l01_IN_MessageNotReceived{ 1U };

const uint8_T l01_IN_MessageReceived{ 2U };

real32_T rt_atan2f_snf(real32_T u0, real32_T u1)
{
  real32_T y;
  if (std::isnan(u0) || std::isnan(u1)) {
    y = (rtNaNF);
  } else if (std::isinf(u0) && std::isinf(u1)) {
    int32_T tmp;
    int32_T tmp_0;
    if (u0 > 0.0F) {
      tmp = 1;
    } else {
      tmp = -1;
    }

    if (u1 > 0.0F) {
      tmp_0 = 1;
    } else {
      tmp_0 = -1;
    }

    y = std::atan2(static_cast<real32_T>(tmp), static_cast<real32_T>(tmp_0));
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

//
// Output and update for atomic system:
//    '<S2>/outputs'
//    '<S3>/outputs'
//
void l01::l01_outputs(real32_T rtu_v, real32_T rtu_v_b, const real32_T rtu_z[2],
                      real32_T rtu_z_a, real32_T rty_yext[5])
{
  real32_T b_vabs;
  real32_T beta;
  real32_T q;
  real32_T x;
  boolean_T rEQ0;

  // SignalConversion generated from: '<S8>/ SFunction '
  b_vabs = std::sqrt(rtu_v * rtu_v + rtu_v_b * rtu_v_b);
  x = rt_atan2f_snf(rtu_v_b, rtu_v) - rtu_z_a;
  if (std::isnan(x)) {
    beta = (rtNaNF);
  } else if (std::isinf(x)) {
    beta = (rtNaNF);
  } else if (x == 0.0F) {
    beta = 0.0F;
  } else {
    beta = std::fmod(x, 6.28318548F);
    rEQ0 = (beta == 0.0F);
    if (!rEQ0) {
      q = std::abs(x / 6.28318548F);
      rEQ0 = !(std::abs(q - std::floor(q + 0.5F)) > 1.1920929E-7F * q);
    }

    if (rEQ0) {
      beta = 0.0F;
    } else if (x < 0.0F) {
      beta += 6.28318548F;
    }
  }

  if (beta > 3.1415926535897931) {
    beta -= 6.28318548F;
  }

  if (std::abs(beta) > 1.5707963267948966) {
    b_vabs = -b_vabs;
  }

  // SignalConversion generated from: '<S8>/ SFunction '
  rty_yext[0] = rtu_z[0];
  rty_yext[1] = rtu_z[1];
  rty_yext[2] = rtu_z_a;
  rty_yext[3] = beta;
  rty_yext[4] = b_vabs;
}

void l01::l01_SystemCore_setup_n(ros_slros2_internal_block_Sub_T *obj)
{
  static const char_T b_zeroDelimTopic_0[23]{ "/mad/vision/caroutputs" };

  rmw_qos_profile_t qos_profile;
  char_T b_zeroDelimTopic[23];

  // Start for MATLABSystem: '<S21>/SourceBlock'
  obj->isInitialized = 1;
  qos_profile = rmw_qos_profile_default;

  // Start for MATLABSystem: '<S21>/SourceBlock'
  SET_QOS_VALUES(qos_profile, RMW_QOS_POLICY_HISTORY_KEEP_LAST, (size_t)1.0,
                 RMW_QOS_POLICY_DURABILITY_VOLATILE,
                 RMW_QOS_POLICY_RELIABILITY_RELIABLE);
  for (int32_T i{0}; i < 23; i++) {
    // Start for MATLABSystem: '<S21>/SourceBlock'
    b_zeroDelimTopic[i] = b_zeroDelimTopic_0[i];
  }

  Sub_l01_29.createSubscriber(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

void l01::l01_SystemCore_setup(ros_slros2_internal_block_Pub_T *obj)
{
  static const char_T b_zeroDelimTopic_0[26]{ "/mad/locate/caroutputsext" };

  rmw_qos_profile_t qos_profile;
  char_T b_zeroDelimTopic[26];

  // Start for MATLABSystem: '<S13>/SinkBlock'
  obj->isInitialized = 1;
  qos_profile = rmw_qos_profile_default;

  // Start for MATLABSystem: '<S13>/SinkBlock'
  SET_QOS_VALUES(qos_profile, RMW_QOS_POLICY_HISTORY_KEEP_LAST, (size_t)1.0,
                 RMW_QOS_POLICY_DURABILITY_VOLATILE,
                 RMW_QOS_POLICY_RELIABILITY_RELIABLE);
  for (int32_T i{0}; i < 26; i++) {
    // Start for MATLABSystem: '<S13>/SinkBlock'
    b_zeroDelimTopic[i] = b_zeroDelimTopic_0[i];
  }

  Pub_l01_18.createPublisher(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

// Model step function
void l01::step()
{
  real_T rtb_DataTypeConversion;
  int32_T i;
  real32_T IndexVector;
  real32_T SavitzkyGolay1_tmp_l;
  real32_T SavitzkyGolay_tmp_g;
  real32_T numAccum;
  real32_T numAccum_0;
  boolean_T b_varargout_1;
  boolean_T guard1;

  // Bias: '<S17>/Bias' incorporates:
  //   UnitDelay: '<S17>/Unit Delay'

  l01_B.Bias = l01_DW.UnitDelay_DSTATE + l01_P.Bias_Bias_e;

  // MATLAB Function: '<S19>/MATLAB Function' incorporates:
  //   Constant: '<S19>/default'

  l01_B.uint32Array[0] = l01_P.default_Value;
  l01_B.uint32Array[1] = l01_P.default_Value;
  l01_B.uint32Array[2] = l01_P.default_Value;
  l01_B.uint32Array[3] = l01_P.default_Value;
  l01_B.uint32Array[4] = l01_P.default_Value;
  l01_B.uint32Array[5] = l01_P.default_Value;
  l01_B.uint32Array[6] = l01_P.default_Value;
  l01_B.uint32Array[7] = l01_P.default_Value;

  // S-Function (mbrt_gettime_ext): '<S17>/mbrt_gettime_ext' incorporates:
  //   Constant: '<S17>/Constant'

  // S-Function Block: <S17>/mbrt_gettime_ext
  {
    uint64_T seqctr = l01_B.Bias;
    uint64_T cpId = l01_P.Constant_Value_a;
    uint32_T uint32ArrayElem0 = l01_B.uint32Array[0];
    uint32_T uint32ArrayElem1 = l01_B.uint32Array[1];
    uint32_T uint32ArrayElem2 = l01_B.uint32Array[2];
    uint32_T uint32ArrayElem3 = l01_B.uint32Array[3];
    uint32_T uint32ArrayElem4 = l01_B.uint32Array[4];
    uint32_T uint32ArrayElem5 = l01_B.uint32Array[5];
    uint32_T uint32ArrayElem6 = l01_B.uint32Array[6];
    uint32_T uint32ArrayElem7 = l01_B.uint32Array[7];
    uint32_T uint32Array [UINT32_ARRAY_LEN] = { uint32ArrayElem0,
      uint32ArrayElem1, uint32ArrayElem2, uint32ArrayElem3, uint32ArrayElem4,
      uint32ArrayElem5, uint32ArrayElem6, uint32ArrayElem7 };

    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    l01_B.mbrt_gettime_ext[0] = (int32_T)ts.tv_sec;
    l01_B.mbrt_gettime_ext[1] = (int32_T)ts.tv_nsec;
    tracepoint(mbsafe, cp, seqctr, cpId, uint32Array);
  }

  // BusAssignment: '<S17>/Bus Assignment' incorporates:
  //   Bias: '<S17>/Bias'
  //   Constant: '<S18>/Constant'
  //   DataTypeConversion: '<S17>/Data Type Conversion3'
  //   DataTypeConversion: '<S17>/Data Type Conversion5'

  l01_B.BusAssignment_i = l01_P.Constant_Value_l;
  l01_B.BusAssignment_i.seqctr = static_cast<real_T>(l01_B.Bias);
  l01_B.BusAssignment_i.time.sec = l01_B.mbrt_gettime_ext[0];
  l01_B.BusAssignment_i.time.nanosec = static_cast<uint32_T>
    (l01_B.mbrt_gettime_ext[1]);

  // Assignment: '<S17>/Assignment' incorporates:
  //   Constant: '<S15>/Constant'
  //   Constant: '<S17>/Constant1'

  l01_B.Assignment[0] = l01_P.Constant_Value_o;
  l01_B.Assignment[1] = l01_P.Constant_Value_o;
  l01_B.Assignment[2] = l01_P.Constant_Value_o;
  l01_B.Assignment[3] = l01_P.Constant_Value_o;
  l01_B.Assignment[4] = l01_P.Constant_Value_o;
  l01_B.Assignment[5] = l01_P.Constant_Value_o;
  l01_B.Assignment[6] = l01_P.Constant_Value_o;
  l01_B.Assignment[7] = l01_P.Constant_Value_o;
  l01_B.Assignment[8] = l01_P.Constant_Value_o;
  l01_B.Assignment[9] = l01_P.Constant_Value_o;
  l01_B.Assignment[10] = l01_P.Constant_Value_o;
  l01_B.Assignment[11] = l01_P.Constant_Value_o;
  l01_B.Assignment[12] = l01_P.Constant_Value_o;
  l01_B.Assignment[13] = l01_P.Constant_Value_o;
  l01_B.Assignment[14] = l01_P.Constant_Value_o;
  l01_B.Assignment[15] = l01_P.Constant_Value_o;
  l01_B.Assignment[16] = l01_P.Constant_Value_o;
  l01_B.Assignment[17] = l01_P.Constant_Value_o;
  l01_B.Assignment[18] = l01_P.Constant_Value_o;
  l01_B.Assignment[19] = l01_P.Constant_Value_o;
  l01_B.Assignment[20] = l01_P.Constant_Value_o;
  l01_B.Assignment[21] = l01_P.Constant_Value_o;
  l01_B.Assignment[22] = l01_P.Constant_Value_o;
  l01_B.Assignment[static_cast<int32_T>(l01_P.Constant1_Value)] =
    l01_B.BusAssignment_i;

  // MATLABSystem: '<S21>/SourceBlock'
  b_varargout_1 = Sub_l01_29.getLatestMessage(&l01_B.b_varargout_2);

  // Outputs for Enabled SubSystem: '<S21>/Enabled Subsystem' incorporates:
  //   EnablePort: '<S22>/Enable'

  // Start for MATLABSystem: '<S21>/SourceBlock'
  if (b_varargout_1) {
    // SignalConversion generated from: '<S22>/In1'
    l01_B.In1 = l01_B.b_varargout_2;
  }

  // End of Start for MATLABSystem: '<S21>/SourceBlock'
  // End of Outputs for SubSystem: '<S21>/Enabled Subsystem'

  // Chart: '<S6>/CheckFirstROS2MsgRecv'
  guard1 = false;
  if (l01_DW.is_c3_l01 == l01_IN_MessageNotReceived) {
    if ((l01_B.In1.list[0].s[0] != 0.0F) && (l01_B.In1.list[0].s[1] != 0.0F)) {
      b_varargout_1 = true;
    } else {
      b_varargout_1 = ((l01_B.In1.list[1].s[0] != 0.0F) && (l01_B.In1.list[1].s
        [1] != 0.0F));
    }

    if (b_varargout_1) {
      l01_DW.is_c3_l01 = l01_IN_MessageReceived;
      guard1 = true;
    }
  } else {
    // case IN_MessageReceived:
    guard1 = true;
  }

  if (guard1) {
    // Outputs for Enabled SubSystem: '<Root>/Locate Savitzky Golay 0' incorporates:
    //   EnablePort: '<S2>/Enable'

    // MultiPortSwitch: '<S2>/Index Vector' incorporates:
    //   Delay: '<S2>/Delay'

    switch (static_cast<int32_T>(l01_DW.Delay_DSTATE_e)) {
     case 0:
      // MultiPortSwitch: '<S3>/Index Vector' incorporates:
      //   Constant: '<S2>/Constant6'

      for (i = 0; i < 7; i++) {
        l01_B.IndexVector[i] = l01_P.P_vfilter1[i];
      }
      break;

     case 1:
      // MultiPortSwitch: '<S3>/Index Vector' incorporates:
      //   Constant: '<S2>/Constant5'

      for (i = 0; i < 7; i++) {
        l01_B.IndexVector[i] = l01_P.P_vfilter2[i];
      }
      break;

     case 2:
      // MultiPortSwitch: '<S3>/Index Vector' incorporates:
      //   Constant: '<S2>/Constant3'

      for (i = 0; i < 7; i++) {
        l01_B.IndexVector[i] = l01_P.P_vfilter3[i];
      }
      break;

     case 3:
      // MultiPortSwitch: '<S3>/Index Vector' incorporates:
      //   Constant: '<S2>/Constant4'

      for (i = 0; i < 7; i++) {
        l01_B.IndexVector[i] = l01_P.P_vfilter4[i];
      }
      break;

     case 4:
      // MultiPortSwitch: '<S3>/Index Vector' incorporates:
      //   Constant: '<S2>/Constant7'

      for (i = 0; i < 7; i++) {
        l01_B.IndexVector[i] = l01_P.P_vfilter5[i];
      }
      break;

     case 5:
      // MultiPortSwitch: '<S3>/Index Vector' incorporates:
      //   Constant: '<S2>/Constant8'

      for (i = 0; i < 7; i++) {
        l01_B.IndexVector[i] = l01_P.P_vfilter6[i];
      }
      break;

     default:
      // MultiPortSwitch: '<S3>/Index Vector' incorporates:
      //   Constant: '<S2>/Constant2'

      for (i = 0; i < 7; i++) {
        l01_B.IndexVector[i] = l01_P.P_vfilter[i];
      }
      break;
    }

    // End of MultiPortSwitch: '<S2>/Index Vector'

    // DiscreteFilter: '<S2>/Savitzky Golay' incorporates:
    //   MultiPortSwitch: '<S3>/Index Vector'

    SavitzkyGolay_tmp_g = l01_B.In1.list[0].s[0] / l01_P.SavitzkyGolay_DenCoef;
    numAccum = l01_B.IndexVector[0] * SavitzkyGolay_tmp_g;

    // DiscreteFilter: '<S2>/Savitzky Golay1' incorporates:
    //   MultiPortSwitch: '<S3>/Index Vector'

    SavitzkyGolay1_tmp_l = l01_B.In1.list[0].s[1] / l01_P.SavitzkyGolay1_DenCoef;
    numAccum_0 = l01_B.IndexVector[0] * SavitzkyGolay1_tmp_l;
    for (i = 0; i < 6; i++) {
      // DiscreteFilter: '<S2>/Savitzky Golay' incorporates:
      //   MultiPortSwitch: '<S3>/Index Vector'

      IndexVector = l01_B.IndexVector[i + 1];
      numAccum += IndexVector * l01_DW.SavitzkyGolay_states_l[i];

      // DiscreteFilter: '<S2>/Savitzky Golay1' incorporates:
      //   MultiPortSwitch: '<S3>/Index Vector'

      numAccum_0 += IndexVector * l01_DW.SavitzkyGolay1_states_g[i];
    }

    // MATLAB Function: '<S2>/outputs' incorporates:
    //   DiscreteFilter: '<S2>/Savitzky Golay'
    //   DiscreteFilter: '<S2>/Savitzky Golay1'

    l01_outputs(numAccum, numAccum_0, l01_B.In1.list[0].s, l01_B.In1.list[0].psi,
                l01_B.yext);

    // BusCreator: '<S2>/Bus Creator1' incorporates:
    //   Constant: '<S2>/Constant'
    //   Constant: '<S2>/Constant1'

    l01_B.BusCreator1_d.s[0] = l01_B.yext[0];
    l01_B.BusCreator1_d.s[1] = l01_B.yext[1];
    l01_B.BusCreator1_d.psi = l01_B.yext[2];
    l01_B.BusCreator1_d.beta = l01_B.yext[3];
    l01_B.BusCreator1_d.v = l01_B.yext[4];
    l01_B.BusCreator1_d.x = l01_P.Constant1_Value_g5;
    l01_B.BusCreator1_d.time = l01_P.Constant_Value_m;

    // Bias: '<S2>/Bias' incorporates:
    //   Delay: '<S2>/Delay'

    rtb_DataTypeConversion = l01_DW.Delay_DSTATE_e + l01_P.Bias_Bias;

    // Switch: '<S2>/Switch' incorporates:
    //   Constant: '<S2>/Constant9'
    //   Delay: '<S2>/Delay'

    if (rtb_DataTypeConversion > l01_P.Switch_Threshold) {
      l01_DW.Delay_DSTATE_e = l01_P.Constant9_Value;
    } else {
      l01_DW.Delay_DSTATE_e = rtb_DataTypeConversion;
    }

    // End of Switch: '<S2>/Switch'
    for (i = 0; i < 5; i++) {
      // Update for DiscreteFilter: '<S2>/Savitzky Golay'
      l01_DW.SavitzkyGolay_states_l[5 - i] = l01_DW.SavitzkyGolay_states_l[4 - i];

      // Update for DiscreteFilter: '<S2>/Savitzky Golay1'
      l01_DW.SavitzkyGolay1_states_g[5 - i] = l01_DW.SavitzkyGolay1_states_g[4 -
        i];
    }

    // Update for DiscreteFilter: '<S2>/Savitzky Golay'
    l01_DW.SavitzkyGolay_states_l[0] = SavitzkyGolay_tmp_g;

    // Update for DiscreteFilter: '<S2>/Savitzky Golay1'
    l01_DW.SavitzkyGolay1_states_g[0] = SavitzkyGolay1_tmp_l;

    // End of Outputs for SubSystem: '<Root>/Locate Savitzky Golay 0'

    // Outputs for Enabled SubSystem: '<Root>/Locate Savitzky Golay 1' incorporates:
    //   EnablePort: '<S3>/Enable'

    // MultiPortSwitch: '<S3>/Index Vector' incorporates:
    //   Delay: '<S3>/Delay'

    switch (static_cast<int32_T>(l01_DW.Delay_DSTATE)) {
     case 0:
      // MultiPortSwitch: '<S3>/Index Vector' incorporates:
      //   Constant: '<S3>/Constant6'

      for (i = 0; i < 7; i++) {
        l01_B.IndexVector[i] = l01_P.P_vfilter1[i];
      }
      break;

     case 1:
      // MultiPortSwitch: '<S3>/Index Vector' incorporates:
      //   Constant: '<S3>/Constant5'

      for (i = 0; i < 7; i++) {
        l01_B.IndexVector[i] = l01_P.P_vfilter2[i];
      }
      break;

     case 2:
      // MultiPortSwitch: '<S3>/Index Vector' incorporates:
      //   Constant: '<S3>/Constant3'

      for (i = 0; i < 7; i++) {
        l01_B.IndexVector[i] = l01_P.P_vfilter3[i];
      }
      break;

     case 3:
      // MultiPortSwitch: '<S3>/Index Vector' incorporates:
      //   Constant: '<S3>/Constant4'

      for (i = 0; i < 7; i++) {
        l01_B.IndexVector[i] = l01_P.P_vfilter4[i];
      }
      break;

     case 4:
      // MultiPortSwitch: '<S3>/Index Vector' incorporates:
      //   Constant: '<S3>/Constant7'

      for (i = 0; i < 7; i++) {
        l01_B.IndexVector[i] = l01_P.P_vfilter5[i];
      }
      break;

     case 5:
      // MultiPortSwitch: '<S3>/Index Vector' incorporates:
      //   Constant: '<S3>/Constant8'

      for (i = 0; i < 7; i++) {
        l01_B.IndexVector[i] = l01_P.P_vfilter6[i];
      }
      break;

     default:
      // MultiPortSwitch: '<S3>/Index Vector' incorporates:
      //   Constant: '<S3>/Constant2'

      for (i = 0; i < 7; i++) {
        l01_B.IndexVector[i] = l01_P.P_vfilter[i];
      }
      break;
    }

    // End of MultiPortSwitch: '<S3>/Index Vector'

    // DiscreteFilter: '<S3>/Savitzky Golay' incorporates:
    //   MultiPortSwitch: '<S3>/Index Vector'

    SavitzkyGolay_tmp_g = l01_B.In1.list[1].s[0] / l01_P.SavitzkyGolay_DenCoef_p;
    numAccum = l01_B.IndexVector[0] * SavitzkyGolay_tmp_g;

    // DiscreteFilter: '<S3>/Savitzky Golay1' incorporates:
    //   MultiPortSwitch: '<S3>/Index Vector'

    SavitzkyGolay1_tmp_l = l01_B.In1.list[1].s[1] /
      l01_P.SavitzkyGolay1_DenCoef_o;
    numAccum_0 = l01_B.IndexVector[0] * SavitzkyGolay1_tmp_l;
    for (i = 0; i < 6; i++) {
      // DiscreteFilter: '<S3>/Savitzky Golay' incorporates:
      //   MultiPortSwitch: '<S3>/Index Vector'

      IndexVector = l01_B.IndexVector[i + 1];
      numAccum += IndexVector * l01_DW.SavitzkyGolay_states[i];

      // DiscreteFilter: '<S3>/Savitzky Golay1' incorporates:
      //   MultiPortSwitch: '<S3>/Index Vector'

      numAccum_0 += IndexVector * l01_DW.SavitzkyGolay1_states[i];
    }

    // MATLAB Function: '<S3>/outputs' incorporates:
    //   DiscreteFilter: '<S3>/Savitzky Golay'
    //   DiscreteFilter: '<S3>/Savitzky Golay1'

    l01_outputs(numAccum, numAccum_0, l01_B.In1.list[1].s, l01_B.In1.list[1].psi,
                l01_B.yext);

    // BusCreator: '<S3>/Bus Creator1' incorporates:
    //   Constant: '<S3>/Constant'
    //   Constant: '<S3>/Constant1'

    l01_B.BusCreator1.s[0] = l01_B.yext[0];
    l01_B.BusCreator1.s[1] = l01_B.yext[1];
    l01_B.BusCreator1.psi = l01_B.yext[2];
    l01_B.BusCreator1.beta = l01_B.yext[3];
    l01_B.BusCreator1.v = l01_B.yext[4];
    l01_B.BusCreator1.x = l01_P.Constant1_Value_c;
    l01_B.BusCreator1.time = l01_P.Constant_Value_p;

    // Bias: '<S3>/Bias' incorporates:
    //   Delay: '<S3>/Delay'

    rtb_DataTypeConversion = l01_DW.Delay_DSTATE + l01_P.Bias_Bias_j;

    // Switch: '<S3>/Switch' incorporates:
    //   Constant: '<S3>/Constant9'
    //   Delay: '<S3>/Delay'

    if (rtb_DataTypeConversion > l01_P.Switch_Threshold_d) {
      l01_DW.Delay_DSTATE = l01_P.Constant9_Value_e;
    } else {
      l01_DW.Delay_DSTATE = rtb_DataTypeConversion;
    }

    // End of Switch: '<S3>/Switch'
    for (i = 0; i < 5; i++) {
      // Update for DiscreteFilter: '<S3>/Savitzky Golay'
      l01_DW.SavitzkyGolay_states[5 - i] = l01_DW.SavitzkyGolay_states[4 - i];

      // Update for DiscreteFilter: '<S3>/Savitzky Golay1'
      l01_DW.SavitzkyGolay1_states[5 - i] = l01_DW.SavitzkyGolay1_states[4 - i];
    }

    // Update for DiscreteFilter: '<S3>/Savitzky Golay'
    l01_DW.SavitzkyGolay_states[0] = SavitzkyGolay_tmp_g;

    // Update for DiscreteFilter: '<S3>/Savitzky Golay1'
    l01_DW.SavitzkyGolay1_states[0] = SavitzkyGolay1_tmp_l;

    // End of Outputs for SubSystem: '<Root>/Locate Savitzky Golay 1'
  }

  // End of Chart: '<S6>/CheckFirstROS2MsgRecv'

  // BusAssignment: '<S4>/Bus Assignment' incorporates:
  //   BusAssignment: '<S4>/Bus Assignment1'
  //   Constant: '<S11>/Constant'

  l01_B.BusAssignment.list[0] = l01_P.Constant_Value_ej;

  // BusAssignment: '<S4>/Bus Assignment1' incorporates:
  //   BusAssignment: '<S4>/Bus Assignment'
  //   BusCreator: '<S2>/Bus Creator1'
  //   Concatenate: '<Root>/Vector Concatenate'
  //   Constant: '<S4>/Constant'

  l01_B.BusAssignment.list[0].carid = l01_P.Constant_Value_pf;
  l01_B.BusAssignment.list[0].psi = l01_B.BusCreator1_d.psi;
  l01_B.BusAssignment.list[0].beta = l01_B.BusCreator1_d.beta;
  l01_B.BusAssignment.list[0].v = l01_B.BusCreator1_d.v;
  l01_B.BusAssignment.list[0].x = l01_B.BusCreator1_d.x;

  // BusAssignment: '<S4>/Bus Assignment' incorporates:
  //   BusAssignment: '<S4>/Bus Assignment2'
  //   Constant: '<S12>/Constant'

  l01_B.BusAssignment.list[1] = l01_P.Constant_Value_ex;

  // BusAssignment: '<S4>/Bus Assignment2' incorporates:
  //   BusAssignment: '<S4>/Bus Assignment'
  //   Constant: '<S4>/Constant1'

  l01_B.BusAssignment.list[1].carid = l01_P.Constant1_Value_m;

  // BusAssignment: '<S4>/Bus Assignment1' incorporates:
  //   BusAssignment: '<S4>/Bus Assignment'
  //   BusCreator: '<S2>/Bus Creator1'
  //   Concatenate: '<Root>/Vector Concatenate'

  l01_B.BusAssignment.list[0].s[0] = l01_B.BusCreator1_d.s[0];

  // BusAssignment: '<S4>/Bus Assignment2' incorporates:
  //   BusAssignment: '<S4>/Bus Assignment'
  //   BusCreator: '<S3>/Bus Creator1'
  //   Concatenate: '<Root>/Vector Concatenate'

  l01_B.BusAssignment.list[1].s[0] = l01_B.BusCreator1.s[0];

  // BusAssignment: '<S4>/Bus Assignment1' incorporates:
  //   BusAssignment: '<S4>/Bus Assignment'
  //   BusCreator: '<S2>/Bus Creator1'
  //   Concatenate: '<Root>/Vector Concatenate'

  l01_B.BusAssignment.list[0].s[1] = l01_B.BusCreator1_d.s[1];

  // BusAssignment: '<S4>/Bus Assignment2' incorporates:
  //   BusAssignment: '<S4>/Bus Assignment'
  //   BusCreator: '<S3>/Bus Creator1'
  //   Concatenate: '<Root>/Vector Concatenate'

  l01_B.BusAssignment.list[1].s[1] = l01_B.BusCreator1.s[1];
  l01_B.BusAssignment.list[1].psi = l01_B.BusCreator1.psi;
  l01_B.BusAssignment.list[1].beta = l01_B.BusCreator1.beta;
  l01_B.BusAssignment.list[1].v = l01_B.BusCreator1.v;
  l01_B.BusAssignment.list[1].x = l01_B.BusCreator1.x;

  // BusAssignment: '<S4>/Bus Assignment' incorporates:
  //   BusAssignment: '<S14>/Bus Assignment'
  //   Constant: '<S16>/Constant'

  l01_B.BusAssignment.cpseq = l01_P.Constant_Value_b;

  // BusAssignment: '<S14>/Bus Assignment' incorporates:
  //   BusAssignment: '<S4>/Bus Assignment'
  //   Constant: '<S14>/Constant'
  //   Constant: '<S14>/Constant1'
  //   DataTypeConversion: '<S14>/Data Type Conversion'

  std::memcpy(&l01_B.BusAssignment.cpseq.cpseq[0], &l01_B.Assignment[0], 23U *
              sizeof(SL_Bus_mbsafemsgs_Checkpoint));
  l01_B.BusAssignment.cpseq.cpseq_SL_Info.CurrentLength = l01_ConstB.Width;
  l01_B.BusAssignment.cpseq.cur_cpid = static_cast<real_T>
    (l01_P.Constant1_Value_g);
  l01_B.BusAssignment.cpseq.health = l01_P.Constant_Value_c;

  // BusAssignment: '<S4>/Bus Assignment' incorporates:
  //   Constant: '<S4>/Constant2'

  l01_B.BusAssignment.list_SL_Info.CurrentLength = l01_P.P_car_cnt;
  l01_B.BusAssignment.list_SL_Info.ReceivedLength = l01_P.P_car_cnt;

  // MATLABSystem: '<S13>/SinkBlock'
  Pub_l01_18.publish(&l01_B.BusAssignment);

  // Outport: '<Root>/default' incorporates:
  //   Constant: '<Root>/Constant'

  l01_Y.default_c = l01_P.Constant_Value_lv;

  // Update for UnitDelay: '<S17>/Unit Delay' incorporates:
  //   Bias: '<S17>/Bias'

  l01_DW.UnitDelay_DSTATE = l01_B.Bias;
}

// Model initialize function
void l01::initialize()
{
  // Registration code

  // initialize non-finites
  rt_InitInfAndNaN(sizeof(real_T));

  {
    int32_T i;

    // InitializeConditions for UnitDelay: '<S17>/Unit Delay'
    l01_DW.UnitDelay_DSTATE = l01_P.UnitDelay_InitialCondition;

    // SystemInitialize for Enabled SubSystem: '<S21>/Enabled Subsystem'
    // SystemInitialize for SignalConversion generated from: '<S22>/In1' incorporates:
    //   Outport: '<S22>/Out1'

    l01_B.In1 = l01_P.Out1_Y0;

    // End of SystemInitialize for SubSystem: '<S21>/Enabled Subsystem'

    // Chart: '<S6>/CheckFirstROS2MsgRecv'
    l01_DW.is_c3_l01 = l01_IN_MessageNotReceived;

    // SystemInitialize for Enabled SubSystem: '<Root>/Locate Savitzky Golay 0'
    // InitializeConditions for Delay: '<S2>/Delay'
    l01_DW.Delay_DSTATE_e = l01_P.Delay_InitialCondition;

    // SystemInitialize for BusCreator: '<S2>/Bus Creator1' incorporates:
    //   Outport: '<S2>/caroutputsext'

    l01_B.BusCreator1_d = l01_P.caroutputsext_Y0;

    // End of SystemInitialize for SubSystem: '<Root>/Locate Savitzky Golay 0'

    // SystemInitialize for Enabled SubSystem: '<Root>/Locate Savitzky Golay 1'
    // InitializeConditions for Delay: '<S3>/Delay'
    l01_DW.Delay_DSTATE = l01_P.Delay_InitialCondition_j;

    // SystemInitialize for Enabled SubSystem: '<Root>/Locate Savitzky Golay 0'
    for (i = 0; i < 6; i++) {
      // InitializeConditions for DiscreteFilter: '<S2>/Savitzky Golay'
      l01_DW.SavitzkyGolay_states_l[i] = l01_P.SavitzkyGolay_InitialStates;

      // InitializeConditions for DiscreteFilter: '<S2>/Savitzky Golay1'
      l01_DW.SavitzkyGolay1_states_g[i] = l01_P.SavitzkyGolay1_InitialStates;

      // InitializeConditions for DiscreteFilter: '<S3>/Savitzky Golay'
      l01_DW.SavitzkyGolay_states[i] = l01_P.SavitzkyGolay_InitialStates_n;

      // InitializeConditions for DiscreteFilter: '<S3>/Savitzky Golay1'
      l01_DW.SavitzkyGolay1_states[i] = l01_P.SavitzkyGolay1_InitialStates_j;
    }

    // End of SystemInitialize for SubSystem: '<Root>/Locate Savitzky Golay 0'

    // SystemInitialize for BusCreator: '<S3>/Bus Creator1' incorporates:
    //   Outport: '<S3>/caroutputsext'

    l01_B.BusCreator1 = l01_P.caroutputsext_Y0_i;

    // End of SystemInitialize for SubSystem: '<Root>/Locate Savitzky Golay 1'

    // Start for MATLABSystem: '<S21>/SourceBlock'
    l01_SystemCore_setup_n(&l01_DW.obj_c);

    // Start for MATLABSystem: '<S13>/SinkBlock'
    l01_SystemCore_setup(&l01_DW.obj);
  }
}

// Model terminate function
void l01::terminate()
{
  // Terminate for MATLABSystem: '<S21>/SourceBlock'
  if (!l01_DW.obj_c.matlabCodegenIsDeleted) {
    l01_DW.obj_c.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S21>/SourceBlock'

  // Terminate for MATLABSystem: '<S13>/SinkBlock'
  if (!l01_DW.obj.matlabCodegenIsDeleted) {
    l01_DW.obj.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S13>/SinkBlock'
}

// Constructor
l01::l01() :
  l01_Y(),
  l01_B(),
  l01_DW(),
  l01_M()
{
  // Currently there is no constructor body generated.
}

// Destructor
// Currently there is no destructor body generated.
l01::~l01() = default;

// Real-Time Model get method
RT_MODEL_l01_T * l01::getRTM()
{
  return (&l01_M);
}

//
// File trailer for generated code.
//
// [EOF]
//
