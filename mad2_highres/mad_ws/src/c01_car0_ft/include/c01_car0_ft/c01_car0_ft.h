//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: c01_car0_ft.h
//
// Code generated for Simulink model 'c01_car0_ft'.
//
// Model version                  : 4.7
// Simulink Coder version         : 9.9 (R2023a) 19-Nov-2022
// C/C++ source code generated on : Wed Aug  9 11:11:49 2023
//
// Target selection: ert.tlc
// Embedded hardware selection: Intel->x86-64 (Linux 64)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#ifndef RTW_HEADER_c01_car0_ft_h_
#define RTW_HEADER_c01_car0_ft_h_
#include <time.h>
#include <cstdlib>
#include "rtwtypes.h"
#include "mbsafe/mbsafe-tp.hpp"
#include "slros2_initialize.h"
#include "c01_car0_ft_types.h"
#include "CheckpointMsg.h"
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
struct B_c01_car0_ft_T {
  SL_Bus_mbmadmsgs_DriveManeuver In1;  // '<S74>/In1'
  SL_Bus_mbmadmsgs_DriveManeuver b_varargout_2;
  DRIVEMANEUVER msg;                   // '<S7>/MATLAB Function'
  SL_Bus_mbmadmsgs_CarOutputsExtList In1_f;// '<S62>/In1'
  SL_Bus_mbmadmsgs_CarOutputsExtList b_varargout_2_m;
  SL_Bus_mbsafemsgs_FaultInjection In1_l;// '<S67>/In1'
  SL_Bus_mbmadmsgs_CarInputs BusAssignment_c;// '<S36>/Bus Assignment'
  SL_Bus_mbsafemsgs_FaultInjection b_varargout_2_k;
  SL_Bus_mbsafemsgs_CheckpointSequence BusAssignment2;// '<S41>/Bus Assignment2' 
  real32_T d[200];
  SL_Bus_mbsafemsgs_Checkpoint BusAssignment_g;// '<S43>/Bus Assignment'
  SL_Bus_mbsafemsgs_Checkpoint BusAssignment_e;// '<S44>/Bus Assignment'
  SL_Bus_mbsafemsgs_Checkpoint BusAssignment_n;// '<S45>/Bus Assignment'
  SL_Bus_mbsafemsgs_Checkpoint BusAssignment_l;// '<S46>/Bus Assignment'
  SL_Bus_mbsafemsgs_Checkpoint BusAssignment_gx;// '<S47>/Bus Assignment'
  SL_Bus_mbsafemsgs_Checkpoint BusAssignment_k;// '<S48>/Bus Assignment'
  CHECKPOINTSEQUENCEMSG BusAssignment; // '<S73>/Bus Assignment'
  real32_T c[8];
  real32_T c_c[8];
  uint32_T y[8];                       // '<S72>/Extract seqctr mutex'
  uint32_T y_l[8];                     // '<S60>/Extract seqctr mutex'
  uint32_T y_m[8];                     // '<S38>/Extract seqctr mutex'
  real32_T cd1[6];
  real32_T cd2[6];
  real32_T a[6];
  real32_T w[5];                       // '<S18>/Target Course'
  real_T a_b;
  real_T b_a;
  real_T a_tmp;
  real32_T d12[2];
  real32_T sdv[2];
  real32_T sddv[2];
  uint64_T Bias;                       // '<S61>/Bias'
  real32_T ui;                         // '<S35>/ui'
  real32_T Saturation;                 // '<S17>/Saturation'
  real32_T Gain1;                      // '<S28>/Gain1'
  real32_T vacc;                       // '<S22>/FSM ACC'
  int32_T mbrt_gettime_ext[2];         // '<S82>/mbrt_gettime_ext'
  int32_T mbrt_gettime_ext_l[2];       // '<S64>/mbrt_gettime_ext'
  int32_T mbrt_gettime_ext_li[2];      // '<S56>/mbrt_gettime_ext'
  real32_T dmin;
  real32_T x12;
  real32_T dx;
  real32_T xinit;
  real32_T ddd;
  real32_T deltax;
  real32_T b_dx;
  real32_T dist;
  real32_T m;
  real32_T uvp1;                       // '<S27>/poly5_ff'
  real32_T leadv;
  real32_T ddd_tmp;
  real32_T dx_p;
  real32_T y_c;
  real32_T y_f;
  real32_T f;
  real32_T f1;
  int32_T n;
  int32_T iprev;
  int32_T imin2;
  int32_T lap;
  int32_T bidx1;
  int32_T i;
  int32_T b;
  int32_T b_g;
  int32_T c_tmp;
  int32_T c_tmp_g;
  int32_T y_tmp;
  int32_T i_m;
  int32_T i1;
  uint32_T rtb_signalIn_breakslen;
  uint32_T u;
  uint8_T cmd;                         // '<S9>/Drive Comand'
  boolean_T b_varargout_1;
  boolean_T rtb_signalIn_periodic;
};

// Block states (default storage) for system '<Root>'
struct DW_c01_car0_ft_T {
  ros_slros2_internal_block_Pub_T obj; // '<S40>/SinkBlock'
  ros_slros2_internal_block_Sub_T obj_m;// '<S70>/SourceBlock'
  ros_slros2_internal_block_Sub_T obj_e;// '<S66>/SourceBlock'
  ros_slros2_internal_block_Sub_T obj_n;// '<S59>/SourceBlock'
  real_T P_iter_out;                   // '<S2>/MATLAB Function'
  real32_T Delay_DSTATE;               // '<S9>/Delay'
  real32_T uiold_DSTATE;               // '<S33>/uiold'
  real32_T uiold_DSTATE_g;             // '<S35>/uiold'
  real32_T int1_DSTATE;                // '<S30>/int1'
  real32_T UnitDelay1_DSTATE;          // '<S28>/Unit Delay1'
  real32_T UnitDelay_DSTATE_p;         // '<S28>/Unit Delay'
  real32_T DiscreteTimeIntegrator_DSTATE;// '<S16>/Discrete-Time Integrator'
  real32_T c[6];                       // '<S27>/poly5_ff'
  real32_T cff[6];                     // '<S27>/poly5_ff'
  real32_T te;                         // '<S27>/poly5_ff'
  boolean_T LoopBreak_DSTATE;          // '<S19>/Loop Break'
  boolean_T UnitDelay2_DSTATE;         // '<S28>/Unit Delay2'
  uint8_T is_active_c28_c01_car0_ft;   // '<S5>/Chart'
  uint8_T is_c28_c01_car0_ft;          // '<S5>/Chart'
  uint8_T is_c19_mad_lib;              // '<S22>/FSM ACC'
  uint8_T is_AdaptiveCruiseControl;    // '<S22>/FSM ACC'
  uint8_T is_FrontCollisionAvoidance;  // '<S22>/FSM ACC'
  boolean_T c_not_empty;               // '<S27>/poly5_ff'
  boolean_T MotionControlandcarinputsmsg_MO;
                                     // '<S1>/Motion Control and carinputs msg'
  boolean_T PositionControl_MODE;      // '<S9>/Position Control '
  boolean_T Gvp1_MODE;                 // '<S27>/Gvp1'
};

// Invariant block signals (default storage)
struct ConstB_c01_car0_ft_T {
  uint32_T Width;                      // '<S41>/Width'
};

// External outputs (root outports fed by signals with default storage)
struct ExtY_c01_car0_ft_T {
  boolean_T default_c;                 // '<Root>/default'
};

// Parameters (default storage)
struct P_c01_car0_ft_T_ {
  struct_XHrCZ90cAs7dvf8ayjOHL P_C0;   // Variable: P_C0
                                          //  Referenced by:
                                          //    '<S2>/MATLAB Function'
                                          //    '<S64>/Constant'
                                          //    '<S82>/Constant'
                                          //    '<S56>/Constant'

  real_T P_acc_amax_accel;             // Variable: P_acc_amax_accel
                                          //  Referenced by: '<S13>/Safe longitudinal distance'

  real_T P_acc_amax_brake;             // Variable: P_acc_amax_brake
                                          //  Referenced by: '<S13>/Safe longitudinal distance'

  real_T P_acc_amin_brake;             // Variable: P_acc_amin_brake
                                          //  Referenced by: '<S13>/Safe longitudinal distance'

  real_T P_acc_emerg_decel;            // Variable: P_acc_emerg_decel
                                          //  Referenced by:
                                          //    '<S13>/Safe longitudinal distance'
                                          //    '<S22>/FSM ACC'

  real_T P_acc_emerg_reactT;           // Variable: P_acc_emerg_reactT
                                          //  Referenced by: '<S13>/Safe longitudinal distance'

  real_T P_acc_von;                    // Variable: P_acc_von
                                          //  Referenced by: '<S22>/FSM ACC'

  real_T P_acc_xactive;                // Variable: P_acc_xactive
                                          //  Referenced by: '<S22>/FSM ACC'

  real_T P_acc_xmin_accdeac;           // Variable: P_acc_xmin_accdeac
                                          //  Referenced by: '<S22>/FSM ACC'

  real_T P_acc_xmin_anycase;           // Variable: P_acc_xmin_anycase
                                          //  Referenced by: '<S13>/Safe longitudinal distance'

  real_T P_acc_xmin_halt;              // Variable: P_acc_xmin_halt
                                          //  Referenced by: '<S22>/FSM ACC'

  real_T P_acc_xon;                    // Variable: P_acc_xon
                                          //  Referenced by: '<S22>/FSM ACC'

  real_T P_cc_xactive;                 // Variable: P_cc_xactive
                                          //  Referenced by: '<S22>/FSM ACC'

  real_T P_cv_Ti;                      // Variable: P_cv_Ti
                                          //  Referenced by: '<S27>/poly5_ff'

  real_T P_cy_delta_Tt;                // Variable: P_cy_delta_Tt
                                          //  Referenced by:
                                          //    '<S13>/Safe longitudinal distance'
                                          //    '<S18>/Target Course'

  real_T P_dt;                         // Variable: P_dt
                                          //  Referenced by: '<S22>/FSM ACC'

  real_T P_emerg_xmin;                 // Variable: P_emerg_xmin
                                          //  Referenced by: '<S22>/FSM ACC'

  real_T P_lead_eymax;                 // Variable: P_lead_eymax
                                          //  Referenced by: '<S11>/Lead Localisation'

  real_T P_p_T;                        // Variable: P_p_T
                                          //  Referenced by: '<S27>/poly5_ff'

  real_T P_p_Tt;                       // Variable: P_p_Tt
                                          //  Referenced by: '<S27>/poly5_ff'

  real_T P_p_c_1;                      // Variable: P_p_c_1
                                          //  Referenced by: '<S22>/FSM ACC'

  real_T P_task_dt;                    // Variable: P_task_dt
                                          //  Referenced by: '<S2>/MATLAB Function'

  real32_T P_cx_k;                     // Variable: P_cx_k
                                          //  Referenced by: '<S17>/Feed-Back Control'

  real32_T P_cy_v_min;                 // Variable: P_cy_v_min
                                          //  Referenced by: '<S16>/Positive case'

  real32_T P_p_delta_max;              // Variable: P_p_delta_max
                                          //  Referenced by: '<S16>/Saturation'

  real32_T P_p_delta_min;              // Variable: P_p_delta_min
                                          //  Referenced by: '<S16>/Saturation'

  real32_T P_p_un_max;                 // Variable: P_p_un_max
                                          //  Referenced by: '<S19>/Saturation'

  real32_T P_p_un_min;                 // Variable: P_p_un_min
                                          //  Referenced by: '<S19>/Saturation'

  uint8_T CarInputsCmdForward;         // Variable: CarInputsCmdForward
                                          //  Referenced by: '<S9>/Drive Comand'

  uint8_T CarInputsCmdHalt;            // Variable: CarInputsCmdHalt
                                          //  Referenced by: '<S9>/Drive Comand'

  uint8_T CarInputsCmdReverse;         // Variable: CarInputsCmdReverse
                                          //  Referenced by: '<S9>/Drive Comand'

  uint8_T CarInputsCmdSlow;            // Variable: CarInputsCmdSlow
                                          //  Referenced by: '<S9>/Drive Comand'

  uint8_T ManeuverTypeBreakupLaneChange;
                                      // Variable: ManeuverTypeBreakupLaneChange
                                         //  Referenced by:
                                         //    '<S9>/Drive Comand'
                                         //    '<S22>/FSM ACC'

  uint8_T ManeuverTypeLaneChange;      // Variable: ManeuverTypeLaneChange
                                          //  Referenced by:
                                          //    '<S9>/Drive Comand'
                                          //    '<S22>/FSM ACC'

  uint8_T ManeuverTypePark;            // Variable: ManeuverTypePark
                                          //  Referenced by:
                                          //    '<S9>/Drive Comand'
                                          //    '<S14>/Constant'

  uint8_T ManeuverTypePathFollow;      // Variable: ManeuverTypePathFollow
                                          //  Referenced by: '<S9>/Drive Comand'

  SL_Bus_mbmadmsgs_DriveManeuver Out1_Y0;// Computed Parameter: Out1_Y0
                                            //  Referenced by: '<S74>/Out1'

  SL_Bus_mbmadmsgs_DriveManeuver Constant_Value;// Computed Parameter: Constant_Value
                                                   //  Referenced by: '<S70>/Constant'

  SL_Bus_mbmadmsgs_CarOutputsExtList Out1_Y0_l;// Computed Parameter: Out1_Y0_l
                                                  //  Referenced by: '<S62>/Out1'

  SL_Bus_mbmadmsgs_CarOutputsExtList Constant_Value_b;// Computed Parameter: Constant_Value_b
                                                         //  Referenced by: '<S59>/Constant'

  SL_Bus_mbmadmsgs_CarInputs Constant_Value_m;// Computed Parameter: Constant_Value_m
                                                 //  Referenced by: '<S39>/Constant'

  SL_Bus_mbsafemsgs_FaultInjection Out1_Y0_h;// Computed Parameter: Out1_Y0_h
                                                //  Referenced by: '<S67>/Out1'

  SL_Bus_mbsafemsgs_FaultInjection Constant_Value_a;// Computed Parameter: Constant_Value_a
                                                       //  Referenced by: '<S66>/Constant'

  SL_Bus_mbsafemsgs_CheckpointSequence Constant_Value_o;// Computed Parameter: Constant_Value_o
                                                           //  Referenced by: '<S42>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_d;// Computed Parameter: Constant_Value_d
                                                   //  Referenced by: '<S49>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_k;// Computed Parameter: Constant_Value_k
                                                   //  Referenced by: '<S50>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_n;// Computed Parameter: Constant_Value_n
                                                   //  Referenced by: '<S51>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_b2;// Computed Parameter: Constant_Value_b2
                                                    //  Referenced by: '<S52>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_i;// Computed Parameter: Constant_Value_i
                                                   //  Referenced by: '<S53>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_j;// Computed Parameter: Constant_Value_j
                                                   //  Referenced by: '<S54>/Constant'

  CTRLREFERENCE ctrlref_Y0;            // Computed Parameter: ctrlref_Y0
                                          //  Referenced by: '<S2>/ctrlref'

  real_T poly5_ff_P_cv_kr;             // Expression: P_cv_kr
                                          //  Referenced by: '<S27>/poly5_ff'

  real_T poly5_ff_P_p_k;               // Expression: P_p_k
                                          //  Referenced by: '<S27>/poly5_ff'

  real_T TargetCourse_P_p_l;           // Expression: P_p_l
                                          //  Referenced by: '<S18>/Target Course'

  real_T Constant1_Value;              // Expression: 0.02
                                          //  Referenced by: '<S12>/Constant1'

  uint64_T Constant1_Value_i;          // Expression: uint64(1)
                                          //  Referenced by: '<S41>/Constant1'

  uint64_T UnitDelay_InitialCondition;
                               // Computed Parameter: UnitDelay_InitialCondition
                                  //  Referenced by: '<S61>/Unit Delay'

  uint64_T Bias_Bias;                  // Computed Parameter: Bias_Bias
                                          //  Referenced by: '<S61>/Bias'

  real32_T Positivecase_UpperSat;   // Computed Parameter: Positivecase_UpperSat
                                       //  Referenced by: '<S16>/Positive case'

  real32_T Negativecase_UpperSat;   // Computed Parameter: Negativecase_UpperSat
                                       //  Referenced by: '<S16>/Negative case'

  real32_T Negativecase_LowerSat;   // Computed Parameter: Negativecase_LowerSat
                                       //  Referenced by: '<S16>/Negative case'

  real32_T kpsi_Gain;                  // Computed Parameter: kpsi_Gain
                                          //  Referenced by: '<S16>/kpsi'

  real32_T Switch_Threshold;           // Computed Parameter: Switch_Threshold
                                          //  Referenced by: '<S16>/Switch'

  real32_T kff_Gain;                   // Expression: P_p_l
                                          //  Referenced by: '<S16>/kff'

  real32_T ky_Gain;                    // Computed Parameter: ky_Gain
                                          //  Referenced by: '<S16>/ky'

  real32_T DiscreteTimeIntegrator_gainval;
                           // Computed Parameter: DiscreteTimeIntegrator_gainval
                              //  Referenced by: '<S16>/Discrete-Time Integrator'

  real32_T DiscreteTimeIntegrator_IC;
                                // Computed Parameter: DiscreteTimeIntegrator_IC
                                   //  Referenced by: '<S16>/Discrete-Time Integrator'

  real32_T ki_Gain;                    // Computed Parameter: ki_Gain
                                          //  Referenced by: '<S16>/ki'

  real32_T deltamax_Gain;              // Computed Parameter: deltamax_Gain
                                          //  Referenced by: '<S16>/deltamax'

  real32_T Constant1_Value_l;          // Expression: single(0)
                                          //  Referenced by: '<S28>/Constant1'

  real32_T uvp_Y0;                     // Computed Parameter: uvp_Y0
                                          //  Referenced by: '<S28>/uvp'

  real32_T UnitDelay1_InitialCondition;// Expression: single(0)
                                          //  Referenced by: '<S28>/Unit Delay1'

  real32_T Gain_Gain;                  // Computed Parameter: Gain_Gain
                                          //  Referenced by: '<S28>/Gain'

  real32_T UnitDelay_InitialCondition_c;// Expression: single(0)
                                           //  Referenced by: '<S28>/Unit Delay'

  real32_T Gain2_Gain;                 // Computed Parameter: Gain2_Gain
                                          //  Referenced by: '<S28>/Gain2'

  real32_T Gain1_Gain;                 // Computed Parameter: Gain1_Gain
                                          //  Referenced by: '<S28>/Gain1'

  real32_T int1_gainval;               // Computed Parameter: int1_gainval
                                          //  Referenced by: '<S30>/int1'

  real32_T int1_IC;                    // Computed Parameter: int1_IC
                                          //  Referenced by: '<S30>/int1'

  real32_T Constant1_Value_ld;         // Expression: single(1)
                                          //  Referenced by: '<S30>/Constant1'

  real32_T Constant_Value_c;           // Expression: single(0)
                                          //  Referenced by: '<S17>/Constant'

  real32_T u_Y0;                       // Computed Parameter: u_Y0
                                          //  Referenced by: '<S17>/u'

  real32_T Saturation_UpperSat;        // Expression: P_p_k
                                          //  Referenced by: '<S17>/Saturation'

  real32_T Saturation_LowerSat;       // Computed Parameter: Saturation_LowerSat
                                         //  Referenced by: '<S17>/Saturation'

  real32_T u_Y0_d;                     // Computed Parameter: u_Y0_d
                                          //  Referenced by: '<S35>/u'

  real32_T dtTi_Gain;                  // Computed Parameter: dtTi_Gain
                                          //  Referenced by: '<S35>/dt Ti'

  real32_T uiold_InitialCondition;     // Expression: single(0)
                                          //  Referenced by: '<S35>/uiold'

  real32_T uiold_InitialCondition_j;   // Expression: single(0)
                                          //  Referenced by: '<S33>/uiold'

  real32_T TdTa_Gain;                  // Computed Parameter: TdTa_Gain
                                          //  Referenced by: '<S33>/Td Ta'

  real32_T kp_Gain;                    // Expression: P_cv_kr
                                          //  Referenced by: '<S32>/kp'

  real32_T Constant_Value_at;          // Expression: single(0.0)
                                          //  Referenced by: '<S12>/Constant'

  real32_T Gain_Gain_k;                // Computed Parameter: Gain_Gain_k
                                          //  Referenced by: '<S12>/Gain'

  real32_T Delay_InitialCondition; // Computed Parameter: Delay_InitialCondition
                                      //  Referenced by: '<S9>/Delay'

  boolean_T UnitDelay2_InitialCondition;// Expression: true
                                           //  Referenced by: '<S28>/Unit Delay2'

  boolean_T Constant_Value_ia;         // Expression: false
                                          //  Referenced by: '<S28>/Constant'

  boolean_T LoopBreak_InitialCondition;
                               // Computed Parameter: LoopBreak_InitialCondition
                                  //  Referenced by: '<S19>/Loop Break'

  boolean_T Constant_Value_je;         // Computed Parameter: Constant_Value_je
                                          //  Referenced by: '<S37>/Constant'

  boolean_T Constant_Value_ic;         // Expression: true
                                          //  Referenced by: '<S41>/Constant'

  boolean_T Constant_Value_i2;         // Computed Parameter: Constant_Value_i2
                                          //  Referenced by: '<S73>/Constant'

  boolean_T Constant_Value_br;         // Expression: true
                                          //  Referenced by: '<Root>/Constant'

  uint8_T ManualSwitch_CurrentSetting;
                              // Computed Parameter: ManualSwitch_CurrentSetting
                                 //  Referenced by: '<S17>/Manual Switch'

  uint8_T Bias_Bias_b;                 // Computed Parameter: Bias_Bias_b
                                          //  Referenced by: '<S11>/Bias'

  uint8_T Constant_Value_oq;           // Expression: uint8(0)
                                          //  Referenced by: '<S36>/Constant'

  uint8_T carid_Value;                 // Expression: uint8(0)
                                          //  Referenced by: '<S1>/carid'

};

// Real-time Model Data Structure
struct tag_RTM_c01_car0_ft_T {
  const char_T * volatile errorStatus;
};

extern const ConstB_c01_car0_ft_T c01_car0_ft_ConstB;// constant block i/o

// Class declaration for model c01_car0_ft
class c01_car0_ft final
{
  // public data and function members
 public:
  // Copy Constructor
  c01_car0_ft(c01_car0_ft const&) = delete;

  // Assignment Operator
  c01_car0_ft& operator= (c01_car0_ft const&) & = delete;

  // Move Constructor
  c01_car0_ft(c01_car0_ft &&) = delete;

  // Move Assignment Operator
  c01_car0_ft& operator= (c01_car0_ft &&) = delete;

  // Real-Time Model get method
  RT_MODEL_c01_car0_ft_T * getRTM();

  // Root outports get method
  const ExtY_c01_car0_ft_T &getExternalOutputs() const
  {
    return c01_car0_ft_Y;
  }

  // model initialize function
  void initialize();

  // model step function
  void step();

  // model terminate function
  void terminate();

  // Constructor
  c01_car0_ft();

  // Destructor
  ~c01_car0_ft();

  // private data and function members
 private:
  // External outputs
  ExtY_c01_car0_ft_T c01_car0_ft_Y;

  // Block signals
  B_c01_car0_ft_T c01_car0_ft_B;

  // Block states
  DW_c01_car0_ft_T c01_car0_ft_DW;

  // Tunable parameters
  static P_c01_car0_ft_T c01_car0_ft_P;

  // private member function(s) for subsystem '<S38>/Extract seqctr mutex'
  static void c01_car0_ft_Extractseqctrmutex(uint64_T rtu_seqctr, uint32_T
    rty_y[8]);

  // private member function(s) for subsystem '<S71>/MATLAB Function1'
  static void c01_car0_ft_MATLABFunction1(uint64_T rtu_seqctr, const
    SL_Bus_builtin_interfaces_Time *rtu_time, CHECKPOINTMSG *rty_msg);

  // private member function(s) for subsystem '<Root>'
  void c01_car0_ft_mbc_ppval(uint32_T varargin_1, const real32_T varargin_2[200],
    const real32_T varargin_3[1600], real32_T varargin_4, int32_T varargin_5,
    real32_T y[2], real32_T yd[2], real32_T ydd[2], int32_T *pidx);
  real32_T c01_car0_ft_rt_powf_snf(real32_T u0, real32_T u1);
  real32_T c01_car0_ft_rt_atan2f_snf(real32_T u0, real32_T u1);
  void c01_car0_ft_SystemCore_setup(ros_slros2_internal_block_Pub_T *obj);
  void c01_car0_f_SystemCore_setup_acu(ros_slros2_internal_block_Sub_T *obj);
  void c01_car0_ft_SystemCore_setup_a(ros_slros2_internal_block_Sub_T *obj);
  void c01_car0_ft_SystemCore_setup_ac(ros_slros2_internal_block_Sub_T *obj);

  // Real-Time Model
  RT_MODEL_c01_car0_ft_T c01_car0_ft_M;
};

extern volatile boolean_T stopRequested;
extern volatile boolean_T runModel;

//-
//  These blocks were eliminated from the model due to optimizations:
//
//  Block '<S9>/Bus Creator1' : Unused code path elimination
//  Block '<S9>/Gain' : Unused code path elimination
//  Block '<S1>/Rate Transition' : Unused code path elimination
//  Block '<S58>/Delay Input1' : Unused code path elimination
//  Block '<S58>/FixPt Relational Operator' : Unused code path elimination
//  Block '<S68>/Delay Input1' : Unused code path elimination
//  Block '<S68>/FixPt Relational Operator' : Unused code path elimination
//  Block '<S56>/Data Type Conversion' : Eliminate redundant data type conversion
//  Block '<S56>/Data Type Conversion3' : Eliminate redundant data type conversion
//  Block '<S56>/Data Type Conversion4' : Eliminate redundant data type conversion
//  Block '<S64>/Data Type Conversion' : Eliminate redundant data type conversion
//  Block '<S64>/Data Type Conversion3' : Eliminate redundant data type conversion
//  Block '<S64>/Data Type Conversion4' : Eliminate redundant data type conversion
//  Block '<S82>/Data Type Conversion' : Eliminate redundant data type conversion
//  Block '<S82>/Data Type Conversion3' : Eliminate redundant data type conversion
//  Block '<S82>/Data Type Conversion4' : Eliminate redundant data type conversion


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
//  '<Root>' : 'c01_car0_ft'
//  '<S1>'   : 'c01_car0_ft/Motion Control'
//  '<S2>'   : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg'
//  '<S3>'   : 'c01_car0_ft/Motion Control/Variant Display Maneuver'
//  '<S4>'   : 'c01_car0_ft/Motion Control/caroutputsext msg'
//  '<S5>'   : 'c01_car0_ft/Motion Control/checkManeuver'
//  '<S6>'   : 'c01_car0_ft/Motion Control/faultinjection msg'
//  '<S7>'   : 'c01_car0_ft/Motion Control/maneuver msg'
//  '<S8>'   : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/MATLAB Function'
//  '<S9>'   : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/Motion Control'
//  '<S10>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/carinputs msg'
//  '<S11>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/Motion Control/ACC Vehicle Localization'
//  '<S12>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/Motion Control/ACC-Switch'
//  '<S13>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/Motion Control/ACC_Emergency Stop'
//  '<S14>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/Motion Control/Compare To Constant'
//  '<S15>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/Motion Control/Drive Comand'
//  '<S16>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/Motion Control/Lateral Control'
//  '<S17>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/Motion Control/Position Control '
//  '<S18>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/Motion Control/Reference Path'
//  '<S19>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/Motion Control/Speed Control'
//  '<S20>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/Motion Control/ACC Vehicle Localization/Ego Localisation'
//  '<S21>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/Motion Control/ACC Vehicle Localization/Lead Localisation'
//  '<S22>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/Motion Control/ACC_Emergency Stop/Adaptive Cruise Control'
//  '<S23>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/Motion Control/ACC_Emergency Stop/Safe longitudinal distance'
//  '<S24>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/Motion Control/ACC_Emergency Stop/Adaptive Cruise Control/FSM ACC'
//  '<S25>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/Motion Control/Lateral Control/Lateral Error'
//  '<S26>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/Motion Control/Lateral Control/Normalize circle'
//  '<S27>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/Motion Control/Position Control /Feed-Forward Control'
//  '<S28>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/Motion Control/Position Control /Feed-Forward Control/Gvp1'
//  '<S29>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/Motion Control/Position Control /Feed-Forward Control/poly5_ff'
//  '<S30>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/Motion Control/Position Control /Feed-Forward Control/time'
//  '<S31>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/Motion Control/Reference Path/Target Course'
//  '<S32>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/Motion Control/Speed Control/Controller'
//  '<S33>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/Motion Control/Speed Control/Controller/D'
//  '<S34>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/Motion Control/Speed Control/Controller/I'
//  '<S35>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/Motion Control/Speed Control/Controller/I/I'
//  '<S36>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/carinputs msg/ROS2 Publish'
//  '<S37>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/carinputs msg/Subsystem'
//  '<S38>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/carinputs msg/cp 33'
//  '<S39>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/carinputs msg/ROS2 Publish/Blank Message'
//  '<S40>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/carinputs msg/ROS2 Publish/Publish'
//  '<S41>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/carinputs msg/ROS2 Publish/generate cpseq'
//  '<S42>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/carinputs msg/ROS2 Publish/generate cpseq/Blank Message2'
//  '<S43>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/carinputs msg/ROS2 Publish/generate cpseq/cp1'
//  '<S44>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/carinputs msg/ROS2 Publish/generate cpseq/cp2'
//  '<S45>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/carinputs msg/ROS2 Publish/generate cpseq/cp3'
//  '<S46>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/carinputs msg/ROS2 Publish/generate cpseq/cp4'
//  '<S47>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/carinputs msg/ROS2 Publish/generate cpseq/cp5'
//  '<S48>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/carinputs msg/ROS2 Publish/generate cpseq/cp6'
//  '<S49>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/carinputs msg/ROS2 Publish/generate cpseq/cp1/Blank Message'
//  '<S50>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/carinputs msg/ROS2 Publish/generate cpseq/cp2/Blank Message'
//  '<S51>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/carinputs msg/ROS2 Publish/generate cpseq/cp3/Blank Message'
//  '<S52>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/carinputs msg/ROS2 Publish/generate cpseq/cp4/Blank Message'
//  '<S53>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/carinputs msg/ROS2 Publish/generate cpseq/cp5/Blank Message'
//  '<S54>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/carinputs msg/ROS2 Publish/generate cpseq/cp6/Blank Message'
//  '<S55>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/carinputs msg/cp 33/Extract seqctr mutex'
//  '<S56>'  : 'c01_car0_ft/Motion Control/Motion Control and carinputs msg/carinputs msg/cp 33/mbrt_checkpoint'
//  '<S57>'  : 'c01_car0_ft/Motion Control/Variant Display Maneuver/None'
//  '<S58>'  : 'c01_car0_ft/Motion Control/caroutputsext msg/Detect Change'
//  '<S59>'  : 'c01_car0_ft/Motion Control/caroutputsext msg/Subscribe1'
//  '<S60>'  : 'c01_car0_ft/Motion Control/caroutputsext msg/cp 32'
//  '<S61>'  : 'c01_car0_ft/Motion Control/caroutputsext msg/ctr'
//  '<S62>'  : 'c01_car0_ft/Motion Control/caroutputsext msg/Subscribe1/Enabled Subsystem'
//  '<S63>'  : 'c01_car0_ft/Motion Control/caroutputsext msg/cp 32/Extract seqctr mutex'
//  '<S64>'  : 'c01_car0_ft/Motion Control/caroutputsext msg/cp 32/mbrt_checkpoint'
//  '<S65>'  : 'c01_car0_ft/Motion Control/checkManeuver/Chart'
//  '<S66>'  : 'c01_car0_ft/Motion Control/faultinjection msg/Subscribe1'
//  '<S67>'  : 'c01_car0_ft/Motion Control/faultinjection msg/Subscribe1/Enabled Subsystem'
//  '<S68>'  : 'c01_car0_ft/Motion Control/maneuver msg/Detect Change'
//  '<S69>'  : 'c01_car0_ft/Motion Control/maneuver msg/MATLAB Function'
//  '<S70>'  : 'c01_car0_ft/Motion Control/maneuver msg/Subscribe1'
//  '<S71>'  : 'c01_car0_ft/Motion Control/maneuver msg/bus conversion'
//  '<S72>'  : 'c01_car0_ft/Motion Control/maneuver msg/cp 31'
//  '<S73>'  : 'c01_car0_ft/Motion Control/maneuver msg/set cpseq'
//  '<S74>'  : 'c01_car0_ft/Motion Control/maneuver msg/Subscribe1/Enabled Subsystem'
//  '<S75>'  : 'c01_car0_ft/Motion Control/maneuver msg/bus conversion/MATLAB Function1'
//  '<S76>'  : 'c01_car0_ft/Motion Control/maneuver msg/bus conversion/MATLAB Function2'
//  '<S77>'  : 'c01_car0_ft/Motion Control/maneuver msg/bus conversion/MATLAB Function3'
//  '<S78>'  : 'c01_car0_ft/Motion Control/maneuver msg/bus conversion/MATLAB Function4'
//  '<S79>'  : 'c01_car0_ft/Motion Control/maneuver msg/bus conversion/MATLAB Function5'
//  '<S80>'  : 'c01_car0_ft/Motion Control/maneuver msg/bus conversion/MATLAB Function6'
//  '<S81>'  : 'c01_car0_ft/Motion Control/maneuver msg/cp 31/Extract seqctr mutex'
//  '<S82>'  : 'c01_car0_ft/Motion Control/maneuver msg/cp 31/mbrt_checkpoint'

#endif                                 // RTW_HEADER_c01_car0_ft_h_

//
// File trailer for generated code.
//
// [EOF]
//
