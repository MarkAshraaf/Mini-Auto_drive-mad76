//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: c46_race_obsaction_types.h
//
// Code generated for Simulink model 'c46_race_obsaction'.
//
// Model version                  : 8.37
// Simulink Coder version         : 25.1 (R2025a) 21-Nov-2024
// C/C++ source code generated on : Mon Oct 27 08:32:50 2025
//
// Target selection: ert.tlc
// Embedded hardware selection: ARM Compatible->ARM Cortex-A (64-bit)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#ifndef c46_race_obsaction_types_h_
#define c46_race_obsaction_types_h_
#include "rtwtypes.h"
#include "TimeMsg.h"
#include "CheckpointMsg.h"
#include "CheckpointSequenceMsg.h"
#ifndef DEFINED_TYPEDEF_FOR_SL_Bus_ROSVariableLengthArrayInfo_
#define DEFINED_TYPEDEF_FOR_SL_Bus_ROSVariableLengthArrayInfo_

struct SL_Bus_ROSVariableLengthArrayInfo
{
  uint32_T CurrentLength;
  uint32_T ReceivedLength;
};

#endif

#ifndef DEFINED_TYPEDEF_FOR_SL_Bus_builtin_interfaces_Time_
#define DEFINED_TYPEDEF_FOR_SL_Bus_builtin_interfaces_Time_

// MsgType=builtin_interfaces/Time
struct SL_Bus_builtin_interfaces_Time
{
  int32_T sec;
  uint32_T nanosec;
};

#endif

#ifndef DEFINED_TYPEDEF_FOR_SL_Bus_mbsafemsgs_Checkpoint_
#define DEFINED_TYPEDEF_FOR_SL_Bus_mbsafemsgs_Checkpoint_

// MsgType=mbsafemsgs/Checkpoint
struct SL_Bus_mbsafemsgs_Checkpoint
{
  // PrimitiveROSType=string:IsVarLen=1:VarLenCategory=data:VarLenElem=nodename_SL_Info 
  uint8_T nodename[128];

  // IsVarLen=1:VarLenCategory=length:VarLenElem=nodename
  SL_Bus_ROSVariableLengthArrayInfo nodename_SL_Info;

  // Int64Type=uint64
  real_T seqctr;

  // MsgType=builtin_interfaces/Time
  SL_Bus_builtin_interfaces_Time time;
};

#endif

#ifndef DEFINED_TYPEDEF_FOR_SL_Bus_mbsafemsgs_CheckpointSequence_
#define DEFINED_TYPEDEF_FOR_SL_Bus_mbsafemsgs_CheckpointSequence_

// MsgType=mbsafemsgs/CheckpointSequence
struct SL_Bus_mbsafemsgs_CheckpointSequence
{
  // MsgType=mbsafemsgs/Checkpoint:IsVarLen=1:VarLenCategory=data:VarLenElem=cpseq_SL_Info 
  SL_Bus_mbsafemsgs_Checkpoint cpseq[23];

  // IsVarLen=1:VarLenCategory=length:VarLenElem=cpseq
  SL_Bus_ROSVariableLengthArrayInfo cpseq_SL_Info;

  // Int64Type=uint64
  real_T cur_cpid;
  boolean_T health;
};

#endif

#ifndef DEFINED_TYPEDEF_FOR_SL_Bus_mbmadmsgs_CarInputs_
#define DEFINED_TYPEDEF_FOR_SL_Bus_mbmadmsgs_CarInputs_

// MsgType=mbmadmsgs/CarInputs
struct SL_Bus_mbmadmsgs_CarInputs
{
  // MsgType=mbsafemsgs/CheckpointSequence
  SL_Bus_mbsafemsgs_CheckpointSequence cpseq;
  uint8_T carid;
  uint8_T opmode;
  uint8_T cmd;
  real32_T pedals;
  real32_T steering;
};

#endif

#ifndef DEFINED_TYPEDEF_FOR_SL_Bus_mbmadmsgs_CarObs_
#define DEFINED_TYPEDEF_FOR_SL_Bus_mbmadmsgs_CarObs_

// MsgType=mbmadmsgs/CarObs
struct SL_Bus_mbmadmsgs_CarObs
{
  real32_T s[2];
  real32_T psi;
  real32_T beta;
  real32_T v;
  real32_T cxe;
  real32_T cx;
  real32_T cxd;
  real32_T cey;
  real32_T cepsi;
  real32_T ckappa;
  real32_T rey;
  real32_T ley;
  real32_T prob;
};

#endif

#ifndef DEFINED_TYPEDEF_FOR_SL_Bus_mbmadmsgs_CarObsList_
#define DEFINED_TYPEDEF_FOR_SL_Bus_mbmadmsgs_CarObsList_

// MsgType=mbmadmsgs/CarObsList
struct SL_Bus_mbmadmsgs_CarObsList
{
  // MsgType=mbsafemsgs/CheckpointSequence
  SL_Bus_mbsafemsgs_CheckpointSequence cpseq;

  // MsgType=mbmadmsgs/CarObs:IsVarLen=1:VarLenCategory=data:VarLenElem=list_SL_Info 
  SL_Bus_mbmadmsgs_CarObs list[4];

  // IsVarLen=1:VarLenCategory=length:VarLenElem=list
  SL_Bus_ROSVariableLengthArrayInfo list_SL_Info;
};

#endif

#ifndef DEFINED_TYPEDEF_FOR_SL_Bus_mbmadmsgs_DriveManeuver_
#define DEFINED_TYPEDEF_FOR_SL_Bus_mbmadmsgs_DriveManeuver_

// MsgType=mbmadmsgs/DriveManeuver
struct SL_Bus_mbmadmsgs_DriveManeuver
{
  // MsgType=mbsafemsgs/CheckpointSequence
  SL_Bus_mbsafemsgs_CheckpointSequence cpseq;
  uint8_T carid;

  // IsVarLen=1:VarLenCategory=data:VarLenElem=breaks_SL_Info
  real32_T breaks[200];

  // IsVarLen=1:VarLenCategory=length:VarLenElem=breaks
  SL_Bus_ROSVariableLengthArrayInfo breaks_SL_Info;

  // IsVarLen=1:VarLenCategory=data:VarLenElem=segments_SL_Info
  uint32_T segments[200];

  // IsVarLen=1:VarLenCategory=length:VarLenElem=segments
  SL_Bus_ROSVariableLengthArrayInfo segments_SL_Info;

  // IsVarLen=1:VarLenCategory=data:VarLenElem=s1_SL_Info
  real32_T s1[200];

  // IsVarLen=1:VarLenCategory=length:VarLenElem=s1
  SL_Bus_ROSVariableLengthArrayInfo s1_SL_Info;

  // IsVarLen=1:VarLenCategory=data:VarLenElem=s2_SL_Info
  real32_T s2[200];

  // IsVarLen=1:VarLenCategory=length:VarLenElem=s2
  SL_Bus_ROSVariableLengthArrayInfo s2_SL_Info;

  // IsVarLen=1:VarLenCategory=data:VarLenElem=spline_coefs1_SL_Info
  real32_T spline_coefs1[800];

  // IsVarLen=1:VarLenCategory=length:VarLenElem=spline_coefs1
  SL_Bus_ROSVariableLengthArrayInfo spline_coefs1_SL_Info;

  // IsVarLen=1:VarLenCategory=data:VarLenElem=spline_coefs2_SL_Info
  real32_T spline_coefs2[800];

  // IsVarLen=1:VarLenCategory=length:VarLenElem=spline_coefs2
  SL_Bus_ROSVariableLengthArrayInfo spline_coefs2_SL_Info;
  boolean_T periodic;
  real32_T vmax;
  uint8_T type;
  real32_T xref;
  uint32_T lapcount;
};

#endif

#ifndef DEFINED_TYPEDEF_FOR_DRIVEMANEUVER_
#define DEFINED_TYPEDEF_FOR_DRIVEMANEUVER_

struct DRIVEMANEUVER
{
  real32_T vmax;
  uint8_T type;
  real32_T xref;
  uint32_T lapCount;
  boolean_T disableLaneMonitor;
  boolean_T isnew;
  uint32_T breakslen;
  real32_T points[600];
  real32_T coefs[1600];
  uint32_T segments[200];
  boolean_T periodic;
  CHECKPOINTSEQUENCEMSG cpseq;
};

#endif

#ifndef DEFINED_TYPEDEF_FOR_CAROBS_
#define DEFINED_TYPEDEF_FOR_CAROBS_

struct CAROBS
{
  real32_T s[2];
  real32_T psi;
  real32_T beta;
  real32_T v;
  real32_T cxe;
  real32_T cx;
  real32_T cxd;
  real32_T cey;
  real32_T cepsi;
  real32_T ckappa;
  real32_T rey;
  real32_T ley;
  real32_T prob;
};

#endif

#ifndef DEFINED_TYPEDEF_FOR_CARINPUTS_
#define DEFINED_TYPEDEF_FOR_CARINPUTS_

struct CARINPUTS
{
  uint8_T cmd;
  real32_T pedals;
  real32_T steering;
  CHECKPOINTSEQUENCEMSG cpseq;
};

#endif

#ifndef DEFINED_TYPEDEF_FOR_VARIANT_COM_TYPE_
#define DEFINED_TYPEDEF_FOR_VARIANT_COM_TYPE_

typedef enum {
  MSG = 1,                             // Default value
  ROS2
} VARIANT_COM_TYPE;

#endif

#ifndef struct_e_robotics_slcore_internal_bl_T
#define struct_e_robotics_slcore_internal_bl_T

struct e_robotics_slcore_internal_bl_T
{
  int32_T __dummy;
};

#endif                                // struct_e_robotics_slcore_internal_bl_T

#ifndef struct_ros_slros2_internal_block_Get_T
#define struct_ros_slros2_internal_block_Get_T

struct ros_slros2_internal_block_Get_T
{
  boolean_T matlabCodegenIsDeleted;
  int32_T isInitialized;
  boolean_T isSetupComplete;
  e_robotics_slcore_internal_bl_T SampleTimeHandler;
};

#endif                                // struct_ros_slros2_internal_block_Get_T

// Custom Type definition for MATLAB Function: '<S11>/PolicyWrapper'
#ifndef struct_cell_wrap_11_c46_race_obsacti_T
#define struct_cell_wrap_11_c46_race_obsacti_T

struct cell_wrap_11_c46_race_obsacti_T
{
  real32_T f1[2];
};

#endif                                // struct_cell_wrap_11_c46_race_obsacti_T

#ifndef struct_cell_wrap_12_c46_race_obsacti_T
#define struct_cell_wrap_12_c46_race_obsacti_T

struct cell_wrap_12_c46_race_obsacti_T
{
  boolean_T f1[2];
};

#endif                                // struct_cell_wrap_12_c46_race_obsacti_T

#ifndef struct_cell_wrap_15_c46_race_obsacti_T
#define struct_cell_wrap_15_c46_race_obsacti_T

struct cell_wrap_15_c46_race_obsacti_T
{
  real32_T f1[19];
};

#endif                                // struct_cell_wrap_15_c46_race_obsacti_T

#ifndef struct_rl_codegen_model_DLNetworkMod_T
#define struct_rl_codegen_model_DLNetworkMod_T

struct rl_codegen_model_DLNetworkMod_T
{
  boolean_T matlabCodegenIsDeleted;
  int32_T isInitialized;
  boolean_T isSetupComplete;
};

#endif                                // struct_rl_codegen_model_DLNetworkMod_T

// Custom Type definition for MATLABSystem: '<S37>/SourceBlock'
#include "rmw/qos_profiles.h"
#ifndef struct_sJ4ih70VmKcvCeguWN0mNVF
#define struct_sJ4ih70VmKcvCeguWN0mNVF

struct sJ4ih70VmKcvCeguWN0mNVF
{
  real_T sec;
  real_T nsec;
};

#endif                                 // struct_sJ4ih70VmKcvCeguWN0mNVF

#ifndef struct_ros_slros2_internal_block_Pub_T
#define struct_ros_slros2_internal_block_Pub_T

struct ros_slros2_internal_block_Pub_T
{
  boolean_T matlabCodegenIsDeleted;
  int32_T isInitialized;
  boolean_T isSetupComplete;
  boolean_T QOSAvoidROSNamespaceConventions;
};

#endif                                // struct_ros_slros2_internal_block_Pub_T

#ifndef struct_ros_slros2_internal_block_Sub_T
#define struct_ros_slros2_internal_block_Sub_T

struct ros_slros2_internal_block_Sub_T
{
  boolean_T matlabCodegenIsDeleted;
  int32_T isInitialized;
  boolean_T isSetupComplete;
  boolean_T QOSAvoidROSNamespaceConventions;
};

#endif                                // struct_ros_slros2_internal_block_Sub_T

// Custom Type definition for MATLAB Function: '<S11>/PolicyWrapper'
#ifndef struct_c_rl_codegen_policy_internal__T
#define struct_c_rl_codegen_policy_internal__T

struct c_rl_codegen_policy_internal__T
{
  cell_wrap_11_c46_race_obsacti_T Scale_;
  cell_wrap_11_c46_race_obsacti_T Bias_;
  cell_wrap_12_c46_race_obsacti_T UpperBoundedIdx_;
  cell_wrap_12_c46_race_obsacti_T LowerBoundedIdx_;
};

#endif                                // struct_c_rl_codegen_policy_internal__T

#ifndef struct_c_rl_codegen_policy_rlContinu_T
#define struct_c_rl_codegen_policy_rlContinu_T

struct c_rl_codegen_policy_rlContinu_T
{
  boolean_T matlabCodegenIsDeleted;
  int32_T isInitialized;
  boolean_T isSetupComplete;
  rl_codegen_model_DLNetworkMod_T *Model_;
  boolean_T UseMaxLikelihoodAction_;
  c_rl_codegen_policy_internal__T ActionBounder_;
};

#endif                                // struct_c_rl_codegen_policy_rlContinu_T

// Parameters (default storage)
typedef struct P_c46_race_obsaction_T_ P_c46_race_obsaction_T;

// Forward declaration for rtModel
typedef struct tag_RTM_c46_race_obsaction_T RT_MODEL_c46_race_obsaction_T;

#endif                                 // c46_race_obsaction_types_h_

//
// File trailer for generated code.
//
// [EOF]
//
