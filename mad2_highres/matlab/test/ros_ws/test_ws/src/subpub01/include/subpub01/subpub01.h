//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: subpub01.h
//
// Code generated for Simulink model 'subpub01'.
//
// Model version                  : 1.34
// Simulink Coder version         : 9.8 (R2022b) 13-May-2022
// C/C++ source code generated on : Wed Nov 16 15:02:18 2022
//
// Target selection: ert.tlc
// Embedded hardware selection: Intel->x86-64 (Linux 64)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#ifndef RTW_HEADER_subpub01_h_
#define RTW_HEADER_subpub01_h_
#include <time.h>
#include <cstdlib>
#include "rtwtypes.h"
#include "mbsafe-tp.hpp"
#include "slros2_initialize.h"
#include "subpub01_types.h"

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
struct B_subpub01_T {
  SL_Bus_mbsafemsgs_Checkpoint BusAssignment;// '<Root>/Bus Assignment'
  uint64_T seqctr;                     // '<S3>/Data Type Conversion'
  uint64_T cpId;                       // '<S3>/Data Type Conversion1'
  uint32_T uint32Array[8];             // '<S4>/MATLAB Function'
  int32_T mbrt_gettime_ext[2];         // '<S3>/mbrt_gettime_ext'
};

// Block states (default storage) for system '<Root>'
struct DW_subpub01_T {
  ros_slros2_internal_block_Pub_T obj; // '<S2>/SinkBlock'
  real_T UnitDelay_DSTATE;             // '<S3>/Unit Delay'
};

// Parameters (default storage)
struct P_subpub01_T_ {
  real_T mbrt_gettime_ext_P_cp_id;   // Mask Parameter: mbrt_gettime_ext_P_cp_id
                                        //  Referenced by: '<S3>/Constant'

  SL_Bus_mbsafemsgs_Checkpoint Constant_Value;// Computed Parameter: Constant_Value
                                                 //  Referenced by: '<S1>/Constant'

  real_T UnitDelay_InitialCondition;
                               // Computed Parameter: UnitDelay_InitialCondition
                                  //  Referenced by: '<S3>/Unit Delay'

  real_T Bias_Bias;                    // Expression: 1
                                          //  Referenced by: '<S3>/Bias'

  uint32_T default_Value;              // Computed Parameter: default_Value
                                          //  Referenced by: '<S4>/default'

};

// Real-time Model Data Structure
struct tag_RTM_subpub01_T {
  const char_T * volatile errorStatus;
};

// Class declaration for model subpub01
class subpub01
{
  // public data and function members
 public:
  // Real-Time Model get method
  RT_MODEL_subpub01_T * getRTM();

  // model initialize function
  void initialize();

  // model step function
  void step();

  // model terminate function
  void terminate();

  // Constructor
  subpub01();

  // Destructor
  ~subpub01();

  // private data and function members
 private:
  // Block signals
  B_subpub01_T subpub01_B;

  // Block states
  DW_subpub01_T subpub01_DW;

  // Tunable parameters
  static P_subpub01_T subpub01_P;

  // private member function(s) for subsystem '<Root>'
  void subpub01_SystemCore_setup(ros_slros2_internal_block_Pub_T *obj);

  // Real-Time Model
  RT_MODEL_subpub01_T subpub01_M;
};

extern volatile boolean_T stopRequested;
extern volatile boolean_T runModel;

//-
//  These blocks were eliminated from the model due to optimizations:
//
//  Block '<Root>/Constant' : Unused code path elimination
//  Block '<S3>/Data Type Conversion2' : Eliminate redundant data type conversion
//  Block '<S3>/Data Type Conversion3' : Eliminate redundant data type conversion
//  Block '<S3>/Data Type Conversion4' : Eliminate redundant data type conversion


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
//  '<Root>' : 'subpub01'
//  '<S1>'   : 'subpub01/Blank Message'
//  '<S2>'   : 'subpub01/Publish1'
//  '<S3>'   : 'subpub01/mbrt_gettime_ext'
//  '<S4>'   : 'subpub01/mbrt_gettime_ext/Subsystem'
//  '<S5>'   : 'subpub01/mbrt_gettime_ext/Subsystem/MATLAB Function'

#endif                                 // RTW_HEADER_subpub01_h_

//
// File trailer for generated code.
//
// [EOF]
//
