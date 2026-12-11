//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: sup01.h
//
// Code generated for Simulink model 'sup01'.
//
// Model version                  : 3.156
// Simulink Coder version         : 9.8 (R2022b) 13-May-2022
// C/C++ source code generated on : Fri Feb 24 11:24:26 2023
//
// Target selection: ert.tlc
// Embedded hardware selection: ARM Compatible->ARM 64-bit (LP64)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#ifndef RTW_HEADER_sup01_h_
#define RTW_HEADER_sup01_h_
#include "rtwtypes.h"
#include "slros2_initialize.h"
#include "sup01_types.h"
#include "CheckpointMsg.h"

// Macros for accessing real-time model data structure
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

// Block signals (default storage)
struct B_sup01_T {
  SL_Bus_mbmadmsgs_CarInputs In1;      // '<S35>/In1'
  SL_Bus_mbmadmsgs_CarInputs BusAssignment;// '<S8>/Bus Assignment'
  SL_Bus_mbsafemsgs_CheckpointSequence BusAssignment2;// '<S11>/Bus Assignment2' 
  SL_Bus_mbsafemsgs_Checkpoint BusAssignment_o;// '<S13>/Bus Assignment'
  SL_Bus_mbsafemsgs_Checkpoint BusAssignment_eb;// '<S14>/Bus Assignment'
  SL_Bus_mbsafemsgs_Checkpoint BusAssignment_f;// '<S15>/Bus Assignment'
  SL_Bus_mbsafemsgs_Checkpoint BusAssignment_l;// '<S16>/Bus Assignment'
  SL_Bus_mbsafemsgs_Checkpoint BusAssignment_k;// '<S17>/Bus Assignment'
  SL_Bus_mbsafemsgs_Checkpoint BusAssignment_j;// '<S18>/Bus Assignment'
  char_T b_zeroDelimTopic[33];
  CHECKPOINTMSG msg_dy;                // '<S25>/MATLAB Function'
  CHECKPOINTMSG msg_g;                 // '<S25>/MATLAB Function1'
  CHECKPOINTMSG msg_i;                 // '<S25>/MATLAB Function2'
  CHECKPOINTMSG msg_m;                 // '<S25>/MATLAB Function3'
  CHECKPOINTMSG msg_d;                 // '<S25>/MATLAB Function4'
};

// Block states (default storage) for system '<Root>'
struct DW_sup01_T {
  ros_slros2_internal_block_Pub_T obj; // '<S10>/SinkBlock'
  ros_slros2_internal_block_Sub_T obj_i;// '<S28>/SourceBlock'
  real_T DelayInput1_DSTATE;           // '<S26>/Delay Input1'
  real_T Delay_DSTATE;                 // '<S6>/Delay'
  uint32_T UnitDelay_DSTATE;           // '<S7>/Unit Delay'
  boolean_T Memory_PreviousInput;      // '<S37>/Memory'
};

// Invariant block signals (default storage)
struct ConstB_sup01_T {
  uint32_T Width;                      // '<S11>/Width'
};

// External outputs (root outports fed by signals with default storage)
struct ExtY_sup01_T {
  boolean_T default_l;                 // '<Root>/default'
};

// Parameters (default storage)
struct P_sup01_T_ {
  struct_ZfgFYxTos8mcKCjBHwCVUB P_C0;  // Variable: P_C0
                                          //  Referenced by: '<S38>/Constant'

  uint8_T CarInputsCmdHalt;            // Variable: CarInputsCmdHalt
                                          //  Referenced by: '<S4>/Constant'

  real_T DetectChange_vinit;           // Mask Parameter: DetectChange_vinit
                                          //  Referenced by: '<S26>/Delay Input1'

  uint32_T CompareToConstant_const;   // Mask Parameter: CompareToConstant_const
                                         //  Referenced by: '<S39>/Constant'

  boolean_T CompareToConstant_const_i;
                                    // Mask Parameter: CompareToConstant_const_i
                                       //  Referenced by: '<S36>/Constant'

  boolean_T SRFlipFlop_initial_condition;
                                 // Mask Parameter: SRFlipFlop_initial_condition
                                    //  Referenced by: '<S37>/Memory'

  SL_Bus_mbmadmsgs_CarInputs Out1_Y0;  // Computed Parameter: Out1_Y0
                                          //  Referenced by: '<S35>/Out1'

  SL_Bus_mbmadmsgs_CarInputs Constant_Value;// Computed Parameter: Constant_Value
                                               //  Referenced by: '<S28>/Constant'

  SL_Bus_mbmadmsgs_CarInputs Constant_Value_k;// Computed Parameter: Constant_Value_k
                                                 //  Referenced by: '<S9>/Constant'

  SL_Bus_mbsafemsgs_CheckpointSequence Constant_Value_b;// Computed Parameter: Constant_Value_b
                                                           //  Referenced by: '<S12>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_j;// Computed Parameter: Constant_Value_j
                                                   //  Referenced by: '<S19>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_o;// Computed Parameter: Constant_Value_o
                                                   //  Referenced by: '<S20>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_m;// Computed Parameter: Constant_Value_m
                                                   //  Referenced by: '<S21>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_b5;// Computed Parameter: Constant_Value_b5
                                                    //  Referenced by: '<S22>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_bt;// Computed Parameter: Constant_Value_bt
                                                    //  Referenced by: '<S23>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_l;// Computed Parameter: Constant_Value_l
                                                   //  Referenced by: '<S24>/Constant'

  real_T Constant_Value_p;             // Expression: 1
                                          //  Referenced by: '<S6>/Constant'

  real_T Delay_InitialCondition;       // Expression: 0.0
                                          //  Referenced by: '<S6>/Delay'

  real_T Constant1_Value;              // Expression: 1
                                          //  Referenced by: '<S11>/Constant1'

  real32_T Constant1_Value_m;          // Expression: single(0)
                                          //  Referenced by: '<S4>/Constant1'

  uint32_T Constant_Value_n;           // Expression: uint32(0)
                                          //  Referenced by: '<S7>/Constant'

  uint32_T Bias_Bias;                  // Expression: uint32(1)
                                          //  Referenced by: '<S7>/Bias'

  uint32_T UnitDelay_InitialCondition;
                               // Computed Parameter: UnitDelay_InitialCondition
                                  //  Referenced by: '<S7>/Unit Delay'

  boolean_T Constant_Value_km;         // Expression: boolean(0)
                                          //  Referenced by: '<S5>/Constant'

  boolean_T Logic_table[16];           // Computed Parameter: Logic_table
                                          //  Referenced by: '<S37>/Logic'

  boolean_T Constant_Value_c;          // Expression: true
                                          //  Referenced by: '<S1>/Constant'

  uint8_T carid_Value;                 // Expression: uint8(0)
                                          //  Referenced by: '<S8>/carid'

};

// Real-time Model Data Structure
struct tag_RTM_sup01_T {
  const char_T * volatile errorStatus;
};

extern const ConstB_sup01_T sup01_ConstB;// constant block i/o

// Class declaration for model sup01
class sup01 final
{
  // public data and function members
 public:
  // Copy Constructor
  sup01(sup01 const&) = delete;

  // Assignment Operator
  sup01& operator= (sup01 const&) & = delete;

  // Move Constructor
  sup01(sup01 &&) = delete;

  // Move Assignment Operator
  sup01& operator= (sup01 &&) = delete;

  // Real-Time Model get method
  RT_MODEL_sup01_T * getRTM();

  // Root outports get method
  const ExtY_sup01_T &getExternalOutputs() const
  {
    return sup01_Y;
  }

  // model initialize function
  void initialize();

  // model step function
  void step();

  // model terminate function
  void terminate();

  // Constructor
  sup01();

  // Destructor
  ~sup01();

  // private data and function members
 private:
  // External outputs
  ExtY_sup01_T sup01_Y;

  // Block signals
  B_sup01_T sup01_B;

  // Block states
  DW_sup01_T sup01_DW;

  // Tunable parameters
  static P_sup01_T sup01_P;

  // private member function(s) for subsystem '<S25>/MATLAB Function'
  static void sup01_MATLABFunction(real_T rtu_seqctr, const
    SL_Bus_builtin_interfaces_Time *rtu_time, CHECKPOINTMSG *rty_msg);

  // private member function(s) for subsystem '<Root>'
  void sup01_SystemCore_setup_m(ros_slros2_internal_block_Sub_T *obj);
  void sup01_SystemCore_setup(ros_slros2_internal_block_Pub_T *obj);

  // Real-Time Model
  RT_MODEL_sup01_T sup01_M;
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
//  '<Root>' : 'sup01'
//  '<S1>'   : 'sup01/Self Supervision'
//  '<S2>'   : 'sup01/Self Supervision/carinputs msg'
//  '<S3>'   : 'sup01/Self Supervision/carinputsmsg'
//  '<S4>'   : 'sup01/Self Supervision/default carinputs'
//  '<S5>'   : 'sup01/Self Supervision/health flip-flop'
//  '<S6>'   : 'sup01/Self Supervision/mbrt_faultinjection_onechannel'
//  '<S7>'   : 'sup01/Self Supervision/mbrt_selfsupervision_aliveness'
//  '<S8>'   : 'sup01/Self Supervision/carinputs msg/ROS Publish'
//  '<S9>'   : 'sup01/Self Supervision/carinputs msg/ROS Publish/Blank Message'
//  '<S10>'  : 'sup01/Self Supervision/carinputs msg/ROS Publish/Publish'
//  '<S11>'  : 'sup01/Self Supervision/carinputs msg/ROS Publish/generate cpseq1'
//  '<S12>'  : 'sup01/Self Supervision/carinputs msg/ROS Publish/generate cpseq1/Blank Message2'
//  '<S13>'  : 'sup01/Self Supervision/carinputs msg/ROS Publish/generate cpseq1/cp1'
//  '<S14>'  : 'sup01/Self Supervision/carinputs msg/ROS Publish/generate cpseq1/cp2'
//  '<S15>'  : 'sup01/Self Supervision/carinputs msg/ROS Publish/generate cpseq1/cp3'
//  '<S16>'  : 'sup01/Self Supervision/carinputs msg/ROS Publish/generate cpseq1/cp4'
//  '<S17>'  : 'sup01/Self Supervision/carinputs msg/ROS Publish/generate cpseq1/cp5'
//  '<S18>'  : 'sup01/Self Supervision/carinputs msg/ROS Publish/generate cpseq1/cp6'
//  '<S19>'  : 'sup01/Self Supervision/carinputs msg/ROS Publish/generate cpseq1/cp1/Blank Message'
//  '<S20>'  : 'sup01/Self Supervision/carinputs msg/ROS Publish/generate cpseq1/cp2/Blank Message'
//  '<S21>'  : 'sup01/Self Supervision/carinputs msg/ROS Publish/generate cpseq1/cp3/Blank Message'
//  '<S22>'  : 'sup01/Self Supervision/carinputs msg/ROS Publish/generate cpseq1/cp4/Blank Message'
//  '<S23>'  : 'sup01/Self Supervision/carinputs msg/ROS Publish/generate cpseq1/cp5/Blank Message'
//  '<S24>'  : 'sup01/Self Supervision/carinputs msg/ROS Publish/generate cpseq1/cp6/Blank Message'
//  '<S25>'  : 'sup01/Self Supervision/carinputsmsg/Bus conversion'
//  '<S26>'  : 'sup01/Self Supervision/carinputsmsg/Detect Change'
//  '<S27>'  : 'sup01/Self Supervision/carinputsmsg/MATLAB Function'
//  '<S28>'  : 'sup01/Self Supervision/carinputsmsg/Subscribe'
//  '<S29>'  : 'sup01/Self Supervision/carinputsmsg/Bus conversion/MATLAB Function'
//  '<S30>'  : 'sup01/Self Supervision/carinputsmsg/Bus conversion/MATLAB Function1'
//  '<S31>'  : 'sup01/Self Supervision/carinputsmsg/Bus conversion/MATLAB Function2'
//  '<S32>'  : 'sup01/Self Supervision/carinputsmsg/Bus conversion/MATLAB Function3'
//  '<S33>'  : 'sup01/Self Supervision/carinputsmsg/Bus conversion/MATLAB Function4'
//  '<S34>'  : 'sup01/Self Supervision/carinputsmsg/Bus conversion/MATLAB Function5'
//  '<S35>'  : 'sup01/Self Supervision/carinputsmsg/Subscribe/Enabled Subsystem'
//  '<S36>'  : 'sup01/Self Supervision/health flip-flop/Compare To Constant'
//  '<S37>'  : 'sup01/Self Supervision/health flip-flop/S-R Flip-Flop'
//  '<S38>'  : 'sup01/Self Supervision/mbrt_faultinjection_onechannel/Compare To Constant'
//  '<S39>'  : 'sup01/Self Supervision/mbrt_selfsupervision_aliveness/Compare To Constant'

#endif                                 // RTW_HEADER_sup01_h_

//
// File trailer for generated code.
//
// [EOF]
//
