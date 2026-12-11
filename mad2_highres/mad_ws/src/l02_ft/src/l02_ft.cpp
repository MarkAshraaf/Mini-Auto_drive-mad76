//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: l02_ft.cpp
//
// Code generated for Simulink model 'l02_ft'.
//
// Model version                  : 4.4
// Simulink Coder version         : 9.9 (R2023a) 19-Nov-2022
// C/C++ source code generated on : Wed Aug  9 11:14:27 2023
//
// Target selection: ert.tlc
// Embedded hardware selection: Intel->x86-64 (Linux 64)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#include "l02_ft.h"
#include "rtwtypes.h"
#include "l02_ft_types.h"
#include <cmath>
#include "l02_ft_private.h"
#include "rt_defines.h"
#include "rmw/qos_profiles.h"
#include "rmw/types.h"
#include <stddef.h>

extern "C"
{

#include "rt_nonfinite.h"

}

// Named constants for Chart: '<S6>/CheckFirstROS2MsgRecv'
const uint8_T l02_ft_IN_MessageNotReceived{ 1U };

const uint8_T l02_ft_IN_MessageReceived{ 2U };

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
void l02_ft::l02_ft_outputs(real32_T rtu_v, real32_T rtu_v_b, const real32_T
  rtu_z[2], real32_T rtu_z_a, real32_T rty_yext[5])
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

void l02_ft::l02_ft_SystemCore_setup_j(ros_slros2_internal_block_Sub_T *obj)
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
  Sub_l02_ft_29.createSubscriber(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

void l02_ft::l02_ft_SystemCore_setup(ros_slros2_internal_block_Pub_T *obj)
{
  static const char_T tmp[26]{ '/', 'm', 'a', 'd', '/', 'l', 'o', 'c', 'a', 't',
    'e', '1', '/', 'c', 'a', 'r', 'o', 'u', 't', 'p', 'u', 't', 's', 'e', 'x',
    't' };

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
  for (int32_T i{0}; i < 26; i++) {
    l02_ft_B.b_zeroDelimTopic[i] = tmp[i];
  }

  l02_ft_B.b_zeroDelimTopic[26] = '\x00';
  Pub_l02_ft_18.createPublisher(&l02_ft_B.b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

// Model step function
void l02_ft::step()
{
  int32_T j;
  int32_T numIdx;
  int32_T numIdx_tmp_tmp;
  int32_T rtb_DataTypeConversion4;
  real32_T SavitzkyGolay1_tmp_l;
  real32_T SavitzkyGolay_tmp_g;
  real32_T numAccum;
  real32_T numAccum_0;
  boolean_T b_varargout_1;
  boolean_T guard1;

  // S-Function (sdspcount2): '<S16>/Counter'
  rtb_DataTypeConversion4 = l02_ft_DW.Counter_Count;
  if (l02_ft_DW.Counter_Count < 255) {
    l02_ft_DW.Counter_Count = static_cast<uint8_T>(l02_ft_DW.Counter_Count + 1);
  } else {
    l02_ft_DW.Counter_Count = 0U;
  }

  // End of S-Function (sdspcount2): '<S16>/Counter'

  // BusAssignment: '<S16>/Bus Assignment' incorporates:
  //   Constant: '<S16>/Constant2'
  //   Constant: '<S17>/Constant'
  //   DataTypeConversion: '<S16>/Data Type Conversion'
  //   DataTypeConversion: '<S16>/Data Type Conversion4'

  l02_ft_B.BusAssignment_b = l02_ft_P.Constant_Value_p;
  l02_ft_B.BusAssignment_b.seqctr = static_cast<uint64_T>
    (rtb_DataTypeConversion4);
  l02_ft_B.BusAssignment_b.time.sec = l02_ft_P.Constant2_Value;
  l02_ft_B.BusAssignment_b.time.nanosec = static_cast<uint32_T>
    (l02_ft_P.Constant2_Value);

  // MATLABSystem: '<S18>/SourceBlock'
  b_varargout_1 = Sub_l02_ft_29.getLatestMessage(&l02_ft_B.b_varargout_2);

  // Outputs for Enabled SubSystem: '<S18>/Enabled Subsystem' incorporates:
  //   EnablePort: '<S19>/Enable'

  if (b_varargout_1) {
    // SignalConversion generated from: '<S19>/In1'
    l02_ft_B.In1 = l02_ft_B.b_varargout_2;
  }

  // End of MATLABSystem: '<S18>/SourceBlock'
  // End of Outputs for SubSystem: '<S18>/Enabled Subsystem'

  // Chart: '<S6>/CheckFirstROS2MsgRecv'
  guard1 = false;
  if (l02_ft_DW.is_c3_l02_ft == l02_ft_IN_MessageNotReceived) {
    if ((l02_ft_B.In1.list[0].s[0] != 0.0F) && ((l02_ft_B.In1.list[0].s[1] !=
          0.0F) && ((l02_ft_B.In1.list[1].s[0] != 0.0F) && (l02_ft_B.In1.list[1]
           .s[1] != 0.0F)))) {
      l02_ft_DW.is_c3_l02_ft = l02_ft_IN_MessageReceived;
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

    switch (static_cast<int32_T>(l02_ft_DW.Delay_DSTATE_e)) {
     case 0:
      // MultiPortSwitch: '<S3>/Index Vector' incorporates:
      //   Constant: '<S2>/Constant6'

      for (rtb_DataTypeConversion4 = 0; rtb_DataTypeConversion4 < 7;
           rtb_DataTypeConversion4++) {
        l02_ft_B.IndexVector[rtb_DataTypeConversion4] =
          l02_ft_P.P_vfilter1[rtb_DataTypeConversion4];
      }
      break;

     case 1:
      // MultiPortSwitch: '<S3>/Index Vector' incorporates:
      //   Constant: '<S2>/Constant5'

      for (rtb_DataTypeConversion4 = 0; rtb_DataTypeConversion4 < 7;
           rtb_DataTypeConversion4++) {
        l02_ft_B.IndexVector[rtb_DataTypeConversion4] =
          l02_ft_P.P_vfilter2[rtb_DataTypeConversion4];
      }
      break;

     case 2:
      // MultiPortSwitch: '<S3>/Index Vector' incorporates:
      //   Constant: '<S2>/Constant3'

      for (rtb_DataTypeConversion4 = 0; rtb_DataTypeConversion4 < 7;
           rtb_DataTypeConversion4++) {
        l02_ft_B.IndexVector[rtb_DataTypeConversion4] =
          l02_ft_P.P_vfilter3[rtb_DataTypeConversion4];
      }
      break;

     case 3:
      // MultiPortSwitch: '<S3>/Index Vector' incorporates:
      //   Constant: '<S2>/Constant4'

      for (rtb_DataTypeConversion4 = 0; rtb_DataTypeConversion4 < 7;
           rtb_DataTypeConversion4++) {
        l02_ft_B.IndexVector[rtb_DataTypeConversion4] =
          l02_ft_P.P_vfilter4[rtb_DataTypeConversion4];
      }
      break;

     case 4:
      // MultiPortSwitch: '<S3>/Index Vector' incorporates:
      //   Constant: '<S2>/Constant7'

      for (rtb_DataTypeConversion4 = 0; rtb_DataTypeConversion4 < 7;
           rtb_DataTypeConversion4++) {
        l02_ft_B.IndexVector[rtb_DataTypeConversion4] =
          l02_ft_P.P_vfilter5[rtb_DataTypeConversion4];
      }
      break;

     case 5:
      // MultiPortSwitch: '<S3>/Index Vector' incorporates:
      //   Constant: '<S2>/Constant8'

      for (rtb_DataTypeConversion4 = 0; rtb_DataTypeConversion4 < 7;
           rtb_DataTypeConversion4++) {
        l02_ft_B.IndexVector[rtb_DataTypeConversion4] =
          l02_ft_P.P_vfilter6[rtb_DataTypeConversion4];
      }
      break;

     default:
      // MultiPortSwitch: '<S3>/Index Vector' incorporates:
      //   Constant: '<S2>/Constant2'

      for (rtb_DataTypeConversion4 = 0; rtb_DataTypeConversion4 < 7;
           rtb_DataTypeConversion4++) {
        l02_ft_B.IndexVector[rtb_DataTypeConversion4] =
          l02_ft_P.P_vfilter[rtb_DataTypeConversion4];
      }
      break;
    }

    // End of MultiPortSwitch: '<S2>/Index Vector'

    // DiscreteFilter: '<S2>/Savitzky Golay' incorporates:
    //   MultiPortSwitch: '<S3>/Index Vector'

    SavitzkyGolay_tmp_g = l02_ft_B.In1.list[0].s[0] /
      l02_ft_P.SavitzkyGolay_DenCoef;
    numAccum = l02_ft_B.IndexVector[0] * SavitzkyGolay_tmp_g;
    rtb_DataTypeConversion4 = 1;

    // DiscreteFilter: '<S2>/Savitzky Golay1' incorporates:
    //   MultiPortSwitch: '<S3>/Index Vector'

    SavitzkyGolay1_tmp_l = l02_ft_B.In1.list[0].s[1] /
      l02_ft_P.SavitzkyGolay1_DenCoef;
    numAccum_0 = l02_ft_B.IndexVector[0] * SavitzkyGolay1_tmp_l;
    numIdx = 1;
    for (j = 0; j < 6; j++) {
      // DiscreteFilter: '<S2>/Savitzky Golay' incorporates:
      //   MultiPortSwitch: '<S3>/Index Vector'

      numAccum += l02_ft_B.IndexVector[rtb_DataTypeConversion4] *
        l02_ft_DW.SavitzkyGolay_states_l[j];
      numIdx_tmp_tmp = rtb_DataTypeConversion4 + 1;
      rtb_DataTypeConversion4++;

      // DiscreteFilter: '<S2>/Savitzky Golay1' incorporates:
      //   DiscreteFilter: '<S2>/Savitzky Golay'
      //   MultiPortSwitch: '<S3>/Index Vector'

      numAccum_0 += l02_ft_B.IndexVector[numIdx] *
        l02_ft_DW.SavitzkyGolay1_states_g[j];
      numIdx = numIdx_tmp_tmp;
    }

    // MATLAB Function: '<S2>/outputs' incorporates:
    //   DiscreteFilter: '<S2>/Savitzky Golay'
    //   DiscreteFilter: '<S2>/Savitzky Golay1'

    l02_ft_outputs(numAccum, numAccum_0, l02_ft_B.In1.list[0].s,
                   l02_ft_B.In1.list[0].psi, l02_ft_B.yext);

    // BusCreator: '<S2>/Bus Creator1' incorporates:
    //   Constant: '<S2>/Constant'
    //   Constant: '<S2>/Constant1'

    l02_ft_B.BusCreator1_d.s[0] = l02_ft_B.yext[0];
    l02_ft_B.BusCreator1_d.s[1] = l02_ft_B.yext[1];
    l02_ft_B.BusCreator1_d.psi = l02_ft_B.yext[2];
    l02_ft_B.BusCreator1_d.beta = l02_ft_B.yext[3];
    l02_ft_B.BusCreator1_d.v = l02_ft_B.yext[4];
    l02_ft_B.BusCreator1_d.x = l02_ft_P.Constant1_Value_g;
    l02_ft_B.BusCreator1_d.time = l02_ft_P.Constant_Value_mk;

    // Bias: '<S2>/Bias' incorporates:
    //   Delay: '<S2>/Delay'

    l02_ft_B.Bias = l02_ft_DW.Delay_DSTATE_e + l02_ft_P.Bias_Bias;

    // Switch: '<S2>/Switch' incorporates:
    //   Constant: '<S2>/Constant9'
    //   Delay: '<S2>/Delay'

    if (l02_ft_B.Bias > l02_ft_P.Switch_Threshold) {
      l02_ft_DW.Delay_DSTATE_e = l02_ft_P.Constant9_Value;
    } else {
      l02_ft_DW.Delay_DSTATE_e = l02_ft_B.Bias;
    }

    // End of Switch: '<S2>/Switch'
    for (j = 0; j < 5; j++) {
      // Update for DiscreteFilter: '<S2>/Savitzky Golay'
      l02_ft_DW.SavitzkyGolay_states_l[5 - j] =
        l02_ft_DW.SavitzkyGolay_states_l[4 - j];

      // Update for DiscreteFilter: '<S2>/Savitzky Golay1'
      l02_ft_DW.SavitzkyGolay1_states_g[5 - j] =
        l02_ft_DW.SavitzkyGolay1_states_g[4 - j];
    }

    // Update for DiscreteFilter: '<S2>/Savitzky Golay'
    l02_ft_DW.SavitzkyGolay_states_l[0] = SavitzkyGolay_tmp_g;

    // Update for DiscreteFilter: '<S2>/Savitzky Golay1'
    l02_ft_DW.SavitzkyGolay1_states_g[0] = SavitzkyGolay1_tmp_l;

    // End of Outputs for SubSystem: '<Root>/Locate Savitzky Golay 0'

    // Outputs for Enabled SubSystem: '<Root>/Locate Savitzky Golay 1' incorporates:
    //   EnablePort: '<S3>/Enable'

    // MultiPortSwitch: '<S3>/Index Vector' incorporates:
    //   Delay: '<S3>/Delay'

    switch (static_cast<int32_T>(l02_ft_DW.Delay_DSTATE)) {
     case 0:
      // MultiPortSwitch: '<S3>/Index Vector' incorporates:
      //   Constant: '<S3>/Constant6'

      for (rtb_DataTypeConversion4 = 0; rtb_DataTypeConversion4 < 7;
           rtb_DataTypeConversion4++) {
        l02_ft_B.IndexVector[rtb_DataTypeConversion4] =
          l02_ft_P.P_vfilter1[rtb_DataTypeConversion4];
      }
      break;

     case 1:
      // MultiPortSwitch: '<S3>/Index Vector' incorporates:
      //   Constant: '<S3>/Constant5'

      for (rtb_DataTypeConversion4 = 0; rtb_DataTypeConversion4 < 7;
           rtb_DataTypeConversion4++) {
        l02_ft_B.IndexVector[rtb_DataTypeConversion4] =
          l02_ft_P.P_vfilter2[rtb_DataTypeConversion4];
      }
      break;

     case 2:
      // MultiPortSwitch: '<S3>/Index Vector' incorporates:
      //   Constant: '<S3>/Constant3'

      for (rtb_DataTypeConversion4 = 0; rtb_DataTypeConversion4 < 7;
           rtb_DataTypeConversion4++) {
        l02_ft_B.IndexVector[rtb_DataTypeConversion4] =
          l02_ft_P.P_vfilter3[rtb_DataTypeConversion4];
      }
      break;

     case 3:
      // MultiPortSwitch: '<S3>/Index Vector' incorporates:
      //   Constant: '<S3>/Constant4'

      for (rtb_DataTypeConversion4 = 0; rtb_DataTypeConversion4 < 7;
           rtb_DataTypeConversion4++) {
        l02_ft_B.IndexVector[rtb_DataTypeConversion4] =
          l02_ft_P.P_vfilter4[rtb_DataTypeConversion4];
      }
      break;

     case 4:
      // MultiPortSwitch: '<S3>/Index Vector' incorporates:
      //   Constant: '<S3>/Constant7'

      for (rtb_DataTypeConversion4 = 0; rtb_DataTypeConversion4 < 7;
           rtb_DataTypeConversion4++) {
        l02_ft_B.IndexVector[rtb_DataTypeConversion4] =
          l02_ft_P.P_vfilter5[rtb_DataTypeConversion4];
      }
      break;

     case 5:
      // MultiPortSwitch: '<S3>/Index Vector' incorporates:
      //   Constant: '<S3>/Constant8'

      for (rtb_DataTypeConversion4 = 0; rtb_DataTypeConversion4 < 7;
           rtb_DataTypeConversion4++) {
        l02_ft_B.IndexVector[rtb_DataTypeConversion4] =
          l02_ft_P.P_vfilter6[rtb_DataTypeConversion4];
      }
      break;

     default:
      // MultiPortSwitch: '<S3>/Index Vector' incorporates:
      //   Constant: '<S3>/Constant2'

      for (rtb_DataTypeConversion4 = 0; rtb_DataTypeConversion4 < 7;
           rtb_DataTypeConversion4++) {
        l02_ft_B.IndexVector[rtb_DataTypeConversion4] =
          l02_ft_P.P_vfilter[rtb_DataTypeConversion4];
      }
      break;
    }

    // End of MultiPortSwitch: '<S3>/Index Vector'

    // DiscreteFilter: '<S3>/Savitzky Golay' incorporates:
    //   MultiPortSwitch: '<S3>/Index Vector'

    SavitzkyGolay_tmp_g = l02_ft_B.In1.list[1].s[0] /
      l02_ft_P.SavitzkyGolay_DenCoef_p;
    numAccum = l02_ft_B.IndexVector[0] * SavitzkyGolay_tmp_g;
    rtb_DataTypeConversion4 = 1;

    // DiscreteFilter: '<S3>/Savitzky Golay1' incorporates:
    //   MultiPortSwitch: '<S3>/Index Vector'

    SavitzkyGolay1_tmp_l = l02_ft_B.In1.list[1].s[1] /
      l02_ft_P.SavitzkyGolay1_DenCoef_o;
    numAccum_0 = l02_ft_B.IndexVector[0] * SavitzkyGolay1_tmp_l;
    numIdx = 1;
    for (j = 0; j < 6; j++) {
      // DiscreteFilter: '<S3>/Savitzky Golay' incorporates:
      //   MultiPortSwitch: '<S3>/Index Vector'

      numAccum += l02_ft_B.IndexVector[rtb_DataTypeConversion4] *
        l02_ft_DW.SavitzkyGolay_states[j];
      numIdx_tmp_tmp = rtb_DataTypeConversion4 + 1;
      rtb_DataTypeConversion4++;

      // DiscreteFilter: '<S3>/Savitzky Golay1' incorporates:
      //   DiscreteFilter: '<S3>/Savitzky Golay'
      //   MultiPortSwitch: '<S3>/Index Vector'

      numAccum_0 += l02_ft_B.IndexVector[numIdx] *
        l02_ft_DW.SavitzkyGolay1_states[j];
      numIdx = numIdx_tmp_tmp;
    }

    // MATLAB Function: '<S3>/outputs' incorporates:
    //   DiscreteFilter: '<S3>/Savitzky Golay'
    //   DiscreteFilter: '<S3>/Savitzky Golay1'

    l02_ft_outputs(numAccum, numAccum_0, l02_ft_B.In1.list[1].s,
                   l02_ft_B.In1.list[1].psi, l02_ft_B.yext);

    // BusCreator: '<S3>/Bus Creator1' incorporates:
    //   Constant: '<S3>/Constant'
    //   Constant: '<S3>/Constant1'

    l02_ft_B.BusCreator1.s[0] = l02_ft_B.yext[0];
    l02_ft_B.BusCreator1.s[1] = l02_ft_B.yext[1];
    l02_ft_B.BusCreator1.psi = l02_ft_B.yext[2];
    l02_ft_B.BusCreator1.beta = l02_ft_B.yext[3];
    l02_ft_B.BusCreator1.v = l02_ft_B.yext[4];
    l02_ft_B.BusCreator1.x = l02_ft_P.Constant1_Value_c;
    l02_ft_B.BusCreator1.time = l02_ft_P.Constant_Value_pq;

    // Bias: '<S3>/Bias' incorporates:
    //   Delay: '<S3>/Delay'

    l02_ft_B.Bias = l02_ft_DW.Delay_DSTATE + l02_ft_P.Bias_Bias_j;

    // Switch: '<S3>/Switch' incorporates:
    //   Constant: '<S3>/Constant9'
    //   Delay: '<S3>/Delay'

    if (l02_ft_B.Bias > l02_ft_P.Switch_Threshold_d) {
      l02_ft_DW.Delay_DSTATE = l02_ft_P.Constant9_Value_e;
    } else {
      l02_ft_DW.Delay_DSTATE = l02_ft_B.Bias;
    }

    // End of Switch: '<S3>/Switch'
    for (j = 0; j < 5; j++) {
      // Update for DiscreteFilter: '<S3>/Savitzky Golay'
      l02_ft_DW.SavitzkyGolay_states[5 - j] = l02_ft_DW.SavitzkyGolay_states[4 -
        j];

      // Update for DiscreteFilter: '<S3>/Savitzky Golay1'
      l02_ft_DW.SavitzkyGolay1_states[5 - j] = l02_ft_DW.SavitzkyGolay1_states[4
        - j];
    }

    // Update for DiscreteFilter: '<S3>/Savitzky Golay'
    l02_ft_DW.SavitzkyGolay_states[0] = SavitzkyGolay_tmp_g;

    // Update for DiscreteFilter: '<S3>/Savitzky Golay1'
    l02_ft_DW.SavitzkyGolay1_states[0] = SavitzkyGolay1_tmp_l;

    // End of Outputs for SubSystem: '<Root>/Locate Savitzky Golay 1'
  }

  // End of Chart: '<S6>/CheckFirstROS2MsgRecv'

  // BusAssignment: '<S4>/Bus Assignment' incorporates:
  //   BusAssignment: '<S4>/Bus Assignment1'
  //   Constant: '<S11>/Constant'

  l02_ft_B.BusAssignment.list[0] = l02_ft_P.Constant_Value_ej;

  // BusAssignment: '<S4>/Bus Assignment1' incorporates:
  //   BusAssignment: '<S4>/Bus Assignment'
  //   BusCreator: '<S2>/Bus Creator1'
  //   Concatenate: '<Root>/Vector Concatenate'
  //   Constant: '<S4>/Constant'

  l02_ft_B.BusAssignment.list[0].carid = l02_ft_P.Constant_Value_pf;
  l02_ft_B.BusAssignment.list[0].psi = l02_ft_B.BusCreator1_d.psi;
  l02_ft_B.BusAssignment.list[0].beta = l02_ft_B.BusCreator1_d.beta;
  l02_ft_B.BusAssignment.list[0].v = l02_ft_B.BusCreator1_d.v;
  l02_ft_B.BusAssignment.list[0].x = l02_ft_B.BusCreator1_d.x;

  // BusAssignment: '<S4>/Bus Assignment' incorporates:
  //   BusAssignment: '<S4>/Bus Assignment2'
  //   Constant: '<S12>/Constant'

  l02_ft_B.BusAssignment.list[1] = l02_ft_P.Constant_Value_ex;

  // BusAssignment: '<S4>/Bus Assignment2' incorporates:
  //   BusAssignment: '<S4>/Bus Assignment'
  //   Constant: '<S4>/Constant1'

  l02_ft_B.BusAssignment.list[1].carid = l02_ft_P.Constant1_Value_m;

  // BusAssignment: '<S4>/Bus Assignment1' incorporates:
  //   BusAssignment: '<S4>/Bus Assignment'
  //   BusCreator: '<S2>/Bus Creator1'
  //   Concatenate: '<Root>/Vector Concatenate'

  l02_ft_B.BusAssignment.list[0].s[0] = l02_ft_B.BusCreator1_d.s[0];

  // BusAssignment: '<S4>/Bus Assignment2' incorporates:
  //   BusAssignment: '<S4>/Bus Assignment'
  //   BusCreator: '<S3>/Bus Creator1'
  //   Concatenate: '<Root>/Vector Concatenate'

  l02_ft_B.BusAssignment.list[1].s[0] = l02_ft_B.BusCreator1.s[0];

  // BusAssignment: '<S4>/Bus Assignment1' incorporates:
  //   BusAssignment: '<S4>/Bus Assignment'
  //   BusCreator: '<S2>/Bus Creator1'
  //   Concatenate: '<Root>/Vector Concatenate'

  l02_ft_B.BusAssignment.list[0].s[1] = l02_ft_B.BusCreator1_d.s[1];

  // BusAssignment: '<S4>/Bus Assignment2' incorporates:
  //   BusAssignment: '<S4>/Bus Assignment'
  //   BusCreator: '<S3>/Bus Creator1'
  //   Concatenate: '<Root>/Vector Concatenate'

  l02_ft_B.BusAssignment.list[1].s[1] = l02_ft_B.BusCreator1.s[1];
  l02_ft_B.BusAssignment.list[1].psi = l02_ft_B.BusCreator1.psi;
  l02_ft_B.BusAssignment.list[1].beta = l02_ft_B.BusCreator1.beta;
  l02_ft_B.BusAssignment.list[1].v = l02_ft_B.BusCreator1.v;
  l02_ft_B.BusAssignment.list[1].x = l02_ft_B.BusCreator1.x;

  // BusAssignment: '<S4>/Bus Assignment' incorporates:
  //   BusAssignment: '<S14>/Bus Assignment2'
  //   Constant: '<S15>/Constant'

  l02_ft_B.BusAssignment.cpseq = l02_ft_P.Constant_Value_m;

  // BusAssignment: '<S14>/Bus Assignment2' incorporates:
  //   BusAssignment: '<S16>/Bus Assignment'
  //   BusAssignment: '<S4>/Bus Assignment'
  //   Concatenate: '<S14>/Vector Concatenate'
  //   Constant: '<S14>/Constant'
  //   Constant: '<S14>/Constant1'

  l02_ft_B.BusAssignment.cpseq.cpseq[0] = l02_ft_B.BusAssignment_b;
  l02_ft_B.BusAssignment.cpseq.cpseq[1] = l02_ft_B.BusAssignment_b;
  l02_ft_B.BusAssignment.cpseq.cpseq[2] = l02_ft_B.BusAssignment_b;
  l02_ft_B.BusAssignment.cpseq.cpseq[3] = l02_ft_B.BusAssignment_b;
  l02_ft_B.BusAssignment.cpseq.cpseq[4] = l02_ft_B.BusAssignment_b;
  l02_ft_B.BusAssignment.cpseq.cpseq[5] = l02_ft_B.BusAssignment_b;
  l02_ft_B.BusAssignment.cpseq.cpseq_SL_Info.CurrentLength = l02_ft_ConstB.Width;
  l02_ft_B.BusAssignment.cpseq.cur_cpid = l02_ft_P.Constant1_Value;
  l02_ft_B.BusAssignment.cpseq.health = l02_ft_P.Constant_Value_b;

  // BusAssignment: '<S4>/Bus Assignment' incorporates:
  //   Constant: '<S4>/Constant2'

  l02_ft_B.BusAssignment.list_SL_Info.CurrentLength = l02_ft_P.P_car_cnt;
  l02_ft_B.BusAssignment.list_SL_Info.ReceivedLength = l02_ft_P.P_car_cnt;

  // MATLABSystem: '<S13>/SinkBlock' incorporates:
  //   BusAssignment: '<S4>/Bus Assignment'

  Pub_l02_ft_18.publish(&l02_ft_B.BusAssignment);

  // Outport: '<Root>/default' incorporates:
  //   Constant: '<Root>/Constant'

  l02_ft_Y.default_c = l02_ft_P.Constant_Value_l;
}

// Model initialize function
void l02_ft::initialize()
{
  // Registration code

  // initialize non-finites
  rt_InitInfAndNaN(sizeof(real_T));

  {
    int32_T i;

    // InitializeConditions for S-Function (sdspcount2): '<S16>/Counter'
    l02_ft_DW.Counter_Count = l02_ft_P.Counter_InitialCount;

    // SystemInitialize for Enabled SubSystem: '<S18>/Enabled Subsystem'
    // SystemInitialize for SignalConversion generated from: '<S19>/In1' incorporates:
    //   Outport: '<S19>/Out1'

    l02_ft_B.In1 = l02_ft_P.Out1_Y0;

    // End of SystemInitialize for SubSystem: '<S18>/Enabled Subsystem'

    // Chart: '<S6>/CheckFirstROS2MsgRecv'
    l02_ft_DW.is_c3_l02_ft = l02_ft_IN_MessageNotReceived;

    // SystemInitialize for Enabled SubSystem: '<Root>/Locate Savitzky Golay 0'
    // InitializeConditions for Delay: '<S2>/Delay'
    l02_ft_DW.Delay_DSTATE_e = l02_ft_P.Delay_InitialCondition;

    // SystemInitialize for BusCreator: '<S2>/Bus Creator1' incorporates:
    //   Outport: '<S2>/caroutputsext'

    l02_ft_B.BusCreator1_d = l02_ft_P.caroutputsext_Y0;

    // End of SystemInitialize for SubSystem: '<Root>/Locate Savitzky Golay 0'

    // SystemInitialize for Enabled SubSystem: '<Root>/Locate Savitzky Golay 1'
    // InitializeConditions for Delay: '<S3>/Delay'
    l02_ft_DW.Delay_DSTATE = l02_ft_P.Delay_InitialCondition_j;

    // SystemInitialize for Enabled SubSystem: '<Root>/Locate Savitzky Golay 0'
    for (i = 0; i < 6; i++) {
      // InitializeConditions for DiscreteFilter: '<S2>/Savitzky Golay'
      l02_ft_DW.SavitzkyGolay_states_l[i] = l02_ft_P.SavitzkyGolay_InitialStates;

      // InitializeConditions for DiscreteFilter: '<S2>/Savitzky Golay1'
      l02_ft_DW.SavitzkyGolay1_states_g[i] =
        l02_ft_P.SavitzkyGolay1_InitialStates;

      // InitializeConditions for DiscreteFilter: '<S3>/Savitzky Golay'
      l02_ft_DW.SavitzkyGolay_states[i] = l02_ft_P.SavitzkyGolay_InitialStates_n;

      // InitializeConditions for DiscreteFilter: '<S3>/Savitzky Golay1'
      l02_ft_DW.SavitzkyGolay1_states[i] =
        l02_ft_P.SavitzkyGolay1_InitialStates_j;
    }

    // End of SystemInitialize for SubSystem: '<Root>/Locate Savitzky Golay 0'

    // SystemInitialize for BusCreator: '<S3>/Bus Creator1' incorporates:
    //   Outport: '<S3>/caroutputsext'

    l02_ft_B.BusCreator1 = l02_ft_P.caroutputsext_Y0_i;

    // End of SystemInitialize for SubSystem: '<Root>/Locate Savitzky Golay 1'

    // Start for MATLABSystem: '<S18>/SourceBlock'
    l02_ft_DW.obj_c.isInitialized = 0;
    l02_ft_DW.obj_c.matlabCodegenIsDeleted = false;
    l02_ft_SystemCore_setup_j(&l02_ft_DW.obj_c);

    // Start for MATLABSystem: '<S13>/SinkBlock'
    l02_ft_DW.obj.isInitialized = 0;
    l02_ft_DW.obj.matlabCodegenIsDeleted = false;
    l02_ft_SystemCore_setup(&l02_ft_DW.obj);
  }
}

// Model terminate function
void l02_ft::terminate()
{
  // Terminate for MATLABSystem: '<S18>/SourceBlock'
  if (!l02_ft_DW.obj_c.matlabCodegenIsDeleted) {
    l02_ft_DW.obj_c.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S18>/SourceBlock'

  // Terminate for MATLABSystem: '<S13>/SinkBlock'
  if (!l02_ft_DW.obj.matlabCodegenIsDeleted) {
    l02_ft_DW.obj.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S13>/SinkBlock'
}

// Constructor
l02_ft::l02_ft() :
  l02_ft_Y(),
  l02_ft_B(),
  l02_ft_DW(),
  l02_ft_M()
{
  // Currently there is no constructor body generated.
}

// Destructor
// Currently there is no destructor body generated.
l02_ft::~l02_ft() = default;

// Real-Time Model get method
RT_MODEL_l02_ft_T * l02_ft::getRTM()
{
  return (&l02_ft_M);
}

//
// File trailer for generated code.
//
// [EOF]
//
