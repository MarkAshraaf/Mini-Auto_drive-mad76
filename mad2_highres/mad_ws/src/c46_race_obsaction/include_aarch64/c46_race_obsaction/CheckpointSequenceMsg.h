//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: CheckpointSequenceMsg.h
//
// Code generated for Simulink model 'c46_race_obsaction'.
//
// Model version                  : 8.37
// Simulink Coder version         : 25.1 (R2025a) 21-Nov-2024
// C/C++ source code generated on : Mon Oct 27 08:32:50 2025
//
// Target selection: ert.tlc
// Embedded hardware selection: ARM Compatible->ARM Cortex-A (64-bit)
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
