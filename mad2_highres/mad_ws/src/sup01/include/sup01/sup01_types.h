//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: sup01_types.h
//
// Code generated for Simulink model 'sup01'.
//
// Model version                  : 3.156
// Simulink Coder version         : 9.8 (R2022b) 13-May-2022
// C/C++ source code generated on : Fri Feb 24 11:24:26 2023
//
// Target selection: ert.tlc
// Embedded hardware selection: ARM Compatible->ARM 64-bit (LP64)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#ifndef RTW_HEADER_sup01_types_h_
#define RTW_HEADER_sup01_types_h_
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
  SL_Bus_mbsafemsgs_Checkpoint cpseq[6];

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

enum class VARIANT_COM_TYPE
  : int32_T {
  MSG = 1,                             // Default value
  ROS2
};

#endif

#ifndef DEFINED_TYPEDEF_FOR_struct_MnRLpxpdLiSokPxkw0gGLF_
#define DEFINED_TYPEDEF_FOR_struct_MnRLpxpdLiSokPxkw0gGLF_

struct struct_MnRLpxpdLiSokPxkw0gGLF
{
  real_T cp1;
  real_T cp2;
  real_T cp3;
};

#endif

#ifndef DEFINED_TYPEDEF_FOR_struct_wS9q9Wr25E6mtHsWVphSVB_
#define DEFINED_TYPEDEF_FOR_struct_wS9q9Wr25E6mtHsWVphSVB_

struct struct_wS9q9Wr25E6mtHsWVphSVB
{
  real_T P_max_timout;
  real_T P_Tsample;
  real_T P_health;
  real_T P_health_step;
};

#endif

#ifndef DEFINED_TYPEDEF_FOR_struct_ZfgFYxTos8mcKCjBHwCVUB_
#define DEFINED_TYPEDEF_FOR_struct_ZfgFYxTos8mcKCjBHwCVUB_

struct struct_ZfgFYxTos8mcKCjBHwCVUB
{
  struct_MnRLpxpdLiSokPxkw0gGLF c01;
  uint8_T channel;
  boolean_T initEn;
  struct_wS9q9Wr25E6mtHsWVphSVB sup01;
};

#endif

// Custom Type definition for MATLABSystem: '<S28>/SourceBlock'
#include "rmw/qos_profiles.h"
#include "rmw/types.h"
#include "rmw/types.h"
#include "rmw/types.h"
#ifndef struct_ros_slros2_internal_block_Pub_T
#define struct_ros_slros2_internal_block_Pub_T

struct ros_slros2_internal_block_Pub_T
{
  boolean_T matlabCodegenIsDeleted;
  int32_T isInitialized;
  boolean_T isSetupComplete;
};

#endif                                // struct_ros_slros2_internal_block_Pub_T

#ifndef struct_ros_slros2_internal_block_Sub_T
#define struct_ros_slros2_internal_block_Sub_T

struct ros_slros2_internal_block_Sub_T
{
  boolean_T matlabCodegenIsDeleted;
  int32_T isInitialized;
  boolean_T isSetupComplete;
};

#endif                                // struct_ros_slros2_internal_block_Sub_T

// Parameters (default storage)
typedef struct P_sup01_T_ P_sup01_T;

// Forward declaration for rtModel
typedef struct tag_RTM_sup01_T RT_MODEL_sup01_T;

#endif                                 // RTW_HEADER_sup01_types_h_

//
// File trailer for generated code.
//
// [EOF]
//
