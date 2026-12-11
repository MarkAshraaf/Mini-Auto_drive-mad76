//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: c46_race_obsaction.h
//
// Code generated for Simulink model 'c46_race_obsaction'.
//
// Model version                  : 8.37
// Simulink Coder version         : 25.1 (R2025a) 21-Nov-2024
// C/C++ source code generated on : Mon Oct 27 08:32:50 2025
//
// Target selection: ert.tlc
// Embedded hardware selection: ARM Compatible->ARM Cortex-A (64-bit)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#ifndef c46_race_obsaction_h_
#define c46_race_obsaction_h_
#include <time.h>
#include <cstdlib>
#include "rtwtypes.h"
#include "slros2_initialize.h"
#include "c46_race_obsaction_types.h"
#include "CheckpointSequenceMsg.h"

extern "C"
{

#include "rt_nonfinite.h"

}

extern "C"
{

#include "rtGetNaN.h"

}

#include <stddef.h>

// Block signals (default storage)
struct B_c46_race_obsaction_T {
  SL_Bus_mbmadmsgs_DriveManeuver r;
  SL_Bus_mbmadmsgs_CarObsList In1_o;   // '<S30>/In1'
  SL_Bus_mbmadmsgs_CarObsList rtb_SourceBlock_o2_f_m;
  SL_Bus_mbmadmsgs_CarInputs BusAssignment;// '<S19>/Bus Assignment'
  SL_Bus_mbsafemsgs_CheckpointSequence BusAssignment_b;// '<S29>/Bus Assignment' 
  SL_Bus_mbsafemsgs_Checkpoint Assignment[23];// '<S31>/Assignment'
  real32_T outT_f3_0_f1[256];
  real32_T outT_f5_0_f1[256];
  real32_T outT_f7_0_f1[128];
  real32_T outT_f9_0_f1[128];
  real32_T outT_f15_0_f1[128];
  real32_T fv[128];
  SL_Bus_mbsafemsgs_Checkpoint Selector;// '<S23>/Selector'
  cell_wrap_15_c46_race_obsacti_T observations;
  real32_T TmpSignalConversionAtSFunctionI[19];
  real32_T leadobs[8];                 // '<S16>/Lead Localisation'
  real32_T corners2[8];
  char_T b_zeroDelimTopic[20];
  char_T b_zeroDelimTopic_c[19];
  char_T b_zeroDelimTopic_k[19];
  real32_T x[3];
  int32_T iidx[3];
  real_T d;
  real_T xc1i_idx_0_tmp_tmp;
  real_T b_r;
  real_T x_c;
  real32_T s[2];
  real32_T r_b[2];
  real32_T c_data[2];
  real32_T e_Data[2];
  int64_T b_value;
  uint64_T seqctr;                     // '<S31>/Data Type Conversion'
  uint64_T seqctr_j;                   // '<S23>/Data Type Conversion'
  uint32_T DataTypeConversion2[8];     // '<S31>/Data Type Conversion2'
  uint32_T DataTypeConversion2_c[8];   // '<S23>/Data Type Conversion2'
  int32_T mbrt_gettime_ext[2];         // '<S31>/mbrt_gettime_ext'
  int32_T mbrt_gettime_ext_l[2];       // '<S23>/mbrt_gettime_ext'
  uint8_T uint32Array[8];              // '<S25>/MATLAB Function'
  uint32_T u32[2];
  real32_T xe;
  real32_T dist;
  real32_T q;
  real32_T c;
  real32_T c_p;
  real32_T c_c;
  real32_T c_f;
  int32_T b_id;
  int32_T i;
  int32_T partialTrueCount;
  int32_T e_dim1;
  int32_T i_g;
  int32_T k;
  int32_T i0_ub;
  int32_T k0_ub;
  int32_T j1;
  int32_T N2;
  int32_T k0;
  int32_T K2;
  int32_T i0;
  int32_T i_g1;
  int32_T i_m;
  int32_T j;
  int32_T idxA;
  int32_T idxB;
  int32_T idxC;
  int32_T idxA_n;
  int32_T idxB_p;
  uint32_T u;
};

// Block states (default storage) for system '<Root>'
struct DW_c46_race_obsaction_T {
  c_rl_codegen_policy_rlContinu_T policy;// '<S11>/PolicyWrapper'
  ros_slros2_internal_block_Get_T obj; // '<Root>/Get Parameter'
  rl_codegen_model_DLNetworkMod_T gobj_1;// '<S11>/PolicyWrapper'
  ros_slros2_internal_block_Pub_T obj_g;// '<S22>/SinkBlock'
  ros_slros2_internal_block_Sub_T obj_d;// '<S37>/SourceBlock'
  ros_slros2_internal_block_Sub_T obj_i;// '<S28>/SourceBlock'
  real32_T UnitDelay3_DSTATE[2];       // '<S12>/Unit Delay3'
  real32_T UnitDelay2_DSTATE[2];       // '<S12>/Unit Delay2'
  real32_T UnitDelay1_DSTATE[2];       // '<S12>/Unit Delay1'
  uint32_T state[625];                 // '<S11>/PolicyWrapper'
  boolean_T UnitDelay_DSTATE;          // '<S35>/Unit Delay'
  boolean_T UnitDelay_DSTATE_n;        // '<S27>/Unit Delay'
  boolean_T policy_not_empty;          // '<S11>/PolicyWrapper'
};

// Invariant block signals (default storage)
struct ConstB_c46_race_obsaction_T {
  uint32_T Width;                      // '<S29>/Width'
  uint32_T Width_n;                    // '<S20>/Width'
};

// External inputs (root inport signals with default storage)
struct ExtU_c46_race_obsaction_T {
  DRIVEMANEUVER maneuver;              // '<Root>/maneuver'
  CAROBS carobslist[4];                // '<Root>/carobslist'
};

// External outputs (root outports fed by signals with default storage)
struct ExtY_c46_race_obsaction_T {
  boolean_T default_j;                 // '<Root>/default'
  CARINPUTS carinputs;                 // '<Root>/carinputs'
};

// Parameters (default storage)
struct P_c46_race_obsaction_T_ {
  CHECKPOINTSEQUENCEMSG P_cpseq;       // Variable: P_cpseq
                                          //  Referenced by:
                                          //    '<S5>/Constant'
                                          //    '<S35>/Constant'
                                          //    '<S18>/Constant3'

  real_T P_p_c_1;                      // Variable: P_p_c_1
                                          //  Referenced by: '<S16>/Lead Localisation'

  real_T P_p_c_2;                      // Variable: P_p_c_2
                                          //  Referenced by: '<S16>/Lead Localisation'

  real_T P_p_k;                        // Variable: P_p_k
                                          //  Referenced by: '<S16>/Lead Localisation'

  real_T P_p_rear_1;                   // Variable: P_p_rear_1
                                          //  Referenced by: '<S16>/Lead Localisation'

  real_T P_p_un_max;                   // Variable: P_p_un_max
                                          //  Referenced by: '<S16>/Lead Localisation'

  real_T P_width;                      // Variable: P_width
                                          //  Referenced by: '<S16>/Lead Localisation'

  real32_T P_c_deltan_max;             // Variable: P_c_deltan_max
                                          //  Referenced by:
                                          //    '<S5>/Gain2'
                                          //    '<S5>/Saturation1'

  real32_T P_c_ey_crash;               // Variable: P_c_ey_crash
                                          //  Referenced by: '<S9>/CrashDetection'

  real32_T P_c_ey_done;                // Variable: P_c_ey_done
                                          //  Referenced by: '<S9>/CrashDetection'

  real32_T P_c_lead_range;             // Variable: P_c_lead_range
                                          //  Referenced by: '<S16>/Lead Localisation'

  real32_T P_c_un_max;                 // Variable: P_c_un_max
                                          //  Referenced by:
                                          //    '<S5>/Gain1'
                                          //    '<S5>/Saturation'

  uint8_T CarInputsCmdForward;         // Variable: CarInputsCmdForward
                                          //  Referenced by: '<S5>/Constant2'

  uint8_T CarInputsCmdHalt;            // Variable: CarInputsCmdHalt
                                          //  Referenced by: '<S18>/Constant'

  SL_Bus_mbmadmsgs_DriveManeuver Out1_Y0;// Computed Parameter: Out1_Y0
                                            //  Referenced by: '<S38>/Out1'

  SL_Bus_mbmadmsgs_DriveManeuver Constant_Value;// Computed Parameter: Constant_Value
                                                   //  Referenced by: '<S37>/Constant'

  SL_Bus_mbmadmsgs_CarObsList Out1_Y0_f;// Computed Parameter: Out1_Y0_f
                                           //  Referenced by: '<S30>/Out1'

  SL_Bus_mbmadmsgs_CarObsList Constant_Value_k;// Computed Parameter: Constant_Value_k
                                                  //  Referenced by: '<S28>/Constant'

  SL_Bus_mbmadmsgs_CarInputs Constant_Value_kq;// Computed Parameter: Constant_Value_kq
                                                  //  Referenced by: '<S21>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_a;// Computed Parameter: Constant_Value_a
                                                   //  Referenced by: '<S24>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_f;// Computed Parameter: Constant_Value_f
                                                   //  Referenced by: '<S32>/Constant'

  uint64_T Constant_Value_l;           // Expression: P_cur_cpid
                                          //  Referenced by: '<S23>/Constant'

  uint64_T Constant1_Value;            // Expression: P_cur_cpid
                                          //  Referenced by: '<S23>/Constant1'

  uint64_T Constant1_Value_l;          // Expression: P_cur_cpid
                                          //  Referenced by: '<S20>/Constant1'

  uint64_T Constant_Value_j;           // Expression: P_cur_cpid
                                          //  Referenced by: '<S31>/Constant'

  uint64_T Constant1_Value_e;          // Expression: P_cur_cpid
                                          //  Referenced by: '<S31>/Constant1'

  uint64_T Constant1_Value_o;          // Expression: P_cur_cpid
                                          //  Referenced by: '<S29>/Constant1'

  real32_T Gain4_Gain;                 // Computed Parameter: Gain4_Gain
                                          //  Referenced by: '<S9>/Gain4'

  real32_T Gain3_Gain;                 // Computed Parameter: Gain3_Gain
                                          //  Referenced by: '<S9>/Gain3'

  real32_T Gain1_Gain;                 // Computed Parameter: Gain1_Gain
                                          //  Referenced by: '<S9>/Gain1'

  real32_T Gain_Gain;                  // Computed Parameter: Gain_Gain
                                          //  Referenced by: '<S9>/Gain'

  real32_T UnitDelay3_InitialCondition;
                              // Computed Parameter: UnitDelay3_InitialCondition
                                 //  Referenced by: '<S12>/Unit Delay3'

  real32_T UnitDelay2_InitialCondition;
                              // Computed Parameter: UnitDelay2_InitialCondition
                                 //  Referenced by: '<S12>/Unit Delay2'

  real32_T UnitDelay1_InitialCondition;
                              // Computed Parameter: UnitDelay1_InitialCondition
                                 //  Referenced by: '<S12>/Unit Delay1'

  real32_T Constant1_Value_f;          // Expression: single(0)
                                          //  Referenced by: '<S5>/Constant1'

  real32_T Switch_Threshold;           // Computed Parameter: Switch_Threshold
                                          //  Referenced by: '<S5>/Switch'

  real32_T Constant1_Value_n;          // Expression: single(0.0)
                                          //  Referenced by: '<S18>/Constant1'

  real32_T Constant2_Value;            // Expression: single(0.0)
                                          //  Referenced by: '<S18>/Constant2'

  uint32_T default_Value;              // Computed Parameter: default_Value
                                          //  Referenced by: '<S25>/default'

  uint32_T default_Value_i;            // Computed Parameter: default_Value_i
                                          //  Referenced by: '<S33>/default'

  boolean_T Constant_Value_a4;         // Expression: true
                                          //  Referenced by: '<S20>/Constant'

  boolean_T Constant_Value_kc;         // Expression: true
                                          //  Referenced by: '<S29>/Constant'

  boolean_T UnitDelay_InitialCondition;// Expression: false
                                          //  Referenced by: '<S35>/Unit Delay'

  boolean_T UnitDelay_InitialCondition_g;// Expression: false
                                            //  Referenced by: '<S27>/Unit Delay'

  boolean_T Constant_Value_fm;         // Expression: true
                                          //  Referenced by: '<Root>/Constant'

  uint8_T Bias_Bias;                   // Computed Parameter: Bias_Bias
                                          //  Referenced by: '<S16>/Bias'

  uint8_T channel_Value;               // Expression: uint8(0)
                                          //  Referenced by: '<S18>/channel'

  uint8_T channel_Value_h;             // Expression: uint8(0)
                                          //  Referenced by: '<S27>/channel'

};

// Real-time Model Data Structure
struct tag_RTM_c46_race_obsaction_T {
  const char_T * volatile errorStatus;
  const char_T* getErrorStatus() const;
  void setErrorStatus(const char_T* const volatile aErrorStatus);
};

extern const ConstB_c46_race_obsaction_T c46_race_obsaction_ConstB;// constant block i/o 

// Class declaration for model c46_race_obsaction
class c46_race_obsaction
{
  // public data and function members
 public:
  // Real-Time Model get method
  RT_MODEL_c46_race_obsaction_T * getRTM();

  // Root inports set method
  void setExternalInputs(const ExtU_c46_race_obsaction_T
    *pExtU_c46_race_obsaction_T)
  {
    c46_race_obsaction_U = *pExtU_c46_race_obsaction_T;
  }

  // Root outports get method
  const ExtY_c46_race_obsaction_T &getExternalOutputs() const
  {
    return c46_race_obsaction_Y;
  }

  // model initialize function
  void initialize();

  // model step function
  void step();

  // model terminate function
  void terminate();

  // Constructor
  c46_race_obsaction();

  // Destructor
  ~c46_race_obsaction();

  // private data and function members
 private:
  // External inputs
  ExtU_c46_race_obsaction_T c46_race_obsaction_U;

  // External outputs
  ExtY_c46_race_obsaction_T c46_race_obsaction_Y;

  // Block signals
  B_c46_race_obsaction_T c46_race_obsaction_B;

  // Block states
  DW_c46_race_obsaction_T c46_race_obsaction_DW;

  // Tunable parameters
  static P_c46_race_obsaction_T c46_race_obsaction_P;

  // private member function(s) for subsystem '<S25>/MATLAB Function'
  static void c46_race_obsacti_MATLABFunction(uint8_T rtu_elem1, uint8_T
    rtu_elem2, uint32_T rtu_elem3, uint8_T rty_uint32Array[8]);

  // private member function(s) for subsystem '<Root>'
  void c46_race_obsaction_sort(real32_T x[3], int32_T idx[3]);
  void microKernel9732121457739723651(int32_T K, const real32_T *A, int32_T LDA,
    const real32_T *B, real32_T *C);
  void macroKernel10549753029057600329(int32_T M, int32_T K, int32_T N, const
    real32_T *A, int32_T LDA, const real32_T *B, int32_T LDB, real32_T *C,
    int32_T LDC);
  void matrixMultiply10549753029057600(int32_T M, int32_T K, int32_T N, int32_T
    blockSizeM, int32_T blockSizeK, int32_T blockSizeN, const real32_T *A, const
    real32_T *B, real32_T *C);
  void c46_r_SoftplusLayerBase_predict(real32_T X_Data[2]);
  void c46_race_obsaction_predict(const real32_T inputsT_0_f1[19], real32_T
    outputs_0_f1[2], real32_T outputs_1_f1[2]);
  void c46_race__genrand_uint32_vector(uint32_T mt[625], uint32_T u[2]);
  real_T c46_race_obsaction_genrandu(uint32_T mt[625]);
  void c46_race_obsaction_randn(real32_T r[2]);
  void c46_race_ob_Publisher_setupImpl(const ros_slros2_internal_block_Pub_T
    *obj);
  void c46_race_o_Subscriber_setupImpl(const ros_slros2_internal_block_Sub_T
    *obj);
  void c46_race_Subscriber_setupImpl_d(const ros_slros2_internal_block_Sub_T
    *obj);

  // Real-Time Model
  RT_MODEL_c46_race_obsaction_T c46_race_obsaction_M;
};

extern volatile boolean_T stopRequested;
extern volatile boolean_T runModel;

//-
//  These blocks were eliminated from the model due to optimizations:
//
//  Block '<S5>/Bus Creator1' : Unused code path elimination
//  Block '<S5>/Constant3' : Unused code path elimination
//  Block '<S5>/Constant4' : Unused code path elimination
//  Block '<S5>/Constant5' : Unused code path elimination
//  Block '<S9>/Gain2' : Unused code path elimination
//  Block '<S9>/Logical Operator' : Unused code path elimination
//  Block '<Root>/Rate Transition' : Unused code path elimination
//  Block '<S23>/Data Type Conversion1' : Eliminate redundant data type conversion
//  Block '<S23>/Data Type Conversion4' : Eliminate redundant data type conversion
//  Block '<S31>/Data Type Conversion1' : Eliminate redundant data type conversion
//  Block '<S31>/Data Type Conversion4' : Eliminate redundant data type conversion


//-
//  The generated code includes comments that allow you to trace directly
//  back to the appropriate location in the model.  The basic format
//  is <system>/block_name, where system is the system number (uniquely
//  assigned by Simulink) and block_name is the name of the block.
//
//  Use the MATLAB hilite_system command to trace the generated code back
//  to the model.  For example,
//
//  hilite_system('<S3>')    - opens system 3
//  hilite_system('<S3>/Kp') - opens and selects block Kp which resides in S3
//
//  Here is the system hierarchy for this model
//
//  '<Root>' : 'c46_race_obsaction'
//  '<S1>'   : 'c46_race_obsaction/Motion Control and carinputs msg'
//  '<S2>'   : 'c46_race_obsaction/Receive carobs'
//  '<S3>'   : 'c46_race_obsaction/Receive maneuver'
//  '<S4>'   : 'c46_race_obsaction/Variant Display Maneuver'
//  '<S5>'   : 'c46_race_obsaction/Motion Control and carinputs msg/Motion Control Pi Act Delay SAC'
//  '<S6>'   : 'c46_race_obsaction/Motion Control and carinputs msg/Send carinputs'
//  '<S7>'   : 'c46_race_obsaction/Motion Control and carinputs msg/Motion Control Pi Act Delay SAC/Control'
//  '<S8>'   : 'c46_race_obsaction/Motion Control and carinputs msg/Motion Control Pi Act Delay SAC/Control/Agent'
//  '<S9>'   : 'c46_race_obsaction/Motion Control and carinputs msg/Motion Control Pi Act Delay SAC/Control/Obs'
//  '<S10>'  : 'c46_race_obsaction/Motion Control and carinputs msg/Motion Control Pi Act Delay SAC/Control/Agent/Policy'
//  '<S11>'  : 'c46_race_obsaction/Motion Control and carinputs msg/Motion Control Pi Act Delay SAC/Control/Agent/Policy/Policy'
//  '<S12>'  : 'c46_race_obsaction/Motion Control and carinputs msg/Motion Control Pi Act Delay SAC/Control/Agent/Policy/delay action'
//  '<S13>'  : 'c46_race_obsaction/Motion Control and carinputs msg/Motion Control Pi Act Delay SAC/Control/Agent/Policy/Policy/PolicyWrapper'
//  '<S14>'  : 'c46_race_obsaction/Motion Control and carinputs msg/Motion Control Pi Act Delay SAC/Control/Obs/CrashDetection'
//  '<S15>'  : 'c46_race_obsaction/Motion Control and carinputs msg/Motion Control Pi Act Delay SAC/Control/Obs/Normalize Arclength'
//  '<S16>'  : 'c46_race_obsaction/Motion Control and carinputs msg/Motion Control Pi Act Delay SAC/Control/Obs/Obs Leading Car'
//  '<S17>'  : 'c46_race_obsaction/Motion Control and carinputs msg/Motion Control Pi Act Delay SAC/Control/Obs/Obs Leading Car/Lead Localisation'
//  '<S18>'  : 'c46_race_obsaction/Motion Control and carinputs msg/Send carinputs/ROS2'
//  '<S19>'  : 'c46_race_obsaction/Motion Control and carinputs msg/Send carinputs/ROS2/ROS2 Publish'
//  '<S20>'  : 'c46_race_obsaction/Motion Control and carinputs msg/Send carinputs/ROS2/mbrt_ros2_cpupdate1'
//  '<S21>'  : 'c46_race_obsaction/Motion Control and carinputs msg/Send carinputs/ROS2/ROS2 Publish/Blank Message'
//  '<S22>'  : 'c46_race_obsaction/Motion Control and carinputs msg/Send carinputs/ROS2/ROS2 Publish/Publish'
//  '<S23>'  : 'c46_race_obsaction/Motion Control and carinputs msg/Send carinputs/ROS2/mbrt_ros2_cpupdate1/mbrt_ros2_checkpoint'
//  '<S24>'  : 'c46_race_obsaction/Motion Control and carinputs msg/Send carinputs/ROS2/mbrt_ros2_cpupdate1/mbrt_ros2_checkpoint/Blank Message'
//  '<S25>'  : 'c46_race_obsaction/Motion Control and carinputs msg/Send carinputs/ROS2/mbrt_ros2_cpupdate1/mbrt_ros2_checkpoint/Subsystem'
//  '<S26>'  : 'c46_race_obsaction/Motion Control and carinputs msg/Send carinputs/ROS2/mbrt_ros2_cpupdate1/mbrt_ros2_checkpoint/Subsystem/MATLAB Function'
//  '<S27>'  : 'c46_race_obsaction/Receive carobs/ROS2'
//  '<S28>'  : 'c46_race_obsaction/Receive carobs/ROS2/Subscribe1'
//  '<S29>'  : 'c46_race_obsaction/Receive carobs/ROS2/mbrt_ros2_cpupdate'
//  '<S30>'  : 'c46_race_obsaction/Receive carobs/ROS2/Subscribe1/Enabled Subsystem'
//  '<S31>'  : 'c46_race_obsaction/Receive carobs/ROS2/mbrt_ros2_cpupdate/mbrt_ros2_checkpoint'
//  '<S32>'  : 'c46_race_obsaction/Receive carobs/ROS2/mbrt_ros2_cpupdate/mbrt_ros2_checkpoint/Blank Message'
//  '<S33>'  : 'c46_race_obsaction/Receive carobs/ROS2/mbrt_ros2_cpupdate/mbrt_ros2_checkpoint/Subsystem'
//  '<S34>'  : 'c46_race_obsaction/Receive carobs/ROS2/mbrt_ros2_cpupdate/mbrt_ros2_checkpoint/Subsystem/MATLAB Function'
//  '<S35>'  : 'c46_race_obsaction/Receive maneuver/ROS2'
//  '<S36>'  : 'c46_race_obsaction/Receive maneuver/ROS2/MATLAB Function'
//  '<S37>'  : 'c46_race_obsaction/Receive maneuver/ROS2/Subscribe'
//  '<S38>'  : 'c46_race_obsaction/Receive maneuver/ROS2/Subscribe/Enabled Subsystem'
//  '<S39>'  : 'c46_race_obsaction/Variant Display Maneuver/None'

#endif                                 // c46_race_obsaction_h_

//
// File trailer for generated code.
//
// [EOF]
//
