//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: CheckpointMsg.h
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
#ifndef RTW_HEADER_CheckpointMsg_h_
#define RTW_HEADER_CheckpointMsg_h_
#include "rtwtypes.h"
#include "TimeMsg.h"

struct CHECKPOINTMSG
{
  uint64_T seqctr;
  uint64_T cpId;
  TIMEMSG time;
};

#endif                                 // RTW_HEADER_CheckpointMsg_h_

//
// File trailer for generated code.
//
// [EOF]
//
