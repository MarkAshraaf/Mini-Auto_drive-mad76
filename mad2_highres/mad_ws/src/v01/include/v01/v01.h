//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: v01.h
//
// Code generated for Simulink model 'v01'.
//
// Model version                  : 5.2
// Simulink Coder version         : 23.2 (R2023b) 01-Aug-2023
// C/C++ source code generated on : Sun Feb 11 11:00:05 2024
//
// Target selection: ert.tlc
// Embedded hardware selection: Intel->x86-64 (Linux 64)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#ifndef RTW_HEADER_v01_h_
#define RTW_HEADER_v01_h_
#include "rtwtypes.h"
#include "slros2_initialize.h"
#include "v01_types.h"

// Macros for accessing real-time model data structure
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

// Block signals (default storage)
struct B_v01_T {
  SL_Bus_mbmadmsgs_CarOutputsList BusAssignment;// '<S3>/Bus Assignment'
  SL_Bus_mbmadmsgs_CarOutputs In1;     // '<S7>/In1'
  SL_Bus_mbmadmsgs_CarOutputs In1_n;   // '<S5>/In1'
};

// Block states (default storage) for system '<Root>'
struct DW_v01_T {
  ros_slros2_internal_block_Sub_T obj; // '<S6>/SourceBlock'
  ros_slros2_internal_block_Sub_T obj_c;// '<S4>/SourceBlock'
  ros_slros2_internal_block_Pub_T obj_l;// '<S11>/SinkBlock'
};

// External outputs (root outports fed by signals with default storage)
struct ExtY_v01_T {
  boolean_T default_a;                 // '<Root>/default'
};

// Parameters (default storage)
struct P_v01_T_ {
  uint32_T P_car_cnt;                  // Variable: P_car_cnt
                                          //  Referenced by: '<S3>/Constant2'

  SL_Bus_mbmadmsgs_CarOutputsList Constant_Value;// Computed Parameter: Constant_Value
                                                    //  Referenced by: '<S8>/Constant'

  SL_Bus_mbmadmsgs_CarOutputs Out1_Y0; // Computed Parameter: Out1_Y0
                                          //  Referenced by: '<S5>/Out1'

  SL_Bus_mbmadmsgs_CarOutputs Out1_Y0_c;// Computed Parameter: Out1_Y0_c
                                           //  Referenced by: '<S7>/Out1'

  SL_Bus_mbmadmsgs_CarOutputs Constant_Value_p;// Computed Parameter: Constant_Value_p
                                                  //  Referenced by: '<S4>/Constant'

  SL_Bus_mbmadmsgs_CarOutputs Constant_Value_l;// Computed Parameter: Constant_Value_l
                                                  //  Referenced by: '<S6>/Constant'

  SL_Bus_mbmadmsgs_CarOutputs Constant_Value_e;// Computed Parameter: Constant_Value_e
                                                  //  Referenced by: '<S9>/Constant'

  SL_Bus_mbmadmsgs_CarOutputs Constant_Value_c;// Computed Parameter: Constant_Value_c
                                                  //  Referenced by: '<S10>/Constant'

  boolean_T Constant_Value_b;          // Expression: true
                                          //  Referenced by: '<Root>/Constant'

  uint8_T Constant_Value_pf;           // Expression: uint8(0)
                                          //  Referenced by: '<S3>/Constant'

  uint8_T Constant1_Value;             // Expression: uint8(1)
                                          //  Referenced by: '<S3>/Constant1'

};

// Real-time Model Data Structure
struct tag_RTM_v01_T {
  const char_T * volatile errorStatus;
};

// Class declaration for model v01
class v01 final
{
  // public data and function members
 public:
  // Copy Constructor
  v01(v01 const&) = delete;

  // Assignment Operator
  v01& operator= (v01 const&) & = delete;

  // Move Constructor
  v01(v01 &&) = delete;

  // Move Assignment Operator
  v01& operator= (v01 &&) = delete;

  // Real-Time Model get method
  RT_MODEL_v01_T * getRTM();

  // Root outports get method
  const ExtY_v01_T &getExternalOutputs() const
  {
    return v01_Y;
  }

  // model initialize function
  void initialize();

  // model step function
  void step();

  // model terminate function
  void terminate();

  // Constructor
  v01();

  // Destructor
  ~v01();

  // private data and function members
 private:
  // External outputs
  ExtY_v01_T v01_Y;

  // Block signals
  B_v01_T v01_B;

  // Block states
  DW_v01_T v01_DW;

  // Tunable parameters
  static P_v01_T v01_P;

  // private member function(s) for subsystem '<Root>'
  void v01_SystemCore_setup(ros_slros2_internal_block_Sub_T *obj);
  void v01_SystemCore_setup_p(ros_slros2_internal_block_Sub_T *obj);
  void v01_SystemCore_setup_pi(ros_slros2_internal_block_Pub_T *obj);

  // Real-Time Model
  RT_MODEL_v01_T v01_M;
};

extern volatile boolean_T stopRequested;
extern volatile boolean_T runModel;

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
//  '<Root>' : 'v01'
//  '<S1>'   : 'v01/caroutputs car0 msg'
//  '<S2>'   : 'v01/caroutputs car1 msg'
//  '<S3>'   : 'v01/caroutsputslist msg'
//  '<S4>'   : 'v01/caroutputs car0 msg/Subscribe'
//  '<S5>'   : 'v01/caroutputs car0 msg/Subscribe/Enabled Subsystem'
//  '<S6>'   : 'v01/caroutputs car1 msg/Subscribe'
//  '<S7>'   : 'v01/caroutputs car1 msg/Subscribe/Enabled Subsystem'
//  '<S8>'   : 'v01/caroutsputslist msg/Blank Message'
//  '<S9>'   : 'v01/caroutsputslist msg/Blank Message1'
//  '<S10>'  : 'v01/caroutsputslist msg/Blank Message2'
//  '<S11>'  : 'v01/caroutsputslist msg/Publish'

#endif                                 // RTW_HEADER_v01_h_

//
// File trailer for generated code.
//
// [EOF]
//
