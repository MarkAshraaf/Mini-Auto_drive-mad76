//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: c07_car0_types.h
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
#ifndef c07_car0_types_h_
#define c07_car0_types_h_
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

  // MsgType=mbmadmsgs/CarOutputsExt:IsVarLen=1:VarLenCategory=data:VarLenElem=list_SL_Info 
  SL_Bus_mbmadmsgs_CarOutputsExt list[2];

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

#ifndef DEFINED_TYPEDEF_FOR_CTRLREFERENCE_
#define DEFINED_TYPEDEF_FOR_CTRLREFERENCE_

struct CTRLREFERENCE
{
  real32_T s[2];
  real32_T psi;
  real32_T v;
};

#endif

#ifndef DEFINED_TYPEDEF_FOR_SPLINE_
#define DEFINED_TYPEDEF_FOR_SPLINE_

struct SPLINE
{
  uint32_T breakslen;
  real32_T points[600];
  real32_T coefs[1600];
  uint32_T segments[200];
  boolean_T periodic;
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

// Custom Type definition for MATLABSystem: '<S44>/SourceBlock'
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

// Parameters (default storage)
typedef struct P_c07_car0_T_ P_c07_car0_T;

// Forward declaration for rtModel
typedef struct tag_RTM_c07_car0_T RT_MODEL_c07_car0_T;

#endif                                 // c07_car0_types_h_

//
// File trailer for generated code.
//
// [EOF]
//
