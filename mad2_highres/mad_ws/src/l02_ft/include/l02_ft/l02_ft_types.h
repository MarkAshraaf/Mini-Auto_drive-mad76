//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: l02_ft_types.h
//
// Code generated for Simulink model 'l02_ft'.
//
// Model version                  : 4.4
// Simulink Coder version         : 9.9 (R2023a) 19-Nov-2022
// C/C++ source code generated on : Wed Aug  9 11:14:27 2023
//
// Target selection: ert.tlc
// Embedded hardware selection: Intel->x86-64 (Linux 64)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#ifndef RTW_HEADER_l02_ft_types_h_
#define RTW_HEADER_l02_ft_types_h_
#include "rtwtypes.h"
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
  // PrimitiveROSType=string:IsVarLen=1:VarLenCategory=data:VarLenElem=nodename_SL_Info:TruncateAction=warn 
  uint8_T nodename[128];

  // IsVarLen=1:VarLenCategory=length:VarLenElem=nodename
  SL_Bus_ROSVariableLengthArrayInfo nodename_SL_Info;
  uint64_T seqctr;

  // MsgType=builtin_interfaces/Time
  SL_Bus_builtin_interfaces_Time time;
};

#endif

#ifndef DEFINED_TYPEDEF_FOR_SL_Bus_mbsafemsgs_CheckpointSequence_
#define DEFINED_TYPEDEF_FOR_SL_Bus_mbsafemsgs_CheckpointSequence_

// MsgType=mbsafemsgs/CheckpointSequence
struct SL_Bus_mbsafemsgs_CheckpointSequence
{
  // MsgType=mbsafemsgs/Checkpoint:IsVarLen=1:VarLenCategory=data:VarLenElem=cpseq_SL_Info:TruncateAction=warn 
  SL_Bus_mbsafemsgs_Checkpoint cpseq[6];

  // IsVarLen=1:VarLenCategory=length:VarLenElem=cpseq
  SL_Bus_ROSVariableLengthArrayInfo cpseq_SL_Info;
  uint64_T cur_cpid;
  boolean_T health;
};

#endif

#ifndef DEFINED_TYPEDEF_FOR_SL_Bus_mbmadmsgs_CarOutputsExt_
#define DEFINED_TYPEDEF_FOR_SL_Bus_mbmadmsgs_CarOutputsExt_

// MsgType=mbmadmsgs/CarOutputsExt
struct SL_Bus_mbmadmsgs_CarOutputsExt
{
  // MsgType=builtin_interfaces/Time
  SL_Bus_builtin_interfaces_Time time;
  uint8_T carid;
  real32_T s[2];
  real32_T psi;
  real32_T beta;
  real32_T v;
  real32_T x;
  real32_T prob;
};

#endif

#ifndef DEFINED_TYPEDEF_FOR_SL_Bus_mbmadmsgs_CarOutputsExtList_
#define DEFINED_TYPEDEF_FOR_SL_Bus_mbmadmsgs_CarOutputsExtList_

// MsgType=mbmadmsgs/CarOutputsExtList
struct SL_Bus_mbmadmsgs_CarOutputsExtList
{
  // MsgType=mbsafemsgs/CheckpointSequence
  SL_Bus_mbsafemsgs_CheckpointSequence cpseq;

  // MsgType=mbmadmsgs/CarOutputsExt:IsVarLen=1:VarLenCategory=data:VarLenElem=list_SL_Info:TruncateAction=warn 
  SL_Bus_mbmadmsgs_CarOutputsExt list[2];

  // IsVarLen=1:VarLenCategory=length:VarLenElem=list
  SL_Bus_ROSVariableLengthArrayInfo list_SL_Info;
};

#endif

#ifndef DEFINED_TYPEDEF_FOR_SL_Bus_mbmadmsgs_CarOutputs_
#define DEFINED_TYPEDEF_FOR_SL_Bus_mbmadmsgs_CarOutputs_

// MsgType=mbmadmsgs/CarOutputs
struct SL_Bus_mbmadmsgs_CarOutputs
{
  uint8_T carid;
  real32_T s[2];
  real32_T psi;
  real32_T prob;
};

#endif

#ifndef DEFINED_TYPEDEF_FOR_SL_Bus_mbmadmsgs_CarOutputsList_
#define DEFINED_TYPEDEF_FOR_SL_Bus_mbmadmsgs_CarOutputsList_

// MsgType=mbmadmsgs/CarOutputsList
struct SL_Bus_mbmadmsgs_CarOutputsList
{
  // MsgType=mbsafemsgs/CheckpointSequence
  SL_Bus_mbsafemsgs_CheckpointSequence cpseq;

  // MsgType=mbmadmsgs/CarOutputs:IsVarLen=1:VarLenCategory=data:VarLenElem=list_SL_Info:TruncateAction=warn 
  SL_Bus_mbmadmsgs_CarOutputs list[2];

  // IsVarLen=1:VarLenCategory=length:VarLenElem=list
  SL_Bus_ROSVariableLengthArrayInfo list_SL_Info;

  // PrimitiveROSType=string:IsVarLen=1:VarLenCategory=data:VarLenElem=source_SL_Info:TruncateAction=warn 
  uint8_T source[128];

  // IsVarLen=1:VarLenCategory=length:VarLenElem=source
  SL_Bus_ROSVariableLengthArrayInfo source_SL_Info;
};

#endif

#ifndef DEFINED_TYPEDEF_FOR_CAROUTPUTS_
#define DEFINED_TYPEDEF_FOR_CAROUTPUTS_

struct CAROUTPUTS
{
  real32_T s[2];
  real32_T psi;
};

#endif

#ifndef DEFINED_TYPEDEF_FOR_CAROUTPUTSEXT_
#define DEFINED_TYPEDEF_FOR_CAROUTPUTSEXT_

struct CAROUTPUTSEXT
{
  real32_T s[2];
  real32_T psi;
  real32_T beta;
  real32_T v;
  real32_T x;
  uint8_T time;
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

// Custom Type definition for MATLABSystem: '<S18>/SourceBlock'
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
typedef struct P_l02_ft_T_ P_l02_ft_T;

// Forward declaration for rtModel
typedef struct tag_RTM_l02_ft_T RT_MODEL_l02_ft_T;

#endif                                 // RTW_HEADER_l02_ft_types_h_

//
// File trailer for generated code.
//
// [EOF]
//
