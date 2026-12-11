//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: c07_car0.h
//
// Code generated for Simulink model 'c07_car0'.
//
// Model version                  : 5.37
// Simulink Coder version         : 24.1 (R2024a) 19-Nov-2023
// C/C++ source code generated on : Thu May  9 11:19:53 2024
//
// Target selection: ert.tlc
// Embedded hardware selection: Intel->x86-64 (Linux 64)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#ifndef c07_car0_h_
#define c07_car0_h_
#include <cmath>
#include <time.h>
#include <cstdlib>
#include "rtwtypes.h"
#include "rt_nonfinite.h"
#include "mbsafe-tp.hpp"
#include "slros2_initialize.h"
#include "c07_car0_types.h"
#include "CheckpointSequenceMsg.h"

extern "C"
{

#include "rtGetInf.h"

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
struct B_c07_car0_T {
  SL_Bus_mbmadmsgs_DriveManeuver In1;  // '<S45>/In1'
  SL_Bus_mbmadmsgs_DriveManeuver rtb_SourceBlock_o2_m;
  real32_T rtb_msg_coefs[1600];
  SL_Bus_mbmadmsgs_CarOutputsExtList In1_o;// '<S37>/In1'
  SL_Bus_mbmadmsgs_CarOutputsExtList rtb_SourceBlock_o2_f_c;
  SL_Bus_mbmadmsgs_CarInputs BusAssignment;// '<S25>/Bus Assignment'
  SL_Bus_mbsafemsgs_CheckpointSequence BusAssignment_b;// '<S36>/Bus Assignment' 
  SL_Bus_mbsafemsgs_Checkpoint Assignment[23];// '<S38>/Assignment'
  real32_T rtb_msg_points[600];
  real32_T d[200];
  CHECKPOINTSEQUENCEMSG cpseq;         // '<S24>/Constant3'
  SL_Bus_mbsafemsgs_Checkpoint Selector;// '<S29>/Selector'
  real32_T c[8];
  real32_T c_k[8];
  char_T b_zeroDelimTopic[26];
  char_T b_zeroDelimTopic_c[24];
  real32_T cd1[6];
  real32_T cd2[6];
  real32_T a[6];
  char_T b_zeroDelimTopic_b[20];
  real32_T w_e[5];                     // '<S11>/Target Course'
  char_T b_zeroDelimTopic_p[19];
  real_T a_c;
  real_T b_a;
  real_T a_tmp;
  real32_T d12[2];
  real32_T sdv[2];
  real32_T sddv[2];
  uint64_T seqctr;                     // '<S38>/Data Type Conversion'
  uint64_T seqctr_j;                   // '<S29>/Data Type Conversion'
  uint32_T DataTypeConversion2[8];     // '<S38>/Data Type Conversion2'
  uint32_T DataTypeConversion2_c[8];   // '<S29>/Data Type Conversion2'
  uint8_T uint32Array[8];              // '<S31>/MATLAB Function'
  real32_T pedals;                     // '<S24>/Constant1'
  real32_T steering;                   // '<S24>/Constant2'
  real32_T ui;                         // '<S23>/ui'
  real32_T Saturation;                 // '<S10>/Saturation'
  real32_T Gain1;                      // '<S16>/Gain1'
  int32_T mbrt_gettime_ext[2];         // '<S38>/mbrt_gettime_ext'
  int32_T mbrt_gettime_ext_l[2];       // '<S29>/mbrt_gettime_ext'
  real32_T dmin;
  real32_T x12;
  real32_T dx;
  real32_T ddd;
  real32_T deltax;
  real32_T t;
  real32_T w;                          // '<S5>/Switch'
  real32_T e;                          // '<S20>/e'
  real32_T Switch;                     // '<S9>/Switch'
  real32_T wp;                         // '<S15>/poly5_ff'
  real32_T d12_tmp;
  real32_T ddd_tmp;
  real32_T dx_f;
  real32_T y;
  real32_T y_g;
  real32_T f;
  real32_T f1;
  int32_T n;
  int32_T bidx1;
  int32_T i;
  int32_T c_tmp;
  int32_T c_tmp_g;
  int32_T b;
  int32_T c_tmp_m;
  int32_T c_tmp_n;
  int32_T y_tmp;
  int32_T i_p;
  int32_T i1;
  uint32_T u;
  uint8_T cmd;                         // '<S24>/Constant'
  uint8_T cmd_l;                       // '<S5>/Drive Comand'
  boolean_T b_varargout_1;
  boolean_T b_varargout_1_j;
};

// Block states (default storage) for system '<Root>'
struct DW_c07_car0_T {
  ros_slros2_internal_block_Pub_T obj; // '<S34>/SinkBlock'
  ros_slros2_internal_block_Pub_T obj_g;// '<S28>/SinkBlock'
  ros_slros2_internal_block_Sub_T obj_d;// '<S44>/SourceBlock'
  ros_slros2_internal_block_Sub_T obj_i;// '<S35>/SourceBlock'
  real32_T uiold_DSTATE;               // '<S21>/uiold'
  real32_T uiold_DSTATE_b;             // '<S23>/uiold'
  real32_T DiscreteTimeIntegrator_DSTATE;// '<S10>/Discrete-Time Integrator'
  real32_T int1_DSTATE;                // '<S18>/int1'
  real32_T UnitDelay1_DSTATE;          // '<S16>/Unit Delay1'
  real32_T UnitDelay_DSTATE;           // '<S16>/Unit Delay'
  real32_T DiscreteTimeIntegrator_DSTATE_g;// '<S9>/Discrete-Time Integrator'
  real32_T c[6];                       // '<S15>/poly5_ff'
  real32_T cff[6];                     // '<S15>/poly5_ff'
  real32_T te;                         // '<S15>/poly5_ff'
  boolean_T UnitDelay_DSTATE_l;        // '<S42>/Unit Delay'
  boolean_T UnitDelay_DSTATE_n;        // '<S33>/Unit Delay'
  boolean_T LoopBreak_DSTATE;          // '<S12>/Loop Break'
  boolean_T UnitDelay2_DSTATE;         // '<S16>/Unit Delay2'
  boolean_T c_not_empty;               // '<S15>/poly5_ff'
  boolean_T MotionControlandcarinputsmsg_MO;
                                   // '<Root>/Motion Control and carinputs msg'
  boolean_T PositionControl_MODE;      // '<S5>/Position Control '
  boolean_T Gvp1_MODE;                 // '<S15>/Gvp1'
};

// Invariant block signals (default storage)
struct ConstB_c07_car0_T {
  uint32_T Width;                      // '<S36>/Width'
  uint32_T Width_n;                    // '<S26>/Width'
};

// External inputs (root inport signals with default storage)
struct ExtU_c07_car0_T {
  DRIVEMANEUVER maneuver1;             // '<Root>/maneuver1'
  CAROUTPUTSEXT caroutputsextlist1[2]; // '<Root>/caroutputsextlist1'
};

// External outputs (root outports fed by signals with default storage)
struct ExtY_c07_car0_T {
  boolean_T default_j;                 // '<Root>/default'
  CARINPUTS carinputs1;                // '<Root>/carinputs1'
};

// Parameters (default storage)
struct P_c07_car0_T_ {
  CHECKPOINTSEQUENCEMSG P_cpseq;       // Variable: P_cpseq
                                          //  Referenced by:
                                          //    '<S5>/Constant'
                                          //    '<S42>/Constant'
                                          //    '<S24>/Constant3'

  real_T P_cv_Ti;                      // Variable: P_cv_Ti
                                          //  Referenced by: '<S15>/poly5_ff'

  real_T P_cy_delta_Tt;                // Variable: P_cy_delta_Tt
                                          //  Referenced by: '<S11>/Target Course'

  real_T P_p_T;                        // Variable: P_p_T
                                          //  Referenced by: '<S15>/poly5_ff'

  real_T P_p_Tt;                       // Variable: P_p_Tt
                                          //  Referenced by: '<S15>/poly5_ff'

  real32_T P_cx_k;                     // Variable: P_cx_k
                                          //  Referenced by: '<S10>/Feed-Back Control'

  real32_T P_cy_v_min;                 // Variable: P_cy_v_min
                                          //  Referenced by: '<S9>/Positive case'

  real32_T P_p_delta_max;              // Variable: P_p_delta_max
                                          //  Referenced by: '<S9>/Saturation'

  real32_T P_p_delta_min;              // Variable: P_p_delta_min
                                          //  Referenced by: '<S9>/Saturation'

  real32_T P_p_un_max;                 // Variable: P_p_un_max
                                          //  Referenced by: '<S12>/Saturation'

  real32_T P_p_un_min;                 // Variable: P_p_un_min
                                          //  Referenced by: '<S12>/Saturation'

  uint8_T CarInputsCmdForward;         // Variable: CarInputsCmdForward
                                          //  Referenced by: '<S5>/Drive Comand'

  uint8_T CarInputsCmdHalt;            // Variable: CarInputsCmdHalt
                                          //  Referenced by:
                                          //    '<S5>/Drive Comand'
                                          //    '<S24>/Constant'

  uint8_T CarInputsCmdReverse;         // Variable: CarInputsCmdReverse
                                          //  Referenced by: '<S5>/Drive Comand'

  uint8_T CarInputsCmdSlow;            // Variable: CarInputsCmdSlow
                                          //  Referenced by: '<S5>/Drive Comand'

  uint8_T ManeuverTypeBreakupLaneChange;
                                      // Variable: ManeuverTypeBreakupLaneChange
                                         //  Referenced by: '<S5>/Drive Comand'

  uint8_T ManeuverTypeLaneChange;      // Variable: ManeuverTypeLaneChange
                                          //  Referenced by: '<S5>/Drive Comand'

  uint8_T ManeuverTypePark;            // Variable: ManeuverTypePark
                                          //  Referenced by:
                                          //    '<S5>/Drive Comand'
                                          //    '<S7>/Constant'

  uint8_T ManeuverTypePathFollow;      // Variable: ManeuverTypePathFollow
                                          //  Referenced by: '<S5>/Drive Comand'

  SL_Bus_mbmadmsgs_DriveManeuver Out1_Y0;// Computed Parameter: Out1_Y0
                                            //  Referenced by: '<S45>/Out1'

  SL_Bus_mbmadmsgs_DriveManeuver Constant_Value;// Computed Parameter: Constant_Value
                                                   //  Referenced by: '<S44>/Constant'

  SL_Bus_mbmadmsgs_CarOutputsExtList Out1_Y0_f;// Computed Parameter: Out1_Y0_f
                                                  //  Referenced by: '<S37>/Out1'

  SL_Bus_mbmadmsgs_CarOutputsExtList Constant_Value_k;// Computed Parameter: Constant_Value_k
                                                         //  Referenced by: '<S35>/Constant'

  SL_Bus_mbmadmsgs_CarInputs Constant_Value_kq;// Computed Parameter: Constant_Value_kq
                                                  //  Referenced by: '<S27>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_a;// Computed Parameter: Constant_Value_a
                                                   //  Referenced by: '<S30>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_f;// Computed Parameter: Constant_Value_f
                                                   //  Referenced by: '<S39>/Constant'

  CTRLREFERENCE ctrlref_Y0;            // Computed Parameter: ctrlref_Y0
                                          //  Referenced by: '<S1>/ctrlref'

  real_T poly5_ff_P_cv_kr;             // Expression: P_cv_kr
                                          //  Referenced by: '<S15>/poly5_ff'

  real_T poly5_ff_P_p_k;               // Expression: P_p_k
                                          //  Referenced by: '<S15>/poly5_ff'

  real_T TargetCourse_P_p_l;           // Expression: P_p_l
                                          //  Referenced by: '<S11>/Target Course'

  uint64_T Constant_Value_l;           // Expression: P_cur_cpid
                                          //  Referenced by: '<S29>/Constant'

  uint64_T Constant1_Value;            // Expression: P_cur_cpid
                                          //  Referenced by: '<S29>/Constant1'

  uint64_T Constant1_Value_l;          // Expression: P_cur_cpid
                                          //  Referenced by: '<S26>/Constant1'

  uint64_T Constant_Value_j;           // Expression: P_cur_cpid
                                          //  Referenced by: '<S38>/Constant'

  uint64_T Constant1_Value_e;          // Expression: P_cur_cpid
                                          //  Referenced by: '<S38>/Constant1'

  uint64_T Constant1_Value_o;          // Expression: P_cur_cpid
                                          //  Referenced by: '<S36>/Constant1'

  real32_T Positivecase_UpperSat;   // Computed Parameter: Positivecase_UpperSat
                                       //  Referenced by: '<S9>/Positive case'

  real32_T Negativecase_UpperSat;   // Computed Parameter: Negativecase_UpperSat
                                       //  Referenced by: '<S9>/Negative case'

  real32_T Negativecase_LowerSat;   // Computed Parameter: Negativecase_LowerSat
                                       //  Referenced by: '<S9>/Negative case'

  real32_T kpsi_Gain;                  // Computed Parameter: kpsi_Gain
                                          //  Referenced by: '<S9>/kpsi'

  real32_T Switch_Threshold;           // Computed Parameter: Switch_Threshold
                                          //  Referenced by: '<S9>/Switch'

  real32_T kff_Gain;                   // Expression: P_p_l
                                          //  Referenced by: '<S9>/kff'

  real32_T ky_Gain;                    // Computed Parameter: ky_Gain
                                          //  Referenced by: '<S9>/ky'

  real32_T DiscreteTimeIntegrator_gainval;
                           // Computed Parameter: DiscreteTimeIntegrator_gainval
                              //  Referenced by: '<S9>/Discrete-Time Integrator'

  real32_T DiscreteTimeIntegrator_IC;
                                // Computed Parameter: DiscreteTimeIntegrator_IC
                                   //  Referenced by: '<S9>/Discrete-Time Integrator'

  real32_T ki_Gain;                    // Computed Parameter: ki_Gain
                                          //  Referenced by: '<S9>/ki'

  real32_T deltamax_Gain;              // Computed Parameter: deltamax_Gain
                                          //  Referenced by: '<S9>/deltamax'

  real32_T Constant1_Value_m;          // Expression: single(0)
                                          //  Referenced by: '<S16>/Constant1'

  real32_T uvp_Y0;                     // Computed Parameter: uvp_Y0
                                          //  Referenced by: '<S16>/uvp'

  real32_T UnitDelay1_InitialCondition;// Expression: single(0)
                                          //  Referenced by: '<S16>/Unit Delay1'

  real32_T Gain_Gain;                  // Computed Parameter: Gain_Gain
                                          //  Referenced by: '<S16>/Gain'

  real32_T UnitDelay_InitialCondition; // Expression: single(0)
                                          //  Referenced by: '<S16>/Unit Delay'

  real32_T Gain2_Gain;                 // Computed Parameter: Gain2_Gain
                                          //  Referenced by: '<S16>/Gain2'

  real32_T Gain1_Gain;                 // Computed Parameter: Gain1_Gain
                                          //  Referenced by: '<S16>/Gain1'

  real32_T int1_gainval;               // Computed Parameter: int1_gainval
                                          //  Referenced by: '<S18>/int1'

  real32_T int1_IC;                    // Computed Parameter: int1_IC
                                          //  Referenced by: '<S18>/int1'

  real32_T Constant1_Value_mz;         // Expression: single(1)
                                          //  Referenced by: '<S18>/Constant1'

  real32_T Constant_Value_e;           // Expression: single(0)
                                          //  Referenced by: '<S10>/Constant'

  real32_T u_Y0;                       // Computed Parameter: u_Y0
                                          //  Referenced by: '<S10>/u'

  real32_T DiscreteTimeIntegrator_gainva_a;
                          // Computed Parameter: DiscreteTimeIntegrator_gainva_a
                             //  Referenced by: '<S10>/Discrete-Time Integrator'

  real32_T DiscreteTimeIntegrator_IC_g;
                              // Computed Parameter: DiscreteTimeIntegrator_IC_g
                                 //  Referenced by: '<S10>/Discrete-Time Integrator'

  real32_T Saturation_UpperSat;        // Expression: P_p_k
                                          //  Referenced by: '<S10>/Saturation'

  real32_T Saturation_LowerSat;       // Computed Parameter: Saturation_LowerSat
                                         //  Referenced by: '<S10>/Saturation'

  real32_T u_Y0_p;                     // Computed Parameter: u_Y0_p
                                          //  Referenced by: '<S23>/u'

  real32_T dtTi_Gain;                  // Computed Parameter: dtTi_Gain
                                          //  Referenced by: '<S23>/dt Ti'

  real32_T uiold_InitialCondition;     // Expression: single(0)
                                          //  Referenced by: '<S23>/uiold'

  real32_T uiold_InitialCondition_d;   // Expression: single(0)
                                          //  Referenced by: '<S21>/uiold'

  real32_T TdTa_Gain;                  // Computed Parameter: TdTa_Gain
                                          //  Referenced by: '<S21>/Td Ta'

  real32_T kp_Gain;                    // Expression: P_cv_kr
                                          //  Referenced by: '<S20>/kp'

  real32_T Constant1_Value_n;          // Expression: single(0.0)
                                          //  Referenced by: '<S24>/Constant1'

  real32_T Constant2_Value;            // Expression: single(0.0)
                                          //  Referenced by: '<S24>/Constant2'

  uint32_T default_Value;              // Computed Parameter: default_Value
                                          //  Referenced by: '<S31>/default'

  uint32_T default_Value_i;            // Computed Parameter: default_Value_i
                                          //  Referenced by: '<S40>/default'

  boolean_T UnitDelay2_InitialCondition;// Expression: true
                                           //  Referenced by: '<S16>/Unit Delay2'

  boolean_T Constant_Value_i;          // Expression: false
                                          //  Referenced by: '<S16>/Constant'

  boolean_T LoopBreak_InitialCondition;
                               // Computed Parameter: LoopBreak_InitialCondition
                                  //  Referenced by: '<S12>/Loop Break'

  boolean_T Constant_Value_a4;         // Expression: true
                                          //  Referenced by: '<S26>/Constant'

  boolean_T Constant_Value_kc;         // Expression: true
                                          //  Referenced by: '<S36>/Constant'

  boolean_T UnitDelay_InitialCondition_l;// Expression: false
                                            //  Referenced by: '<S42>/Unit Delay'

  boolean_T UnitDelay_InitialCondition_g;// Expression: false
                                            //  Referenced by: '<S33>/Unit Delay'

  boolean_T Constant_Value_fm;         // Expression: true
                                          //  Referenced by: '<Root>/Constant'

  uint8_T ManualSwitch_CurrentSetting;
                              // Computed Parameter: ManualSwitch_CurrentSetting
                                 //  Referenced by: '<S10>/Manual Switch'

  uint8_T channel_Value;               // Expression: uint8(0)
                                          //  Referenced by: '<S24>/channel'

  uint8_T channel_Value_h;             // Expression: uint8(0)
                                          //  Referenced by: '<S33>/channel'

  uint8_T carid_Value;                 // Expression: uint8(0)
                                          //  Referenced by: '<Root>/carid'

};

// Real-time Model Data Structure
struct tag_RTM_c07_car0_T {
  const char_T * volatile errorStatus;

  //
  //  Timing:
  //  The following substructure contains information regarding
  //  the timing information for the model.

  struct {
    struct {
      uint8_T TID[2];
    } TaskCounters;
  } Timing;
};

extern const ConstB_c07_car0_T c07_car0_ConstB;// constant block i/o

// Class declaration for model c07_car0
class c07_car0 final
{
  // public data and function members
 public:
  // Copy Constructor
  c07_car0(c07_car0 const&) = delete;

  // Assignment Operator
  c07_car0& operator= (c07_car0 const&) & = delete;

  // Move Constructor
  c07_car0(c07_car0 &&) = delete;

  // Move Assignment Operator
  c07_car0& operator= (c07_car0 &&) = delete;

  // Real-Time Model get method
  RT_MODEL_c07_car0_T * getRTM();

  // Root inports set method
  void setExternalInputs(const ExtU_c07_car0_T *pExtU_c07_car0_T)
  {
    c07_car0_U = *pExtU_c07_car0_T;
  }

  // Root outports get method
  const ExtY_c07_car0_T &getExternalOutputs() const
  {
    return c07_car0_Y;
  }

  // model initialize function
  void initialize();

  // model step function
  void step();

  // model terminate function
  void terminate();

  // Constructor
  c07_car0();

  // Destructor
  ~c07_car0();

  // private data and function members
 private:
  // External inputs
  ExtU_c07_car0_T c07_car0_U;

  // External outputs
  ExtY_c07_car0_T c07_car0_Y;

  // Block signals
  B_c07_car0_T c07_car0_B;

  // Block states
  DW_c07_car0_T c07_car0_DW;

  // Tunable parameters
  static P_c07_car0_T c07_car0_P;

  // private member function(s) for subsystem '<S31>/MATLAB Function'
  static void c07_car0_MATLABFunction(uint8_T rtu_elem1, uint8_T rtu_elem2,
    uint32_T rtu_elem3, uint8_T rty_uint32Array[8]);

  // private member function(s) for subsystem '<Root>'
  real32_T c07_car0_rt_powf_snf(real32_T u0, real32_T u1);
  void c07_car0_mbc_ppval(uint32_T varargin_1, const real32_T varargin_2[200],
    const real32_T varargin_3[1600], real32_T varargin_4, int32_T varargin_5,
    real32_T y[2], real32_T yd[2], real32_T ydd[2], int32_T *pidx);
  real32_T c07_car0_rt_atan2f_snf(real32_T u0, real32_T u1);
  void c07_car0_Publisher_setupImpl(const ros_slros2_internal_block_Pub_T *obj);
  void c07_car0_Subscriber_setupImpl(const ros_slros2_internal_block_Sub_T *obj);
  void c07_car0_Subscriber_setupImpl_n(const ros_slros2_internal_block_Sub_T
    *obj);
  void c07_car0_Publisher_setupImpl_n(const ros_slros2_internal_block_Pub_T *obj);

  // Real-Time Model
  RT_MODEL_c07_car0_T c07_car0_M;
};

extern volatile boolean_T stopRequested;
extern volatile boolean_T runModel;

//-
//  These blocks were eliminated from the model due to optimizations:
//
//  Block '<S5>/Bus Creator1' : Unused code path elimination
//  Block '<S5>/Gain' : Unused code path elimination
//  Block '<Root>/Rate Transition' : Unused code path elimination
//  Block '<S29>/Data Type Conversion1' : Eliminate redundant data type conversion
//  Block '<S29>/Data Type Conversion4' : Eliminate redundant data type conversion
//  Block '<S38>/Data Type Conversion1' : Eliminate redundant data type conversion
//  Block '<S38>/Data Type Conversion4' : Eliminate redundant data type conversion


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
//  '<Root>' : 'c07_car0'
//  '<S1>'   : 'c07_car0/Motion Control and carinputs msg'
//  '<S2>'   : 'c07_car0/Receive caroutputsext'
//  '<S3>'   : 'c07_car0/Receive maneuver'
//  '<S4>'   : 'c07_car0/Variant Display Maneuver'
//  '<S5>'   : 'c07_car0/Motion Control and carinputs msg/Motion Control No ACC'
//  '<S6>'   : 'c07_car0/Motion Control and carinputs msg/Send carinputs'
//  '<S7>'   : 'c07_car0/Motion Control and carinputs msg/Motion Control No ACC/Compare To Constant'
//  '<S8>'   : 'c07_car0/Motion Control and carinputs msg/Motion Control No ACC/Drive Comand'
//  '<S9>'   : 'c07_car0/Motion Control and carinputs msg/Motion Control No ACC/Lateral Control'
//  '<S10>'  : 'c07_car0/Motion Control and carinputs msg/Motion Control No ACC/Position Control '
//  '<S11>'  : 'c07_car0/Motion Control and carinputs msg/Motion Control No ACC/Reference Path'
//  '<S12>'  : 'c07_car0/Motion Control and carinputs msg/Motion Control No ACC/Speed Control'
//  '<S13>'  : 'c07_car0/Motion Control and carinputs msg/Motion Control No ACC/Lateral Control/Lateral Error'
//  '<S14>'  : 'c07_car0/Motion Control and carinputs msg/Motion Control No ACC/Lateral Control/Normalize circle'
//  '<S15>'  : 'c07_car0/Motion Control and carinputs msg/Motion Control No ACC/Position Control /Feed-Forward Control'
//  '<S16>'  : 'c07_car0/Motion Control and carinputs msg/Motion Control No ACC/Position Control /Feed-Forward Control/Gvp1'
//  '<S17>'  : 'c07_car0/Motion Control and carinputs msg/Motion Control No ACC/Position Control /Feed-Forward Control/poly5_ff'
//  '<S18>'  : 'c07_car0/Motion Control and carinputs msg/Motion Control No ACC/Position Control /Feed-Forward Control/time'
//  '<S19>'  : 'c07_car0/Motion Control and carinputs msg/Motion Control No ACC/Reference Path/Target Course'
//  '<S20>'  : 'c07_car0/Motion Control and carinputs msg/Motion Control No ACC/Speed Control/Controller'
//  '<S21>'  : 'c07_car0/Motion Control and carinputs msg/Motion Control No ACC/Speed Control/Controller/D'
//  '<S22>'  : 'c07_car0/Motion Control and carinputs msg/Motion Control No ACC/Speed Control/Controller/I'
//  '<S23>'  : 'c07_car0/Motion Control and carinputs msg/Motion Control No ACC/Speed Control/Controller/I/I'
//  '<S24>'  : 'c07_car0/Motion Control and carinputs msg/Send carinputs/ROS2'
//  '<S25>'  : 'c07_car0/Motion Control and carinputs msg/Send carinputs/ROS2/ROS2 Publish'
//  '<S26>'  : 'c07_car0/Motion Control and carinputs msg/Send carinputs/ROS2/mbrt_ros2_cpupdate1'
//  '<S27>'  : 'c07_car0/Motion Control and carinputs msg/Send carinputs/ROS2/ROS2 Publish/Blank Message'
//  '<S28>'  : 'c07_car0/Motion Control and carinputs msg/Send carinputs/ROS2/ROS2 Publish/Publish'
//  '<S29>'  : 'c07_car0/Motion Control and carinputs msg/Send carinputs/ROS2/mbrt_ros2_cpupdate1/mbrt_ros2_checkpoint'
//  '<S30>'  : 'c07_car0/Motion Control and carinputs msg/Send carinputs/ROS2/mbrt_ros2_cpupdate1/mbrt_ros2_checkpoint/Blank Message'
//  '<S31>'  : 'c07_car0/Motion Control and carinputs msg/Send carinputs/ROS2/mbrt_ros2_cpupdate1/mbrt_ros2_checkpoint/Subsystem'
//  '<S32>'  : 'c07_car0/Motion Control and carinputs msg/Send carinputs/ROS2/mbrt_ros2_cpupdate1/mbrt_ros2_checkpoint/Subsystem/MATLAB Function'
//  '<S33>'  : 'c07_car0/Receive caroutputsext/ROS2'
//  '<S34>'  : 'c07_car0/Receive caroutputsext/ROS2/Publish'
//  '<S35>'  : 'c07_car0/Receive caroutputsext/ROS2/Subscribe1'
//  '<S36>'  : 'c07_car0/Receive caroutputsext/ROS2/mbrt_ros2_cpupdate'
//  '<S37>'  : 'c07_car0/Receive caroutputsext/ROS2/Subscribe1/Enabled Subsystem'
//  '<S38>'  : 'c07_car0/Receive caroutputsext/ROS2/mbrt_ros2_cpupdate/mbrt_ros2_checkpoint'
//  '<S39>'  : 'c07_car0/Receive caroutputsext/ROS2/mbrt_ros2_cpupdate/mbrt_ros2_checkpoint/Blank Message'
//  '<S40>'  : 'c07_car0/Receive caroutputsext/ROS2/mbrt_ros2_cpupdate/mbrt_ros2_checkpoint/Subsystem'
//  '<S41>'  : 'c07_car0/Receive caroutputsext/ROS2/mbrt_ros2_cpupdate/mbrt_ros2_checkpoint/Subsystem/MATLAB Function'
//  '<S42>'  : 'c07_car0/Receive maneuver/ROS2'
//  '<S43>'  : 'c07_car0/Receive maneuver/ROS2/MATLAB Function'
//  '<S44>'  : 'c07_car0/Receive maneuver/ROS2/Subscribe'
//  '<S45>'  : 'c07_car0/Receive maneuver/ROS2/Subscribe/Enabled Subsystem'
//  '<S46>'  : 'c07_car0/Variant Display Maneuver/None'

#endif                                 // c07_car0_h_

//
// File trailer for generated code.
//
// [EOF]
//
