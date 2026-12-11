//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: gate0.h
//
// Code generated for Simulink model 'gate0'.
//
// Model version                  : 4.31
// Simulink Coder version         : 9.9 (R2023a) 19-Nov-2022
// C/C++ source code generated on : Wed Aug  9 11:13:18 2023
//
// Target selection: ert.tlc
// Embedded hardware selection: Intel->x86-64 (Linux 64)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#ifndef RTW_HEADER_gate0_h_
#define RTW_HEADER_gate0_h_
#include <time.h>
#include <cstdlib>
#include "rtwtypes.h"
#include "mbsafe/mbsafe-tp.hpp"
#include "slros2_initialize.h"
#include "gate0_types.h"
#include "CheckpointSequenceMsg.h"
#include "CheckpointMsg.h"

// Macros for accessing real-time model data structure
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

// Block signals for system '<S1>/mbrt_checkpoint'
struct B_mbrt_checkpoint_gate0_T {
  int32_T mbrt_gettime_ext[2];         // '<S11>/mbrt_gettime_ext'
};

// Block signals (default storage)
struct B_gate0_T {
  SL_Bus_mbsafemsgs_Token In1;         // '<S23>/In1'
  SL_Bus_mbsafemsgs_Token In1_p;       // '<S13>/In1'
  SL_Bus_mbsafemsgs_Token BusAssignment;// '<S88>/Bus Assignment'
  SL_Bus_mbmadmsgs_CarInputs In1_e;    // '<S69>/In1'
  SL_Bus_mbmadmsgs_CarInputs BusAssignment_b;// '<S70>/Bus Assignment'
  SL_Bus_mbsafemsgs_CheckpointSequence BusAssignment2;// '<S73>/Bus Assignment2' 
  TOKEN txToken;                       // '<S31>/gate'
  SL_Bus_mbsafemsgs_Checkpoint BusAssignment_jh;// '<S75>/Bus Assignment'
  SL_Bus_mbsafemsgs_Checkpoint BusAssignment_h;// '<S80>/Bus Assignment'
  SL_Bus_mbsafemsgs_Checkpoint BusAssignment_d;// '<S76>/Bus Assignment'
  SL_Bus_mbsafemsgs_Checkpoint BusAssignment_j;// '<S79>/Bus Assignment'
  SL_Bus_mbsafemsgs_Checkpoint BusAssignment_p;// '<S77>/Bus Assignment'
  SL_Bus_mbsafemsgs_Checkpoint BusAssignment_m;// '<S78>/Bus Assignment'
  TOKEN msg_a;                         // '<S1>/MATLAB Function1'
  TOKEN signalIn;                      // '<S11>/signalIn'
  TOKEN msg_c;                         // '<S2>/MATLAB Function1'
  CHECKPOINTSEQUENCEMSG BusConversion_InsertedFo_cc;
  uint32_T y[8];                       // '<S6>/Extract seqctr mutex'
  uint32_T y_a[8];                     // '<S1>/Extract seqctr mutex'
  char_T b_zeroDelimTopic[25];
  CHECKPOINTMSG BusCreator1;           // '<S11>/Bus Creator1'
  CHECKPOINTMSG msg_b;                 // '<S22>/MATLAB Function6'
  CHECKPOINTMSG msg_c4;                // '<S22>/MATLAB Function5'
  CHECKPOINTMSG msg_j;                 // '<S22>/MATLAB Function4'
  CHECKPOINTMSG msg_n;                 // '<S22>/MATLAB Function3'
  CHECKPOINTMSG msg_ad;                // '<S22>/MATLAB Function2'
  CHECKPOINTMSG msg_i;                 // '<S22>/MATLAB Function1'
  CHECKPOINTMSG rtb_BusConversion_InsertedFor_m;
  CHECKPOINTMSG rtb_BusConversion_InsertedFo_cl;
  CHECKPOINTMSG rtb_BusConversion_InsertedFor_k;
  CHECKPOINTMSG rtb_BusConversion_InsertedFo_cx;
  CHECKPOINTMSG rtb_BusConversion_InsertedFor_b;
  CHECKPOINTMSG struct_temp;
  uint64_T Bias;                       // '<S12>/Bias'
  gateModeType mode;                   // '<S31>/gate'
  boolean_T Compare;                   // '<S32>/Compare'
  boolean_T AND1;                      // '<S35>/AND1'
  B_mbrt_checkpoint_gate0_T mbrt_checkpoint_f;// '<S6>/mbrt_checkpoint'
  B_mbrt_checkpoint_gate0_T mbrt_checkpoint;// '<S1>/mbrt_checkpoint'
};

// Block states (default storage) for system '<Root>'
struct DW_gate0_T {
  ros_slros2_internal_block_Sub_T obj; // '<S62>/SourceBlock'
  ros_slros2_internal_block_Sub_T obj_c;// '<S21>/SourceBlock'
  ros_slros2_internal_block_Sub_T obj_k;// '<S9>/SourceBlock'
  ros_slros2_internal_block_Pub_T obj_c0;// '<S93>/SinkBlock'
  ros_slros2_internal_block_Pub_T obj_m;// '<S92>/SinkBlock'
  ros_slros2_internal_block_Pub_T obj_d;// '<S72>/SinkBlock'
  uint64_T DelayInput1_DSTATE;         // '<S60>/Delay Input1'
  uint64_T UnitDelay_DSTATE;           // '<S12>/Unit Delay'
  TOKENSTATE UnitDelay1_DSTATE;        // '<S49>/Unit Delay1'
  TOKENSTATE UnitDelay1_DSTATE_c;      // '<S56>/Unit Delay1'
  uint8_T UnitDelay1_DSTATE_f;         // '<S46>/Unit Delay1'
  uint8_T UnitDelay2_DSTATE;           // '<S40>/Unit Delay2'
  uint8_T UnitDelay_DSTATE_g;          // '<S45>/Unit Delay'
  uint8_T UnitDelay1_DSTATE_i;         // '<S53>/Unit Delay1'
  uint8_T UnitDelay_DSTATE_a;          // '<S52>/Unit Delay'
  boolean_T UnitDelay_DSTATE_f;        // '<S30>/Unit Delay'
  boolean_T UnitDelay_DSTATE_ga;       // '<S46>/Unit Delay'
  boolean_T UnitDelay1_DSTATE_h;       // '<S40>/Unit Delay1'
  boolean_T UnitDelay2_DSTATE_d;       // '<S49>/Unit Delay2'
  boolean_T UnitDelay_DSTATE_j;        // '<S53>/Unit Delay'
  boolean_T UnitDelay2_DSTATE_e;       // '<S56>/Unit Delay2'
  uint8_T is_active_c24_mbrt_lib_level2;// '<S31>/gate'
  boolean_T gate_MODE;                 // '<S3>/gate'
};

// Invariant block signals (default storage)
struct ConstB_gate0_T {
  uint32_T Width;                      // '<S94>/Width'
  uint32_T Width_j;                    // '<S73>/Width'
};

// Parameters (default storage)
struct P_gate0_T_ {
  CHECKPOINTMSG P_cp;                  // Variable: P_cp
                                          //  Referenced by: '<S89>/Constant'

  uint8_T P_seqctr_max;                // Variable: P_seqctr_max
                                          //  Referenced by:
                                          //    '<S31>/gate'
                                          //    '<S40>/Constant'

  uint64_T mbrt_checkpoint_P_cp_id;   // Mask Parameter: mbrt_checkpoint_P_cp_id
                                         //  Referenced by: '<S1>/mbrt_checkpoint'

  uint64_T mbrt_checkpoint_P_cp_id_k;
                                    // Mask Parameter: mbrt_checkpoint_P_cp_id_k
                                       //  Referenced by: '<S6>/mbrt_checkpoint'

  uint64_T DetectChange_vinit;         // Mask Parameter: DetectChange_vinit
                                          //  Referenced by: '<S60>/Delay Input1'

  MUTEX CompareToConstant_const;      // Mask Parameter: CompareToConstant_const
                                         //  Referenced by: '<S38>/Constant'

  TOKENSTATE CompareToConstant_const_o;
                                    // Mask Parameter: CompareToConstant_const_o
                                       //  Referenced by: '<S50>/Constant'

  TOKENSTATE CompareToConstant1_const;
                                     // Mask Parameter: CompareToConstant1_const
                                        //  Referenced by: '<S51>/Constant'

  TOKENSTATE CompareToConstant_const_a;
                                    // Mask Parameter: CompareToConstant_const_a
                                       //  Referenced by: '<S47>/Constant'

  TOKENSTATE CompareToConstant_const_l;
                                    // Mask Parameter: CompareToConstant_const_l
                                       //  Referenced by: '<S57>/Constant'

  TOKENSTATE CompareToConstant1_const_e;
                                   // Mask Parameter: CompareToConstant1_const_e
                                      //  Referenced by: '<S58>/Constant'

  TOKENSTATE CompareToConstant_const_c;
                                    // Mask Parameter: CompareToConstant_const_c
                                       //  Referenced by: '<S54>/Constant'

  TOKENSTATE CompareToConstant_const_d;
                                    // Mask Parameter: CompareToConstant_const_d
                                       //  Referenced by: '<S32>/Constant'

  TOKENSTATE CompareToConstant_const_e;
                                    // Mask Parameter: CompareToConstant_const_e
                                       //  Referenced by: '<S44>/Constant'

  TOKENSTATE CompareToConstant_const_lf;
                                   // Mask Parameter: CompareToConstant_const_lf
                                      //  Referenced by: '<S39>/Constant'

  uint8_T CompareToConstant1_const_a;
                                   // Mask Parameter: CompareToConstant1_const_a
                                      //  Referenced by: '<S48>/Constant'

  uint8_T CompareToConstant1_const_ad;
                                  // Mask Parameter: CompareToConstant1_const_ad
                                     //  Referenced by: '<S55>/Constant'

  SL_Bus_mbsafemsgs_Token Out1_Y0;     // Computed Parameter: Out1_Y0
                                          //  Referenced by: '<S13>/Out1'

  SL_Bus_mbsafemsgs_Token Constant_Value;// Computed Parameter: Constant_Value
                                            //  Referenced by: '<S9>/Constant'

  SL_Bus_mbsafemsgs_Token Out1_Y0_m;   // Computed Parameter: Out1_Y0_m
                                          //  Referenced by: '<S23>/Out1'

  SL_Bus_mbsafemsgs_Token Constant_Value_g;// Computed Parameter: Constant_Value_g
                                              //  Referenced by: '<S21>/Constant'

  SL_Bus_mbsafemsgs_Token Constant_Value_d;// Computed Parameter: Constant_Value_d
                                              //  Referenced by: '<S91>/Constant'

  SL_Bus_mbmadmsgs_CarInputs Out1_Y0_d;// Computed Parameter: Out1_Y0_d
                                          //  Referenced by: '<S69>/Out1'

  SL_Bus_mbmadmsgs_CarInputs Constant_Value_n;// Computed Parameter: Constant_Value_n
                                                 //  Referenced by: '<S71>/Constant'

  SL_Bus_mbmadmsgs_CarInputs Constant_Value_i;// Computed Parameter: Constant_Value_i
                                                 //  Referenced by: '<S62>/Constant'

  SL_Bus_mbsafemsgs_CheckpointSequence Constant_Value_a;// Computed Parameter: Constant_Value_a
                                                           //  Referenced by: '<S74>/Constant'

  SL_Bus_mbsafemsgs_CheckpointSequence Constant_Value_gk;// Computed Parameter: Constant_Value_gk
                                                            //  Referenced by: '<S95>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_g4;// Computed Parameter: Constant_Value_g4
                                                    //  Referenced by: '<S81>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_do;// Computed Parameter: Constant_Value_do
                                                    //  Referenced by: '<S82>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_p;// Computed Parameter: Constant_Value_p
                                                   //  Referenced by: '<S83>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_m;// Computed Parameter: Constant_Value_m
                                                   //  Referenced by: '<S84>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_j;// Computed Parameter: Constant_Value_j
                                                   //  Referenced by: '<S85>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_h;// Computed Parameter: Constant_Value_h
                                                   //  Referenced by: '<S86>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_o;// Computed Parameter: Constant_Value_o
                                                   //  Referenced by: '<S102>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_nb;// Computed Parameter: Constant_Value_nb
                                                    //  Referenced by: '<S103>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_my;// Computed Parameter: Constant_Value_my
                                                    //  Referenced by: '<S104>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_ml;// Computed Parameter: Constant_Value_ml
                                                    //  Referenced by: '<S105>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_f;// Computed Parameter: Constant_Value_f
                                                   //  Referenced by: '<S106>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_b;// Computed Parameter: Constant_Value_b
                                                   //  Referenced by: '<S107>/Constant'

  struct_XHrCZ90cAs7dvf8ayjOHL gate_P_v;// Expression: P_v
                                           //  Referenced by: '<S31>/gate'

  uint64_T UnitDelay_InitialCondition; // Expression: uint64(0)
                                          //  Referenced by: '<S12>/Unit Delay'

  uint64_T Bias_Bias;                  // Computed Parameter: Bias_Bias
                                          //  Referenced by: '<S12>/Bias'

  uint64_T Constant1_Value;            // Expression: uint64(1)
                                          //  Referenced by: '<S73>/Constant1'

  uint64_T Constant1_Value_e;          // Expression: uint64(1)
                                          //  Referenced by: '<S94>/Constant1'

  TOKENSTATE Constant1_Value_c;        // Expression: TOKENSTATE.LOSS
                                          //  Referenced by: '<S45>/Constant1'

  TOKENSTATE Constant2_Value;          // Expression: TOKENSTATE.NEW
                                          //  Referenced by: '<S46>/Constant2'

  TOKENSTATE Constant6_Value;          // Expression: TOKENSTATE.NONE
                                          //  Referenced by: '<S46>/Constant6'

  TOKENSTATE Constant1_Value_p;        // Expression: TOKENSTATE.LOSS
                                          //  Referenced by: '<S52>/Constant1'

  TOKENSTATE Constant2_Value_p;        // Expression: TOKENSTATE.NEW
                                          //  Referenced by: '<S53>/Constant2'

  TOKENSTATE Constant6_Value_b;        // Expression: TOKENSTATE.NONE
                                          //  Referenced by: '<S53>/Constant6'

  TOKENSTATE UnitDelay1_InitialCondition;// Expression: TOKENSTATE.NONE
                                            //  Referenced by: '<S49>/Unit Delay1'

  TOKENSTATE UnitDelay1_InitialCondition_e;// Expression: TOKENSTATE.NONE
                                              //  Referenced by: '<S56>/Unit Delay1'

  boolean_T txMessageEn_Y0;            // Expression: false
                                          //  Referenced by: '<S31>/txMessageEn'

  boolean_T txTokenEn_Y0;              // Expression: false
                                          //  Referenced by: '<S31>/txTokenEn'

  boolean_T healthFunction_Y0;         // Computed Parameter: healthFunction_Y0
                                          //  Referenced by: '<S31>/healthFunction'

  boolean_T UnitDelay_InitialCondition_c;// Expression: P_v.initEn
                                            //  Referenced by: '<S46>/Unit Delay'

  boolean_T UnitDelay1_InitialCondition_l;// Expression: false
                                             //  Referenced by: '<S40>/Unit Delay1'

  boolean_T UnitDelay2_InitialCondition;
                              // Computed Parameter: UnitDelay2_InitialCondition
                                 //  Referenced by: '<S49>/Unit Delay2'

  boolean_T UnitDelay_InitialCondition_j;// Expression: P_v.initEn
                                            //  Referenced by: '<S53>/Unit Delay'

  boolean_T UnitDelay2_InitialCondition_j;
                            // Computed Parameter: UnitDelay2_InitialCondition_j
                               //  Referenced by: '<S56>/Unit Delay2'

  boolean_T Constant4_Value;           // Expression: false
                                          //  Referenced by: '<S46>/Constant4'

  boolean_T Constant4_Value_j;         // Expression: false
                                          //  Referenced by: '<S53>/Constant4'

  boolean_T UnitDelay_InitialCondition_n;
                             // Computed Parameter: UnitDelay_InitialCondition_n
                                //  Referenced by: '<S30>/Unit Delay'

  boolean_T Constant_Value_l;          // Expression: true
                                          //  Referenced by: '<S73>/Constant'

  boolean_T health_Value;              // Computed Parameter: health_Value
                                          //  Referenced by: '<S89>/health'

  boolean_T Constant_Value_c;          // Expression: true
                                          //  Referenced by: '<S94>/Constant'

  uint8_T Constant1_Value_i;           // Expression: uint8(2)
                                          //  Referenced by: '<S40>/Constant1'

  uint8_T Constant3_Value;             // Expression: uint8(0)
                                          //  Referenced by: '<S40>/Constant3'

  uint8_T Bias_Bias_o;                 // Expression: uint8(1)
                                          //  Referenced by: '<S45>/Bias'

  uint8_T Constant_Value_k;            // Expression: uint8(0)
                                          //  Referenced by: '<S45>/Constant'

  uint8_T Bias_Bias_p;                 // Expression: uint8(1)
                                          //  Referenced by: '<S52>/Bias'

  uint8_T Constant_Value_j3;           // Expression: uint8(0)
                                          //  Referenced by: '<S52>/Constant'

  uint8_T UnitDelay1_InitialCondition_k;
                            // Computed Parameter: UnitDelay1_InitialCondition_k
                               //  Referenced by: '<S46>/Unit Delay1'

  uint8_T UnitDelay2_InitialCondition_b;// Expression: P_v.ch
                                           //  Referenced by: '<S40>/Unit Delay2'

  uint8_T UnitDelay_InitialCondition_jk;
                            // Computed Parameter: UnitDelay_InitialCondition_jk
                               //  Referenced by: '<S45>/Unit Delay'

  uint8_T UnitDelay1_InitialCondition_d;
                            // Computed Parameter: UnitDelay1_InitialCondition_d
                               //  Referenced by: '<S53>/Unit Delay1'

  uint8_T UnitDelay_InitialCondition_g;
                             // Computed Parameter: UnitDelay_InitialCondition_g
                                //  Referenced by: '<S52>/Unit Delay'

  uint8_T carid_Value;                 // Expression: uint8(0)
                                          //  Referenced by: '<S70>/carid'

};

// Real-time Model Data Structure
struct tag_RTM_gate0_T {
  const char_T * volatile errorStatus;
};

extern const ConstB_gate0_T gate0_ConstB;// constant block i/o

// Class declaration for model gate0
class gate0 final
{
  // public data and function members
 public:
  // Copy Constructor
  gate0(gate0 const&) = delete;

  // Assignment Operator
  gate0& operator= (gate0 const&) & = delete;

  // Move Constructor
  gate0(gate0 &&) = delete;

  // Move Assignment Operator
  gate0& operator= (gate0 &&) = delete;

  // Real-Time Model get method
  RT_MODEL_gate0_T * getRTM();

  // model initialize function
  void initialize();

  // model step function
  void step();

  // model terminate function
  void terminate();

  // Constructor
  gate0();

  // Destructor
  ~gate0();

  // private data and function members
 private:
  // Block signals
  B_gate0_T gate0_B;

  // Block states
  DW_gate0_T gate0_DW;

  // Tunable parameters
  static P_gate0_T gate0_P;

  // private member function(s) for subsystem '<S1>/MATLAB Function1'
  void gate0_MATLABFunction1(const SL_Bus_mbsafemsgs_Token *rtu_rosmsg, const
    CHECKPOINTSEQUENCEMSG *rtu_cpseq, TOKEN *rty_msg);
  MUTEX gate0_convert_to_enum_MUTEX(int32_T input);

  // private member function(s) for subsystem '<S10>/MATLAB Function1'
  static void gate0_MATLABFunction1_n(uint64_T rtu_seqctr, const
    SL_Bus_builtin_interfaces_Time *rtu_time, CHECKPOINTMSG *rty_msg);

  // private member function(s) for subsystem '<S1>/mbrt_checkpoint'
  void gate0_mbrt_checkpoint(const TOKEN *rtu_signalIn, uint64_T rtu_seqctr,
    const uint32_T rtu_array[8], TOKEN *rty_signalOut, CHECKPOINTMSG *rty_cp,
    uint64_T rtp_P_cp_id, B_mbrt_checkpoint_gate0_T *localB);

  // private member function(s) for subsystem '<Root>'
  MUTEX gate0_convert_to_enum_MUTEX_i(int32_T input);
  void gate0_SystemCore_setup(ros_slros2_internal_block_Sub_T *obj);
  void gate0_SystemCore_setup_j(ros_slros2_internal_block_Sub_T *obj);
  void gate0_SystemCore_setup_jfh4(ros_slros2_internal_block_Pub_T *obj);
  void gate0_SystemCore_setup_jfh43(ros_slros2_internal_block_Pub_T *obj);
  void gate0_SystemCore_setup_jfh(ros_slros2_internal_block_Pub_T *obj);
  void gate0_SystemCore_setup_jf(ros_slros2_internal_block_Sub_T *obj);

  // Real-Time Model
  RT_MODEL_gate0_T gate0_M;
};

extern volatile boolean_T stopRequested;
extern volatile boolean_T runModel;

//-
//  These blocks were eliminated from the model due to optimizations:
//
//  Block '<S33>/Compare' : Unused code path elimination
//  Block '<S33>/Constant' : Unused code path elimination
//  Block '<S34>/Compare' : Unused code path elimination
//  Block '<S34>/Constant' : Unused code path elimination
//  Block '<S31>/OR' : Unused code path elimination
//  Block '<S11>/Data Type Conversion' : Eliminate redundant data type conversion
//  Block '<S11>/Data Type Conversion3' : Eliminate redundant data type conversion
//  Block '<S11>/Data Type Conversion4' : Eliminate redundant data type conversion
//  Block '<S73>/Data Type Conversion' : Eliminate redundant data type conversion
//  Block '<S75>/Data Type Conversion' : Eliminate redundant data type conversion
//  Block '<S76>/Data Type Conversion' : Eliminate redundant data type conversion
//  Block '<S77>/Data Type Conversion' : Eliminate redundant data type conversion
//  Block '<S78>/Data Type Conversion' : Eliminate redundant data type conversion
//  Block '<S79>/Data Type Conversion' : Eliminate redundant data type conversion
//  Block '<S80>/Data Type Conversion' : Eliminate redundant data type conversion
//  Block '<S96>/Data Type Conversion1' : Eliminate redundant data type conversion
//  Block '<S97>/Data Type Conversion1' : Eliminate redundant data type conversion
//  Block '<S98>/Data Type Conversion1' : Eliminate redundant data type conversion
//  Block '<S99>/Data Type Conversion1' : Eliminate redundant data type conversion
//  Block '<S100>/Data Type Conversion1' : Eliminate redundant data type conversion
//  Block '<S101>/Data Type Conversion1' : Eliminate redundant data type conversion
//  Block '<S90>/Data Type Conversion' : Eliminate redundant data type conversion
//  Block '<S90>/Data Type Conversion3' : Eliminate redundant data type conversion
//  Block '<S90>/Data Type Conversion4' : Eliminate redundant data type conversion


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
//  '<Root>' : 'gate0'
//  '<S1>'   : 'gate0/Subsystem'
//  '<S2>'   : 'gate0/Subsystem1'
//  '<S3>'   : 'gate0/mbrt_gate_interface'
//  '<S4>'   : 'gate0/receive carinputs'
//  '<S5>'   : 'gate0/send carinputs'
//  '<S6>'   : 'gate0/send token'
//  '<S7>'   : 'gate0/Subsystem/Extract seqctr mutex'
//  '<S8>'   : 'gate0/Subsystem/MATLAB Function1'
//  '<S9>'   : 'gate0/Subsystem/Subscribe'
//  '<S10>'  : 'gate0/Subsystem/bus conversion'
//  '<S11>'  : 'gate0/Subsystem/mbrt_checkpoint'
//  '<S12>'  : 'gate0/Subsystem/seqctr'
//  '<S13>'  : 'gate0/Subsystem/Subscribe/Enabled Subsystem'
//  '<S14>'  : 'gate0/Subsystem/bus conversion/MATLAB Function1'
//  '<S15>'  : 'gate0/Subsystem/bus conversion/MATLAB Function2'
//  '<S16>'  : 'gate0/Subsystem/bus conversion/MATLAB Function3'
//  '<S17>'  : 'gate0/Subsystem/bus conversion/MATLAB Function4'
//  '<S18>'  : 'gate0/Subsystem/bus conversion/MATLAB Function5'
//  '<S19>'  : 'gate0/Subsystem/bus conversion/MATLAB Function6'
//  '<S20>'  : 'gate0/Subsystem1/MATLAB Function1'
//  '<S21>'  : 'gate0/Subsystem1/Subscribe'
//  '<S22>'  : 'gate0/Subsystem1/bus conversion'
//  '<S23>'  : 'gate0/Subsystem1/Subscribe/Enabled Subsystem'
//  '<S24>'  : 'gate0/Subsystem1/bus conversion/MATLAB Function1'
//  '<S25>'  : 'gate0/Subsystem1/bus conversion/MATLAB Function2'
//  '<S26>'  : 'gate0/Subsystem1/bus conversion/MATLAB Function3'
//  '<S27>'  : 'gate0/Subsystem1/bus conversion/MATLAB Function4'
//  '<S28>'  : 'gate0/Subsystem1/bus conversion/MATLAB Function5'
//  '<S29>'  : 'gate0/Subsystem1/bus conversion/MATLAB Function6'
//  '<S30>'  : 'gate0/mbrt_gate_interface/enable on first receive'
//  '<S31>'  : 'gate0/mbrt_gate_interface/gate'
//  '<S32>'  : 'gate0/mbrt_gate_interface/gate/Compare To Constant'
//  '<S33>'  : 'gate0/mbrt_gate_interface/gate/Compare To Constant1'
//  '<S34>'  : 'gate0/mbrt_gate_interface/gate/Compare To Constant2'
//  '<S35>'  : 'gate0/mbrt_gate_interface/gate/enable channel output'
//  '<S36>'  : 'gate0/mbrt_gate_interface/gate/gate'
//  '<S37>'  : 'gate0/mbrt_gate_interface/gate/token state'
//  '<S38>'  : 'gate0/mbrt_gate_interface/gate/enable channel output/Compare To Constant'
//  '<S39>'  : 'gate0/mbrt_gate_interface/gate/token state/Compare To Constant'
//  '<S40>'  : 'gate0/mbrt_gate_interface/gate/token state/expected seqctr for new token'
//  '<S41>'  : 'gate0/mbrt_gate_interface/gate/token state/receive token0'
//  '<S42>'  : 'gate0/mbrt_gate_interface/gate/token state/receive token1'
//  '<S43>'  : 'gate0/mbrt_gate_interface/gate/token state/token state'
//  '<S44>'  : 'gate0/mbrt_gate_interface/gate/token state/expected seqctr for new token/Compare To Constant'
//  '<S45>'  : 'gate0/mbrt_gate_interface/gate/token state/receive token0/Token Loss Detection'
//  '<S46>'  : 'gate0/mbrt_gate_interface/gate/token state/receive token0/Token Receive Detection'
//  '<S47>'  : 'gate0/mbrt_gate_interface/gate/token state/receive token0/Token Loss Detection/Compare To Constant'
//  '<S48>'  : 'gate0/mbrt_gate_interface/gate/token state/receive token0/Token Loss Detection/Compare To Constant1'
//  '<S49>'  : 'gate0/mbrt_gate_interface/gate/token state/receive token0/Token Loss Detection/Loss Detection Enable Trigger'
//  '<S50>'  : 'gate0/mbrt_gate_interface/gate/token state/receive token0/Token Loss Detection/Loss Detection Enable Trigger/Compare To Constant'
//  '<S51>'  : 'gate0/mbrt_gate_interface/gate/token state/receive token0/Token Loss Detection/Loss Detection Enable Trigger/Compare To Constant1'
//  '<S52>'  : 'gate0/mbrt_gate_interface/gate/token state/receive token1/Token Loss Detection'
//  '<S53>'  : 'gate0/mbrt_gate_interface/gate/token state/receive token1/Token Receive Detection'
//  '<S54>'  : 'gate0/mbrt_gate_interface/gate/token state/receive token1/Token Loss Detection/Compare To Constant'
//  '<S55>'  : 'gate0/mbrt_gate_interface/gate/token state/receive token1/Token Loss Detection/Compare To Constant1'
//  '<S56>'  : 'gate0/mbrt_gate_interface/gate/token state/receive token1/Token Loss Detection/Loss Detection Enable Trigger'
//  '<S57>'  : 'gate0/mbrt_gate_interface/gate/token state/receive token1/Token Loss Detection/Loss Detection Enable Trigger/Compare To Constant'
//  '<S58>'  : 'gate0/mbrt_gate_interface/gate/token state/receive token1/Token Loss Detection/Loss Detection Enable Trigger/Compare To Constant1'
//  '<S59>'  : 'gate0/receive carinputs/Bus conversion'
//  '<S60>'  : 'gate0/receive carinputs/Detect Change'
//  '<S61>'  : 'gate0/receive carinputs/MATLAB Function'
//  '<S62>'  : 'gate0/receive carinputs/Subscribe'
//  '<S63>'  : 'gate0/receive carinputs/Bus conversion/MATLAB Function'
//  '<S64>'  : 'gate0/receive carinputs/Bus conversion/MATLAB Function1'
//  '<S65>'  : 'gate0/receive carinputs/Bus conversion/MATLAB Function2'
//  '<S66>'  : 'gate0/receive carinputs/Bus conversion/MATLAB Function3'
//  '<S67>'  : 'gate0/receive carinputs/Bus conversion/MATLAB Function4'
//  '<S68>'  : 'gate0/receive carinputs/Bus conversion/MATLAB Function5'
//  '<S69>'  : 'gate0/receive carinputs/Subscribe/Enabled Subsystem'
//  '<S70>'  : 'gate0/send carinputs/ROS Publish'
//  '<S71>'  : 'gate0/send carinputs/ROS Publish/Blank Message'
//  '<S72>'  : 'gate0/send carinputs/ROS Publish/Publish'
//  '<S73>'  : 'gate0/send carinputs/ROS Publish/generate cpseq'
//  '<S74>'  : 'gate0/send carinputs/ROS Publish/generate cpseq/Blank Message2'
//  '<S75>'  : 'gate0/send carinputs/ROS Publish/generate cpseq/cp1'
//  '<S76>'  : 'gate0/send carinputs/ROS Publish/generate cpseq/cp2'
//  '<S77>'  : 'gate0/send carinputs/ROS Publish/generate cpseq/cp3'
//  '<S78>'  : 'gate0/send carinputs/ROS Publish/generate cpseq/cp4'
//  '<S79>'  : 'gate0/send carinputs/ROS Publish/generate cpseq/cp5'
//  '<S80>'  : 'gate0/send carinputs/ROS Publish/generate cpseq/cp6'
//  '<S81>'  : 'gate0/send carinputs/ROS Publish/generate cpseq/cp1/Blank Message'
//  '<S82>'  : 'gate0/send carinputs/ROS Publish/generate cpseq/cp2/Blank Message'
//  '<S83>'  : 'gate0/send carinputs/ROS Publish/generate cpseq/cp3/Blank Message'
//  '<S84>'  : 'gate0/send carinputs/ROS Publish/generate cpseq/cp4/Blank Message'
//  '<S85>'  : 'gate0/send carinputs/ROS Publish/generate cpseq/cp5/Blank Message'
//  '<S86>'  : 'gate0/send carinputs/ROS Publish/generate cpseq/cp6/Blank Message'
//  '<S87>'  : 'gate0/send token/Extract seqctr mutex'
//  '<S88>'  : 'gate0/send token/ROS Publish'
//  '<S89>'  : 'gate0/send token/Subsystem'
//  '<S90>'  : 'gate0/send token/mbrt_checkpoint'
//  '<S91>'  : 'gate0/send token/ROS Publish/Blank Message'
//  '<S92>'  : 'gate0/send token/ROS Publish/Publish'
//  '<S93>'  : 'gate0/send token/ROS Publish/Publish1'
//  '<S94>'  : 'gate0/send token/ROS Publish/generate cpseq'
//  '<S95>'  : 'gate0/send token/ROS Publish/generate cpseq/Blank Message2'
//  '<S96>'  : 'gate0/send token/ROS Publish/generate cpseq/cp1'
//  '<S97>'  : 'gate0/send token/ROS Publish/generate cpseq/cp2'
//  '<S98>'  : 'gate0/send token/ROS Publish/generate cpseq/cp3'
//  '<S99>'  : 'gate0/send token/ROS Publish/generate cpseq/cp4'
//  '<S100>' : 'gate0/send token/ROS Publish/generate cpseq/cp5'
//  '<S101>' : 'gate0/send token/ROS Publish/generate cpseq/cp6'
//  '<S102>' : 'gate0/send token/ROS Publish/generate cpseq/cp1/Blank Message'
//  '<S103>' : 'gate0/send token/ROS Publish/generate cpseq/cp2/Blank Message'
//  '<S104>' : 'gate0/send token/ROS Publish/generate cpseq/cp3/Blank Message'
//  '<S105>' : 'gate0/send token/ROS Publish/generate cpseq/cp4/Blank Message'
//  '<S106>' : 'gate0/send token/ROS Publish/generate cpseq/cp5/Blank Message'
//  '<S107>' : 'gate0/send token/ROS Publish/generate cpseq/cp6/Blank Message'

#endif                                 // RTW_HEADER_gate0_h_

//
// File trailer for generated code.
//
// [EOF]
//
