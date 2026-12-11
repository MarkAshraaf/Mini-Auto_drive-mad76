//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: c01_car1.h
//
// Code generated for Simulink model 'c01_car1'.
//
// Model version                  : 5.31
// Simulink Coder version         : 23.2 (R2023b) 01-Aug-2023
// C/C++ source code generated on : Sun Feb 11 10:59:00 2024
//
// Target selection: ert.tlc
// Embedded hardware selection: Intel->x86-64 (Linux 64)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#ifndef RTW_HEADER_c01_car1_h_
#define RTW_HEADER_c01_car1_h_
#include <time.h>
#include <cstdlib>
#include "rtwtypes.h"
#include "mbsafe-tp.hpp"
#include "slros2_initialize.h"
#include "c01_car1_types.h"
#include "CheckpointSequenceMsg.h"

extern "C"
{

#include "rt_nonfinite.h"

}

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
struct B_c01_car1_T {
  SL_Bus_mbmadmsgs_DriveManeuver In1;  // '<S53>/In1'
  SL_Bus_mbmadmsgs_DriveManeuver b_varargout_2;
  DRIVEMANEUVER msg;                   // '<S50>/MATLAB Function'
  SL_Bus_mbmadmsgs_CarOutputsExtList In1_o;// '<S45>/In1'
  SL_Bus_mbmadmsgs_CarOutputsExtList b_varargout_2_m;
  SL_Bus_mbmadmsgs_CarInputs BusAssignment;// '<S34>/Bus Assignment'
  SL_Bus_mbsafemsgs_CheckpointSequence BusAssignment_b;// '<S44>/Bus Assignment' 
  SL_Bus_mbsafemsgs_Checkpoint Assignment[23];// '<S46>/Assignment'
  real32_T d[200];
  SL_Bus_mbsafemsgs_Checkpoint Selector;// '<S38>/Selector'
  real32_T c[8];
  real32_T c_c[8];
  uint32_T DataTypeConversion2[8];     // '<S46>/Data Type Conversion2'
  uint32_T DataTypeConversion2_c[8];   // '<S38>/Data Type Conversion2'
  real32_T cd1[6];
  real32_T cd2[6];
  real32_T a[6];
  real32_T w[5];                       // '<S15>/Target Course'
  real_T a_k;
  real_T b_a;
  real_T a_tmp;
  real32_T d12[2];
  real32_T sdv[2];
  real32_T sddv[2];
  uint64_T seqctr;                     // '<S46>/Data Type Conversion'
  uint64_T seqctr_j;                   // '<S38>/Data Type Conversion'
  int32_T mbrt_gettime_ext_l[2];       // '<S38>/mbrt_gettime_ext'
  uint8_T uint32Array[8];              // '<S40>/MATLAB Function'
  real32_T ui;                         // '<S32>/ui'
  real32_T Saturation;                 // '<S14>/Saturation'
  real32_T Gain1;                      // '<S25>/Gain1'
  real32_T vacc;                       // '<S19>/FSM ACC'
  int32_T mbrt_gettime_ext[2];         // '<S46>/mbrt_gettime_ext'
  real32_T dmin;
  real32_T x12;
  real32_T dx;
  real32_T ddd;
  real32_T deltax;
  real32_T b_dx;
  real32_T dist;
  real32_T wx;
  real32_T Min;                        // '<S9>/Min'
  real32_T Add3;                       // '<S22>/Add3'
  real32_T cv_u_saturated;             // '<S16>/Saturation'
  real32_T sddv_c;
  real32_T ddd_tmp;
  real32_T dx_b;
  real32_T y;
  real32_T y_p;
  real32_T f;
  real32_T f1;
  int32_T n;
  int32_T iprev;
  int32_T imin2;
  int32_T lap;
  int32_T bidx1;
  int32_T i;
  int32_T b;
  int32_T b_c;
  int32_T c_tmp;
  int32_T c_tmp_f;
  int32_T y_tmp;
  int32_T i_g;
  int32_T i1;
  uint32_T u;
  uint32_T rtb_BusConversion_InsertedFor_g;
  uint8_T cmd_m;                       // '<S6>/Drive Comand'
  boolean_T b_varargout_1;
  boolean_T recv;                      // '<S5>/Chart'
};

// Block states (default storage) for system '<Root>'
struct DW_c01_car1_T {
  ros_slros2_internal_block_Pub_T obj; // '<S37>/SinkBlock'
  ros_slros2_internal_block_Sub_T obj_d;// '<S52>/SourceBlock'
  ros_slros2_internal_block_Sub_T obj_i;// '<S43>/SourceBlock'
  real32_T Delay_DSTATE;               // '<S6>/Delay'
  real32_T uiold_DSTATE;               // '<S30>/uiold'
  real32_T uiold_DSTATE_g;             // '<S32>/uiold'
  real32_T int1_DSTATE;                // '<S27>/int1'
  real32_T UnitDelay1_DSTATE;          // '<S25>/Unit Delay1'
  real32_T UnitDelay_DSTATE;           // '<S25>/Unit Delay'
  real32_T DiscreteTimeIntegrator_DSTATE;// '<S13>/Discrete-Time Integrator'
  real32_T c[6];                       // '<S24>/poly5_ff'
  real32_T cff[6];                     // '<S24>/poly5_ff'
  real32_T te;                         // '<S24>/poly5_ff'
  boolean_T UnitDelay_DSTATE_n;        // '<S42>/Unit Delay'
  boolean_T LoopBreak_DSTATE;          // '<S16>/Loop Break'
  boolean_T UnitDelay2_DSTATE;         // '<S25>/Unit Delay2'
  uint8_T is_active_c13_c01_car1;      // '<S5>/Chart'
  uint8_T is_c13_c01_car1;             // '<S5>/Chart'
  uint8_T is_c19_mad_lib;              // '<S19>/FSM ACC'
  uint8_T is_AdaptiveCruiseControl;    // '<S19>/FSM ACC'
  uint8_T is_FrontCollisionAvoidance;  // '<S19>/FSM ACC'
  boolean_T c_not_empty;               // '<S24>/poly5_ff'
  boolean_T MotionControlandcarinputsmsg_MO;
                                   // '<Root>/Motion Control and carinputs msg'
  boolean_T PositionControl_MODE;      // '<S6>/Position Control '
  boolean_T Gvp1_MODE;                 // '<S24>/Gvp1'
};

// Invariant block signals (default storage)
struct ConstB_c01_car1_T {
  uint32_T Width;                      // '<S44>/Width'
  uint32_T Width_n;                    // '<S35>/Width'
};

// External inputs (root inport signals with default storage)
struct ExtU_c01_car1_T {
  boolean_T defaultin;                 // '<Root>/defaultin'
  DRIVEMANEUVER maneuver1;             // '<Root>/maneuver1'
  CAROUTPUTSEXT caroutputsextlist1[2]; // '<Root>/caroutputsextlist1'
};

// External outputs (root outports fed by signals with default storage)
struct ExtY_c01_car1_T {
  boolean_T default_j;                 // '<Root>/default'
  CARINPUTS carinputs1;                // '<Root>/carinputs1'
};

// Parameters (default storage)
struct P_c01_car1_T_ {
  CHECKPOINTSEQUENCEMSG P_cpseq;       // Variable: P_cpseq
                                          //  Referenced by:
                                          //    '<S6>/Constant'
                                          //    '<S50>/Constant'
                                          //    '<S33>/Constant3'

  real_T P_acc_amax_accel;             // Variable: P_acc_amax_accel
                                          //  Referenced by: '<S10>/Safe longitudinal distance'

  real_T P_acc_amax_brake;             // Variable: P_acc_amax_brake
                                          //  Referenced by: '<S10>/Safe longitudinal distance'

  real_T P_acc_amin_brake;             // Variable: P_acc_amin_brake
                                          //  Referenced by: '<S10>/Safe longitudinal distance'

  real_T P_acc_emerg_decel;            // Variable: P_acc_emerg_decel
                                          //  Referenced by:
                                          //    '<S10>/Safe longitudinal distance'
                                          //    '<S19>/FSM ACC'

  real_T P_acc_emerg_reactT;           // Variable: P_acc_emerg_reactT
                                          //  Referenced by: '<S10>/Safe longitudinal distance'

  real_T P_acc_von;                    // Variable: P_acc_von
                                          //  Referenced by: '<S19>/FSM ACC'

  real_T P_acc_xactive;                // Variable: P_acc_xactive
                                          //  Referenced by: '<S19>/FSM ACC'

  real_T P_acc_xmin_accdeac;           // Variable: P_acc_xmin_accdeac
                                          //  Referenced by: '<S19>/FSM ACC'

  real_T P_acc_xmin_anycase;           // Variable: P_acc_xmin_anycase
                                          //  Referenced by: '<S10>/Safe longitudinal distance'

  real_T P_acc_xmin_halt;              // Variable: P_acc_xmin_halt
                                          //  Referenced by: '<S19>/FSM ACC'

  real_T P_acc_xon;                    // Variable: P_acc_xon
                                          //  Referenced by: '<S19>/FSM ACC'

  real_T P_cc_xactive;                 // Variable: P_cc_xactive
                                          //  Referenced by: '<S19>/FSM ACC'

  real_T P_cv_Ti;                      // Variable: P_cv_Ti
                                          //  Referenced by: '<S24>/poly5_ff'

  real_T P_cy_delta_Tt;                // Variable: P_cy_delta_Tt
                                          //  Referenced by:
                                          //    '<S10>/Safe longitudinal distance'
                                          //    '<S15>/Target Course'

  real_T P_dt;                         // Variable: P_dt
                                          //  Referenced by: '<S19>/FSM ACC'

  real_T P_emerg_xmin;                 // Variable: P_emerg_xmin
                                          //  Referenced by: '<S19>/FSM ACC'

  real_T P_lead_eymax;                 // Variable: P_lead_eymax
                                          //  Referenced by: '<S8>/Lead Localisation'

  real_T P_p_T;                        // Variable: P_p_T
                                          //  Referenced by: '<S24>/poly5_ff'

  real_T P_p_Tt;                       // Variable: P_p_Tt
                                          //  Referenced by: '<S24>/poly5_ff'

  real_T P_p_c_1;                      // Variable: P_p_c_1
                                          //  Referenced by: '<S19>/FSM ACC'

  real32_T P_cx_k;                     // Variable: P_cx_k
                                          //  Referenced by: '<S14>/Feed-Back Control'

  real32_T P_cy_v_min;                 // Variable: P_cy_v_min
                                          //  Referenced by: '<S13>/Positive case'

  real32_T P_p_delta_max;              // Variable: P_p_delta_max
                                          //  Referenced by: '<S13>/Saturation'

  real32_T P_p_delta_min;              // Variable: P_p_delta_min
                                          //  Referenced by: '<S13>/Saturation'

  real32_T P_p_un_max;                 // Variable: P_p_un_max
                                          //  Referenced by: '<S16>/Saturation'

  real32_T P_p_un_min;                 // Variable: P_p_un_min
                                          //  Referenced by: '<S16>/Saturation'

  uint8_T CarInputsCmdForward;         // Variable: CarInputsCmdForward
                                          //  Referenced by: '<S6>/Drive Comand'

  uint8_T CarInputsCmdHalt;            // Variable: CarInputsCmdHalt
                                          //  Referenced by:
                                          //    '<S6>/Drive Comand'
                                          //    '<S33>/Constant'

  uint8_T CarInputsCmdReverse;         // Variable: CarInputsCmdReverse
                                          //  Referenced by: '<S6>/Drive Comand'

  uint8_T CarInputsCmdSlow;            // Variable: CarInputsCmdSlow
                                          //  Referenced by: '<S6>/Drive Comand'

  uint8_T ManeuverTypeBreakupLaneChange;
                                      // Variable: ManeuverTypeBreakupLaneChange
                                         //  Referenced by:
                                         //    '<S6>/Drive Comand'
                                         //    '<S19>/FSM ACC'

  uint8_T ManeuverTypeLaneChange;      // Variable: ManeuverTypeLaneChange
                                          //  Referenced by:
                                          //    '<S6>/Drive Comand'
                                          //    '<S19>/FSM ACC'

  uint8_T ManeuverTypePark;            // Variable: ManeuverTypePark
                                          //  Referenced by:
                                          //    '<S6>/Drive Comand'
                                          //    '<S11>/Constant'

  uint8_T ManeuverTypePathFollow;      // Variable: ManeuverTypePathFollow
                                          //  Referenced by: '<S6>/Drive Comand'

  SL_Bus_mbmadmsgs_DriveManeuver Out1_Y0;// Computed Parameter: Out1_Y0
                                            //  Referenced by: '<S53>/Out1'

  SL_Bus_mbmadmsgs_DriveManeuver Constant_Value;// Computed Parameter: Constant_Value
                                                   //  Referenced by: '<S52>/Constant'

  SL_Bus_mbmadmsgs_CarOutputsExtList Out1_Y0_f;// Computed Parameter: Out1_Y0_f
                                                  //  Referenced by: '<S45>/Out1'

  SL_Bus_mbmadmsgs_CarOutputsExtList Constant_Value_k;// Computed Parameter: Constant_Value_k
                                                         //  Referenced by: '<S43>/Constant'

  SL_Bus_mbmadmsgs_CarInputs Constant_Value_kq;// Computed Parameter: Constant_Value_kq
                                                  //  Referenced by: '<S36>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_a;// Computed Parameter: Constant_Value_a
                                                   //  Referenced by: '<S39>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_f;// Computed Parameter: Constant_Value_f
                                                   //  Referenced by: '<S47>/Constant'

  CTRLREFERENCE ctrlref_Y0;            // Computed Parameter: ctrlref_Y0
                                          //  Referenced by: '<S1>/ctrlref'

  real_T poly5_ff_P_cv_kr;             // Expression: P_cv_kr
                                          //  Referenced by: '<S24>/poly5_ff'

  real_T poly5_ff_P_p_k;               // Expression: P_p_k
                                          //  Referenced by: '<S24>/poly5_ff'

  real_T TargetCourse_P_p_l;           // Expression: P_p_l
                                          //  Referenced by: '<S15>/Target Course'

  real_T Constant1_Value;              // Expression: 0.02
                                          //  Referenced by: '<S9>/Constant1'

  uint64_T Constant_Value_l;           // Expression: P_cur_cpid
                                          //  Referenced by: '<S38>/Constant'

  uint64_T Constant1_Value_p;          // Expression: P_cur_cpid
                                          //  Referenced by: '<S38>/Constant1'

  uint64_T Constant1_Value_l;          // Expression: P_cur_cpid
                                          //  Referenced by: '<S35>/Constant1'

  uint64_T Constant_Value_j;           // Expression: P_cur_cpid
                                          //  Referenced by: '<S46>/Constant'

  uint64_T Constant1_Value_e;          // Expression: P_cur_cpid
                                          //  Referenced by: '<S46>/Constant1'

  uint64_T Constant1_Value_o;          // Expression: P_cur_cpid
                                          //  Referenced by: '<S44>/Constant1'

  real32_T Positivecase_UpperSat;   // Computed Parameter: Positivecase_UpperSat
                                       //  Referenced by: '<S13>/Positive case'

  real32_T Negativecase_UpperSat;   // Computed Parameter: Negativecase_UpperSat
                                       //  Referenced by: '<S13>/Negative case'

  real32_T Negativecase_LowerSat;   // Computed Parameter: Negativecase_LowerSat
                                       //  Referenced by: '<S13>/Negative case'

  real32_T kpsi_Gain;                  // Computed Parameter: kpsi_Gain
                                          //  Referenced by: '<S13>/kpsi'

  real32_T Switch_Threshold;           // Computed Parameter: Switch_Threshold
                                          //  Referenced by: '<S13>/Switch'

  real32_T kff_Gain;                   // Expression: P_p_l
                                          //  Referenced by: '<S13>/kff'

  real32_T ky_Gain;                    // Computed Parameter: ky_Gain
                                          //  Referenced by: '<S13>/ky'

  real32_T DiscreteTimeIntegrator_gainval;
                           // Computed Parameter: DiscreteTimeIntegrator_gainval
                              //  Referenced by: '<S13>/Discrete-Time Integrator'

  real32_T DiscreteTimeIntegrator_IC;
                                // Computed Parameter: DiscreteTimeIntegrator_IC
                                   //  Referenced by: '<S13>/Discrete-Time Integrator'

  real32_T ki_Gain;                    // Computed Parameter: ki_Gain
                                          //  Referenced by: '<S13>/ki'

  real32_T deltamax_Gain;              // Computed Parameter: deltamax_Gain
                                          //  Referenced by: '<S13>/deltamax'

  real32_T Constant1_Value_os;         // Expression: single(0)
                                          //  Referenced by: '<S25>/Constant1'

  real32_T uvp_Y0;                     // Computed Parameter: uvp_Y0
                                          //  Referenced by: '<S25>/uvp'

  real32_T UnitDelay1_InitialCondition;// Expression: single(0)
                                          //  Referenced by: '<S25>/Unit Delay1'

  real32_T Gain_Gain;                  // Computed Parameter: Gain_Gain
                                          //  Referenced by: '<S25>/Gain'

  real32_T UnitDelay_InitialCondition; // Expression: single(0)
                                          //  Referenced by: '<S25>/Unit Delay'

  real32_T Gain2_Gain;                 // Computed Parameter: Gain2_Gain
                                          //  Referenced by: '<S25>/Gain2'

  real32_T Gain1_Gain;                 // Computed Parameter: Gain1_Gain
                                          //  Referenced by: '<S25>/Gain1'

  real32_T int1_gainval;               // Computed Parameter: int1_gainval
                                          //  Referenced by: '<S27>/int1'

  real32_T int1_IC;                    // Computed Parameter: int1_IC
                                          //  Referenced by: '<S27>/int1'

  real32_T Constant1_Value_h;          // Expression: single(1)
                                          //  Referenced by: '<S27>/Constant1'

  real32_T Constant_Value_jy;          // Expression: single(0)
                                          //  Referenced by: '<S14>/Constant'

  real32_T u_Y0;                       // Computed Parameter: u_Y0
                                          //  Referenced by: '<S14>/u'

  real32_T Saturation_UpperSat;        // Expression: P_p_k
                                          //  Referenced by: '<S14>/Saturation'

  real32_T Saturation_LowerSat;       // Computed Parameter: Saturation_LowerSat
                                         //  Referenced by: '<S14>/Saturation'

  real32_T u_Y0_m;                     // Computed Parameter: u_Y0_m
                                          //  Referenced by: '<S32>/u'

  real32_T dtTi_Gain;                  // Computed Parameter: dtTi_Gain
                                          //  Referenced by: '<S32>/dt Ti'

  real32_T uiold_InitialCondition;     // Expression: single(0)
                                          //  Referenced by: '<S32>/uiold'

  real32_T uiold_InitialCondition_b;   // Expression: single(0)
                                          //  Referenced by: '<S30>/uiold'

  real32_T TdTa_Gain;                  // Computed Parameter: TdTa_Gain
                                          //  Referenced by: '<S30>/Td Ta'

  real32_T kp_Gain;                    // Expression: P_cv_kr
                                          //  Referenced by: '<S29>/kp'

  real32_T Constant_Value_i;           // Expression: single(0.0)
                                          //  Referenced by: '<S9>/Constant'

  real32_T Gain_Gain_f;                // Computed Parameter: Gain_Gain_f
                                          //  Referenced by: '<S9>/Gain'

  real32_T Delay_InitialCondition; // Computed Parameter: Delay_InitialCondition
                                      //  Referenced by: '<S6>/Delay'

  real32_T Constant1_Value_n;          // Expression: single(0.0)
                                          //  Referenced by: '<S33>/Constant1'

  real32_T Constant2_Value;            // Expression: single(0.0)
                                          //  Referenced by: '<S33>/Constant2'

  uint32_T default_Value;              // Computed Parameter: default_Value
                                          //  Referenced by: '<S40>/default'

  uint32_T default_Value_i;            // Computed Parameter: default_Value_i
                                          //  Referenced by: '<S48>/default'

  boolean_T UnitDelay2_InitialCondition;// Expression: true
                                           //  Referenced by: '<S25>/Unit Delay2'

  boolean_T Constant_Value_k3;         // Expression: false
                                          //  Referenced by: '<S25>/Constant'

  boolean_T LoopBreak_InitialCondition;
                               // Computed Parameter: LoopBreak_InitialCondition
                                  //  Referenced by: '<S16>/Loop Break'

  boolean_T Constant_Value_a4;         // Expression: true
                                          //  Referenced by: '<S35>/Constant'

  boolean_T Constant_Value_kc;         // Expression: true
                                          //  Referenced by: '<S44>/Constant'

  boolean_T UnitDelay_InitialCondition_g;// Expression: false
                                            //  Referenced by: '<S42>/Unit Delay'

  uint8_T ManualSwitch_CurrentSetting;
                              // Computed Parameter: ManualSwitch_CurrentSetting
                                 //  Referenced by: '<S14>/Manual Switch'

  uint8_T Bias_Bias;                   // Computed Parameter: Bias_Bias
                                          //  Referenced by: '<S8>/Bias'

  uint8_T channel_Value;               // Expression: uint8(0)
                                          //  Referenced by: '<S33>/channel'

  uint8_T channel_Value_h;             // Expression: uint8(0)
                                          //  Referenced by: '<S42>/channel'

  uint8_T carid_Value;                 // Expression: uint8(1)
                                          //  Referenced by: '<Root>/carid'

};

// Real-time Model Data Structure
struct tag_RTM_c01_car1_T {
  const char_T * volatile errorStatus;
};

extern const ConstB_c01_car1_T c01_car1_ConstB;// constant block i/o

// Class declaration for model c01_car1
class c01_car1 final
{
  // public data and function members
 public:
  // Copy Constructor
  c01_car1(c01_car1 const&) = delete;

  // Assignment Operator
  c01_car1& operator= (c01_car1 const&) & = delete;

  // Move Constructor
  c01_car1(c01_car1 &&) = delete;

  // Move Assignment Operator
  c01_car1& operator= (c01_car1 &&) = delete;

  // Real-Time Model get method
  RT_MODEL_c01_car1_T * getRTM();

  // Root inports set method
  void setExternalInputs(const ExtU_c01_car1_T *pExtU_c01_car1_T)
  {
    c01_car1_U = *pExtU_c01_car1_T;
  }

  // Root outports get method
  const ExtY_c01_car1_T &getExternalOutputs() const
  {
    return c01_car1_Y;
  }

  // model initialize function
  void initialize();

  // model step function
  void step();

  // model terminate function
  void terminate();

  // Constructor
  c01_car1();

  // Destructor
  ~c01_car1();

  // private data and function members
 private:
  // External inputs
  ExtU_c01_car1_T c01_car1_U;

  // External outputs
  ExtY_c01_car1_T c01_car1_Y;

  // Block signals
  B_c01_car1_T c01_car1_B;

  // Block states
  DW_c01_car1_T c01_car1_DW;

  // Tunable parameters
  static P_c01_car1_T c01_car1_P;

  // private member function(s) for subsystem '<S40>/MATLAB Function'
  static void c01_car1_MATLABFunction(uint8_T rtu_elem1, uint8_T rtu_elem2,
    uint32_T rtu_elem3, uint8_T rty_uint32Array[8]);

  // private member function(s) for subsystem '<Root>'
  void c01_car1_mbc_ppval(uint32_T varargin_1, const real32_T varargin_2[200],
    const real32_T varargin_3[1600], real32_T varargin_4, int32_T varargin_5,
    real32_T y[2], real32_T yd[2], real32_T ydd[2], int32_T *pidx);
  real32_T c01_car1_rt_powf_snf(real32_T u0, real32_T u1);
  real32_T c01_car1_rt_atan2f_snf(real32_T u0, real32_T u1);
  void c01_car1_SystemCore_setup(ros_slros2_internal_block_Pub_T *obj);
  void c01_car1_SystemCore_setup_h(ros_slros2_internal_block_Sub_T *obj);
  void c01_car1_SystemCore_setup_hm(ros_slros2_internal_block_Sub_T *obj);

  // Real-Time Model
  RT_MODEL_c01_car1_T c01_car1_M;
};

extern volatile boolean_T stopRequested;
extern volatile boolean_T runModel;

//-
//  These blocks were eliminated from the model due to optimizations:
//
//  Block '<S6>/Bus Creator1' : Unused code path elimination
//  Block '<S6>/Gain' : Unused code path elimination
//  Block '<Root>/Rate Transition' : Unused code path elimination
//  Block '<S38>/Data Type Conversion1' : Eliminate redundant data type conversion
//  Block '<S38>/Data Type Conversion4' : Eliminate redundant data type conversion
//  Block '<S46>/Data Type Conversion1' : Eliminate redundant data type conversion
//  Block '<S46>/Data Type Conversion4' : Eliminate redundant data type conversion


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
//  '<Root>' : 'c01_car1'
//  '<S1>'   : 'c01_car1/Motion Control and carinputs msg'
//  '<S2>'   : 'c01_car1/Receive caroutputsext'
//  '<S3>'   : 'c01_car1/Receive maneuver'
//  '<S4>'   : 'c01_car1/Variant Display Maneuver'
//  '<S5>'   : 'c01_car1/checkManeuver'
//  '<S6>'   : 'c01_car1/Motion Control and carinputs msg/Motion Control'
//  '<S7>'   : 'c01_car1/Motion Control and carinputs msg/Send carinputs'
//  '<S8>'   : 'c01_car1/Motion Control and carinputs msg/Motion Control/ACC Vehicle Localization'
//  '<S9>'   : 'c01_car1/Motion Control and carinputs msg/Motion Control/ACC-Switch'
//  '<S10>'  : 'c01_car1/Motion Control and carinputs msg/Motion Control/ACC_Emergency Stop'
//  '<S11>'  : 'c01_car1/Motion Control and carinputs msg/Motion Control/Compare To Constant'
//  '<S12>'  : 'c01_car1/Motion Control and carinputs msg/Motion Control/Drive Comand'
//  '<S13>'  : 'c01_car1/Motion Control and carinputs msg/Motion Control/Lateral Control'
//  '<S14>'  : 'c01_car1/Motion Control and carinputs msg/Motion Control/Position Control '
//  '<S15>'  : 'c01_car1/Motion Control and carinputs msg/Motion Control/Reference Path'
//  '<S16>'  : 'c01_car1/Motion Control and carinputs msg/Motion Control/Speed Control'
//  '<S17>'  : 'c01_car1/Motion Control and carinputs msg/Motion Control/ACC Vehicle Localization/Ego Localisation'
//  '<S18>'  : 'c01_car1/Motion Control and carinputs msg/Motion Control/ACC Vehicle Localization/Lead Localisation'
//  '<S19>'  : 'c01_car1/Motion Control and carinputs msg/Motion Control/ACC_Emergency Stop/Adaptive Cruise Control'
//  '<S20>'  : 'c01_car1/Motion Control and carinputs msg/Motion Control/ACC_Emergency Stop/Safe longitudinal distance'
//  '<S21>'  : 'c01_car1/Motion Control and carinputs msg/Motion Control/ACC_Emergency Stop/Adaptive Cruise Control/FSM ACC'
//  '<S22>'  : 'c01_car1/Motion Control and carinputs msg/Motion Control/Lateral Control/Lateral Error'
//  '<S23>'  : 'c01_car1/Motion Control and carinputs msg/Motion Control/Lateral Control/Normalize circle'
//  '<S24>'  : 'c01_car1/Motion Control and carinputs msg/Motion Control/Position Control /Feed-Forward Control'
//  '<S25>'  : 'c01_car1/Motion Control and carinputs msg/Motion Control/Position Control /Feed-Forward Control/Gvp1'
//  '<S26>'  : 'c01_car1/Motion Control and carinputs msg/Motion Control/Position Control /Feed-Forward Control/poly5_ff'
//  '<S27>'  : 'c01_car1/Motion Control and carinputs msg/Motion Control/Position Control /Feed-Forward Control/time'
//  '<S28>'  : 'c01_car1/Motion Control and carinputs msg/Motion Control/Reference Path/Target Course'
//  '<S29>'  : 'c01_car1/Motion Control and carinputs msg/Motion Control/Speed Control/Controller'
//  '<S30>'  : 'c01_car1/Motion Control and carinputs msg/Motion Control/Speed Control/Controller/D'
//  '<S31>'  : 'c01_car1/Motion Control and carinputs msg/Motion Control/Speed Control/Controller/I'
//  '<S32>'  : 'c01_car1/Motion Control and carinputs msg/Motion Control/Speed Control/Controller/I/I'
//  '<S33>'  : 'c01_car1/Motion Control and carinputs msg/Send carinputs/ROS2'
//  '<S34>'  : 'c01_car1/Motion Control and carinputs msg/Send carinputs/ROS2/ROS2 Publish'
//  '<S35>'  : 'c01_car1/Motion Control and carinputs msg/Send carinputs/ROS2/mbrt_ros2_cpupdate1'
//  '<S36>'  : 'c01_car1/Motion Control and carinputs msg/Send carinputs/ROS2/ROS2 Publish/Blank Message'
//  '<S37>'  : 'c01_car1/Motion Control and carinputs msg/Send carinputs/ROS2/ROS2 Publish/Publish'
//  '<S38>'  : 'c01_car1/Motion Control and carinputs msg/Send carinputs/ROS2/mbrt_ros2_cpupdate1/mbrt_ros2_checkpoint'
//  '<S39>'  : 'c01_car1/Motion Control and carinputs msg/Send carinputs/ROS2/mbrt_ros2_cpupdate1/mbrt_ros2_checkpoint/Blank Message'
//  '<S40>'  : 'c01_car1/Motion Control and carinputs msg/Send carinputs/ROS2/mbrt_ros2_cpupdate1/mbrt_ros2_checkpoint/Subsystem'
//  '<S41>'  : 'c01_car1/Motion Control and carinputs msg/Send carinputs/ROS2/mbrt_ros2_cpupdate1/mbrt_ros2_checkpoint/Subsystem/MATLAB Function'
//  '<S42>'  : 'c01_car1/Receive caroutputsext/ROS2'
//  '<S43>'  : 'c01_car1/Receive caroutputsext/ROS2/Subscribe1'
//  '<S44>'  : 'c01_car1/Receive caroutputsext/ROS2/mbrt_ros2_cpupdate'
//  '<S45>'  : 'c01_car1/Receive caroutputsext/ROS2/Subscribe1/Enabled Subsystem'
//  '<S46>'  : 'c01_car1/Receive caroutputsext/ROS2/mbrt_ros2_cpupdate/mbrt_ros2_checkpoint'
//  '<S47>'  : 'c01_car1/Receive caroutputsext/ROS2/mbrt_ros2_cpupdate/mbrt_ros2_checkpoint/Blank Message'
//  '<S48>'  : 'c01_car1/Receive caroutputsext/ROS2/mbrt_ros2_cpupdate/mbrt_ros2_checkpoint/Subsystem'
//  '<S49>'  : 'c01_car1/Receive caroutputsext/ROS2/mbrt_ros2_cpupdate/mbrt_ros2_checkpoint/Subsystem/MATLAB Function'
//  '<S50>'  : 'c01_car1/Receive maneuver/ROS2'
//  '<S51>'  : 'c01_car1/Receive maneuver/ROS2/MATLAB Function'
//  '<S52>'  : 'c01_car1/Receive maneuver/ROS2/Subscribe'
//  '<S53>'  : 'c01_car1/Receive maneuver/ROS2/Subscribe/Enabled Subsystem'
//  '<S54>'  : 'c01_car1/Variant Display Maneuver/None'
//  '<S55>'  : 'c01_car1/checkManeuver/Chart'

#endif                                 // RTW_HEADER_c01_car1_h_

//
// File trailer for generated code.
//
// [EOF]
//
