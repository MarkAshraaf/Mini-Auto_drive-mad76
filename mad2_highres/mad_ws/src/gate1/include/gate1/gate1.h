//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: gate1.h
//
// Code generated for Simulink model 'gate1'.
//
// Model version                  : 4.23
// Simulink Coder version         : 9.9 (R2023a) 19-Nov-2022
// C/C++ source code generated on : Wed Aug  9 11:13:44 2023
//
// Target selection: ert.tlc
// Embedded hardware selection: Intel->x86-64 (Linux 64)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#ifndef RTW_HEADER_gate1_h_
#define RTW_HEADER_gate1_h_
#include <time.h>
#include <cstdlib>
#include "rtwtypes.h"
#include "mbsafe/mbsafe-tp.hpp"
#include "slros2_initialize.h"
#include "gate1_types.h"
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
struct B_mbrt_checkpoint_gate1_T {
  int32_T mbrt_gettime_ext[2];         // '<S11>/mbrt_gettime_ext'
};

// Block signals (default storage)
struct B_gate1_T {
  SL_Bus_mbsafemsgs_Token In1;         // '<S22>/In1'
  SL_Bus_mbsafemsgs_Token In1_p;       // '<S12>/In1'
  SL_Bus_mbsafemsgs_Token BusAssignment;// '<S87>/Bus Assignment'
  SL_Bus_mbmadmsgs_CarInputs In1_e;    // '<S68>/In1'
  SL_Bus_mbmadmsgs_CarInputs BusAssignment_b;// '<S69>/Bus Assignment'
  SL_Bus_mbsafemsgs_CheckpointSequence BusAssignment2;// '<S72>/Bus Assignment2' 
  TOKEN txToken;                       // '<S30>/gate'
  TOKEN msg;                           // '<S1>/MATLAB Function1'
  SL_Bus_mbsafemsgs_Checkpoint BusAssignment_jh;// '<S74>/Bus Assignment'
  SL_Bus_mbsafemsgs_Checkpoint BusAssignment_h;// '<S79>/Bus Assignment'
  SL_Bus_mbsafemsgs_Checkpoint BusAssignment_d;// '<S75>/Bus Assignment'
  SL_Bus_mbsafemsgs_Checkpoint BusAssignment_j;// '<S78>/Bus Assignment'
  SL_Bus_mbsafemsgs_Checkpoint BusAssignment_p;// '<S76>/Bus Assignment'
  SL_Bus_mbsafemsgs_Checkpoint BusAssignment_m;// '<S77>/Bus Assignment'
  TOKEN signalIn;                      // '<S11>/signalIn'
  TOKEN msg_c;                         // '<S2>/MATLAB Function1'
  TOKEN Switch;                        // '<S36>/Switch'
  CHECKPOINTSEQUENCEMSG BusConversion_InsertedFo_cc;
  uint32_T y[8];                       // '<S6>/Extract seqctr mutex'
  uint32_T y_a[8];                     // '<S1>/Extract seqctr mutex'
  char_T b_zeroDelimTopic[25];
  CHECKPOINTMSG BusCreator1;           // '<S11>/Bus Creator1'
  CHECKPOINTMSG msg_b;                 // '<S21>/MATLAB Function6'
  CHECKPOINTMSG msg_c4;                // '<S21>/MATLAB Function5'
  CHECKPOINTMSG msg_j;                 // '<S21>/MATLAB Function4'
  CHECKPOINTMSG msg_n;                 // '<S21>/MATLAB Function3'
  CHECKPOINTMSG msg_a;                 // '<S21>/MATLAB Function2'
  CHECKPOINTMSG msg_i;                 // '<S21>/MATLAB Function1'
  CHECKPOINTMSG rtb_BusConversion_InsertedFor_m;
  CHECKPOINTMSG rtb_BusConversion_InsertedFo_cl;
  CHECKPOINTMSG rtb_BusConversion_InsertedFor_k;
  CHECKPOINTMSG rtb_BusConversion_InsertedFo_cx;
  CHECKPOINTMSG rtb_BusConversion_InsertedFor_b;
  CHECKPOINTMSG struct_temp;
  gateModeType mode;                   // '<S30>/gate'
  boolean_T Compare;                   // '<S31>/Compare'
  boolean_T AND1;                      // '<S34>/AND1'
  B_mbrt_checkpoint_gate1_T mbrt_checkpoint_f;// '<S6>/mbrt_checkpoint'
  B_mbrt_checkpoint_gate1_T mbrt_checkpoint;// '<S1>/mbrt_checkpoint'
};

// Block states (default storage) for system '<Root>'
struct DW_gate1_T {
  ros_slros2_internal_block_Sub_T obj; // '<S61>/SourceBlock'
  ros_slros2_internal_block_Sub_T obj_c;// '<S20>/SourceBlock'
  ros_slros2_internal_block_Sub_T obj_k;// '<S9>/SourceBlock'
  ros_slros2_internal_block_Pub_T obj_c0;// '<S92>/SinkBlock'
  ros_slros2_internal_block_Pub_T obj_m;// '<S91>/SinkBlock'
  ros_slros2_internal_block_Pub_T obj_d;// '<S71>/SinkBlock'
  uint64_T DelayInput1_DSTATE;         // '<S59>/Delay Input1'
  TOKENSTATE UnitDelay1_DSTATE;        // '<S48>/Unit Delay1'
  TOKENSTATE UnitDelay1_DSTATE_c;      // '<S55>/Unit Delay1'
  uint8_T UnitDelay1_DSTATE_f;         // '<S45>/Unit Delay1'
  uint8_T UnitDelay2_DSTATE;           // '<S39>/Unit Delay2'
  uint8_T UnitDelay_DSTATE;            // '<S44>/Unit Delay'
  uint8_T UnitDelay1_DSTATE_i;         // '<S52>/Unit Delay1'
  uint8_T UnitDelay_DSTATE_a;          // '<S51>/Unit Delay'
  boolean_T UnitDelay_DSTATE_f;        // '<S29>/Unit Delay'
  boolean_T UnitDelay_DSTATE_g;        // '<S45>/Unit Delay'
  boolean_T UnitDelay1_DSTATE_h;       // '<S39>/Unit Delay1'
  boolean_T UnitDelay2_DSTATE_d;       // '<S48>/Unit Delay2'
  boolean_T UnitDelay_DSTATE_j;        // '<S52>/Unit Delay'
  boolean_T UnitDelay2_DSTATE_e;       // '<S55>/Unit Delay2'
  uint8_T is_active_c24_mbrt_lib_level2;// '<S30>/gate'
  boolean_T gate_MODE;                 // '<S3>/gate'
};

// Invariant block signals (default storage)
struct ConstB_gate1_T {
  uint32_T Width;                      // '<S93>/Width'
  uint32_T Width_j;                    // '<S72>/Width'
};

// Parameters (default storage)
struct P_gate1_T_ {
  CHECKPOINTMSG P_cp;                  // Variable: P_cp
                                          //  Referenced by: '<S88>/Constant'

  uint8_T P_seqctr_max;                // Variable: P_seqctr_max
                                          //  Referenced by:
                                          //    '<S30>/gate'
                                          //    '<S39>/Constant'

  uint64_T mbrt_checkpoint_P_cp_id;   // Mask Parameter: mbrt_checkpoint_P_cp_id
                                         //  Referenced by: '<S1>/mbrt_checkpoint'

  uint64_T mbrt_checkpoint_P_cp_id_k;
                                    // Mask Parameter: mbrt_checkpoint_P_cp_id_k
                                       //  Referenced by: '<S6>/mbrt_checkpoint'

  uint64_T DetectChange_vinit;         // Mask Parameter: DetectChange_vinit
                                          //  Referenced by: '<S59>/Delay Input1'

  MUTEX CompareToConstant_const;      // Mask Parameter: CompareToConstant_const
                                         //  Referenced by: '<S37>/Constant'

  TOKENSTATE CompareToConstant_const_o;
                                    // Mask Parameter: CompareToConstant_const_o
                                       //  Referenced by: '<S49>/Constant'

  TOKENSTATE CompareToConstant1_const;
                                     // Mask Parameter: CompareToConstant1_const
                                        //  Referenced by: '<S50>/Constant'

  TOKENSTATE CompareToConstant_const_a;
                                    // Mask Parameter: CompareToConstant_const_a
                                       //  Referenced by: '<S46>/Constant'

  TOKENSTATE CompareToConstant_const_l;
                                    // Mask Parameter: CompareToConstant_const_l
                                       //  Referenced by: '<S56>/Constant'

  TOKENSTATE CompareToConstant1_const_e;
                                   // Mask Parameter: CompareToConstant1_const_e
                                      //  Referenced by: '<S57>/Constant'

  TOKENSTATE CompareToConstant_const_c;
                                    // Mask Parameter: CompareToConstant_const_c
                                       //  Referenced by: '<S53>/Constant'

  TOKENSTATE CompareToConstant_const_d;
                                    // Mask Parameter: CompareToConstant_const_d
                                       //  Referenced by: '<S31>/Constant'

  TOKENSTATE CompareToConstant_const_e;
                                    // Mask Parameter: CompareToConstant_const_e
                                       //  Referenced by: '<S43>/Constant'

  TOKENSTATE CompareToConstant_const_lf;
                                   // Mask Parameter: CompareToConstant_const_lf
                                      //  Referenced by: '<S38>/Constant'

  uint8_T CompareToConstant1_const_a;
                                   // Mask Parameter: CompareToConstant1_const_a
                                      //  Referenced by: '<S47>/Constant'

  uint8_T CompareToConstant1_const_ad;
                                  // Mask Parameter: CompareToConstant1_const_ad
                                     //  Referenced by: '<S54>/Constant'

  SL_Bus_mbsafemsgs_Token Out1_Y0;     // Computed Parameter: Out1_Y0
                                          //  Referenced by: '<S12>/Out1'

  SL_Bus_mbsafemsgs_Token Constant_Value;// Computed Parameter: Constant_Value
                                            //  Referenced by: '<S9>/Constant'

  SL_Bus_mbsafemsgs_Token Out1_Y0_m;   // Computed Parameter: Out1_Y0_m
                                          //  Referenced by: '<S22>/Out1'

  SL_Bus_mbsafemsgs_Token Constant_Value_g;// Computed Parameter: Constant_Value_g
                                              //  Referenced by: '<S20>/Constant'

  SL_Bus_mbsafemsgs_Token Constant_Value_d;// Computed Parameter: Constant_Value_d
                                              //  Referenced by: '<S90>/Constant'

  SL_Bus_mbmadmsgs_CarInputs Out1_Y0_d;// Computed Parameter: Out1_Y0_d
                                          //  Referenced by: '<S68>/Out1'

  SL_Bus_mbmadmsgs_CarInputs Constant_Value_n;// Computed Parameter: Constant_Value_n
                                                 //  Referenced by: '<S70>/Constant'

  SL_Bus_mbmadmsgs_CarInputs Constant_Value_i;// Computed Parameter: Constant_Value_i
                                                 //  Referenced by: '<S61>/Constant'

  SL_Bus_mbsafemsgs_CheckpointSequence Constant_Value_a;// Computed Parameter: Constant_Value_a
                                                           //  Referenced by: '<S73>/Constant'

  SL_Bus_mbsafemsgs_CheckpointSequence Constant_Value_gk;// Computed Parameter: Constant_Value_gk
                                                            //  Referenced by: '<S94>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_g4;// Computed Parameter: Constant_Value_g4
                                                    //  Referenced by: '<S80>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_do;// Computed Parameter: Constant_Value_do
                                                    //  Referenced by: '<S81>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_p;// Computed Parameter: Constant_Value_p
                                                   //  Referenced by: '<S82>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_m;// Computed Parameter: Constant_Value_m
                                                   //  Referenced by: '<S83>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_j;// Computed Parameter: Constant_Value_j
                                                   //  Referenced by: '<S84>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_h;// Computed Parameter: Constant_Value_h
                                                   //  Referenced by: '<S85>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_o;// Computed Parameter: Constant_Value_o
                                                   //  Referenced by: '<S101>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_nb;// Computed Parameter: Constant_Value_nb
                                                    //  Referenced by: '<S102>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_my;// Computed Parameter: Constant_Value_my
                                                    //  Referenced by: '<S103>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_ml;// Computed Parameter: Constant_Value_ml
                                                    //  Referenced by: '<S104>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_f;// Computed Parameter: Constant_Value_f
                                                   //  Referenced by: '<S105>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_b;// Computed Parameter: Constant_Value_b
                                                   //  Referenced by: '<S106>/Constant'

  struct_XHrCZ90cAs7dvf8ayjOHL gate_P_v;// Expression: P_v
                                           //  Referenced by: '<S30>/gate'

  uint64_T Constant1_Value;            // Expression: uint64(1)
                                          //  Referenced by: '<S72>/Constant1'

  uint64_T Constant1_Value_e;          // Expression: uint64(1)
                                          //  Referenced by: '<S93>/Constant1'

  TOKENSTATE Constant1_Value_c;        // Expression: TOKENSTATE.LOSS
                                          //  Referenced by: '<S44>/Constant1'

  TOKENSTATE Constant2_Value;          // Expression: TOKENSTATE.NEW
                                          //  Referenced by: '<S45>/Constant2'

  TOKENSTATE Constant6_Value;          // Expression: TOKENSTATE.NONE
                                          //  Referenced by: '<S45>/Constant6'

  TOKENSTATE Constant1_Value_p;        // Expression: TOKENSTATE.LOSS
                                          //  Referenced by: '<S51>/Constant1'

  TOKENSTATE Constant2_Value_p;        // Expression: TOKENSTATE.NEW
                                          //  Referenced by: '<S52>/Constant2'

  TOKENSTATE Constant6_Value_b;        // Expression: TOKENSTATE.NONE
                                          //  Referenced by: '<S52>/Constant6'

  TOKENSTATE UnitDelay1_InitialCondition;// Expression: TOKENSTATE.NONE
                                            //  Referenced by: '<S48>/Unit Delay1'

  TOKENSTATE UnitDelay1_InitialCondition_e;// Expression: TOKENSTATE.NONE
                                              //  Referenced by: '<S55>/Unit Delay1'

  boolean_T txMessageEn_Y0;            // Expression: false
                                          //  Referenced by: '<S30>/txMessageEn'

  boolean_T txTokenEn_Y0;              // Expression: false
                                          //  Referenced by: '<S30>/txTokenEn'

  boolean_T healthFunction_Y0;         // Computed Parameter: healthFunction_Y0
                                          //  Referenced by: '<S30>/healthFunction'

  boolean_T UnitDelay_InitialCondition;// Expression: P_v.initEn
                                          //  Referenced by: '<S45>/Unit Delay'

  boolean_T UnitDelay1_InitialCondition_l;// Expression: false
                                             //  Referenced by: '<S39>/Unit Delay1'

  boolean_T UnitDelay2_InitialCondition;
                              // Computed Parameter: UnitDelay2_InitialCondition
                                 //  Referenced by: '<S48>/Unit Delay2'

  boolean_T UnitDelay_InitialCondition_j;// Expression: P_v.initEn
                                            //  Referenced by: '<S52>/Unit Delay'

  boolean_T UnitDelay2_InitialCondition_j;
                            // Computed Parameter: UnitDelay2_InitialCondition_j
                               //  Referenced by: '<S55>/Unit Delay2'

  boolean_T Constant4_Value;           // Expression: false
                                          //  Referenced by: '<S45>/Constant4'

  boolean_T Constant4_Value_j;         // Expression: false
                                          //  Referenced by: '<S52>/Constant4'

  boolean_T UnitDelay_InitialCondition_n;
                             // Computed Parameter: UnitDelay_InitialCondition_n
                                //  Referenced by: '<S29>/Unit Delay'

  boolean_T Constant_Value_l;          // Expression: true
                                          //  Referenced by: '<S72>/Constant'

  boolean_T health_Value;              // Computed Parameter: health_Value
                                          //  Referenced by: '<S88>/health'

  boolean_T Constant_Value_c;          // Expression: true
                                          //  Referenced by: '<S93>/Constant'

  uint8_T Constant1_Value_i;           // Expression: uint8(2)
                                          //  Referenced by: '<S39>/Constant1'

  uint8_T Constant3_Value;             // Expression: uint8(0)
                                          //  Referenced by: '<S39>/Constant3'

  uint8_T Bias_Bias;                   // Expression: uint8(1)
                                          //  Referenced by: '<S44>/Bias'

  uint8_T Constant_Value_k;            // Expression: uint8(0)
                                          //  Referenced by: '<S44>/Constant'

  uint8_T Bias_Bias_p;                 // Expression: uint8(1)
                                          //  Referenced by: '<S51>/Bias'

  uint8_T Constant_Value_j3;           // Expression: uint8(0)
                                          //  Referenced by: '<S51>/Constant'

  uint8_T UnitDelay1_InitialCondition_k;
                            // Computed Parameter: UnitDelay1_InitialCondition_k
                               //  Referenced by: '<S45>/Unit Delay1'

  uint8_T UnitDelay2_InitialCondition_b;// Expression: P_v.ch
                                           //  Referenced by: '<S39>/Unit Delay2'

  uint8_T UnitDelay_InitialCondition_jk;
                            // Computed Parameter: UnitDelay_InitialCondition_jk
                               //  Referenced by: '<S44>/Unit Delay'

  uint8_T UnitDelay1_InitialCondition_d;
                            // Computed Parameter: UnitDelay1_InitialCondition_d
                               //  Referenced by: '<S52>/Unit Delay1'

  uint8_T UnitDelay_InitialCondition_g;
                             // Computed Parameter: UnitDelay_InitialCondition_g
                                //  Referenced by: '<S51>/Unit Delay'

  uint8_T carid_Value;                 // Expression: uint8(0)
                                          //  Referenced by: '<S69>/carid'

};

// Real-time Model Data Structure
struct tag_RTM_gate1_T {
  const char_T * volatile errorStatus;
};

extern const ConstB_gate1_T gate1_ConstB;// constant block i/o

// Class declaration for model gate1
class gate1 final
{
  // public data and function members
 public:
  // Copy Constructor
  gate1(gate1 const&) = delete;

  // Assignment Operator
  gate1& operator= (gate1 const&) & = delete;

  // Move Constructor
  gate1(gate1 &&) = delete;

  // Move Assignment Operator
  gate1& operator= (gate1 &&) = delete;

  // Real-Time Model get method
  RT_MODEL_gate1_T * getRTM();

  // model initialize function
  void initialize();

  // model step function
  void step();

  // model terminate function
  void terminate();

  // Constructor
  gate1();

  // Destructor
  ~gate1();

  // private data and function members
 private:
  // Block signals
  B_gate1_T gate1_B;

  // Block states
  DW_gate1_T gate1_DW;

  // Tunable parameters
  static P_gate1_T gate1_P;

  // private member function(s) for subsystem '<S1>/MATLAB Function1'
  void gate1_MATLABFunction1(const SL_Bus_mbsafemsgs_Token *rtu_rosmsg, const
    CHECKPOINTSEQUENCEMSG *rtu_cpseq, TOKEN *rty_msg);
  MUTEX gate1_convert_to_enum_MUTEX(int32_T input);

  // private member function(s) for subsystem '<S10>/MATLAB Function1'
  static void gate1_MATLABFunction1_n(uint64_T rtu_seqctr, const
    SL_Bus_builtin_interfaces_Time *rtu_time, CHECKPOINTMSG *rty_msg);

  // private member function(s) for subsystem '<S1>/mbrt_checkpoint'
  void gate1_mbrt_checkpoint(const TOKEN *rtu_signalIn, uint64_T rtu_seqctr,
    const uint32_T rtu_array[8], TOKEN *rty_signalOut, CHECKPOINTMSG *rty_cp,
    uint64_T rtp_P_cp_id, B_mbrt_checkpoint_gate1_T *localB);

  // private member function(s) for subsystem '<Root>'
  MUTEX gate1_convert_to_enum_MUTEX_i(int32_T input);
  void gate1_SystemCore_setup(ros_slros2_internal_block_Sub_T *obj);
  void gate1_SystemCore_setup_i(ros_slros2_internal_block_Sub_T *obj);
  void gate1_SystemCore_setup_idvm(ros_slros2_internal_block_Pub_T *obj);
  void gate1_SystemCore_setup_idvmn(ros_slros2_internal_block_Pub_T *obj);
  void gate1_SystemCore_setup_idv(ros_slros2_internal_block_Pub_T *obj);
  void gate1_SystemCore_setup_id(ros_slros2_internal_block_Sub_T *obj);

  // Real-Time Model
  RT_MODEL_gate1_T gate1_M;
};

extern volatile boolean_T stopRequested;
extern volatile boolean_T runModel;

//-
//  These blocks were eliminated from the model due to optimizations:
//
//  Block '<S32>/Compare' : Unused code path elimination
//  Block '<S32>/Constant' : Unused code path elimination
//  Block '<S33>/Compare' : Unused code path elimination
//  Block '<S33>/Constant' : Unused code path elimination
//  Block '<S30>/OR' : Unused code path elimination
//  Block '<S11>/Data Type Conversion' : Eliminate redundant data type conversion
//  Block '<S11>/Data Type Conversion3' : Eliminate redundant data type conversion
//  Block '<S11>/Data Type Conversion4' : Eliminate redundant data type conversion
//  Block '<S72>/Data Type Conversion' : Eliminate redundant data type conversion
//  Block '<S74>/Data Type Conversion' : Eliminate redundant data type conversion
//  Block '<S75>/Data Type Conversion' : Eliminate redundant data type conversion
//  Block '<S76>/Data Type Conversion' : Eliminate redundant data type conversion
//  Block '<S77>/Data Type Conversion' : Eliminate redundant data type conversion
//  Block '<S78>/Data Type Conversion' : Eliminate redundant data type conversion
//  Block '<S79>/Data Type Conversion' : Eliminate redundant data type conversion
//  Block '<S95>/Data Type Conversion1' : Eliminate redundant data type conversion
//  Block '<S96>/Data Type Conversion1' : Eliminate redundant data type conversion
//  Block '<S97>/Data Type Conversion1' : Eliminate redundant data type conversion
//  Block '<S98>/Data Type Conversion1' : Eliminate redundant data type conversion
//  Block '<S99>/Data Type Conversion1' : Eliminate redundant data type conversion
//  Block '<S100>/Data Type Conversion1' : Eliminate redundant data type conversion
//  Block '<S89>/Data Type Conversion' : Eliminate redundant data type conversion
//  Block '<S89>/Data Type Conversion3' : Eliminate redundant data type conversion
//  Block '<S89>/Data Type Conversion4' : Eliminate redundant data type conversion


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
//  '<Root>' : 'gate1'
//  '<S1>'   : 'gate1/Subsystem'
//  '<S2>'   : 'gate1/Subsystem1'
//  '<S3>'   : 'gate1/mbrt_gate_interface'
//  '<S4>'   : 'gate1/receive carinputs'
//  '<S5>'   : 'gate1/send carinputs'
//  '<S6>'   : 'gate1/send token'
//  '<S7>'   : 'gate1/Subsystem/Extract seqctr mutex'
//  '<S8>'   : 'gate1/Subsystem/MATLAB Function1'
//  '<S9>'   : 'gate1/Subsystem/Subscribe'
//  '<S10>'  : 'gate1/Subsystem/bus conversion'
//  '<S11>'  : 'gate1/Subsystem/mbrt_checkpoint'
//  '<S12>'  : 'gate1/Subsystem/Subscribe/Enabled Subsystem'
//  '<S13>'  : 'gate1/Subsystem/bus conversion/MATLAB Function1'
//  '<S14>'  : 'gate1/Subsystem/bus conversion/MATLAB Function2'
//  '<S15>'  : 'gate1/Subsystem/bus conversion/MATLAB Function3'
//  '<S16>'  : 'gate1/Subsystem/bus conversion/MATLAB Function4'
//  '<S17>'  : 'gate1/Subsystem/bus conversion/MATLAB Function5'
//  '<S18>'  : 'gate1/Subsystem/bus conversion/MATLAB Function6'
//  '<S19>'  : 'gate1/Subsystem1/MATLAB Function1'
//  '<S20>'  : 'gate1/Subsystem1/Subscribe'
//  '<S21>'  : 'gate1/Subsystem1/bus conversion'
//  '<S22>'  : 'gate1/Subsystem1/Subscribe/Enabled Subsystem'
//  '<S23>'  : 'gate1/Subsystem1/bus conversion/MATLAB Function1'
//  '<S24>'  : 'gate1/Subsystem1/bus conversion/MATLAB Function2'
//  '<S25>'  : 'gate1/Subsystem1/bus conversion/MATLAB Function3'
//  '<S26>'  : 'gate1/Subsystem1/bus conversion/MATLAB Function4'
//  '<S27>'  : 'gate1/Subsystem1/bus conversion/MATLAB Function5'
//  '<S28>'  : 'gate1/Subsystem1/bus conversion/MATLAB Function6'
//  '<S29>'  : 'gate1/mbrt_gate_interface/enable on first receive'
//  '<S30>'  : 'gate1/mbrt_gate_interface/gate'
//  '<S31>'  : 'gate1/mbrt_gate_interface/gate/Compare To Constant'
//  '<S32>'  : 'gate1/mbrt_gate_interface/gate/Compare To Constant1'
//  '<S33>'  : 'gate1/mbrt_gate_interface/gate/Compare To Constant2'
//  '<S34>'  : 'gate1/mbrt_gate_interface/gate/enable channel output'
//  '<S35>'  : 'gate1/mbrt_gate_interface/gate/gate'
//  '<S36>'  : 'gate1/mbrt_gate_interface/gate/token state'
//  '<S37>'  : 'gate1/mbrt_gate_interface/gate/enable channel output/Compare To Constant'
//  '<S38>'  : 'gate1/mbrt_gate_interface/gate/token state/Compare To Constant'
//  '<S39>'  : 'gate1/mbrt_gate_interface/gate/token state/expected seqctr for new token'
//  '<S40>'  : 'gate1/mbrt_gate_interface/gate/token state/receive token0'
//  '<S41>'  : 'gate1/mbrt_gate_interface/gate/token state/receive token1'
//  '<S42>'  : 'gate1/mbrt_gate_interface/gate/token state/token state'
//  '<S43>'  : 'gate1/mbrt_gate_interface/gate/token state/expected seqctr for new token/Compare To Constant'
//  '<S44>'  : 'gate1/mbrt_gate_interface/gate/token state/receive token0/Token Loss Detection'
//  '<S45>'  : 'gate1/mbrt_gate_interface/gate/token state/receive token0/Token Receive Detection'
//  '<S46>'  : 'gate1/mbrt_gate_interface/gate/token state/receive token0/Token Loss Detection/Compare To Constant'
//  '<S47>'  : 'gate1/mbrt_gate_interface/gate/token state/receive token0/Token Loss Detection/Compare To Constant1'
//  '<S48>'  : 'gate1/mbrt_gate_interface/gate/token state/receive token0/Token Loss Detection/Loss Detection Enable Trigger'
//  '<S49>'  : 'gate1/mbrt_gate_interface/gate/token state/receive token0/Token Loss Detection/Loss Detection Enable Trigger/Compare To Constant'
//  '<S50>'  : 'gate1/mbrt_gate_interface/gate/token state/receive token0/Token Loss Detection/Loss Detection Enable Trigger/Compare To Constant1'
//  '<S51>'  : 'gate1/mbrt_gate_interface/gate/token state/receive token1/Token Loss Detection'
//  '<S52>'  : 'gate1/mbrt_gate_interface/gate/token state/receive token1/Token Receive Detection'
//  '<S53>'  : 'gate1/mbrt_gate_interface/gate/token state/receive token1/Token Loss Detection/Compare To Constant'
//  '<S54>'  : 'gate1/mbrt_gate_interface/gate/token state/receive token1/Token Loss Detection/Compare To Constant1'
//  '<S55>'  : 'gate1/mbrt_gate_interface/gate/token state/receive token1/Token Loss Detection/Loss Detection Enable Trigger'
//  '<S56>'  : 'gate1/mbrt_gate_interface/gate/token state/receive token1/Token Loss Detection/Loss Detection Enable Trigger/Compare To Constant'
//  '<S57>'  : 'gate1/mbrt_gate_interface/gate/token state/receive token1/Token Loss Detection/Loss Detection Enable Trigger/Compare To Constant1'
//  '<S58>'  : 'gate1/receive carinputs/Bus conversion'
//  '<S59>'  : 'gate1/receive carinputs/Detect Change'
//  '<S60>'  : 'gate1/receive carinputs/MATLAB Function'
//  '<S61>'  : 'gate1/receive carinputs/Subscribe'
//  '<S62>'  : 'gate1/receive carinputs/Bus conversion/MATLAB Function'
//  '<S63>'  : 'gate1/receive carinputs/Bus conversion/MATLAB Function1'
//  '<S64>'  : 'gate1/receive carinputs/Bus conversion/MATLAB Function2'
//  '<S65>'  : 'gate1/receive carinputs/Bus conversion/MATLAB Function3'
//  '<S66>'  : 'gate1/receive carinputs/Bus conversion/MATLAB Function4'
//  '<S67>'  : 'gate1/receive carinputs/Bus conversion/MATLAB Function5'
//  '<S68>'  : 'gate1/receive carinputs/Subscribe/Enabled Subsystem'
//  '<S69>'  : 'gate1/send carinputs/ROS Publish'
//  '<S70>'  : 'gate1/send carinputs/ROS Publish/Blank Message'
//  '<S71>'  : 'gate1/send carinputs/ROS Publish/Publish'
//  '<S72>'  : 'gate1/send carinputs/ROS Publish/generate cpseq'
//  '<S73>'  : 'gate1/send carinputs/ROS Publish/generate cpseq/Blank Message2'
//  '<S74>'  : 'gate1/send carinputs/ROS Publish/generate cpseq/cp1'
//  '<S75>'  : 'gate1/send carinputs/ROS Publish/generate cpseq/cp2'
//  '<S76>'  : 'gate1/send carinputs/ROS Publish/generate cpseq/cp3'
//  '<S77>'  : 'gate1/send carinputs/ROS Publish/generate cpseq/cp4'
//  '<S78>'  : 'gate1/send carinputs/ROS Publish/generate cpseq/cp5'
//  '<S79>'  : 'gate1/send carinputs/ROS Publish/generate cpseq/cp6'
//  '<S80>'  : 'gate1/send carinputs/ROS Publish/generate cpseq/cp1/Blank Message'
//  '<S81>'  : 'gate1/send carinputs/ROS Publish/generate cpseq/cp2/Blank Message'
//  '<S82>'  : 'gate1/send carinputs/ROS Publish/generate cpseq/cp3/Blank Message'
//  '<S83>'  : 'gate1/send carinputs/ROS Publish/generate cpseq/cp4/Blank Message'
//  '<S84>'  : 'gate1/send carinputs/ROS Publish/generate cpseq/cp5/Blank Message'
//  '<S85>'  : 'gate1/send carinputs/ROS Publish/generate cpseq/cp6/Blank Message'
//  '<S86>'  : 'gate1/send token/Extract seqctr mutex'
//  '<S87>'  : 'gate1/send token/ROS Publish'
//  '<S88>'  : 'gate1/send token/Subsystem'
//  '<S89>'  : 'gate1/send token/mbrt_checkpoint'
//  '<S90>'  : 'gate1/send token/ROS Publish/Blank Message'
//  '<S91>'  : 'gate1/send token/ROS Publish/Publish'
//  '<S92>'  : 'gate1/send token/ROS Publish/Publish1'
//  '<S93>'  : 'gate1/send token/ROS Publish/generate cpseq'
//  '<S94>'  : 'gate1/send token/ROS Publish/generate cpseq/Blank Message2'
//  '<S95>'  : 'gate1/send token/ROS Publish/generate cpseq/cp1'
//  '<S96>'  : 'gate1/send token/ROS Publish/generate cpseq/cp2'
//  '<S97>'  : 'gate1/send token/ROS Publish/generate cpseq/cp3'
//  '<S98>'  : 'gate1/send token/ROS Publish/generate cpseq/cp4'
//  '<S99>'  : 'gate1/send token/ROS Publish/generate cpseq/cp5'
//  '<S100>' : 'gate1/send token/ROS Publish/generate cpseq/cp6'
//  '<S101>' : 'gate1/send token/ROS Publish/generate cpseq/cp1/Blank Message'
//  '<S102>' : 'gate1/send token/ROS Publish/generate cpseq/cp2/Blank Message'
//  '<S103>' : 'gate1/send token/ROS Publish/generate cpseq/cp3/Blank Message'
//  '<S104>' : 'gate1/send token/ROS Publish/generate cpseq/cp4/Blank Message'
//  '<S105>' : 'gate1/send token/ROS Publish/generate cpseq/cp5/Blank Message'
//  '<S106>' : 'gate1/send token/ROS Publish/generate cpseq/cp6/Blank Message'

#endif                                 // RTW_HEADER_gate1_h_

//
// File trailer for generated code.
//
// [EOF]
//
