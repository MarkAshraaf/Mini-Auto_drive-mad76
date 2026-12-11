//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: c11_car0.h
//
// Code generated for Simulink model 'c11_car0'.
//
// Model version                  : 6.27
// Simulink Coder version         : 24.1 (R2024a) 19-Nov-2023
// C/C++ source code generated on : Thu May  9 12:21:38 2024
//
// Target selection: ert.tlc
// Embedded hardware selection: Intel->x86-64 (Linux 64)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#ifndef c11_car0_h_
#define c11_car0_h_
#include <cmath>
#include <time.h>
#include <cstdlib>
#include "rtwtypes.h"
#include "rt_nonfinite.h"
#include "mbsafe-tp.hpp"
#include "slros2_initialize.h"
#include <cuda_runtime.h>
#include "model0_c11_car00.h"
#include "c11_car0_types.h"
#include "CheckpointSequenceMsg.h"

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

// Block signals for system '<S12>/MATLAB Function'
struct B_MATLABFunction_c11_car0_T {
  real32_T observation1[225];
};

// Block states (default storage) for system '<S12>/MATLAB Function'
struct DW_MATLABFunction_c11_car0_T {
  c_rl_codegen_policy_rlDetermi_T policy;// '<S12>/MATLAB Function'
  rl_codegen_model_DLNetworkMod_T gobj_2;// '<S12>/MATLAB Function'
  boolean_T policy_not_empty;          // '<S12>/MATLAB Function'
};

// Deep learning network, for system '<S12>/MATLAB Function'
struct DeepLearning_MATLABFunction_c_T {
  model0_c11_car00 gobj_1;             // '<S12>/MATLAB Function'
};

// Block signals (default storage)
struct B_c11_car0_T {
  SL_Bus_mbmadmsgs_DriveManeuver In1;  // '<S37>/In1'
  SL_Bus_mbmadmsgs_DriveManeuver rtb_SourceBlock_o2_m;
  SL_Bus_mbmadmsgs_CarOutputsExtList In1_b;// '<S30>/In1'
  SL_Bus_mbmadmsgs_CarOutputsExtList rtb_SourceBlock_o2_f_c;
  SL_Bus_mbmadmsgs_CarInputs BusAssignment;// '<S19>/Bus Assignment'
  SL_Bus_mbsafemsgs_CheckpointSequence BusAssignment_c;// '<S29>/Bus Assignment' 
  SL_Bus_mbsafemsgs_Checkpoint Assignment[23];// '<S31>/Assignment'
  uint8_T uv[225];
  SL_Bus_mbsafemsgs_Checkpoint Selector;// '<S23>/Selector'
  SL_Bus_mbmadmsgs_CarOutputsExt rv[2];
  SL_Bus_mbmadmsgs_CarOutputsExt expl_temp;
  uint32_T DataTypeConversion2[8];     // '<S31>/Data Type Conversion2'
  uint32_T DataTypeConversion2_h[8];   // '<S23>/Data Type Conversion2'
  real32_T cpu_c[8];
  char_T b_zeroDelimTopic[26];
  emxArray_real32_T_c11_car0_T gpu_x;
  emxArray_real32_T_c11_car0_T gpu_s;
  sJ4ih70VmKcvCeguWN0mNVF deadline;
  dim3 grid_m;
  dim3 block;
  real_T ndbl;
  real_T apnd;
  real_T cdiff;
  real_T d;
  int64_T q1;
  int64_T q2;
  int64_T i;
  int64_T i1;
  uint64_T seqctr;                     // '<S31>/Data Type Conversion'
  uint64_T seqctr_o;                   // '<S23>/Data Type Conversion'
  int32_T mbrt_gettime_ext[2];         // '<S31>/mbrt_gettime_ext'
  int32_T mbrt_gettime_ext_l[2];       // '<S23>/mbrt_gettime_ext'
  uint8_T grid[225];                   // '<S8>/ObsGrid'
  uint8_T uint32Array[8];              // '<S25>/MATLAB Function'
  real32_T ui;                         // '<S17>/ui'
  real32_T lap;
  real32_T c_x;
  real32_T dx;
  real32_T b_lap;
  real32_T x;
  real32_T a_tmp_idx_0;
  real32_T ds1;
  real32_T e;                          // '<S14>/e'
  real32_T kp;                         // '<S14>/kp'
  real32_T cv_u_saturated;             // '<S9>/Saturation'
  int32_T ia;
  int32_T n;
  int32_T cidx;
  int32_T nm1d2;
  int32_T s;
  int32_T i_k;
  uint32_T breakslen_tmp;
  uint8_T cmd_c;                       // '<S5>/Drive Command'
  boolean_T crash;
  boolean_T b_P_track_right_coefs_outdatedO;
  boolean_T b_P_track_left_coefs_outdatedOn;
  boolean_T x_outdatedOnCpu;
  boolean_T x_outdatedOnGpu;
  boolean_T s_outdatedOnCpu;
  boolean_T b_varargout_1;
  boolean_T b_varargout_1_b;
};

// Block states (default storage) for system '<Root>'
struct DW_c11_car0_T {
  Mbc_ObsGrid_c11_car0_T obsgrid;      // '<S8>/ObsGrid'
  ros_slros2_internal_block_Pub_T obj; // '<S22>/SinkBlock'
  ros_slros2_internal_block_Sub_T obj_d;// '<S36>/SourceBlock'
  ros_slros2_internal_block_Sub_T obj_o;// '<S28>/SourceBlock'
  real32_T uiold_DSTATE;               // '<S15>/uiold'
  real32_T uiold_DSTATE_c;             // '<S17>/uiold'
  boolean_T UnitDelay_DSTATE;          // '<S4>/Unit Delay'
  boolean_T UnitDelay_DSTATE_o;        // '<S27>/Unit Delay'
  boolean_T LoopBreak_DSTATE;          // '<S9>/Loop Break'
  boolean_T obsgrid_not_empty;         // '<S8>/ObsGrid'
};

// Deep learning network, for system '<Root>'
struct DeepLearning_c11_car0_T {
  DeepLearning_MATLABFunction_c_T c11_car0_DL_data;// '<S12>/MATLAB Function'
};

// Invariant block signals (default storage)
struct ConstB_c11_car0_T {
  uint32_T Width;                      // '<S29>/Width'
  uint32_T Width_l;                    // '<S20>/Width'
};

// External inputs (root inport signals with default storage)
struct ExtU_c11_car0_T {
  DRIVEMANEUVER maneuver1;             // '<Root>/maneuver1'
  CAROUTPUTSEXT caroutputsextlist1[2]; // '<Root>/caroutputsextlist1'
};

// External outputs (root outports fed by signals with default storage)
struct ExtY_c11_car0_T {
  CARINPUTS carinputs1;                // '<Root>/carinputs1'
  boolean_T default1;                  // '<Root>/default1'
};

// Parameters (default storage)
struct P_c11_car0_T_ {
  struct_vJ8Fspq3JDdIkUCHppgJcD P_track;// Variable: P_track
                                           //  Referenced by: '<S8>/ObsGrid'

  CHECKPOINTSEQUENCEMSG P_cpseq;       // Variable: P_cpseq
                                          //  Referenced by:
                                          //    '<S5>/Constant'
                                          //    '<S18>/Constant3'

  real_T P_p_c_1;                      // Variable: P_p_c_1
                                          //  Referenced by: '<S8>/ObsGrid'

  real_T P_p_c_2;                      // Variable: P_p_c_2
                                          //  Referenced by: '<S8>/ObsGrid'

  real_T P_p_rear_1;                   // Variable: P_p_rear_1
                                          //  Referenced by: '<S8>/ObsGrid'

  real32_T P_cv_kr;                    // Variable: P_cv_kr
                                          //  Referenced by: '<S14>/kp'

  real32_T P_grid_ds;                  // Variable: P_grid_ds
                                          //  Referenced by: '<S8>/ObsGrid'

  real32_T P_grid_safetymargin;        // Variable: P_grid_safetymargin
                                          //  Referenced by: '<S8>/ObsGrid'

  real32_T P_grid_window[4];           // Variable: P_grid_window
                                          //  Referenced by: '<S8>/ObsGrid'

  real32_T P_p_un_max;                 // Variable: P_p_un_max
                                          //  Referenced by: '<S9>/Saturation'

  real32_T P_p_un_min;                 // Variable: P_p_un_min
                                          //  Referenced by: '<S9>/Saturation'

  boolean_T P_grid_display;            // Variable: P_grid_display
                                          //  Referenced by: '<S8>/ObsGrid'

  uint8_T CarInputsCmdForward;         // Variable: CarInputsCmdForward
                                          //  Referenced by: '<S5>/Drive Command'

  uint8_T CarInputsCmdHalt;            // Variable: CarInputsCmdHalt
                                          //  Referenced by:
                                          //    '<S5>/Drive Command'
                                          //    '<S18>/Constant'

  uint8_T CarInputsCmdReverse;         // Variable: CarInputsCmdReverse
                                          //  Referenced by: '<S5>/Drive Command'

  uint8_T CarInputsCmdSlow;            // Variable: CarInputsCmdSlow
                                          //  Referenced by: '<S5>/Drive Command'

  uint8_T ManeuverTypeBreakupLaneChange;
                                      // Variable: ManeuverTypeBreakupLaneChange
                                         //  Referenced by: '<S5>/Drive Command'

  uint8_T ManeuverTypeLaneChange;      // Variable: ManeuverTypeLaneChange
                                          //  Referenced by: '<S5>/Drive Command'

  uint8_T ManeuverTypePark;            // Variable: ManeuverTypePark
                                          //  Referenced by: '<S5>/Drive Command'

  uint8_T ManeuverTypePathFollow;      // Variable: ManeuverTypePathFollow
                                          //  Referenced by: '<S5>/Drive Command'

  SL_Bus_mbmadmsgs_DriveManeuver Out1_Y0;// Computed Parameter: Out1_Y0
                                            //  Referenced by: '<S37>/Out1'

  SL_Bus_mbmadmsgs_DriveManeuver Constant_Value;// Computed Parameter: Constant_Value
                                                   //  Referenced by: '<S36>/Constant'

  SL_Bus_mbmadmsgs_CarOutputsExtList Out1_Y0_n;// Computed Parameter: Out1_Y0_n
                                                  //  Referenced by: '<S30>/Out1'

  SL_Bus_mbmadmsgs_CarOutputsExtList Constant_Value_m;// Computed Parameter: Constant_Value_m
                                                         //  Referenced by: '<S28>/Constant'

  SL_Bus_mbmadmsgs_CarInputs Constant_Value_d;// Computed Parameter: Constant_Value_d
                                                 //  Referenced by: '<S21>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_e;// Computed Parameter: Constant_Value_e
                                                   //  Referenced by: '<S24>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_o;// Computed Parameter: Constant_Value_o
                                                   //  Referenced by: '<S32>/Constant'

  uint64_T Constant_Value_my;          // Computed Parameter: Constant_Value_my
                                          //  Referenced by: '<S38>/Constant'

  uint64_T Constant_Value_md;          // Expression: P_cur_cpid
                                          //  Referenced by: '<S23>/Constant'

  uint64_T Constant1_Value;            // Expression: P_cur_cpid
                                          //  Referenced by: '<S23>/Constant1'

  uint64_T Constant1_Value_c;          // Expression: P_cur_cpid
                                          //  Referenced by: '<S20>/Constant1'

  uint64_T Constant_Value_k;           // Expression: P_cur_cpid
                                          //  Referenced by: '<S31>/Constant'

  uint64_T Constant1_Value_k;          // Expression: P_cur_cpid
                                          //  Referenced by: '<S31>/Constant1'

  uint64_T Constant1_Value_b;          // Expression: P_cur_cpid
                                          //  Referenced by: '<S29>/Constant1'

  real32_T u_Y0;                       // Computed Parameter: u_Y0
                                          //  Referenced by: '<S17>/u'

  real32_T dtTi_Gain;                  // Computed Parameter: dtTi_Gain
                                          //  Referenced by: '<S17>/dt Ti'

  real32_T uiold_InitialCondition;     // Expression: single(0)
                                          //  Referenced by: '<S17>/uiold'

  real32_T uiold_InitialCondition_j;   // Expression: single(0)
                                          //  Referenced by: '<S15>/uiold'

  real32_T TdTa_Gain;                  // Computed Parameter: TdTa_Gain
                                          //  Referenced by: '<S15>/Td Ta'

  real32_T Constant1_Value_ks;         // Expression: single(0.0)
                                          //  Referenced by: '<S18>/Constant1'

  real32_T Constant2_Value;            // Expression: single(0.0)
                                          //  Referenced by: '<S18>/Constant2'

  uint32_T Gain_Gain;                  // Computed Parameter: Gain_Gain
                                          //  Referenced by: '<S35>/Gain'

  uint32_T default_Value;              // Computed Parameter: default_Value
                                          //  Referenced by: '<S25>/default'

  uint32_T default_Value_g;            // Computed Parameter: default_Value_g
                                          //  Referenced by: '<S33>/default'

  boolean_T LoopBreak_InitialCondition;
                               // Computed Parameter: LoopBreak_InitialCondition
                                  //  Referenced by: '<S9>/Loop Break'

  boolean_T Constant_Value_c;          // Expression: true
                                          //  Referenced by: '<S20>/Constant'

  boolean_T Constant_Value_n;          // Expression: true
                                          //  Referenced by: '<S29>/Constant'

  boolean_T UnitDelay_InitialCondition;// Expression: false
                                          //  Referenced by: '<S4>/Unit Delay'

  boolean_T UnitDelay_InitialCondition_h;// Expression: false
                                            //  Referenced by: '<S27>/Unit Delay'

  boolean_T Constant1_Value_a;         // Expression: true
                                          //  Referenced by: '<Root>/Constant1'

  uint8_T channel_Value;               // Expression: uint8(0)
                                          //  Referenced by: '<S18>/channel'

  uint8_T channel_Value_b;             // Expression: uint8(0)
                                          //  Referenced by: '<S27>/channel'

  uint8_T carid_Value;                 // Expression: uint8(0)
                                          //  Referenced by: '<Root>/carid'

};

// Real-time Model Data Structure
struct tag_RTM_c11_car0_T {
  const char_T * volatile errorStatus;
};

// model data, for system '<S12>/MATLAB Function'
struct self_MATLABFunction_c11_car0_T {
  DW_MATLABFunction_c11_car0_T dwork;
  B_MATLABFunction_c11_car0_T blockIO;
  DeepLearning_MATLABFunction_c_T* MATLABFunction_DL_ref;
};

extern const ConstB_c11_car0_T c11_car0_ConstB;// constant block i/o

// Class declaration for model c11_car0
class c11_car0 final
{
  // public data and function members
 public:
  // Copy Constructor
  c11_car0(c11_car0 const&) = delete;

  // Assignment Operator
  c11_car0& operator= (c11_car0 const&) & = delete;

  // Move Constructor
  c11_car0(c11_car0 &&) = delete;

  // Move Assignment Operator
  c11_car0& operator= (c11_car0 &&) = delete;

  // Real-Time Model get method
  RT_MODEL_c11_car0_T * getRTM();

  // Constructor
  c11_car0(DeepLearning_c11_car0_T *c11_car0_DeepLearning);

  // Root inports set method
  void setExternalInputs(const ExtU_c11_car0_T *pExtU_c11_car0_T)
  {
    c11_car0_U = *pExtU_c11_car0_T;
  }

  // Root outports get method
  const ExtY_c11_car0_T &getExternalOutputs() const
  {
    return c11_car0_Y;
  }

  // model initialize function
  void initialize();

  // model step function
  void step();

  // model terminate function
  void terminate();

  // Destructor
  ~c11_car0();

  // private data and function members
 private:
  // External inputs
  ExtU_c11_car0_T c11_car0_U;

  // External outputs
  ExtY_c11_car0_T c11_car0_Y;

  // Block signals
  B_c11_car0_T c11_car0_B;

  // Block states
  DW_c11_car0_T c11_car0_DW;

  // Tunable parameters
  static P_c11_car0_T c11_car0_P;

  // model data
  self_MATLABFunction_c11_car0_T self_sf_MATLABFunction_j;

  // Deep learning network
  DeepLearning_c11_car0_T *c11_car0_DL_ref;

  // private member function(s) for subsystem '<S8>/ObsGrid'
  void c11_car0_ObsGrid_Init();
  void c11_car0_ObsGrid();
  void c11_car0_ObsGrid_Term();
  void c11_car0_emxInit_uint8_T(emxArray_uint8_T_c11_car0_T **pEmxArray, int32_T
    numDimensions);
  void c11_car0_emxInitStruct_Mbc_Grid(Mbc_Grid_c11_car0_T *pStruct);
  void c11_c_emxInitStruct_Mbc_ObsGrid(Mbc_ObsGrid_c11_car0_T *pStruct);
  void c11_car0_gpuEmxReset_real32_T(emxArray_real32_T_c11_car0_T *gpu);
  void c11_c_emxEnsureCapacity_uint8_T(emxArray_uint8_T_c11_car0_T *emxArray,
    int32_T oldNumel);
  void c11_car0_emxInit_real32_T(emxArray_real32_T_c11_car0_T **pEmxArray,
    int32_T numDimensions);
  void c11__emxEnsureCapacity_real32_T(emxArray_real32_T_c11_car0_T *emxArray,
    int32_T oldNumel);
  void c11_car0_raiseCudaError_e(int32_T errCode, const char_T *file, uint32_T
    line, const char_T *errorName, const char_T *errorString);
  void c11_car0_checkCudaError_d(cudaError_t errCode, const char_T *file,
    uint32_T line);
  void c_gpuEmxEnsureCapacity_real32_T(const emxArray_real32_T_c11_car0_T *cpu,
    emxArray_real32_T_c11_car0_T *gpu, boolean_T needsCopy);
  uint64_T c11_car0_computeNumIters(int32_T ub);
  void c_gpuEmxMemcpyGpuToCpu_real32_T(emxArray_real32_T_c11_car0_T *cpu, const
    emxArray_real32_T_c11_car0_T *gpu);
  void c_gpuEmxMemcpyCpuToGpu_real32_T(emxArray_real32_T_c11_car0_T *gpu, const
    emxArray_real32_T_c11_car0_T *cpu);
  void c11_car0_emxFree_real32_T(emxArray_real32_T_c11_car0_T **pEmxArray);
  int64_T c11_car0_computeEndIdx(int64_T start_0, int64_T end, int64_T stride);
  void c11_car0_gpuEmxFree_real32_T(emxArray_real32_T_c11_car0_T *gpu);
  void c11_car0_c5_c11_car0(uint8_T carid, const SL_Bus_mbmadmsgs_CarOutputsExt
    outputsext[2], const real32_T b_P_grid_window[4], const real32_T
    b_P_track_size[2], uint32_T b_P_track_right_breakslen, const real32_T
    cpu_b_P_track_right_points[600], const real32_T cpu_b_P_track_right_coefs
    [1600], uint32_T b_P_track_left_breakslen, const real32_T
    cpu_b_P_track_left_points[600], const real32_T cpu_b_P_track_left_coefs[1600],
    real32_T b_P_grid_ds, uint8_T grid[225], boolean_T *crash);
  void c11_car0_emxFree_uint8_T(emxArray_uint8_T_c11_car0_T **pEmxArray);
  void c11_car0_emxFreeStruct_Mbc_Grid(Mbc_Grid_c11_car0_T *pStruct);
  void c11_c_emxFreeStruct_Mbc_ObsGrid(Mbc_ObsGrid_c11_car0_T *pStruct);

  // private member function(s) for subsystem '<S12>/MATLAB Function'
  static void c11_car0_MATLABFunction_Init(self_MATLABFunction_c11_car0_T
    *c11_car0_self_arg);
  void c11_car0_MATLABFunction(self_MATLABFunction_c11_car0_T *c11_car0_self_arg,
    const uint8_T rtu_observation1[225], real32_T *rty_action1);
  void c11_car0_MATLABFunction_Term(self_MATLABFunction_c11_car0_T
    *c11_car0_self_arg);
  void c11_car0_dlnetwork_setup(model0_c11_car00 *obj);
  void c11_car0_raiseCudaError(int32_T errCode, const char_T *file, uint32_T
    line, const char_T *errorName, const char_T *errorString);
  void c11_car0_checkCudaError(cudaError_t errCode, const char_T *file, uint32_T
    line);
  real32_T c11_car0_dlnetwork_predict(model0_c11_car00 *obj, const real32_T
    cpu_varargin_1_Data[225]);
  real32_T c11_car0_c9_c11_car0(const uint8_T observation1[225],
    B_MATLABFunction_c11_car0_T *localB, DW_MATLABFunction_c11_car0_T *localDW,
    DeepLearning_MATLABFunction_c_T *c11_car0_DL_arg);
  void c11_car0_dlnetwork_delete(model0_c11_car00 *obj);

  // private member function(s) for subsystem '<S25>/MATLAB Function'
  void c11_car0_MATLABFunction_i(uint8_T rtu_elem1, uint8_T rtu_elem2, uint32_T
    rtu_elem3, uint8_T rty_uint32Array[8]);
  void c11_car0_c3_mbrt_lib_level1(uint8_T elem1, uint8_T elem2, uint32_T elem3,
    uint32_T elem4, uint32_T elem5, uint32_T elem6, uint32_T elem7, uint32_T
    elem8, uint8_T uint32Array[8]);

  // private member function(s) for subsystem '<Root>'
  uint8_T c11_car0_c2_c11_car0(uint8_T maneuverType, real32_T b_vmax, uint8_T
    b_CarInputsCmdForward, uint8_T b_CarInputsCmdReverse, uint8_T
    b_CarInputsCmdSlow, uint8_T b_ManeuverTypePark, uint8_T
    b_ManeuverTypePathFollow, uint8_T b_CarInputsCmdHalt, uint8_T
    b_ManeuverTypeLaneChange, uint8_T b_ManeuverTypeBreakupLaneChange);
  void c11_car0_cleanupGpuResources(void);
  void c11_car0_setupGpuResources(void);
  void c11_car0_Publisher_setupImpl(const ros_slros2_internal_block_Pub_T *obj);
  void c11_car0_Subscriber_setupImpl(const ros_slros2_internal_block_Sub_T *obj);
  void c11_car0_Subscriber_setupImpl_b(const ros_slros2_internal_block_Sub_T
    *obj);

  // Real-Time Model
  RT_MODEL_c11_car0_T c11_car0_M;
};

extern volatile boolean_T stopRequested;
extern volatile boolean_T runModel;

//-
//  These blocks were eliminated from the model due to optimizations:
//
//  Block '<S5>/Bus Creator1' : Unused code path elimination
//  Block '<S5>/Constant1' : Unused code path elimination
//  Block '<S5>/Constant2' : Unused code path elimination
//  Block '<S5>/Constant3' : Unused code path elimination
//  Block '<S35>/Constant' : Unused code path elimination
//  Block '<S23>/Data Type Conversion1' : Eliminate redundant data type conversion
//  Block '<S23>/Data Type Conversion4' : Eliminate redundant data type conversion
//  Block '<S31>/Data Type Conversion1' : Eliminate redundant data type conversion
//  Block '<S31>/Data Type Conversion4' : Eliminate redundant data type conversion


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
//  '<Root>' : 'c11_car0'
//  '<S1>'   : 'c11_car0/Motion Control and carinputs msg'
//  '<S2>'   : 'c11_car0/Receive caroutputsext'
//  '<S3>'   : 'c11_car0/Receive maneuver'
//  '<S4>'   : 'c11_car0/checkManeuver'
//  '<S5>'   : 'c11_car0/Motion Control and carinputs msg/Motion Control Lateral Agent'
//  '<S6>'   : 'c11_car0/Motion Control and carinputs msg/Send carinputs'
//  '<S7>'   : 'c11_car0/Motion Control and carinputs msg/Motion Control Lateral Agent/Drive Command'
//  '<S8>'   : 'c11_car0/Motion Control and carinputs msg/Motion Control Lateral Agent/Lateral Control'
//  '<S9>'   : 'c11_car0/Motion Control and carinputs msg/Motion Control Lateral Agent/Speed Control'
//  '<S10>'  : 'c11_car0/Motion Control and carinputs msg/Motion Control Lateral Agent/Lateral Control/ObsGrid'
//  '<S11>'  : 'c11_car0/Motion Control and carinputs msg/Motion Control Lateral Agent/Lateral Control/Variant Subsystem'
//  '<S12>'  : 'c11_car0/Motion Control and carinputs msg/Motion Control Lateral Agent/Lateral Control/Variant Subsystem/Policy'
//  '<S13>'  : 'c11_car0/Motion Control and carinputs msg/Motion Control Lateral Agent/Lateral Control/Variant Subsystem/Policy/MATLAB Function'
//  '<S14>'  : 'c11_car0/Motion Control and carinputs msg/Motion Control Lateral Agent/Speed Control/Controller'
//  '<S15>'  : 'c11_car0/Motion Control and carinputs msg/Motion Control Lateral Agent/Speed Control/Controller/D'
//  '<S16>'  : 'c11_car0/Motion Control and carinputs msg/Motion Control Lateral Agent/Speed Control/Controller/I'
//  '<S17>'  : 'c11_car0/Motion Control and carinputs msg/Motion Control Lateral Agent/Speed Control/Controller/I/I'
//  '<S18>'  : 'c11_car0/Motion Control and carinputs msg/Send carinputs/ROS2'
//  '<S19>'  : 'c11_car0/Motion Control and carinputs msg/Send carinputs/ROS2/ROS2 Publish'
//  '<S20>'  : 'c11_car0/Motion Control and carinputs msg/Send carinputs/ROS2/mbrt_ros2_cpupdate1'
//  '<S21>'  : 'c11_car0/Motion Control and carinputs msg/Send carinputs/ROS2/ROS2 Publish/Blank Message'
//  '<S22>'  : 'c11_car0/Motion Control and carinputs msg/Send carinputs/ROS2/ROS2 Publish/Publish'
//  '<S23>'  : 'c11_car0/Motion Control and carinputs msg/Send carinputs/ROS2/mbrt_ros2_cpupdate1/mbrt_ros2_checkpoint'
//  '<S24>'  : 'c11_car0/Motion Control and carinputs msg/Send carinputs/ROS2/mbrt_ros2_cpupdate1/mbrt_ros2_checkpoint/Blank Message'
//  '<S25>'  : 'c11_car0/Motion Control and carinputs msg/Send carinputs/ROS2/mbrt_ros2_cpupdate1/mbrt_ros2_checkpoint/Subsystem'
//  '<S26>'  : 'c11_car0/Motion Control and carinputs msg/Send carinputs/ROS2/mbrt_ros2_cpupdate1/mbrt_ros2_checkpoint/Subsystem/MATLAB Function'
//  '<S27>'  : 'c11_car0/Receive caroutputsext/ROS2'
//  '<S28>'  : 'c11_car0/Receive caroutputsext/ROS2/Subscribe1'
//  '<S29>'  : 'c11_car0/Receive caroutputsext/ROS2/mbrt_ros2_cpupdate'
//  '<S30>'  : 'c11_car0/Receive caroutputsext/ROS2/Subscribe1/Enabled Subsystem'
//  '<S31>'  : 'c11_car0/Receive caroutputsext/ROS2/mbrt_ros2_cpupdate/mbrt_ros2_checkpoint'
//  '<S32>'  : 'c11_car0/Receive caroutputsext/ROS2/mbrt_ros2_cpupdate/mbrt_ros2_checkpoint/Blank Message'
//  '<S33>'  : 'c11_car0/Receive caroutputsext/ROS2/mbrt_ros2_cpupdate/mbrt_ros2_checkpoint/Subsystem'
//  '<S34>'  : 'c11_car0/Receive caroutputsext/ROS2/mbrt_ros2_cpupdate/mbrt_ros2_checkpoint/Subsystem/MATLAB Function'
//  '<S35>'  : 'c11_car0/Receive maneuver/ROS2'
//  '<S36>'  : 'c11_car0/Receive maneuver/ROS2/Subscribe'
//  '<S37>'  : 'c11_car0/Receive maneuver/ROS2/Subscribe/Enabled Subsystem'
//  '<S38>'  : 'c11_car0/checkManeuver/Compare To Zero'

#endif                                 // c11_car0_h_

//
// File trailer for generated code.
//
// [EOF]
//
