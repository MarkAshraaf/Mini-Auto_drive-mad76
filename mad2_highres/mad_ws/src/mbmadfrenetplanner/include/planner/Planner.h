//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: Planner.h
//
// Code generated for Simulink model 'Planner'.
//
// Model version                  : 1.532
// Simulink Coder version         : 9.3 (R2020a) 18-Nov-2019
// C/C++ source code generated on : Fri Sep 25 13:52:58 2020
//
// Target selection: ert.tlc
// Embedded hardware selection: Intel->x86-64 (Linux 64)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#ifndef RTW_HEADER_Planner_h_
#define RTW_HEADER_Planner_h_
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include <stdio.h>
#include "rtwtypes.h"
#include "Planner_types.h"
#include "MW_target_hardware_resources.h"
#include "rtGetNaN.h"
#include "rt_nonfinite.h"
#include "rtGetInf.h"
#include "rt_defines.h"

// Macros for accessing real-time model data structure
#ifndef rtmGetErrorStatus
# define rtmGetErrorStatus(rtm)        ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
# define rtmSetErrorStatus(rtm, val)   ((rtm)->errorStatus = (val))
#endif

#ifndef rtmStepTask
# define rtmStepTask(rtm, idx)         ((rtm)->Timing.TaskCounters.TID[(idx)] == 0)
#endif

#ifndef rtmTaskCounter
# define rtmTaskCounter(rtm, idx)      ((rtm)->Timing.TaskCounters.TID[(idx)])
#endif

//
//  Exported Global Parameters
//
//  Note: Exported global parameters are tunable parameters with an exported
//  global storage class designation.  Code generation will declare the memory for
//  these parameters and exports their symbols.
//

extern struct_QuZu2udJQRJfbu8RxOtQVE P_planner_config;// Variable: P_planner_config
                                                         //  Referenced by: '<S1>/MATLAB Function'

extern real_T P_p_delta_max;           // Variable: P_p_delta_max
                                          //  Referenced by:
                                          //    '<S1>/Gain'
                                          //    '<S1>/Angle Limiter'

extern real_T P_p_delta_min;           // Variable: P_p_delta_min
                                          //  Referenced by: '<S1>/Angle Limiter'

extern real_T P_p_l;                   // Variable: P_p_l
                                          //  Referenced by: '<S1>/MATLAB Function'

// Class declaration for model Planner
class PlannerModelClass {
  // public data and function members
 public:
  // Block signals (default storage)
  typedef struct {
    real_T coefs[7744];                // '<S1>/MATLAB Function'
    real_T tmp_data[5798];
    real_T diffDist_data[3866];
    real_T diffDist_data_m[3866];
    creal_T At_data[1600];
    creal_T b_A_data[1600];
    creal_T b_A_data_c[1600];
    real_T points[2904];               // '<S1>/MATLAB Function'
    real_T tmp_data_k[1934];
    real_T b_b_data[1933];
    real_T c_data[1600];
    real_T b_A_data_cx[1600];
    real_T T_data[1600];
    real_T b_T_data[1600];
    real_T b_A_data_b[1600];
    real_T b_h_data[1600];
    real_T varargin_1_data[968];
    real_T initFrenetState_data[968];
    int32_T idx_data[1933];
    int32_T iwork_data[1933];
    real_T unusedU0_data[966];
    int32_T counts_data[1600];
    real_T b_xwork[256];
    real_T y_data[238];
    boolean_T filled_data[1600];
    real_T y_data_p[168];
    int32_T b_iwork[256];
    real_T beta_data[118];
    creal_T alpha1_data[40];
    creal_T beta1_data[40];
    real_T alpha_data[40];
    real_T beta_data_c[40];
    real_T Y_data[40];
    real_T work_data[40];
    real_T tau_data[39];
    binaryOccupancyMap_Planner_T lobj_5[2];
    trajectoryOptimalFrenet_Plann_T lobj_3[2];
    nav_algs_internal_FrenetSampl_T lobj_2[2];
    int32_T rscale_data[40];
    real_T J_data[16];
    real_T A_data[16];
    real_T b_I[16];
    real_T y[16];
    c_nav_algs_internal_QuinticQu_T expl_temp;
    cell_wrap_38_Planner_T Zout[11];
    validatorOccupancyMap_Planner_T stateValidator;
    s_fhzYLGPfn7BCotWpMIpy4B_Plan_T b;
    real_T b_x[7];
    real_T initFrenetState[6];
    real_T dv[6];
    real_T refPathPoint[6];
    real_T b_x_f[6];
    real_T b_data[5];
    s_5o3TTXhvGmcFoCqAuLVwJE_Plan_T TerminalStates;
    s_5o3TTXhvGmcFoCqAuLVwJE_Plan_T TerminalStates_g;
    real_T x4[4];
    real_T b_d_data[4];
    real_T b_y[4];
    emxArray_real_T_Planner_T diffDist_data_g;
    emxArray_real_T_Planner_T beta_data_m;
    emxArray_creal_T_Planner_T z;
    real_T obj[3];
    real_T obj_n[3];
    real_T obj_p[3];
    real_T obj_l[3];
    real_T v[3];
    real_T b_v[3];
    int32_T idx4[4];
    real_T n[2];
    real_T v_d[2];
    so98qpifSnYm6To5Rt59xhG_Plann_T FeasibilityParameters;
    c_nav_algs_internal_FrenetRef_T lobj_1[2];
    creal_T xy;
    creal_T alpha1_data_j;
    creal_T ctemp;
    creal_T ad22;
    creal_T shift;
    creal_T ascale;
    real_T v_dy;
    real_T kappa;
    real_T ndbl;
    real_T apnd;
    real_T cdiff;
    real_T b_x_l;
    real_T absx;
    real_T kd;
    real_T ndbl_o;
    real_T apnd_b;
    real_T cdiff_n;
    real_T x_im;
    real_T x_re;
    real_T maxiter;
    real_T lambda;
    real_T lambdac;
    real_T iter;
    real_T S;
    real_T unusedU0;
    real_T R;
    real_T u1;
    real_T bet;
    real_T brm;
    real_T sgnbi;
    real_T d;
    real_T s_idx_1;
    real_T refTheta;
    real_T oneMinusKappaRefL;
    real_T deltaTheta;
    real_T cosDeltaTheta;
    real_T kappaRefLPrime;
    real_T kappa_b;
    real_T numlongitudinalTrajectories;
    real_T c_numIntermediateLateralTraject;
    real_T numLateralTrajectories;
    real_T sLength;
    real_T sLength_l;
    real_T ndbl_h;
    real_T apnd_bn;
    real_T cdiff_d;
    real_T b_c;
    real_T d_e;
    real_T d1;
    real_T maxiter_b;
    real_T lambda_j;
    real_T lambdac_f;
    real_T iter_a;
    real_T S_j;
    real_T unusedU1;
    real_T bkj;
    real_T bkj_j;
    real_T c_y;
    real_T b_gamma;
    real_T delta;
    real_T alpha1;
    real_T xnorm;
    real_T scale;
    real_T absxk;
    real_T t;
    real_T anrm;
    real_T anrmto;
    real_T anorm;
    real_T b_atol;
    real_T bscale;
    real_T temp;
    real_T temp2;
    real_T ar;
    real_T ai;
    real_T t1_re;
    real_T t1_im;
    real_T shift_im;
    real_T eshift_re;
    real_T eshift_im;
    real_T shift_tmp;
    real_T scale_o;
    real_T g2;
    real_T f2s;
    real_T di;
    real_T x;
    real_T fs_re;
    real_T fs_im;
    real_T gs_re;
    real_T gs_im;
    real_T a;
    real_T ar_n;
    real_T ai_i;
    real_T br;
    real_T bi;
    real_T brm_o;
    real_T bim;
    real_T ai_n;
    real_T ar_m;
    real_T br_c;
    real_T bi_m;
    real_T brm_m;
    real_T bim_j;
    real_T re;
    real_T c_re;
    real_T c_im;
    real_T br_h;
    real_T re_c;
    real_T im;
    real_T u_im;
    real_T r;
    real_T b_x_re;
    real_T SMLNUM;
    real_T tst;
    real_T htmp1;
    real_T htmp2;
    real_T ba;
    real_T aa;
    real_T h12;
    real_T h21s;
    real_T unusedU3;
    real_T cs;
    real_T sn;
    real_T p;
    real_T bcmax;
    real_T bcmis;
    real_T scale_c;
    real_T z_p;
    real_T tau;
    int32_T tmp_size[2];
    int32_T initFrenetState_size[2];
    int32_T tmp_size_g[2];
    int32_T diffDist_size[2];
    int32_T diffDist_size_l[2];
    int32_T iv[2];
    int32_T iv1[2];
    int32_T iv2[2];
    int32_T iv3[2];
    int32_T iv4[2];
    int32_T iv5[2];
    int32_T iv6[2];
    int32_T iv7[2];
    int32_T iv8[2];
    int32_T iv9[2];
    int32_T iv10[2];
    int32_T iv11[2];
    int32_T iv12[2];
    int32_T iv13[2];
    int32_T iv14[2];
    int32_T iv15[2];
    int32_T iv16[2];
    int32_T iv17[2];
    int32_T iv18[2];
    int32_T iv19[2];
    int32_T iv20[2];
    int32_T iv21[2];
    int32_T iv22[2];
    int32_T iv23[2];
    int32_T iv24[2];
    int32_T iv25[2];
    int32_T iv26[2];
    int32_T iv27[2];
    int32_T iv28[2];
    int32_T iv29[2];
    int32_T iv30[2];
    int32_T T_size[2];
    int32_T y_size[2];
    int32_T SZ[2];
    int32_T A_size[2];
    int32_T c_size[2];
    int32_T y_size_d[2];
    int32_T At_size[2];
    cell_wrap_39_Planner_T tunableEnvironment;
    int8_T perm[4];
    int8_T ipiv[4];
    int32_T b_p;
    int32_T e;
    int32_T h;
    int32_T k;
    int32_T nm1d2;
    int32_T loop_ub;
    int32_T tmp_size_tmp;
    int32_T nb;
    int32_T khi;
    int32_T nNaN;
    int32_T exponent;
    int32_T varargin_1;
    int32_T idx_size;
    int32_T loop_ub_tmp;
    int32_T loop_ub_a;
    int32_T i;
    int32_T f;
    int32_T nm1d2_e;
    int32_T low_i;
    int32_T low_ip1;
    int32_T high_i;
    int32_T mid_i;
    int32_T i_a;
    int32_T loop_ub_as;
    int32_T unnamed_idx_1;
    int32_T k_i;
    int32_T d_l;
    int32_T e_o;
    int32_T loop_ub_o;
    int32_T i1;
    int32_T loop_ub_i;
    int32_T i_f;
    int32_T idx;
    int32_T loop_ub_iz;
    int32_T alpha1_size;
    int32_T beta_size;
    int32_T alpha_size_tmp;
    int32_T loop_ub_tmp_f;
    int32_T i2;
    int32_T i3;
    int32_T A_data_tmp;
    int32_T loop_ub_g;
    int32_T counts_data_tmp;
    int32_T loop_ub_tmp_c;
    int32_T i_o;
    int32_T j;
    int32_T b_j;
    int32_T c_k;
    int32_T loop_ub_l;
    int32_T numLateralStates;
    int32_T longTrajIndex;
    int32_T c_i;
    int32_T m;
    int32_T nx;
    int32_T b_nx;
    int32_T ibcol;
    int32_T b_k;
    int32_T loop_ub_m;
    int32_T result_idx_1;
    int32_T trajectoryIndex;
    int32_T c;
    int32_T nm1d2_m;
    int32_T c_k_c;
    int32_T loop_ub_f;
    int32_T loop_ub_p;
    int32_T loop_ub_e;
    int32_T loop_ub_o4;
    int32_T ii_data_idx_0;
    int32_T end;
    int32_T k_h;
    int32_T idx_l;
    int32_T dim;
    int32_T vstride;
    int32_T b_h;
    int32_T c_k_m;
    int32_T d_k;
    int32_T preSortLevel;
    int32_T nBlocks;
    int32_T nLastBlock;
    int32_T n_m;
    int32_T ib;
    int32_T wOffset;
    int32_T bLen;
    int32_T bLen2;
    int32_T nPairs;
    int32_T p_h;
    int32_T q;
    int32_T e_k;
    int32_T bLen_c;
    int32_T tailOffset;
    int32_T nTail;
    int32_T nPairs_k;
    int32_T p_p;
    int32_T q_p;
    int32_T iout;
    int32_T offset1;
    int32_T k_p;
    int32_T d_a;
    int32_T e_j;
    int32_T f_e;
    int32_T g;
    int32_T loop_ub_ol;
    int32_T N;
    int32_T m_b;
    int32_T boffset;
    int32_T i_ao;
    int32_T b_i;
    int32_T b_d_size;
    int32_T csz_idx_0;
    int32_T A_data_tmp_g;
    int32_T k_e;
    int32_T boffset_f;
    int32_T ix;
    int32_T c_ix;
    int32_T g_h;
    int32_T ijA;
    int32_T h_e;
    int32_T loop_ub_c;
    int32_T N_a;
    int32_T szc;
    int32_T ia;
    int32_T b_szc;
    int32_T b_acoef;
    int32_T bcoef;
    int32_T f_k;
    int32_T csz_idx_0_d;
    int32_T csz_idx_1;
    int32_T newNumel;
    int32_T i_af;
    int32_T loop_ub_pb;
    int32_T i4;
    int32_T n_ms;
    int32_T im1n;
    int32_T in;
    int32_T loop_ub_o3;
    int32_T u0;
    int32_T alpha1_tmp;
    int32_T knt;
    int32_T b_k_n;
    int32_T c_k_l;
    int32_T kend;
    int32_T k_pe;
    int32_T ilo;
    int32_T loop_ub_pt;
    int32_T rscale_size;
    int32_T j_f;
    int32_T ifirst;
    int32_T istart;
    int32_T ilast;
    int32_T ilastm1;
    int32_T ilastm;
    int32_T iiter;
    int32_T jp1;
    int32_T jiter;
    int32_T i_i;
    int32_T b_A_size_idx_0;
    int32_T ctemp_tmp;
    int32_T ctemp_tmp_tmp;
    int32_T count;
    int32_T rescaledir;
    int32_T k_o;
    int32_T loop_ub_k;
    int32_T k_ie;
    int32_T nx_o;
    int32_T idx_m;
    int32_T k_c;
    int32_T loop_ub_fb;
    int32_T loop_ub_h;
    int32_T i5;
    int32_T nx_m;
    int32_T idx_a;
    int32_T b_ii;
    int32_T nx_k;
    int32_T b_k_p;
    int32_T istart_b;
    int32_T jend;
    int32_T i_c;
    int32_T b_h_size_idx_0;
    int32_T b_h_size_idx_1;
    int32_T u0_n;
    int32_T n_i;
    int32_T ldh;
    int32_T itmax;
    int32_T i_m;
    int32_T L;
    int32_T k_j;
    int32_T m_e;
    int32_T nr;
    int32_T hoffset;
    int32_T its;
    int32_T b_j_m;
    int32_T d_j;
    int32_T tst_tmp;
    int32_T sum1_tmp;
    int32_T b_m;
    int32_T c_j;
    int32_T newNumel_f;
    int32_T i_a5;
    int32_T newNumel_g;
    int32_T i_n;
    int32_T newNumel_d;
    int32_T i_na;
    int32_T newNumel_c;
    int32_T i_fx;
    int32_T i_p;
    int32_T i_p2;
    int32_T i_nj;
    int32_T i_k;
    int32_T i_n3;
    int32_T k_oy;
    uint32_T g_g;
    uint32_T f_idx_0;
    uint32_T b_idx_0;
    stateSpaceSE2_Planner_T lobj_4;
    int8_T b_idx_0_c;
    int8_T b_idx_1;
    int8_T c_idx_0;
    boolean_T b_p_c;
    boolean_T e_p;
    boolean_T y_m;
    boolean_T ilascl;
    boolean_T failed;
    boolean_T goto60;
    boolean_T goto70;
    boolean_T goto90;
    boolean_T goto150;
    boolean_T b_jp;
  } B_Planner_T;

  // Block states (default storage) for system '<Root>'
  typedef struct {
    real_T TmpRTBAtMATLABFunctionInport3_B;// synthesized block
    real_T prev_points[2904];          // '<S1>/MATLAB Function'
    real_T prev_coefs[7744];           // '<S1>/MATLAB Function'
    uint32_T prev_breakslen;           // '<S1>/MATLAB Function'
    uint32_T prev_segments[968];       // '<S1>/MATLAB Function'
    boolean_T prev_breakslen_not_empty;// '<S1>/MATLAB Function'
  } DW_Planner_T;

  // External inputs (root inport signals with default storage)
  typedef struct {
    MANEUVER route;                    // '<Root>/route'
    SPLINE center_line;                // '<Root>/center_line'
    real_T resolution;                 // '<Root>/resolution'
    boolean_T grid[15000];             // '<Root>/grid'
    CAROUTPUTSEXT caroutputsext;       // '<Root>/caroutputsext'
    CARINPUTS steering;                // '<Root>/steering'
  } ExtU_Planner_T;

  // External outputs (root outports fed by signals with default storage)
  typedef struct {
    DRIVEMANEUVER local_maneuver;      // '<Root>/local_maneuver'
  } ExtY_Planner_T;

  // Parameters (default storage)
  struct P_Planner_T {
    boolean_T Constant_Value;          // Computed Parameter: Constant_Value
                                          //  Referenced by: '<S1>/Constant'

  };

  // Real-time Model Data Structure
  struct RT_MODEL_Planner_T {
    const char_T *errorStatus;

    //
    //  Timing:
    //  The following substructure contains information regarding
    //  the timing information for the model.

    struct {
      struct {
        uint8_T TID[2];
      } TaskCounters;

      struct {
        boolean_T TID0_1;
      } RateInteraction;
    } Timing;
  };

  // Model entry point functions
  void SetEventsForThisBaseStep(boolean_T *eventFlags);

  // model initialize function
  void initialize();

  // model step function
  void step0();

  // model step function
  void step1();

  // model terminate function
  void terminate();

  // Constructor
  PlannerModelClass();

  // Destructor
  ~PlannerModelClass();

  // Root-level structure-based inputs set method

  // Root inports set method
  void setExternalInputs(const ExtU_Planner_T* pExtU_Planner_T)
  {
    Planner_U = *pExtU_Planner_T;
  }

  // Root-level structure-based outputs get method

  // Root outports get method
  const PlannerModelClass::ExtY_Planner_T & getExternalOutputs() const
  {
    return Planner_Y;
  }

  // Real-Time Model get method
  PlannerModelClass::RT_MODEL_Planner_T * getRTM();

  // private data and function members
 private:
  // Tunable parameters
  static P_Planner_T Planner_P;

  // Block signals
  B_Planner_T Planner_B;

  // Block states
  DW_Planner_T Planner_DW;

  // External inputs
  ExtU_Planner_T Planner_U;

  // External outputs
  ExtY_Planner_T Planner_Y;

  // Real-Time Model
  RT_MODEL_Planner_T Planner_M;

  // private member function(s) for subsystem '<Root>'
  void Planner_emxInit_boolean_T(emxArray_boolean_T_Planner_T **pEmxArray,
    int32_T numDimensions);
  void emxInitStruct_d_matlabshared_au(d_matlabshared_autonomous_int_T *pStruct);
  void emxInitStruct_binaryOccupancyMa(binaryOccupancyMap_Planner_T *pStruct);
  void emxInitMatrix_binaryOccupancyMa(binaryOccupancyMap_Planner_T pMatrix[2]);
  void emxInit_s_fhzYLGPfn7BCotWpMIpy4(emxArray_s_fhzYLGPfn7BCotWpMI_T
    **pEmxArray, int32_T numDimensions);
  void Planner_emxInit_real_T(emxArray_real_T_Planner_T **pEmxArray, int32_T
    numDimensions);
  void emxInitStruct_s_5o3TTXhvGmcFoCq(s_5o3TTXhvGmcFoCqAuLVwJE_Plan_T *pStruct);
  void emxInitStruct_trajectoryOptimal(trajectoryOptimalFrenet_Plann_T *pStruct);
  void emxInitMatrix_trajectoryOptimal(trajectoryOptimalFrenet_Plann_T pMatrix[2]);
  void emxInitStruct_nav_algs_internal(nav_algs_internal_FrenetSampl_T *pStruct);
  void emxInitMatrix_nav_algs_internal(nav_algs_internal_FrenetSampl_T pMatrix[2]);
  void emxInitStruct_c_nav_algs_intern(c_nav_algs_internal_FrenetRef_T *pStruct);
  void emxInitMatrix_c_nav_algs_intern(c_nav_algs_internal_FrenetRef_T pMatrix[2]);
  void emxInitStruct_validatorOccupanc(validatorOccupancyMap_Planner_T *pStruct);
  void Planner_MapInterface_removeFPE(real_T *val);
  void MapInterface_set_LocalOriginInW(binaryOccupancyMap_Planner_T *obj, const
    real_T locOrig[2]);
  void Pla_emxEnsureCapacity_boolean_T(emxArray_boolean_T_Planner_T *emxArray,
    int32_T oldNumel);
  d_matlabshared_autonomous_int_T *P_CircularBuffer_CircularBuffer
    (d_matlabshared_autonomous_int_T *obj, c_matlabshared_autonomous_int_T
     *b_index, boolean_T constVal);
  void binaryOccupancyMap_setOccupancy(binaryOccupancyMap_Planner_T *obj, const
    boolean_T varargin_1[15000]);
  binaryOccupancyMap_Planner_T *binaryOccupancyMap_binaryOccupa
    (binaryOccupancyMap_Planner_T *obj, const boolean_T varargin_1[15000],
     real_T varargin_2);
  real_T Planner_mod(real_T x, real_T y);
  void Planner_CircularBuffer_getBlock(d_matlabshared_autonomous_int_T *obj,
    const real_T index2[2], emxArray_boolean_T_Planner_T *matrix);
  void Planner_emxFree_boolean_T(emxArray_boolean_T_Planner_T **pEmxArray);
  validatorOccupancyMap_Planner_T *validatorOccupancyMap_validator
    (validatorOccupancyMap_Planner_T *obj, binaryOccupancyMap_Planner_T *iobj_0,
     stateSpaceSE2_Planner_T *iobj_1);
  void Planner_circshift(real_T a_data[], const int32_T a_size[2]);
  void Planne_emxEnsureCapacity_real_T(emxArray_real_T_Planner_T *emxArray,
    int32_T oldNumel);
  void Planner_sum(const emxArray_real_T_Planner_T *x, emxArray_real_T_Planner_T
                   *y);
  void Planner_sqrt(emxArray_real_T_Planner_T *x);
  boolean_T Planner_sortLE(const real_T v_data[], int32_T idx1, int32_T idx2);
  void Planner_mergesort(int32_T idx_data[], const real_T x_data[], int32_T n);
  void Planner_sortIdx(const real_T x_data[], const int32_T *x_size, int32_T
                       idx_data[], int32_T *idx_size);
  void Planner_count_nonfinites(const real_T b_data[], int32_T nb, int32_T
    *nMInf, int32_T *nFinite, int32_T *nPInf, int32_T *nNaN);
  void Planner_emxFree_real_T(emxArray_real_T_Planner_T **pEmxArray);
  void Planner_emxInit_creal_T(emxArray_creal_T_Planner_T **pEmxArray, int32_T
    numDimensions);
  void Plann_emxEnsureCapacity_creal_T(emxArray_creal_T_Planner_T *emxArray,
    int32_T oldNumel);
  void Plan_emxInitStruct_cell_wrap_38(cell_wrap_38_Planner_T *pStruct);
  void Plan_emxInitMatrix_cell_wrap_38(cell_wrap_38_Planner_T pMatrix[11]);
  void Planner_endpointpadding(const emxArray_creal_T_Planner_T *zcurrent, const
    emxArray_creal_T_Planner_T *zorig, creal_T *zleft, creal_T *zright);
  void Planner_diff(const emxArray_creal_T_Planner_T *x,
                    emxArray_creal_T_Planner_T *y);
  void Planner_emxFree_creal_T(emxArray_creal_T_Planner_T **pEmxArray);
  void Planner_midcurve(const emxArray_creal_T_Planner_T *Pb, const
                        emxArray_creal_T_Planner_T *Vbd, const
                        emxArray_real_T_Planner_T *Lab, const
                        emxArray_real_T_Planner_T *Lbd, const
                        emxArray_real_T_Planner_T *Lde, const
                        emxArray_real_T_Planner_T *alpha, const
                        emxArray_real_T_Planner_T *beta,
                        emxArray_creal_T_Planner_T *Pc);
  real_T Planner_rt_hypotd_snf(real_T u0, real_T u1);
  void Planner_insert(const emxArray_creal_T_Planner_T *zorig,
                      emxArray_creal_T_Planner_T *Zout);
  void Planner_optimize(const emxArray_creal_T_Planner_T *zcurrent, const
                        emxArray_creal_T_Planner_T *zorig,
                        emxArray_creal_T_Planner_T *Zout);
  void Plan_emxFreeStruct_cell_wrap_38(cell_wrap_38_Planner_T *pStruct);
  void Plan_emxFreeMatrix_cell_wrap_38(cell_wrap_38_Planner_T pMatrix[11]);
  void Plan_emxInitStruct_cell_wrap_39(cell_wrap_39_Planner_T *pStruct);
  void Plan_emxInitMatrix_cell_wrap_39(cell_wrap_39_Planner_T *pMatrix);
  boolean_T Planner_isequal(const emxArray_real_T_Planner_T *varargin_1, const
    emxArray_real_T_Planner_T *varargin_2);
  void Planner_exp(emxArray_creal_T_Planner_T *x);
  void Planner_power(const emxArray_real_T_Planner_T *a,
                     emxArray_real_T_Planner_T *y);
  void Planner_repmat(const emxArray_real_T_Planner_T *a,
                      emxArray_real_T_Planner_T *b);
  void Planner_fetchAgrad(const emxArray_real_T_Planner_T *x, const
    emxArray_real_T_Planner_T *y, emxArray_real_T_Planner_T *a,
    emxArray_real_T_Planner_T *dadx, emxArray_real_T_Planner_T *dady);
  void Planner_emxInit_int32_T(emxArray_int32_T_Planner_T **pEmxArray, int32_T
    numDimensions);
  void Plann_emxEnsureCapacity_int32_T(emxArray_int32_T_Planner_T *emxArray,
    int32_T oldNumel);
  void Planner_emxInit_uint32_T(emxArray_uint32_T_Planner_T **pEmxArray, int32_T
    numDimensions);
  void Plan_emxEnsureCapacity_uint32_T(emxArray_uint32_T_Planner_T *emxArray,
    int32_T oldNumel);
  void Planner_abs(const emxArray_real_T_Planner_T *x, emxArray_real_T_Planner_T
                   *y);
  void Planner_emxFree_int32_T(emxArray_int32_T_Planner_T **pEmxArray);
  void Planner_emxFree_uint32_T(emxArray_uint32_T_Planner_T **pEmxArray);
  void Planner_fresnelr(const emxArray_real_T_Planner_T *x,
                        emxArray_creal_T_Planner_T *z);
  void Planner_fresnel(const emxArray_creal_T_Planner_T *x,
                       emxArray_creal_T_Planner_T *z);
  void Planner_power_m(const emxArray_creal_T_Planner_T *a,
                       emxArray_creal_T_Planner_T *y);
  void Planner_power_ms(const emxArray_creal_T_Planner_T *a,
                        emxArray_creal_T_Planner_T *y);
  void Planner_sqrt_p(creal_T *x);
  void Planner_fresnelgLargea1(const emxArray_real_T_Planner_T *a, const
    emxArray_real_T_Planner_T *d, const emxArray_real_T_Planner_T *c,
    emxArray_creal_T_Planner_T *rsfa, emxArray_creal_T_Planner_T *drsfa);
  void Planner_fresnelgSmalla1(const emxArray_real_T_Planner_T *a, const
    emxArray_real_T_Planner_T *d, const emxArray_real_T_Planner_T *c,
    emxArray_creal_T_Planner_T *z, emxArray_creal_T_Planner_T *dz);
  void Planner_fresnelg1(const emxArray_real_T_Planner_T *a, const
    emxArray_real_T_Planner_T *d, const emxArray_real_T_Planner_T *c,
    emxArray_creal_T_Planner_T *z, emxArray_creal_T_Planner_T *dz);
  void Planner_clothoidG1fit2(const emxArray_creal_T_Planner_T *z0, const
    emxArray_real_T_Planner_T *theta0, const emxArray_creal_T_Planner_T *z1,
    const emxArray_real_T_Planner_T *theta1, emxArray_real_T_Planner_T *k0,
    emxArray_real_T_Planner_T *k1, emxArray_real_T_Planner_T *l,
    emxArray_real_T_Planner_T *dk0_dtheta0, emxArray_real_T_Planner_T
    *dk0_dtheta1, emxArray_real_T_Planner_T *dk1_dtheta0,
    emxArray_real_T_Planner_T *dk1_dtheta1);
  void Planner_mulJt(const emxArray_real_T_Planner_T *Jtri, const
                     emxArray_real_T_Planner_T *x, emxArray_real_T_Planner_T *y);
  void Planner_repmat_j(real_T varargin_1, emxArray_real_T_Planner_T *b);
  boolean_T Planner_any(const emxArray_boolean_T_Planner_T *x);
  void Planner_sympentdisolve(const emxArray_real_T_Planner_T *d, const
    emxArray_real_T_Planner_T *e, const emxArray_real_T_Planner_T *f, const
    emxArray_real_T_Planner_T *b, emxArray_real_T_Planner_T *x);
  void Planner_cycsympentdisolve(const emxArray_real_T_Planner_T *d, const
    emxArray_real_T_Planner_T *e, const emxArray_real_T_Planner_T *f, const
    emxArray_real_T_Planner_T *b, emxArray_real_T_Planner_T *x);
  void Planner_AccumArrayScalarVal(const real_T subs_data[], const int32_T
    subs_size[2], real_T val, const int32_T sz[2], real_T A_data[], int32_T
    A_size[2]);
  void Planner_accumarray(const real_T subs_data[], const int32_T subs_size[2],
    const emxArray_real_T_Planner_T *val, const real_T sz[2], real_T A_data[],
    int32_T A_size[2]);
  void Planner_lusolve_f(const real_T A_data[], const int32_T A_size[2], real_T
    B_data[], const int32_T *B_size);
  void Planner_solveDampenedHessian(const emxArray_real_T_Planner_T *Jtri,
    real_T lambda, const emxArray_real_T_Planner_T *v, emxArray_real_T_Planner_T
    *dx);
  real_T Planner_norm(const emxArray_real_T_Planner_T *x);
  boolean_T Planner_anyNonFinite(const real_T x_data[], const int32_T x_size[2]);
  boolean_T Planner_ishermitian(const real_T A_data[], const int32_T A_size[2]);
  real_T Planner_xzlangeM(const creal_T x_data[], const int32_T x_size[2]);
  boolean_T Planner_isfinite(real_T x);
  void Planner_xzlascl(real_T cfrom, real_T cto, creal_T A_data[], const int32_T
                       A_size[2]);
  void Planner_xzggbal(creal_T A_data[], const int32_T A_size[2], int32_T *ilo,
                       int32_T *ihi, int32_T rscale_data[], int32_T *rscale_size);
  void Planner_xzlartg(const creal_T f, const creal_T g, real_T *cs, creal_T *sn,
                       creal_T *r);
  void Planner_xzgghrd(int32_T ilo, int32_T ihi, creal_T A_data[], const int32_T
                       A_size[2]);
  real_T Planner_xzlanhs(const creal_T A_data[], const int32_T A_size[2],
    int32_T ilo, int32_T ihi);
  int32_T Planner_mod_k(int32_T x);
  void Planner_xzlartg_n(const creal_T f, const creal_T g, real_T *cs, creal_T
    *sn);
  void Planner_xzhgeqz(const creal_T A_data[], const int32_T A_size[2], int32_T
                       ilo, int32_T ihi, int32_T *info, creal_T alpha1_data[],
                       int32_T *alpha1_size, creal_T beta1_data[], int32_T
                       *beta1_size);
  void Planner_xzlascl_m(real_T cfrom, real_T cto, creal_T A_data[], const
    int32_T *A_size);
  void Planner_xzgeev(const real_T A_data[], const int32_T A_size[2], int32_T
                      *info, creal_T alpha1_data[], int32_T *alpha1_size,
                      creal_T beta1_data[], int32_T *beta1_size);
  real_T Planner_xnrm2(int32_T n, const real_T x_data[], int32_T ix0);
  real_T Planner_xzlarfg(int32_T n, real_T *alpha1, real_T x_data[], int32_T ix0);
  int32_T Planner_ilazlr(int32_T m, int32_T n, const real_T A_data[], int32_T
    ia0, int32_T lda);
  void Planner_xgemv_h(int32_T m, int32_T n, const real_T A_data[], int32_T ia0,
                       int32_T lda, const real_T x_data[], int32_T ix0, real_T
                       y_data[]);
  void Planner_xgerc_l(int32_T m, int32_T n, real_T alpha1, const real_T x_data[],
                       int32_T iy0, real_T A_data[], int32_T ia0, int32_T lda);
  void Planner_xzlarf_b(int32_T m, int32_T n, int32_T iv0, real_T tau, real_T
                        C_data[], int32_T ic0, int32_T ldc, real_T work_data[]);
  int32_T Planner_ilazlc(int32_T m, int32_T n, const real_T A_data[], int32_T
    ia0, int32_T lda);
  void Planner_xgemv_h0(int32_T m, int32_T n, const real_T A_data[], int32_T ia0,
                        int32_T lda, const real_T x_data[], int32_T ix0, real_T
                        y_data[]);
  void Planner_xgerc(int32_T m, int32_T n, real_T alpha1, int32_T ix0, const
                     real_T y_data[], real_T A_data[], int32_T ia0, int32_T lda);
  void Planner_xzlarf_bg(int32_T m, int32_T n, int32_T iv0, real_T tau, real_T
    C_data[], int32_T ic0, int32_T ldc, real_T work_data[]);
  void Planner_xgehrd(real_T a_data[], const int32_T a_size[2]);
  real_T Planner_xnrm2_kd(int32_T n, const real_T x[3]);
  real_T Planner_xzlarfg_c(int32_T n, real_T *alpha1, real_T x[3]);
  void Planner_xdlanv2(real_T *a, real_T *b, real_T *c, real_T *d, real_T *rt1r,
                       real_T *rt1i, real_T *rt2r, real_T *rt2i, real_T *cs,
                       real_T *sn);
  void Planner_xrot(int32_T n, real_T x_data[], int32_T ix0, int32_T incx,
                    int32_T iy0, int32_T incy, real_T c, real_T s);
  void Planner_xrot_o(int32_T n, real_T x_data[], int32_T ix0, int32_T iy0,
                      real_T c, real_T s);
  int32_T Planner_eml_dlahqr(real_T h_data[], const int32_T h_size[2]);
  int32_T Planner_xhseqr(real_T h_data[], const int32_T h_size[2]);
  void Planner_triu(real_T x_data[], const int32_T x_size[2]);
  void Planner_schur(real_T A_data[], const int32_T A_size[2], real_T V_data[],
                     int32_T V_size[2]);
  void Planner_mainDiagZeroImag(const real_T D_data[], const int32_T D_size[2],
    real_T d_data[], int32_T *d_size);
  void Planner_tridisolve(const emxArray_real_T_Planner_T *a,
    emxArray_real_T_Planner_T *b, const emxArray_real_T_Planner_T *c, const
    emxArray_real_T_Planner_T *d, emxArray_real_T_Planner_T *x);
  void Planner_cyctridisolve(const emxArray_real_T_Planner_T *a,
    emxArray_real_T_Planner_T *b, const emxArray_real_T_Planner_T *c, const
    emxArray_real_T_Planner_T *d, emxArray_real_T_Planner_T *x);
  real_T Planner_leastEigvJtJ(const emxArray_real_T_Planner_T *Jtri, real_T n);
  void Planner_fletcher(real_T S, real_T Snew, const emxArray_real_T_Planner_T
                        *dx, const emxArray_real_T_Planner_T *v, const
                        emxArray_real_T_Planner_T *Jtri, real_T *lambda, real_T *
                        lambdac);
  void Planner_LMFsolve_n(const cell_wrap_39_Planner_T *FUN_tunableEnvironment,
    emxArray_real_T_Planner_T *x);
  void Planner_LMFsolve(const cell_wrap_39_Planner_T *FUN_tunableEnvironment,
                        emxArray_real_T_Planner_T *x);
  void Plan_emxFreeStruct_cell_wrap_39(cell_wrap_39_Planner_T *pStruct);
  void Plan_emxFreeMatrix_cell_wrap_39(cell_wrap_39_Planner_T *pMatrix);
  void Planner_clothoidG2fitCourse(const emxArray_real_T_Planner_T *waypoints,
    emxArray_real_T_Planner_T *course);
  void Planner_fetchA(const emxArray_real_T_Planner_T *x, const
                      emxArray_real_T_Planner_T *y, emxArray_real_T_Planner_T *a);
  void Planner_clothoidG1fit2_c(const emxArray_creal_T_Planner_T *z0, const
    emxArray_real_T_Planner_T *theta0, const emxArray_creal_T_Planner_T *z1,
    const emxArray_real_T_Planner_T *theta1, emxArray_real_T_Planner_T *k0,
    emxArray_real_T_Planner_T *k1, emxArray_real_T_Planner_T *l);
  real_T Planner_sum_a(const emxArray_real_T_Planner_T *x);
  void Planner_gradient(const emxArray_real_T_Planner_T *x,
                        emxArray_real_T_Planner_T *varargout_1);
  void Planner_exp_n(creal_T x_data[], const int32_T x_size[2]);
  creal_T Planner_fresnel_k(real_T x);
  void Planner_repmat_jl(const creal_T a_data[], const int32_T *a_size, creal_T
    b_data[], int32_T b_size[2]);
  void Planner_bsxfun(const creal_T a_data[], const int32_T a_size[2], creal_T
                      c_data[], int32_T c_size[2]);
  creal_T Planner_fresnelg(real_T x, real_T dk, real_T k, real_T theta);
  void Planner_wrapToPi(real_T *theta);
  void FrenetReferencePath_fitClothoid(const emxArray_real_T_Planner_T
    *waypoints, emxArray_real_T_Planner_T *x, emxArray_real_T_Planner_T *y,
    emxArray_real_T_Planner_T *theta, emxArray_real_T_Planner_T *kappa,
    emxArray_real_T_Planner_T *dkappa, emxArray_real_T_Planner_T *s);
  void trajectoryOptimalFrenet_initial(trajectoryOptimalFrenet_Plann_T *obj,
    c_nav_algs_internal_FrenetRef_T *iobj_0);
  void emxInitStruct_s_fhzYLGPfn7BCotW(s_fhzYLGPfn7BCotWpMIpy4B_Plan_T *pStruct);
  void Planner_emxCopy_real_T(emxArray_real_T_Planner_T **dst,
    emxArray_real_T_Planner_T * const *src);
  void emxCopyStruct_s_5o3TTXhvGmcFoCq(s_5o3TTXhvGmcFoCqAuLVwJE_Plan_T *dst,
    const s_5o3TTXhvGmcFoCqAuLVwJE_Plan_T *src);
  void FrenetSampler_set_TerminalState(nav_algs_internal_FrenetSampl_T *obj,
    const emxArray_real_T_Planner_T *TerminalStates_Longitudinal, const
    emxArray_real_T_Planner_T *TerminalStates_Lateral, const
    emxArray_real_T_Planner_T *TerminalStates_Time, real_T TerminalStates_Speed,
    real_T TerminalStates_Acceleration);
  void emxFreeStruct_s_5o3TTXhvGmcFoCq(s_5o3TTXhvGmcFoCqAuLVwJE_Plan_T *pStruct);
  void emxExpand_s_fhzYLGPfn7BCotWpMIp(emxArray_s_fhzYLGPfn7BCotWpMI_T *emxArray,
    int32_T fromIndex, int32_T toIndex);
  void emxFreeStruct_s_fhzYLGPfn7BCotW(s_fhzYLGPfn7BCotWpMIpy4B_Plan_T *pStruct);
  void emxTrim_s_fhzYLGPfn7BCotWpMIpy4(emxArray_s_fhzYLGPfn7BCotWpMI_T *emxArray,
    int32_T fromIndex, int32_T toIndex);
  void emxEnsureCapacity_s_fhzYLGPfn7B(emxArray_s_fhzYLGPfn7BCotWpMI_T *emxArray,
    int32_T oldNumel);
  void Planner_emxCopyMatrix_real_T(real_T dst[4], const real_T src[4]);
  void emxCopyStruct_s_fhzYLGPfn7BCotW(s_fhzYLGPfn7BCotWpMIpy4B_Plan_T *dst,
    const s_fhzYLGPfn7BCotWpMIpy4B_Plan_T *src);
  trajectoryOptimalFrenet_Plann_T *trajectoryOptimalFrenet_traject
    (trajectoryOptimalFrenet_Plann_T *obj, const real_T refPath_data[], const
     int32_T refPath_size[2], validatorOccupancyMap_Planner_T *stateValidator,
     nav_algs_internal_FrenetSampl_T *iobj_0, c_nav_algs_internal_FrenetRef_T
     *iobj_1);
  void Planner_wrapToPi_g(emxArray_real_T_Planner_T *theta);
  void Planner_angdiff(const emxArray_real_T_Planner_T *x, const
                       emxArray_real_T_Planner_T *y, emxArray_real_T_Planner_T
                       *delta);
  void FrenetReferencePath_interpolate(const emxArray_real_T_Planner_T
    *pathPoints, const real_T startIdx_data[], const int32_T startIdx_size[2],
    const real_T endIdx_data[], const int32_T endIdx_size[2], const real_T
    s_data[], const int32_T s_size[2], real_T pathPoint_data[], int32_T
    pathPoint_size[2]);
  void Planner_merge(emxArray_int32_T_Planner_T *idx, emxArray_real_T_Planner_T *
                     x, int32_T offset, int32_T np, int32_T nq,
                     emxArray_int32_T_Planner_T *iwork,
                     emxArray_real_T_Planner_T *xwork);
  void Planner_merge_block(emxArray_int32_T_Planner_T *idx,
    emxArray_real_T_Planner_T *x, int32_T offset, int32_T n, int32_T
    preSortLevel, emxArray_int32_T_Planner_T *iwork, emxArray_real_T_Planner_T
    *xwork);
  void Planner_sortIdx_n(emxArray_real_T_Planner_T *x,
    emxArray_int32_T_Planner_T *idx);
  void Planner_sort(real_T x_data[], const int32_T x_size[2], int32_T idx_data[],
                    int32_T idx_size[2]);
  void FrenetReferencePath_getCloses_l(const c_nav_algs_internal_FrenetRef_T
    *obj, real_T arcLength, real_T pathPoint[6]);
  void FrenetReferencePath_getClosestP(const c_nav_algs_internal_FrenetRef_T
    *obj, const real_T xyPoints[2], real_T pathPoints[6]);
  void Planner_emxInit_char_T(emxArray_char_T_Planner_T **pEmxArray, int32_T
    numDimensions);
  void Planne_emxEnsureCapacity_char_T(emxArray_char_T_Planner_T *emxArray,
    int32_T oldNumel);
  void Planner_emxFree_char_T(emxArray_char_T_Planner_T **pEmxArray);
  void trajectoryOptimalFrenet_cart2fr(trajectoryOptimalFrenet_Plann_T *obj,
    const real_T cartesianStates[6], real_T frenetStates[6]);
  void Planner_abs_l(const real_T x_data[], const int32_T x_size[2], real_T
                     y_data[], int32_T y_size[2]);
  void trajectoryOptimalFrenet_set_Ter(trajectoryOptimalFrenet_Plann_T *obj,
    const s_5o3TTXhvGmcFoCqAuLVwJE_Plan_T TerminalStates);
  void Planner_mod_ks(const emxArray_real_T_Planner_T *x, real_T y,
                      emxArray_real_T_Planner_T *r);
  void CircularBuffer_getValueAtIndice(d_matlabshared_autonomous_int_T *obj,
    const emxArray_real_T_Planner_T *indices, emxArray_boolean_T_Planner_T
    *values);
  boolean_T validatorOccupancyMap_isStateVa(validatorOccupancyMap_Planner_T *obj,
    const real_T state[3]);
  void emxInit_c_nav_algs_internal_Qui(emxArray_c_nav_algs_internal__T
    **pEmxArray, int32_T numDimensions);
  void emxEnsureCapacity_c_nav_algs_in(emxArray_c_nav_algs_internal__T *emxArray,
    int32_T oldNumel);
  void Planner_repmat_jlc(real_T varargin_1, emxArray_c_nav_algs_internal__T *b);
  void Planner_repmat_jlcn(const emxArray_real_T_Planner_T *a, real_T varargin_1,
    emxArray_real_T_Planner_T *b);
  void emxInit_szqnTJIHd2dpptWN9NLoEHF(emxArray_szqnTJIHd2dpptWN9NLo_T
    **pEmxArray, int32_T numDimensions);
  void emxEnsureCapacity_szqnTJIHd2dpp(emxArray_szqnTJIHd2dpptWN9NLo_T *emxArray,
    int32_T oldNumel);
  void Planner_repmat_jlcnh(real_T varargin_1, emxArray_szqnTJIHd2dpptWN9NLo_T
    *b);
  void Planner_cast(const emxArray_szqnTJIHd2dpptWN9NLo_T *x,
                    emxArray_s_fhzYLGPfn7BCotWpMI_T *y);
  void emxFree_szqnTJIHd2dpptWN9NLoEHF(emxArray_szqnTJIHd2dpptWN9NLo_T
    **pEmxArray);
  void Planner_linspace(real_T d2, real_T n1, emxArray_real_T_Planner_T *y);
  void QuinticQuarticTrajectory_evalua(const real_T obj_Coefficients[6], const
    emxArray_real_T_Planner_T *variable, emxArray_real_T_Planner_T *result);
  void Planner_ceil(emxArray_real_T_Planner_T *x);
  void Planner_sort_h(emxArray_real_T_Planner_T *x, emxArray_int32_T_Planner_T
                      *idx);
  void FrenetReferencePath_getClose_lb(const c_nav_algs_internal_FrenetRef_T
    *obj, const emxArray_real_T_Planner_T *arcLength, emxArray_real_T_Planner_T *
    pathPoint);
  void CartesianFrenetConversions_fren(const emxArray_real_T_Planner_T *refState,
    const emxArray_real_T_Planner_T *queryState, emxArray_real_T_Planner_T
    *cartesianStates);
  void Planner_gradient_o(const emxArray_real_T_Planner_T *x, const
    emxArray_real_T_Planner_T *varargin_1, emxArray_real_T_Planner_T
    *varargout_1);
  void FrenetSampler_combineTrajectori(const nav_algs_internal_FrenetSampl_T
    *obj, const emxArray_c_nav_algs_internal__T *longitudinalTrajectories, const
    emxArray_c_nav_algs_internal__T *lateralTrajectories, const
    emxArray_real_T_Planner_T *cartesianTrajectoryMapping,
    emxArray_s_fhzYLGPfn7BCotWpMI_T *combinedTrajectories);
  void emxFree_c_nav_algs_internal_Qui(emxArray_c_nav_algs_internal__T
    **pEmxArray);
  void QuinticQuarticTrajectory_Quinti(const real_T startCondition[3], const
    real_T endCondition[3], real_T variable, real_T obj_Coefficients[6], real_T
    obj_StartCondition[3], real_T obj_EndCondition[3], real_T *obj_Variable);
  void FrenetSampler_generateTrajector(const nav_algs_internal_FrenetSampl_T
    *obj, const real_T initFrenetStates[6], emxArray_s_fhzYLGPfn7BCotWpMI_T
    *combinedTrajectories);
  void emxFree_s_fhzYLGPfn7BCotWpMIpy4(emxArray_s_fhzYLGPfn7BCotWpMI_T
    **pEmxArray);
  void Planner_emxInit_int8_T(emxArray_int8_T_Planner_T **pEmxArray, int32_T
    numDimensions);
  void Planne_emxEnsureCapacity_int8_T(emxArray_int8_T_Planner_T *emxArray,
    int32_T oldNumel);
  void Plan_emxInitStruct_cell_wrap_40(cell_wrap_40_Planner_T *pStruct);
  void Plan_emxInitMatrix_cell_wrap_40(cell_wrap_40_Planner_T pMatrix[2]);
  void Plan_emxFreeStruct_cell_wrap_40(cell_wrap_40_Planner_T *pStruct);
  void Plan_emxFreeMatrix_cell_wrap_40(cell_wrap_40_Planner_T pMatrix[2]);
  void validatorOccupancyMap_checkMapO(const validatorOccupancyMap_Planner_T
    *obj, const emxArray_real_T_Planner_T *stateXY, emxArray_boolean_T_Planner_T
    *validPos);
  void validatorOccupancyMap_isState_p(validatorOccupancyMap_Planner_T *obj,
    const emxArray_real_T_Planner_T *state, emxArray_boolean_T_Planner_T
    *isValid);
  void Planner_emxFree_int8_T(emxArray_int8_T_Planner_T **pEmxArray);
  void Pl_trajectoryOptimalFrenet_plan(trajectoryOptimalFrenet_Plann_T *obj,
    const real_T startState[6], emxArray_real_T_Planner_T *trajectory, real_T
    *b_index, real_T *cost, real_T *exitFlag);
  void Planner_cumtrapz(const emxArray_real_T_Planner_T *x, const
                        emxArray_real_T_Planner_T *y, emxArray_real_T_Planner_T *
                        z);
  void Planner_degenerateSpline(const emxArray_real_T_Planner_T *x, const
    emxArray_real_T_Planner_T *y, emxArray_real_T_Planner_T *pp_breaks, real_T
    pp_coefs_data[], int32_T pp_coefs_size[3]);
  void Planner_spline(const emxArray_real_T_Planner_T *x, const
                      emxArray_real_T_Planner_T *y, emxArray_real_T_Planner_T
                      *output_breaks, emxArray_real_T_Planner_T *output_coefs);
  void emxFreeStruct_validatorOccupanc(validatorOccupancyMap_Planner_T *pStruct);
  void emxFreeStruct_c_nav_algs_intern(c_nav_algs_internal_FrenetRef_T *pStruct);
  void emxFreeMatrix_c_nav_algs_intern(c_nav_algs_internal_FrenetRef_T pMatrix[2]);
  void emxFreeStruct_nav_algs_internal(nav_algs_internal_FrenetSampl_T *pStruct);
  void emxFreeMatrix_nav_algs_internal(nav_algs_internal_FrenetSampl_T pMatrix[2]);
  void emxFreeStruct_trajectoryOptimal(trajectoryOptimalFrenet_Plann_T *pStruct);
  void emxFreeMatrix_trajectoryOptimal(trajectoryOptimalFrenet_Plann_T pMatrix[2]);
  void emxFreeStruct_d_matlabshared_au(d_matlabshared_autonomous_int_T *pStruct);
  void emxFreeStruct_binaryOccupancyMa(binaryOccupancyMap_Planner_T *pStruct);
  void emxFreeMatrix_binaryOccupancyMa(binaryOccupancyMap_Planner_T pMatrix[2]);
};

//-
//  The generated code includes comments that allow you to trace directly
//  back to the appropriate location in the model.  The basic format
//  is <system>/block_name, where system is the system number (uniquely
//  assigned by Simulink) and block_name is the name of the block.
//
//  Note that this particular code originates from a subsystem build,
//  and has its own system numbers different from the parent model.
//  Refer to the system hierarchy for this subsystem below, and use the
//  MATLAB hilite_system command to trace the generated code back
//  to the parent model.  For example,
//
//  hilite_system('s30_p3_d31/Planner')    - opens subsystem s30_p3_d31/Planner
//  hilite_system('s30_p3_d31/Planner/Kp') - opens and selects block Kp
//
//  Here is the system hierarchy for this model
//
//  '<Root>' : 's30_p3_d31'
//  '<S1>'   : 's30_p3_d31/Planner'
//  '<S2>'   : 's30_p3_d31/Planner/MATLAB Function'

#endif                                 // RTW_HEADER_Planner_h_

//
// File trailer for generated code.
//
// [EOF]
//
