//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: v01_ft.h
//
// Code generated for Simulink model 'v01_ft'.
//
// Model version                  : 4.2
// Simulink Coder version         : 9.9 (R2023a) 19-Nov-2022
// C/C++ source code generated on : Wed Aug  9 11:14:01 2023
//
// Target selection: ert.tlc
// Embedded hardware selection: Intel->x86-64 (Linux 64)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#ifndef RTW_HEADER_v01_ft_h_
#define RTW_HEADER_v01_ft_h_
#include "rtwtypes.h"
#include "slros2_initialize.h"
#include "v01_ft_types.h"

// Macros for accessing real-time model data structure
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

// Block signals (default storage)
struct B_v01_ft_T {
  SL_Bus_mbmadmsgs_CarOutputsList BusAssignment;// '<S3>/Bus Assignment'
  SL_Bus_mbmadmsgs_CarOutputs In1;     // '<S7>/In1'
  SL_Bus_mbmadmsgs_CarOutputs In1_n;   // '<S5>/In1'
};

// Block states (default storage) for system '<Root>'
struct DW_v01_ft_T {
  ros_slros2_internal_block_Sub_T obj; // '<S6>/SourceBlock'
  ros_slros2_internal_block_Sub_T obj_c;// '<S4>/SourceBlock'
  ros_slros2_internal_block_Pub_T obj_d;// '<S12>/SinkBlock'
  ros_slros2_internal_block_Pub_T obj_l;// '<S11>/SinkBlock'
};

// External outputs (root outports fed by signals with default storage)
struct ExtY_v01_ft_T {
  boolean_T default_a;                 // '<Root>/default'
};

// Parameters (default storage)
struct P_v01_ft_T_ {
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
struct tag_RTM_v01_ft_T {
  const char_T * volatile errorStatus;
};

// Class declaration for model v01_ft
class v01_ft final
{
  // public data and function members
 public:
  // Copy Constructor
  v01_ft(v01_ft const&) = delete;

  // Assignment Operator
  v01_ft& operator= (v01_ft const&) & = delete;

  // Move Constructor
  v01_ft(v01_ft &&) = delete;

  // Move Assignment Operator
  v01_ft& operator= (v01_ft &&) = delete;

  // Real-Time Model get method
  RT_MODEL_v01_ft_T * getRTM();

  // Root outports get method
  const ExtY_v01_ft_T &getExternalOutputs() const
  {
    return v01_ft_Y;
  }

  // model initialize function
  void initialize();

  // model step function
  void step();

  // model terminate function
  void terminate();

  // Constructor
  v01_ft();

  // Destructor
  ~v01_ft();

  // private data and function members
 private:
  // External outputs
  ExtY_v01_ft_T v01_ft_Y;

  // Block signals
  B_v01_ft_T v01_ft_B;

  // Block states
  DW_v01_ft_T v01_ft_DW;

  // Tunable parameters
  static P_v01_ft_T v01_ft_P;

  // private member function(s) for subsystem '<Root>'
  void v01_ft_SystemCore_setup(ros_slros2_internal_block_Sub_T *obj);
  void v01_ft_SystemCore_setup_n(ros_slros2_internal_block_Sub_T *obj);
  void v01_ft_SystemCore_setup_n1(ros_slros2_internal_block_Pub_T *obj);
  void v01_ft_SystemCore_setup_n1o(ros_slros2_internal_block_Pub_T *obj);

  // Real-Time Model
  RT_MODEL_v01_ft_T v01_ft_M;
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
//  '<Root>' : 'v01_ft'
//  '<S1>'   : 'v01_ft/caroutputs car0 msg'
//  '<S2>'   : 'v01_ft/caroutputs car1 msg'
//  '<S3>'   : 'v01_ft/caroutsputslist msg'
//  '<S4>'   : 'v01_ft/caroutputs car0 msg/Subscribe'
//  '<S5>'   : 'v01_ft/caroutputs car0 msg/Subscribe/Enabled Subsystem'
//  '<S6>'   : 'v01_ft/caroutputs car1 msg/Subscribe'
//  '<S7>'   : 'v01_ft/caroutputs car1 msg/Subscribe/Enabled Subsystem'
//  '<S8>'   : 'v01_ft/caroutsputslist msg/Blank Message'
//  '<S9>'   : 'v01_ft/caroutsputslist msg/Blank Message1'
//  '<S10>'  : 'v01_ft/caroutsputslist msg/Blank Message2'
//  '<S11>'  : 'v01_ft/caroutsputslist msg/Publish'
//  '<S12>'  : 'v01_ft/caroutsputslist msg/Publish1'

#endif                                 // RTW_HEADER_v01_ft_h_

//
// File trailer for generated code.
//
// [EOF]
//
