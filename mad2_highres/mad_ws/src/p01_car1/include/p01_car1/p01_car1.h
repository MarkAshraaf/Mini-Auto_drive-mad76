//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: p01_car1.h
//
// Code generated for Simulink model 'p01_car1'.
//
// Model version                  : 5.26
// Simulink Coder version         : 23.2 (R2023b) 01-Aug-2023
// C/C++ source code generated on : Sun Feb 11 10:59:54 2024
//
// Target selection: ert.tlc
// Embedded hardware selection: Intel->x86-64 (Linux 64)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#ifndef RTW_HEADER_p01_car1_h_
#define RTW_HEADER_p01_car1_h_
#include <time.h>
#include <cstdlib>
#include "rtwtypes.h"
#include "mbsafe-tp.hpp"
#include "slros2_initialize.h"
#include "p01_car1_types.h"
#include "coder_array.h"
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
struct B_p01_car1_T {
  coder::array<int32_T,2> validateOrder;
  coder::array<boolean_T,2> c_x;
  coder::array<int32_T,2> validateOrder_c;
  coder::array<real_T,2> t1;
  coder::array<real_T,2> y;
  coder::array<real32_T,2> expl_temp;
  coder::array<real32_T,2> expl_temp_m;
  coder::array<real32_T,2> expl_temp_c;
  coder::array<real32_T,2> t;
  coder::array<real32_T,2> fPpsi;
  coder::array<real32_T,2> b_t_data;
  coder::array<real32_T,2> b_t_data_k;
  coder::array<real32_T,2> b_t_data_c;
  coder::array<real32_T,2> t_b;
  coder::array<real32_T,2> fPpsi_p;
  coder::array<real32_T,2> b_t_data_f;
  coder::array<real32_T,2> b_t_data_g;
  coder::array<real32_T,2> t2;
  coder::array<real32_T,2> b_y1;
  coder::array<real32_T,2> psi2;
  coder::array<real32_T,2> y2;
  coder::array<real32_T,2> yd2;
  coder::array<real32_T,2> varargin_4;
  coder::array<real32_T,2> t1_g;
  coder::array<real32_T,2> x;
  coder::array<real32_T,2> s;
  SL_Bus_mbmadmsgs_DriveManeuver BusAssignment;// '<S25>/Bus Assignment'
  DRIVEMANEUVER maneuver_h;            // '<S6>/Local Planner'
  struct_3lwZaqDWQIBLorqfPPREtC track_lanes_idx_1;
  struct_3lwZaqDWQIBLorqfPPREtC track_lanes_idx_0;
  struct_3lwZaqDWQIBLorqfPPREtC track_lanes_idx_0_m;
  struct_3lwZaqDWQIBLorqfPPREtC track_lanes_idx_1_n;
  real32_T mancoefs[1600];
  SL_Bus_mbmadmsgs_DriveRoute In1;     // '<S22>/In1'
  SL_Bus_mbmadmsgs_DriveRoute b_varargout_2;
  real32_T coefs[960];
  real32_T pp_coefs[960];
  real32_T varargin_3[960];
  real32_T pp_coefs_p[960];
  SL_Bus_mbmadmsgs_CarOutputsExtList In1_g;// '<S15>/In1'
  SL_Bus_mbmadmsgs_CarOutputsExtList b_varargout_2_l;
  SL_Bus_mbsafemsgs_CheckpointSequence BusAssignment_o;// '<S14>/Bus Assignment' 
  SL_Bus_mbsafemsgs_Checkpoint Assignment[23];// '<S16>/Assignment'
  real32_T fv[800];
  real32_T manpoints[600];
  real32_T points[363];
  real32_T pps[242];
  real32_T r[242];
  real32_T rd[242];
  real32_T rdd[242];
  real32_T result_data[242];
  real32_T pps_j[242];
  real32_T s_d[242];
  real32_T dvdf[240];
  real32_T track_lanes[200];
  real32_T track_lanes_g[200];
  real32_T d[200];
  real32_T points_l[200];
  real32_T d_d[200];
  int32_T tmp_data[121];
  int32_T tmp_data_o[121];
  int32_T tmp_data_b[121];
  int32_T tmp_data_n[121];
  int32_T tmp_data_bs[121];
  int32_T tmp_data_e[121];
  int32_T tmp_data_bj[121];
  int32_T tmp_data_j[121];
  real32_T b_t_data_d[121];
  real32_T varargin_1_data[121];
  real32_T varargin_2_data[121];
  real32_T expl_temp_l[121];
  real32_T xpose[121];
  real32_T psi[121];
  real32_T v[121];
  real32_T adivv[121];
  real32_T b_t_data_l[121];
  real32_T varargin_1_data_h[121];
  real32_T varargin_2_data_b[121];
  real32_T expl_temp_d[121];
  real32_T xpose_f[121];
  real32_T md[121];
  real32_T d_a[121];
  real32_T in2_data[121];
  real32_T in2_data_j[121];
  real32_T dx[120];
  SL_Bus_mbsafemsgs_Checkpoint Selector;// '<S30>/Selector'
  int8_T e_data[121];
  int8_T e_data_j[121];
  Mbc_Poly5TrajPlanner_p01_car1_T traj;
  Mbc_Poly5TrajPlanner_p01_car1_T traj_o;
  real32_T v_n[20];
  real32_T h_y[20];
  real32_T b_x[20];
  real32_T c_x_i[20];
  real32_T t_tmp[20];
  SL_Bus_mbmadmsgs_CarOutputsExt outputsext[2];
  SL_Bus_mbmadmsgs_CarOutputsExt expl_temp_o;
  SL_Bus_mbmadmsgs_CarOutputsExt expl_temp_n;
  real32_T c[8];
  real32_T c_m[8];
  real32_T c_c[8];
  real32_T c_md[8];
  real32_T c_m3[8];
  real32_T c_j[8];
  real32_T c_h[8];
  real32_T c_c0[8];
  real32_T c_ct[8];
  real32_T self[5];
  real32_T w[5];
  real_T d_p;
  real_T d1;
  real_T ndbl;
  real_T apnd;
  real_T cdiff;
  real_T ndbl_p;
  real_T apnd_a;
  real_T cdiff_e;
  real_T b_b_idx_0;
  real_T b_b_idx_1;
  real_T ndbl_a;
  real_T apnd_as;
  real_T cdiff_i;
  real_T ndbl_l;
  real_T apnd_o;
  real_T cdiff_o;
  real32_T fv1[2];
  real32_T s0[2];
  real32_T sd0[2];
  real32_T sdd0[2];
  real32_T se[2];
  real32_T sde[2];
  real32_T sdde[2];
  real32_T ds1[2];
  real32_T ds2[2];
  real32_T ds1norm_data[2];
  real32_T s0_i[2];
  real32_T sd0_f[2];
  real32_T sdd0_i[2];
  real32_T se_f[2];
  real32_T sde_g[2];
  real32_T sdde_c[2];
  real32_T d12[2];
  real32_T sdv[2];
  real32_T sddv[2];
  real32_T se_o[2];
  real32_T ds1_l[2];
  real32_T ds2_m[2];
  uint64_T seqctr;                     // '<S16>/Data Type Conversion'
  uint64_T seqctr_h;                   // '<S30>/Data Type Conversion'
  uint32_T DataTypeConversion2[8];     // '<S16>/Data Type Conversion2'
  uint32_T DataTypeConversion2_g[8];   // '<S30>/Data Type Conversion2'
  int32_T mbrt_gettime_ext[2];         // '<S16>/mbrt_gettime_ext'
  int32_T mbrt_gettime_ext_n[2];       // '<S30>/mbrt_gettime_ext'
  int32_T b_t_size[2];
  int32_T varargin_1_size[2];
  int32_T varargin_2_size[2];
  int32_T b_q_data[2];
  int32_T ds1norm_size[2];
  int32_T b_t_size_m[2];
  int32_T varargin_1_size_c[2];
  int32_T varargin_2_size_f[2];
  uint8_T uint32Array[8];              // '<S32>/MATLAB Function'
  real32_T a;
  real32_T b_a;
  real32_T c_a;
  real32_T d_a_p;
  real32_T te;
  real32_T xe;
  real32_T dxm;
  real32_T x0;
  real32_T xreal0;
  real32_T dxtraje;
  real32_T m;
  real32_T t_e;
  real32_T foreignPose_psi_data;
  real32_T lap;
  real32_T x_o;
  real32_T dx_h;
  real32_T b_a_l;
  real32_T c_a_h;
  real32_T ds2len;
  real32_T b_y;
  real32_T d_x_data;
  real32_T ds2_me;
  real32_T scale;
  real32_T absxk;
  real32_T t_m;
  real32_T te_h;
  real32_T xe_c;
  real32_T x0_k;
  real32_T h;
  real32_T dxArr_idx_0;
  real32_T r_p;
  real32_T divdifij;
  real32_T dzzdx;
  real32_T s_tmp;
  real32_T startX;
  real32_T x_p;
  real32_T dx_p;
  real32_T y2_a;
  real32_T dmin;
  real32_T x12;
  real32_T xinit;
  real32_T ddd;
  real32_T b_dx;
  real32_T sddv_j;
  real32_T d12_idx_0;
  real32_T d12_idx_1;
  real32_T sdv_idx_0;
  real32_T d_e;
  real32_T kd;
  real32_T b1;
  real32_T lap_o;
  real32_T x_b;
  real32_T dx_a;
  real32_T y_g;
  real32_T f;
  real32_T wxlookahead;
  real32_T dmin_e;
  real32_T x12_f;
  real32_T xinit_h;
  real32_T ddd_e;
  real32_T deltax;
  real32_T ddd_tmp;
  real32_T dx_c;
  real32_T y_a;
  real32_T y_d;
  real32_T dmin_a;
  real32_T x12_p;
  real32_T dx_m;
  real32_T ddd_o;
  real32_T b_a_n;
  real32_T b_dx_l;
  real32_T d12_p;
  real32_T d12_idx_0_p;
  real32_T d12_idx_1_f;
  real32_T in3;
  real32_T in3_i;
  real32_T b_z;
  real32_T self_o;
  real32_T f1;
  real32_T f2;
  real32_T f3;
  real32_T b_y_tmp;
  real32_T b_tmp_tmp_tmp;
  real32_T b_y_tmp_tmp;
  real32_T c_y_tmp_tmp;
  real32_T d_y_tmp_tmp;
  real32_T g_y;
  real32_T delta1;
  real32_T a_k;
  real32_T y_i;
  real32_T ds1_idx_0;
  real32_T ds1_idx_1;
  real32_T a_tmp_idx_2;
  real32_T a_tmp_idx_0;
  real32_T a_tmp_idx_1;
  real32_T f4;
  real32_T f5;
  real32_T lap_oc;
  real32_T x_m;
  real32_T dx_cu;
  real32_T y_f;
  real32_T f6;
  real32_T b_a_h;
  real32_T ds1len;
  real32_T ds2len_m;
  real32_T ds1_a;
  real32_T poses;
  real32_T ds1_tmp;
  real32_T ds2_tmp;
  real32_T ds2_tmp_k;
  real32_T dx_pc;
  real32_T y_b;
  real32_T x_tmp;
  real32_T b1_c;
  real32_T f7;
  real32_T f8;
  real32_T b1_n;
  real32_T scale_i;
  real32_T absxk_m;
  real32_T t_j;
  int32_T selfidx;
  int32_T i;
  int32_T i_e;
  int32_T b_n;
  int32_T yk;
  int32_T fPpsi_m;
  int32_T q0;
  int32_T scalarLB;
  int32_T vectorUB;
  int32_T tmp_size_idx_1;
  int32_T ii_data;
  int32_T pidx;
  int32_T bidx1;
  int32_T bidx2;
  int32_T d_m;
  int32_T vectorUB_j;
  int32_T c_tmp;
  int32_T c_tmp_f;
  int32_T ii_size_idx_1;
  int32_T b_n_a;
  int32_T yk_g;
  int32_T fPpsi_n;
  int32_T q0_d;
  int32_T scalarLB_n;
  int32_T vectorUB_c;
  int32_T tmp_size_idx_1_f;
  int32_T dpg;
  int32_T pg;
  int32_T pgp1;
  int32_T pidx_p;
  int32_T bidx1_p;
  int32_T bidx2_n;
  int32_T nm1d2;
  int32_T n;
  int32_T k;
  int32_T yd2_k;
  int32_T qY;
  int32_T c_tmp_n;
  int32_T c_tmp_o;
  int32_T n_g;
  int32_T inext;
  int32_T imin1;
  int32_T e;
  int32_T c_tmp_c;
  int32_T c_tmp_cj;
  int32_T nm1d2_m;
  int32_T c_n;
  int32_T b_k;
  int32_T i1;
  int32_T pidx_j;
  int32_T bidx1_k;
  int32_T bidx2_m;
  int32_T qY_p;
  int32_T d_dz;
  int32_T c_tmp_g;
  int32_T c_tmp_c3;
  int32_T n_c;
  int32_T lap_i;
  int32_T i_d;
  int32_T c_tmp_g4;
  int32_T b;
  int32_T c_tmp_l;
  int32_T c_tmp_f1;
  int32_T y_tmp;
  int32_T imin2;
  int32_T imin1_d;
  int32_T b_j;
  int32_T c_tmp_i;
  int32_T c_tmp_h;
  int32_T d12_idx_0_tmp;
  int32_T i2;
  int32_T stride_0_1;
  int32_T stride_1_1;
  int32_T loop_ub;
  int32_T in2_size_idx_1;
  int32_T i3;
  int32_T stride_0_1_n;
  int32_T stride_1_1_o;
  int32_T loop_ub_c;
  int32_T in2_size_idx_1_b;
  int32_T k_e;
  int32_T b_k_d;
  int32_T ix;
  int32_T iac;
  int32_T c_k;
  int32_T d_i;
  int32_T q1;
  int32_T f_g;
  int32_T q2;
  int32_T i4;
  int32_T i5;
  int32_T pidx_n;
  int32_T bidx1_l;
  int32_T bidx2_c;
  int32_T b_nc;
  int32_T c_tmp_p;
  int32_T c_tmp_d;
  int32_T b_v1;
  int32_T e_o;
  int32_T loop_ub_j;
  int32_T self_c;
  int32_T self_h;
  int32_T q;
  int32_T q_d;
  int32_T lap_c;
  int32_T pidx_pw;
  int32_T bidx2_p;
  int32_T c_tmp_a;
  int32_T c_tmp_ow;
  int32_T nm1d2_j;
  int32_T n_p;
  int32_T k_o;
  int32_T nm1d2_l;
  int32_T n_k;
  int32_T k_j;
  int32_T i6;
  int32_T i7;
  uint32_T foreignIdx_data;
  uint32_T varargin_1;
  uint32_T u;
  uint32_T u1;
  uint32_T u2;
  uint32_T u3;
  uint32_T c_f;
  uint32_T u4;
  uint32_T u5;
  uint8_T leadid;                      // '<S8>/getLeadID'
  boolean_T breakup;       // '<S8>/velocity observation and lane localization'
  boolean_T out;
  boolean_T onLeftLane;                // '<S8>/getLeadID'
  boolean_T switchOK;
  boolean_T kappaValid;
  boolean_T gridValid;
  boolean_T b_c;
  boolean_T j;
  boolean_T kappaValid_f;
  boolean_T gridValid_n;
  boolean_T empty;
  boolean_T outofbounds;
};

// Block states (default storage) for system '<Root>'
struct DW_p01_car1_T {
  Mbc_Poly5LaneChangePlanner_p0_T planner;// '<S6>/Local Planner'
  ros_slros2_internal_block_Sub_T obj; // '<S21>/SourceBlock'
  ros_slros2_internal_block_Sub_T obj_f;// '<S13>/SourceBlock'
  ros_slros2_internal_block_Pub_T obj_g;// '<S29>/SinkBlock'
  real_T maneuvertime;                 // '<S6>/Local Planner'
  uint32_T durationCounter_1;
                           // '<S8>/velocity observation and lane localization'
  uint32_T durationCounter_1_n;
                           // '<S8>/velocity observation and lane localization'
  uint32_T durationCounter_1_o;
                           // '<S8>/velocity observation and lane localization'
  uint32_T durationCounter_2;
                           // '<S8>/velocity observation and lane localization'
  uint32_T durationCounter_3;
                           // '<S8>/velocity observation and lane localization'
  boolean_T UnitDelay_DSTATE;          // '<S12>/Unit Delay'
  boolean_T Delay_DSTATE;              // '<S5>/Delay'
  uint8_T tmpid;           // '<S8>/velocity observation and lane localization'
  uint8_T is_active_c17_mad_lib;
                           // '<S8>/velocity observation and lane localization'
  uint8_T is_c17_mad_lib;  // '<S8>/velocity observation and lane localization'
  uint8_T is_c3_mad_lib;               // '<S5>/Maneuver FSM'
  boolean_T planner_not_empty;         // '<S6>/Local Planner'
};

// Invariant block signals (default storage)
struct ConstB_p01_car1_T {
  uint32_T Width;                      // '<S14>/Width'
  uint32_T Width_c;                    // '<S26>/Width'
};

// External inputs (root inport signals with default storage)
struct ExtU_p01_car1_T {
  boolean_T defaultin;                 // '<Root>/defaultin'
  DRIVEROUTE route;                    // '<Root>/route'
  CAROUTPUTSEXT caroutputsextlist[2];  // '<Root>/caroutputsextlist'
};

// External outputs (root outports fed by signals with default storage)
struct ExtY_p01_car1_T {
  boolean_T default_c1;                // '<Root>/default'
  DRIVEMANEUVER maneuvermsg_h;         // '<Root>/maneuvermsg'
};

// Parameters (default storage)
struct P_p01_car1_T_ {
  struct_vJ8Fspq3JDdIkUCHppgJcD P_track;// Variable: P_track
                                           //  Referenced by:
                                           //    '<S6>/Local Planner'
                                           //    '<S8>/getLeadID'

  CHECKPOINTSEQUENCEMSG P_cpseq;       // Variable: P_cpseq
                                          //  Referenced by: '<S6>/Local Planner'

  real_T P_dt;                         // Variable: P_dt
                                          //  Referenced by: '<S6>/Local Planner'

  real_T P_lead_eymax_car;             // Variable: P_lead_eymax_car
                                          //  Referenced by: '<S8>/getLeadID'

  real_T P_lead_overtake_dist;         // Variable: P_lead_overtake_dist
                                          //  Referenced by: '<S8>/getLeadID'

  real_T P_lead_overtake_xmin;         // Variable: P_lead_overtake_xmin
                                          //  Referenced by: '<S8>/getLeadID'

  real_T P_p_c_1;                      // Variable: P_p_c_1
                                          //  Referenced by: '<S6>/Local Planner'

  real_T P_p_c_2;                      // Variable: P_p_c_2
                                          //  Referenced by: '<S6>/Local Planner'

  real_T P_p_l;                        // Variable: P_p_l
                                          //  Referenced by: '<S6>/Local Planner'

  real_T P_p_rear_1;                   // Variable: P_p_rear_1
                                          //  Referenced by: '<S6>/Local Planner'

  real_T P_w_coefs[1600];              // Variable: P_w_coefs
                                          //  Referenced by: '<S6>/Local Planner'

  real_T P_w_points[600];              // Variable: P_w_points
                                          //  Referenced by: '<S6>/Local Planner'

  uint32_T P_w_breakslen;              // Variable: P_w_breakslen
                                          //  Referenced by: '<S6>/Local Planner'

  uint32_T P_w_segments[200];          // Variable: P_w_segments
                                          //  Referenced by: '<S6>/Local Planner'

  uint8_T ManeuverTypeBreakupLaneChange;
                                      // Variable: ManeuverTypeBreakupLaneChange
                                         //  Referenced by:
                                         //    '<S5>/Maneuver FSM'
                                         //    '<S6>/Local Planner'

  uint8_T ManeuverTypeLaneChange;      // Variable: ManeuverTypeLaneChange
                                          //  Referenced by:
                                          //    '<S5>/Maneuver FSM'
                                          //    '<S6>/Local Planner'

  uint8_T ManeuverTypePark;            // Variable: ManeuverTypePark
                                          //  Referenced by: '<S5>/Maneuver FSM'

  uint8_T ManeuverTypePathFollow;      // Variable: ManeuverTypePathFollow
                                          //  Referenced by: '<S5>/Maneuver FSM'

  SL_Bus_mbmadmsgs_DriveManeuver Constant_Value;// Computed Parameter: Constant_Value
                                                   //  Referenced by: '<S27>/Constant'

  DRIVEMANEUVER maneuver_Y0;           // Computed Parameter: maneuver_Y0
                                          //  Referenced by: '<S5>/maneuver'

  DRIVEMANEUVER maneuvermsg_Y0;        // Computed Parameter: maneuvermsg_Y0
                                          //  Referenced by: '<S4>/maneuvermsg'

  SL_Bus_mbmadmsgs_DriveRoute Out1_Y0; // Computed Parameter: Out1_Y0
                                          //  Referenced by: '<S22>/Out1'

  SL_Bus_mbmadmsgs_DriveRoute Constant_Value_n;// Computed Parameter: Constant_Value_n
                                                  //  Referenced by: '<S21>/Constant'

  SL_Bus_mbmadmsgs_CarOutputsExtList Out1_Y0_k;// Computed Parameter: Out1_Y0_k
                                                  //  Referenced by: '<S15>/Out1'

  SL_Bus_mbmadmsgs_CarOutputsExtList Constant_Value_a;// Computed Parameter: Constant_Value_a
                                                         //  Referenced by: '<S13>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_o;// Computed Parameter: Constant_Value_o
                                                   //  Referenced by: '<S31>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_f;// Computed Parameter: Constant_Value_f
                                                   //  Referenced by: '<S17>/Constant'

  uint64_T Constant_Value_ov;          // Expression: P_cur_cpid
                                          //  Referenced by: '<S30>/Constant'

  uint64_T Constant1_Value;            // Expression: P_cur_cpid
                                          //  Referenced by: '<S30>/Constant1'

  uint64_T Constant1_Value_d;          // Expression: P_cur_cpid
                                          //  Referenced by: '<S26>/Constant1'

  uint64_T Constant_Value_k;           // Expression: P_cur_cpid
                                          //  Referenced by: '<S16>/Constant'

  uint64_T Constant1_Value_c;          // Expression: P_cur_cpid
                                          //  Referenced by: '<S16>/Constant1'

  uint64_T Constant1_Value_p;          // Expression: P_cur_cpid
                                          //  Referenced by: '<S14>/Constant1'

  uint32_T default_Value;              // Computed Parameter: default_Value
                                          //  Referenced by: '<S32>/default'

  uint32_T Constant_Value_g;           // Computed Parameter: Constant_Value_g
                                          //  Referenced by: '<S25>/Constant'

  uint32_T Constant1_Value_a;          // Computed Parameter: Constant1_Value_a
                                          //  Referenced by: '<S25>/Constant1'

  uint32_T default_Value_h;            // Computed Parameter: default_Value_h
                                          //  Referenced by: '<S18>/default'

  boolean_T Delay_InitialCondition;    // Expression: false
                                          //  Referenced by: '<S5>/Delay'

  boolean_T Constant_Value_d;          // Expression: true
                                          //  Referenced by: '<S26>/Constant'

  boolean_T Constant_Value_p;          // Expression: true
                                          //  Referenced by: '<S14>/Constant'

  boolean_T UnitDelay_InitialCondition;// Expression: false
                                          //  Referenced by: '<S12>/Unit Delay'

  uint8_T Bias_Bias;                   // Computed Parameter: Bias_Bias
                                          //  Referenced by: '<S5>/Bias'

  uint8_T Constant_Value_m;            // Expression: uint8(0)
                                          //  Referenced by: '<S24>/Constant'

  uint8_T carid_Value;                 // Computed Parameter: carid_Value
                                          //  Referenced by: '<Root>/carid'

  uint8_T channel_Value;               // Expression: uint8(0)
                                          //  Referenced by: '<S12>/channel'

};

// Real-time Model Data Structure
struct tag_RTM_p01_car1_T {
  const char_T * volatile errorStatus;
};

extern const ConstB_p01_car1_T p01_car1_ConstB;// constant block i/o

// Class declaration for model p01_car1
class p01_car1 final
{
  // public data and function members
 public:
  // Copy Constructor
  p01_car1(p01_car1 const&) = delete;

  // Assignment Operator
  p01_car1& operator= (p01_car1 const&) & = delete;

  // Move Constructor
  p01_car1(p01_car1 &&) = delete;

  // Move Assignment Operator
  p01_car1& operator= (p01_car1 &&) = delete;

  // Real-Time Model get method
  RT_MODEL_p01_car1_T * getRTM();

  // Root inports set method
  void setExternalInputs(const ExtU_p01_car1_T *pExtU_p01_car1_T)
  {
    p01_car1_U = *pExtU_p01_car1_T;
  }

  // Root outports get method
  const ExtY_p01_car1_T &getExternalOutputs() const
  {
    return p01_car1_Y;
  }

  // model initialize function
  void initialize();

  // model step function
  void step();

  // model terminate function
  void terminate();

  // Constructor
  p01_car1();

  // Destructor
  ~p01_car1();

  // private data and function members
 private:
  // External inputs
  ExtU_p01_car1_T p01_car1_U;

  // External outputs
  ExtY_p01_car1_T p01_car1_Y;

  // Block signals
  B_p01_car1_T p01_car1_B;

  // Block states
  DW_p01_car1_T p01_car1_DW;

  // Tunable parameters
  static P_p01_car1_T p01_car1_P;

  // private member function(s) for subsystem '<S18>/MATLAB Function'
  static void p01_car1_MATLABFunction(uint8_T rtu_elem1, uint8_T rtu_elem2,
    uint32_T rtu_elem3, uint8_T rty_uint32Array[8]);

  // private member function(s) for subsystem '<Root>'
  void p01_car1_mbc_ppval_h(uint32_T varargin_1, const real32_T varargin_2[200],
    const real32_T varargin_3[1600], real32_T varargin_4, int32_T varargin_5,
    real32_T y[2], real32_T yd[2], real32_T ydd[2], int32_T *pidx);
  real32_T p01_car1_rt_atan2f_snf(real32_T u0, real32_T u1);
  real32_T p01_car1_rt_powf_snf(real32_T u0, real32_T u1);
  void p01_ca_mbc_spline_get_reference(const real32_T s[2], uint32_T breakslen,
    const real32_T points[600], const real32_T ppcoefs[1600], boolean_T periodic,
    real_T vref, real_T Tt, real32_T w[5], int32_T *widx);
  void p01_car1_mbc_ppval(uint32_T varargin_1, const real32_T varargin_2[200],
    const real32_T varargin_3[1600], const coder::array<real32_T, 2U>
    &varargin_4, coder::array<real32_T, 2U> &y);
  void p01_car1_Grid_path(Mbc_Grid_p01_car1_T *self, uint32_T breakslen, const
    real32_T points[600], const real32_T coefs[1600]);
  real32_T p01_car1_norm(const real32_T x[2]);
  void p01_car1_Grid_updateDynamic(Mbc_Grid_p01_car1_T *self, uint8_T carid,
    const SL_Bus_mbmadmsgs_CarOutputsExt poses[2]);
  void p01_car1_ObsGrid_update(Mbc_ObsGrid_p01_car1_T *self, const real32_T
    pose_s[2], real32_T pose_psi);
  void p01_car1_eml_float_colon(real32_T b, coder::array<real32_T, 2U> &y);
  real32_T p01_car1_mbc_spline_get_nearest(uint32_T breakslen, const real32_T
    splinepoints[600], const real32_T ppcoefs[1600], boolean_T splineperiodic,
    const real32_T s[2]);
  void p01_car1_eml_float_colon_h(real_T a, real32_T b, coder::array<real32_T,
    2U> &y);
  void Poly5LaneChangePlanner_predictF(const Mbc_Poly5LaneChangePlanner_p0_T
    *self, const real32_T startPose_s[2], real32_T startPose_psi, real32_T
    startPose_v, real32_T te, real_T startTime, coder::array<real32_T, 2U>
    &poses_t, coder::array<real32_T, 2U> &poses_s, coder::array<real32_T, 2U>
    &poses_psi);
  real32_T p01_car1_norm_a(const real32_T x_data[], const int32_T x_size[2]);
  void p01_c_Poly5PathPlanner_validate(Mbc_Poly5PathPlanner_p01_car1_T *self,
    real32_T selfV, const coder::array<real32_T, 2U> &foreignPoses_t, const
    coder::array<real32_T, 2U> &foreignPoses_s, const coder::array<real32_T, 2U>
    &foreignPoses_psi, real32_T *kappaMax, boolean_T *kappaValid, boolean_T
    *gridValid);
  real32_T p01_ca_mbc_spline_get_nearest_m(const real32_T splinepoints[363],
    const real32_T ppcoefs[960], const real32_T s[2]);
  void p01_car1_mbc_ppval_f(uint32_T varargin_1, const real32_T varargin_2[200],
    const real32_T varargin_3[1600], const real32_T varargin_4[121], real32_T y
    [242]);
  void p01_car1_spline(const real32_T y[242], real32_T output_breaks[121],
                       real32_T output_coefs[960]);
  void p01_car1_mbc_ppval_fz(uint32_T varargin_1, const real32_T varargin_2[200],
    const real32_T varargin_3[1600], real32_T varargin_4, real32_T y[2],
    real32_T yd[2], real32_T ydd[2]);
  void p01_car1_linspace(real32_T d2, real32_T y[20]);
  real32_T p01_car1_Poly5TrajPlanner_plan(Mbc_Poly5TrajPlanner_p01_car1_T *self,
    const real32_T s0[2], const real32_T sd0[2], const real32_T sdd0[2], const
    real32_T se[2], const real32_T sde[2], const real32_T sdde[2]);
  void p01_car1_binary_expand_op(real32_T in1_data[], int32_T in1_size[2], const
    real32_T in2_data[], const int32_T in2_size[2], const
    Mbc_Poly5TrajPlanner_p01_car1_T *in3, int32_T in4);
  void p01_car1_binary_expand_op_1(real32_T in1_data[], int32_T in1_size[2],
    const real32_T in2_data[], const int32_T in2_size[2], const
    Mbc_Poly5TrajPlanner_p01_car1_T *in3, int32_T in4);
  void p_Poly5LaneChangePlanner_plan_p(Mbc_Poly5LaneChangePlanner_p0_T *self,
    uint8_T carid, const SL_Bus_mbmadmsgs_CarOutputsExt poses[2], real32_T
    lookbackLength, real_T maneuvertime, real32_T points[363], real32_T coefs
    [960], boolean_T *valid, coder::array<real32_T, 2U> &foreignPoses_t, coder::
    array<real32_T, 2U> &foreignPoses_s, coder::array<real32_T, 2U>
    &foreignPoses_psi, boolean_T *newPath);
  void p01_Poly5LaneChangePlanner_plan(Mbc_Poly5LaneChangePlanner_p0_T *self,
    uint8_T carid, const SL_Bus_mbmadmsgs_CarOutputsExt poses[2], real32_T
    lookbackLength, real_T maneuvertime, real32_T points[363], real32_T coefs
    [960], boolean_T *valid, coder::array<real32_T, 2U> &foreignPoses_t, coder::
    array<real32_T, 2U> &foreignPoses_s, coder::array<real32_T, 2U>
    &foreignPoses_psi, boolean_T *newPath);
  void p01_car1_SystemCore_setup_mv(ros_slros2_internal_block_Pub_T *obj);
  void p01_car1_SystemCore_setup(ros_slros2_internal_block_Sub_T *obj);
  void p01_car1_SystemCore_setup_m(ros_slros2_internal_block_Sub_T *obj);

  // Real-Time Model
  RT_MODEL_p01_car1_T p01_car1_M;
};

extern volatile boolean_T stopRequested;
extern volatile boolean_T runModel;

//-
//  These blocks were eliminated from the model due to optimizations:
//
//  Block '<S16>/Data Type Conversion1' : Eliminate redundant data type conversion
//  Block '<S16>/Data Type Conversion4' : Eliminate redundant data type conversion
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
//  '<Root>' : 'p01_car1'
//  '<S1>'   : 'p01_car1/Polyplanner'
//  '<S2>'   : 'p01_car1/Receive caroutputsext'
//  '<S3>'   : 'p01_car1/Receive route'
//  '<S4>'   : 'p01_car1/maneuver msg'
//  '<S5>'   : 'p01_car1/Polyplanner/triggered poly planner with message creation'
//  '<S6>'   : 'p01_car1/Polyplanner/triggered poly planner with message creation/Local Planner'
//  '<S7>'   : 'p01_car1/Polyplanner/triggered poly planner with message creation/Maneuver FSM'
//  '<S8>'   : 'p01_car1/Polyplanner/triggered poly planner with message creation/right lane detection'
//  '<S9>'   : 'p01_car1/Polyplanner/triggered poly planner with message creation/Local Planner/Local Planner'
//  '<S10>'  : 'p01_car1/Polyplanner/triggered poly planner with message creation/right lane detection/getLeadID'
//  '<S11>'  : 'p01_car1/Polyplanner/triggered poly planner with message creation/right lane detection/velocity observation and lane localization'
//  '<S12>'  : 'p01_car1/Receive caroutputsext/ROS2'
//  '<S13>'  : 'p01_car1/Receive caroutputsext/ROS2/Subscribe1'
//  '<S14>'  : 'p01_car1/Receive caroutputsext/ROS2/mbrt_ros2_cpupdate'
//  '<S15>'  : 'p01_car1/Receive caroutputsext/ROS2/Subscribe1/Enabled Subsystem'
//  '<S16>'  : 'p01_car1/Receive caroutputsext/ROS2/mbrt_ros2_cpupdate/mbrt_ros2_checkpoint'
//  '<S17>'  : 'p01_car1/Receive caroutputsext/ROS2/mbrt_ros2_cpupdate/mbrt_ros2_checkpoint/Blank Message'
//  '<S18>'  : 'p01_car1/Receive caroutputsext/ROS2/mbrt_ros2_cpupdate/mbrt_ros2_checkpoint/Subsystem'
//  '<S19>'  : 'p01_car1/Receive caroutputsext/ROS2/mbrt_ros2_cpupdate/mbrt_ros2_checkpoint/Subsystem/MATLAB Function'
//  '<S20>'  : 'p01_car1/Receive route/ROS2'
//  '<S21>'  : 'p01_car1/Receive route/ROS2/Subscribe'
//  '<S22>'  : 'p01_car1/Receive route/ROS2/Subscribe/Enabled Subsystem'
//  '<S23>'  : 'p01_car1/maneuver msg/Send maneuver'
//  '<S24>'  : 'p01_car1/maneuver msg/Send maneuver/ROS2'
//  '<S25>'  : 'p01_car1/maneuver msg/Send maneuver/ROS2/ROS2 Publish'
//  '<S26>'  : 'p01_car1/maneuver msg/Send maneuver/ROS2/mbrt_ros2_cpupdate'
//  '<S27>'  : 'p01_car1/maneuver msg/Send maneuver/ROS2/ROS2 Publish/Blank Message'
//  '<S28>'  : 'p01_car1/maneuver msg/Send maneuver/ROS2/ROS2 Publish/MATLAB Function1'
//  '<S29>'  : 'p01_car1/maneuver msg/Send maneuver/ROS2/ROS2 Publish/Publish'
//  '<S30>'  : 'p01_car1/maneuver msg/Send maneuver/ROS2/mbrt_ros2_cpupdate/mbrt_ros2_checkpoint'
//  '<S31>'  : 'p01_car1/maneuver msg/Send maneuver/ROS2/mbrt_ros2_cpupdate/mbrt_ros2_checkpoint/Blank Message'
//  '<S32>'  : 'p01_car1/maneuver msg/Send maneuver/ROS2/mbrt_ros2_cpupdate/mbrt_ros2_checkpoint/Subsystem'
//  '<S33>'  : 'p01_car1/maneuver msg/Send maneuver/ROS2/mbrt_ros2_cpupdate/mbrt_ros2_checkpoint/Subsystem/MATLAB Function'

#endif                                 // RTW_HEADER_p01_car1_h_

//
// File trailer for generated code.
//
// [EOF]
//
