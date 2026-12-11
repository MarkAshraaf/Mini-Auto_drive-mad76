//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: CheckpointSequenceMsg.h
//
// Code generated for Simulink model 'c11_car0'.
//
// Model version                  : 6.27
// Simulink Coder version         : 24.1 (R2024a) 19-Nov-2023
// C/C++ source code generated on : Thu May  9 12:21:38 2024
//
// Target selection: ert.tlc
// Embedded hardware selection: Intel->x86-64 (Linux 64)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#ifndef CheckpointSequenceMsg_h_
#define CheckpointSequenceMsg_h_
#include "CheckpointMsg.h"
#include "rtwtypes.h"

struct CHECKPOINTSEQUENCEMSG
{
  CHECKPOINTMSG cpseq[23];
  boolean_T health;
};

#endif                                 // CheckpointSequenceMsg_h_

//
// File trailer for generated code.
//
// [EOF]
//
