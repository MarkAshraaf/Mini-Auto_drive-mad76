//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: c42_race_locate.h
//
// Code generated for Simulink model 'c42_race_locate'.
//
// Model version                  : 8.33
// Simulink Coder version         : 25.1 (R2025a) 21-Nov-2024
// C/C++ source code generated on : Wed Jun 11 16:13:19 2025
//
// Target selection: ert.tlc
// Embedded hardware selection: Intel->x86-64 (Linux 64)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#ifndef c42_race_locate_h_
#define c42_race_locate_h_
#include <time.h>
#include <cstdlib>
#include "rtwtypes.h"
#include "slros2_initialize.h"
#include "c42_race_locate_types.h"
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
struct B_c42_race_locate_T {
  SL_Bus_mbmadmsgs_DriveManeuver r;
  SL_Bus_mbmadmsgs_CarObsList In1_o;   // '<S29>/In1'
  SL_Bus_mbmadmsgs_CarObsList rtb_SourceBlock_o2_f_m;
  SL_Bus_mbmadmsgs_CarInputs BusAssignment;// '<S18>/Bus Assignment'
  SL_Bus_mbsafemsgs_CheckpointSequence BusAssignment_b;// '<S28>/Bus Assignment' 
  SL_Bus_mbsafemsgs_Checkpoint Assignment[23];// '<S30>/Assignment'
  real32_T outT_f5_0_f1[512];
  real32_T outT_f3_0_f1[256];
  real32_T outT_f7_0_f1[128];
  real32_T outT_f11_0_f1[128];
  real32_T outT_f13_0_f1[128];
  SL_Bus_mbsafemsgs_Checkpoint Selector;// '<S22>/Selector'
  cell_wrap_15_c42_race_locate_T observations;
  real32_T TmpSignalConversionAtSFunctionI[13];
  real32_T leadobs[8];                 // '<S15>/Lead Localisation'
  real32_T x[3];
  int32_T iidx[3];
  real_T d;
  real32_T s[2];
  real32_T r_c[2];
  real32_T c_data[2];
  real32_T e_Data[2];
  int64_T b_value;
  uint64_T seqctr;                     // '<S30>/Data Type Conversion'
  uint64_T seqctr_j;                   // '<S22>/Data Type Conversion'
  uint32_T DataTypeConversion2[8];     // '<S30>/Data Type Conversion2'
  uint32_T DataTypeConversion2_c[8];   // '<S22>/Data Type Conversion2'
  int32_T mbrt_gettime_ext[2];         // '<S30>/mbrt_gettime_ext'
  int32_T mbrt_gettime_ext_l[2];       // '<S22>/mbrt_gettime_ext'
  uint8_T uint32Array[8];              // '<S24>/MATLAB Function'
  real32_T xe;
  real32_T dist;
  real32_T q;
  int32_T b_id;
  int32_T i;
  int32_T partialTrueCount;
  int32_T dim1;
  int32_T i_k;
  int32_T k;
  int32_T i0_ub;
  int32_T k0_ub;
  int32_T j1;
  int32_T N2;
  int32_T k0;
  int32_T K2;
  int32_T i0;
  int32_T i_c;
  int32_T i_b;
  int32_T j;
  int32_T idxA;
  int32_T idxB;
  int32_T idxC;
  int32_T idxA_p;
  int32_T idxB_c;
  int32_T k_f;
  uint32_T u;
  uint8_T idlist[3];
  boolean_T b_varargout_1;
  boolean_T b_varargout_1_g;
};

// Block states (default storage) for system '<Root>'
struct DW_c42_race_locate_T {
  c_rl_codegen_policy_rlContinu_T policy;// '<S11>/PolicyWrapper'
  ros_slros2_internal_block_Get_T obj; // '<Root>/Get Parameter'
  rl_codegen_model_DLNetworkMod_T gobj_1;// '<S11>/PolicyWrapper'
  ros_slros2_internal_block_Pub_T obj_g;// '<S21>/SinkBlock'
  ros_slros2_internal_block_Sub_T obj_d;// '<S36>/SourceBlock'
  ros_slros2_internal_block_Sub_T obj_i;// '<S27>/SourceBlock'
  uint32_T state[625];                 // '<S11>/PolicyWrapper'
  boolean_T UnitDelay_DSTATE;          // '<S34>/Unit Delay'
  boolean_T UnitDelay_DSTATE_n;        // '<S26>/Unit Delay'
  boolean_T policy_not_empty;          // '<S11>/PolicyWrapper'
};

// Invariant block signals (default storage)
struct ConstB_c42_race_locate_T {
  uint32_T Width;                      // '<S28>/Width'
  uint32_T Width_n;                    // '<S19>/Width'
};

// External inputs (root inport signals with default storage)
struct ExtU_c42_race_locate_T {
  DRIVEMANEUVER maneuver;              // '<Root>/maneuver'
  CAROBS carobslist[4];                // '<Root>/carobslist'
};

// External outputs (root outports fed by signals with default storage)
struct ExtY_c42_race_locate_T {
  boolean_T default_j;                 // '<Root>/default'
  CARINPUTS carinputs;                 // '<Root>/carinputs'
};

// Parameters (default storage)
struct P_c42_race_locate_T_ {
  CHECKPOINTSEQUENCEMSG P_cpseq;       // Variable: P_cpseq
                                          //  Referenced by:
                                          //    '<S5>/Constant'
                                          //    '<S34>/Constant'
                                          //    '<S17>/Constant3'

  real_T P_p_c_1;                      // Variable: P_p_c_1
                                          //  Referenced by: '<S15>/Lead Localisation'

  real_T P_p_c_2;                      // Variable: P_p_c_2
                                          //  Referenced by: '<S15>/Lead Localisation'

  real_T P_p_k;                        // Variable: P_p_k
                                          //  Referenced by: '<S15>/Lead Localisation'

  real_T P_p_rear_1;                   // Variable: P_p_rear_1
                                          //  Referenced by: '<S15>/Lead Localisation'

  real_T P_p_un_max;                   // Variable: P_p_un_max
                                          //  Referenced by: '<S15>/Lead Localisation'

  real32_T P_c_deltan_max;             // Variable: P_c_deltan_max
                                          //  Referenced by:
                                          //    '<S5>/Gain2'
                                          //    '<S5>/Saturation1'

  real32_T P_c_ey_crash;               // Variable: P_c_ey_crash
                                          //  Referenced by: '<S9>/CrashDetection'

  real32_T P_c_ey_done;                // Variable: P_c_ey_done
                                          //  Referenced by: '<S9>/CrashDetection'

  real32_T P_c_lead_range;             // Variable: P_c_lead_range
                                          //  Referenced by: '<S15>/Lead Localisation'

  real32_T P_c_un_max;                 // Variable: P_c_un_max
                                          //  Referenced by:
                                          //    '<S5>/Gain1'
                                          //    '<S5>/Saturation'

  uint8_T CarInputsCmdForward;         // Variable: CarInputsCmdForward
                                          //  Referenced by: '<S5>/Constant2'

  uint8_T CarInputsCmdHalt;            // Variable: CarInputsCmdHalt
                                          //  Referenced by: '<S17>/Constant'

  SL_Bus_mbmadmsgs_DriveManeuver Out1_Y0;// Computed Parameter: Out1_Y0
                                            //  Referenced by: '<S37>/Out1'

  SL_Bus_mbmadmsgs_DriveManeuver Constant_Value;// Computed Parameter: Constant_Value
                                                   //  Referenced by: '<S36>/Constant'

  SL_Bus_mbmadmsgs_CarObsList Out1_Y0_f;// Computed Parameter: Out1_Y0_f
                                           //  Referenced by: '<S29>/Out1'

  SL_Bus_mbmadmsgs_CarObsList Constant_Value_k;// Computed Parameter: Constant_Value_k
                                                  //  Referenced by: '<S27>/Constant'

  SL_Bus_mbmadmsgs_CarInputs Constant_Value_kq;// Computed Parameter: Constant_Value_kq
                                                  //  Referenced by: '<S20>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_a;// Computed Parameter: Constant_Value_a
                                                   //  Referenced by: '<S23>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_f;// Computed Parameter: Constant_Value_f
                                                   //  Referenced by: '<S31>/Constant'

  uint64_T Constant_Value_l;           // Expression: P_cur_cpid
                                          //  Referenced by: '<S22>/Constant'

  uint64_T Constant1_Value;            // Expression: P_cur_cpid
                                          //  Referenced by: '<S22>/Constant1'

  uint64_T Constant1_Value_l;          // Expression: P_cur_cpid
                                          //  Referenced by: '<S19>/Constant1'

  uint64_T Constant_Value_j;           // Expression: P_cur_cpid
                                          //  Referenced by: '<S30>/Constant'

  uint64_T Constant1_Value_e;          // Expression: P_cur_cpid
                                          //  Referenced by: '<S30>/Constant1'

  uint64_T Constant1_Value_o;          // Expression: P_cur_cpid
                                          //  Referenced by: '<S28>/Constant1'

  real32_T Gain4_Gain;                 // Computed Parameter: Gain4_Gain
                                          //  Referenced by: '<S9>/Gain4'

  real32_T Gain3_Gain;                 // Computed Parameter: Gain3_Gain
                                          //  Referenced by: '<S9>/Gain3'

  real32_T Gain1_Gain;                 // Computed Parameter: Gain1_Gain
                                          //  Referenced by: '<S9>/Gain1'

  real32_T Gain_Gain;                  // Computed Parameter: Gain_Gain
                                          //  Referenced by: '<S9>/Gain'

  real32_T Constant1_Value_n;          // Expression: single(0)
                                          //  Referenced by: '<S5>/Constant1'

  real32_T Switch_Threshold;           // Computed Parameter: Switch_Threshold
                                          //  Referenced by: '<S5>/Switch'

  real32_T Constant1_Value_n4;         // Expression: single(0.0)
                                          //  Referenced by: '<S17>/Constant1'

  real32_T Constant2_Value;            // Expression: single(0.0)
                                          //  Referenced by: '<S17>/Constant2'

  uint32_T default_Value;              // Computed Parameter: default_Value
                                          //  Referenced by: '<S24>/default'

  uint32_T default_Value_i;            // Computed Parameter: default_Value_i
                                          //  Referenced by: '<S32>/default'

  boolean_T Constant_Value_a4;         // Expression: true
                                          //  Referenced by: '<S19>/Constant'

  boolean_T Constant_Value_kc;         // Expression: true
                                          //  Referenced by: '<S28>/Constant'

  boolean_T UnitDelay_InitialCondition;// Expression: false
                                          //  Referenced by: '<S34>/Unit Delay'

  boolean_T UnitDelay_InitialCondition_g;// Expression: false
                                            //  Referenced by: '<S26>/Unit Delay'

  boolean_T Constant_Value_fm;         // Expression: true
                                          //  Referenced by: '<Root>/Constant'

  uint8_T Bias_Bias;                   // Computed Parameter: Bias_Bias
                                          //  Referenced by: '<S15>/Bias'

  uint8_T channel_Value;               // Expression: uint8(0)
                                          //  Referenced by: '<S17>/channel'

  uint8_T channel_Value_h;             // Expression: uint8(0)
                                          //  Referenced by: '<S26>/channel'

};

// Real-time Model Data Structure
struct tag_RTM_c42_race_locate_T {
  const char_T * volatile errorStatus;
  const char_T* getErrorStatus() const;
  void setErrorStatus(const char_T* const volatile aErrorStatus);
};

extern const ConstB_c42_race_locate_T c42_race_locate_ConstB;// constant block i/o 

// Class declaration for model c42_race_locate
class c42_race_locate
{
  // public data and function members
 public:
  // Real-Time Model get method
  RT_MODEL_c42_race_locate_T * getRTM();

  // Root inports set method
  void setExternalInputs(const ExtU_c42_race_locate_T *pExtU_c42_race_locate_T)
  {
    c42_race_locate_U = *pExtU_c42_race_locate_T;
  }

  // Root outports get method
  const ExtY_c42_race_locate_T &getExternalOutputs() const
  {
    return c42_race_locate_Y;
  }

  // model initialize function
  void initialize();

  // model step function
  void step();

  // model terminate function
  void terminate();

  // Constructor
  c42_race_locate();

  // Destructor
  ~c42_race_locate();

  // private data and function members
 private:
  // External inputs
  ExtU_c42_race_locate_T c42_race_locate_U;

  // External outputs
  ExtY_c42_race_locate_T c42_race_locate_Y;

  // Block signals
  B_c42_race_locate_T c42_race_locate_B;

  // Block states
  DW_c42_race_locate_T c42_race_locate_DW;

  // Tunable parameters
  static P_c42_race_locate_T c42_race_locate_P;

  // private member function(s) for subsystem '<S24>/MATLAB Function'
  static void c42_race_locate_MATLABFunction(uint8_T rtu_elem1, uint8_T
    rtu_elem2, uint32_T rtu_elem3, uint8_T rty_uint32Array[8]);

  // private member function(s) for subsystem '<Root>'
  void c42_race_locate_sort(real32_T x[3], int32_T idx[3]);
  void microKernel9481131963561482894(int32_T K, const real32_T *A, int32_T LDA,
    const real32_T *B, real32_T *C);
  void macroKernel4922504248257431141(int32_T M, int32_T K, int32_T N, const
    real32_T *A, int32_T LDA, const real32_T *B, int32_T LDB, real32_T *C,
    int32_T LDC);
  void matrixMultiply49225042482574311(int32_T M, int32_T K, int32_T N, int32_T
    blockSizeM, int32_T blockSizeK, int32_T blockSizeN, const real32_T *A, const
    real32_T *B, real32_T *C);
  void c42_r_SoftplusLayerBase_predict(real32_T X_Data[2]);
  void c42_race_locate_predict(const real32_T inputsT_0_f1[13], real32_T
    outputs_0_f1[2], real32_T outputs_1_f1[2]);
  void c42_race__genrand_uint32_vector(uint32_T mt[625], uint32_T u[2]);
  real_T c42_race_locate_genrandu(uint32_T mt[625]);
  void c42_race_locate_randn(real32_T r[2]);
  void c42_race_lo_Publisher_setupImpl(const ros_slros2_internal_block_Pub_T
    *obj);
  void c42_race_l_Subscriber_setupImpl(const ros_slros2_internal_block_Sub_T
    *obj);
  void c42_race_Subscriber_setupImpl_b(const ros_slros2_internal_block_Sub_T
    *obj);

  // Real-Time Model
  RT_MODEL_c42_race_locate_T c42_race_locate_M;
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
//  Block '<S22>/Data Type Conversion1' : Eliminate redundant data type conversion
//  Block '<S22>/Data Type Conversion4' : Eliminate redundant data type conversion
//  Block '<S30>/Data Type Conversion1' : Eliminate redundant data type conversion
//  Block '<S30>/Data Type Conversion4' : Eliminate redundant data type conversion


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
//  '<Root>' : 'c42_race_locate'
//  '<S1>'   : 'c42_race_locate/Motion Control and carinputs msg'
//  '<S2>'   : 'c42_race_locate/Receive carobs'
//  '<S3>'   : 'c42_race_locate/Receive maneuver'
//  '<S4>'   : 'c42_race_locate/Variant Display Maneuver'
//  '<S5>'   : 'c42_race_locate/Motion Control and carinputs msg/Motion Control Pi Obs SAC'
//  '<S6>'   : 'c42_race_locate/Motion Control and carinputs msg/Send carinputs'
//  '<S7>'   : 'c42_race_locate/Motion Control and carinputs msg/Motion Control Pi Obs SAC/Control'
//  '<S8>'   : 'c42_race_locate/Motion Control and carinputs msg/Motion Control Pi Obs SAC/Control/Agent'
//  '<S9>'   : 'c42_race_locate/Motion Control and carinputs msg/Motion Control Pi Obs SAC/Control/Obs'
//  '<S10>'  : 'c42_race_locate/Motion Control and carinputs msg/Motion Control Pi Obs SAC/Control/Agent/Policy'
//  '<S11>'  : 'c42_race_locate/Motion Control and carinputs msg/Motion Control Pi Obs SAC/Control/Agent/Policy/Policy'
//  '<S12>'  : 'c42_race_locate/Motion Control and carinputs msg/Motion Control Pi Obs SAC/Control/Agent/Policy/Policy/PolicyWrapper'
//  '<S13>'  : 'c42_race_locate/Motion Control and carinputs msg/Motion Control Pi Obs SAC/Control/Obs/CrashDetection'
//  '<S14>'  : 'c42_race_locate/Motion Control and carinputs msg/Motion Control Pi Obs SAC/Control/Obs/Normalize Arclength'
//  '<S15>'  : 'c42_race_locate/Motion Control and carinputs msg/Motion Control Pi Obs SAC/Control/Obs/Obs Leading Car'
//  '<S16>'  : 'c42_race_locate/Motion Control and carinputs msg/Motion Control Pi Obs SAC/Control/Obs/Obs Leading Car/Lead Localisation'
//  '<S17>'  : 'c42_race_locate/Motion Control and carinputs msg/Send carinputs/ROS2'
//  '<S18>'  : 'c42_race_locate/Motion Control and carinputs msg/Send carinputs/ROS2/ROS2 Publish'
//  '<S19>'  : 'c42_race_locate/Motion Control and carinputs msg/Send carinputs/ROS2/mbrt_ros2_cpupdate1'
//  '<S20>'  : 'c42_race_locate/Motion Control and carinputs msg/Send carinputs/ROS2/ROS2 Publish/Blank Message'
//  '<S21>'  : 'c42_race_locate/Motion Control and carinputs msg/Send carinputs/ROS2/ROS2 Publish/Publish'
//  '<S22>'  : 'c42_race_locate/Motion Control and carinputs msg/Send carinputs/ROS2/mbrt_ros2_cpupdate1/mbrt_ros2_checkpoint'
//  '<S23>'  : 'c42_race_locate/Motion Control and carinputs msg/Send carinputs/ROS2/mbrt_ros2_cpupdate1/mbrt_ros2_checkpoint/Blank Message'
//  '<S24>'  : 'c42_race_locate/Motion Control and carinputs msg/Send carinputs/ROS2/mbrt_ros2_cpupdate1/mbrt_ros2_checkpoint/Subsystem'
//  '<S25>'  : 'c42_race_locate/Motion Control and carinputs msg/Send carinputs/ROS2/mbrt_ros2_cpupdate1/mbrt_ros2_checkpoint/Subsystem/MATLAB Function'
//  '<S26>'  : 'c42_race_locate/Receive carobs/ROS2'
//  '<S27>'  : 'c42_race_locate/Receive carobs/ROS2/Subscribe1'
//  '<S28>'  : 'c42_race_locate/Receive carobs/ROS2/mbrt_ros2_cpupdate'
//  '<S29>'  : 'c42_race_locate/Receive carobs/ROS2/Subscribe1/Enabled Subsystem'
//  '<S30>'  : 'c42_race_locate/Receive carobs/ROS2/mbrt_ros2_cpupdate/mbrt_ros2_checkpoint'
//  '<S31>'  : 'c42_race_locate/Receive carobs/ROS2/mbrt_ros2_cpupdate/mbrt_ros2_checkpoint/Blank Message'
//  '<S32>'  : 'c42_race_locate/Receive carobs/ROS2/mbrt_ros2_cpupdate/mbrt_ros2_checkpoint/Subsystem'
//  '<S33>'  : 'c42_race_locate/Receive carobs/ROS2/mbrt_ros2_cpupdate/mbrt_ros2_checkpoint/Subsystem/MATLAB Function'
//  '<S34>'  : 'c42_race_locate/Receive maneuver/ROS2'
//  '<S35>'  : 'c42_race_locate/Receive maneuver/ROS2/MATLAB Function'
//  '<S36>'  : 'c42_race_locate/Receive maneuver/ROS2/Subscribe'
//  '<S37>'  : 'c42_race_locate/Receive maneuver/ROS2/Subscribe/Enabled Subsystem'
//  '<S38>'  : 'c42_race_locate/Variant Display Maneuver/None'

#endif                                 // c42_race_locate_h_

//
// File trailer for generated code.
//
// [EOF]
//
