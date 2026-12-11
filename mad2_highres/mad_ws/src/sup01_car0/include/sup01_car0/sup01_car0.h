//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: sup01_car0.h
//
// Code generated for Simulink model 'sup01_car0'.
//
// Model version                  : 4.0
// Simulink Coder version         : 9.9 (R2023a) 19-Nov-2022
// C/C++ source code generated on : Wed Aug  9 11:12:36 2023
//
// Target selection: ert.tlc
// Embedded hardware selection: Intel->x86-64 (Linux 64)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#ifndef RTW_HEADER_sup01_car0_h_
#define RTW_HEADER_sup01_car0_h_
#include "rtwtypes.h"
#include "slros2_initialize.h"
#include "sup01_car0_types.h"
#include "CheckpointMsg.h"

// Macros for accessing real-time model data structure
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

// Block signals (default storage)
struct B_sup01_car0_T {
  SL_Bus_mbmadmsgs_DriveManeuver In1;  // '<S39>/In1'
  SL_Bus_mbmadmsgs_DriveManeuver b_varargout_2;
  SL_Bus_mbmadmsgs_CarInputs In1_o;    // '<S34>/In1'
  SL_Bus_mbmadmsgs_CarInputs BusAssignment;// '<S7>/Bus Assignment'
  SL_Bus_mbsafemsgs_CheckpointSequence BusAssignment2;// '<S10>/Bus Assignment2' 
  SL_Bus_mbsafemsgs_Checkpoint BusAssignment_p;// '<S12>/Bus Assignment'
  SL_Bus_mbsafemsgs_Checkpoint BusAssignment_l;// '<S13>/Bus Assignment'
  SL_Bus_mbsafemsgs_Checkpoint BusAssignment_j;// '<S14>/Bus Assignment'
  SL_Bus_mbsafemsgs_Checkpoint BusAssignment_n;// '<S15>/Bus Assignment'
  SL_Bus_mbsafemsgs_Checkpoint BusAssignment_o;// '<S16>/Bus Assignment'
  SL_Bus_mbsafemsgs_Checkpoint BusAssignment_h;// '<S17>/Bus Assignment'
  CHECKPOINTMSG msg_n;                 // '<S38>/MATLAB Function6'
  CHECKPOINTMSG msg_m;                 // '<S38>/MATLAB Function5'
  CHECKPOINTMSG msg_j;                 // '<S38>/MATLAB Function4'
  CHECKPOINTMSG msg_f;                 // '<S38>/MATLAB Function3'
  CHECKPOINTMSG msg_n4;                // '<S38>/MATLAB Function2'
  CHECKPOINTMSG msg_bj;                // '<S38>/MATLAB Function1'
  CHECKPOINTMSG rtb_cpseq_idx_0;
  CHECKPOINTMSG rtb_cpseq_idx_1;
  CHECKPOINTMSG rtb_cpseq_idx_2;
  CHECKPOINTMSG rtb_cpseq_idx_3;
  uint32_T Width;                      // '<S10>/Width'
};

// Block states (default storage) for system '<Root>'
struct DW_sup01_car0_T {
  ros_slros2_internal_block_Pub_T obj; // '<S9>/SinkBlock'
  ros_slros2_internal_block_Sub_T obj_a;// '<S37>/SourceBlock'
  ros_slros2_internal_block_Sub_T obj_i;// '<S27>/SourceBlock'
  real_T DelayInput1_DSTATE;           // '<S35>/Delay Input1'
  real_T DelayInput1_DSTATE_b;         // '<S25>/Delay Input1'
  uint32_T UnitDelay_DSTATE;           // '<S6>/Unit Delay'
  uint32_T UnitDelay_DSTATE_b;         // '<S5>/Unit Delay'
};

// External outputs (root outports fed by signals with default storage)
struct ExtY_sup01_car0_T {
  boolean_T default_l;                 // '<Root>/default'
};

// Parameters (default storage)
struct P_sup01_car0_T_ {
  real_T DetectChange_vinit;           // Mask Parameter: DetectChange_vinit
                                          //  Referenced by: '<S35>/Delay Input1'

  real_T DetectChange_vinit_a;         // Mask Parameter: DetectChange_vinit_a
                                          //  Referenced by: '<S25>/Delay Input1'

  uint32_T CompareToConstant_const;   // Mask Parameter: CompareToConstant_const
                                         //  Referenced by: '<S47>/Constant'

  uint32_T CompareToConstant_const_d;
                                    // Mask Parameter: CompareToConstant_const_d
                                       //  Referenced by: '<S46>/Constant'

  SL_Bus_mbmadmsgs_DriveManeuver Out1_Y0;// Computed Parameter: Out1_Y0
                                            //  Referenced by: '<S39>/Out1'

  SL_Bus_mbmadmsgs_DriveManeuver Constant_Value;// Computed Parameter: Constant_Value
                                                   //  Referenced by: '<S37>/Constant'

  SL_Bus_mbmadmsgs_CarInputs Out1_Y0_i;// Computed Parameter: Out1_Y0_i
                                          //  Referenced by: '<S34>/Out1'

  SL_Bus_mbmadmsgs_CarInputs Constant_Value_f;// Computed Parameter: Constant_Value_f
                                                 //  Referenced by: '<S27>/Constant'

  SL_Bus_mbmadmsgs_CarInputs Constant_Value_k;// Computed Parameter: Constant_Value_k
                                                 //  Referenced by: '<S8>/Constant'

  SL_Bus_mbsafemsgs_CheckpointSequence Constant_Value_h;// Computed Parameter: Constant_Value_h
                                                           //  Referenced by: '<S11>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_o;// Computed Parameter: Constant_Value_o
                                                   //  Referenced by: '<S18>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_kv;// Computed Parameter: Constant_Value_kv
                                                    //  Referenced by: '<S19>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_p;// Computed Parameter: Constant_Value_p
                                                   //  Referenced by: '<S20>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_e;// Computed Parameter: Constant_Value_e
                                                   //  Referenced by: '<S21>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_pn;// Computed Parameter: Constant_Value_pn
                                                    //  Referenced by: '<S22>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_pv;// Computed Parameter: Constant_Value_pv
                                                    //  Referenced by: '<S23>/Constant'

  real_T Constant1_Value;              // Expression: 1
                                          //  Referenced by: '<S10>/Constant1'

  uint32_T Constant_Value_n;           // Expression: uint32(0)
                                          //  Referenced by: '<S5>/Constant'

  uint32_T Bias_Bias;                  // Expression: uint32(1)
                                          //  Referenced by: '<S5>/Bias'

  uint32_T Constant_Value_m;           // Expression: uint32(0)
                                          //  Referenced by: '<S6>/Constant'

  uint32_T Bias_Bias_d;                // Expression: uint32(1)
                                          //  Referenced by: '<S6>/Bias'

  uint32_T UnitDelay_InitialCondition;
                               // Computed Parameter: UnitDelay_InitialCondition
                                  //  Referenced by: '<S6>/Unit Delay'

  uint32_T UnitDelay_InitialCondition_n;
                             // Computed Parameter: UnitDelay_InitialCondition_n
                                //  Referenced by: '<S5>/Unit Delay'

  boolean_T Constant_Value_c;          // Expression: true
                                          //  Referenced by: '<S1>/Constant'

  uint8_T carid_Value;                 // Expression: uint8(0)
                                          //  Referenced by: '<S7>/carid'

};

// Real-time Model Data Structure
struct tag_RTM_sup01_car0_T {
  const char_T * volatile errorStatus;
};

// Class declaration for model sup01_car0
class sup01_car0 final
{
  // public data and function members
 public:
  // Copy Constructor
  sup01_car0(sup01_car0 const&) = delete;

  // Assignment Operator
  sup01_car0& operator= (sup01_car0 const&) & = delete;

  // Move Constructor
  sup01_car0(sup01_car0 &&) = delete;

  // Move Assignment Operator
  sup01_car0& operator= (sup01_car0 &&) = delete;

  // Real-Time Model get method
  RT_MODEL_sup01_car0_T * getRTM();

  // Root outports get method
  const ExtY_sup01_car0_T &getExternalOutputs() const
  {
    return sup01_car0_Y;
  }

  // model initialize function
  void initialize();

  // model step function
  void step();

  // model terminate function
  void terminate();

  // Constructor
  sup01_car0();

  // Destructor
  ~sup01_car0();

  // private data and function members
 private:
  // External outputs
  ExtY_sup01_car0_T sup01_car0_Y;

  // Block signals
  B_sup01_car0_T sup01_car0_B;

  // Block states
  DW_sup01_car0_T sup01_car0_DW;

  // Tunable parameters
  static P_sup01_car0_T sup01_car0_P;

  // private member function(s) for subsystem '<S24>/MATLAB Function'
  static void sup01_car0_MATLABFunction(real_T rtu_seqctr, const
    SL_Bus_builtin_interfaces_Time *rtu_time, CHECKPOINTMSG *rty_msg);

  // private member function(s) for subsystem '<Root>'
  void sup01_car0_SystemCore_setup_d(ros_slros2_internal_block_Sub_T *obj);
  void sup01_car0_SystemCore_setup_ds(ros_slros2_internal_block_Sub_T *obj);
  void sup01_car0_SystemCore_setup(ros_slros2_internal_block_Pub_T *obj);

  // Real-Time Model
  RT_MODEL_sup01_car0_T sup01_car0_M;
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
//  '<Root>' : 'sup01_car0'
//  '<S1>'   : 'sup01_car0/Self Supervision'
//  '<S2>'   : 'sup01_car0/Self Supervision/carinputs msg'
//  '<S3>'   : 'sup01_car0/Self Supervision/carinputsmsg'
//  '<S4>'   : 'sup01_car0/Self Supervision/maneuver msg'
//  '<S5>'   : 'sup01_car0/Self Supervision/mbrt_selfsupervision_aliveness_mc'
//  '<S6>'   : 'sup01_car0/Self Supervision/mbrt_selfsupervision_aliveness_planner'
//  '<S7>'   : 'sup01_car0/Self Supervision/carinputs msg/ROS Publish'
//  '<S8>'   : 'sup01_car0/Self Supervision/carinputs msg/ROS Publish/Blank Message'
//  '<S9>'   : 'sup01_car0/Self Supervision/carinputs msg/ROS Publish/Publish'
//  '<S10>'  : 'sup01_car0/Self Supervision/carinputs msg/ROS Publish/generate cpseq1'
//  '<S11>'  : 'sup01_car0/Self Supervision/carinputs msg/ROS Publish/generate cpseq1/Blank Message2'
//  '<S12>'  : 'sup01_car0/Self Supervision/carinputs msg/ROS Publish/generate cpseq1/cp1'
//  '<S13>'  : 'sup01_car0/Self Supervision/carinputs msg/ROS Publish/generate cpseq1/cp2'
//  '<S14>'  : 'sup01_car0/Self Supervision/carinputs msg/ROS Publish/generate cpseq1/cp3'
//  '<S15>'  : 'sup01_car0/Self Supervision/carinputs msg/ROS Publish/generate cpseq1/cp4'
//  '<S16>'  : 'sup01_car0/Self Supervision/carinputs msg/ROS Publish/generate cpseq1/cp5'
//  '<S17>'  : 'sup01_car0/Self Supervision/carinputs msg/ROS Publish/generate cpseq1/cp6'
//  '<S18>'  : 'sup01_car0/Self Supervision/carinputs msg/ROS Publish/generate cpseq1/cp1/Blank Message'
//  '<S19>'  : 'sup01_car0/Self Supervision/carinputs msg/ROS Publish/generate cpseq1/cp2/Blank Message'
//  '<S20>'  : 'sup01_car0/Self Supervision/carinputs msg/ROS Publish/generate cpseq1/cp3/Blank Message'
//  '<S21>'  : 'sup01_car0/Self Supervision/carinputs msg/ROS Publish/generate cpseq1/cp4/Blank Message'
//  '<S22>'  : 'sup01_car0/Self Supervision/carinputs msg/ROS Publish/generate cpseq1/cp5/Blank Message'
//  '<S23>'  : 'sup01_car0/Self Supervision/carinputs msg/ROS Publish/generate cpseq1/cp6/Blank Message'
//  '<S24>'  : 'sup01_car0/Self Supervision/carinputsmsg/Bus conversion'
//  '<S25>'  : 'sup01_car0/Self Supervision/carinputsmsg/Detect Change'
//  '<S26>'  : 'sup01_car0/Self Supervision/carinputsmsg/MATLAB Function'
//  '<S27>'  : 'sup01_car0/Self Supervision/carinputsmsg/Subscribe'
//  '<S28>'  : 'sup01_car0/Self Supervision/carinputsmsg/Bus conversion/MATLAB Function'
//  '<S29>'  : 'sup01_car0/Self Supervision/carinputsmsg/Bus conversion/MATLAB Function1'
//  '<S30>'  : 'sup01_car0/Self Supervision/carinputsmsg/Bus conversion/MATLAB Function2'
//  '<S31>'  : 'sup01_car0/Self Supervision/carinputsmsg/Bus conversion/MATLAB Function3'
//  '<S32>'  : 'sup01_car0/Self Supervision/carinputsmsg/Bus conversion/MATLAB Function4'
//  '<S33>'  : 'sup01_car0/Self Supervision/carinputsmsg/Bus conversion/MATLAB Function5'
//  '<S34>'  : 'sup01_car0/Self Supervision/carinputsmsg/Subscribe/Enabled Subsystem'
//  '<S35>'  : 'sup01_car0/Self Supervision/maneuver msg/Detect Change'
//  '<S36>'  : 'sup01_car0/Self Supervision/maneuver msg/MATLAB Function'
//  '<S37>'  : 'sup01_car0/Self Supervision/maneuver msg/Subscribe'
//  '<S38>'  : 'sup01_car0/Self Supervision/maneuver msg/bus conversion'
//  '<S39>'  : 'sup01_car0/Self Supervision/maneuver msg/Subscribe/Enabled Subsystem'
//  '<S40>'  : 'sup01_car0/Self Supervision/maneuver msg/bus conversion/MATLAB Function1'
//  '<S41>'  : 'sup01_car0/Self Supervision/maneuver msg/bus conversion/MATLAB Function2'
//  '<S42>'  : 'sup01_car0/Self Supervision/maneuver msg/bus conversion/MATLAB Function3'
//  '<S43>'  : 'sup01_car0/Self Supervision/maneuver msg/bus conversion/MATLAB Function4'
//  '<S44>'  : 'sup01_car0/Self Supervision/maneuver msg/bus conversion/MATLAB Function5'
//  '<S45>'  : 'sup01_car0/Self Supervision/maneuver msg/bus conversion/MATLAB Function6'
//  '<S46>'  : 'sup01_car0/Self Supervision/mbrt_selfsupervision_aliveness_mc/Compare To Constant'
//  '<S47>'  : 'sup01_car0/Self Supervision/mbrt_selfsupervision_aliveness_planner/Compare To Constant'

#endif                                 // RTW_HEADER_sup01_car0_h_

//
// File trailer for generated code.
//
// [EOF]
//
