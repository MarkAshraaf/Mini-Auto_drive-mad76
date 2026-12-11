//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: subpub.h
//
// Code generated for Simulink model 'subpub'.
//
// Model version                  : 1.30
// Simulink Coder version         : 9.8 (R2022b) 13-May-2022
// C/C++ source code generated on : Wed Nov 16 10:33:27 2022
//
// Target selection: ert.tlc
// Embedded hardware selection: Intel->x86-64 (Linux 64)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#ifndef RTW_HEADER_subpub_h_
#define RTW_HEADER_subpub_h_
#include <time.h>
#include <cstdlib>
#include "rtwtypes.h"
#include "mbsafe-tp.hpp"
#include "slros2_initialize.h"
#include "subpub_types.h"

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
struct B_subpub_T {
  uint64_T DataTypeConversion;         // '<S5>/Data Type Conversion'
  uint64_T DataTypeConversion1;        // '<S5>/Data Type Conversion1'
  SL_Bus_std_msgs_Float32 In1;         // '<S6>/In1'
  uint32_T uint32Array[8];             // '<S7>/MATLAB Function'
  int32_T SFunction[2];                // '<S5>/S-Function'
};

// Block states (default storage) for system '<Root>'
struct DW_subpub_T {
  ros_slros2_internal_block_Pub_T obj; // '<S3>/SinkBlock'
  ros_slros2_internal_block_Pub_T obj_h;// '<S2>/SinkBlock'
  ros_slros2_internal_block_Sub_T obj_g;// '<S4>/SourceBlock'
  real_T UnitDelay_DSTATE;             // '<S5>/Unit Delay'
};

// Parameters (default storage)
struct P_subpub_T_ {
  SL_Bus_std_msgs_Bool Constant_Value; // Computed Parameter: Constant_Value
                                          //  Referenced by: '<S1>/Constant'

  SL_Bus_std_msgs_Float32 Out1_Y0;     // Computed Parameter: Out1_Y0
                                          //  Referenced by: '<S6>/Out1'

  SL_Bus_std_msgs_Float32 Constant_Value_h;// Computed Parameter: Constant_Value_h
                                              //  Referenced by: '<S4>/Constant'

  real_T UnitDelay_InitialCondition;
                               // Computed Parameter: UnitDelay_InitialCondition
                                  //  Referenced by: '<S5>/Unit Delay'

  real_T Bias_Bias;                    // Expression: 1
                                          //  Referenced by: '<S5>/Bias'

  real_T Constant_Value_i;             // Expression: 1
                                          //  Referenced by: '<Root>/Constant'

  uint32_T default_Value;              // Computed Parameter: default_Value
                                          //  Referenced by: '<S7>/default'

};

// Real-time Model Data Structure
struct tag_RTM_subpub_T {
  const char_T * volatile errorStatus;
};

// Class declaration for model subpub
class subpub
{
  // public data and function members
 public:
  // Real-Time Model get method
  RT_MODEL_subpub_T * getRTM();

  // model initialize function
  void initialize();

  // model step function
  void step();

  // model terminate function
  void terminate();

  // Constructor
  subpub();

  // Destructor
  ~subpub();

  // private data and function members
 private:
  // Block signals
  B_subpub_T subpub_B;

  // Block states
  DW_subpub_T subpub_DW;

  // Tunable parameters
  static P_subpub_T subpub_P;

  // private member function(s) for subsystem '<Root>'
  void subpub_SystemCore_setup_f0(ros_slros2_internal_block_Sub_T *obj);
  void subpub_SystemCore_setup(ros_slros2_internal_block_Pub_T *obj);
  void subpub_SystemCore_setup_f(ros_slros2_internal_block_Pub_T *obj);

  // Real-Time Model
  RT_MODEL_subpub_T subpub_M;
};

extern volatile boolean_T stopRequested;
extern volatile boolean_T runModel;

//-
//  These blocks were eliminated from the model due to optimizations:
//
//  Block '<S5>/Data Type Conversion2' : Eliminate redundant data type conversion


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
//  '<Root>' : 'subpub'
//  '<S1>'   : 'subpub/Blank Message'
//  '<S2>'   : 'subpub/Publish'
//  '<S3>'   : 'subpub/Publish1'
//  '<S4>'   : 'subpub/Subscribe'
//  '<S5>'   : 'subpub/mbrt_gettime_ext'
//  '<S6>'   : 'subpub/Subscribe/Enabled Subsystem'
//  '<S7>'   : 'subpub/mbrt_gettime_ext/Subsystem'
//  '<S8>'   : 'subpub/mbrt_gettime_ext/Subsystem/MATLAB Function'

#endif                                 // RTW_HEADER_subpub_h_

//
// File trailer for generated code.
//
// [EOF]
//
