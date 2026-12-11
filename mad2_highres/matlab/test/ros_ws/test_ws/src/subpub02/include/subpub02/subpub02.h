//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: subpub02.h
//
// Code generated for Simulink model 'subpub02'.
//
// Model version                  : 1.42
// Simulink Coder version         : 9.8 (R2022b) 13-May-2022
// C/C++ source code generated on : Thu Nov 17 09:14:06 2022
//
// Target selection: ert.tlc
// Embedded hardware selection: Intel->x86-64 (Linux 64)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#ifndef RTW_HEADER_subpub02_h_
#define RTW_HEADER_subpub02_h_
#include <time.h>
#include <cstdlib>
#include "rtwtypes.h"
#include "mbsafe-tp.hpp"
#include "slros2_initialize.h"
#include "subpub02_types.h"

extern "C"
{

#include "rtGetInf.h"

}

extern "C"
{

#include "rt_nonfinite.h"

}

#include <stddef.h>

// Macros for accessing real-time model data structure
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

// Block signals (default storage)
struct B_subpub02_T {
  SL_Bus_mbsafemsgs_Checkpoint In1;    // '<S5>/In1'
  SL_Bus_mbsafemsgs_Checkpoint BusAssignment;// '<Root>/Bus Assignment'
  uint64_T seqctr;                     // '<S4>/Data Type Conversion'
  uint64_T cpId;                       // '<S4>/Data Type Conversion1'
  uint32_T uint32Array[8];             // '<S6>/MATLAB Function'
  int32_T mbrt_gettime_ext[2];         // '<S4>/mbrt_gettime_ext'
};

// Block states (default storage) for system '<Root>'
struct DW_subpub02_T {
  ros_slros2_internal_block_Pub_T obj; // '<S2>/SinkBlock'
  ros_slros2_internal_block_Sub_T obj_g;// '<S3>/SourceBlock'
};

// Parameters (default storage)
struct P_subpub02_T_ {
  real_T mbrt_gettime_ext_P_cp_id;   // Mask Parameter: mbrt_gettime_ext_P_cp_id
                                        //  Referenced by: '<S4>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Out1_Y0;// Computed Parameter: Out1_Y0
                                          //  Referenced by: '<S5>/Out1'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value;// Computed Parameter: Constant_Value
                                                 //  Referenced by: '<S3>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value_l;// Computed Parameter: Constant_Value_l
                                                   //  Referenced by: '<S1>/Constant'

  uint32_T default_Value;              // Computed Parameter: default_Value
                                          //  Referenced by: '<S6>/default'

};

// Real-time Model Data Structure
struct tag_RTM_subpub02_T {
  const char_T * volatile errorStatus;
};

// Class declaration for model subpub02
class subpub02
{
  // public data and function members
 public:
  // Real-Time Model get method
  RT_MODEL_subpub02_T * getRTM();

  // model initialize function
  void initialize();

  // model step function
  void step();

  // model terminate function
  void terminate();

  // Constructor
  subpub02();

  // Destructor
  ~subpub02();

  // private data and function members
 private:
  // Block signals
  B_subpub02_T subpub02_B;

  // Block states
  DW_subpub02_T subpub02_DW;

  // Tunable parameters
  static P_subpub02_T subpub02_P;

  // private member function(s) for subsystem '<Root>'
  void subpub02_SystemCore_setup_l(ros_slros2_internal_block_Sub_T *obj);
  void subpub02_SystemCore_setup(ros_slros2_internal_block_Pub_T *obj);

  // Real-Time Model
  RT_MODEL_subpub02_T subpub02_M;
};

extern volatile boolean_T stopRequested;
extern volatile boolean_T runModel;

//-
//  These blocks were eliminated from the model due to optimizations:
//
//  Block '<S4>/Data Type Conversion2' : Eliminate redundant data type conversion
//  Block '<S4>/Data Type Conversion3' : Eliminate redundant data type conversion
//  Block '<S4>/Data Type Conversion4' : Eliminate redundant data type conversion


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
//  '<Root>' : 'subpub02'
//  '<S1>'   : 'subpub02/Blank Message'
//  '<S2>'   : 'subpub02/Publish1'
//  '<S3>'   : 'subpub02/Subscribe'
//  '<S4>'   : 'subpub02/mbrt_gettime_ext'
//  '<S5>'   : 'subpub02/Subscribe/Enabled Subsystem'
//  '<S6>'   : 'subpub02/mbrt_gettime_ext/Subsystem'
//  '<S7>'   : 'subpub02/mbrt_gettime_ext/Subsystem/MATLAB Function'

#endif                                 // RTW_HEADER_subpub02_h_

//
// File trailer for generated code.
//
// [EOF]
//
