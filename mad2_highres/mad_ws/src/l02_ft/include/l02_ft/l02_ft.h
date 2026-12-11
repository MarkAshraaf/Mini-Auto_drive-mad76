//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: l02_ft.h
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
#ifndef RTW_HEADER_l02_ft_h_
#define RTW_HEADER_l02_ft_h_
#include "rtwtypes.h"
#include "slros2_initialize.h"
#include "l02_ft_types.h"

extern "C"
{

#include "rt_nonfinite.h"

}

extern "C"
{

#include "rtGetNaN.h"

}

// Macros for accessing real-time model data structure
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

// Block signals (default storage)
struct B_l02_ft_T {
  SL_Bus_mbmadmsgs_CarOutputsList In1; // '<S19>/In1'
  SL_Bus_mbmadmsgs_CarOutputsList b_varargout_2;
  SL_Bus_mbmadmsgs_CarOutputsExtList BusAssignment;// '<S4>/Bus Assignment'
  SL_Bus_mbsafemsgs_Checkpoint BusAssignment_b;// '<S16>/Bus Assignment'
  CAROUTPUTSEXT BusCreator1;           // '<S3>/Bus Creator1'
  CAROUTPUTSEXT BusCreator1_d;         // '<S2>/Bus Creator1'
  real32_T IndexVector[7];
  char_T b_zeroDelimTopic[27];
  real32_T yext[5];                    // '<S3>/outputs'
  real_T Bias;                         // '<S3>/Bias'
};

// Block states (default storage) for system '<Root>'
struct DW_l02_ft_T {
  ros_slros2_internal_block_Pub_T obj; // '<S13>/SinkBlock'
  ros_slros2_internal_block_Sub_T obj_c;// '<S18>/SourceBlock'
  real_T Delay_DSTATE;                 // '<S3>/Delay'
  real_T Delay_DSTATE_e;               // '<S2>/Delay'
  real32_T SavitzkyGolay_states[6];    // '<S3>/Savitzky Golay'
  real32_T SavitzkyGolay1_states[6];   // '<S3>/Savitzky Golay1'
  real32_T SavitzkyGolay_states_l[6];  // '<S2>/Savitzky Golay'
  real32_T SavitzkyGolay1_states_g[6]; // '<S2>/Savitzky Golay1'
  uint8_T Counter_Count;               // '<S16>/Counter'
  uint8_T is_c3_l02_ft;                // '<S6>/CheckFirstROS2MsgRecv'
};

// Invariant block signals (default storage)
struct ConstB_l02_ft_T {
  uint32_T Width;                      // '<S14>/Width'
};

// External outputs (root outports fed by signals with default storage)
struct ExtY_l02_ft_T {
  boolean_T default_c;                 // '<Root>/default'
};

// Parameters (default storage)
struct P_l02_ft_T_ {
  real32_T P_vfilter[7];               // Variable: P_vfilter
                                          //  Referenced by:
                                          //    '<S2>/Constant2'
                                          //    '<S3>/Constant2'

  real32_T P_vfilter1[7];              // Variable: P_vfilter1
                                          //  Referenced by:
                                          //    '<S2>/Constant6'
                                          //    '<S3>/Constant6'

  real32_T P_vfilter2[7];              // Variable: P_vfilter2
                                          //  Referenced by:
                                          //    '<S2>/Constant5'
                                          //    '<S3>/Constant5'

  real32_T P_vfilter3[7];              // Variable: P_vfilter3
                                          //  Referenced by:
                                          //    '<S2>/Constant3'
                                          //    '<S3>/Constant3'

  real32_T P_vfilter4[7];              // Variable: P_vfilter4
                                          //  Referenced by:
                                          //    '<S2>/Constant4'
                                          //    '<S3>/Constant4'

  real32_T P_vfilter5[7];              // Variable: P_vfilter5
                                          //  Referenced by:
                                          //    '<S2>/Constant7'
                                          //    '<S3>/Constant7'

  real32_T P_vfilter6[7];              // Variable: P_vfilter6
                                          //  Referenced by:
                                          //    '<S2>/Constant8'
                                          //    '<S3>/Constant8'

  uint32_T P_car_cnt;                  // Variable: P_car_cnt
                                          //  Referenced by: '<S4>/Constant2'

  uint8_T Counter_InitialCount;        // Mask Parameter: Counter_InitialCount
                                          //  Referenced by: '<S16>/Counter'

  SL_Bus_mbmadmsgs_CarOutputsList Out1_Y0;// Computed Parameter: Out1_Y0
                                             //  Referenced by: '<S19>/Out1'

  SL_Bus_mbmadmsgs_CarOutputsList Constant_Value;// Computed Parameter: Constant_Value
                                                    //  Referenced by: '<S18>/Constant'

  SL_Bus_mbmadmsgs_CarOutputsExtList Constant_Value_e;// Computed Parameter: Constant_Value_e
                                                         //  Referenced by: '<S10>/Constant'

  SL_Bus_mbsafemsgs_CheckpointSequence Constant_Value_m;// Computed Parameter: Constant_Value_m
                                                           //  Referenced by: '<S15>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_p;// Computed Parameter: Constant_Value_p
                                                   //  Referenced by: '<S17>/Constant'

  SL_Bus_mbmadmsgs_CarOutputsExt Constant_Value_ej;// Computed Parameter: Constant_Value_ej
                                                      //  Referenced by: '<S11>/Constant'

  SL_Bus_mbmadmsgs_CarOutputsExt Constant_Value_ex;// Computed Parameter: Constant_Value_ex
                                                      //  Referenced by: '<S12>/Constant'

  CAROUTPUTSEXT caroutputsext_Y0;      // Computed Parameter: caroutputsext_Y0
                                          //  Referenced by: '<S2>/caroutputsext'

  CAROUTPUTSEXT caroutputsext_Y0_i;    // Computed Parameter: caroutputsext_Y0_i
                                          //  Referenced by: '<S3>/caroutputsext'

  real_T Delay_InitialCondition;       // Expression: 0.0
                                          //  Referenced by: '<S2>/Delay'

  real_T Bias_Bias;                    // Expression: 1
                                          //  Referenced by: '<S2>/Bias'

  real_T Switch_Threshold;             // Expression: 6
                                          //  Referenced by: '<S2>/Switch'

  real_T Delay_InitialCondition_j;     // Expression: 0.0
                                          //  Referenced by: '<S3>/Delay'

  real_T Bias_Bias_j;                  // Expression: 1
                                          //  Referenced by: '<S3>/Bias'

  real_T Switch_Threshold_d;           // Expression: 6
                                          //  Referenced by: '<S3>/Switch'

  uint64_T Constant1_Value;            // Expression: uint64(1)
                                          //  Referenced by: '<S14>/Constant1'

  int32_T Constant9_Value;             // Expression: int32(6)
                                          //  Referenced by: '<S2>/Constant9'

  int32_T Constant9_Value_e;           // Expression: int32(6)
                                          //  Referenced by: '<S3>/Constant9'

  int32_T Constant2_Value;             // Expression: int32(0)
                                          //  Referenced by: '<S16>/Constant2'

  real32_T SavitzkyGolay_DenCoef;   // Computed Parameter: SavitzkyGolay_DenCoef
                                       //  Referenced by: '<S2>/Savitzky Golay'

  real32_T SavitzkyGolay_InitialStates;
                              // Computed Parameter: SavitzkyGolay_InitialStates
                                 //  Referenced by: '<S2>/Savitzky Golay'

  real32_T SavitzkyGolay1_DenCoef; // Computed Parameter: SavitzkyGolay1_DenCoef
                                      //  Referenced by: '<S2>/Savitzky Golay1'

  real32_T SavitzkyGolay1_InitialStates;
                             // Computed Parameter: SavitzkyGolay1_InitialStates
                                //  Referenced by: '<S2>/Savitzky Golay1'

  real32_T Constant1_Value_g;          // Expression: single(0)
                                          //  Referenced by: '<S2>/Constant1'

  real32_T SavitzkyGolay_DenCoef_p;
                                  // Computed Parameter: SavitzkyGolay_DenCoef_p
                                     //  Referenced by: '<S3>/Savitzky Golay'

  real32_T SavitzkyGolay_InitialStates_n;
                            // Computed Parameter: SavitzkyGolay_InitialStates_n
                               //  Referenced by: '<S3>/Savitzky Golay'

  real32_T SavitzkyGolay1_DenCoef_o;
                                 // Computed Parameter: SavitzkyGolay1_DenCoef_o
                                    //  Referenced by: '<S3>/Savitzky Golay1'

  real32_T SavitzkyGolay1_InitialStates_j;
                           // Computed Parameter: SavitzkyGolay1_InitialStates_j
                              //  Referenced by: '<S3>/Savitzky Golay1'

  real32_T Constant1_Value_c;          // Expression: single(0)
                                          //  Referenced by: '<S3>/Constant1'

  boolean_T Constant_Value_b;          // Expression: true
                                          //  Referenced by: '<S14>/Constant'

  boolean_T Constant_Value_l;          // Expression: true
                                          //  Referenced by: '<Root>/Constant'

  uint8_T Constant_Value_mk;           // Expression: uint8(0)
                                          //  Referenced by: '<S2>/Constant'

  uint8_T Constant_Value_pq;           // Expression: uint8(0)
                                          //  Referenced by: '<S3>/Constant'

  uint8_T Constant_Value_pf;           // Expression: uint8(0)
                                          //  Referenced by: '<S4>/Constant'

  uint8_T Constant1_Value_m;           // Expression: uint8(1)
                                          //  Referenced by: '<S4>/Constant1'

};

// Real-time Model Data Structure
struct tag_RTM_l02_ft_T {
  const char_T * volatile errorStatus;
};

extern const ConstB_l02_ft_T l02_ft_ConstB;// constant block i/o

// Class declaration for model l02_ft
class l02_ft final
{
  // public data and function members
 public:
  // Copy Constructor
  l02_ft(l02_ft const&) = delete;

  // Assignment Operator
  l02_ft& operator= (l02_ft const&) & = delete;

  // Move Constructor
  l02_ft(l02_ft &&) = delete;

  // Move Assignment Operator
  l02_ft& operator= (l02_ft &&) = delete;

  // Real-Time Model get method
  RT_MODEL_l02_ft_T * getRTM();

  // Root outports get method
  const ExtY_l02_ft_T &getExternalOutputs() const
  {
    return l02_ft_Y;
  }

  // model initialize function
  void initialize();

  // model step function
  void step();

  // model terminate function
  void terminate();

  // Constructor
  l02_ft();

  // Destructor
  ~l02_ft();

  // private data and function members
 private:
  // External outputs
  ExtY_l02_ft_T l02_ft_Y;

  // Block signals
  B_l02_ft_T l02_ft_B;

  // Block states
  DW_l02_ft_T l02_ft_DW;

  // Tunable parameters
  static P_l02_ft_T l02_ft_P;

  // private member function(s) for subsystem '<S2>/outputs'
  static void l02_ft_outputs(real32_T rtu_v, real32_T rtu_v_b, const real32_T
    rtu_z[2], real32_T rtu_z_a, real32_T rty_yext[5]);

  // private member function(s) for subsystem '<Root>'
  void l02_ft_SystemCore_setup_j(ros_slros2_internal_block_Sub_T *obj);
  void l02_ft_SystemCore_setup(ros_slros2_internal_block_Pub_T *obj);

  // Real-Time Model
  RT_MODEL_l02_ft_T l02_ft_M;
};

extern volatile boolean_T stopRequested;
extern volatile boolean_T runModel;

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
//  '<Root>' : 'l02_ft'
//  '<S1>'   : 'l02_ft/CheckFirstMsgRecv'
//  '<S2>'   : 'l02_ft/Locate Savitzky Golay 0'
//  '<S3>'   : 'l02_ft/Locate Savitzky Golay 1'
//  '<S4>'   : 'l02_ft/caroutputsext msg'
//  '<S5>'   : 'l02_ft/caroutputsmsg'
//  '<S6>'   : 'l02_ft/CheckFirstMsgRecv/ROS2'
//  '<S7>'   : 'l02_ft/CheckFirstMsgRecv/ROS2/CheckFirstROS2MsgRecv'
//  '<S8>'   : 'l02_ft/Locate Savitzky Golay 0/outputs'
//  '<S9>'   : 'l02_ft/Locate Savitzky Golay 1/outputs'
//  '<S10>'  : 'l02_ft/caroutputsext msg/Blank Message'
//  '<S11>'  : 'l02_ft/caroutputsext msg/Blank Message1'
//  '<S12>'  : 'l02_ft/caroutputsext msg/Blank Message2'
//  '<S13>'  : 'l02_ft/caroutputsext msg/Publish'
//  '<S14>'  : 'l02_ft/caroutputsext msg/generate cpseq'
//  '<S15>'  : 'l02_ft/caroutputsext msg/generate cpseq/Blank Message2'
//  '<S16>'  : 'l02_ft/caroutputsext msg/generate cpseq/cp1'
//  '<S17>'  : 'l02_ft/caroutputsext msg/generate cpseq/cp1/Blank Message'
//  '<S18>'  : 'l02_ft/caroutputsmsg/Subscribe'
//  '<S19>'  : 'l02_ft/caroutputsmsg/Subscribe/Enabled Subsystem'

#endif                                 // RTW_HEADER_l02_ft_h_

//
// File trailer for generated code.
//
// [EOF]
//
