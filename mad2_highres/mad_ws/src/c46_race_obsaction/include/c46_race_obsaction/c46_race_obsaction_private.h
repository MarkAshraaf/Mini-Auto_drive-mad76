//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: c46_race_obsaction_private.h
//
// Code generated for Simulink model 'c46_race_obsaction'.
//
// Model version                  : 8.37
// Simulink Coder version         : 25.1 (R2025a) 21-Nov-2024
// C/C++ source code generated on : Mon Oct 27 08:36:43 2025
//
// Target selection: ert.tlc
// Embedded hardware selection: Intel->x86-64 (Linux 64)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#ifndef c46_race_obsaction_private_h_
#define c46_race_obsaction_private_h_
#include "rtwtypes.h"
#include "c46_race_obsaction_types.h"
#include "c46_race_obsaction.h"
#define UINT32_ARRAY_LEN               8

extern void microKernel6317081626251557629(int32_T K, const real32_T *A, int32_T
  LDA, const real32_T *B, real32_T *C);
extern void microKernel7851750857151830742(int32_T K, const real32_T *A, int32_T
  LDA, const real32_T *B, real32_T *C);
extern void macroKernel5520182508240956105(int32_T M, int32_T K, int32_T N,
  const real32_T *A, int32_T LDA, const real32_T *B, int32_T LDB, real32_T *C,
  int32_T LDC);
extern void matrixMultiply5520182508240956105(int32_T M, int32_T K, int32_T N,
  int32_T blockSizeM, int32_T blockSizeK, int32_T blockSizeN, const real32_T *A,
  const real32_T *B, real32_T *C);
extern int32_T div_s32_floor(int32_T numerator, int32_T denominator);
extern int32_T div_nde_s32_floor(int32_T numerator, int32_T denominator);

#endif                                 // c46_race_obsaction_private_h_

//
// File trailer for generated code.
//
// [EOF]
//
