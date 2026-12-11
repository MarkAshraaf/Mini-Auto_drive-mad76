//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: p01_car0_ft.h
//
// Code generated for Simulink model 'p01_car0_ft'.
//
// Model version                  : 4.18
// Simulink Coder version         : 9.9 (R2023a) 19-Nov-2022
// C/C++ source code generated on : Wed Aug  9 11:10:48 2023
//
// Target selection: ert.tlc
// Embedded hardware selection: Intel->x86-64 (Linux 64)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#ifndef RTW_HEADER_p01_car0_ft_h_
#define RTW_HEADER_p01_car0_ft_h_
#include <time.h>
#include <cstdlib>
#include "rtwtypes.h"
#include "mbsafe/mbsafe-tp.hpp"
#include "slros2_initialize.h"
#include "p01_car0_ft_types.h"
#include "CheckpointSequenceMsg.h"
#include "CheckpointMsg.h"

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
struct B_p01_car0_ft_T {
  struct_3lwZaqDWQIBLorqfPPREtC track_lanes[2];
  SL_Bus_mbmadmsgs_DriveManeuver BusAssignment;// '<S21>/Bus Assignment'
  real32_T mancoefs[1600];
  real32_T mancoefs_m[800];
  real32_T manpoints[600];
  real32_T coefs[400];
  real32_T pp_coefs[400];
  real32_T varargin_3[400];
  SL_Bus_mbmadmsgs_DriveRoute In1;     // '<S45>/In1'
  SL_Bus_mbmadmsgs_DriveRoute b_varargout_2;
  SL_Bus_mbmadmsgs_CarOutputsExtList In1_h;// '<S43>/In1'
  SL_Bus_mbmadmsgs_CarOutputsExtList b_varargout_2_c;
  SL_Bus_mbsafemsgs_CheckpointSequence BusAssignment2;// '<S25>/Bus Assignment2' 
  real32_T track_lanes_k[200];
  real32_T points[200];
  real32_T d[200];
  real32_T d_c[200];
  uint32_T rtb_maneuver_segments[200];
  real32_T points_b[153];
  real32_T pps[102];
  real32_T r[102];
  real32_T rd[102];
  real32_T rdd[102];
  real32_T s[102];
  real32_T dvdf[100];
  int32_T tmp_data[51];
  int32_T tmp_data_c[51];
  int32_T tmp_data_f[51];
  real32_T d_p[51];
  real32_T b_t_data[51];
  real32_T tmp_data_g[51];
  real32_T psi[51];
  real32_T v[51];
  real32_T adivv[51];
  real32_T md[51];
  real32_T in2_data[51];
  real32_T dx[50];
  SL_Bus_mbsafemsgs_Checkpoint BusAssignment_e;// '<S27>/Bus Assignment'
  SL_Bus_mbsafemsgs_Checkpoint BusAssignment_f;// '<S28>/Bus Assignment'
  SL_Bus_mbsafemsgs_Checkpoint BusAssignment_c;// '<S29>/Bus Assignment'
  SL_Bus_mbsafemsgs_Checkpoint BusAssignment_g;// '<S30>/Bus Assignment'
  SL_Bus_mbsafemsgs_Checkpoint BusAssignment_g1;// '<S31>/Bus Assignment'
  SL_Bus_mbsafemsgs_Checkpoint BusAssignment_g1h;// '<S32>/Bus Assignment'
  real32_T t[20];
  real32_T v_g[20];
  real32_T d_x[20];
  real32_T b_x[20];
  SL_Bus_mbmadmsgs_CarOutputsExt outputsext[2];
  real32_T traj_c[12];
  real32_T traj_cd[10];
  SL_Bus_mbmadmsgs_CarOutputsExt expl_temp;
  real32_T b_c[8];
  real32_T c[8];
  real32_T c_m[8];
  real32_T c_n[8];
  real32_T c_p[8];
  real32_T c_l[8];
  real32_T c_j[8];
  emxArray_real32_T_p01_car0_ft_T b_t_data_d;
  emxArray_real32_T_p01_car0_ft_T b_t_data_g;
  real32_T traj_c_l[6];
  real32_T self[5];
  real32_T w[5];
  real32_T traj_cd_d[5];
  real_T ndbl;
  real_T apnd;
  real_T cdiff;
  real32_T fv[2];
  real32_T ds1[2];
  real32_T ds2[2];
  real32_T sde[2];
  real32_T sdde[2];
  real32_T s0[2];
  real32_T h_y[2];
  real32_T h_y_d[2];
  real32_T ds1_l[2];
  real32_T ds2_o[2];
  real32_T d12[2];
  real32_T sdv[2];
  real32_T sddv[2];
  uint64_T ctr;                        // '<S16>/Bias'
  uint64_T ctr_d;                      // '<S19>/Bias'
  uint32_T y[8];                       // '<S11>/Extract seqctr mutex'
  uint32_T y_k[8];                     // '<S10>/Extract seqctr mutex'
  int32_T mbrt_gettime_ext[2];         // '<S20>/mbrt_gettime_ext'
  int32_T mbrt_gettime_ext_j[2];       // '<S17>/mbrt_gettime_ext'
  int32_T b_t_size[2];
  int32_T tmp_size[2];
  int32_T tmp_size_b[2];
  real32_T dist;
  real32_T a;
  real32_T b_a;
  real32_T d_a;
  real32_T x;
  real32_T x12;
  real32_T xinit;
  real32_T ddd;
  real32_T traj_te;
  real32_T b_x_n;
  real32_T b_dx;
  real32_T c_dx;
  real32_T ds1len;
  real32_T ds2len;
  real32_T y_b;
  real32_T b_y;
  real32_T c_y;
  real32_T b_b_tmp;
  real32_T traj_c_tmp;
  real32_T traj_c_tmp_l;
  real32_T lap;
  real32_T x_h;
  real32_T dx_b;
  real32_T b_x_d;
  real32_T ds1len_e;
  real32_T e_a;
  real32_T y_bj;
  real32_T v_j;
  real32_T b_y_f;
  real32_T scale;
  real32_T absxk;
  real32_T t_a;
  real32_T r_j;
  real32_T divdifij;
  real32_T dzzdx;
  real32_T s_tmp;
  real32_T d_j;
  real32_T kd;
  real32_T b1;
  real32_T lap_o;
  real32_T x_n;
  real32_T dx_i;
  real32_T y_o;
  real32_T f;
  real32_T wxlookahead;
  real32_T dmin;
  real32_T x12_n;
  real32_T xinit_m;
  real32_T ddd_c;
  real32_T deltax;
  real32_T ddd_tmp;
  real32_T dx_m;
  real32_T y_m;
  real32_T y_j;
  real32_T dmin_h;
  real32_T x12_c;
  real32_T xinit_c;
  real32_T ddd_p;
  real32_T b_dx_p;
  real32_T sddv_a;
  real32_T d12_idx_0;
  real32_T d12_idx_1;
  real32_T sdv_idx_0;
  real32_T p;
  real32_T in3;
  real32_T dx_e;
  real32_T y_a;
  real32_T x_tmp;
  real32_T p_a;
  int32_T selfidx;
  int32_T i;
  int32_T mancoefs_tmp;
  int32_T imin2;
  int32_T imin1;
  int32_T pidx;
  int32_T e;
  int32_T bidx2;
  int32_T j;
  int32_T pidx_i;
  int32_T bidx1;
  int32_T bidx2_l;
  int32_T d_o;
  int32_T c_tmp;
  int32_T c_tmp_o;
  int32_T dpg;
  int32_T pg;
  int32_T pgp1;
  int32_T nm1d2;
  int32_T c_n_i;
  int32_T b_k;
  int32_T pidx_f;
  int32_T bidx1_i;
  int32_T bidx2_f;
  int32_T qY;
  int32_T d_g;
  int32_T c_tmp_c;
  int32_T c_tmp_o3;
  int32_T newNumel;
  int32_T i_l;
  int32_T n;
  int32_T lap_m;
  int32_T i_m;
  int32_T c_tmp_cn;
  int32_T b;
  int32_T c_tmp_f;
  int32_T c_tmp_p;
  int32_T y_tmp;
  int32_T n_e;
  int32_T inext;
  int32_T imin1_o;
  int32_T e_h;
  int32_T c_tmp_l;
  int32_T c_tmp_h;
  int32_T loop_ub;
  int32_T y_idx_1;
  int32_T scalarLB;
  int32_T vectorUB;
  int32_T y_data_tmp;
  int32_T i_me;
  int32_T stride_0_1;
  int32_T stride_1_1;
  int32_T loop_ub_m;
  int32_T ix;
  int32_T iac;
  int32_T b_iac;
  int32_T ia;
  int32_T lap_h;
  int32_T pidx_c;
  int32_T bidx2_k;
  int32_T c_tmp_pc;
  int32_T c_tmp_px;
  int32_T k;
  int32_T i1;
  int32_T i2;
  int32_T i3;
  uint32_T rtb_maneuver_breakslen;
  uint32_T qY_p;
  uint32_T qY_a;
  uint32_T q0;
  uint32_T qY_j;
  uint32_T qY_e;
  uint32_T q0_o;
  uint32_T qY_b;
  uint32_T qY_ao;
  uint32_T q0_g;
  uint32_T u;
  uint32_T u1;
  uint32_T u2;
  uint32_T u3;
  int8_T p_e;
  uint8_T leadid;                      // '<S13>/getLeadID'
  boolean_T breakup;      // '<S13>/standstill detection and lane localization'
  boolean_T onLeftLane;                // '<S13>/getLeadID'
  boolean_T switchOK;
  boolean_T kappaValid;
  boolean_T gridValid;
  boolean_T b_f;
  boolean_T j_h;
};

// Block states (default storage) for system '<Root>'
struct DW_p01_car0_ft_T {
  Mbc_Poly5LaneChangePlanner_p0_T planner;// '<S7>/Local Planner'
  ros_slros2_internal_block_Pub_T obj; // '<S24>/SinkBlock'
  ros_slros2_internal_block_Sub_T obj_e;// '<S44>/SourceBlock'
  ros_slros2_internal_block_Sub_T obj_o;// '<S42>/SourceBlock'
  uint64_T UnitDelay_DSTATE;           // '<S16>/Unit Delay'
  uint64_T UnitDelay_DSTATE_j;         // '<S19>/Unit Delay'
  uint32_T durationCounter_1;
                          // '<S13>/standstill detection and lane localization'
  uint32_T durationCounter_1_j;
                          // '<S13>/standstill detection and lane localization'
  uint32_T durationCounter_1_i;
                          // '<S13>/standstill detection and lane localization'
  boolean_T Delay_DSTATE;              // '<S6>/Delay'
  uint8_T tmpid;          // '<S13>/standstill detection and lane localization'
  uint8_T is_active_c17_mad_lib;
                          // '<S13>/standstill detection and lane localization'
  uint8_T is_c17_mad_lib; // '<S13>/standstill detection and lane localization'
  uint8_T is_c9_mad_lib;               // '<S6>/Maneuver FSM'
  boolean_T planner_not_empty;         // '<S7>/Local Planner'
};

// Invariant block signals (default storage)
struct ConstB_p01_car0_ft_T {
  uint32_T Width;                      // '<S25>/Width'
};

// External outputs (root outports fed by signals with default storage)
struct ExtY_p01_car0_ft_T {
  boolean_T default_c;                 // '<Root>/default'
};

// Parameters (default storage)
struct P_p01_car0_ft_T_ {
  struct_vJ8Fspq3JDdIkUCHppgJcD P_track;// Variable: P_track
                                           //  Referenced by:
                                           //    '<S7>/Local Planner'
                                           //    '<S13>/getLeadID'

  CHECKPOINTSEQUENCEMSG P_cpseq;       // Variable: P_cpseq
                                          //  Referenced by: '<S7>/Local Planner'

  struct_XHrCZ90cAs7dvf8ayjOHL P_C0;   // Variable: P_C0
                                          //  Referenced by:
                                          //    '<S17>/Constant'
                                          //    '<S20>/Constant'

  CHECKPOINTMSG P_cp;                  // Variable: P_cp
                                          //  Referenced by: '<S9>/Constant'

  real_T P_lead_eymax_car;             // Variable: P_lead_eymax_car
                                          //  Referenced by: '<S13>/getLeadID'

  real_T P_lead_overtake_dist;         // Variable: P_lead_overtake_dist
                                          //  Referenced by: '<S13>/getLeadID'

  real_T P_lead_overtake_xmin;         // Variable: P_lead_overtake_xmin
                                          //  Referenced by: '<S13>/getLeadID'

  real_T P_p_c_1;                      // Variable: P_p_c_1
                                          //  Referenced by: '<S7>/Local Planner'

  real_T P_p_c_2;                      // Variable: P_p_c_2
                                          //  Referenced by: '<S7>/Local Planner'

  real_T P_p_l;                        // Variable: P_p_l
                                          //  Referenced by: '<S7>/Local Planner'

  real_T P_p_rear_1;                   // Variable: P_p_rear_1
                                          //  Referenced by: '<S7>/Local Planner'

  real_T P_w_coefs[1600];              // Variable: P_w_coefs
                                          //  Referenced by: '<S7>/Local Planner'

  real_T P_w_points[600];              // Variable: P_w_points
                                          //  Referenced by: '<S7>/Local Planner'

  uint32_T P_w_breakslen;              // Variable: P_w_breakslen
                                          //  Referenced by: '<S7>/Local Planner'

  uint32_T P_w_segments[200];          // Variable: P_w_segments
                                          //  Referenced by: '<S7>/Local Planner'

  uint8_T ManeuverTypeBreakupLaneChange;
                                      // Variable: ManeuverTypeBreakupLaneChange
                                         //  Referenced by:
                                         //    '<S6>/Maneuver FSM'
                                         //    '<S7>/Local Planner'

  uint8_T ManeuverTypeLaneChange;      // Variable: ManeuverTypeLaneChange
                                          //  Referenced by:
                                          //    '<S6>/Maneuver FSM'
                                          //    '<S7>/Local Planner'

  uint8_T ManeuverTypePark;            // Variable: ManeuverTypePark
                                          //  Referenced by: '<S6>/Maneuver FSM'

  uint8_T ManeuverTypePathFollow;      // Variable: ManeuverTypePathFollow
                                          //  Referenced by: '<S6>/Maneuver FSM'

  SL_Bus_mbmadmsgs_DriveManeuver Constant_Value;// Computed Parameter: Constant_Value
                                                   //  Referenced by: '<S22>/Constant'

  SL_Bus_mbmadmsgs_DriveRoute Out1_Y0; // Computed Parameter: Out1_Y0
                                          //  Referenced by: '<S45>/Out1'

  SL_Bus_mbmadmsgs_DriveRoute Constant_Value_o;// Computed Parameter: Constant_Value_o
                                                  //  Referenced by: '<S44>/Constant'

  SL_Bus_mbmadmsgs_CarOutputsExtList Out1_Y0_a;// Computed Parameter: Out1_Y0_a
                                                  //  Referenced by: '<S43>/Out1'

  SL_Bus_mbmadmsgs_CarOutputsExtList Constant_Value_oe;// Computed Parameter: Constant_Value_oe
                                                          //  Referenced by: '<S42>/Constant'

  SL_Bus_mbsafemsgs_CheckpointSequence Constant_Value_m;// Computed Parameter: Constant_Value_m
                                                           //  Referenced by: '<S26>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_i;// Computed Parameter: Constant_Value_i
                                                   //  Referenced by: '<S33>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_p;// Computed Parameter: Constant_Value_p
                                                   //  Referenced by: '<S34>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_d;// Computed Parameter: Constant_Value_d
                                                   //  Referenced by: '<S35>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_j;// Computed Parameter: Constant_Value_j
                                                   //  Referenced by: '<S36>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_b;// Computed Parameter: Constant_Value_b
                                                   //  Referenced by: '<S37>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_n;// Computed Parameter: Constant_Value_n
                                                   //  Referenced by: '<S38>/Constant'

  uint64_T UnitDelay_InitialCondition;
                               // Computed Parameter: UnitDelay_InitialCondition
                                  //  Referenced by: '<S16>/Unit Delay'

  uint64_T Bias_Bias;                  // Computed Parameter: Bias_Bias
                                          //  Referenced by: '<S16>/Bias'

  uint64_T UnitDelay_InitialCondition_o;
                             // Computed Parameter: UnitDelay_InitialCondition_o
                                //  Referenced by: '<S19>/Unit Delay'

  uint64_T Bias_Bias_n;                // Computed Parameter: Bias_Bias_n
                                          //  Referenced by: '<S19>/Bias'

  uint64_T Constant1_Value;            // Expression: uint64(1)
                                          //  Referenced by: '<S25>/Constant1'

  uint32_T Constant_Value_e;           // Computed Parameter: Constant_Value_e
                                          //  Referenced by: '<S21>/Constant'

  uint32_T Constant1_Value_i;          // Computed Parameter: Constant1_Value_i
                                          //  Referenced by: '<S21>/Constant1'

  boolean_T Delay_InitialCondition;    // Expression: false
                                          //  Referenced by: '<S6>/Delay'

  boolean_T health_Value;              // Computed Parameter: health_Value
                                          //  Referenced by: '<S9>/health'

  boolean_T Constant_Value_dj;         // Expression: true
                                          //  Referenced by: '<S25>/Constant'

  boolean_T Constant_Value_ou;         // Expression: true
                                          //  Referenced by: '<S5>/Constant'

  uint8_T Bias_Bias_h;                 // Computed Parameter: Bias_Bias_h
                                          //  Referenced by: '<S6>/Bias'

  uint8_T carid_Value;                 // Expression: uint8(0)
                                          //  Referenced by: '<S21>/carid'

  uint8_T carid_Value_b;               // Computed Parameter: carid_Value_b
                                          //  Referenced by: '<Root>/carid'

};

// Real-time Model Data Structure
struct tag_RTM_p01_car0_ft_T {
  const char_T * volatile errorStatus;
};

extern const ConstB_p01_car0_ft_T p01_car0_ft_ConstB;// constant block i/o

// Class declaration for model p01_car0_ft
class p01_car0_ft final
{
  // public data and function members
 public:
  // Copy Constructor
  p01_car0_ft(p01_car0_ft const&) = delete;

  // Assignment Operator
  p01_car0_ft& operator= (p01_car0_ft const&) & = delete;

  // Move Constructor
  p01_car0_ft(p01_car0_ft &&) = delete;

  // Move Assignment Operator
  p01_car0_ft& operator= (p01_car0_ft &&) = delete;

  // Real-Time Model get method
  RT_MODEL_p01_car0_ft_T * getRTM();

  // Root outports get method
  const ExtY_p01_car0_ft_T &getExternalOutputs() const
  {
    return p01_car0_ft_Y;
  }

  // model initialize function
  void initialize();

  // model step function
  void step();

  // model terminate function
  void terminate();

  // Constructor
  p01_car0_ft();

  // Destructor
  ~p01_car0_ft();

  // private data and function members
 private:
  // External outputs
  ExtY_p01_car0_ft_T p01_car0_ft_Y;

  // Block signals
  B_p01_car0_ft_T p01_car0_ft_B;

  // Block states
  DW_p01_car0_ft_T p01_car0_ft_DW;

  // Tunable parameters
  static P_p01_car0_ft_T p01_car0_ft_P;

  // private member function(s) for subsystem '<S10>/Extract seqctr mutex'
  static void p01_car0_ft_Extractseqctrmutex(uint64_T rtu_seqctr, uint32_T
    rty_y[8]);

  // private member function(s) for subsystem '<Root>'
  void p01_car0_ft_mbc_ppval_a(uint32_T varargin_1, const real32_T varargin_2
    [200], const real32_T varargin_3[1600], real32_T varargin_4, int32_T
    varargin_5, real32_T y[2], real32_T yd[2], real32_T ydd[2], int32_T *pidx);
  real32_T p01_car0_ft_rt_atan2f_snf(real32_T u0, real32_T u1);
  void p01_ca_mbc_spline_get_reference(const real32_T s[2], uint32_T breakslen,
    const real32_T points[600], const real32_T ppcoefs[1600], boolean_T periodic,
    real_T vref, real_T Tt, real32_T w[5], int32_T *widx);
  void p01_c_emxEnsureCapacity_uint8_T(emxArray_uint8_T_p01_car0_ft_T *emxArray,
    int32_T oldNumel);
  void p01_car0_ft_emxInit_real32_T(emxArray_real32_T_p01_car0_ft_T **pEmxArray,
    int32_T numDimensions);
  void p01__emxEnsureCapacity_real32_T(emxArray_real32_T_p01_car0_ft_T *emxArray,
    int32_T oldNumel);
  void p01_car0_ft_mbc_ppval(uint32_T varargin_1, const real32_T varargin_2[200],
    const real32_T varargin_3[1600], const emxArray_real32_T_p01_car0_ft_T
    *varargin_4, emxArray_real32_T_p01_car0_ft_T *y);
  void p01_car0_ft_emxFree_real32_T(emxArray_real32_T_p01_car0_ft_T **pEmxArray);
  void p01_car0_ft_Grid_path(Mbc_Grid_p01_car0_ft_T *self, uint32_T breakslen,
    const real32_T points[600], const real32_T coefs[1600]);
  real32_T p01_car0_ft_norm(const real32_T x[2]);
  void p01_c_Poly5PathPlanner_validate(Mbc_Poly5PathPlanner_p01_car0_T *self,
    real32_T *kappaMax, boolean_T *kappaValid, boolean_T *gridValid);
  real32_T p01_car0_mbc_spline_get_nearest(uint32_T breakslen, const real32_T
    splinepoints[600], const real32_T ppcoefs[1600], boolean_T splineperiodic,
    const real32_T s[2]);
  void p01_car0_ft_spline(const real32_T y[102], real32_T output_breaks[51],
    real32_T output_coefs[400]);
  void p01_car0_ft_mbc_ppval_p(uint32_T varargin_1, const real32_T varargin_2
    [200], const real32_T varargin_3[1600], real32_T varargin_4, real32_T y[2],
    real32_T yd[2], real32_T ydd[2]);
  void p01_car0_ft_linspace(real32_T d2, real32_T y[20]);
  void p01_car0_ft_polyval(const real32_T p[5], const real32_T x[20], real32_T
    y[20]);
  real32_T p01_car0_ft_trapz(const real32_T x[20], const real32_T y[20]);
  void p01_car0_ft_binary_expand_op(real32_T in1_data[], int32_T in1_size[2],
    const real32_T in2_data[], const int32_T in2_size[2], const real32_T in3[6],
    int32_T in4);
  void p01_car0_ft_polyval_m(const real32_T p[6], const real32_T x_data[], const
    int32_T x_size[2], real32_T y_data[], int32_T y_size[2]);
  void p01_Poly5LaneChangePlanner_plan(Mbc_Poly5LaneChangePlanner_p0_T *self,
    uint8_T carid, const SL_Bus_mbmadmsgs_CarOutputsExt poses[2], real32_T
    lookbackLength, real32_T points[153], real32_T coefs[400], boolean_T *valid);
  void p01_car0_ft_emxFree_uint8_T(emxArray_uint8_T_p01_car0_ft_T **pEmxArray);
  void p01_car0_emxFreeStruct_Mbc_Grid(Mbc_Grid_p01_car0_ft_T *pStruct);
  void emxFreeStruct_Mbc_Poly5LaneChan(Mbc_Poly5LaneChangePlanner_p0_T *pStruct);
  void p01_car0_ft_emxInit_uint8_T(emxArray_uint8_T_p01_car0_ft_T **pEmxArray,
    int32_T numDimensions);
  void p01_car0_emxInitStruct_Mbc_Grid(Mbc_Grid_p01_car0_ft_T *pStruct);
  void emxInitStruct_Mbc_Poly5LaneChan(Mbc_Poly5LaneChangePlanner_p0_T *pStruct);
  void p01_car0_ft_SystemCore_setup(ros_slros2_internal_block_Pub_T *obj);
  void p01_car0_ft_SystemCore_setup_h(ros_slros2_internal_block_Sub_T *obj);
  void p01_car0_ft_SystemCore_setup_h4(ros_slros2_internal_block_Sub_T *obj);

  // Real-Time Model
  RT_MODEL_p01_car0_ft_T p01_car0_ft_M;
};

extern volatile boolean_T stopRequested;
extern volatile boolean_T runModel;

//-
//  These blocks were eliminated from the model due to optimizations:
//
//  Block '<S41>/Delay Input1' : Unused code path elimination
//  Block '<S41>/FixPt Relational Operator' : Unused code path elimination
//  Block '<S17>/Data Type Conversion' : Eliminate redundant data type conversion
//  Block '<S17>/Data Type Conversion3' : Eliminate redundant data type conversion
//  Block '<S17>/Data Type Conversion4' : Eliminate redundant data type conversion
//  Block '<S20>/Data Type Conversion' : Eliminate redundant data type conversion
//  Block '<S20>/Data Type Conversion3' : Eliminate redundant data type conversion
//  Block '<S20>/Data Type Conversion4' : Eliminate redundant data type conversion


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
//  '<Root>' : 'p01_car0_ft'
//  '<S1>'   : 'p01_car0_ft/Planner'
//  '<S2>'   : 'p01_car0_ft/caroutputslist msg'
//  '<S3>'   : 'p01_car0_ft/route msg'
//  '<S4>'   : 'p01_car0_ft/Planner/codegen'
//  '<S5>'   : 'p01_car0_ft/Planner/codegen/Polyplanner without Delay (codegen)'
//  '<S6>'   : 'p01_car0_ft/Planner/codegen/Polyplanner without Delay (codegen)/triggered poly planner with message creation'
//  '<S7>'   : 'p01_car0_ft/Planner/codegen/Polyplanner without Delay (codegen)/triggered poly planner with message creation/Local Planner'
//  '<S8>'   : 'p01_car0_ft/Planner/codegen/Polyplanner without Delay (codegen)/triggered poly planner with message creation/Maneuver FSM'
//  '<S9>'   : 'p01_car0_ft/Planner/codegen/Polyplanner without Delay (codegen)/triggered poly planner with message creation/Subsystem'
//  '<S10>'  : 'p01_car0_ft/Planner/codegen/Polyplanner without Delay (codegen)/triggered poly planner with message creation/cp16'
//  '<S11>'  : 'p01_car0_ft/Planner/codegen/Polyplanner without Delay (codegen)/triggered poly planner with message creation/cp17'
//  '<S12>'  : 'p01_car0_ft/Planner/codegen/Polyplanner without Delay (codegen)/triggered poly planner with message creation/maneuver msg'
//  '<S13>'  : 'p01_car0_ft/Planner/codegen/Polyplanner without Delay (codegen)/triggered poly planner with message creation/right lane detection'
//  '<S14>'  : 'p01_car0_ft/Planner/codegen/Polyplanner without Delay (codegen)/triggered poly planner with message creation/Local Planner/Local Planner'
//  '<S15>'  : 'p01_car0_ft/Planner/codegen/Polyplanner without Delay (codegen)/triggered poly planner with message creation/cp16/Extract seqctr mutex'
//  '<S16>'  : 'p01_car0_ft/Planner/codegen/Polyplanner without Delay (codegen)/triggered poly planner with message creation/cp16/counter'
//  '<S17>'  : 'p01_car0_ft/Planner/codegen/Polyplanner without Delay (codegen)/triggered poly planner with message creation/cp16/mbrt_checkpoint'
//  '<S18>'  : 'p01_car0_ft/Planner/codegen/Polyplanner without Delay (codegen)/triggered poly planner with message creation/cp17/Extract seqctr mutex'
//  '<S19>'  : 'p01_car0_ft/Planner/codegen/Polyplanner without Delay (codegen)/triggered poly planner with message creation/cp17/counter'
//  '<S20>'  : 'p01_car0_ft/Planner/codegen/Polyplanner without Delay (codegen)/triggered poly planner with message creation/cp17/mbrt_checkpoint'
//  '<S21>'  : 'p01_car0_ft/Planner/codegen/Polyplanner without Delay (codegen)/triggered poly planner with message creation/maneuver msg/ROS2 Publish'
//  '<S22>'  : 'p01_car0_ft/Planner/codegen/Polyplanner without Delay (codegen)/triggered poly planner with message creation/maneuver msg/ROS2 Publish/Blank Message'
//  '<S23>'  : 'p01_car0_ft/Planner/codegen/Polyplanner without Delay (codegen)/triggered poly planner with message creation/maneuver msg/ROS2 Publish/MATLAB Function1'
//  '<S24>'  : 'p01_car0_ft/Planner/codegen/Polyplanner without Delay (codegen)/triggered poly planner with message creation/maneuver msg/ROS2 Publish/Publish'
//  '<S25>'  : 'p01_car0_ft/Planner/codegen/Polyplanner without Delay (codegen)/triggered poly planner with message creation/maneuver msg/ROS2 Publish/generate cpseq'
//  '<S26>'  : 'p01_car0_ft/Planner/codegen/Polyplanner without Delay (codegen)/triggered poly planner with message creation/maneuver msg/ROS2 Publish/generate cpseq/Blank Message2'
//  '<S27>'  : 'p01_car0_ft/Planner/codegen/Polyplanner without Delay (codegen)/triggered poly planner with message creation/maneuver msg/ROS2 Publish/generate cpseq/cp1'
//  '<S28>'  : 'p01_car0_ft/Planner/codegen/Polyplanner without Delay (codegen)/triggered poly planner with message creation/maneuver msg/ROS2 Publish/generate cpseq/cp2'
//  '<S29>'  : 'p01_car0_ft/Planner/codegen/Polyplanner without Delay (codegen)/triggered poly planner with message creation/maneuver msg/ROS2 Publish/generate cpseq/cp3'
//  '<S30>'  : 'p01_car0_ft/Planner/codegen/Polyplanner without Delay (codegen)/triggered poly planner with message creation/maneuver msg/ROS2 Publish/generate cpseq/cp4'
//  '<S31>'  : 'p01_car0_ft/Planner/codegen/Polyplanner without Delay (codegen)/triggered poly planner with message creation/maneuver msg/ROS2 Publish/generate cpseq/cp5'
//  '<S32>'  : 'p01_car0_ft/Planner/codegen/Polyplanner without Delay (codegen)/triggered poly planner with message creation/maneuver msg/ROS2 Publish/generate cpseq/cp6'
//  '<S33>'  : 'p01_car0_ft/Planner/codegen/Polyplanner without Delay (codegen)/triggered poly planner with message creation/maneuver msg/ROS2 Publish/generate cpseq/cp1/Blank Message'
//  '<S34>'  : 'p01_car0_ft/Planner/codegen/Polyplanner without Delay (codegen)/triggered poly planner with message creation/maneuver msg/ROS2 Publish/generate cpseq/cp2/Blank Message'
//  '<S35>'  : 'p01_car0_ft/Planner/codegen/Polyplanner without Delay (codegen)/triggered poly planner with message creation/maneuver msg/ROS2 Publish/generate cpseq/cp3/Blank Message'
//  '<S36>'  : 'p01_car0_ft/Planner/codegen/Polyplanner without Delay (codegen)/triggered poly planner with message creation/maneuver msg/ROS2 Publish/generate cpseq/cp4/Blank Message'
//  '<S37>'  : 'p01_car0_ft/Planner/codegen/Polyplanner without Delay (codegen)/triggered poly planner with message creation/maneuver msg/ROS2 Publish/generate cpseq/cp5/Blank Message'
//  '<S38>'  : 'p01_car0_ft/Planner/codegen/Polyplanner without Delay (codegen)/triggered poly planner with message creation/maneuver msg/ROS2 Publish/generate cpseq/cp6/Blank Message'
//  '<S39>'  : 'p01_car0_ft/Planner/codegen/Polyplanner without Delay (codegen)/triggered poly planner with message creation/right lane detection/getLeadID'
//  '<S40>'  : 'p01_car0_ft/Planner/codegen/Polyplanner without Delay (codegen)/triggered poly planner with message creation/right lane detection/standstill detection and lane localization'
//  '<S41>'  : 'p01_car0_ft/caroutputslist msg/Detect Change'
//  '<S42>'  : 'p01_car0_ft/caroutputslist msg/Subscribe'
//  '<S43>'  : 'p01_car0_ft/caroutputslist msg/Subscribe/Enabled Subsystem'
//  '<S44>'  : 'p01_car0_ft/route msg/Subscribe'
//  '<S45>'  : 'p01_car0_ft/route msg/Subscribe/Enabled Subsystem'

#endif                                 // RTW_HEADER_p01_car0_ft_h_

//
// File trailer for generated code.
//
// [EOF]
//
