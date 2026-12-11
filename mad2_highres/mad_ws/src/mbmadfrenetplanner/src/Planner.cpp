//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: Planner.cpp
//
// Code generated for Simulink model 'Planner'.
//
// Model version                  : 1.532
// Simulink Coder version         : 9.3 (R2020a) 18-Nov-2019
// C/C++ source code generated on : Fri Sep 25 13:52:58 2020
//
// Target selection: ert.tlc
// Embedded hardware selection: Intel->x86-64 (Linux 64)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#include "Planner.h"
#include "Planner_private.h"

// Exported block parameters
struct_QuZu2udJQRJfbu8RxOtQVE P_planner_config = {
  1.5,
  2.0,
  0.1,
  -0.2,
  0.2,
  0.05,
  1.0,
  2.0,
  0.1,
  -0.01,
  3.5,
  0.03,
  2.0,
  3.9951947426141592
} ;                                    // Variable: P_planner_config
                                          //  Referenced by: '<S1>/MATLAB Function'


real_T P_p_delta_max = 0.37664205258037625;// Variable: P_p_delta_max
                                              //  Referenced by:
                                              //    '<S1>/Gain'
                                              //    '<S1>/Angle Limiter'

real_T P_p_delta_min = -0.37664205258037625;// Variable: P_p_delta_min
                                               //  Referenced by: '<S1>/Angle Limiter'

real_T P_p_l = 0.099;                  // Variable: P_p_l
                                          //  Referenced by: '<S1>/MATLAB Function'

static void rate_monotonic_scheduler(PlannerModelClass::RT_MODEL_Planner_T *
  const Planner_M);
int32_T div_s32_floor(int32_T numerator, int32_T denominator)
{
  int32_T quotient;
  uint32_T absNumerator;
  uint32_T absDenominator;
  uint32_T tempAbsQuotient;
  boolean_T quotientNeedsNegation;
  if (denominator == 0) {
    quotient = numerator >= 0 ? MAX_int32_T : MIN_int32_T;

    // Divide by zero handler
  } else {
    absNumerator = numerator < 0 ? ~static_cast<uint32_T>(numerator) + 1U :
      static_cast<uint32_T>(numerator);
    absDenominator = denominator < 0 ? ~static_cast<uint32_T>(denominator) + 1U :
      static_cast<uint32_T>(denominator);
    quotientNeedsNegation = ((numerator < 0) != (denominator < 0));
    tempAbsQuotient = absNumerator / absDenominator;
    if (quotientNeedsNegation) {
      absNumerator %= absDenominator;
      if (absNumerator > 0U) {
        tempAbsQuotient++;
      }
    }

    quotient = quotientNeedsNegation ? -static_cast<int32_T>(tempAbsQuotient) :
      static_cast<int32_T>(tempAbsQuotient);
  }

  return quotient;
}

//
//   This function updates active task flag for each subrate
// and rate transition flags for tasks that exchange data.
// The function assumes rate-monotonic multitasking scheduler.
// The function must be called at model base rate so that
// the generated code self-manages all its subrates and rate
// transition flags.
//
static void rate_monotonic_scheduler(PlannerModelClass::RT_MODEL_Planner_T *
  const Planner_M)
{
  // To ensure a deterministic data transfer between two rates,
  //  data is transferred at the priority of a fast task and the frequency
  //  of the slow task.  The following flags indicate when the data transfer
  //  happens.  That is, a rate interaction flag is set true when both rates
  //  will run, and false otherwise.


  // tid 0 shares data with slower tid rate: 1
  Planner_M->Timing.RateInteraction.TID0_1 = (Planner_M->
    Timing.TaskCounters.TID[1] == 0);

  // Compute which subrates run during the next base time step.  Subrates
  //  are an integer multiple of the base rate counter.  Therefore, the subtask
  //  counter is reset when it reaches its limit (zero means run).

  (Planner_M->Timing.TaskCounters.TID[1])++;
  if ((Planner_M->Timing.TaskCounters.TID[1]) > 4) {// Sample time: [0.1s, 0.0s] 
    Planner_M->Timing.TaskCounters.TID[1] = 0;
  }
}

void PlannerModelClass::Planner_emxInit_boolean_T(emxArray_boolean_T_Planner_T **
  pEmxArray, int32_T numDimensions)
{
  emxArray_boolean_T_Planner_T *emxArray;
  *pEmxArray = (emxArray_boolean_T_Planner_T *)malloc(sizeof
    (emxArray_boolean_T_Planner_T));
  emxArray = *pEmxArray;
  emxArray->data = (boolean_T *)NULL;
  emxArray->numDimensions = numDimensions;
  emxArray->size = (int32_T *)malloc(sizeof(int32_T) * numDimensions);
  emxArray->allocatedSize = 0;
  emxArray->canFreeData = true;
  for (Planner_B.i_n3 = 0; Planner_B.i_n3 < numDimensions; Planner_B.i_n3++) {
    emxArray->size[Planner_B.i_n3] = 0;
  }
}

void PlannerModelClass::emxInitStruct_d_matlabshared_au
  (d_matlabshared_autonomous_int_T *pStruct)
{
  Planner_emxInit_boolean_T(&pStruct->Buffer, 2);
}

void PlannerModelClass::emxInitStruct_binaryOccupancyMa
  (binaryOccupancyMap_Planner_T *pStruct)
{
  emxInitStruct_d_matlabshared_au(&pStruct->Buffer);
}

void PlannerModelClass::emxInitMatrix_binaryOccupancyMa
  (binaryOccupancyMap_Planner_T pMatrix[2])
{
  emxInitStruct_binaryOccupancyMa(&pMatrix[0]);
  emxInitStruct_binaryOccupancyMa(&pMatrix[1]);
}

void PlannerModelClass::emxInit_s_fhzYLGPfn7BCotWpMIpy4
  (emxArray_s_fhzYLGPfn7BCotWpMI_T **pEmxArray, int32_T numDimensions)
{
  emxArray_s_fhzYLGPfn7BCotWpMI_T *emxArray;
  int32_T i;
  *pEmxArray = (emxArray_s_fhzYLGPfn7BCotWpMI_T *)malloc(sizeof
    (emxArray_s_fhzYLGPfn7BCotWpMI_T));
  emxArray = *pEmxArray;
  emxArray->data = (s_fhzYLGPfn7BCotWpMIpy4B_Plan_T *)NULL;
  emxArray->numDimensions = numDimensions;
  emxArray->size = (int32_T *)malloc(sizeof(int32_T) * numDimensions);
  emxArray->allocatedSize = 0;
  emxArray->canFreeData = true;
  for (i = 0; i < numDimensions; i++) {
    emxArray->size[i] = 0;
  }
}

void PlannerModelClass::Planner_emxInit_real_T(emxArray_real_T_Planner_T
  **pEmxArray, int32_T numDimensions)
{
  emxArray_real_T_Planner_T *emxArray;
  *pEmxArray = (emxArray_real_T_Planner_T *)malloc(sizeof
    (emxArray_real_T_Planner_T));
  emxArray = *pEmxArray;
  emxArray->data = (real_T *)NULL;
  emxArray->numDimensions = numDimensions;
  emxArray->size = (int32_T *)malloc(sizeof(int32_T) * numDimensions);
  emxArray->allocatedSize = 0;
  emxArray->canFreeData = true;
  for (Planner_B.i_nj = 0; Planner_B.i_nj < numDimensions; Planner_B.i_nj++) {
    emxArray->size[Planner_B.i_nj] = 0;
  }
}

void PlannerModelClass::emxInitStruct_s_5o3TTXhvGmcFoCq
  (s_5o3TTXhvGmcFoCqAuLVwJE_Plan_T *pStruct)
{
  Planner_emxInit_real_T(&pStruct->Longitudinal, 2);
  Planner_emxInit_real_T(&pStruct->Lateral, 2);
  Planner_emxInit_real_T(&pStruct->Time, 2);
}

void PlannerModelClass::emxInitStruct_trajectoryOptimal
  (trajectoryOptimalFrenet_Plann_T *pStruct)
{
  emxInit_s_fhzYLGPfn7BCotWpMIpy4(&pStruct->TrajectoryList, 2);
  emxInitStruct_s_5o3TTXhvGmcFoCq(&pStruct->InternalTerminalStates);
  Planner_emxInit_real_T(&pStruct->InternalWaypoints, 2);
}

void PlannerModelClass::emxInitMatrix_trajectoryOptimal
  (trajectoryOptimalFrenet_Plann_T pMatrix[2])
{
  emxInitStruct_trajectoryOptimal(&pMatrix[0]);
  emxInitStruct_trajectoryOptimal(&pMatrix[1]);
}

void PlannerModelClass::emxInitStruct_nav_algs_internal
  (nav_algs_internal_FrenetSampl_T *pStruct)
{
  emxInitStruct_s_5o3TTXhvGmcFoCq(&pStruct->TerminalStates);
}

void PlannerModelClass::emxInitMatrix_nav_algs_internal
  (nav_algs_internal_FrenetSampl_T pMatrix[2])
{
  emxInitStruct_nav_algs_internal(&pMatrix[0]);
  emxInitStruct_nav_algs_internal(&pMatrix[1]);
}

void PlannerModelClass::emxInitStruct_c_nav_algs_intern
  (c_nav_algs_internal_FrenetRef_T *pStruct)
{
  Planner_emxInit_real_T(&pStruct->ReferencePathPoints, 2);
}

void PlannerModelClass::emxInitMatrix_c_nav_algs_intern
  (c_nav_algs_internal_FrenetRef_T pMatrix[2])
{
  emxInitStruct_c_nav_algs_intern(&pMatrix[0]);
  emxInitStruct_c_nav_algs_intern(&pMatrix[1]);
}

void PlannerModelClass::emxInitStruct_validatorOccupanc
  (validatorOccupancyMap_Planner_T *pStruct)
{
  Planner_emxInit_boolean_T(&pStruct->ValidMatrix, 2);
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_MapInterface_removeFPE(real_T *val)
{
  boolean_T lowFPE;
  boolean_T highFPE;
  real_T r;
  real_T x_data[2];
  int32_T exponent;
  int32_T b_exponent;
  real_T absx_tmp;
  boolean_T tmp;
  absx_tmp = fabs(*val);
  highFPE = !rtIsInf(absx_tmp);
  tmp = !rtIsNaN(absx_tmp);
  if (highFPE && tmp) {
    if (absx_tmp <= 2.2250738585072014E-308) {
      r = 4.94065645841247E-324;
    } else {
      frexp(absx_tmp, &exponent);
      r = ldexp(1.0, exponent - 53);
    }
  } else {
    r = (rtNaN);
  }

  lowFPE = (ceil(*val) - *val <= r * 2.0);
  if (highFPE && tmp) {
    if (absx_tmp <= 2.2250738585072014E-308) {
      r = 4.94065645841247E-324;
    } else {
      frexp(absx_tmp, &b_exponent);
      r = ldexp(1.0, b_exponent - 53);
    }
  } else {
    r = (rtNaN);
  }

  highFPE = (*val - floor(*val) <= r * 2.0);
  exponent = 0;
  if (lowFPE) {
    exponent = 1;
  }

  if (0 <= exponent - 1) {
    x_data[0] = *val;
  }

  b_exponent = 0;
  while (b_exponent <= exponent - 1) {
    x_data[0] = ceil(x_data[0]);
    b_exponent = 1;
  }

  r = *val;
  if (lowFPE) {
    r = x_data[0];
  }

  exponent = 0;
  if (highFPE) {
    exponent = 1;
  }

  if (0 <= exponent - 1) {
    x_data[0] = r;
  }

  b_exponent = 0;
  while (b_exponent <= exponent - 1) {
    x_data[0] = floor(x_data[0]);
    b_exponent = 1;
  }

  *val = r;
  if (highFPE) {
    *val = x_data[0];
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::MapInterface_set_LocalOriginInW
  (binaryOccupancyMap_Planner_T *obj, const real_T locOrig[2])
{
  real_T absx;
  int32_T exponent;
  obj->LocalOriginInWorld[0] = locOrig[0];
  absx = locOrig[0] * obj->Resolution - 0.5;
  obj->LocalOriginInWorld[1] = locOrig[1];
  absx = fabs(absx);
  if ((!rtIsInf(absx)) && (!rtIsNaN(absx)) && (!(absx <= 2.2250738585072014E-308)))
  {
    frexp(absx, &exponent);
  }

  absx = fabs(locOrig[1] * obj->Resolution - 0.5);
  if ((!rtIsInf(absx)) && (!rtIsNaN(absx)) && (!(absx <= 2.2250738585072014E-308)))
  {
    frexp(absx, &exponent);
  }
}

void PlannerModelClass::Pla_emxEnsureCapacity_boolean_T
  (emxArray_boolean_T_Planner_T *emxArray, int32_T oldNumel)
{
  void *newData;
  if (oldNumel < 0) {
    oldNumel = 0;
  }

  Planner_B.newNumel_c = 1;
  for (Planner_B.i_fx = 0; Planner_B.i_fx < emxArray->numDimensions;
       Planner_B.i_fx++) {
    Planner_B.newNumel_c *= emxArray->size[Planner_B.i_fx];
  }

  if (Planner_B.newNumel_c > emxArray->allocatedSize) {
    Planner_B.i_fx = emxArray->allocatedSize;
    if (Planner_B.i_fx < 16) {
      Planner_B.i_fx = 16;
    }

    while (Planner_B.i_fx < Planner_B.newNumel_c) {
      if (Planner_B.i_fx > 1073741823) {
        Planner_B.i_fx = MAX_int32_T;
      } else {
        Planner_B.i_fx <<= 1;
      }
    }

    newData = calloc(static_cast<uint32_T>(Planner_B.i_fx), sizeof(boolean_T));
    if (emxArray->data != NULL) {
      memcpy(newData, emxArray->data, sizeof(boolean_T) * oldNumel);
      if (emxArray->canFreeData) {
        free(emxArray->data);
      }
    }

    emxArray->data = (boolean_T *)newData;
    emxArray->allocatedSize = Planner_B.i_fx;
    emxArray->canFreeData = true;
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
d_matlabshared_autonomous_int_T *PlannerModelClass::
  P_CircularBuffer_CircularBuffer(d_matlabshared_autonomous_int_T *obj,
  c_matlabshared_autonomous_int_T *b_index, boolean_T constVal)
{
  d_matlabshared_autonomous_int_T *b_obj;
  boolean_T a;
  real_T varargin_1;
  real_T varargin_2;
  int32_T i;
  int32_T outsize_idx_0;
  int32_T outsize_idx_1;
  b_obj = obj;
  obj->Index = b_index;
  obj->ConstVal = constVal;
  a = obj->ConstVal;
  varargin_1 = obj->Index->Size[0];
  varargin_2 = obj->Index->Size[1];
  outsize_idx_0 = static_cast<int32_T>(varargin_1);
  outsize_idx_1 = static_cast<int32_T>(varargin_2);
  i = obj->Buffer->size[0] * obj->Buffer->size[1];
  obj->Buffer->size[0] = outsize_idx_0;
  obj->Buffer->size[1] = outsize_idx_1;
  Pla_emxEnsureCapacity_boolean_T(obj->Buffer, i);
  outsize_idx_0 = outsize_idx_0 * outsize_idx_1 - 1;
  for (i = 0; i <= outsize_idx_0; i++) {
    obj->Buffer->data[i] = a;
  }

  return b_obj;
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::binaryOccupancyMap_setOccupancy
  (binaryOccupancyMap_Planner_T *obj, const boolean_T varargin_1[15000])
{
  int32_T i;
  int32_T loop_ub;
  i = obj->Buffer.Buffer->size[0] * obj->Buffer.Buffer->size[1];
  loop_ub = i - 1;
  for (i = 0; i <= loop_ub; i++) {
    obj->Buffer.Buffer->data[i] = varargin_1[i];
  }

  obj->Index.Head[0] = 1.0;
  obj->Index.Head[1] = 1.0;
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
binaryOccupancyMap_Planner_T *PlannerModelClass::binaryOccupancyMap_binaryOccupa
  (binaryOccupancyMap_Planner_T *obj, const boolean_T varargin_1[15000], real_T
   varargin_2)
{
  binaryOccupancyMap_Planner_T *b_obj;
  real_T width;
  real_T height;
  real_T tmp[2];
  b_obj = obj;
  width = 150.0 / varargin_2;
  Planner_MapInterface_removeFPE(&width);
  height = 100.0 / varargin_2;
  Planner_MapInterface_removeFPE(&height);
  obj->Resolution = varargin_2;
  obj->GridOriginInLocal[0] = 0.0;
  obj->GridOriginInLocal[1] = 0.0;
  tmp[0] = 0.0;
  tmp[1] = 0.0;
  MapInterface_set_LocalOriginInW(obj, tmp);
  obj->DefaultValueInternal = false;
  obj->Width = width;
  obj->Height = height;
  obj->GridSize[0] = ceil(height * varargin_2);
  obj->GridSize[1] = ceil(width * varargin_2);
  width = obj->GridSize[0];
  height = obj->GridSize[1];
  obj->Index.Head[0] = 1.0;
  obj->Index.Head[1] = 1.0;
  obj->Index.Size[0] = width;
  obj->Index.Size[1] = height;
  P_CircularBuffer_CircularBuffer(&obj->Buffer, &obj->Index,
    obj->DefaultValueInternal);
  obj->HasParent = false;
  binaryOccupancyMap_setOccupancy(obj, varargin_1);
  return b_obj;
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
real_T PlannerModelClass::Planner_mod(real_T x, real_T y)
{
  real_T r;
  boolean_T rEQ0;
  real_T q;
  r = x;
  if (y == 0.0) {
    if (x == 0.0) {
      r = y;
    }
  } else if (rtIsNaN(x)) {
    r = (rtNaN);
  } else if (rtIsNaN(y)) {
    r = (rtNaN);
  } else if (rtIsInf(x)) {
    r = (rtNaN);
  } else if (x == 0.0) {
    r = 0.0 / y;
  } else if (rtIsInf(y)) {
    if ((y < 0.0) != (x < 0.0)) {
      r = y;
    }
  } else {
    r = fmod(x, y);
    rEQ0 = (r == 0.0);
    if ((!rEQ0) && (y > floor(y))) {
      q = fabs(x / y);
      rEQ0 = !(fabs(q - floor(q + 0.5)) > 2.2204460492503131E-16 * q);
    }

    if (rEQ0) {
      r = y * 0.0;
    } else {
      if ((x < 0.0) != (y < 0.0)) {
        r += y;
      }
    }
  }

  return r;
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_CircularBuffer_getBlock
  (d_matlabshared_autonomous_int_T *obj, const real_T index2[2],
   emxArray_boolean_T_Planner_T *matrix)
{
  c_matlabshared_autonomous_int_T *b_obj;
  int32_T b;
  int32_T c;
  int32_T d;
  int32_T e;
  real_T b_y;
  real_T c_y;
  int32_T loop_ub;
  int32_T loop_ub_0;
  real_T mapStart_idx_0;
  real_T mapStart_idx_1;
  real_T region_idx_3;
  real_T region_idx_2;
  real_T region_idx_6;
  real_T varargin_1_idx_1;
  real_T index2_0;
  real_T index2_1;
  int32_T i;
  b_obj = obj->Index;
  mapStart_idx_0 = b_obj->Size[0];
  mapStart_idx_1 = b_obj->Size[1];
  if ((index2[0] < mapStart_idx_0) || rtIsNaN(mapStart_idx_0)) {
    index2_0 = index2[0];
  } else {
    index2_0 = mapStart_idx_0;
  }

  if ((index2[1] < mapStart_idx_1) || rtIsNaN(mapStart_idx_1)) {
    index2_1 = index2[1];
  } else {
    index2_1 = mapStart_idx_1;
  }

  mapStart_idx_0 = (b_obj->Head[0] + 1.0) - 1.0;
  mapStart_idx_1 = (b_obj->Head[1] + 1.0) - 1.0;
  b_y = b_obj->Size[0];
  c_y = b_obj->Size[1];
  mapStart_idx_0 = Planner_mod(mapStart_idx_0 - 1.0, b_y);
  mapStart_idx_1 = Planner_mod(mapStart_idx_1 - 1.0, c_y);
  c_y = (b_obj->Size[0] - (mapStart_idx_0 + 1.0)) + 1.0;
  varargin_1_idx_1 = (b_obj->Size[1] - (mapStart_idx_1 + 1.0)) + 1.0;
  if ((!(c_y < (index2_0 - 1.0) + 1.0)) && (!rtIsNaN((index2_0 - 1.0) + 1.0))) {
    c_y = (index2_0 - 1.0) + 1.0;
  }

  b_y = ((mapStart_idx_0 + 1.0) + c_y) - 1.0;
  region_idx_2 = ((index2_0 - 1.0) + 1.0) - c_y;
  region_idx_3 = c_y;
  if ((varargin_1_idx_1 < (index2_1 - 1.0) + 1.0) || rtIsNaN((index2_1 - 1.0) +
       1.0)) {
    c_y = varargin_1_idx_1;
  } else {
    c_y = (index2_1 - 1.0) + 1.0;
  }

  varargin_1_idx_1 = ((mapStart_idx_1 + 1.0) + c_y) - 1.0;
  region_idx_6 = ((index2_1 - 1.0) + 1.0) - c_y;
  d = matrix->size[0] * matrix->size[1];
  i = static_cast<int32_T>((index2_0 - 1.0) + 1.0);
  matrix->size[0] = i;
  loop_ub = static_cast<int32_T>((index2_1 - 1.0) + 1.0);
  matrix->size[1] = loop_ub;
  Pla_emxEnsureCapacity_boolean_T(matrix, d);
  loop_ub = i * loop_ub - 1;
  for (d = 0; d <= loop_ub; d++) {
    matrix->data[d] = false;
  }

  if (mapStart_idx_0 + 1.0 > b_y) {
    c = 0;
    b = 0;
  } else {
    c = static_cast<int32_T>(mapStart_idx_0 + 1.0) - 1;
    b = static_cast<int32_T>(b_y);
  }

  if (mapStart_idx_1 + 1.0 > varargin_1_idx_1) {
    e = 0;
    d = 0;
  } else {
    e = static_cast<int32_T>(mapStart_idx_1 + 1.0) - 1;
    d = static_cast<int32_T>(varargin_1_idx_1);
  }

  loop_ub = d - e;
  for (d = 0; d < loop_ub; d++) {
    loop_ub_0 = b - c;
    for (i = 0; i < loop_ub_0; i++) {
      matrix->data[i + matrix->size[0] * d] = obj->Buffer->data[((e + d) *
        obj->Buffer->size[0] + c) + i];
    }
  }

  if (mapStart_idx_1 + 1.0 > varargin_1_idx_1) {
    c = 0;
    d = 0;
  } else {
    c = static_cast<int32_T>(mapStart_idx_1 + 1.0) - 1;
    d = static_cast<int32_T>(varargin_1_idx_1);
  }

  if (region_idx_3 + 1.0 > matrix->size[0]) {
    b = 1;
  } else {
    b = static_cast<int32_T>(region_idx_3 + 1.0);
  }

  if (1.0 > region_idx_2) {
    loop_ub = -1;
  } else {
    loop_ub = static_cast<int32_T>(region_idx_2) - 1;
  }

  loop_ub_0 = d - c;
  for (d = 0; d < loop_ub_0; d++) {
    for (i = 0; i <= loop_ub; i++) {
      matrix->data[((b + i) + matrix->size[0] * d) - 1] = obj->Buffer->data[(c +
        d) * obj->Buffer->size[0] + i];
    }
  }

  if (mapStart_idx_0 + 1.0 > b_y) {
    c = 0;
    b = 0;
  } else {
    c = static_cast<int32_T>(mapStart_idx_0 + 1.0) - 1;
    b = static_cast<int32_T>(b_y);
  }

  if (c_y + 1.0 > matrix->size[1]) {
    e = 1;
  } else {
    e = static_cast<int32_T>(c_y + 1.0);
  }

  if (1.0 > region_idx_6) {
    loop_ub = -1;
  } else {
    loop_ub = static_cast<int32_T>(region_idx_6) - 1;
  }

  for (d = 0; d <= loop_ub; d++) {
    loop_ub_0 = b - c;
    for (i = 0; i < loop_ub_0; i++) {
      matrix->data[i + matrix->size[0] * ((e + d) - 1)] = obj->Buffer->data[(c +
        i) + obj->Buffer->size[0] * d];
    }
  }

  if (region_idx_3 + 1.0 > matrix->size[0]) {
    c = 1;
  } else {
    c = static_cast<int32_T>(region_idx_3 + 1.0);
  }

  if (c_y + 1.0 > matrix->size[1]) {
    b = 1;
  } else {
    b = static_cast<int32_T>(c_y + 1.0);
  }

  if (1.0 > region_idx_2) {
    loop_ub = -1;
  } else {
    loop_ub = static_cast<int32_T>(region_idx_2) - 1;
  }

  if (1.0 > region_idx_6) {
    loop_ub_0 = -1;
  } else {
    loop_ub_0 = static_cast<int32_T>(region_idx_6) - 1;
  }

  for (d = 0; d <= loop_ub_0; d++) {
    for (i = 0; i <= loop_ub; i++) {
      matrix->data[((c + i) + matrix->size[0] * ((b + d) - 1)) - 1] =
        obj->Buffer->data[obj->Buffer->size[0] * d + i];
    }
  }
}

void PlannerModelClass::Planner_emxFree_boolean_T(emxArray_boolean_T_Planner_T **
  pEmxArray)
{
  if (*pEmxArray != (emxArray_boolean_T_Planner_T *)NULL) {
    if (((*pEmxArray)->data != (boolean_T *)NULL) && (*pEmxArray)->canFreeData)
    {
      free((*pEmxArray)->data);
    }

    free((*pEmxArray)->size);
    free(*pEmxArray);
    *pEmxArray = (emxArray_boolean_T_Planner_T *)NULL;
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
validatorOccupancyMap_Planner_T *PlannerModelClass::
  validatorOccupancyMap_validator(validatorOccupancyMap_Planner_T *obj,
  binaryOccupancyMap_Planner_T *iobj_0, stateSpaceSE2_Planner_T *iobj_1)
{
  validatorOccupancyMap_Planner_T *b_obj;
  emxArray_boolean_T_Planner_T *mat;
  boolean_T y;
  boolean_T x[2];
  int32_T k;
  real_T b;
  int32_T loop_ub;
  real_T bufferSize_idx_1;
  real_T iobj_0_0[2];
  boolean_T exitg1;
  b_obj = obj;
  b = 10.0;
  Planner_MapInterface_removeFPE(&b);
  b = 10.0;
  Planner_MapInterface_removeFPE(&b);
  iobj_0->Resolution = 1.0;
  iobj_0->GridOriginInLocal[0] = 0.0;
  iobj_0->GridOriginInLocal[1] = 0.0;
  iobj_0_0[0] = 0.0;
  iobj_0_0[1] = 0.0;
  MapInterface_set_LocalOriginInW(iobj_0, iobj_0_0);
  iobj_0->DefaultValueInternal = false;
  iobj_0->Width = 10.0;
  iobj_0->Height = 10.0;
  iobj_0->GridSize[0] = 10.0;
  iobj_0->GridSize[1] = 10.0;
  b = iobj_0->GridSize[0];
  bufferSize_idx_1 = iobj_0->GridSize[1];
  iobj_0->Index.Head[0] = 1.0;
  iobj_0->Index.Head[1] = 1.0;
  iobj_0->Index.Size[0] = b;
  iobj_0->Index.Size[1] = bufferSize_idx_1;
  P_CircularBuffer_CircularBuffer(&iobj_0->Buffer, &iobj_0->Index,
    iobj_0->DefaultValueInternal);
  iobj_0->HasParent = false;
  obj->StateSpace = iobj_1;
  obj->Map = iobj_0;
  obj->XYIndices[0] = 1.0;
  obj->XYIndices[1] = 2.0;
  Planner_emxInit_boolean_T(&mat, 2);
  obj->SkipStateValidation = false;
  x[0] = (iobj_0->Index.Head[0] == 1.0);
  x[1] = (iobj_0->Index.Head[1] == 1.0);
  y = true;
  k = 0;
  exitg1 = false;
  while ((!exitg1) && (k < 2)) {
    if (!x[k]) {
      y = false;
      exitg1 = true;
    } else {
      k++;
    }
  }

  if (y) {
    k = mat->size[0] * mat->size[1];
    mat->size[0] = iobj_0->Buffer.Buffer->size[0];
    mat->size[1] = iobj_0->Buffer.Buffer->size[1];
    Pla_emxEnsureCapacity_boolean_T(mat, k);
    loop_ub = iobj_0->Buffer.Buffer->size[0] * iobj_0->Buffer.Buffer->size[1] -
      1;
    for (k = 0; k <= loop_ub; k++) {
      mat->data[k] = iobj_0->Buffer.Buffer->data[k];
    }
  } else {
    for (k = 0; k < 2; k++) {
      iobj_0_0[k] = iobj_0->GridSize[k];
    }

    Planner_CircularBuffer_getBlock(&iobj_0->Buffer, iobj_0_0, mat);
    if (!iobj_0->HasParent) {
      k = iobj_0->Buffer.Buffer->size[0] * iobj_0->Buffer.Buffer->size[1];
      iobj_0->Buffer.Buffer->size[0] = mat->size[0];
      iobj_0->Buffer.Buffer->size[1] = mat->size[1];
      Pla_emxEnsureCapacity_boolean_T(iobj_0->Buffer.Buffer, k);
      loop_ub = mat->size[0] * mat->size[1] - 1;
      for (k = 0; k <= loop_ub; k++) {
        iobj_0->Buffer.Buffer->data[k] = mat->data[k];
      }

      iobj_0->Index.Head[0] = 1.0;
      iobj_0->Index.Head[1] = 1.0;
    }
  }

  k = obj->ValidMatrix->size[0] * obj->ValidMatrix->size[1];
  obj->ValidMatrix->size[0] = mat->size[0];
  obj->ValidMatrix->size[1] = mat->size[1];
  Pla_emxEnsureCapacity_boolean_T(obj->ValidMatrix, k);
  Planner_emxFree_boolean_T(&mat);
  return b_obj;
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_circshift(real_T a_data[], const int32_T a_size
  [2])
{
  int32_T nv;
  int32_T ns;
  boolean_T shiftright;
  int32_T pageroot;
  int32_T d_k;
  int32_T c;
  int32_T e_k;
  if (a_size[0] != 0) {
    ns = 1;
    shiftright = false;
    if (1 > (a_size[0] >> 1)) {
      ns = a_size[0] - 1;
      shiftright = true;
    }

    nv = a_size[0];
    pageroot = static_cast<int16_T>(static_cast<int32_T>(floor
      (static_cast<real_T>(a_size[0]) / 2.0))) - 1;
    if (0 <= pageroot) {
      memset(&Planner_B.unusedU0_data[0], 0, (pageroot + 1) * sizeof(real_T));
    }

    if ((a_size[0] > 1) && (ns > 0)) {
      if (shiftright) {
        for (d_k = 0; d_k < ns; d_k++) {
          Planner_B.unusedU0_data[d_k] = a_data[(d_k + nv) - ns];
        }

        for (c = a_size[0]; c >= ns + 1; c--) {
          a_data[-1 + c] = a_data[(c - ns) - 1];
        }

        for (d_k = 0; d_k < ns; d_k++) {
          a_data[d_k] = Planner_B.unusedU0_data[d_k];
        }
      } else {
        for (d_k = 0; d_k < ns; d_k++) {
          Planner_B.unusedU0_data[d_k] = a_data[d_k];
        }

        c = a_size[0] - ns;
        for (e_k = 1; e_k - 1 < c; e_k++) {
          a_data[-1 + e_k] = a_data[(e_k + ns) - 1];
        }

        for (d_k = 0; d_k < ns; d_k++) {
          a_data[(d_k + nv) - ns] = Planner_B.unusedU0_data[d_k];
        }
      }

      pageroot = a_size[0] - 1;
      if (shiftright) {
        for (d_k = 0; d_k < ns; d_k++) {
          Planner_B.unusedU0_data[d_k] = a_data[(((pageroot + d_k) + nv) - ns) +
            1];
        }

        for (c = a_size[0]; c >= ns + 1; c--) {
          d_k = pageroot + c;
          a_data[d_k] = a_data[d_k - ns];
        }

        for (d_k = 0; d_k < ns; d_k++) {
          a_data[(pageroot + d_k) + 1] = Planner_B.unusedU0_data[d_k];
        }
      } else {
        for (d_k = 0; d_k < ns; d_k++) {
          Planner_B.unusedU0_data[d_k] = a_data[(pageroot + d_k) + 1];
        }

        c = a_size[0] - ns;
        for (e_k = 1; e_k - 1 < c; e_k++) {
          d_k = pageroot + e_k;
          a_data[d_k] = a_data[d_k + ns];
        }

        for (d_k = 0; d_k < ns; d_k++) {
          a_data[(((pageroot + d_k) + nv) - ns) + 1] =
            Planner_B.unusedU0_data[d_k];
        }
      }
    }
  }
}

void PlannerModelClass::Planne_emxEnsureCapacity_real_T
  (emxArray_real_T_Planner_T *emxArray, int32_T oldNumel)
{
  void *newData;
  if (oldNumel < 0) {
    oldNumel = 0;
  }

  Planner_B.newNumel = 1;
  for (Planner_B.i_af = 0; Planner_B.i_af < emxArray->numDimensions;
       Planner_B.i_af++) {
    Planner_B.newNumel *= emxArray->size[Planner_B.i_af];
  }

  if (Planner_B.newNumel > emxArray->allocatedSize) {
    Planner_B.i_af = emxArray->allocatedSize;
    if (Planner_B.i_af < 16) {
      Planner_B.i_af = 16;
    }

    while (Planner_B.i_af < Planner_B.newNumel) {
      if (Planner_B.i_af > 1073741823) {
        Planner_B.i_af = MAX_int32_T;
      } else {
        Planner_B.i_af <<= 1;
      }
    }

    newData = calloc(static_cast<uint32_T>(Planner_B.i_af), sizeof(real_T));
    if (emxArray->data != NULL) {
      memcpy(newData, emxArray->data, sizeof(real_T) * oldNumel);
      if (emxArray->canFreeData) {
        free(emxArray->data);
      }
    }

    emxArray->data = (real_T *)newData;
    emxArray->allocatedSize = Planner_B.i_af;
    emxArray->canFreeData = true;
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_sum(const emxArray_real_T_Planner_T *x,
  emxArray_real_T_Planner_T *y)
{
  int32_T vstride;
  int32_T j;
  if (x->size[0] == 0) {
    y->size[0] = 0;
  } else {
    vstride = x->size[0] - 1;
    j = y->size[0];
    y->size[0] = x->size[0];
    Planne_emxEnsureCapacity_real_T(y, j);
    for (j = 0; j <= vstride; j++) {
      y->data[j] = x->data[j];
    }

    for (j = 0; j <= vstride; j++) {
      y->data[j] += x->data[(vstride + j) + 1];
    }
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_sqrt(emxArray_real_T_Planner_T *x)
{
  int32_T nx;
  int32_T b_k;
  nx = x->size[0];
  for (b_k = 0; b_k < nx; b_k++) {
    x->data[b_k] = sqrt(x->data[b_k]);
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
boolean_T PlannerModelClass::Planner_sortLE(const real_T v_data[], int32_T idx1,
  int32_T idx2)
{
  boolean_T p;
  real_T tmp;
  tmp = v_data[idx2 - 1];
  if (v_data[idx1 - 1] <= tmp) {
    p = true;
  } else {
    p = rtIsNaN(tmp);
  }

  return p;
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_mergesort(int32_T idx_data[], const real_T
  x_data[], int32_T n)
{
  int32_T k;
  int32_T i;
  int32_T i2;
  int32_T j;
  int32_T pEnd;
  int32_T p;
  int32_T q;
  int32_T qEnd;
  int32_T kEnd;
  int32_T tmp;
  int32_T tmp_0;
  for (i = 1; i <= n - 1; i += 2) {
    if (Planner_sortLE(x_data, i, i + 1)) {
      idx_data[i - 1] = i;
      idx_data[i] = i + 1;
    } else {
      idx_data[i - 1] = i + 1;
      idx_data[i] = i;
    }
  }

  if ((n & 1U) != 0U) {
    idx_data[n - 1] = n;
  }

  i = 2;
  while (i < n) {
    i2 = i << 1;
    j = 1;
    pEnd = i + 1;
    while (pEnd < n + 1) {
      p = j;
      q = pEnd;
      qEnd = j + i2;
      if (qEnd > n + 1) {
        qEnd = n + 1;
      }

      k = 0;
      kEnd = qEnd - j;
      while (k + 1 <= kEnd) {
        tmp = idx_data[q - 1];
        tmp_0 = idx_data[p - 1];
        if (Planner_sortLE(x_data, tmp_0, tmp)) {
          Planner_B.iwork_data[k] = tmp_0;
          p++;
          if (p == pEnd) {
            while (q < qEnd) {
              k++;
              Planner_B.iwork_data[k] = idx_data[q - 1];
              q++;
            }
          }
        } else {
          Planner_B.iwork_data[k] = tmp;
          q++;
          if (q == qEnd) {
            while (p < pEnd) {
              k++;
              Planner_B.iwork_data[k] = idx_data[p - 1];
              p++;
            }
          }
        }

        k++;
      }

      for (pEnd = -1; pEnd < kEnd - 1; pEnd++) {
        idx_data[j + pEnd] = Planner_B.iwork_data[pEnd + 1];
      }

      j = qEnd;
      pEnd = qEnd + i;
    }

    i = i2;
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_sortIdx(const real_T x_data[], const int32_T
  *x_size, int32_T idx_data[], int32_T *idx_size)
{
  int16_T b_idx_0;
  b_idx_0 = static_cast<int16_T>(*x_size);
  *idx_size = b_idx_0;
  if (0 <= b_idx_0 - 1) {
    memset(&idx_data[0], 0, b_idx_0 * sizeof(int32_T));
  }

  if (*x_size != 0) {
    Planner_mergesort(idx_data, x_data, *x_size);
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_count_nonfinites(const real_T b_data[], int32_T
  nb, int32_T *nMInf, int32_T *nFinite, int32_T *nPInf, int32_T *nNaN)
{
  int32_T k;
  real_T tmp;
  boolean_T exitg1;
  k = 0;
  while ((k + 1 <= nb) && rtIsInf(b_data[k]) && (b_data[k] < 0.0)) {
    k++;
  }

  *nMInf = k;
  k = nb;
  while ((k >= 1) && rtIsNaN(b_data[k - 1])) {
    k--;
  }

  *nNaN = nb - k;
  exitg1 = false;
  while ((!exitg1) && (k >= 1)) {
    tmp = b_data[k - 1];
    if (rtIsInf(tmp) && (tmp > 0.0)) {
      k--;
    } else {
      exitg1 = true;
    }
  }

  *nPInf = (nb - k) - *nNaN;
  *nFinite = k - *nMInf;
}

void PlannerModelClass::Planner_emxFree_real_T(emxArray_real_T_Planner_T
  **pEmxArray)
{
  if (*pEmxArray != (emxArray_real_T_Planner_T *)NULL) {
    if (((*pEmxArray)->data != (real_T *)NULL) && (*pEmxArray)->canFreeData) {
      free((*pEmxArray)->data);
    }

    free((*pEmxArray)->size);
    free(*pEmxArray);
    *pEmxArray = (emxArray_real_T_Planner_T *)NULL;
  }
}

void PlannerModelClass::Planner_emxInit_creal_T(emxArray_creal_T_Planner_T
  **pEmxArray, int32_T numDimensions)
{
  emxArray_creal_T_Planner_T *emxArray;
  *pEmxArray = (emxArray_creal_T_Planner_T *)malloc(sizeof
    (emxArray_creal_T_Planner_T));
  emxArray = *pEmxArray;
  emxArray->data = (creal_T *)NULL;
  emxArray->numDimensions = numDimensions;
  emxArray->size = (int32_T *)malloc(sizeof(int32_T) * numDimensions);
  emxArray->allocatedSize = 0;
  emxArray->canFreeData = true;
  for (Planner_B.i_p = 0; Planner_B.i_p < numDimensions; Planner_B.i_p++) {
    emxArray->size[Planner_B.i_p] = 0;
  }
}

void PlannerModelClass::Plann_emxEnsureCapacity_creal_T
  (emxArray_creal_T_Planner_T *emxArray, int32_T oldNumel)
{
  void *newData;
  if (oldNumel < 0) {
    oldNumel = 0;
  }

  Planner_B.newNumel_f = 1;
  for (Planner_B.i_a5 = 0; Planner_B.i_a5 < emxArray->numDimensions;
       Planner_B.i_a5++) {
    Planner_B.newNumel_f *= emxArray->size[Planner_B.i_a5];
  }

  if (Planner_B.newNumel_f > emxArray->allocatedSize) {
    Planner_B.i_a5 = emxArray->allocatedSize;
    if (Planner_B.i_a5 < 16) {
      Planner_B.i_a5 = 16;
    }

    while (Planner_B.i_a5 < Planner_B.newNumel_f) {
      if (Planner_B.i_a5 > 1073741823) {
        Planner_B.i_a5 = MAX_int32_T;
      } else {
        Planner_B.i_a5 <<= 1;
      }
    }

    newData = calloc(static_cast<uint32_T>(Planner_B.i_a5), sizeof(creal_T));
    if (emxArray->data != NULL) {
      memcpy(newData, emxArray->data, sizeof(creal_T) * oldNumel);
      if (emxArray->canFreeData) {
        free(emxArray->data);
      }
    }

    emxArray->data = (creal_T *)newData;
    emxArray->allocatedSize = Planner_B.i_a5;
    emxArray->canFreeData = true;
  }
}

void PlannerModelClass::Plan_emxInitStruct_cell_wrap_38(cell_wrap_38_Planner_T
  *pStruct)
{
  Planner_emxInit_creal_T(&pStruct->f1, 2);
}

void PlannerModelClass::Plan_emxInitMatrix_cell_wrap_38(cell_wrap_38_Planner_T
  pMatrix[11])
{
  int32_T i;
  for (i = 0; i < 11; i++) {
    Plan_emxInitStruct_cell_wrap_38(&pMatrix[i]);
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_endpointpadding(const emxArray_creal_T_Planner_T
  *zcurrent, const emxArray_creal_T_Planner_T *zorig, creal_T *zleft, creal_T
  *zright)
{
  boolean_T zorig_0;
  real_T zcurrent_re;
  real_T zcurrent_im;
  zorig_0 = ((zorig->data[zorig->size[1] - 1].re == zorig->data[0].re) &&
             (zorig->data[zorig->size[1] - 1].im == zorig->data[0].im));
  if (zorig_0 && (zorig->size[1] > 2)) {
    *zleft = zcurrent->data[zcurrent->size[1] - 2];
    *zright = zcurrent->data[1];
  } else {
    zcurrent_re = zcurrent->data[0].re - zcurrent->data[1].re;
    zcurrent_im = zcurrent->data[0].im - zcurrent->data[1].im;
    zleft->re = 100.0 * zcurrent_re + zcurrent->data[0].re;
    zleft->im = 100.0 * zcurrent_im + zcurrent->data[0].im;
    zcurrent_re = zcurrent->data[zcurrent->size[1] - 1].re - zcurrent->
      data[zcurrent->size[1] - 2].re;
    zcurrent_im = zcurrent->data[zcurrent->size[1] - 1].im - zcurrent->
      data[zcurrent->size[1] - 2].im;
    zright->re = zcurrent->data[zcurrent->size[1] - 1].re + 100.0 * zcurrent_re;
    zright->im = zcurrent->data[zcurrent->size[1] - 1].im + 100.0 * zcurrent_im;
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_diff(const emxArray_creal_T_Planner_T *x,
  emxArray_creal_T_Planner_T *y)
{
  int32_T iyLead;
  int32_T m;
  int32_T ySize_idx_1;
  real_T work_data_idx_0_re;
  real_T work_data_idx_0_im;
  real_T tmp2_re;
  real_T tmp2_im;
  ySize_idx_1 = x->size[1] - 1;
  iyLead = y->size[0] * y->size[1];
  y->size[0] = 1;
  y->size[1] = ySize_idx_1;
  Plann_emxEnsureCapacity_creal_T(y, iyLead);
  ySize_idx_1 = 1;
  iyLead = 0;
  work_data_idx_0_re = x->data[0].re;
  work_data_idx_0_im = x->data[0].im;
  for (m = 2; m <= x->size[1]; m++) {
    tmp2_re = work_data_idx_0_re;
    tmp2_im = work_data_idx_0_im;
    work_data_idx_0_re = x->data[ySize_idx_1].re;
    work_data_idx_0_im = x->data[ySize_idx_1].im;
    y->data[iyLead].re = x->data[ySize_idx_1].re - tmp2_re;
    y->data[iyLead].im = x->data[ySize_idx_1].im - tmp2_im;
    ySize_idx_1++;
    iyLead++;
  }
}

void PlannerModelClass::Planner_emxFree_creal_T(emxArray_creal_T_Planner_T
  **pEmxArray)
{
  if (*pEmxArray != (emxArray_creal_T_Planner_T *)NULL) {
    if (((*pEmxArray)->data != (creal_T *)NULL) && (*pEmxArray)->canFreeData) {
      free((*pEmxArray)->data);
    }

    free((*pEmxArray)->size);
    free(*pEmxArray);
    *pEmxArray = (emxArray_creal_T_Planner_T *)NULL;
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_midcurve(const emxArray_creal_T_Planner_T *Pb,
  const emxArray_creal_T_Planner_T *Vbd, const emxArray_real_T_Planner_T *Lab,
  const emxArray_real_T_Planner_T *Lbd, const emxArray_real_T_Planner_T *Lde,
  const emxArray_real_T_Planner_T *alpha, const emxArray_real_T_Planner_T *beta,
  emxArray_creal_T_Planner_T *Pc)
{
  emxArray_real_T_Planner_T *a;
  emxArray_real_T_Planner_T *b;
  int32_T k;
  int32_T loop_ub;
  real_T d_re;
  real_T d_re_0;
  real_T d_im;
  Planner_emxInit_real_T(&a, 2);
  k = a->size[0] * a->size[1];
  a->size[0] = 1;
  a->size[1] = Lde->size[1];
  Planne_emxEnsureCapacity_real_T(a, k);
  loop_ub = Lde->size[0] * Lde->size[1] - 1;
  for (k = 0; k <= loop_ub; k++) {
    a->data[k] = 2.0 * Lde->data[k] + Lbd->data[k];
  }

  Planner_emxInit_real_T(&b, 2);
  k = b->size[0] * b->size[1];
  b->size[0] = 1;
  b->size[1] = Lab->size[1];
  Planne_emxEnsureCapacity_real_T(b, k);
  loop_ub = Lab->size[0] * Lab->size[1] - 1;
  for (k = 0; k <= loop_ub; k++) {
    b->data[k] = 2.0 * Lab->data[k] + Lbd->data[k];
  }

  k = Lbd->size[0] * Lbd->size[1];
  loop_ub = a->size[0] * a->size[1];
  a->size[0] = 1;
  a->size[1] = Lbd->size[1];
  Planne_emxEnsureCapacity_real_T(a, loop_ub);
  loop_ub = k - 1;
  for (k = 0; k <= loop_ub; k++) {
    a->data[k] = (alpha->data[k] * a->data[k] + beta->data[k] * b->data[k]) *
      Lbd->data[k] / (a->data[k] * b->data[k] * 2.0 + (a->data[k] + b->data[k]) *
                      Lbd->data[k]);
  }

  k = b->size[0] * b->size[1];
  b->size[0] = 1;
  b->size[1] = a->size[1];
  Planne_emxEnsureCapacity_real_T(b, k);
  loop_ub = a->size[0] * a->size[1] - 1;
  for (k = 0; k <= loop_ub; k++) {
    b->data[k] = a->data[k];
  }

  for (k = 0; k < a->size[1]; k++) {
    b->data[k] = tan(b->data[k]);
  }

  Planner_emxFree_real_T(&a);
  k = Pc->size[0] * Pc->size[1];
  Pc->size[0] = 1;
  Pc->size[1] = Pb->size[1];
  Plann_emxEnsureCapacity_creal_T(Pc, k);
  loop_ub = Pb->size[0] * Pb->size[1] - 1;
  for (k = 0; k <= loop_ub; k++) {
    d_re_0 = 0.0 * b->data[k] + 1.0;
    d_im = b->data[k];
    d_re = d_re_0 * Vbd->data[k].re - d_im * Vbd->data[k].im;
    d_im = d_re_0 * Vbd->data[k].im + d_im * Vbd->data[k].re;
    if (d_im == 0.0) {
      d_re_0 = d_re / 2.0;
      d_im = 0.0;
    } else if (d_re == 0.0) {
      d_re_0 = 0.0;
      d_im /= 2.0;
    } else {
      d_re_0 = d_re / 2.0;
      d_im /= 2.0;
    }

    Pc->data[k].re = Pb->data[k].re + d_re_0;
    Pc->data[k].im = Pb->data[k].im + d_im;
  }

  Planner_emxFree_real_T(&b);
  for (k = 0; k < Lbd->size[1]; k++) {
    if (Lbd->data[k] == 0.0) {
      Pc->data[k] = Pb->data[k];
    }
  }
}

real_T rt_atan2d_snf(real_T u0, real_T u1)
{
  real_T y;
  int32_T u0_0;
  int32_T u1_0;
  if (rtIsNaN(u0) || rtIsNaN(u1)) {
    y = (rtNaN);
  } else if (rtIsInf(u0) && rtIsInf(u1)) {
    if (u0 > 0.0) {
      u0_0 = 1;
    } else {
      u0_0 = -1;
    }

    if (u1 > 0.0) {
      u1_0 = 1;
    } else {
      u1_0 = -1;
    }

    y = atan2(static_cast<real_T>(u0_0), static_cast<real_T>(u1_0));
  } else if (u1 == 0.0) {
    if (u0 > 0.0) {
      y = RT_PI / 2.0;
    } else if (u0 < 0.0) {
      y = -(RT_PI / 2.0);
    } else {
      y = 0.0;
    }
  } else {
    y = atan2(u0, u1);
  }

  return y;
}

real_T PlannerModelClass::Planner_rt_hypotd_snf(real_T u0, real_T u1)
{
  real_T y;
  Planner_B.a = fabs(u0);
  y = fabs(u1);
  if (Planner_B.a < y) {
    Planner_B.a /= y;
    y *= sqrt(Planner_B.a * Planner_B.a + 1.0);
  } else if (Planner_B.a > y) {
    y /= Planner_B.a;
    y = sqrt(y * y + 1.0) * Planner_B.a;
  } else {
    if (!rtIsNaN(y)) {
      y = Planner_B.a * 1.4142135623730951;
    }
  }

  return y;
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_insert(const emxArray_creal_T_Planner_T *zorig,
  emxArray_creal_T_Planner_T *Zout)
{
  emxArray_creal_T_Planner_T *z;
  emxArray_creal_T_Planner_T *dz;
  emxArray_real_T_Planner_T *l;
  emxArray_real_T_Planner_T *alpha;
  emxArray_creal_T_Planner_T *znew;
  creal_T zleft;
  creal_T zright;
  int32_T c;
  int32_T g;
  int32_T j;
  int32_T k;
  int32_T m;
  int32_T n;
  int32_T p;
  int32_T q;
  uint32_T u;
  int32_T b_k;
  int32_T loop_ub;
  emxArray_creal_T_Planner_T *z_0;
  emxArray_creal_T_Planner_T *dz_0;
  emxArray_real_T_Planner_T *l_0;
  emxArray_real_T_Planner_T *l_1;
  emxArray_real_T_Planner_T *l_2;
  emxArray_real_T_Planner_T *alpha_0;
  emxArray_real_T_Planner_T *alpha_1;
  real_T re;
  real_T dz_re;
  real_T dz_im;
  int32_T dz_re_tmp;
  Planner_emxInit_creal_T(&z, 2);
  Planner_endpointpadding(zorig, zorig, &zleft, &zright);
  b_k = z->size[0] * z->size[1];
  z->size[0] = 1;
  z->size[1] = zorig->size[1] + 2;
  Plann_emxEnsureCapacity_creal_T(z, b_k);
  loop_ub = zorig->size[0] * zorig->size[1] - 1;
  z->data[0] = zleft;
  for (b_k = 0; b_k <= loop_ub; b_k++) {
    z->data[b_k + 1] = zorig->data[b_k];
  }

  Planner_emxInit_creal_T(&dz, 2);
  Planner_emxInit_real_T(&l, 2);
  z->data[loop_ub + 2] = zright;
  Planner_diff(z, dz);
  b_k = l->size[0] * l->size[1];
  l->size[0] = 1;
  l->size[1] = dz->size[1];
  Planne_emxEnsureCapacity_real_T(l, b_k);
  for (b_k = 0; b_k < dz->size[1]; b_k++) {
    l->data[b_k] = Planner_rt_hypotd_snf(dz->data[b_k].re, dz->data[b_k].im);
  }

  if (2 > dz->size[1]) {
    c = 0;
    loop_ub = 0;
  } else {
    c = 1;
    loop_ub = dz->size[1];
  }

  Planner_emxInit_creal_T(&znew, 2);
  b_k = znew->size[0] * znew->size[1];
  znew->size[0] = 1;
  loop_ub -= c;
  znew->size[1] = loop_ub;
  Plann_emxEnsureCapacity_creal_T(znew, b_k);
  for (b_k = 0; b_k < loop_ub; b_k++) {
    dz_re_tmp = c + b_k;
    dz_re = dz->data[dz_re_tmp].re;
    dz_im = -dz->data[dz_re_tmp].im;
    re = dz_re * dz->data[b_k].re - dz_im * dz->data[b_k].im;
    dz_re = dz_re * dz->data[b_k].im + dz_im * dz->data[b_k].re;
    znew->data[b_k].re = re;
    znew->data[b_k].im = dz_re;
  }

  Planner_emxInit_real_T(&alpha, 2);
  b_k = alpha->size[0] * alpha->size[1];
  alpha->size[0] = 1;
  alpha->size[1] = znew->size[1];
  Planne_emxEnsureCapacity_real_T(alpha, b_k);
  for (b_k = 0; b_k < znew->size[1]; b_k++) {
    alpha->data[b_k] = rt_atan2d_snf(znew->data[b_k].im, znew->data[b_k].re);
  }

  if (2 > z->size[1] - 2) {
    c = 0;
    loop_ub = 0;
  } else {
    c = 1;
    loop_ub = z->size[1] - 2;
  }

  if (2 > dz->size[1] - 1) {
    dz_re_tmp = 0;
    g = 0;
  } else {
    dz_re_tmp = 1;
    g = dz->size[1] - 1;
  }

  if (2 > l->size[1] - 1) {
    k = 0;
    j = 0;
  } else {
    k = 1;
    j = l->size[1] - 1;
  }

  if (3 > l->size[1]) {
    n = 0;
    m = 0;
  } else {
    n = 2;
    m = l->size[1];
  }

  if (2 > alpha->size[1]) {
    q = 0;
    p = 0;
  } else {
    q = 1;
    p = alpha->size[1];
  }

  Planner_emxInit_creal_T(&z_0, 2);
  b_k = z_0->size[0] * z_0->size[1];
  z_0->size[0] = 1;
  loop_ub -= c;
  z_0->size[1] = loop_ub;
  Plann_emxEnsureCapacity_creal_T(z_0, b_k);
  for (b_k = 0; b_k < loop_ub; b_k++) {
    z_0->data[b_k] = z->data[c + b_k];
  }

  Planner_emxFree_creal_T(&z);
  Planner_emxInit_creal_T(&dz_0, 2);
  b_k = dz_0->size[0] * dz_0->size[1];
  dz_0->size[0] = 1;
  loop_ub = g - dz_re_tmp;
  dz_0->size[1] = loop_ub;
  Plann_emxEnsureCapacity_creal_T(dz_0, b_k);
  for (b_k = 0; b_k < loop_ub; b_k++) {
    dz_0->data[b_k] = dz->data[dz_re_tmp + b_k];
  }

  Planner_emxFree_creal_T(&dz);
  Planner_emxInit_real_T(&l_0, 2);
  if (1 > l->size[1] - 2) {
    loop_ub = -1;
  } else {
    loop_ub = l->size[1] - 3;
  }

  b_k = l_0->size[0] * l_0->size[1];
  l_0->size[0] = 1;
  l_0->size[1] = loop_ub + 1;
  Planne_emxEnsureCapacity_real_T(l_0, b_k);
  for (b_k = 0; b_k <= loop_ub; b_k++) {
    l_0->data[b_k] = l->data[b_k];
  }

  Planner_emxInit_real_T(&l_1, 2);
  b_k = l_1->size[0] * l_1->size[1];
  l_1->size[0] = 1;
  loop_ub = j - k;
  l_1->size[1] = loop_ub;
  Planne_emxEnsureCapacity_real_T(l_1, b_k);
  for (b_k = 0; b_k < loop_ub; b_k++) {
    l_1->data[b_k] = l->data[k + b_k];
  }

  Planner_emxInit_real_T(&l_2, 2);
  b_k = l_2->size[0] * l_2->size[1];
  l_2->size[0] = 1;
  loop_ub = m - n;
  l_2->size[1] = loop_ub;
  Planne_emxEnsureCapacity_real_T(l_2, b_k);
  for (b_k = 0; b_k < loop_ub; b_k++) {
    l_2->data[b_k] = l->data[n + b_k];
  }

  Planner_emxFree_real_T(&l);
  Planner_emxInit_real_T(&alpha_0, 2);
  if (1 > alpha->size[1] - 1) {
    loop_ub = -1;
  } else {
    loop_ub = alpha->size[1] - 2;
  }

  b_k = alpha_0->size[0] * alpha_0->size[1];
  alpha_0->size[0] = 1;
  alpha_0->size[1] = loop_ub + 1;
  Planne_emxEnsureCapacity_real_T(alpha_0, b_k);
  for (b_k = 0; b_k <= loop_ub; b_k++) {
    alpha_0->data[b_k] = alpha->data[b_k];
  }

  Planner_emxInit_real_T(&alpha_1, 2);
  b_k = alpha_1->size[0] * alpha_1->size[1];
  alpha_1->size[0] = 1;
  loop_ub = p - q;
  alpha_1->size[1] = loop_ub;
  Planne_emxEnsureCapacity_real_T(alpha_1, b_k);
  for (b_k = 0; b_k < loop_ub; b_k++) {
    alpha_1->data[b_k] = alpha->data[q + b_k];
  }

  Planner_emxFree_real_T(&alpha);
  Planner_midcurve(z_0, dz_0, l_0, l_1, l_2, alpha_0, alpha_1, znew);
  b_k = Zout->size[0] * Zout->size[1];
  Zout->size[0] = 1;
  Zout->size[1] = (zorig->size[1] << 1) - 1;
  Plann_emxEnsureCapacity_creal_T(Zout, b_k);
  loop_ub = (zorig->size[1] << 1) - 2;
  Planner_emxFree_real_T(&alpha_1);
  Planner_emxFree_real_T(&alpha_0);
  Planner_emxFree_real_T(&l_2);
  Planner_emxFree_real_T(&l_1);
  Planner_emxFree_real_T(&l_0);
  Planner_emxFree_creal_T(&dz_0);
  Planner_emxFree_creal_T(&z_0);
  for (b_k = 0; b_k <= loop_ub; b_k++) {
    Zout->data[b_k].re = 0.0;
    Zout->data[b_k].im = 0.0;
  }

  re = 2.0 * static_cast<real_T>(zorig->size[1]) - 1.0;
  if (1.0 > re) {
    c = 1;
  } else {
    c = 2;
  }

  loop_ub = zorig->size[1];
  for (b_k = 0; b_k < loop_ub; b_k++) {
    Zout->data[c * b_k] = zorig->data[b_k];
  }

  u = (static_cast<uint32_T>(znew->size[1]) << 1) + 1U;
  if (2U > u) {
    c = 0;
    dz_re_tmp = 1;
  } else {
    c = 1;
    dz_re_tmp = 2;
  }

  loop_ub = znew->size[1];
  for (b_k = 0; b_k < loop_ub; b_k++) {
    Zout->data[c + dz_re_tmp * b_k] = znew->data[b_k];
  }

  Planner_emxFree_creal_T(&znew);
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_optimize(const emxArray_creal_T_Planner_T
  *zcurrent, const emxArray_creal_T_Planner_T *zorig, emxArray_creal_T_Planner_T
  *Zout)
{
  emxArray_creal_T_Planner_T *z;
  emxArray_creal_T_Planner_T *d1;
  emxArray_real_T_Planner_T *l1;
  emxArray_creal_T_Planner_T *d2;
  emxArray_real_T_Planner_T *alpha;
  emxArray_real_T_Planner_T *beta;
  creal_T zleft;
  creal_T zright;
  int32_T c;
  int32_T p;
  int32_T s;
  int32_T t;
  int32_T u;
  int32_T b_k;
  int32_T loop_ub;
  emxArray_creal_T_Planner_T *zcurrent_0;
  emxArray_creal_T_Planner_T *d2_0;
  emxArray_real_T_Planner_T *l1_0;
  emxArray_real_T_Planner_T *l1_1;
  emxArray_real_T_Planner_T *l1_2;
  real_T re;
  real_T d2_re;
  real_T d2_im;
  int32_T d2_re_tmp;
  int32_T d1_re_tmp;
  Planner_emxInit_creal_T(&z, 2);
  Planner_endpointpadding(zcurrent, zorig, &zleft, &zright);
  b_k = z->size[0] * z->size[1];
  z->size[0] = 1;
  z->size[1] = zcurrent->size[1] + 2;
  Plann_emxEnsureCapacity_creal_T(z, b_k);
  loop_ub = zcurrent->size[0] * zcurrent->size[1] - 1;
  z->data[0] = zleft;
  for (b_k = 0; b_k <= loop_ub; b_k++) {
    z->data[b_k + 1] = zcurrent->data[b_k];
  }

  Planner_emxInit_creal_T(&d1, 2);
  Planner_emxInit_real_T(&l1, 2);
  z->data[loop_ub + 2] = zright;
  Planner_diff(z, d1);
  b_k = l1->size[0] * l1->size[1];
  l1->size[0] = 1;
  l1->size[1] = d1->size[1];
  Planne_emxEnsureCapacity_real_T(l1, b_k);
  for (b_k = 0; b_k < d1->size[1]; b_k++) {
    l1->data[b_k] = Planner_rt_hypotd_snf(d1->data[b_k].re, d1->data[b_k].im);
  }

  if (3 > z->size[1]) {
    c = 0;
    loop_ub = 0;
  } else {
    c = 2;
    loop_ub = z->size[1];
  }

  Planner_emxInit_creal_T(&d2, 2);
  b_k = d2->size[0] * d2->size[1];
  d2->size[0] = 1;
  loop_ub -= c;
  d2->size[1] = loop_ub;
  Plann_emxEnsureCapacity_creal_T(d2, b_k);
  for (b_k = 0; b_k < loop_ub; b_k++) {
    d2_re_tmp = c + b_k;
    d2->data[b_k].re = z->data[d2_re_tmp].re - z->data[b_k].re;
    d2->data[b_k].im = z->data[d2_re_tmp].im - z->data[b_k].im;
  }

  if (2 > d2->size[1] - 1) {
    c = 0;
    loop_ub = 0;
  } else {
    c = 1;
    loop_ub = d2->size[1] - 1;
  }

  b_k = z->size[0] * z->size[1];
  z->size[0] = 1;
  loop_ub -= c;
  z->size[1] = loop_ub;
  Plann_emxEnsureCapacity_creal_T(z, b_k);
  for (b_k = 0; b_k < loop_ub; b_k++) {
    d2_re_tmp = c + b_k;
    d2_re = d2->data[d2_re_tmp].re;
    d2_im = -d2->data[d2_re_tmp].im;
    re = d2_re * d1->data[b_k].re - d2_im * d1->data[b_k].im;
    d2_re = d2_re * d1->data[b_k].im + d2_im * d1->data[b_k].re;
    z->data[b_k].re = re;
    z->data[b_k].im = d2_re;
  }

  Planner_emxInit_real_T(&alpha, 2);
  b_k = alpha->size[0] * alpha->size[1];
  alpha->size[0] = 1;
  alpha->size[1] = z->size[1];
  Planne_emxEnsureCapacity_real_T(alpha, b_k);
  for (b_k = 0; b_k < z->size[1]; b_k++) {
    alpha->data[b_k] = rt_atan2d_snf(z->data[b_k].im, z->data[b_k].re);
  }

  if (4 > d1->size[1]) {
    c = 0;
    loop_ub = 0;
  } else {
    c = 3;
    loop_ub = d1->size[1];
  }

  if (2 > d2->size[1] - 1) {
    d2_re_tmp = 0;
  } else {
    d2_re_tmp = 1;
  }

  b_k = z->size[0] * z->size[1];
  z->size[0] = 1;
  loop_ub -= c;
  z->size[1] = loop_ub;
  Plann_emxEnsureCapacity_creal_T(z, b_k);
  for (b_k = 0; b_k < loop_ub; b_k++) {
    d1_re_tmp = c + b_k;
    d2_re = d1->data[d1_re_tmp].re;
    d2_im = -d1->data[d1_re_tmp].im;
    d1_re_tmp = d2_re_tmp + b_k;
    re = d2->data[d1_re_tmp].re * d2_re - d2->data[d1_re_tmp].im * d2_im;
    d2_re = d2->data[d1_re_tmp].im * d2_re + d2->data[d1_re_tmp].re * d2_im;
    z->data[b_k].re = re;
    z->data[b_k].im = d2_re;
  }

  Planner_emxFree_creal_T(&d1);
  Planner_emxInit_real_T(&beta, 2);
  b_k = beta->size[0] * beta->size[1];
  beta->size[0] = 1;
  beta->size[1] = z->size[1];
  Planne_emxEnsureCapacity_real_T(beta, b_k);
  for (b_k = 0; b_k < z->size[1]; b_k++) {
    beta->data[b_k] = rt_atan2d_snf(z->data[b_k].im, z->data[b_k].re);
  }

  if (2 > d2->size[1] - 1) {
    c = 0;
    d2_re_tmp = 0;
  } else {
    c = 1;
    d2_re_tmp = d2->size[1] - 1;
  }

  if (2 > l1->size[1] - 2) {
    d1_re_tmp = 0;
    p = 0;
  } else {
    d1_re_tmp = 1;
    p = l1->size[1] - 2;
  }

  if (3 > l1->size[1] - 1) {
    s = 0;
  } else {
    s = 2;
  }

  if (4 > l1->size[1]) {
    u = 0;
    t = 0;
  } else {
    u = 3;
    t = l1->size[1];
  }

  Planner_emxInit_creal_T(&zcurrent_0, 2);
  if (1 > zcurrent->size[1] - 2) {
    loop_ub = -1;
  } else {
    loop_ub = zcurrent->size[1] - 3;
  }

  b_k = zcurrent_0->size[0] * zcurrent_0->size[1];
  zcurrent_0->size[0] = 1;
  zcurrent_0->size[1] = loop_ub + 1;
  Plann_emxEnsureCapacity_creal_T(zcurrent_0, b_k);
  for (b_k = 0; b_k <= loop_ub; b_k++) {
    zcurrent_0->data[b_k] = zcurrent->data[b_k];
  }

  Planner_emxInit_creal_T(&d2_0, 2);
  b_k = d2_0->size[0] * d2_0->size[1];
  d2_0->size[0] = 1;
  loop_ub = d2_re_tmp - c;
  d2_0->size[1] = loop_ub;
  Plann_emxEnsureCapacity_creal_T(d2_0, b_k);
  for (b_k = 0; b_k < loop_ub; b_k++) {
    d2_0->data[b_k] = d2->data[c + b_k];
  }

  Planner_emxFree_creal_T(&d2);
  Planner_emxInit_real_T(&l1_0, 2);
  if (1 > l1->size[1] - 3) {
    loop_ub = -1;
  } else {
    loop_ub = l1->size[1] - 4;
  }

  b_k = l1_0->size[0] * l1_0->size[1];
  l1_0->size[0] = 1;
  l1_0->size[1] = loop_ub + 1;
  Planne_emxEnsureCapacity_real_T(l1_0, b_k);
  for (b_k = 0; b_k <= loop_ub; b_k++) {
    l1_0->data[b_k] = l1->data[b_k];
  }

  Planner_emxInit_real_T(&l1_1, 2);
  b_k = l1_1->size[0] * l1_1->size[1];
  l1_1->size[0] = 1;
  loop_ub = p - d1_re_tmp;
  l1_1->size[1] = loop_ub;
  Planne_emxEnsureCapacity_real_T(l1_1, b_k);
  for (b_k = 0; b_k < loop_ub; b_k++) {
    l1_1->data[b_k] = l1->data[d1_re_tmp + b_k] + l1->data[s + b_k];
  }

  Planner_emxInit_real_T(&l1_2, 2);
  b_k = l1_2->size[0] * l1_2->size[1];
  l1_2->size[0] = 1;
  loop_ub = t - u;
  l1_2->size[1] = loop_ub;
  Planne_emxEnsureCapacity_real_T(l1_2, b_k);
  for (b_k = 0; b_k < loop_ub; b_k++) {
    l1_2->data[b_k] = l1->data[u + b_k];
  }

  Planner_emxFree_real_T(&l1);
  Planner_midcurve(zcurrent_0, d2_0, l1_0, l1_1, l1_2, alpha, beta, z);
  b_k = Zout->size[0] * Zout->size[1];
  Zout->size[0] = 1;
  Zout->size[1] = z->size[1] + 2;
  Plann_emxEnsureCapacity_creal_T(Zout, b_k);
  Zout->data[0] = zorig->data[0];
  loop_ub = z->size[0] * z->size[1];
  Planner_emxFree_real_T(&l1_2);
  Planner_emxFree_real_T(&l1_1);
  Planner_emxFree_real_T(&l1_0);
  Planner_emxFree_creal_T(&d2_0);
  Planner_emxFree_creal_T(&zcurrent_0);
  Planner_emxFree_real_T(&beta);
  Planner_emxFree_real_T(&alpha);
  for (b_k = 0; b_k < loop_ub; b_k++) {
    Zout->data[b_k + 1] = z->data[b_k];
  }

  Zout->data[z->size[0] * z->size[1] + 1] = zorig->data[zorig->size[1] - 1];
  re = static_cast<real_T>(zcurrent->size[1] - zorig->size[1]) /
    (static_cast<real_T>(zorig->size[1]) - 1.0) + 1.0;
  Planner_emxFree_creal_T(&z);
  if ((re == 0.0) || (0.0 > re)) {
    c = 1;
  } else {
    c = static_cast<int32_T>(static_cast<real_T>(zcurrent->size[1] - zorig->
      size[1]) / (static_cast<real_T>(zorig->size[1]) - 1.0) + 1.0);
  }

  loop_ub = zorig->size[1];
  for (b_k = 0; b_k < loop_ub; b_k++) {
    Zout->data[c * b_k] = zorig->data[b_k];
  }
}

void PlannerModelClass::Plan_emxFreeStruct_cell_wrap_38(cell_wrap_38_Planner_T
  *pStruct)
{
  Planner_emxFree_creal_T(&pStruct->f1);
}

void PlannerModelClass::Plan_emxFreeMatrix_cell_wrap_38(cell_wrap_38_Planner_T
  pMatrix[11])
{
  int32_T i;
  for (i = 0; i < 11; i++) {
    Plan_emxFreeStruct_cell_wrap_38(&pMatrix[i]);
  }
}

void PlannerModelClass::Plan_emxInitStruct_cell_wrap_39(cell_wrap_39_Planner_T
  *pStruct)
{
  Planner_emxInit_real_T(&pStruct->f1, 2);
}

void PlannerModelClass::Plan_emxInitMatrix_cell_wrap_39(cell_wrap_39_Planner_T
  *pMatrix)
{
  Plan_emxInitStruct_cell_wrap_39(pMatrix);
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
boolean_T PlannerModelClass::Planner_isequal(const emxArray_real_T_Planner_T
  *varargin_1, const emxArray_real_T_Planner_T *varargin_2)
{
  boolean_T p;
  int32_T k;
  boolean_T d_p;
  boolean_T exitg1;
  p = false;
  d_p = false;
  if (varargin_1->size[1] == varargin_2->size[1]) {
    d_p = true;
  }

  if (d_p && (varargin_1->size[1] != 0) && (varargin_2->size[1] != 0)) {
    k = 0;
    exitg1 = false;
    while ((!exitg1) && (k <= varargin_2->size[1] - 1)) {
      if (!(varargin_1->data[k] == varargin_2->data[k])) {
        d_p = false;
        exitg1 = true;
      } else {
        k++;
      }
    }
  }

  if (d_p) {
    p = true;
  }

  return p;
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_exp(emxArray_creal_T_Planner_T *x)
{
  Planner_B.nx_k = x->size[0];
  Planner_B.b_k_p = 0;
  while (Planner_B.b_k_p <= Planner_B.nx_k - 1) {
    if (x->data[Planner_B.b_k_p].im == 0.0) {
      Planner_B.b_x_re = exp(x->data[Planner_B.b_k_p].re);
      Planner_B.r = 0.0;
    } else if (rtIsInf(x->data[Planner_B.b_k_p].im) && rtIsInf(x->
                data[Planner_B.b_k_p].re) && (x->data[Planner_B.b_k_p].re < 0.0))
    {
      Planner_B.b_x_re = 0.0;
      Planner_B.r = 0.0;
    } else {
      Planner_B.r = exp(x->data[Planner_B.b_k_p].re / 2.0);
      Planner_B.b_x_re = Planner_B.r * cos(x->data[Planner_B.b_k_p].im) *
        Planner_B.r;
      Planner_B.r *= Planner_B.r * sin(x->data[Planner_B.b_k_p].im);
    }

    x->data[Planner_B.b_k_p].re = Planner_B.b_x_re;
    x->data[Planner_B.b_k_p].im = Planner_B.r;
    Planner_B.b_k_p++;
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_power(const emxArray_real_T_Planner_T *a,
  emxArray_real_T_Planner_T *y)
{
  emxArray_real_T_Planner_T *z1;
  int32_T k;
  int32_T loop_ub;
  Planner_emxInit_real_T(&z1, 1);
  k = y->size[0];
  y->size[0] = a->size[0];
  Planne_emxEnsureCapacity_real_T(y, k);
  k = z1->size[0];
  z1->size[0] = y->size[0];
  Planne_emxEnsureCapacity_real_T(z1, k);
  loop_ub = y->size[0];
  for (k = 0; k < loop_ub; k++) {
    z1->data[k] = y->data[k];
  }

  for (k = 0; k < y->size[0]; k++) {
    z1->data[k] = a->data[k] * a->data[k];
  }

  k = y->size[0];
  y->size[0] = z1->size[0];
  Planne_emxEnsureCapacity_real_T(y, k);
  loop_ub = z1->size[0];
  for (k = 0; k < loop_ub; k++) {
    y->data[k] = z1->data[k];
  }

  Planner_emxFree_real_T(&z1);
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_repmat(const emxArray_real_T_Planner_T *a,
  emxArray_real_T_Planner_T *b)
{
  int32_T nrows;
  int32_T ibtile;
  int32_T k;
  int32_T outsize_idx_0;
  outsize_idx_0 = a->size[0];
  nrows = b->size[0] * b->size[1];
  b->size[0] = outsize_idx_0;
  b->size[1] = 25;
  Planne_emxEnsureCapacity_real_T(b, nrows);
  nrows = a->size[0];
  for (outsize_idx_0 = 0; outsize_idx_0 < 25; outsize_idx_0++) {
    ibtile = outsize_idx_0 * nrows;
    for (k = 0; k < nrows; k++) {
      b->data[ibtile + k] = a->data[k];
    }
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_fetchAgrad(const emxArray_real_T_Planner_T *x,
  const emxArray_real_T_Planner_T *y, emxArray_real_T_Planner_T *a,
  emxArray_real_T_Planner_T *dadx, emxArray_real_T_Planner_T *dady)
{
  emxArray_real_T_Planner_T *u;
  emxArray_real_T_Planner_T *v;
  int32_T n;
  emxArray_real_T_Planner_T *dadr;
  real_T i;
  real_T j;
  emxArray_real_T_Planner_T *result;
  emxArray_real_T_Planner_T *varargin_2;
  emxArray_real_T_Planner_T *b_x;
  emxArray_real_T_Planner_T *c_x;
  boolean_T empty_non_axis_sizes;
  int32_T c_k;
  real_T i_0;
  int32_T loop_ub;
  int32_T empty_non_axis_sizes_0;
  uint32_T b_idx_0;
  int32_T subsb_idx_0;
  int32_T u0;
  static const real_T b_c[351] = { -1.5361481088532109E-40,
    -5.1782003708968662E-38, 5.8080516979367073E-38, -6.2922109794702842E-36,
    1.7744129415359022E-35, -9.8266873453160865E-36, -3.0557011816989596E-34,
    1.9988681524430764E-33, -2.7007621230825949E-33, 9.6497076628562535E-34,
    -8.50146594503621E-33, 8.7613736854720049E-32, -2.8258679893784358E-31,
    2.3637604856716169E-31, -5.8556266604372106E-32, -1.2863962524996432E-31,
    2.229093841830142E-30, -1.1057059963507232E-29, 2.3139349101185755E-29,
    -1.2630223562649489E-29, 2.0068564650639364E-30, -1.1052377502159136E-30,
    3.0309726719642508E-29, -2.57153235020298E-28, 7.9357820762496212E-28,
    -1.1834423538462616E-27, 3.7518152500494656E-28, -9.5988758699827141E-30,
    -5.8444661902772888E-30, 2.2799302267031842E-28, -3.118708591261201E-27,
    1.6937953593997347E-26, -3.4234259338177584E-26, 3.675290577810477E-26,
    -1.6183294340108731E-27, -2.9209077909746285E-27, -2.0493494333051533E-29,
    1.0232091530758262E-27, -2.0119872415420161E-26, 1.8157191663212143E-25,
    -6.8278782273948665E-25, 7.9289707228553727E-25, -5.1713140278139824E-25,
    -3.5757401738269863E-25, 1.7191521549607673E-25, -5.001307006229815E-29,
    2.9234616420394369E-27, -7.3372627735809734E-26, 9.6978563886575261E-25,
    -6.3976458551757164E-24, 1.6073455072306433E-23, -7.37463587795066E-25,
    -7.0522343048774666E-24, 1.4805755563608624E-23, -5.1965352404273039E-24,
    -8.5391792173019132E-29, 5.4962692899068422E-27, -1.5546891778194411E-25,
    2.6049795261751296E-24, -2.6172058881327836E-23, 1.2985982037510549E-22,
    -1.423772303418446E-22, -5.8282903661876709E-22, 4.1133508360308628E-22,
    -1.742659308147939E-22, 8.07786256209318E-23, -9.7738126735700558E-29,
    6.6212355845436972E-27, -1.7707072436748613E-25, 2.8057133511879665E-24,
    -3.4869970759687543E-23, 3.0241871214865029E-22, -9.92012310209099E-22,
    -3.2149566866116185E-21, 1.8710249707031661E-20, -1.2453541845369618E-21,
    -7.5062472154050874E-21, 2.8499865852964518E-22, -6.9207112182904389E-29,
    4.4179830835754724E-27, -4.4762524882779791E-26, -2.450817653228083E-24,
    7.1914140604820392E-23, -7.2673875098954476E-22, 3.3571441047866719E-21,
    -1.5906878744538782E-20, 1.0715370660853569E-19, -2.1813900762258771E-19,
    -3.7882773476137619E-19, 4.4188357957185649E-19, -5.2046323054922296E-20,
    -2.8170935396816464E-29, 7.8914114794548443E-28, 1.528966070127476E-25,
    -1.1332880987718864E-23, 3.3104475572268851E-22, -4.9647512138578754E-21,
    3.9715384015216385E-20, -1.6290821269847189E-19, 3.36612516663913E-19,
    -3.36275918384194E-19, -2.8323208988729979E-18, 1.5348780107717589E-17,
    -1.2231243924447674E-17, 1.5460269152965008E-18, -1.0350259940425787E-29,
    -4.7414043171551787E-28, 1.9707672417753685E-25, -1.4495788889042659E-23,
    5.1378340796211685E-22, -1.0210774519786583E-20, 1.165542649503511E-19,
    -7.1421779330877591E-19, 1.6365283191176908E-18, 4.9170568130837211E-18,
    -4.4186234291063853E-17, 1.6247947613884891E-16, -3.4187835062780104E-16,
    2.2495563268135524E-16, -2.8304172442233909E-17, -9.54190907880087E-30,
    4.33416352213585E-28, 7.30606772876727E-26, -8.4789175470441986E-24,
    3.9746370968729408E-22, -1.0350198533651566E-20, 1.589371276512773E-19,
    -1.3721089740423357E-18, 4.7868869804965763E-18, 1.9699426816042335E-17,
    -2.7595647699194014E-16, 1.2612122765846683E-15, -3.3199758280144047E-15,
    5.1284109097493322E-15, -2.9773954125181772E-15, 3.6686222388116938E-16,
    -7.13761114432792E-30, 8.6070327678610011E-28, -2.5253411261423782E-26,
    -1.429985806399278E-24, 1.4200678258817658E-22, -5.2901273901739912E-21,
    1.0879148930261737E-19, -1.2468905412479112E-18, 5.651703115185149E-18,
    4.073824764700649E-17, -7.7193016891576893E-16, 5.1280294092344238E-15,
    -1.8830251965098877E-14, 4.2082102420983456E-14, -5.4816521831539046E-14,
    2.9056289127761095E-14, -3.5049036301087839E-15, -2.7032712394278119E-30,
    4.4439845217679321E-28, -2.8561533629781625E-26, 7.4263493149653183E-25,
    7.7648205291611823E-24, -1.1313407629960782E-21, 3.4992489982228452E-20,
    -5.11237062122324E-19, 1.9082838069139238E-18, 6.02161124473958E-17,
    -1.1855133738581856E-15, 1.0647602057665829E-14, -5.5915318620809614E-14,
    1.8096099090326831E-13, -3.6385985586845819E-13, 4.2410069501559273E-13,
    -2.106362282048389E-13, 2.4385529408308407E-14, -4.8547818044528891E-31,
    9.5570081279537094E-29, -7.8572054752482576E-27, 3.3174769183447452E-25,
    -6.2142341258768858E-24, -5.0991712996566211E-23, 5.1392990708290932E-21,
    -8.807706142947147E-20, -5.8182766640448854E-19, 5.1419279154935842E-17,
    -1.04407697522146E-15, 1.1898094238539857E-14, -8.5367937011271162E-14,
    3.9513126620957262E-13, -1.1748533341492665E-12, 2.1917257282808794E-12,
    -2.3566809884820566E-12, 1.0795020408261728E-12, -1.5837465906955864E-13,
    -2.7533507225420422E-32, 5.7619182837708977E-30, -4.6471657116787863E-28,
    1.4048422360791874E-26, 3.7650962241144584E-25, -4.9228435831327322E-23,
    1.9071729205179347E-21, -3.3490783882201909E-20, -7.018689437542322E-20,
    1.8324124104655822E-17, -4.7883976550407734E-16, 7.0487303907715931E-15,
    -6.735734123826801E-14, 4.3114382655453385E-13, -1.8436618496422663E-12,
    5.1655481921478335E-12, -9.1498502333527442E-12, 9.53768065186612E-12,
    -5.5096965823391316E-12, -1.9256688414961511E-12, 2.6993907913031997E-33,
    -8.3658508533748674E-31, 1.2360111759498158E-28, -1.1391057286564071E-26,
    7.1943116140837765E-25, -3.2278401611187206E-23, 1.0313736180462972E-21,
    -2.2595952680170383E-20, 2.9013328570466337E-19, -1.4189880636575127E-19,
    -8.2575877751974837E-17, 1.9535524420193836E-15, -2.60333162544509E-14,
    2.2905798368369833E-13, -1.3730942326110817E-12, 5.5797967300488639E-12,
    -1.5044456366394642E-11, 2.5612747661164289E-11, -1.9627816796196334E-11,
    -2.8036172295220303E-11, -1.9615478304946413E-10, 3.8934925377973957E-34,
    -1.2639609126235819E-31, 1.9287682878359229E-29, -1.8332237204928374E-27,
    1.2092531131064511E-25, -5.8236835135326278E-24, 2.0915581782354698E-22,
    -5.5964099612773872E-21, 1.0833579869797173E-19, -1.3736666335311385E-18,
    6.6209633655847283E-18, 1.4362053626673917E-16, -4.0159095765450877E-15,
    5.320276578988179E-14, -4.5399145021925304E-13, 2.6343951113716903E-12,
    -1.0426603808524378E-11, 2.7378813158203465E-11, -2.4213032965198892E-11,
    -6.43589148489966E-11, 8.7111108876109732E-11, -1.58880825805031E-8,
    1.2049379324305816E-35, -4.3610770108214582E-33, 7.4936434757448969E-31,
    -8.1105245364317889E-29, 6.1705088386370215E-27, -3.480752271664829E-25,
    1.4948191338667704E-23, -4.9368146563727049E-22, 1.2499110582545291E-20,
    -2.3793207120554828E-19, 3.2322327482741956E-18, -2.6498507726404211E-17,
    7.8731033015748051E-18, 3.2775331491296092E-15, -5.1807698267687295E-14,
    4.62732644627914E-13, -2.7239785524170987E-12, 1.0896716883650769E-11,
    -1.8645986337651637E-11, 2.5459617591435155E-12, -1.3347654837468073E-8,
    1.3161132276731047E-7, -1.3227534741608429E-6, -9.7984625010885519E-38,
    3.2900432333335651E-35, -4.4581754057254838E-33, 2.5824817729473294E-31,
    5.2049615357860253E-30, -2.1583876518311414E-27, 1.9476950757610683E-25,
    -1.0716316264212252E-23, 4.1440657240625748E-22, -1.1817624319451798E-20,
    2.5249339155046378E-19, -4.0233948389965105E-18, 4.64169135391771E-17,
    -3.5476759515651092E-16, 1.1999262837080123E-15, 8.516412269170767E-15,
    -1.527199343162684E-13, 1.1449867637138848E-12, -3.6599461401055181E-12,
    -4.6103940452468584E-11, -4.7424213964325014E-9, 1.4095535848735113E-8,
    1.1415162393763462E-5, -0.00011904761791914855, -7.7487127476207258E-39,
    3.1576790378728681E-36, -5.9250135047007422E-34, 6.7643789484475193E-32,
    -5.220570875188387E-30, 2.8506788574160792E-28, -1.1098370767710674E-26,
    2.9468645436878283E-25, -4.2328657438375513E-24, -3.3901276335768838E-23,
    3.8407990599986091E-21, -1.1933448342985106E-19, 2.3702576054378613E-18,
    -3.3709086299905129E-17, 3.5240422748635714E-16, -2.688297081936284E-15,
    1.4426938768292247E-14, -4.5785087028675909E-14, 1.6710103243486247E-14,
    -1.1024143067873009E-11, -3.3079062392811025E-10, 2.8376658214791753E-8,
    2.8265347449301076E-6, 3.9682541488440042E-5, -0.016666666666889381,
    -8.6841596356231729E-42, 3.1939131296905081E-39, -4.8490390875687847E-37,
    3.2729122440862841E-35, 5.3980586162289553E-34, -3.3686936226391223E-31,
    3.7197707807256541E-29, -2.5380412938111731E-27, 1.2494404817163045E-25,
    -4.6966036280739172E-24, 1.3852307187625331E-22, -3.2509821682467773E-21,
    6.1100085267801761E-20, -9.20594856358596E-19, 1.1081925404564449E-17,
    -1.0575868027372313E-16, 7.920139233623936E-16, -4.5514965597202215E-15,
    1.3296256931854534E-14, -3.345171633728989E-13, 1.7101904098836834E-11,
    2.4300392651460408E-9, 4.6155748216027864E-8, -1.5460729722609369E-5,
    -0.00238095238099261, 1.0000000000000047 };

  Planner_emxInit_real_T(&u, 1);
  subsb_idx_0 = u->size[0];
  u->size[0] = x->size[0];
  Planne_emxEnsureCapacity_real_T(u, subsb_idx_0);
  loop_ub = x->size[0];
  for (subsb_idx_0 = 0; subsb_idx_0 < loop_ub; subsb_idx_0++) {
    u->data[subsb_idx_0] = x->data[subsb_idx_0] - y->data[subsb_idx_0];
  }

  Planner_emxInit_real_T(&v, 1);
  subsb_idx_0 = v->size[0];
  v->size[0] = x->size[0];
  Planne_emxEnsureCapacity_real_T(v, subsb_idx_0);
  loop_ub = x->size[0];
  for (subsb_idx_0 = 0; subsb_idx_0 < loop_ub; subsb_idx_0++) {
    v->data[subsb_idx_0] = x->data[subsb_idx_0] + y->data[subsb_idx_0];
  }

  Planner_emxInit_real_T(&dadr, 1);
  Planner_emxInit_real_T(&result, 2);
  Planner_emxInit_real_T(&varargin_2, 2);
  n = 350;
  b_idx_0 = static_cast<uint32_T>(x->size[0]);
  Planner_power(u, dadr);
  Planner_repmat(dadr, varargin_2);
  if (static_cast<int32_T>(b_idx_0) != 0) {
    u0 = static_cast<int32_T>(b_idx_0);
  } else if (varargin_2->size[0] != 0) {
    u0 = varargin_2->size[0];
  } else {
    u0 = static_cast<int32_T>(b_idx_0);
    if (u0 <= 0) {
      u0 = 0;
    }
  }

  empty_non_axis_sizes = (u0 == 0);
  if (empty_non_axis_sizes) {
    loop_ub = 1;
    empty_non_axis_sizes_0 = 25;
  } else {
    loop_ub = (static_cast<int32_T>(b_idx_0) != 0);
    if (varargin_2->size[0] != 0) {
      empty_non_axis_sizes_0 = 25;
    } else {
      empty_non_axis_sizes_0 = 0;
    }
  }

  subsb_idx_0 = result->size[0] * result->size[1];
  result->size[0] = u0;
  result->size[1] = loop_ub + empty_non_axis_sizes_0;
  Planne_emxEnsureCapacity_real_T(result, subsb_idx_0);
  loop_ub *= u0;
  if (empty_non_axis_sizes) {
    empty_non_axis_sizes_0 = 25;
  } else if (varargin_2->size[0] != 0) {
    empty_non_axis_sizes_0 = 25;
  } else {
    empty_non_axis_sizes_0 = 0;
  }

  u0 = u0 * empty_non_axis_sizes_0 - 1;
  for (subsb_idx_0 = 0; subsb_idx_0 < loop_ub; subsb_idx_0++) {
    result->data[subsb_idx_0] = 1.0;
  }

  for (subsb_idx_0 = 0; subsb_idx_0 <= u0; subsb_idx_0++) {
    result->data[subsb_idx_0 + loop_ub] = varargin_2->data[subsb_idx_0];
  }

  Planner_emxInit_real_T(&b_x, 2);
  subsb_idx_0 = b_x->size[0] * b_x->size[1];
  b_x->size[0] = result->size[0];
  b_x->size[1] = result->size[1];
  Planne_emxEnsureCapacity_real_T(b_x, subsb_idx_0);
  loop_ub = result->size[0] * result->size[1] - 1;
  for (subsb_idx_0 = 0; subsb_idx_0 <= loop_ub; subsb_idx_0++) {
    b_x->data[subsb_idx_0] = result->data[subsb_idx_0];
  }

  if ((result->size[0] != 0) && (result->size[1] != 0)) {
    for (u0 = 0; u0 <= result->size[1] - 2; u0++) {
      empty_non_axis_sizes_0 = b_x->size[0];
      for (c_k = 0; c_k < empty_non_axis_sizes_0; c_k++) {
        subsb_idx_0 = c_k + 1;
        loop_ub = u0 + 1;
        b_x->data[(subsb_idx_0 + b_x->size[0] * loop_ub) - 1] *= b_x->data
          [b_x->size[0] * u0 + c_k];
      }
    }
  }

  Planner_power(v, dadr);
  Planner_repmat(dadr, varargin_2);
  if (static_cast<int32_T>(b_idx_0) != 0) {
    u0 = static_cast<int32_T>(b_idx_0);
  } else if (varargin_2->size[0] != 0) {
    u0 = varargin_2->size[0];
  } else {
    u0 = static_cast<int32_T>(b_idx_0);
    if (u0 <= 0) {
      u0 = 0;
    }
  }

  empty_non_axis_sizes = (u0 == 0);
  if (empty_non_axis_sizes) {
    loop_ub = 1;
    empty_non_axis_sizes_0 = 25;
  } else {
    loop_ub = (static_cast<int32_T>(b_idx_0) != 0);
    if (varargin_2->size[0] != 0) {
      empty_non_axis_sizes_0 = 25;
    } else {
      empty_non_axis_sizes_0 = 0;
    }
  }

  subsb_idx_0 = result->size[0] * result->size[1];
  result->size[0] = u0;
  result->size[1] = loop_ub + empty_non_axis_sizes_0;
  Planne_emxEnsureCapacity_real_T(result, subsb_idx_0);
  loop_ub *= u0;
  if (empty_non_axis_sizes) {
    empty_non_axis_sizes_0 = 25;
  } else if (varargin_2->size[0] != 0) {
    empty_non_axis_sizes_0 = 25;
  } else {
    empty_non_axis_sizes_0 = 0;
  }

  u0 = u0 * empty_non_axis_sizes_0 - 1;
  for (subsb_idx_0 = 0; subsb_idx_0 < loop_ub; subsb_idx_0++) {
    result->data[subsb_idx_0] = 1.0;
  }

  for (subsb_idx_0 = 0; subsb_idx_0 <= u0; subsb_idx_0++) {
    result->data[subsb_idx_0 + loop_ub] = varargin_2->data[subsb_idx_0];
  }

  Planner_emxFree_real_T(&varargin_2);
  Planner_emxInit_real_T(&c_x, 2);
  subsb_idx_0 = c_x->size[0] * c_x->size[1];
  c_x->size[0] = result->size[0];
  c_x->size[1] = result->size[1];
  Planne_emxEnsureCapacity_real_T(c_x, subsb_idx_0);
  loop_ub = result->size[0] * result->size[1] - 1;
  for (subsb_idx_0 = 0; subsb_idx_0 <= loop_ub; subsb_idx_0++) {
    c_x->data[subsb_idx_0] = result->data[subsb_idx_0];
  }

  if ((result->size[0] != 0) && (result->size[1] != 0)) {
    for (u0 = 0; u0 <= result->size[1] - 2; u0++) {
      empty_non_axis_sizes_0 = c_x->size[0];
      for (c_k = 0; c_k < empty_non_axis_sizes_0; c_k++) {
        subsb_idx_0 = c_k + 1;
        loop_ub = u0 + 1;
        c_x->data[(subsb_idx_0 + c_x->size[0] * loop_ub) - 1] *= c_x->data
          [c_x->size[0] * u0 + c_k];
      }
    }
  }

  Planner_emxFree_real_T(&result);
  subsb_idx_0 = a->size[0];
  a->size[0] = static_cast<int32_T>(b_idx_0);
  Planne_emxEnsureCapacity_real_T(a, subsb_idx_0);
  loop_ub = static_cast<int32_T>(b_idx_0);
  for (subsb_idx_0 = 0; subsb_idx_0 < loop_ub; subsb_idx_0++) {
    a->data[subsb_idx_0] = 0.0;
  }

  subsb_idx_0 = dadr->size[0];
  dadr->size[0] = static_cast<int32_T>(b_idx_0);
  Planne_emxEnsureCapacity_real_T(dadr, subsb_idx_0);
  loop_ub = static_cast<int32_T>(b_idx_0);
  for (subsb_idx_0 = 0; subsb_idx_0 < loop_ub; subsb_idx_0++) {
    dadr->data[subsb_idx_0] = 0.0;
  }

  subsb_idx_0 = dady->size[0];
  dady->size[0] = static_cast<int32_T>(b_idx_0);
  Planne_emxEnsureCapacity_real_T(dady, subsb_idx_0);
  loop_ub = static_cast<int32_T>(b_idx_0);
  for (subsb_idx_0 = 0; subsb_idx_0 < loop_ub; subsb_idx_0++) {
    dady->data[subsb_idx_0] = 0.0;
  }

  i = 0.0;
  j = 0.0;
  while (n + 1 > 0) {
    u0 = static_cast<int32_T>(i + 1.0);
    empty_non_axis_sizes_0 = static_cast<int32_T>(j + 1.0);
    subsb_idx_0 = a->size[0];
    Planne_emxEnsureCapacity_real_T(a, subsb_idx_0);
    loop_ub = a->size[0];
    for (subsb_idx_0 = 0; subsb_idx_0 < loop_ub; subsb_idx_0++) {
      a->data[subsb_idx_0] += b_x->data[(u0 - 1) * b_x->size[0] + subsb_idx_0] *
        b_c[n] * c_x->data[(empty_non_axis_sizes_0 - 1) * c_x->size[0] +
        subsb_idx_0];
    }

    if (i > 0.0) {
      i_0 = (i + 1.0) * b_c[n];
      c_k = static_cast<int32_T>(i);
      subsb_idx_0 = dadr->size[0];
      Planne_emxEnsureCapacity_real_T(dadr, subsb_idx_0);
      loop_ub = dadr->size[0];
      for (subsb_idx_0 = 0; subsb_idx_0 < loop_ub; subsb_idx_0++) {
        dadr->data[subsb_idx_0] += b_x->data[(c_k - 1) * b_x->size[0] +
          subsb_idx_0] * i_0 * c_x->data[(empty_non_axis_sizes_0 - 1) *
          c_x->size[0] + subsb_idx_0];
      }
    }

    if (j > 0.0) {
      i_0 = (j + 1.0) * b_c[n];
      empty_non_axis_sizes_0 = static_cast<int32_T>(j);
      subsb_idx_0 = dady->size[0];
      Planne_emxEnsureCapacity_real_T(dady, subsb_idx_0);
      loop_ub = dady->size[0];
      for (subsb_idx_0 = 0; subsb_idx_0 < loop_ub; subsb_idx_0++) {
        dady->data[subsb_idx_0] += b_x->data[(u0 - 1) * b_x->size[0] +
          subsb_idx_0] * i_0 * c_x->data[(empty_non_axis_sizes_0 - 1) *
          c_x->size[0] + subsb_idx_0];
      }
    }

    j++;
    if (i + j > 25.0) {
      i++;
      j = 0.0;
    }

    n--;
  }

  Planner_emxFree_real_T(&c_x);
  Planner_emxFree_real_T(&b_x);
  subsb_idx_0 = dady->size[0];
  Planne_emxEnsureCapacity_real_T(dady, subsb_idx_0);
  loop_ub = dady->size[0];
  for (subsb_idx_0 = 0; subsb_idx_0 < loop_ub; subsb_idx_0++) {
    dady->data[subsb_idx_0] *= v->data[subsb_idx_0];
  }

  subsb_idx_0 = dadr->size[0];
  Planne_emxEnsureCapacity_real_T(dadr, subsb_idx_0);
  loop_ub = dadr->size[0];
  for (subsb_idx_0 = 0; subsb_idx_0 < loop_ub; subsb_idx_0++) {
    dadr->data[subsb_idx_0] *= u->data[subsb_idx_0];
  }

  Planner_emxFree_real_T(&u);
  subsb_idx_0 = dadx->size[0];
  dadx->size[0] = v->size[0];
  Planne_emxEnsureCapacity_real_T(dadx, subsb_idx_0);
  loop_ub = v->size[0];
  for (subsb_idx_0 = 0; subsb_idx_0 < loop_ub; subsb_idx_0++) {
    dadx->data[subsb_idx_0] = (2.0 * v->data[subsb_idx_0] * (dady->
      data[subsb_idx_0] + dadr->data[subsb_idx_0]) + a->data[subsb_idx_0]) * 3.0;
  }

  subsb_idx_0 = dady->size[0];
  dady->size[0] = v->size[0];
  Planne_emxEnsureCapacity_real_T(dady, subsb_idx_0);
  loop_ub = v->size[0];
  for (subsb_idx_0 = 0; subsb_idx_0 < loop_ub; subsb_idx_0++) {
    dady->data[subsb_idx_0] = (2.0 * v->data[subsb_idx_0] * (dady->
      data[subsb_idx_0] - dadr->data[subsb_idx_0]) + a->data[subsb_idx_0]) * 3.0;
  }

  Planner_emxFree_real_T(&dadr);
  subsb_idx_0 = a->size[0];
  a->size[0] = v->size[0];
  Planne_emxEnsureCapacity_real_T(a, subsb_idx_0);
  loop_ub = v->size[0];
  for (subsb_idx_0 = 0; subsb_idx_0 < loop_ub; subsb_idx_0++) {
    a->data[subsb_idx_0] *= 3.0 * v->data[subsb_idx_0];
  }

  Planner_emxFree_real_T(&v);
}

void PlannerModelClass::Planner_emxInit_int32_T(emxArray_int32_T_Planner_T
  **pEmxArray, int32_T numDimensions)
{
  emxArray_int32_T_Planner_T *emxArray;
  *pEmxArray = (emxArray_int32_T_Planner_T *)malloc(sizeof
    (emxArray_int32_T_Planner_T));
  emxArray = *pEmxArray;
  emxArray->data = (int32_T *)NULL;
  emxArray->numDimensions = numDimensions;
  emxArray->size = (int32_T *)malloc(sizeof(int32_T) * numDimensions);
  emxArray->allocatedSize = 0;
  emxArray->canFreeData = true;
  for (Planner_B.i_p2 = 0; Planner_B.i_p2 < numDimensions; Planner_B.i_p2++) {
    emxArray->size[Planner_B.i_p2] = 0;
  }
}

void PlannerModelClass::Plann_emxEnsureCapacity_int32_T
  (emxArray_int32_T_Planner_T *emxArray, int32_T oldNumel)
{
  void *newData;
  if (oldNumel < 0) {
    oldNumel = 0;
  }

  Planner_B.newNumel_g = 1;
  for (Planner_B.i_n = 0; Planner_B.i_n < emxArray->numDimensions; Planner_B.i_n
       ++) {
    Planner_B.newNumel_g *= emxArray->size[Planner_B.i_n];
  }

  if (Planner_B.newNumel_g > emxArray->allocatedSize) {
    Planner_B.i_n = emxArray->allocatedSize;
    if (Planner_B.i_n < 16) {
      Planner_B.i_n = 16;
    }

    while (Planner_B.i_n < Planner_B.newNumel_g) {
      if (Planner_B.i_n > 1073741823) {
        Planner_B.i_n = MAX_int32_T;
      } else {
        Planner_B.i_n <<= 1;
      }
    }

    newData = calloc(static_cast<uint32_T>(Planner_B.i_n), sizeof(int32_T));
    if (emxArray->data != NULL) {
      memcpy(newData, emxArray->data, sizeof(int32_T) * oldNumel);
      if (emxArray->canFreeData) {
        free(emxArray->data);
      }
    }

    emxArray->data = (int32_T *)newData;
    emxArray->allocatedSize = Planner_B.i_n;
    emxArray->canFreeData = true;
  }
}

void PlannerModelClass::Planner_emxInit_uint32_T(emxArray_uint32_T_Planner_T
  **pEmxArray, int32_T numDimensions)
{
  emxArray_uint32_T_Planner_T *emxArray;
  *pEmxArray = (emxArray_uint32_T_Planner_T *)malloc(sizeof
    (emxArray_uint32_T_Planner_T));
  emxArray = *pEmxArray;
  emxArray->data = (uint32_T *)NULL;
  emxArray->numDimensions = numDimensions;
  emxArray->size = (int32_T *)malloc(sizeof(int32_T) * numDimensions);
  emxArray->allocatedSize = 0;
  emxArray->canFreeData = true;
  for (Planner_B.i_k = 0; Planner_B.i_k < numDimensions; Planner_B.i_k++) {
    emxArray->size[Planner_B.i_k] = 0;
  }
}

void PlannerModelClass::Plan_emxEnsureCapacity_uint32_T
  (emxArray_uint32_T_Planner_T *emxArray, int32_T oldNumel)
{
  void *newData;
  if (oldNumel < 0) {
    oldNumel = 0;
  }

  Planner_B.newNumel_d = 1;
  for (Planner_B.i_na = 0; Planner_B.i_na < emxArray->numDimensions;
       Planner_B.i_na++) {
    Planner_B.newNumel_d *= emxArray->size[Planner_B.i_na];
  }

  if (Planner_B.newNumel_d > emxArray->allocatedSize) {
    Planner_B.i_na = emxArray->allocatedSize;
    if (Planner_B.i_na < 16) {
      Planner_B.i_na = 16;
    }

    while (Planner_B.i_na < Planner_B.newNumel_d) {
      if (Planner_B.i_na > 1073741823) {
        Planner_B.i_na = MAX_int32_T;
      } else {
        Planner_B.i_na <<= 1;
      }
    }

    newData = calloc(static_cast<uint32_T>(Planner_B.i_na), sizeof(uint32_T));
    if (emxArray->data != NULL) {
      memcpy(newData, emxArray->data, sizeof(uint32_T) * oldNumel);
      if (emxArray->canFreeData) {
        free(emxArray->data);
      }
    }

    emxArray->data = (uint32_T *)newData;
    emxArray->allocatedSize = Planner_B.i_na;
    emxArray->canFreeData = true;
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_abs(const emxArray_real_T_Planner_T *x,
  emxArray_real_T_Planner_T *y)
{
  Planner_B.k_oy = y->size[0];
  y->size[0] = x->size[0];
  Planne_emxEnsureCapacity_real_T(y, Planner_B.k_oy);
  Planner_B.k_oy = 0;
  while (Planner_B.k_oy <= x->size[0] - 1) {
    y->data[Planner_B.k_oy] = fabs(x->data[Planner_B.k_oy]);
    Planner_B.k_oy++;
  }
}

void PlannerModelClass::Planner_emxFree_int32_T(emxArray_int32_T_Planner_T
  **pEmxArray)
{
  if (*pEmxArray != (emxArray_int32_T_Planner_T *)NULL) {
    if (((*pEmxArray)->data != (int32_T *)NULL) && (*pEmxArray)->canFreeData) {
      free((*pEmxArray)->data);
    }

    free((*pEmxArray)->size);
    free(*pEmxArray);
    *pEmxArray = (emxArray_int32_T_Planner_T *)NULL;
  }
}

void PlannerModelClass::Planner_emxFree_uint32_T(emxArray_uint32_T_Planner_T
  **pEmxArray)
{
  if (*pEmxArray != (emxArray_uint32_T_Planner_T *)NULL) {
    if (((*pEmxArray)->data != (uint32_T *)NULL) && (*pEmxArray)->canFreeData) {
      free((*pEmxArray)->data);
    }

    free((*pEmxArray)->size);
    free(*pEmxArray);
    *pEmxArray = (emxArray_uint32_T_Planner_T *)NULL;
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_fresnelr(const emxArray_real_T_Planner_T *x,
  emxArray_creal_T_Planner_T *z)
{
  emxArray_real_T_Planner_T *xabs;
  emxArray_uint32_T_Planner_T *ismall;
  emxArray_real_T_Planner_T *x4;
  emxArray_real_T_Planner_T *u;
  emxArray_int32_T_Planner_T *c;
  emxArray_int32_T_Planner_T *d;
  emxArray_boolean_T_Planner_T *b_x;
  emxArray_int32_T_Planner_T *ii;
  emxArray_creal_T_Planner_T *n;
  emxArray_creal_T_Planner_T *z_0;
  boolean_T exitg1;
  Planner_B.b_idx_0 = static_cast<uint32_T>(x->size[0]);
  Planner_B.b_ii = z->size[0];
  z->size[0] = static_cast<int32_T>(Planner_B.b_idx_0);
  Plann_emxEnsureCapacity_creal_T(z, Planner_B.b_ii);
  Planner_B.nx_m = static_cast<int32_T>(Planner_B.b_idx_0);
  for (Planner_B.b_ii = 0; Planner_B.b_ii < Planner_B.nx_m; Planner_B.b_ii++) {
    z->data[Planner_B.b_ii].re = (rtNaN);
    z->data[Planner_B.b_ii].im = 0.0;
  }

  Planner_emxInit_real_T(&xabs, 1);
  Planner_emxInit_real_T(&u, 1);
  Planner_abs(x, xabs);
  Planner_B.b_ii = u->size[0];
  u->size[0] = xabs->size[0];
  Planne_emxEnsureCapacity_real_T(u, Planner_B.b_ii);
  Planner_B.nx_m = xabs->size[0];
  for (Planner_B.b_ii = 0; Planner_B.b_ii < Planner_B.nx_m; Planner_B.b_ii++) {
    u->data[Planner_B.b_ii] = xabs->data[Planner_B.b_ii] * xabs->
      data[Planner_B.b_ii];
  }

  Planner_emxInit_boolean_T(&b_x, 1);
  Planner_B.b_ii = b_x->size[0];
  b_x->size[0] = u->size[0];
  Pla_emxEnsureCapacity_boolean_T(b_x, Planner_B.b_ii);
  Planner_B.nx_m = u->size[0];
  for (Planner_B.b_ii = 0; Planner_B.b_ii < Planner_B.nx_m; Planner_B.b_ii++) {
    b_x->data[Planner_B.b_ii] = (u->data[Planner_B.b_ii] < 2.5625);
  }

  Planner_emxInit_int32_T(&ii, 1);
  Planner_B.nx_m = b_x->size[0];
  Planner_B.idx_a = 0;
  Planner_B.b_ii = ii->size[0];
  ii->size[0] = b_x->size[0];
  Plann_emxEnsureCapacity_int32_T(ii, Planner_B.b_ii);
  Planner_B.b_ii = 0;
  exitg1 = false;
  while ((!exitg1) && (Planner_B.b_ii <= Planner_B.nx_m - 1)) {
    if (b_x->data[Planner_B.b_ii]) {
      Planner_B.idx_a++;
      ii->data[Planner_B.idx_a - 1] = Planner_B.b_ii + 1;
      if (Planner_B.idx_a >= Planner_B.nx_m) {
        exitg1 = true;
      } else {
        Planner_B.b_ii++;
      }
    } else {
      Planner_B.b_ii++;
    }
  }

  if (b_x->size[0] == 1) {
    if (Planner_B.idx_a == 0) {
      ii->size[0] = 0;
    }
  } else {
    Planner_B.b_ii = ii->size[0];
    if (1 > Planner_B.idx_a) {
      ii->size[0] = 0;
    } else {
      ii->size[0] = Planner_B.idx_a;
    }

    Plann_emxEnsureCapacity_int32_T(ii, Planner_B.b_ii);
  }

  Planner_emxInit_uint32_T(&ismall, 1);
  Planner_B.b_ii = ismall->size[0];
  ismall->size[0] = ii->size[0];
  Plan_emxEnsureCapacity_uint32_T(ismall, Planner_B.b_ii);
  Planner_B.nx_m = ii->size[0];
  for (Planner_B.b_ii = 0; Planner_B.b_ii < Planner_B.nx_m; Planner_B.b_ii++) {
    ismall->data[Planner_B.b_ii] = static_cast<uint32_T>(ii->data[Planner_B.b_ii]);
  }

  Planner_emxInit_real_T(&x4, 1);
  Planner_B.b_ii = x4->size[0];
  x4->size[0] = ismall->size[0];
  Planne_emxEnsureCapacity_real_T(x4, Planner_B.b_ii);
  Planner_B.nx_m = ismall->size[0];
  for (Planner_B.b_ii = 0; Planner_B.b_ii < Planner_B.nx_m; Planner_B.b_ii++) {
    x4->data[Planner_B.b_ii] = xabs->data[static_cast<int32_T>(ismall->
      data[Planner_B.b_ii]) - 1] * xabs->data[static_cast<int32_T>(ismall->
      data[Planner_B.b_ii]) - 1];
  }

  Planner_B.b_ii = x4->size[0];
  Planne_emxEnsureCapacity_real_T(x4, Planner_B.b_ii);
  Planner_B.nx_m = x4->size[0];
  for (Planner_B.b_ii = 0; Planner_B.b_ii < Planner_B.nx_m; Planner_B.b_ii++) {
    x4->data[Planner_B.b_ii] *= x4->data[Planner_B.b_ii];
  }

  Planner_B.nx_m = ismall->size[0];
  for (Planner_B.b_ii = 0; Planner_B.b_ii < Planner_B.nx_m; Planner_B.b_ii++) {
    Planner_B.re_c = (((((-4.9884311457357354E-8 * x4->data[Planner_B.b_ii] +
                          9.5042806282985963E-6) * x4->data[Planner_B.b_ii] +
                         -0.00064519143568396507) * x4->data[Planner_B.b_ii] +
                        0.018884331939670384) * x4->data[Planner_B.b_ii] +
                       -0.20552590095501388) * x4->data[Planner_B.b_ii] + 1.0) /
      ((((((3.99982968972496E-12 * x4->data[Planner_B.b_ii] +
            9.1543921577465745E-10) * x4->data[Planner_B.b_ii] +
           1.2500186247959882E-7) * x4->data[Planner_B.b_ii] +
          1.2226278902417902E-5) * x4->data[Planner_B.b_ii] +
         0.00086802954294178428) * x4->data[Planner_B.b_ii] +
        0.041214209072219982) * x4->data[Planner_B.b_ii] + 1.0);
    Planner_B.im = (((((-2991.8191940101983 * x4->data[Planner_B.b_ii] +
                        708840.04525773856) * x4->data[Planner_B.b_ii] +
                       -6.2974148620586254E+7) * x4->data[Planner_B.b_ii] +
                      2.5489088057337637E+9) * x4->data[Planner_B.b_ii] +
                     -4.429795180596978E+10) * x4->data[Planner_B.b_ii] +
                    3.1801629787656781E+11) * (xabs->data[static_cast<int32_T>
      (ismall->data[Planner_B.b_ii]) - 1] * xabs->data[static_cast<int32_T>
      (ismall->data[Planner_B.b_ii]) - 1]) / ((((((x4->data[Planner_B.b_ii] +
      281.37626888999432) * x4->data[Planner_B.b_ii] + 45584.781080653258) *
      x4->data[Planner_B.b_ii] + 5.1734388877009638E+6) * x4->
      data[Planner_B.b_ii] + 4.1932024589811122E+8) * x4->data[Planner_B.b_ii] +
      2.2441179564534092E+10) * x4->data[Planner_B.b_ii] +
      6.0736638949008459E+11);
    z->data[static_cast<int32_T>(ismall->data[Planner_B.b_ii]) - 1].re =
      xabs->data[static_cast<int32_T>(ismall->data[Planner_B.b_ii]) - 1] *
      Planner_B.re_c;
    z->data[static_cast<int32_T>(ismall->data[Planner_B.b_ii]) - 1].im =
      xabs->data[static_cast<int32_T>(ismall->data[Planner_B.b_ii]) - 1] *
      Planner_B.im;
  }

  Planner_B.b_ii = b_x->size[0];
  b_x->size[0] = u->size[0];
  Pla_emxEnsureCapacity_boolean_T(b_x, Planner_B.b_ii);
  Planner_B.nx_m = u->size[0];
  for (Planner_B.b_ii = 0; Planner_B.b_ii < Planner_B.nx_m; Planner_B.b_ii++) {
    b_x->data[Planner_B.b_ii] = ((2.5625 <= u->data[Planner_B.b_ii]) && (u->
      data[Planner_B.b_ii] <= 1.367076676E+9));
  }

  Planner_B.nx_m = b_x->size[0];
  Planner_B.idx_a = 0;
  Planner_B.b_ii = ii->size[0];
  ii->size[0] = b_x->size[0];
  Plann_emxEnsureCapacity_int32_T(ii, Planner_B.b_ii);
  Planner_B.b_ii = 0;
  exitg1 = false;
  while ((!exitg1) && (Planner_B.b_ii <= Planner_B.nx_m - 1)) {
    if (b_x->data[Planner_B.b_ii]) {
      Planner_B.idx_a++;
      ii->data[Planner_B.idx_a - 1] = Planner_B.b_ii + 1;
      if (Planner_B.idx_a >= Planner_B.nx_m) {
        exitg1 = true;
      } else {
        Planner_B.b_ii++;
      }
    } else {
      Planner_B.b_ii++;
    }
  }

  if (b_x->size[0] == 1) {
    if (Planner_B.idx_a == 0) {
      ii->size[0] = 0;
    }
  } else {
    Planner_B.b_ii = ii->size[0];
    if (1 > Planner_B.idx_a) {
      ii->size[0] = 0;
    } else {
      ii->size[0] = Planner_B.idx_a;
    }

    Plann_emxEnsureCapacity_int32_T(ii, Planner_B.b_ii);
  }

  Planner_emxFree_boolean_T(&b_x);
  Planner_B.b_ii = ismall->size[0];
  ismall->size[0] = ii->size[0];
  Plan_emxEnsureCapacity_uint32_T(ismall, Planner_B.b_ii);
  Planner_B.nx_m = ii->size[0];
  for (Planner_B.b_ii = 0; Planner_B.b_ii < Planner_B.nx_m; Planner_B.b_ii++) {
    ismall->data[Planner_B.b_ii] = static_cast<uint32_T>(ii->data[Planner_B.b_ii]);
  }

  Planner_emxFree_int32_T(&ii);
  Planner_B.b_ii = x4->size[0];
  x4->size[0] = ismall->size[0];
  Planne_emxEnsureCapacity_real_T(x4, Planner_B.b_ii);
  Planner_B.nx_m = ismall->size[0];
  for (Planner_B.b_ii = 0; Planner_B.b_ii < Planner_B.nx_m; Planner_B.b_ii++) {
    x4->data[Planner_B.b_ii] = 1.0 / (xabs->data[static_cast<int32_T>
      (ismall->data[Planner_B.b_ii]) - 1] * xabs->data[static_cast<int32_T>
      (ismall->data[Planner_B.b_ii]) - 1] * 3.1415926535897931);
  }

  Planner_B.b_ii = u->size[0];
  u->size[0] = x4->size[0];
  Planne_emxEnsureCapacity_real_T(u, Planner_B.b_ii);
  Planner_B.nx_m = x4->size[0];
  for (Planner_B.b_ii = 0; Planner_B.b_ii < Planner_B.nx_m; Planner_B.b_ii++) {
    u->data[Planner_B.b_ii] = x4->data[Planner_B.b_ii] * x4->data[Planner_B.b_ii];
  }

  Planner_emxInit_creal_T(&n, 1);
  Planner_B.b_ii = n->size[0];
  n->size[0] = ismall->size[0];
  Plann_emxEnsureCapacity_creal_T(n, Planner_B.b_ii);
  Planner_B.nx_m = ismall->size[0];
  for (Planner_B.b_ii = 0; Planner_B.b_ii < Planner_B.nx_m; Planner_B.b_ii++) {
    n->data[Planner_B.b_ii].re = xabs->data[static_cast<int32_T>(ismall->
      data[Planner_B.b_ii]) - 1] * xabs->data[static_cast<int32_T>(ismall->
      data[Planner_B.b_ii]) - 1] * 0.0;
    n->data[Planner_B.b_ii].im = xabs->data[static_cast<int32_T>(ismall->
      data[Planner_B.b_ii]) - 1] * xabs->data[static_cast<int32_T>(ismall->
      data[Planner_B.b_ii]) - 1] * 1.5707963267948966;
  }

  Planner_exp(n);
  Planner_B.nx_m = u->size[0];
  for (Planner_B.b_ii = 0; Planner_B.b_ii < Planner_B.nx_m; Planner_B.b_ii++) {
    Planner_B.im = (((((((((0.42154355504367752 * u->data[Planner_B.b_ii] +
      0.1434079197807589) * u->data[Planner_B.b_ii] + 0.011522095507358577) *
                          u->data[Planner_B.b_ii] + 0.000345017939782574) *
                         u->data[Planner_B.b_ii] + 4.6361374928786735E-6) *
                        u->data[Planner_B.b_ii] + 3.0556898379025758E-8) *
                       u->data[Planner_B.b_ii] + 1.0230451416490724E-10) *
                      u->data[Planner_B.b_ii] + 1.7201074326816183E-13) *
                     u->data[Planner_B.b_ii] + 1.3428327623306275E-16) * u->
                    data[Planner_B.b_ii] + 3.763297112699879E-20) * u->
      data[Planner_B.b_ii] / ((((((((((u->data[Planner_B.b_ii] +
      0.75158639835337893) * u->data[Planner_B.b_ii] + 0.11688892585919138) *
      u->data[Planner_B.b_ii] + 0.0064405152650885865) * u->data[Planner_B.b_ii]
      + 0.00015593440916415301) * u->data[Planner_B.b_ii] +
      1.8462756734893055E-6) * u->data[Planner_B.b_ii] + 1.1269922476399903E-8) *
      u->data[Planner_B.b_ii] + 3.6014002958937136E-11) * u->data[Planner_B.b_ii]
      + 5.8875453362157839E-14) * u->data[Planner_B.b_ii] +
      4.5200143407412973E-17) * u->data[Planner_B.b_ii] + 1.2544323709001127E-20)
      - 1.0;
    Planner_B.u_im = ((((((((((0.50444207364338323 * u->data[Planner_B.b_ii] +
      0.19710283352552341) * u->data[Planner_B.b_ii] + 0.018764858409257526) *
      u->data[Planner_B.b_ii] + 0.00068407938091539307) * u->data[Planner_B.b_ii]
      + 1.1513882611188428E-5) * u->data[Planner_B.b_ii] + 9.8285244368842225E-8)
                          * u->data[Planner_B.b_ii] + 4.4534441586175015E-10) *
                         u->data[Planner_B.b_ii] + 1.0826804113902088E-12) *
                        u->data[Planner_B.b_ii] + 1.375554606332618E-15) *
                       u->data[Planner_B.b_ii] + 8.3635443563067741E-19) *
                      u->data[Planner_B.b_ii] + 1.8695871016278324E-22) *
      x4->data[Planner_B.b_ii] / (((((((((((u->data[Planner_B.b_ii] +
      1.4749575992512833) * u->data[Planner_B.b_ii] + 0.33774898912002) *
      u->data[Planner_B.b_ii] + 0.025360374142033879) * u->data[Planner_B.b_ii]
      + 0.00081467910718430615) * u->data[Planner_B.b_ii] +
      1.2754507566772912E-5) * u->data[Planner_B.b_ii] + 1.0431458965757199E-7) *
      u->data[Planner_B.b_ii] + 4.6068072814652043E-10) * u->data[Planner_B.b_ii]
      + 1.1027321506624028E-12) * u->data[Planner_B.b_ii] +
      1.3879653125957886E-15) * u->data[Planner_B.b_ii] + 8.3915881628311874E-19)
      * u->data[Planner_B.b_ii] + 1.8695871016278324E-22);
    Planner_B.re_c = 0.0 * Planner_B.im - Planner_B.u_im;
    Planner_B.im += 0.0 * Planner_B.u_im;
    Planner_B.u_im = Planner_B.re_c * n->data[Planner_B.b_ii].re - Planner_B.im *
      n->data[Planner_B.b_ii].im;
    Planner_B.im = Planner_B.re_c * n->data[Planner_B.b_ii].im + Planner_B.im *
      n->data[Planner_B.b_ii].re;
    Planner_B.br_h = xabs->data[static_cast<int32_T>(ismall->data[Planner_B.b_ii])
      - 1] * 3.1415926535897931;
    if (Planner_B.im == 0.0) {
      Planner_B.re_c = Planner_B.u_im / Planner_B.br_h;
      Planner_B.im = 0.0;
    } else if (Planner_B.u_im == 0.0) {
      Planner_B.re_c = 0.0;
      Planner_B.im /= Planner_B.br_h;
    } else {
      Planner_B.re_c = Planner_B.u_im / Planner_B.br_h;
      Planner_B.im /= Planner_B.br_h;
    }

    z->data[static_cast<int32_T>(ismall->data[Planner_B.b_ii]) - 1].re = 0.5 +
      Planner_B.re_c;
    z->data[static_cast<int32_T>(ismall->data[Planner_B.b_ii]) - 1].im = 0.5 +
      Planner_B.im;
  }

  Planner_emxFree_creal_T(&n);
  Planner_emxFree_real_T(&u);
  Planner_emxFree_real_T(&x4);
  Planner_emxFree_uint32_T(&ismall);
  Planner_B.nx_m = xabs->size[0] - 1;
  Planner_B.idx_a = 0;
  Planner_B.b_ii = 0;
  while (Planner_B.b_ii <= Planner_B.nx_m) {
    if (xabs->data[Planner_B.b_ii] * xabs->data[Planner_B.b_ii] > 1.367076676E+9)
    {
      Planner_B.idx_a++;
    }

    Planner_B.b_ii++;
  }

  Planner_emxInit_int32_T(&c, 1);
  Planner_B.b_ii = c->size[0];
  c->size[0] = Planner_B.idx_a;
  Plann_emxEnsureCapacity_int32_T(c, Planner_B.b_ii);
  Planner_B.b_ii = 0;
  Planner_B.idx_a = 0;
  while (Planner_B.idx_a <= Planner_B.nx_m) {
    if (xabs->data[Planner_B.idx_a] * xabs->data[Planner_B.idx_a] >
        1.367076676E+9) {
      c->data[Planner_B.b_ii] = Planner_B.idx_a + 1;
      Planner_B.b_ii++;
    }

    Planner_B.idx_a++;
  }

  Planner_emxFree_real_T(&xabs);
  Planner_B.nx_m = c->size[0];
  for (Planner_B.b_ii = 0; Planner_B.b_ii < Planner_B.nx_m; Planner_B.b_ii++) {
    z->data[c->data[Planner_B.b_ii] - 1].re = 0.5;
    z->data[c->data[Planner_B.b_ii] - 1].im = 0.5;
  }

  Planner_emxFree_int32_T(&c);
  Planner_B.nx_m = x->size[0] - 1;
  Planner_B.idx_a = 0;
  Planner_B.b_ii = 0;
  while (Planner_B.b_ii <= Planner_B.nx_m) {
    if (x->data[Planner_B.b_ii] < 0.0) {
      Planner_B.idx_a++;
    }

    Planner_B.b_ii++;
  }

  Planner_emxInit_int32_T(&d, 1);
  Planner_B.b_ii = d->size[0];
  d->size[0] = Planner_B.idx_a;
  Plann_emxEnsureCapacity_int32_T(d, Planner_B.b_ii);
  Planner_B.b_ii = 0;
  Planner_B.idx_a = 0;
  while (Planner_B.idx_a <= Planner_B.nx_m) {
    if (x->data[Planner_B.idx_a] < 0.0) {
      d->data[Planner_B.b_ii] = Planner_B.idx_a + 1;
      Planner_B.b_ii++;
    }

    Planner_B.idx_a++;
  }

  Planner_emxInit_creal_T(&z_0, 1);
  Planner_B.b_ii = z_0->size[0];
  z_0->size[0] = d->size[0];
  Plann_emxEnsureCapacity_creal_T(z_0, Planner_B.b_ii);
  Planner_B.nx_m = d->size[0];
  for (Planner_B.b_ii = 0; Planner_B.b_ii < Planner_B.nx_m; Planner_B.b_ii++) {
    z_0->data[Planner_B.b_ii].re = -z->data[d->data[Planner_B.b_ii] - 1].re;
    z_0->data[Planner_B.b_ii].im = -z->data[d->data[Planner_B.b_ii] - 1].im;
  }

  Planner_B.nx_m = z_0->size[0];
  for (Planner_B.b_ii = 0; Planner_B.b_ii < Planner_B.nx_m; Planner_B.b_ii++) {
    z->data[d->data[Planner_B.b_ii] - 1] = z_0->data[Planner_B.b_ii];
  }

  Planner_emxFree_creal_T(&z_0);
  Planner_emxFree_int32_T(&d);
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_fresnel(const emxArray_creal_T_Planner_T *x,
  emxArray_creal_T_Planner_T *z)
{
  emxArray_creal_T_Planner_T *b;
  emxArray_real_T_Planner_T *x_0;
  emxArray_real_T_Planner_T *x_1;
  Planner_emxInit_real_T(&x_0, 1);
  Planner_B.i5 = x_0->size[0];
  x_0->size[0] = x->size[0];
  Planne_emxEnsureCapacity_real_T(x_0, Planner_B.i5);
  Planner_B.loop_ub_h = x->size[0];
  for (Planner_B.i5 = 0; Planner_B.i5 < Planner_B.loop_ub_h; Planner_B.i5++) {
    x_0->data[Planner_B.i5] = x->data[Planner_B.i5].re;
  }

  Planner_emxInit_real_T(&x_1, 1);
  Planner_fresnelr(x_0, z);
  Planner_B.i5 = x_1->size[0];
  x_1->size[0] = x->size[0];
  Planne_emxEnsureCapacity_real_T(x_1, Planner_B.i5);
  Planner_B.loop_ub_h = x->size[0];
  Planner_emxFree_real_T(&x_0);
  for (Planner_B.i5 = 0; Planner_B.i5 < Planner_B.loop_ub_h; Planner_B.i5++) {
    x_1->data[Planner_B.i5] = -x->data[Planner_B.i5].im;
  }

  Planner_emxInit_creal_T(&b, 1);
  Planner_fresnelr(x_1, b);
  Planner_B.i5 = b->size[0];
  Plann_emxEnsureCapacity_creal_T(b, Planner_B.i5);
  Planner_B.loop_ub_h = b->size[0];
  Planner_emxFree_real_T(&x_1);
  for (Planner_B.i5 = 0; Planner_B.i5 < Planner_B.loop_ub_h; Planner_B.i5++) {
    b->data[Planner_B.i5].im = -b->data[Planner_B.i5].im;
  }

  Planner_B.i5 = z->size[0];
  Plann_emxEnsureCapacity_creal_T(z, Planner_B.i5);
  Planner_B.loop_ub_h = z->size[0];
  for (Planner_B.i5 = 0; Planner_B.i5 < Planner_B.loop_ub_h; Planner_B.i5++) {
    Planner_B.c_re = 0.0 * b->data[Planner_B.i5].re - b->data[Planner_B.i5].im;
    Planner_B.c_im = 0.0 * b->data[Planner_B.i5].im + b->data[Planner_B.i5].re;
    z->data[Planner_B.i5].re += Planner_B.c_re;
    z->data[Planner_B.i5].im += Planner_B.c_im;
  }

  Planner_emxFree_creal_T(&b);
}

real_T rt_powd_snf(real_T u0, real_T u1)
{
  real_T y;
  real_T tmp;
  real_T tmp_0;
  if (rtIsNaN(u0) || rtIsNaN(u1)) {
    y = (rtNaN);
  } else {
    tmp = fabs(u0);
    tmp_0 = fabs(u1);
    if (rtIsInf(u1)) {
      if (tmp == 1.0) {
        y = 1.0;
      } else if (tmp > 1.0) {
        if (u1 > 0.0) {
          y = (rtInf);
        } else {
          y = 0.0;
        }
      } else if (u1 > 0.0) {
        y = 0.0;
      } else {
        y = (rtInf);
      }
    } else if (tmp_0 == 0.0) {
      y = 1.0;
    } else if (tmp_0 == 1.0) {
      if (u1 > 0.0) {
        y = u0;
      } else {
        y = 1.0 / u0;
      }
    } else if (u1 == 2.0) {
      y = u0 * u0;
    } else if ((u1 == 0.5) && (u0 >= 0.0)) {
      y = sqrt(u0);
    } else if ((u0 < 0.0) && (u1 > floor(u1))) {
      y = (rtNaN);
    } else {
      y = pow(u0, u1);
    }
  }

  return y;
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_power_m(const emxArray_creal_T_Planner_T *a,
  emxArray_creal_T_Planner_T *y)
{
  emxArray_creal_T_Planner_T *z1;
  int32_T k;
  real_T ar;
  real_T ai;
  int32_T loop_ub;
  Planner_emxInit_creal_T(&z1, 1);
  k = y->size[0];
  y->size[0] = a->size[0];
  Plann_emxEnsureCapacity_creal_T(y, k);
  k = z1->size[0];
  z1->size[0] = y->size[0];
  Plann_emxEnsureCapacity_creal_T(z1, k);
  loop_ub = y->size[0];
  for (k = 0; k < loop_ub; k++) {
    z1->data[k] = y->data[k];
  }

  for (k = 0; k < y->size[0]; k++) {
    ar = a->data[k].re;
    ai = a->data[k].im;
    if ((ai == 0.0) && (ar >= 0.0)) {
      z1->data[k].re = rt_powd_snf(ar, 3.0);
      z1->data[k].im = 0.0;
    } else if (ar == 0.0) {
      z1->data[k].re = 0.0;
      z1->data[k].im = -rt_powd_snf(ai, 3.0);
    } else {
      if (a->data[k].im == 0.0) {
        if (a->data[k].re < 0.0) {
          ai = log(fabs(a->data[k].re));
          ar = 3.1415926535897931;
        } else {
          ai = log(fabs(a->data[k].re));
          ar = 0.0;
        }
      } else if (fabs(a->data[k].re) > 8.9884656743115785E+307) {
        ai = log(Planner_rt_hypotd_snf(a->data[k].re / 2.0, a->data[k].im / 2.0))
          + 0.69314718055994529;
        ar = rt_atan2d_snf(a->data[k].im, a->data[k].re);
      } else if (fabs(a->data[k].im) > 8.9884656743115785E+307) {
        ai = log(Planner_rt_hypotd_snf(a->data[k].re / 2.0, a->data[k].im / 2.0))
          + 0.69314718055994529;
        ar = rt_atan2d_snf(a->data[k].im, a->data[k].re);
      } else {
        ai = log(Planner_rt_hypotd_snf(a->data[k].re, a->data[k].im));
        ar = rt_atan2d_snf(a->data[k].im, a->data[k].re);
      }

      ai *= 3.0;
      ar *= 3.0;
      if (ar == 0.0) {
        z1->data[k].re = exp(ai);
        z1->data[k].im = 0.0;
      } else if (rtIsInf(ar) && rtIsInf(ai) && (ai < 0.0)) {
        z1->data[k].re = 0.0;
        z1->data[k].im = 0.0;
      } else {
        ai = exp(ai / 2.0);
        z1->data[k].re = ai * cos(ar) * ai;
        z1->data[k].im = ai * sin(ar) * ai;
      }
    }
  }

  k = y->size[0];
  y->size[0] = z1->size[0];
  Plann_emxEnsureCapacity_creal_T(y, k);
  loop_ub = z1->size[0];
  for (k = 0; k < loop_ub; k++) {
    y->data[k] = z1->data[k];
  }

  Planner_emxFree_creal_T(&z1);
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_power_ms(const emxArray_creal_T_Planner_T *a,
  emxArray_creal_T_Planner_T *y)
{
  emxArray_creal_T_Planner_T *z1;
  int32_T k;
  int32_T loop_ub;
  real_T re;
  real_T im;
  Planner_emxInit_creal_T(&z1, 1);
  k = y->size[0];
  y->size[0] = a->size[0];
  Plann_emxEnsureCapacity_creal_T(y, k);
  k = z1->size[0];
  z1->size[0] = y->size[0];
  Plann_emxEnsureCapacity_creal_T(z1, k);
  loop_ub = y->size[0];
  for (k = 0; k < loop_ub; k++) {
    z1->data[k] = y->data[k];
  }

  for (k = 0; k < y->size[0]; k++) {
    re = a->data[k].re * a->data[k].re - a->data[k].im * a->data[k].im;
    im = a->data[k].re * a->data[k].im + a->data[k].im * a->data[k].re;
    z1->data[k].re = re;
    z1->data[k].im = im;
  }

  k = y->size[0];
  y->size[0] = z1->size[0];
  Plann_emxEnsureCapacity_creal_T(y, k);
  loop_ub = z1->size[0];
  for (k = 0; k < loop_ub; k++) {
    y->data[k] = z1->data[k];
  }

  Planner_emxFree_creal_T(&z1);
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_sqrt_p(creal_T *x)
{
  real_T absxr;
  real_T absxi;
  if (x->im == 0.0) {
    if (x->re < 0.0) {
      absxr = 0.0;
      absxi = sqrt(-x->re);
    } else {
      absxr = sqrt(x->re);
      absxi = 0.0;
    }
  } else if (x->re == 0.0) {
    if (x->im < 0.0) {
      absxr = sqrt(-x->im / 2.0);
      absxi = -absxr;
    } else {
      absxr = sqrt(x->im / 2.0);
      absxi = absxr;
    }
  } else if (rtIsNaN(x->re)) {
    absxr = x->re;
    absxi = x->re;
  } else if (rtIsNaN(x->im)) {
    absxr = x->im;
    absxi = x->im;
  } else if (rtIsInf(x->im)) {
    absxr = fabs(x->im);
    absxi = x->im;
  } else if (rtIsInf(x->re)) {
    if (x->re < 0.0) {
      absxr = 0.0;
      absxi = x->im * -x->re;
    } else {
      absxr = x->re;
      absxi = 0.0;
    }
  } else {
    absxr = fabs(x->re);
    absxi = fabs(x->im);
    if ((absxr > 4.4942328371557893E+307) || (absxi > 4.4942328371557893E+307))
    {
      absxr *= 0.5;
      absxi *= 0.5;
      absxi = Planner_rt_hypotd_snf(absxr, absxi);
      if (absxi > absxr) {
        absxr = sqrt(absxr / absxi + 1.0) * sqrt(absxi);
      } else {
        absxr = sqrt(absxi) * 1.4142135623730951;
      }
    } else {
      absxr = sqrt((Planner_rt_hypotd_snf(absxr, absxi) + absxr) * 0.5);
    }

    if (x->re > 0.0) {
      absxi = x->im / absxr * 0.5;
    } else {
      if (x->im < 0.0) {
        absxi = -absxr;
      } else {
        absxi = absxr;
      }

      absxr = x->im / absxi * 0.5;
    }
  }

  x->re = absxr;
  x->im = absxi;
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_fresnelgLargea1(const emxArray_real_T_Planner_T *
  a, const emxArray_real_T_Planner_T *d, const emxArray_real_T_Planner_T *c,
  emxArray_creal_T_Planner_T *rsfa, emxArray_creal_T_Planner_T *drsfa)
{
  emxArray_creal_T_Planner_T *a1;
  emxArray_creal_T_Planner_T *a2;
  emxArray_creal_T_Planner_T *fa1;
  emxArray_creal_T_Planner_T *fa2;
  emxArray_creal_T_Planner_T *s;
  emxArray_creal_T_Planner_T *r;
  emxArray_creal_T_Planner_T *da2;
  emxArray_real_T_Planner_T *ratio;
  emxArray_creal_T_Planner_T *x;
  emxArray_creal_T_Planner_T *b_x;
  emxArray_creal_T_Planner_T *c_x;
  emxArray_real_T_Planner_T *j;
  emxArray_creal_T_Planner_T *a1_0;
  emxArray_creal_T_Planner_T *a1_1;
  Planner_emxInit_creal_T(&fa2, 1);
  Planner_B.k_c = fa2->size[0];
  fa2->size[0] = a->size[0];
  Plann_emxEnsureCapacity_creal_T(fa2, Planner_B.k_c);
  Planner_B.loop_ub_fb = a->size[0];
  for (Planner_B.k_c = 0; Planner_B.k_c < Planner_B.loop_ub_fb; Planner_B.k_c++)
  {
    Planner_B.ar_m = 2.0 * a->data[Planner_B.k_c] / 3.1415926535897931;
    fa2->data[Planner_B.k_c].re = Planner_B.ar_m;
    fa2->data[Planner_B.k_c].im = 0.0;
  }

  Planner_emxInit_creal_T(&a1, 1);
  Planner_B.k_c = a1->size[0];
  a1->size[0] = fa2->size[0];
  Plann_emxEnsureCapacity_creal_T(a1, Planner_B.k_c);
  Planner_B.loop_ub_fb = fa2->size[0];
  for (Planner_B.k_c = 0; Planner_B.k_c < Planner_B.loop_ub_fb; Planner_B.k_c++)
  {
    a1->data[Planner_B.k_c] = fa2->data[Planner_B.k_c];
  }

  Planner_B.k_c = 0;
  while (Planner_B.k_c <= fa2->size[0] - 1) {
    Planner_sqrt_p(&a1->data[Planner_B.k_c]);
    Planner_B.k_c++;
  }

  Planner_B.k_c = fa2->size[0];
  fa2->size[0] = a->size[0];
  Plann_emxEnsureCapacity_creal_T(fa2, Planner_B.k_c);
  Planner_B.loop_ub_fb = a->size[0];
  for (Planner_B.k_c = 0; Planner_B.k_c < Planner_B.loop_ub_fb; Planner_B.k_c++)
  {
    fa2->data[Planner_B.k_c].re = 6.2831853071795862 * a->data[Planner_B.k_c];
    fa2->data[Planner_B.k_c].im = 0.0;
  }

  Planner_emxInit_creal_T(&a2, 1);
  Planner_B.k_c = a2->size[0];
  a2->size[0] = fa2->size[0];
  Plann_emxEnsureCapacity_creal_T(a2, Planner_B.k_c);
  Planner_B.loop_ub_fb = fa2->size[0];
  for (Planner_B.k_c = 0; Planner_B.k_c < Planner_B.loop_ub_fb; Planner_B.k_c++)
  {
    a2->data[Planner_B.k_c] = fa2->data[Planner_B.k_c];
  }

  Planner_B.k_c = 0;
  while (Planner_B.k_c <= fa2->size[0] - 1) {
    Planner_sqrt_p(&a2->data[Planner_B.k_c]);
    Planner_B.k_c++;
  }

  Planner_B.k_c = a2->size[0];
  a2->size[0] = d->size[0];
  Plann_emxEnsureCapacity_creal_T(a2, Planner_B.k_c);
  Planner_B.loop_ub_fb = d->size[0];
  for (Planner_B.k_c = 0; Planner_B.k_c < Planner_B.loop_ub_fb; Planner_B.k_c++)
  {
    Planner_B.ar_m = d->data[Planner_B.k_c] - a->data[Planner_B.k_c];
    Planner_B.br_c = a2->data[Planner_B.k_c].re;
    Planner_B.bi_m = a2->data[Planner_B.k_c].im;
    if (Planner_B.bi_m == 0.0) {
      Planner_B.re = Planner_B.ar_m / Planner_B.br_c;
      Planner_B.ar_m = 0.0;
    } else if (Planner_B.br_c == 0.0) {
      if (Planner_B.ar_m == 0.0) {
        Planner_B.re = 0.0 / Planner_B.bi_m;
        Planner_B.ar_m = 0.0;
      } else {
        Planner_B.re = 0.0;
        Planner_B.ar_m = -(Planner_B.ar_m / Planner_B.bi_m);
      }
    } else {
      Planner_B.brm_m = fabs(Planner_B.br_c);
      Planner_B.bim_j = fabs(Planner_B.bi_m);
      if (Planner_B.brm_m > Planner_B.bim_j) {
        Planner_B.brm_m = Planner_B.bi_m / Planner_B.br_c;
        Planner_B.bi_m = Planner_B.brm_m * Planner_B.bi_m + Planner_B.br_c;
        Planner_B.re = (Planner_B.brm_m * 0.0 + Planner_B.ar_m) / Planner_B.bi_m;
        Planner_B.ar_m = (0.0 - Planner_B.brm_m * Planner_B.ar_m) /
          Planner_B.bi_m;
      } else if (Planner_B.bim_j == Planner_B.brm_m) {
        Planner_B.bim_j = Planner_B.br_c > 0.0 ? 0.5 : -0.5;
        Planner_B.bi_m = Planner_B.bi_m > 0.0 ? 0.5 : -0.5;
        Planner_B.re = (Planner_B.ar_m * Planner_B.bim_j + 0.0 * Planner_B.bi_m)
          / Planner_B.brm_m;
        Planner_B.ar_m = (0.0 * Planner_B.bim_j - Planner_B.ar_m *
                          Planner_B.bi_m) / Planner_B.brm_m;
      } else {
        Planner_B.brm_m = Planner_B.br_c / Planner_B.bi_m;
        Planner_B.bi_m += Planner_B.brm_m * Planner_B.br_c;
        Planner_B.re = Planner_B.brm_m * Planner_B.ar_m / Planner_B.bi_m;
        Planner_B.ar_m = (Planner_B.brm_m * 0.0 - Planner_B.ar_m) /
          Planner_B.bi_m;
      }
    }

    a2->data[Planner_B.k_c].re = Planner_B.re;
    a2->data[Planner_B.k_c].im = Planner_B.ar_m;
  }

  Planner_emxInit_creal_T(&a1_0, 1);
  Planner_B.k_c = a1_0->size[0];
  a1_0->size[0] = a1->size[0];
  Plann_emxEnsureCapacity_creal_T(a1_0, Planner_B.k_c);
  Planner_B.loop_ub_fb = a1->size[0];
  for (Planner_B.k_c = 0; Planner_B.k_c < Planner_B.loop_ub_fb; Planner_B.k_c++)
  {
    a1_0->data[Planner_B.k_c].re = a1->data[Planner_B.k_c].re + a2->
      data[Planner_B.k_c].re;
    a1_0->data[Planner_B.k_c].im = a1->data[Planner_B.k_c].im + a2->
      data[Planner_B.k_c].im;
  }

  Planner_emxInit_creal_T(&fa1, 1);
  Planner_fresnel(a1_0, fa1);
  Planner_fresnel(a2, fa2);
  Planner_B.k_c = fa1->size[0];
  Plann_emxEnsureCapacity_creal_T(fa1, Planner_B.k_c);
  Planner_B.loop_ub_fb = fa1->size[0];
  Planner_emxFree_creal_T(&a1_0);
  for (Planner_B.k_c = 0; Planner_B.k_c < Planner_B.loop_ub_fb; Planner_B.k_c++)
  {
    fa1->data[Planner_B.k_c].re -= fa2->data[Planner_B.k_c].re;
    fa1->data[Planner_B.k_c].im -= fa2->data[Planner_B.k_c].im;
  }

  Planner_B.k_c = fa2->size[0];
  fa2->size[0] = a->size[0];
  Plann_emxEnsureCapacity_creal_T(fa2, Planner_B.k_c);
  Planner_B.loop_ub_fb = a->size[0];
  for (Planner_B.k_c = 0; Planner_B.k_c < Planner_B.loop_ub_fb; Planner_B.k_c++)
  {
    Planner_B.ar_m = 3.1415926535897931 / (2.0 * a->data[Planner_B.k_c]);
    fa2->data[Planner_B.k_c].re = Planner_B.ar_m;
    fa2->data[Planner_B.k_c].im = 0.0;
  }

  Planner_emxInit_creal_T(&s, 1);
  Planner_B.k_c = s->size[0];
  s->size[0] = fa2->size[0];
  Plann_emxEnsureCapacity_creal_T(s, Planner_B.k_c);
  Planner_B.loop_ub_fb = fa2->size[0];
  for (Planner_B.k_c = 0; Planner_B.k_c < Planner_B.loop_ub_fb; Planner_B.k_c++)
  {
    s->data[Planner_B.k_c] = fa2->data[Planner_B.k_c];
  }

  Planner_B.k_c = 0;
  while (Planner_B.k_c <= fa2->size[0] - 1) {
    Planner_sqrt_p(&s->data[Planner_B.k_c]);
    Planner_B.k_c++;
  }

  Planner_emxInit_real_T(&ratio, 1);
  Planner_B.k_c = ratio->size[0];
  ratio->size[0] = d->size[0];
  Planne_emxEnsureCapacity_real_T(ratio, Planner_B.k_c);
  Planner_B.loop_ub_fb = d->size[0];
  for (Planner_B.k_c = 0; Planner_B.k_c < Planner_B.loop_ub_fb; Planner_B.k_c++)
  {
    ratio->data[Planner_B.k_c] = d->data[Planner_B.k_c] - a->data[Planner_B.k_c];
  }

  Planner_emxInit_creal_T(&r, 1);
  Planner_emxInit_real_T(&j, 1);
  Planner_power(ratio, j);
  Planner_B.k_c = r->size[0];
  r->size[0] = c->size[0];
  Plann_emxEnsureCapacity_creal_T(r, Planner_B.k_c);
  Planner_B.loop_ub_fb = c->size[0];
  for (Planner_B.k_c = 0; Planner_B.k_c < Planner_B.loop_ub_fb; Planner_B.k_c++)
  {
    Planner_B.ar_m = j->data[Planner_B.k_c] / (4.0 * a->data[Planner_B.k_c]);
    r->data[Planner_B.k_c].re = (c->data[Planner_B.k_c] - Planner_B.ar_m) * 0.0;
    r->data[Planner_B.k_c].im = c->data[Planner_B.k_c] - Planner_B.ar_m;
  }

  Planner_exp(r);
  Planner_B.k_c = drsfa->size[0];
  drsfa->size[0] = s->size[0];
  Plann_emxEnsureCapacity_creal_T(drsfa, Planner_B.k_c);
  Planner_B.loop_ub_fb = s->size[0];
  for (Planner_B.k_c = 0; Planner_B.k_c < Planner_B.loop_ub_fb; Planner_B.k_c++)
  {
    Planner_B.re = s->data[Planner_B.k_c].re * r->data[Planner_B.k_c].re -
      s->data[Planner_B.k_c].im * r->data[Planner_B.k_c].im;
    Planner_B.ar_m = s->data[Planner_B.k_c].re * r->data[Planner_B.k_c].im +
      s->data[Planner_B.k_c].im * r->data[Planner_B.k_c].re;
    drsfa->data[Planner_B.k_c].re = Planner_B.re;
    drsfa->data[Planner_B.k_c].im = Planner_B.ar_m;
  }

  Planner_B.k_c = rsfa->size[0];
  rsfa->size[0] = drsfa->size[0];
  Plann_emxEnsureCapacity_creal_T(rsfa, Planner_B.k_c);
  Planner_B.loop_ub_fb = drsfa->size[0];
  for (Planner_B.k_c = 0; Planner_B.k_c < Planner_B.loop_ub_fb; Planner_B.k_c++)
  {
    Planner_B.re = drsfa->data[Planner_B.k_c].re * fa1->data[Planner_B.k_c].re -
      drsfa->data[Planner_B.k_c].im * fa1->data[Planner_B.k_c].im;
    Planner_B.ar_m = drsfa->data[Planner_B.k_c].re * fa1->data[Planner_B.k_c].im
      + drsfa->data[Planner_B.k_c].im * fa1->data[Planner_B.k_c].re;
    rsfa->data[Planner_B.k_c].re = Planner_B.re;
    rsfa->data[Planner_B.k_c].im = Planner_B.ar_m;
  }

  Planner_B.k_c = fa2->size[0];
  fa2->size[0] = a->size[0];
  Plann_emxEnsureCapacity_creal_T(fa2, Planner_B.k_c);
  Planner_B.loop_ub_fb = a->size[0];
  for (Planner_B.k_c = 0; Planner_B.k_c < Planner_B.loop_ub_fb; Planner_B.k_c++)
  {
    fa2->data[Planner_B.k_c].re = 6.2831853071795862 * a->data[Planner_B.k_c];
    fa2->data[Planner_B.k_c].im = 0.0;
  }

  Planner_emxInit_creal_T(&x, 1);
  Planner_B.k_c = x->size[0];
  x->size[0] = fa2->size[0];
  Plann_emxEnsureCapacity_creal_T(x, Planner_B.k_c);
  Planner_B.loop_ub_fb = fa2->size[0];
  for (Planner_B.k_c = 0; Planner_B.k_c < Planner_B.loop_ub_fb; Planner_B.k_c++)
  {
    x->data[Planner_B.k_c] = fa2->data[Planner_B.k_c];
  }

  Planner_B.k_c = 0;
  while (Planner_B.k_c <= fa2->size[0] - 1) {
    Planner_sqrt_p(&x->data[Planner_B.k_c]);
    Planner_B.k_c++;
  }

  Planner_emxInit_creal_T(&b_x, 1);
  Planner_B.k_c = b_x->size[0];
  b_x->size[0] = fa2->size[0];
  Plann_emxEnsureCapacity_creal_T(b_x, Planner_B.k_c);
  Planner_B.loop_ub_fb = fa2->size[0];
  for (Planner_B.k_c = 0; Planner_B.k_c < Planner_B.loop_ub_fb; Planner_B.k_c++)
  {
    b_x->data[Planner_B.k_c] = fa2->data[Planner_B.k_c];
  }

  Planner_B.k_c = 0;
  while (Planner_B.k_c <= fa2->size[0] - 1) {
    Planner_sqrt_p(&b_x->data[Planner_B.k_c]);
    Planner_B.k_c++;
  }

  Planner_emxInit_creal_T(&c_x, 1);
  Planner_B.k_c = c_x->size[0];
  c_x->size[0] = fa2->size[0];
  Plann_emxEnsureCapacity_creal_T(c_x, Planner_B.k_c);
  Planner_B.loop_ub_fb = fa2->size[0];
  for (Planner_B.k_c = 0; Planner_B.k_c < Planner_B.loop_ub_fb; Planner_B.k_c++)
  {
    c_x->data[Planner_B.k_c] = fa2->data[Planner_B.k_c];
  }

  Planner_B.k_c = 0;
  while (Planner_B.k_c <= fa2->size[0] - 1) {
    Planner_sqrt_p(&c_x->data[Planner_B.k_c]);
    Planner_B.k_c++;
  }

  Planner_emxInit_creal_T(&da2, 1);
  Planner_power_m(b_x, da2);
  Planner_B.k_c = da2->size[0];
  da2->size[0] = ratio->size[0];
  Plann_emxEnsureCapacity_creal_T(da2, Planner_B.k_c);
  Planner_B.loop_ub_fb = ratio->size[0];
  for (Planner_B.k_c = 0; Planner_B.k_c < Planner_B.loop_ub_fb; Planner_B.k_c++)
  {
    Planner_B.br_c = da2->data[Planner_B.k_c].re;
    Planner_B.bi_m = da2->data[Planner_B.k_c].im;
    if (Planner_B.bi_m == 0.0) {
      Planner_B.ar_m = -3.1415926535897931 / Planner_B.br_c;
      Planner_B.re = 0.0;
    } else if (Planner_B.br_c == 0.0) {
      Planner_B.ar_m = 0.0;
      Planner_B.re = -(-3.1415926535897931 / Planner_B.bi_m);
    } else {
      Planner_B.brm_m = fabs(Planner_B.br_c);
      Planner_B.bim_j = fabs(Planner_B.bi_m);
      if (Planner_B.brm_m > Planner_B.bim_j) {
        Planner_B.brm_m = Planner_B.bi_m / Planner_B.br_c;
        Planner_B.bi_m = Planner_B.brm_m * Planner_B.bi_m + Planner_B.br_c;
        Planner_B.ar_m = (Planner_B.brm_m * 0.0 + -3.1415926535897931) /
          Planner_B.bi_m;
        Planner_B.re = (0.0 - Planner_B.brm_m * -3.1415926535897931) /
          Planner_B.bi_m;
      } else if (Planner_B.bim_j == Planner_B.brm_m) {
        Planner_B.bim_j = Planner_B.br_c > 0.0 ? 0.5 : -0.5;
        Planner_B.bi_m = Planner_B.bi_m > 0.0 ? 0.5 : -0.5;
        Planner_B.ar_m = (-3.1415926535897931 * Planner_B.bim_j + 0.0 *
                          Planner_B.bi_m) / Planner_B.brm_m;
        Planner_B.re = (0.0 * Planner_B.bim_j - -3.1415926535897931 *
                        Planner_B.bi_m) / Planner_B.brm_m;
      } else {
        Planner_B.brm_m = Planner_B.br_c / Planner_B.bi_m;
        Planner_B.bi_m += Planner_B.brm_m * Planner_B.br_c;
        Planner_B.ar_m = Planner_B.brm_m * -3.1415926535897931 / Planner_B.bi_m;
        Planner_B.re = (Planner_B.brm_m * 0.0 - -3.1415926535897931) /
          Planner_B.bi_m;
      }
    }

    Planner_B.br_c = c_x->data[Planner_B.k_c].re;
    Planner_B.bi_m = c_x->data[Planner_B.k_c].im;
    if (Planner_B.bi_m == 0.0) {
      Planner_B.br_c = 1.0 / Planner_B.br_c;
      Planner_B.bi_m = 0.0;
    } else if (Planner_B.br_c == 0.0) {
      Planner_B.br_c = 0.0;
      Planner_B.bi_m = -(1.0 / Planner_B.bi_m);
    } else {
      Planner_B.brm_m = fabs(Planner_B.br_c);
      Planner_B.bim_j = fabs(Planner_B.bi_m);
      if (Planner_B.brm_m > Planner_B.bim_j) {
        Planner_B.brm_m = Planner_B.bi_m / Planner_B.br_c;
        Planner_B.bi_m = Planner_B.brm_m * Planner_B.bi_m + Planner_B.br_c;
        Planner_B.br_c = (Planner_B.brm_m * 0.0 + 1.0) / Planner_B.bi_m;
        Planner_B.bi_m = (0.0 - Planner_B.brm_m) / Planner_B.bi_m;
      } else if (Planner_B.bim_j == Planner_B.brm_m) {
        Planner_B.bim_j = Planner_B.br_c > 0.0 ? 0.5 : -0.5;
        Planner_B.bi_m = Planner_B.bi_m > 0.0 ? 0.5 : -0.5;
        Planner_B.br_c = (0.0 * Planner_B.bi_m + Planner_B.bim_j) /
          Planner_B.brm_m;
        Planner_B.bi_m = (0.0 * Planner_B.bim_j - Planner_B.bi_m) /
          Planner_B.brm_m;
      } else {
        Planner_B.brm_m = Planner_B.br_c / Planner_B.bi_m;
        Planner_B.bi_m += Planner_B.brm_m * Planner_B.br_c;
        Planner_B.br_c = Planner_B.brm_m / Planner_B.bi_m;
        Planner_B.bi_m = (Planner_B.brm_m * 0.0 - 1.0) / Planner_B.bi_m;
      }
    }

    da2->data[Planner_B.k_c].re = ratio->data[Planner_B.k_c] * Planner_B.ar_m -
      Planner_B.br_c;
    da2->data[Planner_B.k_c].im = ratio->data[Planner_B.k_c] * Planner_B.re -
      Planner_B.bi_m;
  }

  Planner_B.k_c = j->size[0];
  j->size[0] = a->size[0];
  Planne_emxEnsureCapacity_real_T(j, Planner_B.k_c);
  Planner_B.loop_ub_fb = a->size[0];
  for (Planner_B.k_c = 0; Planner_B.k_c < Planner_B.loop_ub_fb; Planner_B.k_c++)
  {
    j->data[Planner_B.k_c] = a->data[Planner_B.k_c];
  }

  Planner_B.k_c = 0;
  while (Planner_B.k_c <= a->size[0] - 1) {
    Planner_B.ar_m = j->data[Planner_B.k_c];
    if (Planner_B.ar_m < 0.0) {
      j->data[Planner_B.k_c] = -1.0;
    } else if (Planner_B.ar_m > 0.0) {
      j->data[Planner_B.k_c] = 1.0;
    } else if (Planner_B.ar_m == 0.0) {
      j->data[Planner_B.k_c] = 0.0;
    } else {
      j->data[Planner_B.k_c] = (rtNaN);
    }

    Planner_B.k_c++;
  }

  Planner_B.k_c = fa2->size[0];
  fa2->size[0] = a->size[0];
  Plann_emxEnsureCapacity_creal_T(fa2, Planner_B.k_c);
  Planner_B.loop_ub_fb = a->size[0];
  for (Planner_B.k_c = 0; Planner_B.k_c < Planner_B.loop_ub_fb; Planner_B.k_c++)
  {
    Planner_B.ar_m = 3.1415926535897931 / (2.0 * a->data[Planner_B.k_c]);
    fa2->data[Planner_B.k_c].re = Planner_B.ar_m;
    fa2->data[Planner_B.k_c].im = 0.0;
  }

  Planner_B.k_c = b_x->size[0];
  b_x->size[0] = fa2->size[0];
  Plann_emxEnsureCapacity_creal_T(b_x, Planner_B.k_c);
  Planner_B.loop_ub_fb = fa2->size[0];
  for (Planner_B.k_c = 0; Planner_B.k_c < Planner_B.loop_ub_fb; Planner_B.k_c++)
  {
    b_x->data[Planner_B.k_c] = fa2->data[Planner_B.k_c];
  }

  Planner_B.k_c = 0;
  while (Planner_B.k_c <= fa2->size[0] - 1) {
    Planner_sqrt_p(&b_x->data[Planner_B.k_c]);
    Planner_B.k_c++;
  }

  Planner_B.k_c = ratio->size[0];
  Planne_emxEnsureCapacity_real_T(ratio, Planner_B.k_c);
  Planner_B.loop_ub_fb = ratio->size[0];
  for (Planner_B.k_c = 0; Planner_B.k_c < Planner_B.loop_ub_fb; Planner_B.k_c++)
  {
    ratio->data[Planner_B.k_c] /= 4.0 * a->data[Planner_B.k_c];
  }

  Planner_emxInit_creal_T(&a1_1, 1);
  Planner_B.k_c = a1_1->size[0];
  a1_1->size[0] = a1->size[0];
  Plann_emxEnsureCapacity_creal_T(a1_1, Planner_B.k_c);
  Planner_B.loop_ub_fb = a1->size[0];
  for (Planner_B.k_c = 0; Planner_B.k_c < Planner_B.loop_ub_fb; Planner_B.k_c++)
  {
    a1_1->data[Planner_B.k_c].re = a1->data[Planner_B.k_c].re + a2->
      data[Planner_B.k_c].re;
    a1_1->data[Planner_B.k_c].im = a1->data[Planner_B.k_c].im + a2->
      data[Planner_B.k_c].im;
  }

  Planner_power_ms(a1_1, c_x);
  Planner_B.k_c = c_x->size[0];
  Plann_emxEnsureCapacity_creal_T(c_x, Planner_B.k_c);
  Planner_B.loop_ub_fb = c_x->size[0];
  Planner_emxFree_creal_T(&a1_1);
  for (Planner_B.k_c = 0; Planner_B.k_c < Planner_B.loop_ub_fb; Planner_B.k_c++)
  {
    Planner_B.re = 0.0 * c_x->data[Planner_B.k_c].re - 1.5707963267948966 *
      c_x->data[Planner_B.k_c].im;
    Planner_B.ar_m = 0.0 * c_x->data[Planner_B.k_c].im + 1.5707963267948966 *
      c_x->data[Planner_B.k_c].re;
    c_x->data[Planner_B.k_c].re = Planner_B.re;
    c_x->data[Planner_B.k_c].im = Planner_B.ar_m;
  }

  Planner_exp(c_x);
  Planner_power_ms(a2, a1);
  Planner_B.k_c = a1->size[0];
  Plann_emxEnsureCapacity_creal_T(a1, Planner_B.k_c);
  Planner_B.loop_ub_fb = a1->size[0];
  Planner_emxFree_creal_T(&a2);
  for (Planner_B.k_c = 0; Planner_B.k_c < Planner_B.loop_ub_fb; Planner_B.k_c++)
  {
    Planner_B.re = 0.0 * a1->data[Planner_B.k_c].re - 1.5707963267948966 *
      a1->data[Planner_B.k_c].im;
    Planner_B.ar_m = 0.0 * a1->data[Planner_B.k_c].im + 1.5707963267948966 *
      a1->data[Planner_B.k_c].re;
    a1->data[Planner_B.k_c].re = Planner_B.re;
    a1->data[Planner_B.k_c].im = Planner_B.ar_m;
  }

  Planner_exp(a1);
  Planner_power_m(b_x, fa2);
  Planner_B.k_c = drsfa->size[0];
  Plann_emxEnsureCapacity_creal_T(drsfa, Planner_B.k_c);
  Planner_B.loop_ub_fb = drsfa->size[0];
  Planner_emxFree_creal_T(&b_x);
  for (Planner_B.k_c = 0; Planner_B.k_c < Planner_B.loop_ub_fb; Planner_B.k_c++)
  {
    Planner_B.br_c = x->data[Planner_B.k_c].re;
    Planner_B.bi_m = x->data[Planner_B.k_c].im;
    if (Planner_B.bi_m == 0.0) {
      Planner_B.br_c = 1.0 / Planner_B.br_c;
      Planner_B.bi_m = 0.0;
    } else if (Planner_B.br_c == 0.0) {
      Planner_B.br_c = 0.0;
      Planner_B.bi_m = -(1.0 / Planner_B.bi_m);
    } else {
      Planner_B.brm_m = fabs(Planner_B.br_c);
      Planner_B.bim_j = fabs(Planner_B.bi_m);
      if (Planner_B.brm_m > Planner_B.bim_j) {
        Planner_B.brm_m = Planner_B.bi_m / Planner_B.br_c;
        Planner_B.bi_m = Planner_B.brm_m * Planner_B.bi_m + Planner_B.br_c;
        Planner_B.br_c = (Planner_B.brm_m * 0.0 + 1.0) / Planner_B.bi_m;
        Planner_B.bi_m = (0.0 - Planner_B.brm_m) / Planner_B.bi_m;
      } else if (Planner_B.bim_j == Planner_B.brm_m) {
        Planner_B.bim_j = Planner_B.br_c > 0.0 ? 0.5 : -0.5;
        Planner_B.bi_m = Planner_B.bi_m > 0.0 ? 0.5 : -0.5;
        Planner_B.br_c = (0.0 * Planner_B.bi_m + Planner_B.bim_j) /
          Planner_B.brm_m;
        Planner_B.bi_m = (0.0 * Planner_B.bim_j - Planner_B.bi_m) /
          Planner_B.brm_m;
      } else {
        Planner_B.brm_m = Planner_B.br_c / Planner_B.bi_m;
        Planner_B.bi_m += Planner_B.brm_m * Planner_B.br_c;
        Planner_B.br_c = Planner_B.brm_m / Planner_B.bi_m;
        Planner_B.bi_m = (Planner_B.brm_m * 0.0 - 1.0) / Planner_B.bi_m;
      }
    }

    Planner_B.br_c += da2->data[Planner_B.k_c].re;
    Planner_B.bi_m += da2->data[Planner_B.k_c].im;
    Planner_B.ar_m = c_x->data[Planner_B.k_c].re * Planner_B.br_c - c_x->
      data[Planner_B.k_c].im * Planner_B.bi_m;
    Planner_B.re = c_x->data[Planner_B.k_c].re * Planner_B.bi_m + c_x->
      data[Planner_B.k_c].im * Planner_B.br_c;
    Planner_B.brm_m = a1->data[Planner_B.k_c].re * da2->data[Planner_B.k_c].re -
      a1->data[Planner_B.k_c].im * da2->data[Planner_B.k_c].im;
    Planner_B.bi_m = a1->data[Planner_B.k_c].re * da2->data[Planner_B.k_c].im +
      a1->data[Planner_B.k_c].im * da2->data[Planner_B.k_c].re;
    Planner_B.ar_m = (Planner_B.ar_m - Planner_B.brm_m) * j->data[Planner_B.k_c];
    Planner_B.bi_m = (Planner_B.re - Planner_B.bi_m) * j->data[Planner_B.k_c];
    Planner_B.re = drsfa->data[Planner_B.k_c].re * Planner_B.ar_m - drsfa->
      data[Planner_B.k_c].im * Planner_B.bi_m;
    Planner_B.bi_m = drsfa->data[Planner_B.k_c].re * Planner_B.bi_m +
      drsfa->data[Planner_B.k_c].im * Planner_B.ar_m;
    Planner_B.ar_m = r->data[Planner_B.k_c].re * 0.0 - r->data[Planner_B.k_c].im
      * 2.0;
    Planner_B.bim_j = r->data[Planner_B.k_c].re * 2.0 + r->data[Planner_B.k_c].
      im * 0.0;
    Planner_B.ar_m *= ratio->data[Planner_B.k_c];
    Planner_B.bim_j *= ratio->data[Planner_B.k_c];
    Planner_B.ar_m *= 2.0 * ratio->data[Planner_B.k_c] + 1.0;
    Planner_B.bim_j *= 2.0 * ratio->data[Planner_B.k_c] + 1.0;
    Planner_B.brm_m = s->data[Planner_B.k_c].re * Planner_B.ar_m - s->
      data[Planner_B.k_c].im * Planner_B.bim_j;
    Planner_B.br_c = s->data[Planner_B.k_c].re * Planner_B.bim_j + s->
      data[Planner_B.k_c].im * Planner_B.ar_m;
    Planner_B.ar_m = -fa2->data[Planner_B.k_c].re;
    Planner_B.ai_n = -fa2->data[Planner_B.k_c].im;
    if (Planner_B.ai_n == 0.0) {
      Planner_B.bim_j = Planner_B.ar_m / 3.1415926535897931;
      Planner_B.ai_n = 0.0;
    } else if (Planner_B.ar_m == 0.0) {
      Planner_B.bim_j = 0.0;
      Planner_B.ai_n /= 3.1415926535897931;
    } else {
      Planner_B.bim_j = Planner_B.ar_m / 3.1415926535897931;
      Planner_B.ai_n /= 3.1415926535897931;
    }

    Planner_B.ar_m = r->data[Planner_B.k_c].re * Planner_B.bim_j - r->
      data[Planner_B.k_c].im * Planner_B.ai_n;
    Planner_B.bim_j = r->data[Planner_B.k_c].re * Planner_B.ai_n + r->
      data[Planner_B.k_c].im * Planner_B.bim_j;
    Planner_B.brm_m += Planner_B.ar_m;
    Planner_B.br_c += Planner_B.bim_j;
    Planner_B.ar_m = fa1->data[Planner_B.k_c].re * Planner_B.brm_m - fa1->
      data[Planner_B.k_c].im * Planner_B.br_c;
    Planner_B.brm_m = fa1->data[Planner_B.k_c].re * Planner_B.br_c + fa1->
      data[Planner_B.k_c].im * Planner_B.brm_m;
    drsfa->data[Planner_B.k_c].re = Planner_B.re + Planner_B.ar_m;
    drsfa->data[Planner_B.k_c].im = Planner_B.bi_m + Planner_B.brm_m;
  }

  Planner_emxFree_real_T(&j);
  Planner_emxFree_creal_T(&c_x);
  Planner_emxFree_creal_T(&x);
  Planner_emxFree_real_T(&ratio);
  Planner_emxFree_creal_T(&da2);
  Planner_emxFree_creal_T(&r);
  Planner_emxFree_creal_T(&s);
  Planner_emxFree_creal_T(&fa2);
  Planner_emxFree_creal_T(&fa1);
  Planner_emxFree_creal_T(&a1);
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_fresnelgSmalla1(const emxArray_real_T_Planner_T *
  a, const emxArray_real_T_Planner_T *d, const emxArray_real_T_Planner_T *c,
  emxArray_creal_T_Planner_T *z, emxArray_creal_T_Planner_T *dz)
{
  emxArray_real_T_Planner_T *dk;
  emxArray_real_T_Planner_T *k;
  emxArray_creal_T_Planner_T *nik;
  emxArray_creal_T_Planner_T *e;
  emxArray_creal_T_Planner_T *m2C;
  emxArray_creal_T_Planner_T *dm2C;
  emxArray_creal_T_Planner_T *t;
  emxArray_creal_T_Planner_T *dt;
  emxArray_creal_T_Planner_T *dp;
  int32_T n;
  emxArray_real_T_Planner_T *y;
  emxArray_real_T_Planner_T *z1;
  int32_T b_k;
  emxArray_creal_T_Planner_T *A_tmp;
  emxArray_creal_T_Planner_T *dt_tmp;
  int32_T loop_ub;
  int32_T i;
  real_T ar;
  real_T ai;
  real_T br;
  real_T bi;
  real_T brm;
  real_T A_tmp_im;
  int32_T n_re;
  Planner_emxInit_real_T(&dk, 1);
  b_k = dk->size[0];
  dk->size[0] = a->size[0];
  Planne_emxEnsureCapacity_real_T(dk, b_k);
  loop_ub = a->size[0];
  for (b_k = 0; b_k < loop_ub; b_k++) {
    dk->data[b_k] = 2.0 * a->data[b_k];
  }

  Planner_emxInit_real_T(&k, 1);
  b_k = k->size[0];
  k->size[0] = d->size[0];
  Planne_emxEnsureCapacity_real_T(k, b_k);
  loop_ub = d->size[0];
  for (b_k = 0; b_k < loop_ub; b_k++) {
    k->data[b_k] = d->data[b_k] - a->data[b_k];
  }

  Planner_emxInit_creal_T(&nik, 1);
  b_k = nik->size[0];
  nik->size[0] = k->size[0];
  Plann_emxEnsureCapacity_creal_T(nik, b_k);
  loop_ub = k->size[0];
  for (b_k = 0; b_k < loop_ub; b_k++) {
    nik->data[b_k].re = k->data[b_k] * 0.0;
    nik->data[b_k].im = -k->data[b_k];
  }

  Planner_emxInit_creal_T(&e, 1);
  b_k = e->size[0];
  e->size[0] = nik->size[0];
  Plann_emxEnsureCapacity_creal_T(e, b_k);
  loop_ub = nik->size[0];
  for (b_k = 0; b_k < loop_ub; b_k++) {
    e->data[b_k].re = -nik->data[b_k].re;
    e->data[b_k].im = -nik->data[b_k].im;
  }

  Planner_emxInit_creal_T(&A_tmp, 1);
  Planner_exp(e);
  b_k = A_tmp->size[0];
  A_tmp->size[0] = dk->size[0];
  Plann_emxEnsureCapacity_creal_T(A_tmp, b_k);
  loop_ub = dk->size[0];
  for (b_k = 0; b_k < loop_ub; b_k++) {
    A_tmp->data[b_k].re = dk->data[b_k] * 0.0;
    A_tmp->data[b_k].im = dk->data[b_k] * 0.5;
  }

  Planner_emxInit_creal_T(&m2C, 1);
  Planner_emxInit_real_T(&y, 1);
  Planner_power(k, y);
  b_k = m2C->size[0];
  m2C->size[0] = A_tmp->size[0];
  Plann_emxEnsureCapacity_creal_T(m2C, b_k);
  loop_ub = A_tmp->size[0];
  for (b_k = 0; b_k < loop_ub; b_k++) {
    ar = A_tmp->data[b_k].re;
    ai = A_tmp->data[b_k].im;
    br = y->data[b_k];
    if (ai == 0.0) {
      ar /= br;
      A_tmp_im = 0.0;
    } else if (ar == 0.0) {
      ar = 0.0;
      A_tmp_im = ai / br;
    } else {
      ar /= br;
      A_tmp_im = ai / br;
    }

    m2C->data[b_k].re = -2.0 * ar;
    m2C->data[b_k].im = -2.0 * A_tmp_im;
  }

  Planner_emxInit_real_T(&z1, 1);
  b_k = y->size[0];
  y->size[0] = k->size[0];
  Planne_emxEnsureCapacity_real_T(y, b_k);
  b_k = z1->size[0];
  z1->size[0] = y->size[0];
  Planne_emxEnsureCapacity_real_T(z1, b_k);
  loop_ub = y->size[0];
  for (b_k = 0; b_k < loop_ub; b_k++) {
    z1->data[b_k] = y->data[b_k];
  }

  for (b_k = 0; b_k < y->size[0]; b_k++) {
    z1->data[b_k] = rt_powd_snf(k->data[b_k], 3.0);
  }

  Planner_emxInit_creal_T(&dm2C, 1);
  b_k = dm2C->size[0];
  dm2C->size[0] = dk->size[0];
  Plann_emxEnsureCapacity_creal_T(dm2C, b_k);
  loop_ub = dk->size[0];
  for (b_k = 0; b_k < loop_ub; b_k++) {
    ar = -(0.0 * dk->data[b_k] + 0.0 * k->data[b_k]);
    ai = -(2.0 * dk->data[b_k] + 2.0 * k->data[b_k]);
    br = z1->data[b_k];
    if (ai == 0.0) {
      A_tmp_im = ar / br;
      ai = 0.0;
    } else if (ar == 0.0) {
      A_tmp_im = 0.0;
      ai /= br;
    } else {
      A_tmp_im = (rtNaN);
      ai /= br;
    }

    dm2C->data[b_k].re = A_tmp_im;
    dm2C->data[b_k].im = ai;
  }

  Planner_emxFree_real_T(&z1);
  Planner_emxFree_real_T(&dk);
  Planner_emxInit_creal_T(&t, 1);
  b_k = t->size[0];
  t->size[0] = e->size[0];
  Plann_emxEnsureCapacity_creal_T(t, b_k);
  loop_ub = e->size[0];
  for (b_k = 0; b_k < loop_ub; b_k++) {
    ar = 1.0 - e->data[b_k].re;
    ai = 0.0 - e->data[b_k].im;
    br = nik->data[b_k].re;
    bi = nik->data[b_k].im;
    if (bi == 0.0) {
      if (ai == 0.0) {
        A_tmp_im = ar / br;
        ai = 0.0;
      } else if (ar == 0.0) {
        A_tmp_im = 0.0;
        ai /= br;
      } else {
        A_tmp_im = ar / br;
        ai /= br;
      }
    } else if (br == 0.0) {
      if (ar == 0.0) {
        A_tmp_im = ai / bi;
        ai = 0.0;
      } else if (ai == 0.0) {
        A_tmp_im = 0.0;
        ai = -(ar / bi);
      } else {
        A_tmp_im = ai / bi;
        ai = -(ar / bi);
      }
    } else {
      brm = fabs(br);
      A_tmp_im = fabs(bi);
      if (brm > A_tmp_im) {
        brm = bi / br;
        br += brm * bi;
        A_tmp_im = (brm * ai + ar) / br;
        ai = (ai - brm * ar) / br;
      } else if (A_tmp_im == brm) {
        br = br > 0.0 ? 0.5 : -0.5;
        bi = bi > 0.0 ? 0.5 : -0.5;
        A_tmp_im = (ar * br + ai * bi) / brm;
        ai = (ai * br - ar * bi) / brm;
      } else {
        brm = br / bi;
        br = brm * br + bi;
        A_tmp_im = (brm * ar + ai) / br;
        ai = (brm * ai - ar) / br;
      }
    }

    t->data[b_k].re = A_tmp_im;
    t->data[b_k].im = ai;
  }

  Planner_emxInit_creal_T(&dt_tmp, 1);
  b_k = dt_tmp->size[0];
  dt_tmp->size[0] = k->size[0];
  Plann_emxEnsureCapacity_creal_T(dt_tmp, b_k);
  loop_ub = k->size[0];
  for (b_k = 0; b_k < loop_ub; b_k++) {
    dt_tmp->data[b_k].re = k->data[b_k] * 0.0;
    dt_tmp->data[b_k].im = k->data[b_k];
  }

  Planner_emxInit_creal_T(&dt, 1);
  b_k = dt->size[0];
  dt->size[0] = dt_tmp->size[0];
  Plann_emxEnsureCapacity_creal_T(dt, b_k);
  loop_ub = dt_tmp->size[0];
  for (b_k = 0; b_k < loop_ub; b_k++) {
    dt->data[b_k] = dt_tmp->data[b_k];
  }

  Planner_emxInit_creal_T(&dp, 1);
  Planner_exp(dt);
  b_k = dp->size[0];
  dp->size[0] = dt_tmp->size[0];
  Plann_emxEnsureCapacity_creal_T(dp, b_k);
  loop_ub = dt_tmp->size[0];
  for (b_k = 0; b_k < loop_ub; b_k++) {
    dp->data[b_k] = dt_tmp->data[b_k];
  }

  Planner_exp(dp);
  Planner_power(k, y);
  b_k = dt->size[0];
  dt->size[0] = k->size[0];
  Plann_emxEnsureCapacity_creal_T(dt, b_k);
  loop_ub = k->size[0];
  for (b_k = 0; b_k < loop_ub; b_k++) {
    A_tmp_im = dp->data[b_k].re - 1.0;
    ai = dp->data[b_k].im;
    ar = -((0.0 * A_tmp_im - ai) + k->data[b_k] * dt->data[b_k].re);
    ai = -((0.0 * ai + A_tmp_im) + k->data[b_k] * dt->data[b_k].im);
    br = y->data[b_k];
    if (ai == 0.0) {
      A_tmp_im = ar / br;
      ai = 0.0;
    } else if (ar == 0.0) {
      A_tmp_im = 0.0;
      ai /= br;
    } else {
      A_tmp_im = ar / br;
      ai /= br;
    }

    dt->data[b_k].re = A_tmp_im;
    dt->data[b_k].im = ai;
  }

  Planner_emxFree_real_T(&y);
  Planner_emxFree_real_T(&k);
  b_k = nik->size[0];
  Plann_emxEnsureCapacity_creal_T(nik, b_k);
  loop_ub = nik->size[0];
  for (b_k = 0; b_k < loop_ub; b_k++) {
    ar = nik->data[b_k].re;
    ai = nik->data[b_k].im;
    if (ai == 0.0) {
      A_tmp_im = ar / 2.0;
      ai = 0.0;
    } else if (ar == 0.0) {
      A_tmp_im = 0.0;
      ai /= 2.0;
    } else {
      A_tmp_im = ar / 2.0;
      ai /= 2.0;
    }

    nik->data[b_k].re = A_tmp_im;
    nik->data[b_k].im = ai;
  }

  b_k = e->size[0];
  Plann_emxEnsureCapacity_creal_T(e, b_k);
  loop_ub = e->size[0];
  for (b_k = 0; b_k < loop_ub; b_k++) {
    e->data[b_k].re = -e->data[b_k].re;
    e->data[b_k].im = -e->data[b_k].im;
  }

  b_k = dp->size[0];
  dp->size[0] = dt_tmp->size[0];
  Plann_emxEnsureCapacity_creal_T(dp, b_k);
  loop_ub = dt_tmp->size[0];
  for (b_k = 0; b_k < loop_ub; b_k++) {
    dp->data[b_k] = dt_tmp->data[b_k];
  }

  Planner_emxFree_creal_T(&dt_tmp);
  Planner_exp(dp);
  b_k = dp->size[0];
  Plann_emxEnsureCapacity_creal_T(dp, b_k);
  loop_ub = dp->size[0];
  for (b_k = 0; b_k < loop_ub; b_k++) {
    A_tmp_im = 0.0 * dp->data[b_k].re - dp->data[b_k].im;
    ai = 0.0 * dp->data[b_k].im + dp->data[b_k].re;
    dp->data[b_k].re = A_tmp_im;
    dp->data[b_k].im = ai;
  }

  b_k = z->size[0];
  z->size[0] = t->size[0];
  Plann_emxEnsureCapacity_creal_T(z, b_k);
  loop_ub = t->size[0];
  for (b_k = 0; b_k < loop_ub; b_k++) {
    z->data[b_k] = t->data[b_k];
  }

  b_k = dz->size[0];
  dz->size[0] = dt->size[0];
  Plann_emxEnsureCapacity_creal_T(dz, b_k);
  loop_ub = dt->size[0];
  for (b_k = 0; b_k < loop_ub; b_k++) {
    dz->data[b_k] = dt->data[b_k];
  }

  for (n = 0; n < 20; n++) {
    b_k = ((n + 1) << 1) - 1;
    n_re = n + 1;
    i = t->size[0];
    Plann_emxEnsureCapacity_creal_T(t, i);
    loop_ub = t->size[0];
    for (i = 0; i < loop_ub; i++) {
      ai = static_cast<real_T>(n_re) + nik->data[i].re;
      br = nik->data[i].im;
      ar = ai * e->data[i].re - br * e->data[i].im;
      br = ai * e->data[i].im + br * e->data[i].re;
      t->data[i].re = static_cast<real_T>(b_k) * t->data[i].re + ar;
      t->data[i].im = static_cast<real_T>(b_k) * t->data[i].im + br;
    }

    n_re = n + 1;
    i = dt->size[0];
    dt->size[0] = m2C->size[0];
    Plann_emxEnsureCapacity_creal_T(dt, i);
    loop_ub = m2C->size[0];
    for (i = 0; i < loop_ub; i++) {
      bi = 0.0 * e->data[i].re - 0.5 * e->data[i].im;
      ar = 0.0 * e->data[i].im + 0.5 * e->data[i].re;
      ai = static_cast<real_T>(n_re) + nik->data[i].re;
      br = nik->data[i].im;
      A_tmp_im = dp->data[i].re * ai - dp->data[i].im * br;
      ai = dp->data[i].re * br + dp->data[i].im * ai;
      A_tmp_im += static_cast<real_T>(b_k) * dt->data[i].re + bi;
      ai += static_cast<real_T>(b_k) * dt->data[i].im + ar;
      ar = m2C->data[i].re * A_tmp_im - m2C->data[i].im * ai;
      A_tmp_im = m2C->data[i].re * ai + m2C->data[i].im * A_tmp_im;
      ai = t->data[i].re * dm2C->data[i].re - t->data[i].im * dm2C->data[i].im;
      br = t->data[i].re * dm2C->data[i].im + t->data[i].im * dm2C->data[i].re;
      dt->data[i].re = ar + ai;
      dt->data[i].im = A_tmp_im + br;
    }

    b_k = t->size[0];
    t->size[0] = m2C->size[0];
    Plann_emxEnsureCapacity_creal_T(t, b_k);
    loop_ub = m2C->size[0];
    for (b_k = 0; b_k < loop_ub; b_k++) {
      A_tmp_im = m2C->data[b_k].re * t->data[b_k].re - m2C->data[b_k].im *
        t->data[b_k].im;
      ai = m2C->data[b_k].re * t->data[b_k].im + m2C->data[b_k].im * t->data[b_k]
        .re;
      t->data[b_k].re = A_tmp_im;
      t->data[b_k].im = ai;
    }

    b_k = dz->size[0];
    Plann_emxEnsureCapacity_creal_T(dz, b_k);
    loop_ub = dz->size[0];
    for (b_k = 0; b_k < loop_ub; b_k++) {
      dz->data[b_k].re += dt->data[b_k].re;
      dz->data[b_k].im += dt->data[b_k].im;
    }

    b_k = z->size[0];
    Plann_emxEnsureCapacity_creal_T(z, b_k);
    loop_ub = z->size[0];
    for (b_k = 0; b_k < loop_ub; b_k++) {
      z->data[b_k].re += t->data[b_k].re;
      z->data[b_k].im += t->data[b_k].im;
    }

    n_re = n + 2;
    b_k = dp->size[0];
    dp->size[0] = e->size[0];
    Plann_emxEnsureCapacity_creal_T(dp, b_k);
    loop_ub = e->size[0];
    for (b_k = 0; b_k < loop_ub; b_k++) {
      br = e->data[b_k].re * 0.0 - e->data[b_k].im;
      ai = e->data[b_k].im * 0.0 + e->data[b_k].re;
      ar = A_tmp->data[b_k].re * dp->data[b_k].re - A_tmp->data[b_k].im *
        dp->data[b_k].im;
      A_tmp_im = A_tmp->data[b_k].re * dp->data[b_k].im + A_tmp->data[b_k].im *
        dp->data[b_k].re;
      ar += br;
      ai += A_tmp_im;
      if (ai == 0.0) {
        A_tmp_im = ar / static_cast<real_T>(n_re);
        ai = 0.0;
      } else if (ar == 0.0) {
        A_tmp_im = 0.0;
        ai /= static_cast<real_T>(n_re);
      } else {
        A_tmp_im = ar / static_cast<real_T>(n_re);
        ai /= static_cast<real_T>(n_re);
      }

      dp->data[b_k].re = A_tmp_im;
      dp->data[b_k].im = ai;
    }

    n_re = n + 2;
    b_k = e->size[0];
    Plann_emxEnsureCapacity_creal_T(e, b_k);
    loop_ub = e->size[0];
    for (b_k = 0; b_k < loop_ub; b_k++) {
      br = e->data[b_k].re * A_tmp->data[b_k].re - e->data[b_k].im * A_tmp->
        data[b_k].im;
      ai = e->data[b_k].re * A_tmp->data[b_k].im + e->data[b_k].im * A_tmp->
        data[b_k].re;
      if (ai == 0.0) {
        A_tmp_im = br / static_cast<real_T>(n_re);
        ai = 0.0;
      } else if (br == 0.0) {
        A_tmp_im = 0.0;
        ai /= static_cast<real_T>(n_re);
      } else {
        A_tmp_im = br / static_cast<real_T>(n_re);
        ai /= static_cast<real_T>(n_re);
      }

      e->data[b_k].re = A_tmp_im;
      e->data[b_k].im = ai;
    }
  }

  Planner_emxFree_creal_T(&A_tmp);
  Planner_emxFree_creal_T(&dt);
  Planner_emxFree_creal_T(&t);
  Planner_emxFree_creal_T(&dm2C);
  Planner_emxFree_creal_T(&m2C);
  Planner_emxFree_creal_T(&e);
  b_k = nik->size[0];
  nik->size[0] = c->size[0];
  Plann_emxEnsureCapacity_creal_T(nik, b_k);
  loop_ub = c->size[0];
  for (b_k = 0; b_k < loop_ub; b_k++) {
    nik->data[b_k].re = c->data[b_k] * 0.0;
    nik->data[b_k].im = c->data[b_k];
  }

  b_k = dp->size[0];
  dp->size[0] = nik->size[0];
  Plann_emxEnsureCapacity_creal_T(dp, b_k);
  loop_ub = nik->size[0];
  for (b_k = 0; b_k < loop_ub; b_k++) {
    dp->data[b_k] = nik->data[b_k];
  }

  Planner_exp(dp);
  b_k = z->size[0];
  Plann_emxEnsureCapacity_creal_T(z, b_k);
  loop_ub = z->size[0];
  for (b_k = 0; b_k < loop_ub; b_k++) {
    A_tmp_im = z->data[b_k].re * dp->data[b_k].re - z->data[b_k].im * dp->
      data[b_k].im;
    ai = z->data[b_k].re * dp->data[b_k].im + z->data[b_k].im * dp->data[b_k].re;
    z->data[b_k].re = A_tmp_im;
    z->data[b_k].im = ai;
  }

  b_k = dp->size[0];
  dp->size[0] = nik->size[0];
  Plann_emxEnsureCapacity_creal_T(dp, b_k);
  loop_ub = nik->size[0];
  for (b_k = 0; b_k < loop_ub; b_k++) {
    dp->data[b_k] = nik->data[b_k];
  }

  Planner_emxFree_creal_T(&nik);
  Planner_exp(dp);
  b_k = dz->size[0];
  Plann_emxEnsureCapacity_creal_T(dz, b_k);
  loop_ub = dz->size[0];
  for (b_k = 0; b_k < loop_ub; b_k++) {
    A_tmp_im = dz->data[b_k].re * dp->data[b_k].re - dz->data[b_k].im * dp->
      data[b_k].im;
    ai = dz->data[b_k].re * dp->data[b_k].im + dz->data[b_k].im * dp->data[b_k].
      re;
    dz->data[b_k].re = A_tmp_im;
    dz->data[b_k].im = ai;
  }

  Planner_emxFree_creal_T(&dp);
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_fresnelg1(const emxArray_real_T_Planner_T *a,
  const emxArray_real_T_Planner_T *d, const emxArray_real_T_Planner_T *c,
  emxArray_creal_T_Planner_T *z, emxArray_creal_T_Planner_T *dz)
{
  emxArray_boolean_T_Planner_T *criteria;
  emxArray_real_T_Planner_T *ilarge;
  emxArray_real_T_Planner_T *ismall;
  emxArray_uint32_T_Planner_T *izero;
  emxArray_creal_T_Planner_T *b;
  emxArray_creal_T_Planner_T *e;
  emxArray_int32_T_Planner_T *ii;
  emxArray_real_T_Planner_T *d_0;
  emxArray_real_T_Planner_T *a_0;
  emxArray_real_T_Planner_T *d_1;
  emxArray_real_T_Planner_T *c_0;
  emxArray_real_T_Planner_T *a_1;
  emxArray_real_T_Planner_T *d_2;
  emxArray_real_T_Planner_T *c_1;
  boolean_T exitg1;
  Planner_B.f_idx_0 = static_cast<uint32_T>(a->size[0]);
  Planner_B.k_ie = z->size[0];
  z->size[0] = static_cast<int32_T>(Planner_B.f_idx_0);
  Plann_emxEnsureCapacity_creal_T(z, Planner_B.k_ie);
  Planner_B.nx_o = static_cast<int32_T>(Planner_B.f_idx_0);
  for (Planner_B.k_ie = 0; Planner_B.k_ie < Planner_B.nx_o; Planner_B.k_ie++) {
    z->data[Planner_B.k_ie].re = 0.0;
    z->data[Planner_B.k_ie].im = 0.0;
  }

  Planner_B.k_ie = dz->size[0];
  dz->size[0] = static_cast<int32_T>(Planner_B.f_idx_0);
  Plann_emxEnsureCapacity_creal_T(dz, Planner_B.k_ie);
  Planner_B.nx_o = static_cast<int32_T>(Planner_B.f_idx_0);
  for (Planner_B.k_ie = 0; Planner_B.k_ie < Planner_B.nx_o; Planner_B.k_ie++) {
    dz->data[Planner_B.k_ie].re = 0.0;
    dz->data[Planner_B.k_ie].im = 0.0;
  }

  Planner_emxInit_real_T(&d_0, 1);
  Planner_B.k_ie = d_0->size[0];
  d_0->size[0] = d->size[0];
  Planne_emxEnsureCapacity_real_T(d_0, Planner_B.k_ie);
  Planner_B.nx_o = d->size[0];
  for (Planner_B.k_ie = 0; Planner_B.k_ie < Planner_B.nx_o; Planner_B.k_ie++) {
    d_0->data[Planner_B.k_ie] = d->data[Planner_B.k_ie] - a->data[Planner_B.k_ie];
  }

  Planner_emxInit_real_T(&ilarge, 1);
  Planner_power(d_0, ilarge);
  Planner_B.k_ie = ilarge->size[0];
  Planne_emxEnsureCapacity_real_T(ilarge, Planner_B.k_ie);
  Planner_B.nx_o = ilarge->size[0];
  Planner_emxFree_real_T(&d_0);
  for (Planner_B.k_ie = 0; Planner_B.k_ie < Planner_B.nx_o; Planner_B.k_ie++) {
    ilarge->data[Planner_B.k_ie] /= 4.0 * a->data[Planner_B.k_ie];
  }

  Planner_emxInit_real_T(&ismall, 1);
  Planner_B.k_ie = ismall->size[0];
  ismall->size[0] = ilarge->size[0];
  Planne_emxEnsureCapacity_real_T(ismall, Planner_B.k_ie);
  Planner_B.k_ie = 0;
  while (Planner_B.k_ie <= ilarge->size[0] - 1) {
    ismall->data[Planner_B.k_ie] = fabs(ilarge->data[Planner_B.k_ie]);
    Planner_B.k_ie++;
  }

  Planner_emxInit_boolean_T(&criteria, 1);
  Planner_B.k_ie = criteria->size[0];
  criteria->size[0] = ismall->size[0];
  Pla_emxEnsureCapacity_boolean_T(criteria, Planner_B.k_ie);
  Planner_B.nx_o = ismall->size[0];
  for (Planner_B.k_ie = 0; Planner_B.k_ie < Planner_B.nx_o; Planner_B.k_ie++) {
    criteria->data[Planner_B.k_ie] = (ismall->data[Planner_B.k_ie] <
      628.31853071795865);
  }

  Planner_emxInit_int32_T(&ii, 1);
  Planner_B.nx_o = criteria->size[0];
  Planner_B.idx_m = 0;
  Planner_B.k_ie = ii->size[0];
  ii->size[0] = criteria->size[0];
  Plann_emxEnsureCapacity_int32_T(ii, Planner_B.k_ie);
  Planner_B.k_ie = 0;
  exitg1 = false;
  while ((!exitg1) && (Planner_B.k_ie <= Planner_B.nx_o - 1)) {
    if (criteria->data[Planner_B.k_ie]) {
      Planner_B.idx_m++;
      ii->data[Planner_B.idx_m - 1] = Planner_B.k_ie + 1;
      if (Planner_B.idx_m >= Planner_B.nx_o) {
        exitg1 = true;
      } else {
        Planner_B.k_ie++;
      }
    } else {
      Planner_B.k_ie++;
    }
  }

  if (criteria->size[0] == 1) {
    if (Planner_B.idx_m == 0) {
      ii->size[0] = 0;
    }
  } else {
    Planner_B.k_ie = ii->size[0];
    if (1 > Planner_B.idx_m) {
      ii->size[0] = 0;
    } else {
      ii->size[0] = Planner_B.idx_m;
    }

    Plann_emxEnsureCapacity_int32_T(ii, Planner_B.k_ie);
  }

  Planner_B.k_ie = ilarge->size[0];
  ilarge->size[0] = ii->size[0];
  Planne_emxEnsureCapacity_real_T(ilarge, Planner_B.k_ie);
  Planner_B.nx_o = ii->size[0];
  for (Planner_B.k_ie = 0; Planner_B.k_ie < Planner_B.nx_o; Planner_B.k_ie++) {
    ilarge->data[Planner_B.k_ie] = ii->data[Planner_B.k_ie];
  }

  Planner_B.k_ie = criteria->size[0];
  Pla_emxEnsureCapacity_boolean_T(criteria, Planner_B.k_ie);
  Planner_B.nx_o = criteria->size[0];
  for (Planner_B.k_ie = 0; Planner_B.k_ie < Planner_B.nx_o; Planner_B.k_ie++) {
    criteria->data[Planner_B.k_ie] = !criteria->data[Planner_B.k_ie];
  }

  Planner_B.nx_o = criteria->size[0];
  Planner_B.idx_m = 0;
  Planner_B.k_ie = ii->size[0];
  ii->size[0] = criteria->size[0];
  Plann_emxEnsureCapacity_int32_T(ii, Planner_B.k_ie);
  Planner_B.k_ie = 0;
  exitg1 = false;
  while ((!exitg1) && (Planner_B.k_ie <= Planner_B.nx_o - 1)) {
    if (criteria->data[Planner_B.k_ie]) {
      Planner_B.idx_m++;
      ii->data[Planner_B.idx_m - 1] = Planner_B.k_ie + 1;
      if (Planner_B.idx_m >= Planner_B.nx_o) {
        exitg1 = true;
      } else {
        Planner_B.k_ie++;
      }
    } else {
      Planner_B.k_ie++;
    }
  }

  if (criteria->size[0] == 1) {
    if (Planner_B.idx_m == 0) {
      ii->size[0] = 0;
    }
  } else {
    Planner_B.k_ie = ii->size[0];
    if (1 > Planner_B.idx_m) {
      ii->size[0] = 0;
    } else {
      ii->size[0] = Planner_B.idx_m;
    }

    Plann_emxEnsureCapacity_int32_T(ii, Planner_B.k_ie);
  }

  Planner_B.k_ie = ismall->size[0];
  ismall->size[0] = ii->size[0];
  Planne_emxEnsureCapacity_real_T(ismall, Planner_B.k_ie);
  Planner_B.nx_o = ii->size[0];
  for (Planner_B.k_ie = 0; Planner_B.k_ie < Planner_B.nx_o; Planner_B.k_ie++) {
    ismall->data[Planner_B.k_ie] = ii->data[Planner_B.k_ie];
  }

  Planner_B.k_ie = criteria->size[0];
  criteria->size[0] = d->size[0];
  Pla_emxEnsureCapacity_boolean_T(criteria, Planner_B.k_ie);
  Planner_B.nx_o = d->size[0];
  for (Planner_B.k_ie = 0; Planner_B.k_ie < Planner_B.nx_o; Planner_B.k_ie++) {
    criteria->data[Planner_B.k_ie] = ((d->data[Planner_B.k_ie] == 0.0) &&
      (a->data[Planner_B.k_ie] == 0.0));
  }

  Planner_B.nx_o = criteria->size[0];
  Planner_B.idx_m = 0;
  Planner_B.k_ie = ii->size[0];
  ii->size[0] = criteria->size[0];
  Plann_emxEnsureCapacity_int32_T(ii, Planner_B.k_ie);
  Planner_B.k_ie = 0;
  exitg1 = false;
  while ((!exitg1) && (Planner_B.k_ie <= Planner_B.nx_o - 1)) {
    if (criteria->data[Planner_B.k_ie]) {
      Planner_B.idx_m++;
      ii->data[Planner_B.idx_m - 1] = Planner_B.k_ie + 1;
      if (Planner_B.idx_m >= Planner_B.nx_o) {
        exitg1 = true;
      } else {
        Planner_B.k_ie++;
      }
    } else {
      Planner_B.k_ie++;
    }
  }

  if (criteria->size[0] == 1) {
    if (Planner_B.idx_m == 0) {
      ii->size[0] = 0;
    }
  } else {
    Planner_B.k_ie = ii->size[0];
    if (1 > Planner_B.idx_m) {
      ii->size[0] = 0;
    } else {
      ii->size[0] = Planner_B.idx_m;
    }

    Plann_emxEnsureCapacity_int32_T(ii, Planner_B.k_ie);
  }

  Planner_emxFree_boolean_T(&criteria);
  Planner_emxInit_uint32_T(&izero, 1);
  Planner_B.k_ie = izero->size[0];
  izero->size[0] = ii->size[0];
  Plan_emxEnsureCapacity_uint32_T(izero, Planner_B.k_ie);
  Planner_B.nx_o = ii->size[0];
  for (Planner_B.k_ie = 0; Planner_B.k_ie < Planner_B.nx_o; Planner_B.k_ie++) {
    izero->data[Planner_B.k_ie] = static_cast<uint32_T>(ii->data[Planner_B.k_ie]);
  }

  Planner_emxInit_creal_T(&b, 1);
  Planner_emxInit_creal_T(&e, 1);
  if (ilarge->size[0] != 0) {
    Planner_emxInit_real_T(&a_0, 1);
    Planner_B.k_ie = a_0->size[0];
    a_0->size[0] = ilarge->size[0];
    Planne_emxEnsureCapacity_real_T(a_0, Planner_B.k_ie);
    Planner_B.nx_o = ilarge->size[0];
    for (Planner_B.k_ie = 0; Planner_B.k_ie < Planner_B.nx_o; Planner_B.k_ie++)
    {
      a_0->data[Planner_B.k_ie] = a->data[static_cast<int32_T>(ilarge->
        data[Planner_B.k_ie]) - 1];
    }

    Planner_emxInit_real_T(&d_1, 1);
    Planner_B.k_ie = d_1->size[0];
    d_1->size[0] = ilarge->size[0];
    Planne_emxEnsureCapacity_real_T(d_1, Planner_B.k_ie);
    Planner_B.nx_o = ilarge->size[0];
    for (Planner_B.k_ie = 0; Planner_B.k_ie < Planner_B.nx_o; Planner_B.k_ie++)
    {
      d_1->data[Planner_B.k_ie] = d->data[static_cast<int32_T>(ilarge->
        data[Planner_B.k_ie]) - 1];
    }

    Planner_emxInit_real_T(&c_0, 1);
    Planner_B.k_ie = c_0->size[0];
    c_0->size[0] = ilarge->size[0];
    Planne_emxEnsureCapacity_real_T(c_0, Planner_B.k_ie);
    Planner_B.nx_o = ilarge->size[0];
    for (Planner_B.k_ie = 0; Planner_B.k_ie < Planner_B.nx_o; Planner_B.k_ie++)
    {
      c_0->data[Planner_B.k_ie] = c->data[static_cast<int32_T>(ilarge->
        data[Planner_B.k_ie]) - 1];
    }

    Planner_fresnelgLargea1(a_0, d_1, c_0, b, e);
    Planner_B.nx_o = b->size[0];
    Planner_emxFree_real_T(&c_0);
    Planner_emxFree_real_T(&d_1);
    Planner_emxFree_real_T(&a_0);
    for (Planner_B.k_ie = 0; Planner_B.k_ie < Planner_B.nx_o; Planner_B.k_ie++)
    {
      z->data[static_cast<int32_T>(ilarge->data[Planner_B.k_ie]) - 1] = b->
        data[Planner_B.k_ie];
    }

    Planner_B.nx_o = e->size[0];
    for (Planner_B.k_ie = 0; Planner_B.k_ie < Planner_B.nx_o; Planner_B.k_ie++)
    {
      dz->data[static_cast<int32_T>(ilarge->data[Planner_B.k_ie]) - 1] = e->
        data[Planner_B.k_ie];
    }
  }

  Planner_emxFree_real_T(&ilarge);
  if (ismall->size[0] != 0) {
    Planner_emxInit_real_T(&a_1, 1);
    Planner_B.k_ie = a_1->size[0];
    a_1->size[0] = ismall->size[0];
    Planne_emxEnsureCapacity_real_T(a_1, Planner_B.k_ie);
    Planner_B.nx_o = ismall->size[0];
    for (Planner_B.k_ie = 0; Planner_B.k_ie < Planner_B.nx_o; Planner_B.k_ie++)
    {
      a_1->data[Planner_B.k_ie] = a->data[static_cast<int32_T>(ismall->
        data[Planner_B.k_ie]) - 1];
    }

    Planner_emxInit_real_T(&d_2, 1);
    Planner_B.k_ie = d_2->size[0];
    d_2->size[0] = ismall->size[0];
    Planne_emxEnsureCapacity_real_T(d_2, Planner_B.k_ie);
    Planner_B.nx_o = ismall->size[0];
    for (Planner_B.k_ie = 0; Planner_B.k_ie < Planner_B.nx_o; Planner_B.k_ie++)
    {
      d_2->data[Planner_B.k_ie] = d->data[static_cast<int32_T>(ismall->
        data[Planner_B.k_ie]) - 1];
    }

    Planner_emxInit_real_T(&c_1, 1);
    Planner_B.k_ie = c_1->size[0];
    c_1->size[0] = ismall->size[0];
    Planne_emxEnsureCapacity_real_T(c_1, Planner_B.k_ie);
    Planner_B.nx_o = ismall->size[0];
    for (Planner_B.k_ie = 0; Planner_B.k_ie < Planner_B.nx_o; Planner_B.k_ie++)
    {
      c_1->data[Planner_B.k_ie] = c->data[static_cast<int32_T>(ismall->
        data[Planner_B.k_ie]) - 1];
    }

    Planner_fresnelgSmalla1(a_1, d_2, c_1, b, e);
    Planner_B.nx_o = b->size[0];
    Planner_emxFree_real_T(&c_1);
    Planner_emxFree_real_T(&d_2);
    Planner_emxFree_real_T(&a_1);
    for (Planner_B.k_ie = 0; Planner_B.k_ie < Planner_B.nx_o; Planner_B.k_ie++)
    {
      z->data[static_cast<int32_T>(ismall->data[Planner_B.k_ie]) - 1] = b->
        data[Planner_B.k_ie];
    }

    Planner_B.nx_o = e->size[0];
    for (Planner_B.k_ie = 0; Planner_B.k_ie < Planner_B.nx_o; Planner_B.k_ie++)
    {
      dz->data[static_cast<int32_T>(ismall->data[Planner_B.k_ie]) - 1] = e->
        data[Planner_B.k_ie];
    }
  }

  Planner_emxFree_creal_T(&e);
  Planner_emxFree_real_T(&ismall);
  if (izero->size[0] != 0) {
    Planner_B.k_ie = b->size[0];
    b->size[0] = izero->size[0];
    Plann_emxEnsureCapacity_creal_T(b, Planner_B.k_ie);
    Planner_B.nx_o = izero->size[0];
    for (Planner_B.k_ie = 0; Planner_B.k_ie < Planner_B.nx_o; Planner_B.k_ie++)
    {
      b->data[Planner_B.k_ie].re = c->data[static_cast<int32_T>(izero->
        data[Planner_B.k_ie]) - 1] * 0.0;
      b->data[Planner_B.k_ie].im = c->data[static_cast<int32_T>(izero->
        data[Planner_B.k_ie]) - 1];
    }

    Planner_exp(b);
    Planner_B.nx_o = b->size[0];
    for (Planner_B.k_ie = 0; Planner_B.k_ie < Planner_B.nx_o; Planner_B.k_ie++)
    {
      z->data[static_cast<int32_T>(izero->data[Planner_B.k_ie]) - 1] = b->
        data[Planner_B.k_ie];
    }

    Planner_B.k_ie = ii->size[0];
    ii->size[0] = izero->size[0];
    Plann_emxEnsureCapacity_int32_T(ii, Planner_B.k_ie);
    Planner_B.nx_o = izero->size[0];
    for (Planner_B.k_ie = 0; Planner_B.k_ie < Planner_B.nx_o; Planner_B.k_ie++)
    {
      ii->data[Planner_B.k_ie] = static_cast<int32_T>(izero->data[Planner_B.k_ie]);
    }

    Planner_B.nx_o = ii->size[0];
    for (Planner_B.k_ie = 0; Planner_B.k_ie < Planner_B.nx_o; Planner_B.k_ie++)
    {
      dz->data[ii->data[Planner_B.k_ie] - 1].re = 0.0;
      dz->data[ii->data[Planner_B.k_ie] - 1].im = 0.0;
    }
  }

  Planner_emxFree_int32_T(&ii);
  Planner_emxFree_creal_T(&b);
  Planner_emxFree_uint32_T(&izero);
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_clothoidG1fit2(const emxArray_creal_T_Planner_T *
  z0, const emxArray_real_T_Planner_T *theta0, const emxArray_creal_T_Planner_T *
  z1, const emxArray_real_T_Planner_T *theta1, emxArray_real_T_Planner_T *k0,
  emxArray_real_T_Planner_T *k1, emxArray_real_T_Planner_T *l,
  emxArray_real_T_Planner_T *dk0_dtheta0, emxArray_real_T_Planner_T *dk0_dtheta1,
  emxArray_real_T_Planner_T *dk1_dtheta0, emxArray_real_T_Planner_T *dk1_dtheta1)
{
  emxArray_creal_T_Planner_T *z;
  emxArray_real_T_Planner_T *phi;
  emxArray_real_T_Planner_T *phi0;
  emxArray_real_T_Planner_T *a;
  emxArray_real_T_Planner_T *da_dphi1;
  emxArray_creal_T_Planner_T *df_da;
  emxArray_creal_T_Planner_T *x;
  Planner_emxInit_creal_T(&z, 1);
  Planner_B.k_o = z->size[0];
  z->size[0] = z1->size[0];
  Plann_emxEnsureCapacity_creal_T(z, Planner_B.k_o);
  Planner_B.loop_ub_k = z1->size[0];
  for (Planner_B.k_o = 0; Planner_B.k_o < Planner_B.loop_ub_k; Planner_B.k_o++)
  {
    z->data[Planner_B.k_o].re = z1->data[Planner_B.k_o].re - z0->
      data[Planner_B.k_o].re;
    z->data[Planner_B.k_o].im = z1->data[Planner_B.k_o].im - z0->
      data[Planner_B.k_o].im;
  }

  Planner_emxInit_real_T(&phi, 1);
  Planner_B.k_o = phi->size[0];
  phi->size[0] = z->size[0];
  Planne_emxEnsureCapacity_real_T(phi, Planner_B.k_o);
  Planner_B.k_o = 0;
  while (Planner_B.k_o <= z->size[0] - 1) {
    phi->data[Planner_B.k_o] = rt_atan2d_snf(z->data[Planner_B.k_o].im, z->
      data[Planner_B.k_o].re);
    Planner_B.k_o++;
  }

  Planner_emxInit_creal_T(&x, 1);
  Planner_B.k_o = x->size[0];
  x->size[0] = theta0->size[0];
  Plann_emxEnsureCapacity_creal_T(x, Planner_B.k_o);
  Planner_B.loop_ub_k = theta0->size[0];
  for (Planner_B.k_o = 0; Planner_B.k_o < Planner_B.loop_ub_k; Planner_B.k_o++)
  {
    x->data[Planner_B.k_o].re = (theta0->data[Planner_B.k_o] - phi->
      data[Planner_B.k_o]) * 0.0;
    x->data[Planner_B.k_o].im = theta0->data[Planner_B.k_o] - phi->
      data[Planner_B.k_o];
  }

  Planner_emxInit_real_T(&phi0, 1);
  Planner_exp(x);
  Planner_B.k_o = phi0->size[0];
  phi0->size[0] = x->size[0];
  Planne_emxEnsureCapacity_real_T(phi0, Planner_B.k_o);
  Planner_B.k_o = 0;
  while (Planner_B.k_o <= x->size[0] - 1) {
    phi0->data[Planner_B.k_o] = rt_atan2d_snf(x->data[Planner_B.k_o].im, x->
      data[Planner_B.k_o].re);
    Planner_B.k_o++;
  }

  Planner_B.k_o = x->size[0];
  x->size[0] = theta1->size[0];
  Plann_emxEnsureCapacity_creal_T(x, Planner_B.k_o);
  Planner_B.loop_ub_k = theta1->size[0];
  for (Planner_B.k_o = 0; Planner_B.k_o < Planner_B.loop_ub_k; Planner_B.k_o++)
  {
    x->data[Planner_B.k_o].re = (theta1->data[Planner_B.k_o] - phi->
      data[Planner_B.k_o]) * 0.0;
    x->data[Planner_B.k_o].im = theta1->data[Planner_B.k_o] - phi->
      data[Planner_B.k_o];
  }

  Planner_exp(x);
  Planner_B.k_o = phi->size[0];
  phi->size[0] = x->size[0];
  Planne_emxEnsureCapacity_real_T(phi, Planner_B.k_o);
  Planner_B.k_o = 0;
  while (Planner_B.k_o <= x->size[0] - 1) {
    phi->data[Planner_B.k_o] = rt_atan2d_snf(x->data[Planner_B.k_o].im, x->
      data[Planner_B.k_o].re);
    Planner_B.k_o++;
  }

  Planner_B.k_o = k1->size[0];
  k1->size[0] = phi->size[0];
  Planne_emxEnsureCapacity_real_T(k1, Planner_B.k_o);
  Planner_B.loop_ub_k = phi->size[0];
  for (Planner_B.k_o = 0; Planner_B.k_o < Planner_B.loop_ub_k; Planner_B.k_o++)
  {
    k1->data[Planner_B.k_o] = phi->data[Planner_B.k_o] - phi0->
      data[Planner_B.k_o];
  }

  Planner_emxInit_real_T(&a, 1);
  Planner_emxInit_real_T(&da_dphi1, 1);
  Planner_emxInit_creal_T(&df_da, 1);
  Planner_fetchAgrad(phi0, phi, a, dk1_dtheta0, da_dphi1);
  Planner_fresnelg1(a, k1, phi0, x, df_da);
  Planner_B.k_o = l->size[0];
  l->size[0] = z->size[0];
  Planne_emxEnsureCapacity_real_T(l, Planner_B.k_o);
  Planner_B.k_o = 0;
  while (Planner_B.k_o <= z->size[0] - 1) {
    l->data[Planner_B.k_o] = Planner_rt_hypotd_snf(z->data[Planner_B.k_o].re,
      z->data[Planner_B.k_o].im);
    Planner_B.k_o++;
  }

  Planner_B.k_o = l->size[0];
  Planne_emxEnsureCapacity_real_T(l, Planner_B.k_o);
  Planner_B.loop_ub_k = l->size[0];
  for (Planner_B.k_o = 0; Planner_B.k_o < Planner_B.loop_ub_k; Planner_B.k_o++)
  {
    l->data[Planner_B.k_o] /= x->data[Planner_B.k_o].re;
  }

  Planner_B.k_o = dk1_dtheta1->size[0];
  dk1_dtheta1->size[0] = z->size[0];
  Planne_emxEnsureCapacity_real_T(dk1_dtheta1, Planner_B.k_o);
  Planner_B.k_o = 0;
  while (Planner_B.k_o <= z->size[0] - 1) {
    dk1_dtheta1->data[Planner_B.k_o] = Planner_rt_hypotd_snf(z->
      data[Planner_B.k_o].re, z->data[Planner_B.k_o].im);
    Planner_B.k_o++;
  }

  Planner_power_ms(x, z);
  Planner_B.k_o = dk1_dtheta1->size[0];
  Planne_emxEnsureCapacity_real_T(dk1_dtheta1, Planner_B.k_o);
  Planner_B.loop_ub_k = dk1_dtheta1->size[0];
  Planner_emxFree_creal_T(&x);
  for (Planner_B.k_o = 0; Planner_B.k_o < Planner_B.loop_ub_k; Planner_B.k_o++)
  {
    Planner_B.ar_n = df_da->data[Planner_B.k_o].re;
    Planner_B.ai_i = df_da->data[Planner_B.k_o].im;
    Planner_B.br = z->data[Planner_B.k_o].re;
    Planner_B.bi = z->data[Planner_B.k_o].im;
    if (Planner_B.bi == 0.0) {
      if (Planner_B.ai_i == 0.0) {
        Planner_B.ar_n /= Planner_B.br;
      } else if (Planner_B.ar_n == 0.0) {
        Planner_B.ar_n = 0.0;
      } else {
        Planner_B.ar_n /= Planner_B.br;
      }
    } else if (Planner_B.br == 0.0) {
      if (Planner_B.ar_n == 0.0) {
        Planner_B.ar_n = Planner_B.ai_i / Planner_B.bi;
      } else if (Planner_B.ai_i == 0.0) {
        Planner_B.ar_n = 0.0;
      } else {
        Planner_B.ar_n = Planner_B.ai_i / Planner_B.bi;
      }
    } else {
      Planner_B.brm_o = fabs(Planner_B.br);
      Planner_B.bim = fabs(Planner_B.bi);
      if (Planner_B.brm_o > Planner_B.bim) {
        Planner_B.brm_o = Planner_B.bi / Planner_B.br;
        Planner_B.ar_n = (Planner_B.brm_o * Planner_B.ai_i + Planner_B.ar_n) /
          (Planner_B.brm_o * Planner_B.bi + Planner_B.br);
      } else if (Planner_B.bim == Planner_B.brm_o) {
        Planner_B.ar_n = ((Planner_B.br > 0.0 ? 0.5 : -0.5) * Planner_B.ar_n +
                          (Planner_B.bi > 0.0 ? 0.5 : -0.5) * Planner_B.ai_i) /
          Planner_B.brm_o;
      } else {
        Planner_B.brm_o = Planner_B.br / Planner_B.bi;
        Planner_B.ar_n = (Planner_B.brm_o * Planner_B.ar_n + Planner_B.ai_i) /
          (Planner_B.brm_o * Planner_B.br + Planner_B.bi);
      }
    }

    dk1_dtheta1->data[Planner_B.k_o] = -dk1_dtheta1->data[Planner_B.k_o] *
      Planner_B.ar_n;
  }

  Planner_emxFree_creal_T(&df_da);
  Planner_emxFree_creal_T(&z);
  Planner_power(l, phi0);
  Planner_B.k_o = k0->size[0];
  k0->size[0] = k1->size[0];
  Planne_emxEnsureCapacity_real_T(k0, Planner_B.k_o);
  Planner_B.loop_ub_k = k1->size[0];
  for (Planner_B.k_o = 0; Planner_B.k_o < Planner_B.loop_ub_k; Planner_B.k_o++)
  {
    k0->data[Planner_B.k_o] = k1->data[Planner_B.k_o] - a->data[Planner_B.k_o];
  }

  Planner_B.k_o = phi->size[0];
  phi->size[0] = dk1_dtheta1->size[0];
  Planne_emxEnsureCapacity_real_T(phi, Planner_B.k_o);
  Planner_B.loop_ub_k = dk1_dtheta1->size[0];
  for (Planner_B.k_o = 0; Planner_B.k_o < Planner_B.loop_ub_k; Planner_B.k_o++)
  {
    phi->data[Planner_B.k_o] = -dk1_dtheta1->data[Planner_B.k_o] *
      dk1_dtheta0->data[Planner_B.k_o] / phi0->data[Planner_B.k_o];
  }

  Planner_B.k_o = dk0_dtheta0->size[0];
  dk0_dtheta0->size[0] = k0->size[0];
  Planne_emxEnsureCapacity_real_T(dk0_dtheta0, Planner_B.k_o);
  Planner_B.loop_ub_k = k0->size[0];
  for (Planner_B.k_o = 0; Planner_B.k_o < Planner_B.loop_ub_k; Planner_B.k_o++)
  {
    dk0_dtheta0->data[Planner_B.k_o] = (-1.0 - dk1_dtheta0->data[Planner_B.k_o])
      / l->data[Planner_B.k_o] + k0->data[Planner_B.k_o] * phi->
      data[Planner_B.k_o];
  }

  Planner_B.k_o = dk1_dtheta1->size[0];
  Planne_emxEnsureCapacity_real_T(dk1_dtheta1, Planner_B.k_o);
  Planner_B.loop_ub_k = dk1_dtheta1->size[0];
  for (Planner_B.k_o = 0; Planner_B.k_o < Planner_B.loop_ub_k; Planner_B.k_o++)
  {
    dk1_dtheta1->data[Planner_B.k_o] = -dk1_dtheta1->data[Planner_B.k_o] *
      da_dphi1->data[Planner_B.k_o] / phi0->data[Planner_B.k_o];
  }

  Planner_emxFree_real_T(&phi0);
  Planner_B.k_o = dk0_dtheta1->size[0];
  dk0_dtheta1->size[0] = k0->size[0];
  Planne_emxEnsureCapacity_real_T(dk0_dtheta1, Planner_B.k_o);
  Planner_B.loop_ub_k = k0->size[0];
  for (Planner_B.k_o = 0; Planner_B.k_o < Planner_B.loop_ub_k; Planner_B.k_o++)
  {
    dk0_dtheta1->data[Planner_B.k_o] = (1.0 - da_dphi1->data[Planner_B.k_o]) /
      l->data[Planner_B.k_o] + k0->data[Planner_B.k_o] * dk1_dtheta1->
      data[Planner_B.k_o];
  }

  Planner_B.k_o = k1->size[0];
  Planne_emxEnsureCapacity_real_T(k1, Planner_B.k_o);
  Planner_B.loop_ub_k = k1->size[0];
  for (Planner_B.k_o = 0; Planner_B.k_o < Planner_B.loop_ub_k; Planner_B.k_o++)
  {
    k1->data[Planner_B.k_o] += a->data[Planner_B.k_o];
  }

  Planner_emxFree_real_T(&a);
  Planner_B.k_o = dk1_dtheta0->size[0];
  dk1_dtheta0->size[0] = k1->size[0];
  Planne_emxEnsureCapacity_real_T(dk1_dtheta0, Planner_B.k_o);
  Planner_B.loop_ub_k = k1->size[0];
  for (Planner_B.k_o = 0; Planner_B.k_o < Planner_B.loop_ub_k; Planner_B.k_o++)
  {
    dk1_dtheta0->data[Planner_B.k_o] = (dk1_dtheta0->data[Planner_B.k_o] + -1.0)
      / l->data[Planner_B.k_o] + k1->data[Planner_B.k_o] * phi->
      data[Planner_B.k_o];
  }

  Planner_emxFree_real_T(&phi);
  Planner_B.k_o = dk1_dtheta1->size[0];
  dk1_dtheta1->size[0] = k1->size[0];
  Planne_emxEnsureCapacity_real_T(dk1_dtheta1, Planner_B.k_o);
  Planner_B.loop_ub_k = k1->size[0];
  for (Planner_B.k_o = 0; Planner_B.k_o < Planner_B.loop_ub_k; Planner_B.k_o++)
  {
    dk1_dtheta1->data[Planner_B.k_o] = (da_dphi1->data[Planner_B.k_o] + 1.0) /
      l->data[Planner_B.k_o] + k1->data[Planner_B.k_o] * dk1_dtheta1->
      data[Planner_B.k_o];
  }

  Planner_emxFree_real_T(&da_dphi1);
  Planner_B.k_o = 0;
  while (Planner_B.k_o <= l->size[0] - 1) {
    if (l->data[Planner_B.k_o] == 0.0) {
      dk0_dtheta0->data[Planner_B.k_o] = 0.0;
    }

    Planner_B.k_o++;
  }

  Planner_B.k_o = 0;
  while (Planner_B.k_o <= l->size[0] - 1) {
    if (l->data[Planner_B.k_o] == 0.0) {
      dk0_dtheta1->data[Planner_B.k_o] = 0.0;
    }

    Planner_B.k_o++;
  }

  Planner_B.k_o = 0;
  while (Planner_B.k_o <= l->size[0] - 1) {
    if (l->data[Planner_B.k_o] == 0.0) {
      dk1_dtheta0->data[Planner_B.k_o] = 0.0;
    }

    Planner_B.k_o++;
  }

  Planner_B.k_o = 0;
  while (Planner_B.k_o <= l->size[0] - 1) {
    if (l->data[Planner_B.k_o] == 0.0) {
      dk1_dtheta1->data[Planner_B.k_o] = 0.0;
    }

    Planner_B.k_o++;
  }

  Planner_B.k_o = k0->size[0];
  Planne_emxEnsureCapacity_real_T(k0, Planner_B.k_o);
  Planner_B.loop_ub_k = k0->size[0];
  for (Planner_B.k_o = 0; Planner_B.k_o < Planner_B.loop_ub_k; Planner_B.k_o++)
  {
    k0->data[Planner_B.k_o] /= l->data[Planner_B.k_o];
  }

  Planner_B.k_o = k1->size[0];
  Planne_emxEnsureCapacity_real_T(k1, Planner_B.k_o);
  Planner_B.loop_ub_k = k1->size[0];
  for (Planner_B.k_o = 0; Planner_B.k_o < Planner_B.loop_ub_k; Planner_B.k_o++)
  {
    k1->data[Planner_B.k_o] /= l->data[Planner_B.k_o];
  }

  Planner_B.k_o = 0;
  while (Planner_B.k_o <= l->size[0] - 1) {
    if (l->data[Planner_B.k_o] == 0.0) {
      k0->data[Planner_B.k_o] = 0.0;
    }

    Planner_B.k_o++;
  }

  Planner_B.k_o = 0;
  while (Planner_B.k_o <= l->size[0] - 1) {
    if (l->data[Planner_B.k_o] == 0.0) {
      k1->data[Planner_B.k_o] = 0.0;
    }

    Planner_B.k_o++;
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_mulJt(const emxArray_real_T_Planner_T *Jtri,
  const emxArray_real_T_Planner_T *x, emxArray_real_T_Planner_T *y)
{
  emxArray_real_T_Planner_T *b_y;
  emxArray_real_T_Planner_T *c_y;
  emxArray_real_T_Planner_T *d_y;
  emxArray_int32_T_Planner_T *b_y_0;
  emxArray_int32_T_Planner_T *x_0;
  emxArray_int32_T_Planner_T *x_1;
  int32_T i;
  real_T tmp;
  int32_T tmp_0;
  int32_T loop_ub;
  Planner_emxInit_real_T(&b_y, 2);
  if (x->size[0] < 2) {
    b_y->size[0] = 1;
    b_y->size[1] = 0;
  } else {
    i = x->size[0];
    tmp_0 = b_y->size[0] * b_y->size[1];
    b_y->size[0] = 1;
    loop_ub = static_cast<int32_T>(static_cast<real_T>(i) - 2.0);
    b_y->size[1] = loop_ub + 1;
    Planne_emxEnsureCapacity_real_T(b_y, tmp_0);
    for (i = 0; i <= loop_ub; i++) {
      b_y->data[i] = static_cast<real_T>(i) + 2.0;
    }
  }

  Planner_emxInit_real_T(&c_y, 2);
  if (x->size[0] - 1 < 1) {
    c_y->size[0] = 1;
    c_y->size[1] = 0;
  } else {
    tmp = static_cast<real_T>(x->size[0]) - 1.0;
    i = c_y->size[0] * c_y->size[1];
    c_y->size[0] = 1;
    loop_ub = static_cast<int32_T>(tmp - 1.0);
    c_y->size[1] = loop_ub + 1;
    Planne_emxEnsureCapacity_real_T(c_y, i);
    for (i = 0; i <= loop_ub; i++) {
      c_y->data[i] = static_cast<real_T>(i) + 1.0;
    }
  }

  Planner_emxInit_real_T(&d_y, 2);
  if (x->size[0] - 1 < 1) {
    d_y->size[0] = 1;
    d_y->size[1] = 0;
  } else {
    tmp = static_cast<real_T>(x->size[0]) - 1.0;
    i = d_y->size[0] * d_y->size[1];
    d_y->size[0] = 1;
    loop_ub = static_cast<int32_T>(tmp - 1.0);
    d_y->size[1] = loop_ub + 1;
    Planne_emxEnsureCapacity_real_T(d_y, i);
    for (i = 0; i <= loop_ub; i++) {
      d_y->data[i] = static_cast<real_T>(i) + 1.0;
    }
  }

  Planner_emxInit_int32_T(&b_y_0, 1);
  i = b_y_0->size[0];
  b_y_0->size[0] = b_y->size[1] + 1;
  Plann_emxEnsureCapacity_int32_T(b_y_0, i);
  loop_ub = b_y->size[1];
  for (i = 0; i < loop_ub; i++) {
    b_y_0->data[i] = static_cast<int32_T>(b_y->data[i]) - 1;
  }

  Planner_emxInit_int32_T(&x_0, 1);
  b_y_0->data[b_y->size[1]] = 0;
  i = x_0->size[0];
  x_0->size[0] = c_y->size[1] + 1;
  Plann_emxEnsureCapacity_int32_T(x_0, i);
  x_0->data[0] = x->size[0] - 1;
  loop_ub = c_y->size[1];
  Planner_emxFree_real_T(&b_y);
  for (i = 0; i < loop_ub; i++) {
    x_0->data[i + 1] = static_cast<int32_T>(c_y->data[i]) - 1;
  }

  Planner_emxFree_real_T(&c_y);
  Planner_emxInit_int32_T(&x_1, 1);
  i = x_1->size[0];
  x_1->size[0] = d_y->size[1] + 1;
  Plann_emxEnsureCapacity_int32_T(x_1, i);
  x_1->data[0] = x->size[0] - 1;
  loop_ub = d_y->size[1];
  for (i = 0; i < loop_ub; i++) {
    x_1->data[i + 1] = static_cast<int32_T>(d_y->data[i]) - 1;
  }

  Planner_emxFree_real_T(&d_y);
  loop_ub = Jtri->size[0];
  i = y->size[0];
  y->size[0] = loop_ub;
  Planne_emxEnsureCapacity_real_T(y, i);
  for (i = 0; i < loop_ub; i++) {
    y->data[i] = (Jtri->data[i + Jtri->size[0]] * x->data[i] + Jtri->data[i] *
                  x->data[b_y_0->data[i]]) + Jtri->data[(Jtri->size[0] << 1) +
      x_0->data[i]] * x->data[x_1->data[i]];
  }

  Planner_emxFree_int32_T(&x_1);
  Planner_emxFree_int32_T(&x_0);
  Planner_emxFree_int32_T(&b_y_0);
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_repmat_j(real_T varargin_1,
  emxArray_real_T_Planner_T *b)
{
  int32_T i;
  int32_T outsize_idx_0;
  outsize_idx_0 = static_cast<int32_T>(varargin_1);
  i = b->size[0];
  b->size[0] = outsize_idx_0;
  Planne_emxEnsureCapacity_real_T(b, i);
  for (i = 0; i < outsize_idx_0; i++) {
    b->data[i] = 1.0E-7;
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
boolean_T PlannerModelClass::Planner_any(const emxArray_boolean_T_Planner_T *x)
{
  boolean_T y;
  int32_T ix;
  boolean_T exitg1;
  y = false;
  ix = 1;
  exitg1 = false;
  while ((!exitg1) && (ix <= x->size[0])) {
    if (!x->data[ix - 1]) {
      ix++;
    } else {
      y = true;
      exitg1 = true;
    }
  }

  return y;
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_sympentdisolve(const emxArray_real_T_Planner_T
  *d, const emxArray_real_T_Planner_T *e, const emxArray_real_T_Planner_T *f,
  const emxArray_real_T_Planner_T *b, emxArray_real_T_Planner_T *x)
{
  emxArray_real_T_Planner_T *alpha;
  emxArray_real_T_Planner_T *b_gamma;
  emxArray_real_T_Planner_T *delta;
  emxArray_real_T_Planner_T *z;
  emxArray_real_T_Planner_T *c;
  Planner_B.N_a = b->size[0] - 4;
  Planner_B.szc = x->size[0] * x->size[1];
  x->size[0] = b->size[0];
  x->size[1] = b->size[1];
  Planne_emxEnsureCapacity_real_T(x, Planner_B.szc);
  Planner_B.csz_idx_0_d = b->size[0] * b->size[1] - 1;
  for (Planner_B.szc = 0; Planner_B.szc <= Planner_B.csz_idx_0_d; Planner_B.szc
       ++) {
    x->data[Planner_B.szc] = 0.0;
  }

  Planner_emxInit_real_T(&alpha, 1);
  Planner_B.szc = alpha->size[0];
  alpha->size[0] = b->size[0];
  Planne_emxEnsureCapacity_real_T(alpha, Planner_B.szc);
  Planner_B.csz_idx_0_d = b->size[0];
  for (Planner_B.szc = 0; Planner_B.szc < Planner_B.csz_idx_0_d; Planner_B.szc++)
  {
    alpha->data[Planner_B.szc] = 0.0;
  }

  Planner_emxInit_real_T(&b_gamma, 1);
  Planner_B.szc = b_gamma->size[0];
  b_gamma->size[0] = b->size[0] - 1;
  Planne_emxEnsureCapacity_real_T(b_gamma, Planner_B.szc);
  Planner_B.csz_idx_0_d = b->size[0];
  for (Planner_B.szc = 0; Planner_B.szc <= Planner_B.csz_idx_0_d - 2;
       Planner_B.szc++) {
    b_gamma->data[Planner_B.szc] = 0.0;
  }

  Planner_emxInit_real_T(&delta, 1);
  Planner_B.szc = delta->size[0];
  delta->size[0] = b->size[0] - 2;
  Planne_emxEnsureCapacity_real_T(delta, Planner_B.szc);
  Planner_B.csz_idx_0_d = b->size[0];
  for (Planner_B.szc = 0; Planner_B.szc <= Planner_B.csz_idx_0_d - 3;
       Planner_B.szc++) {
    delta->data[Planner_B.szc] = 0.0;
  }

  alpha->data[0] = d->data[0];
  b_gamma->data[0] = e->data[0] / alpha->data[0];
  delta->data[0] = f->data[0] / alpha->data[0];
  alpha->data[1] = d->data[1] - e->data[0] * b_gamma->data[0];
  b_gamma->data[1] = (e->data[1] - f->data[0] * b_gamma->data[0]) / alpha->data
    [1];
  delta->data[1] = f->data[1] / alpha->data[1];
  Planner_B.szc = 2;
  while (Planner_B.szc - 2 <= b->size[0] - 5) {
    alpha->data[Planner_B.szc] = (d->data[Planner_B.szc] - f->data[Planner_B.szc
      - 2] * delta->data[Planner_B.szc - 2]) - b_gamma->data[Planner_B.szc - 1] *
      b_gamma->data[Planner_B.szc - 1] * alpha->data[Planner_B.szc - 1];
    b_gamma->data[Planner_B.szc] = (e->data[Planner_B.szc] - f->
      data[Planner_B.szc - 1] * b_gamma->data[Planner_B.szc - 1]) / alpha->
      data[Planner_B.szc];
    delta->data[Planner_B.szc] = f->data[Planner_B.szc] / alpha->
      data[Planner_B.szc];
    Planner_B.szc++;
  }

  Planner_emxInit_real_T(&z, 2);
  alpha->data[b->size[0] - 2] = (d->data[b->size[0] - 2] - f->data[b->size[0] -
    4] * delta->data[b->size[0] - 4]) - b_gamma->data[b->size[0] - 3] *
    b_gamma->data[b->size[0] - 3] * alpha->data[b->size[0] - 3];
  b_gamma->data[b->size[0] - 2] = (e->data[b->size[0] - 2] - f->data[b->size[0]
    - 3] * b_gamma->data[b->size[0] - 3]) / alpha->data[b->size[0] - 2];
  alpha->data[b->size[0] - 1] = (d->data[b->size[0] - 1] - f->data[b->size[0] -
    3] * delta->data[b->size[0] - 3]) - b_gamma->data[b->size[0] - 2] *
    b_gamma->data[b->size[0] - 2] * alpha->data[b->size[0] - 2];
  Planner_B.szc = z->size[0] * z->size[1];
  z->size[0] = b->size[0];
  z->size[1] = b->size[1];
  Planne_emxEnsureCapacity_real_T(z, Planner_B.szc);
  Planner_B.csz_idx_0_d = b->size[0] * b->size[1] - 1;
  for (Planner_B.szc = 0; Planner_B.szc <= Planner_B.csz_idx_0_d; Planner_B.szc
       ++) {
    z->data[Planner_B.szc] = 0.0;
  }

  Planner_B.csz_idx_0_d = b->size[1];
  for (Planner_B.szc = 0; Planner_B.szc < Planner_B.csz_idx_0_d; Planner_B.szc++)
  {
    z->data[z->size[0] * Planner_B.szc] = b->data[b->size[0] * Planner_B.szc];
  }

  Planner_B.b_gamma = b_gamma->data[0];
  Planner_B.csz_idx_0_d = b->size[1];
  for (Planner_B.szc = 0; Planner_B.szc < Planner_B.csz_idx_0_d; Planner_B.szc++)
  {
    Planner_B.b_data[Planner_B.szc] = b->data[b->size[0] * Planner_B.szc + 1] -
      z->data[z->size[0] * Planner_B.szc] * Planner_B.b_gamma;
  }

  for (Planner_B.szc = 0; Planner_B.szc < Planner_B.csz_idx_0_d; Planner_B.szc++)
  {
    z->data[z->size[0] * Planner_B.szc + 1] = Planner_B.b_data[Planner_B.szc];
  }

  Planner_B.csz_idx_1 = 0;
  while (Planner_B.csz_idx_1 <= Planner_B.N_a + 1) {
    Planner_B.b_gamma = b_gamma->data[Planner_B.csz_idx_1 + 1];
    Planner_B.delta = delta->data[Planner_B.csz_idx_1];
    Planner_B.csz_idx_0_d = b->size[1];
    for (Planner_B.szc = 0; Planner_B.szc < Planner_B.csz_idx_0_d; Planner_B.szc
         ++) {
      Planner_B.b_data[Planner_B.szc] = (b->data[(b->size[0] * Planner_B.szc +
        Planner_B.csz_idx_1) + 2] - z->data[(z->size[0] * Planner_B.szc +
        Planner_B.csz_idx_1) + 1] * Planner_B.b_gamma) - z->data[z->size[0] *
        Planner_B.szc + Planner_B.csz_idx_1] * Planner_B.delta;
    }

    for (Planner_B.szc = 0; Planner_B.szc < Planner_B.csz_idx_0_d; Planner_B.szc
         ++) {
      z->data[(Planner_B.csz_idx_1 + z->size[0] * Planner_B.szc) + 2] =
        Planner_B.b_data[Planner_B.szc];
    }

    Planner_B.csz_idx_1++;
  }

  Planner_emxInit_real_T(&c, 2);
  if (alpha->size[0] == 1) {
    Planner_B.csz_idx_0_d = z->size[0];
  } else if (z->size[0] == 1) {
    Planner_B.csz_idx_0_d = alpha->size[0];
  } else if (z->size[0] == alpha->size[0]) {
    Planner_B.csz_idx_0_d = z->size[0];
  } else {
    Planner_B.szc = alpha->size[0];
    Planner_B.csz_idx_0_d = z->size[0];
    if (Planner_B.szc < Planner_B.csz_idx_0_d) {
      Planner_B.csz_idx_0_d = Planner_B.szc;
    }
  }

  Planner_B.csz_idx_1 = z->size[1];
  Planner_B.szc = c->size[0] * c->size[1];
  c->size[0] = Planner_B.csz_idx_0_d;
  c->size[1] = Planner_B.csz_idx_1;
  Planne_emxEnsureCapacity_real_T(c, Planner_B.szc);
  if (c->size[1] != 0) {
    Planner_B.szc = c->size[1];
    Planner_B.csz_idx_0_d = (z->size[1] != 1);
    Planner_B.csz_idx_1 = 0;
    while (Planner_B.csz_idx_1 <= Planner_B.szc - 1) {
      Planner_B.ia = Planner_B.csz_idx_0_d * Planner_B.csz_idx_1;
      Planner_B.b_szc = c->size[0];
      Planner_B.b_acoef = (z->size[0] != 1);
      Planner_B.bcoef = (alpha->size[0] != 1);
      Planner_B.f_k = 0;
      while (Planner_B.f_k <= Planner_B.b_szc - 1) {
        c->data[Planner_B.f_k + c->size[0] * Planner_B.csz_idx_1] = z->
          data[Planner_B.b_acoef * Planner_B.f_k + z->size[0] * Planner_B.ia] /
          alpha->data[Planner_B.bcoef * Planner_B.f_k];
        Planner_B.f_k++;
      }

      Planner_B.csz_idx_1++;
    }
  }

  Planner_emxFree_real_T(&z);
  Planner_emxFree_real_T(&alpha);
  Planner_B.csz_idx_1 = b->size[0];
  Planner_B.ia = b->size[0];
  Planner_B.csz_idx_0_d = c->size[1];
  for (Planner_B.szc = 0; Planner_B.szc < Planner_B.csz_idx_0_d; Planner_B.szc++)
  {
    x->data[(Planner_B.ia + x->size[0] * Planner_B.szc) - 1] = c->data[(c->size
      [0] * Planner_B.szc + Planner_B.csz_idx_1) - 1];
  }

  Planner_B.csz_idx_1 = b->size[0];
  Planner_B.b_gamma = b_gamma->data[b->size[0] - 2];
  Planner_B.ia = b->size[0];
  Planner_B.b_szc = b->size[0];
  Planner_B.csz_idx_0_d = c->size[1];
  for (Planner_B.szc = 0; Planner_B.szc < Planner_B.csz_idx_0_d; Planner_B.szc++)
  {
    Planner_B.b_data[Planner_B.szc] = c->data[(c->size[0] * Planner_B.szc +
      Planner_B.csz_idx_1) - 2] - x->data[(x->size[0] * Planner_B.szc +
      Planner_B.ia) - 1] * Planner_B.b_gamma;
  }

  for (Planner_B.szc = 0; Planner_B.szc < Planner_B.csz_idx_0_d; Planner_B.szc++)
  {
    x->data[(Planner_B.b_szc + x->size[0] * Planner_B.szc) - 2] =
      Planner_B.b_data[Planner_B.szc];
  }

  Planner_B.csz_idx_1 = static_cast<int32_T>(((-1.0 - (static_cast<real_T>
    (b->size[0]) - 2.0)) + 1.0) / -1.0);
  Planner_B.ia = 0;
  while (Planner_B.ia <= Planner_B.csz_idx_1 - 1) {
    Planner_B.b_szc = (Planner_B.N_a - Planner_B.ia) + 1;
    Planner_B.b_gamma = b_gamma->data[Planner_B.b_szc];
    Planner_B.delta = delta->data[Planner_B.b_szc];
    Planner_B.csz_idx_0_d = c->size[1];
    for (Planner_B.szc = 0; Planner_B.szc < Planner_B.csz_idx_0_d; Planner_B.szc
         ++) {
      Planner_B.b_data[Planner_B.szc] = (c->data[c->size[0] * Planner_B.szc +
        Planner_B.b_szc] - x->data[(x->size[0] * Planner_B.szc + Planner_B.b_szc)
        + 1] * Planner_B.b_gamma) - x->data[(x->size[0] * Planner_B.szc +
        Planner_B.b_szc) + 2] * Planner_B.delta;
    }

    for (Planner_B.szc = 0; Planner_B.szc < Planner_B.csz_idx_0_d; Planner_B.szc
         ++) {
      x->data[Planner_B.b_szc + x->size[0] * Planner_B.szc] =
        Planner_B.b_data[Planner_B.szc];
    }

    Planner_B.ia++;
  }

  Planner_emxFree_real_T(&c);
  Planner_emxFree_real_T(&delta);
  Planner_emxFree_real_T(&b_gamma);
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_cycsympentdisolve(const
  emxArray_real_T_Planner_T *d, const emxArray_real_T_Planner_T *e, const
  emxArray_real_T_Planner_T *f, const emxArray_real_T_Planner_T *b,
  emxArray_real_T_Planner_T *x)
{
  emxArray_real_T_Planner_T *u;
  emxArray_real_T_Planner_T *zy;
  emxArray_real_T_Planner_T *u_0;
  Planner_emxInit_real_T(&u, 2);
  Planner_B.k_e = u->size[0] * u->size[1];
  u->size[0] = b->size[0];
  u->size[1] = 4;
  Planne_emxEnsureCapacity_real_T(u, Planner_B.k_e);
  Planner_B.loop_ub_c = (b->size[0] << 2) - 1;
  for (Planner_B.k_e = 0; Planner_B.k_e <= Planner_B.loop_ub_c; Planner_B.k_e++)
  {
    u->data[Planner_B.k_e] = 0.0;
  }

  Planner_emxInit_real_T(&u_0, 2);
  u->data[0] = 1.0;
  u->data[u->size[0] + 1] = 1.0;
  u->data[(b->size[0] + (u->size[0] << 1)) - 2] = 1.0;
  u->data[(b->size[0] + u->size[0] * 3) - 1] = 1.0;
  Planner_B.boffset_f = u->size[0];
  if (u->size[0] == 0) {
    Planner_B.ix = 1;
  } else {
    Planner_B.ix = (b->size[0] != 0);
  }

  Planner_B.k_e = u_0->size[0] * u_0->size[1];
  u_0->size[0] = u->size[0];
  u_0->size[1] = Planner_B.ix + 4;
  Planne_emxEnsureCapacity_real_T(u_0, Planner_B.k_e);
  Planner_B.loop_ub_c = u->size[0] * u->size[1];
  for (Planner_B.k_e = 0; Planner_B.k_e < Planner_B.loop_ub_c; Planner_B.k_e++)
  {
    u_0->data[Planner_B.k_e] = u->data[Planner_B.k_e];
  }

  Planner_B.loop_ub_c = Planner_B.boffset_f * Planner_B.ix;
  for (Planner_B.k_e = 0; Planner_B.k_e < Planner_B.loop_ub_c; Planner_B.k_e++)
  {
    u_0->data[Planner_B.k_e + u->size[0] * u->size[1]] = b->data[Planner_B.k_e];
  }

  Planner_emxInit_real_T(&zy, 2);
  Planner_sympentdisolve(d, e, f, u_0, zy);
  Planner_B.k_e = u->size[0] * u->size[1];
  u->size[0] = b->size[0];
  u->size[1] = 4;
  Planne_emxEnsureCapacity_real_T(u, Planner_B.k_e);
  Planner_B.loop_ub_c = (b->size[0] << 2) - 1;
  Planner_emxFree_real_T(&u_0);
  for (Planner_B.k_e = 0; Planner_B.k_e <= Planner_B.loop_ub_c; Planner_B.k_e++)
  {
    u->data[Planner_B.k_e] = 0.0;
  }

  u->data[b->size[0] - 2] = f->data[b->size[0] - 2];
  u->data[b->size[0] - 1] = e->data[b->size[0] - 1];
  u->data[(b->size[0] + u->size[0]) - 1] = f->data[b->size[0] - 1];
  u->data[u->size[0] << 1] = f->data[b->size[0] - 2];
  u->data[u->size[0] * 3] = e->data[b->size[0] - 1];
  u->data[u->size[0] * 3 + 1] = f->data[b->size[0] - 1];
  memset(&Planner_B.b_I[0], 0, sizeof(real_T) << 4U);
  for (Planner_B.k_e = 0; Planner_B.k_e < 4; Planner_B.k_e++) {
    Planner_B.loop_ub_c = Planner_B.k_e << 2;
    Planner_B.b_I[Planner_B.k_e + Planner_B.loop_ub_c] = 1.0;
    Planner_B.boffset_f = Planner_B.k_e * zy->size[0];
    Planner_B.y[Planner_B.loop_ub_c] = 0.0;
    Planner_B.y[Planner_B.loop_ub_c + 1] = 0.0;
    Planner_B.y[Planner_B.loop_ub_c + 2] = 0.0;
    Planner_B.y[Planner_B.loop_ub_c + 3] = 0.0;
    Planner_B.ix = 0;
    while (Planner_B.ix <= u->size[0] - 1) {
      Planner_B.h_e = Planner_B.boffset_f + Planner_B.ix;
      Planner_B.bkj_j = zy->data[Planner_B.h_e / zy->size[0] * zy->size[0] +
        Planner_B.h_e % zy->size[0]];
      Planner_B.y[Planner_B.loop_ub_c] += u->data[Planner_B.ix] *
        Planner_B.bkj_j;
      Planner_B.y[Planner_B.loop_ub_c + 1] += u->data[u->size[0] + Planner_B.ix]
        * Planner_B.bkj_j;
      Planner_B.y[Planner_B.loop_ub_c + 2] += u->data[(u->size[0] << 1) +
        Planner_B.ix] * Planner_B.bkj_j;
      Planner_B.y[Planner_B.loop_ub_c + 3] += u->data[3 * u->size[0] +
        Planner_B.ix] * Planner_B.bkj_j;
      Planner_B.ix++;
    }

    Planner_B.b_y[Planner_B.k_e] = 0.0;
  }

  Planner_B.k_e = 0;
  while (Planner_B.k_e <= u->size[0] - 1) {
    Planner_B.b_y[0] += zy->data[(zy->size[0] << 2) + Planner_B.k_e] * u->
      data[Planner_B.k_e];
    Planner_B.b_y[1] += zy->data[(zy->size[0] << 2) + Planner_B.k_e] * u->data
      [u->size[0] + Planner_B.k_e];
    Planner_B.b_y[2] += u->data[(u->size[0] << 1) + Planner_B.k_e] * zy->data
      [(zy->size[0] << 2) + Planner_B.k_e];
    Planner_B.b_y[3] += u->data[3 * u->size[0] + Planner_B.k_e] * zy->data
      [(zy->size[0] << 2) + Planner_B.k_e];
    Planner_B.k_e++;
  }

  Planner_emxFree_real_T(&u);
  for (Planner_B.k_e = 0; Planner_B.k_e < 16; Planner_B.k_e++) {
    Planner_B.b_I[Planner_B.k_e] += Planner_B.y[Planner_B.k_e];
  }

  Planner_B.ipiv[0] = 1;
  Planner_B.ipiv[1] = 2;
  Planner_B.ipiv[2] = 3;
  Planner_B.ipiv[3] = 4;
  for (Planner_B.k_e = 0; Planner_B.k_e < 3; Planner_B.k_e++) {
    Planner_B.loop_ub_c = Planner_B.k_e * 5;
    Planner_B.boffset_f = 0;
    Planner_B.ix = Planner_B.loop_ub_c;
    Planner_B.bkj_j = fabs(Planner_B.b_I[Planner_B.loop_ub_c]);
    Planner_B.h_e = 2;
    while (Planner_B.h_e <= 4 - Planner_B.k_e) {
      Planner_B.ix++;
      Planner_B.c_y = fabs(Planner_B.b_I[Planner_B.ix]);
      if (Planner_B.c_y > Planner_B.bkj_j) {
        Planner_B.boffset_f = Planner_B.h_e - 1;
        Planner_B.bkj_j = Planner_B.c_y;
      }

      Planner_B.h_e++;
    }

    if (Planner_B.b_I[Planner_B.loop_ub_c + Planner_B.boffset_f] != 0.0) {
      if (Planner_B.boffset_f != 0) {
        Planner_B.ix = Planner_B.k_e + Planner_B.boffset_f;
        Planner_B.ipiv[Planner_B.k_e] = static_cast<int8_T>(Planner_B.ix + 1);
        Planner_B.bkj_j = Planner_B.b_I[Planner_B.k_e];
        Planner_B.b_I[Planner_B.k_e] = Planner_B.b_I[Planner_B.ix];
        Planner_B.b_I[Planner_B.ix] = Planner_B.bkj_j;
        Planner_B.boffset_f = Planner_B.k_e + 4;
        Planner_B.ix += 4;
        Planner_B.bkj_j = Planner_B.b_I[Planner_B.boffset_f];
        Planner_B.b_I[Planner_B.boffset_f] = Planner_B.b_I[Planner_B.ix];
        Planner_B.b_I[Planner_B.ix] = Planner_B.bkj_j;
        Planner_B.boffset_f += 4;
        Planner_B.ix += 4;
        Planner_B.bkj_j = Planner_B.b_I[Planner_B.boffset_f];
        Planner_B.b_I[Planner_B.boffset_f] = Planner_B.b_I[Planner_B.ix];
        Planner_B.b_I[Planner_B.ix] = Planner_B.bkj_j;
        Planner_B.boffset_f += 4;
        Planner_B.ix += 4;
        Planner_B.bkj_j = Planner_B.b_I[Planner_B.boffset_f];
        Planner_B.b_I[Planner_B.boffset_f] = Planner_B.b_I[Planner_B.ix];
        Planner_B.b_I[Planner_B.ix] = Planner_B.bkj_j;
      }

      Planner_B.boffset_f = (Planner_B.loop_ub_c - Planner_B.k_e) + 4;
      Planner_B.ix = Planner_B.loop_ub_c + 1;
      while (Planner_B.ix + 1 <= Planner_B.boffset_f) {
        Planner_B.b_I[Planner_B.ix] /= Planner_B.b_I[Planner_B.loop_ub_c];
        Planner_B.ix++;
      }
    }

    Planner_B.boffset_f = Planner_B.loop_ub_c;
    Planner_B.ix = Planner_B.loop_ub_c + 4;
    Planner_B.h_e = 0;
    while (Planner_B.h_e <= 2 - Planner_B.k_e) {
      Planner_B.bkj_j = Planner_B.b_I[Planner_B.ix];
      if (Planner_B.b_I[Planner_B.ix] != 0.0) {
        Planner_B.c_ix = Planner_B.loop_ub_c + 1;
        Planner_B.g_h = (Planner_B.boffset_f - Planner_B.k_e) + 8;
        Planner_B.ijA = Planner_B.boffset_f + 5;
        while (Planner_B.ijA + 1 <= Planner_B.g_h) {
          Planner_B.b_I[Planner_B.ijA] += Planner_B.b_I[Planner_B.c_ix] *
            -Planner_B.bkj_j;
          Planner_B.c_ix++;
          Planner_B.ijA++;
        }
      }

      Planner_B.ix += 4;
      Planner_B.boffset_f += 4;
      Planner_B.h_e++;
    }

    if (Planner_B.k_e + 1 != Planner_B.ipiv[Planner_B.k_e]) {
      Planner_B.bkj_j = Planner_B.b_y[Planner_B.k_e];
      Planner_B.loop_ub_c = Planner_B.ipiv[Planner_B.k_e] - 1;
      Planner_B.b_y[Planner_B.k_e] = Planner_B.b_y[Planner_B.loop_ub_c];
      Planner_B.b_y[Planner_B.loop_ub_c] = Planner_B.bkj_j;
    }
  }

  if (Planner_B.b_y[0] != 0.0) {
    Planner_B.k_e = 1;
    while (Planner_B.k_e + 1 < 5) {
      Planner_B.b_y[Planner_B.k_e] -= Planner_B.b_y[0] *
        Planner_B.b_I[Planner_B.k_e];
      Planner_B.k_e++;
    }
  }

  if (Planner_B.b_y[1] != 0.0) {
    Planner_B.k_e = 2;
    while (Planner_B.k_e + 1 < 5) {
      Planner_B.b_y[Planner_B.k_e] -= Planner_B.b_I[Planner_B.k_e + 4] *
        Planner_B.b_y[1];
      Planner_B.k_e++;
    }
  }

  if (Planner_B.b_y[2] != 0.0) {
    Planner_B.k_e = 3;
    while (Planner_B.k_e + 1 < 5) {
      Planner_B.b_y[Planner_B.k_e] -= Planner_B.b_I[Planner_B.k_e + 8] *
        Planner_B.b_y[2];
      Planner_B.k_e++;
    }
  }

  if (Planner_B.b_y[3] != 0.0) {
    Planner_B.b_y[3] /= Planner_B.b_I[15];
    Planner_B.k_e = 0;
    while (Planner_B.k_e <= 2) {
      Planner_B.b_y[Planner_B.k_e] -= Planner_B.b_I[Planner_B.k_e + 12] *
        Planner_B.b_y[3];
      Planner_B.k_e++;
    }
  }

  if (Planner_B.b_y[2] != 0.0) {
    Planner_B.b_y[2] /= Planner_B.b_I[10];
    Planner_B.k_e = 0;
    while (Planner_B.k_e <= 1) {
      Planner_B.b_y[Planner_B.k_e] -= Planner_B.b_I[Planner_B.k_e + 8] *
        Planner_B.b_y[2];
      Planner_B.k_e++;
    }
  }

  if (Planner_B.b_y[1] != 0.0) {
    Planner_B.b_y[1] /= Planner_B.b_I[5];
    Planner_B.b_y[0] -= Planner_B.b_y[1] * Planner_B.b_I[4];
  }

  if (Planner_B.b_y[0] != 0.0) {
    Planner_B.b_y[0] /= Planner_B.b_I[0];
  }

  Planner_B.k_e = x->size[0];
  x->size[0] = zy->size[0];
  Planne_emxEnsureCapacity_real_T(x, Planner_B.k_e);
  Planner_B.k_e = 0;
  while (Planner_B.k_e <= zy->size[0] - 1) {
    Planner_B.bkj_j = zy->data[Planner_B.k_e / zy->size[0] * zy->size[0] +
      Planner_B.k_e % zy->size[0]] * Planner_B.b_y[0];
    Planner_B.loop_ub_c = zy->size[0] + Planner_B.k_e;
    Planner_B.bkj_j += zy->data[Planner_B.loop_ub_c / zy->size[0] * zy->size[0]
      + Planner_B.loop_ub_c % zy->size[0]] * Planner_B.b_y[1];
    Planner_B.loop_ub_c = (zy->size[0] << 1) + Planner_B.k_e;
    Planner_B.bkj_j += zy->data[Planner_B.loop_ub_c / zy->size[0] * zy->size[0]
      + Planner_B.loop_ub_c % zy->size[0]] * Planner_B.b_y[2];
    Planner_B.loop_ub_c = 3 * zy->size[0] + Planner_B.k_e;
    Planner_B.bkj_j += zy->data[Planner_B.loop_ub_c / zy->size[0] * zy->size[0]
      + Planner_B.loop_ub_c % zy->size[0]] * Planner_B.b_y[3];
    x->data[Planner_B.k_e] = Planner_B.bkj_j;
    Planner_B.k_e++;
  }

  Planner_B.loop_ub_c = zy->size[0];
  Planner_B.k_e = x->size[0];
  x->size[0] = Planner_B.loop_ub_c;
  Planne_emxEnsureCapacity_real_T(x, Planner_B.k_e);
  for (Planner_B.k_e = 0; Planner_B.k_e < Planner_B.loop_ub_c; Planner_B.k_e++)
  {
    x->data[Planner_B.k_e] = zy->data[(zy->size[0] << 2) + Planner_B.k_e] -
      x->data[Planner_B.k_e];
  }

  Planner_emxFree_real_T(&zy);
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_AccumArrayScalarVal(const real_T subs_data[],
  const int32_T subs_size[2], real_T val, const int32_T sz[2], real_T A_data[],
  int32_T A_size[2])
{
  Planner_B.loop_ub_tmp_c = sz[0] * sz[1];
  Planner_B.loop_ub_g = Planner_B.loop_ub_tmp_c - 1;
  if (0 <= Planner_B.loop_ub_g) {
    memset(&Planner_B.counts_data[0], 0, (Planner_B.loop_ub_g + 1) * sizeof
           (int32_T));
  }

  Planner_B.loop_ub_g = 0;
  while (Planner_B.loop_ub_g <= subs_size[0] - 1) {
    Planner_B.counts_data_tmp = ((static_cast<int32_T>
      (subs_data[Planner_B.loop_ub_g + subs_size[0]]) - 1) * sz[0] +
      static_cast<int32_T>(subs_data[Planner_B.loop_ub_g])) - 1;
    Planner_B.counts_data[Planner_B.counts_data_tmp]++;
    Planner_B.loop_ub_g++;
  }

  A_size[0] = sz[0];
  A_size[1] = sz[1];
  Planner_B.loop_ub_g = 0;
  while (Planner_B.loop_ub_g <= Planner_B.loop_ub_tmp_c - 1) {
    if (Planner_B.counts_data[Planner_B.loop_ub_g] == 0) {
      A_data[Planner_B.loop_ub_g] = 0.0;
    } else {
      A_data[Planner_B.loop_ub_g] = static_cast<real_T>
        (Planner_B.counts_data[Planner_B.loop_ub_g]) * val;
    }

    Planner_B.loop_ub_g++;
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_accumarray(const real_T subs_data[], const
  int32_T subs_size[2], const emxArray_real_T_Planner_T *val, const real_T sz[2],
  real_T A_data[], int32_T A_size[2])
{
  Planner_B.SZ[0] = static_cast<int32_T>(sz[0]);
  Planner_B.SZ[1] = static_cast<int32_T>(sz[1]);
  if (val->size[0] == 1) {
    Planner_AccumArrayScalarVal(subs_data, subs_size, val->data[0], Planner_B.SZ,
      A_data, A_size);
  } else {
    Planner_B.loop_ub_tmp_f = Planner_B.SZ[0] * Planner_B.SZ[1] - 1;
    for (Planner_B.A_data_tmp = 0; Planner_B.A_data_tmp <=
         Planner_B.loop_ub_tmp_f; Planner_B.A_data_tmp++) {
      Planner_B.filled_data[Planner_B.A_data_tmp] = true;
    }

    A_size[0] = Planner_B.SZ[0];
    A_size[1] = Planner_B.SZ[1];
    if (0 <= Planner_B.loop_ub_tmp_f) {
      memset(&A_data[0], 0, (Planner_B.loop_ub_tmp_f + 1) * sizeof(real_T));
    }

    Planner_B.loop_ub_tmp_f = 0;
    while (Planner_B.loop_ub_tmp_f <= subs_size[0] - 1) {
      Planner_B.s_idx_1 = subs_data[Planner_B.loop_ub_tmp_f + subs_size[0]];
      Planner_B.A_data_tmp = static_cast<int32_T>(Planner_B.s_idx_1) - 1;
      Planner_B.i3 = static_cast<int32_T>(subs_data[Planner_B.loop_ub_tmp_f]);
      Planner_B.i2 = (Planner_B.A_data_tmp * Planner_B.SZ[0] + Planner_B.i3) - 1;
      if (Planner_B.filled_data[Planner_B.i2]) {
        Planner_B.filled_data[Planner_B.i2] = false;
        A_data[(static_cast<int32_T>(subs_data[Planner_B.loop_ub_tmp_f]) +
                A_size[0] * (static_cast<int32_T>(Planner_B.s_idx_1) - 1)) - 1] =
          val->data[Planner_B.loop_ub_tmp_f];
      } else {
        Planner_B.s_idx_1 = val->data[Planner_B.loop_ub_tmp_f];
        Planner_B.A_data_tmp = (Planner_B.A_data_tmp * A_size[0] + Planner_B.i3)
          - 1;
        A_data[Planner_B.A_data_tmp] += Planner_B.s_idx_1;
      }

      Planner_B.loop_ub_tmp_f++;
    }
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_lusolve_f(const real_T A_data[], const int32_T
  A_size[2], real_T B_data[], const int32_T *B_size)
{
  int32_T n;
  int32_T LDA;
  real_T b_A_data[16];
  int32_T ipiv_data[4];
  int32_T mmj;
  real_T temp;
  int32_T b_c;
  int32_T ix;
  int32_T k;
  int32_T kAcol;
  int32_T b_ix;
  int32_T yk;
  int32_T e_k;
  real_T y;
  int32_T c_ix;
  int32_T e;
  int32_T ijA;
  int32_T b_A_size_idx_0;
  if (A_size[0] < A_size[1]) {
    n = A_size[0];
  } else {
    n = A_size[1];
  }

  if (*B_size < n) {
    n = *B_size;
  }

  n--;
  LDA = A_size[0];
  b_A_size_idx_0 = A_size[0];
  kAcol = A_size[0] * A_size[1] - 1;
  if (0 <= kAcol) {
    memcpy(&b_A_data[0], &A_data[0], (kAcol + 1) * sizeof(real_T));
  }

  yk = n + 1;
  kAcol = n + 1;
  if (yk < kAcol) {
    kAcol = yk;
  }

  ipiv_data[0] = 1;
  yk = 1;
  for (e_k = 2; e_k <= kAcol; e_k++) {
    yk++;
    ipiv_data[e_k - 1] = yk;
  }

  kAcol = n + 1;
  if (n < kAcol) {
    kAcol = n;
  }

  for (yk = 0; yk < kAcol; yk++) {
    e_k = n - yk;
    mmj = e_k + 1;
    b_c = (LDA + 1) * yk;
    if (mmj < 1) {
      b_ix = -1;
    } else {
      b_ix = 0;
      if (mmj > 1) {
        ix = b_c;
        temp = fabs(b_A_data[b_c]);
        for (k = 2; k <= mmj; k++) {
          ix++;
          y = fabs(b_A_data[ix]);
          if (y > temp) {
            b_ix = k - 1;
            temp = y;
          }
        }
      }
    }

    if (b_A_data[b_c + b_ix] != 0.0) {
      if (b_ix != 0) {
        ix = yk + b_ix;
        ipiv_data[yk] = ix + 1;
        b_ix = yk;
        for (k = 0; k <= n; k++) {
          temp = b_A_data[b_ix];
          b_A_data[b_ix] = b_A_data[ix];
          b_A_data[ix] = temp;
          b_ix += LDA;
          ix += LDA;
        }
      }

      b_ix = b_c + mmj;
      for (ix = b_c + 1; ix < b_ix; ix++) {
        b_A_data[ix] /= b_A_data[b_c];
      }
    }

    b_ix = b_c + LDA;
    ix = b_ix;
    for (k = 0; k < e_k; k++) {
      temp = b_A_data[ix];
      if (b_A_data[ix] != 0.0) {
        c_ix = b_c + 1;
        e = mmj + b_ix;
        for (ijA = b_ix + 1; ijA < e; ijA++) {
          b_A_data[ijA] += b_A_data[c_ix] * -temp;
          c_ix++;
        }
      }

      ix += LDA;
      b_ix += LDA;
    }
  }

  for (LDA = 0; LDA < n; LDA++) {
    if (LDA + 1 != ipiv_data[LDA]) {
      temp = B_data[LDA];
      B_data[LDA] = B_data[ipiv_data[LDA] - 1];
      B_data[ipiv_data[LDA] - 1] = temp;
    }
  }

  for (LDA = 0; LDA <= n; LDA++) {
    kAcol = b_A_size_idx_0 * LDA;
    if (B_data[LDA] != 0.0) {
      for (yk = LDA + 1; yk < n + 1; yk++) {
        B_data[yk] -= b_A_data[yk + kAcol] * B_data[LDA];
      }
    }
  }

  while (n + 1 > 0) {
    LDA = b_A_size_idx_0 * n;
    if (B_data[n] != 0.0) {
      B_data[n] /= b_A_data[n + LDA];
      for (kAcol = 0; kAcol < n; kAcol++) {
        B_data[kAcol] -= b_A_data[kAcol + LDA] * B_data[n];
      }
    }

    n--;
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_solveDampenedHessian(const
  emxArray_real_T_Planner_T *Jtri, real_T lambda, const
  emxArray_real_T_Planner_T *v, emxArray_real_T_Planner_T *dx)
{
  emxArray_real_T_Planner_T *d;
  emxArray_real_T_Planner_T *e;
  emxArray_real_T_Planner_T *f;
  emxArray_real_T_Planner_T *y;
  emxArray_real_T_Planner_T *b_y;
  emxArray_real_T_Planner_T *c_y;
  emxArray_real_T_Planner_T *d_y;
  emxArray_real_T_Planner_T *e_y;
  emxArray_real_T_Planner_T *f_y;
  emxArray_real_T_Planner_T *alpha;
  emxArray_real_T_Planner_T *b_gamma;
  emxArray_real_T_Planner_T *delta;
  emxArray_real_T_Planner_T *Jtri_0;
  emxArray_real_T_Planner_T *Jtri_1;
  emxArray_int32_T_Planner_T *v_0;
  emxArray_real_T_Planner_T *Jtri_2;
  emxArray_int32_T_Planner_T *y_0;
  emxArray_int32_T_Planner_T *y_1;
  emxArray_real_T_Planner_T *Jtri_3;
  Planner_emxInit_real_T(&y, 2);
  if (v->size[0] - 1 < 1) {
    y->size[0] = 1;
    y->size[1] = 0;
  } else {
    Planner_B.bkj = static_cast<real_T>(v->size[0]) - 1.0;
    Planner_B.m_b = y->size[0] * y->size[1];
    y->size[0] = 1;
    Planner_B.boffset = static_cast<int32_T>(Planner_B.bkj - 1.0);
    y->size[1] = Planner_B.boffset + 1;
    Planne_emxEnsureCapacity_real_T(y, Planner_B.m_b);
    for (Planner_B.m_b = 0; Planner_B.m_b <= Planner_B.boffset; Planner_B.m_b++)
    {
      y->data[Planner_B.m_b] = static_cast<real_T>(Planner_B.m_b) + 1.0;
    }
  }

  Planner_emxInit_real_T(&Jtri_0, 1);
  Planner_B.boffset = Jtri->size[0];
  Planner_B.m_b = Jtri_0->size[0];
  Jtri_0->size[0] = Planner_B.boffset;
  Planne_emxEnsureCapacity_real_T(Jtri_0, Planner_B.m_b);
  for (Planner_B.m_b = 0; Planner_B.m_b < Planner_B.boffset; Planner_B.m_b++) {
    Jtri_0->data[Planner_B.m_b] = Jtri->data[Planner_B.m_b];
  }

  Planner_emxInit_real_T(&d, 1);
  Planner_emxInit_real_T(&Jtri_1, 1);
  Planner_power(Jtri_0, d);
  Planner_B.boffset = Jtri->size[0];
  Planner_B.m_b = Jtri_1->size[0];
  Jtri_1->size[0] = Planner_B.boffset;
  Planne_emxEnsureCapacity_real_T(Jtri_1, Planner_B.m_b);
  Planner_emxFree_real_T(&Jtri_0);
  for (Planner_B.m_b = 0; Planner_B.m_b < Planner_B.boffset; Planner_B.m_b++) {
    Jtri_1->data[Planner_B.m_b] = Jtri->data[Planner_B.m_b + Jtri->size[0]];
  }

  Planner_emxInit_real_T(&e, 1);
  Planner_emxInit_int32_T(&v_0, 1);
  Planner_power(Jtri_1, e);
  Planner_B.m_b = v_0->size[0];
  v_0->size[0] = y->size[1] + 1;
  Plann_emxEnsureCapacity_int32_T(v_0, Planner_B.m_b);
  v_0->data[0] = v->size[0] - 1;
  Planner_B.boffset = y->size[1];
  Planner_emxFree_real_T(&Jtri_1);
  for (Planner_B.m_b = 0; Planner_B.m_b < Planner_B.boffset; Planner_B.m_b++) {
    v_0->data[Planner_B.m_b + 1] = static_cast<int32_T>(y->data[Planner_B.m_b])
      - 1;
  }

  Planner_emxInit_real_T(&Jtri_2, 1);
  Planner_B.m_b = Jtri_2->size[0];
  Jtri_2->size[0] = v_0->size[0];
  Planne_emxEnsureCapacity_real_T(Jtri_2, Planner_B.m_b);
  Planner_B.boffset = v_0->size[0];
  for (Planner_B.m_b = 0; Planner_B.m_b < Planner_B.boffset; Planner_B.m_b++) {
    Jtri_2->data[Planner_B.m_b] = Jtri->data[(Jtri->size[0] << 1) + v_0->
      data[Planner_B.m_b]];
  }

  Planner_emxFree_int32_T(&v_0);
  Planner_emxInit_real_T(&f, 1);
  Planner_power(Jtri_2, f);
  Planner_B.m_b = d->size[0];
  Planne_emxEnsureCapacity_real_T(d, Planner_B.m_b);
  Planner_B.boffset = d->size[0];
  Planner_emxFree_real_T(&Jtri_2);
  for (Planner_B.m_b = 0; Planner_B.m_b < Planner_B.boffset; Planner_B.m_b++) {
    d->data[Planner_B.m_b] = ((d->data[Planner_B.m_b] + e->data[Planner_B.m_b])
      + f->data[Planner_B.m_b]) * (lambda + 1.0);
  }

  if (v->size[0] < 2) {
    y->size[0] = 1;
    y->size[1] = 0;
  } else {
    Planner_B.m_b = v->size[0];
    Planner_B.N = y->size[0] * y->size[1];
    y->size[0] = 1;
    y->size[1] = Planner_B.m_b - 1;
    Planne_emxEnsureCapacity_real_T(y, Planner_B.N);
    Planner_B.boffset = Planner_B.m_b - 2;
    for (Planner_B.m_b = 0; Planner_B.m_b <= Planner_B.boffset; Planner_B.m_b++)
    {
      y->data[Planner_B.m_b] = static_cast<real_T>(Planner_B.m_b) + 2.0;
    }
  }

  Planner_emxInit_int32_T(&y_0, 1);
  Planner_B.m_b = y_0->size[0];
  y_0->size[0] = y->size[1] + 1;
  Plann_emxEnsureCapacity_int32_T(y_0, Planner_B.m_b);
  Planner_B.boffset = y->size[1];
  for (Planner_B.m_b = 0; Planner_B.m_b < Planner_B.boffset; Planner_B.m_b++) {
    y_0->data[Planner_B.m_b] = static_cast<int32_T>(y->data[Planner_B.m_b]) - 1;
  }

  y_0->data[y->size[1]] = 0;
  Planner_B.boffset = Jtri->size[0];
  Planner_B.m_b = e->size[0];
  e->size[0] = Planner_B.boffset;
  Planne_emxEnsureCapacity_real_T(e, Planner_B.m_b);
  for (Planner_B.m_b = 0; Planner_B.m_b < Planner_B.boffset; Planner_B.m_b++) {
    e->data[Planner_B.m_b] = Jtri->data[(Jtri->size[0] << 1) + Planner_B.m_b] *
      Jtri->data[Planner_B.m_b + Jtri->size[0]] + Jtri->data[y_0->
      data[Planner_B.m_b] + Jtri->size[0]] * Jtri->data[Planner_B.m_b];
  }

  Planner_emxFree_int32_T(&y_0);
  if (v->size[0] < 2) {
    y->size[0] = 1;
    y->size[1] = 0;
  } else {
    Planner_B.m_b = v->size[0];
    Planner_B.N = y->size[0] * y->size[1];
    y->size[0] = 1;
    y->size[1] = Planner_B.m_b - 1;
    Planne_emxEnsureCapacity_real_T(y, Planner_B.N);
    Planner_B.boffset = Planner_B.m_b - 2;
    for (Planner_B.m_b = 0; Planner_B.m_b <= Planner_B.boffset; Planner_B.m_b++)
    {
      y->data[Planner_B.m_b] = static_cast<real_T>(Planner_B.m_b) + 2.0;
    }
  }

  Planner_emxInit_int32_T(&y_1, 1);
  Planner_B.m_b = y_1->size[0];
  y_1->size[0] = y->size[1] + 1;
  Plann_emxEnsureCapacity_int32_T(y_1, Planner_B.m_b);
  Planner_B.boffset = y->size[1];
  for (Planner_B.m_b = 0; Planner_B.m_b < Planner_B.boffset; Planner_B.m_b++) {
    y_1->data[Planner_B.m_b] = static_cast<int32_T>(y->data[Planner_B.m_b]) - 1;
  }

  y_1->data[y->size[1]] = 0;
  Planner_B.boffset = Jtri->size[0];
  Planner_B.m_b = f->size[0];
  f->size[0] = Planner_B.boffset;
  Planne_emxEnsureCapacity_real_T(f, Planner_B.m_b);
  for (Planner_B.m_b = 0; Planner_B.m_b < Planner_B.boffset; Planner_B.m_b++) {
    f->data[Planner_B.m_b] = Jtri->data[(Jtri->size[0] << 1) + y_1->
      data[Planner_B.m_b]] * Jtri->data[Planner_B.m_b];
  }

  Planner_emxFree_int32_T(&y_1);
  if (v->size[0] < 5) {
    if (v->size[0] < 1) {
      y->size[0] = 1;
      y->size[1] = 0;
    } else {
      Planner_B.m_b = v->size[0];
      Planner_B.N = y->size[0] * y->size[1];
      y->size[0] = 1;
      y->size[1] = Planner_B.m_b;
      Planne_emxEnsureCapacity_real_T(y, Planner_B.N);
      Planner_B.boffset = Planner_B.m_b - 1;
      for (Planner_B.m_b = 0; Planner_B.m_b <= Planner_B.boffset; Planner_B.m_b
           ++) {
        y->data[Planner_B.m_b] = static_cast<real_T>(Planner_B.m_b) + 1.0;
      }
    }

    Planner_emxInit_real_T(&b_y, 2);
    if (v->size[0] < 1) {
      b_y->size[0] = 1;
      b_y->size[1] = 0;
    } else {
      Planner_B.m_b = v->size[0];
      Planner_B.N = b_y->size[0] * b_y->size[1];
      b_y->size[0] = 1;
      b_y->size[1] = Planner_B.m_b;
      Planne_emxEnsureCapacity_real_T(b_y, Planner_B.N);
      Planner_B.boffset = Planner_B.m_b - 1;
      for (Planner_B.m_b = 0; Planner_B.m_b <= Planner_B.boffset; Planner_B.m_b
           ++) {
        b_y->data[Planner_B.m_b] = static_cast<real_T>(Planner_B.m_b) + 1.0;
      }
    }

    Planner_emxInit_real_T(&c_y, 2);
    if (v->size[0] < 2) {
      c_y->size[0] = 1;
      c_y->size[1] = 0;
    } else {
      Planner_B.m_b = v->size[0];
      Planner_B.N = c_y->size[0] * c_y->size[1];
      c_y->size[0] = 1;
      c_y->size[1] = Planner_B.m_b - 1;
      Planne_emxEnsureCapacity_real_T(c_y, Planner_B.N);
      Planner_B.boffset = Planner_B.m_b - 2;
      for (Planner_B.m_b = 0; Planner_B.m_b <= Planner_B.boffset; Planner_B.m_b
           ++) {
        c_y->data[Planner_B.m_b] = static_cast<real_T>(Planner_B.m_b) + 2.0;
      }
    }

    Planner_emxInit_real_T(&d_y, 2);
    if (v->size[0] < 2) {
      d_y->size[0] = 1;
      d_y->size[1] = 0;
    } else {
      Planner_B.m_b = v->size[0];
      Planner_B.N = d_y->size[0] * d_y->size[1];
      d_y->size[0] = 1;
      d_y->size[1] = Planner_B.m_b - 1;
      Planne_emxEnsureCapacity_real_T(d_y, Planner_B.N);
      Planner_B.boffset = Planner_B.m_b - 2;
      for (Planner_B.m_b = 0; Planner_B.m_b <= Planner_B.boffset; Planner_B.m_b
           ++) {
        d_y->data[Planner_B.m_b] = static_cast<real_T>(Planner_B.m_b) + 2.0;
      }
    }

    Planner_emxInit_real_T(&e_y, 2);
    if (v->size[0] < 1) {
      e_y->size[0] = 1;
      e_y->size[1] = 0;
    } else {
      Planner_B.m_b = v->size[0];
      Planner_B.N = e_y->size[0] * e_y->size[1];
      e_y->size[0] = 1;
      e_y->size[1] = Planner_B.m_b;
      Planne_emxEnsureCapacity_real_T(e_y, Planner_B.N);
      Planner_B.boffset = Planner_B.m_b - 1;
      for (Planner_B.m_b = 0; Planner_B.m_b <= Planner_B.boffset; Planner_B.m_b
           ++) {
        e_y->data[Planner_B.m_b] = static_cast<real_T>(Planner_B.m_b) + 1.0;
      }
    }

    Planner_emxInit_real_T(&f_y, 2);
    if (v->size[0] < 1) {
      f_y->size[0] = 1;
      f_y->size[1] = 0;
    } else {
      Planner_B.m_b = v->size[0];
      Planner_B.N = f_y->size[0] * f_y->size[1];
      f_y->size[0] = 1;
      f_y->size[1] = Planner_B.m_b;
      Planne_emxEnsureCapacity_real_T(f_y, Planner_B.N);
      Planner_B.boffset = Planner_B.m_b - 1;
      for (Planner_B.m_b = 0; Planner_B.m_b <= Planner_B.boffset; Planner_B.m_b
           ++) {
        f_y->data[Planner_B.m_b] = static_cast<real_T>(Planner_B.m_b) + 1.0;
      }
    }

    Planner_B.y_size_d[0] = ((y->size[1] + b_y->size[1]) + c_y->size[1]) + 1;
    Planner_B.y_size_d[1] = 2;
    Planner_B.boffset = y->size[1];
    for (Planner_B.m_b = 0; Planner_B.m_b < Planner_B.boffset; Planner_B.m_b++)
    {
      Planner_B.y_data_p[Planner_B.m_b] = y->data[Planner_B.m_b];
    }

    Planner_B.boffset = b_y->size[1];
    for (Planner_B.m_b = 0; Planner_B.m_b < Planner_B.boffset; Planner_B.m_b++)
    {
      Planner_B.y_data_p[Planner_B.m_b + y->size[1]] = b_y->data[Planner_B.m_b];
    }

    Planner_B.boffset = c_y->size[1];
    for (Planner_B.m_b = 0; Planner_B.m_b < Planner_B.boffset; Planner_B.m_b++)
    {
      Planner_B.y_data_p[(Planner_B.m_b + y->size[1]) + b_y->size[1]] =
        c_y->data[Planner_B.m_b];
    }

    Planner_B.y_data_p[(y->size[1] + b_y->size[1]) + c_y->size[1]] = 1.0;
    Planner_B.boffset = d_y->size[1];
    Planner_emxFree_real_T(&c_y);
    Planner_emxFree_real_T(&b_y);
    for (Planner_B.m_b = 0; Planner_B.m_b < Planner_B.boffset; Planner_B.m_b++)
    {
      Planner_B.y_data_p[Planner_B.m_b + Planner_B.y_size_d[0]] = d_y->
        data[Planner_B.m_b];
    }

    Planner_B.y_data_p[d_y->size[1] + Planner_B.y_size_d[0]] = 1.0;
    Planner_B.boffset = e_y->size[1];
    for (Planner_B.m_b = 0; Planner_B.m_b < Planner_B.boffset; Planner_B.m_b++)
    {
      Planner_B.y_data_p[((Planner_B.m_b + d_y->size[1]) + Planner_B.y_size_d[0])
        + 1] = e_y->data[Planner_B.m_b];
    }

    Planner_B.boffset = f_y->size[1];
    for (Planner_B.m_b = 0; Planner_B.m_b < Planner_B.boffset; Planner_B.m_b++)
    {
      Planner_B.y_data_p[(((Planner_B.m_b + d_y->size[1]) + e_y->size[1]) +
                          Planner_B.y_size_d[0]) + 1] = f_y->data[Planner_B.m_b];
    }

    Planner_emxFree_real_T(&f_y);
    Planner_emxFree_real_T(&e_y);
    Planner_emxFree_real_T(&d_y);
    Planner_emxInit_real_T(&Jtri_3, 1);
    Planner_B.boffset = Jtri->size[0];
    Planner_B.N = Jtri->size[0];
    Planner_B.csz_idx_0 = Jtri->size[0];
    Planner_B.m_b = Jtri_3->size[0];
    Jtri_3->size[0] = (Planner_B.boffset + Planner_B.N) + Planner_B.csz_idx_0;
    Planne_emxEnsureCapacity_real_T(Jtri_3, Planner_B.m_b);
    for (Planner_B.m_b = 0; Planner_B.m_b < Planner_B.boffset; Planner_B.m_b++)
    {
      Jtri_3->data[Planner_B.m_b] = Jtri->data[Planner_B.m_b];
    }

    for (Planner_B.m_b = 0; Planner_B.m_b < Planner_B.N; Planner_B.m_b++) {
      Jtri_3->data[Planner_B.m_b + Planner_B.boffset] = Jtri->data[Planner_B.m_b
        + Jtri->size[0]];
    }

    for (Planner_B.m_b = 0; Planner_B.m_b < Planner_B.csz_idx_0; Planner_B.m_b++)
    {
      Jtri_3->data[(Planner_B.m_b + Planner_B.boffset) + Planner_B.N] =
        Jtri->data[(Jtri->size[0] << 1) + Planner_B.m_b];
    }

    Planner_B.v_d[0] = static_cast<int8_T>(v->size[0]);
    Planner_B.v_d[1] = static_cast<int8_T>(v->size[0]);
    Planner_accumarray(Planner_B.y_data_p, Planner_B.y_size_d, Jtri_3,
                       Planner_B.v_d, Planner_B.c_data, Planner_B.c_size);
    Planner_B.m_b = Planner_B.c_size[1];
    Planner_B.A_size[0] = Planner_B.c_size[1];
    Planner_B.A_size[1] = Planner_B.c_size[1];
    Planner_B.N = 0;
    Planner_emxFree_real_T(&Jtri_3);
    while (Planner_B.N <= Planner_B.c_size[1] - 1) {
      Planner_B.csz_idx_0 = Planner_B.N * Planner_B.m_b;
      Planner_B.boffset = Planner_B.N * Planner_B.c_size[0];
      Planner_B.i_ao = 0;
      while (Planner_B.i_ao <= Planner_B.m_b - 1) {
        Planner_B.A_data[Planner_B.csz_idx_0 + Planner_B.i_ao] = 0.0;
        Planner_B.i_ao++;
      }

      Planner_B.i_ao = 0;
      while (Planner_B.i_ao <= Planner_B.c_size[0] - 1) {
        Planner_B.bkj = Planner_B.c_data[Planner_B.boffset + Planner_B.i_ao];
        Planner_B.b_i = 0;
        while (Planner_B.b_i <= Planner_B.m_b - 1) {
          Planner_B.A_data_tmp_g = Planner_B.csz_idx_0 + Planner_B.b_i;
          Planner_B.A_data[Planner_B.A_data_tmp_g] +=
            Planner_B.c_data[Planner_B.b_i * Planner_B.c_size[0] +
            Planner_B.i_ao] * Planner_B.bkj;
          Planner_B.b_i++;
        }

        Planner_B.i_ao++;
      }

      Planner_B.N++;
    }

    if (Planner_B.c_size[1] == 1) {
      Planner_B.b_d_size = 1;
      Planner_B.b_d_data[0] = Planner_B.A_data[0];
    } else {
      Planner_B.b_d_size = Planner_B.c_size[1];
      Planner_B.m_b = 0;
      while (Planner_B.m_b <= Planner_B.c_size[1] - 1) {
        Planner_B.b_d_data[Planner_B.m_b] = Planner_B.A_data[Planner_B.A_size[0]
          * Planner_B.m_b + Planner_B.m_b];
        Planner_B.m_b++;
      }
    }

    Planner_B.m_b = d->size[0];
    d->size[0] = Planner_B.b_d_size;
    Planne_emxEnsureCapacity_real_T(d, Planner_B.m_b);
    Planner_B.boffset = Planner_B.b_d_size;
    for (Planner_B.m_b = 0; Planner_B.m_b < Planner_B.boffset; Planner_B.m_b++)
    {
      d->data[Planner_B.m_b] = lambda * Planner_B.b_d_data[Planner_B.m_b];
    }

    Planner_B.csz_idx_0 = d->size[0];
    Planner_B.m_b = d->size[0];
    Planner_B.boffset = Planner_B.csz_idx_0 * Planner_B.m_b - 1;
    if (0 <= Planner_B.boffset) {
      memset(&Planner_B.J_data[0], 0, (Planner_B.boffset + 1) * sizeof(real_T));
    }

    Planner_B.m_b = 0;
    while (Planner_B.m_b <= d->size[0] - 1) {
      Planner_B.J_data[Planner_B.m_b + Planner_B.csz_idx_0 * Planner_B.m_b] =
        d->data[Planner_B.m_b];
      Planner_B.m_b++;
    }

    Planner_B.boffset = Planner_B.c_size[1] * Planner_B.c_size[1] - 1;
    for (Planner_B.m_b = 0; Planner_B.m_b <= Planner_B.boffset; Planner_B.m_b++)
    {
      Planner_B.A_data[Planner_B.m_b] += Planner_B.J_data[Planner_B.m_b];
    }

    Planner_B.b_d_size = v->size[0];
    Planner_B.boffset = v->size[0];
    for (Planner_B.m_b = 0; Planner_B.m_b < Planner_B.boffset; Planner_B.m_b++)
    {
      Planner_B.b_d_data[Planner_B.m_b] = v->data[Planner_B.m_b];
    }

    Planner_lusolve_f(Planner_B.A_data, Planner_B.A_size, Planner_B.b_d_data,
                      &Planner_B.b_d_size);
    Planner_B.boffset = Planner_B.b_d_size;
    if (0 <= Planner_B.boffset - 1) {
      memcpy(&Planner_B.Y_data[0], &Planner_B.b_d_data[0], Planner_B.boffset *
             sizeof(real_T));
    }

    Planner_B.m_b = dx->size[0];
    dx->size[0] = Planner_B.b_d_size;
    Planne_emxEnsureCapacity_real_T(dx, Planner_B.m_b);
    Planner_B.boffset = Planner_B.b_d_size;
    for (Planner_B.m_b = 0; Planner_B.m_b < Planner_B.boffset; Planner_B.m_b++)
    {
      dx->data[Planner_B.m_b] = Planner_B.Y_data[Planner_B.m_b];
    }
  } else if (Jtri->data[Jtri->size[0] - 1] == 0.0) {
    if (Jtri->data[((Jtri->size[0] << 1) + Jtri->size[0]) - 1] == 0.0) {
      Planner_B.N = v->size[0] - 4;
      Planner_B.m_b = dx->size[0];
      dx->size[0] = v->size[0];
      Planne_emxEnsureCapacity_real_T(dx, Planner_B.m_b);
      Planner_B.boffset = v->size[0];
      for (Planner_B.m_b = 0; Planner_B.m_b < Planner_B.boffset; Planner_B.m_b++)
      {
        dx->data[Planner_B.m_b] = 0.0;
      }

      Planner_emxInit_real_T(&alpha, 1);
      Planner_B.m_b = alpha->size[0];
      alpha->size[0] = v->size[0];
      Planne_emxEnsureCapacity_real_T(alpha, Planner_B.m_b);
      Planner_B.boffset = v->size[0];
      for (Planner_B.m_b = 0; Planner_B.m_b < Planner_B.boffset; Planner_B.m_b++)
      {
        alpha->data[Planner_B.m_b] = 0.0;
      }

      Planner_emxInit_real_T(&b_gamma, 1);
      Planner_B.m_b = b_gamma->size[0];
      b_gamma->size[0] = v->size[0] - 1;
      Planne_emxEnsureCapacity_real_T(b_gamma, Planner_B.m_b);
      Planner_B.boffset = v->size[0];
      for (Planner_B.m_b = 0; Planner_B.m_b <= Planner_B.boffset - 2;
           Planner_B.m_b++) {
        b_gamma->data[Planner_B.m_b] = 0.0;
      }

      Planner_emxInit_real_T(&delta, 1);
      Planner_B.m_b = delta->size[0];
      delta->size[0] = v->size[0] - 2;
      Planne_emxEnsureCapacity_real_T(delta, Planner_B.m_b);
      Planner_B.boffset = v->size[0];
      for (Planner_B.m_b = 0; Planner_B.m_b <= Planner_B.boffset - 3;
           Planner_B.m_b++) {
        delta->data[Planner_B.m_b] = 0.0;
      }

      alpha->data[0] = d->data[0];
      b_gamma->data[0] = e->data[0] / alpha->data[0];
      delta->data[0] = f->data[0] / alpha->data[0];
      alpha->data[1] = d->data[1] - e->data[0] * b_gamma->data[0];
      b_gamma->data[1] = (e->data[1] - f->data[0] * b_gamma->data[0]) /
        alpha->data[1];
      delta->data[1] = f->data[1] / alpha->data[1];
      Planner_B.m_b = 2;
      while (Planner_B.m_b - 2 <= v->size[0] - 5) {
        alpha->data[Planner_B.m_b] = (d->data[Planner_B.m_b] - f->
          data[Planner_B.m_b - 2] * delta->data[Planner_B.m_b - 2]) -
          b_gamma->data[Planner_B.m_b - 1] * b_gamma->data[Planner_B.m_b - 1] *
          alpha->data[Planner_B.m_b - 1];
        b_gamma->data[Planner_B.m_b] = (e->data[Planner_B.m_b] - f->
          data[Planner_B.m_b - 1] * b_gamma->data[Planner_B.m_b - 1]) /
          alpha->data[Planner_B.m_b];
        delta->data[Planner_B.m_b] = f->data[Planner_B.m_b] / alpha->
          data[Planner_B.m_b];
        Planner_B.m_b++;
      }

      alpha->data[v->size[0] - 2] = (d->data[v->size[0] - 2] - f->data[v->size[0]
        - 4] * delta->data[v->size[0] - 4]) - b_gamma->data[v->size[0] - 3] *
        b_gamma->data[v->size[0] - 3] * alpha->data[v->size[0] - 3];
      b_gamma->data[v->size[0] - 2] = (e->data[v->size[0] - 2] - f->data[v->
        size[0] - 3] * b_gamma->data[v->size[0] - 3]) / alpha->data[v->size[0] -
        2];
      alpha->data[v->size[0] - 1] = (d->data[v->size[0] - 1] - f->data[v->size[0]
        - 3] * delta->data[v->size[0] - 3]) - b_gamma->data[v->size[0] - 2] *
        b_gamma->data[v->size[0] - 2] * alpha->data[v->size[0] - 2];
      Planner_B.m_b = e->size[0];
      e->size[0] = v->size[0];
      Planne_emxEnsureCapacity_real_T(e, Planner_B.m_b);
      Planner_B.boffset = v->size[0];
      for (Planner_B.m_b = 0; Planner_B.m_b < Planner_B.boffset; Planner_B.m_b++)
      {
        e->data[Planner_B.m_b] = 0.0;
      }

      e->data[0] = v->data[0];
      e->data[1] = v->data[1] - b_gamma->data[0] * e->data[0];
      Planner_B.m_b = 0;
      while (Planner_B.m_b <= Planner_B.N + 1) {
        e->data[Planner_B.m_b + 2] = (v->data[Planner_B.m_b + 2] - b_gamma->
          data[Planner_B.m_b + 1] * e->data[Planner_B.m_b + 1]) - delta->
          data[Planner_B.m_b] * e->data[Planner_B.m_b];
        Planner_B.m_b++;
      }

      if (e->size[0] == alpha->size[0]) {
        Planner_B.csz_idx_0 = e->size[0];
      } else {
        Planner_B.m_b = alpha->size[0];
        Planner_B.csz_idx_0 = e->size[0];
        if (Planner_B.m_b < Planner_B.csz_idx_0) {
          Planner_B.csz_idx_0 = Planner_B.m_b;
        }
      }

      Planner_B.m_b = f->size[0];
      f->size[0] = Planner_B.csz_idx_0;
      Planne_emxEnsureCapacity_real_T(f, Planner_B.m_b);
      Planner_B.m_b = 0;
      while (Planner_B.m_b <= Planner_B.csz_idx_0 - 1) {
        f->data[Planner_B.m_b] = e->data[Planner_B.m_b] / alpha->
          data[Planner_B.m_b];
        Planner_B.m_b++;
      }

      Planner_emxFree_real_T(&alpha);
      dx->data[v->size[0] - 1] = f->data[v->size[0] - 1];
      dx->data[v->size[0] - 2] = f->data[v->size[0] - 2] - b_gamma->data[v->
        size[0] - 2] * dx->data[v->size[0] - 1];
      Planner_B.m_b = static_cast<int32_T>(((-1.0 - (static_cast<real_T>(v->
        size[0]) - 2.0)) + 1.0) / -1.0);
      Planner_B.csz_idx_0 = 0;
      while (Planner_B.csz_idx_0 <= Planner_B.m_b - 1) {
        Planner_B.boffset = (Planner_B.N - Planner_B.csz_idx_0) + 1;
        dx->data[Planner_B.boffset] = (f->data[Planner_B.boffset] - dx->
          data[Planner_B.boffset + 1] * b_gamma->data[Planner_B.boffset]) -
          dx->data[Planner_B.boffset + 2] * delta->data[Planner_B.boffset];
        Planner_B.csz_idx_0++;
      }

      Planner_emxFree_real_T(&delta);
      Planner_emxFree_real_T(&b_gamma);
    } else {
      Planner_cycsympentdisolve(d, e, f, v, dx);
    }
  } else {
    Planner_cycsympentdisolve(d, e, f, v, dx);
  }

  Planner_emxFree_real_T(&y);
  Planner_emxFree_real_T(&f);
  Planner_emxFree_real_T(&e);
  Planner_emxFree_real_T(&d);
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
real_T PlannerModelClass::Planner_norm(const emxArray_real_T_Planner_T *x)
{
  real_T y;
  real_T scale;
  real_T absxk;
  real_T t;
  int32_T k;
  y = 0.0;
  if (x->size[0] == 1) {
    y = fabs(x->data[0]);
  } else {
    scale = 3.3121686421112381E-170;
    for (k = 0; k < x->size[0]; k++) {
      absxk = fabs(x->data[k]);
      if (absxk > scale) {
        t = scale / absxk;
        y = y * t * t + 1.0;
        scale = absxk;
      } else {
        t = absxk / scale;
        y += t * t;
      }
    }

    y = scale * sqrt(y);
  }

  return y;
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
boolean_T PlannerModelClass::Planner_anyNonFinite(const real_T x_data[], const
  int32_T x_size[2])
{
  boolean_T b_p;
  int32_T nx;
  int32_T k;
  nx = x_size[0] * x_size[1];
  b_p = true;
  for (k = 0; k < nx; k++) {
    if (b_p && (rtIsInf(x_data[k]) || rtIsNaN(x_data[k]))) {
      b_p = false;
    }
  }

  return !b_p;
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
boolean_T PlannerModelClass::Planner_ishermitian(const real_T A_data[], const
  int32_T A_size[2])
{
  boolean_T p;
  int32_T j;
  int32_T i;
  int32_T exitg1;
  boolean_T exitg2;
  p = (A_size[0] == A_size[1]);
  if (p) {
    j = 0;
    exitg2 = false;
    while ((!exitg2) && (j <= A_size[1] - 1)) {
      i = 0;
      do {
        exitg1 = 0;
        if (i <= j) {
          if (!(A_data[A_size[0] * j + i] == A_data[A_size[0] * i + j])) {
            p = false;
            exitg1 = 1;
          } else {
            i++;
          }
        } else {
          j++;
          exitg1 = 2;
        }
      } while (exitg1 == 0);

      if (exitg1 == 1) {
        exitg2 = true;
      }
    }
  }

  return p;
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
real_T PlannerModelClass::Planner_xzlangeM(const creal_T x_data[], const int32_T
  x_size[2])
{
  real_T y;
  real_T absxk;
  int32_T b;
  int32_T k;
  boolean_T exitg1;
  y = 0.0;
  b = x_size[0] * x_size[1];
  k = 0;
  exitg1 = false;
  while ((!exitg1) && (k <= b - 1)) {
    absxk = Planner_rt_hypotd_snf(x_data[k].re, x_data[k].im);
    if (rtIsNaN(absxk)) {
      y = (rtNaN);
      exitg1 = true;
    } else {
      if (absxk > y) {
        y = absxk;
      }

      k++;
    }
  }

  return y;
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
boolean_T PlannerModelClass::Planner_isfinite(real_T x)
{
  return (!rtIsInf(x)) && (!rtIsNaN(x));
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_xzlascl(real_T cfrom, real_T cto, creal_T
  A_data[], const int32_T A_size[2])
{
  real_T cfromc;
  real_T ctoc;
  boolean_T notdone;
  real_T cfrom1;
  real_T cto1;
  real_T mul;
  int32_T i;
  int32_T i_0;
  int32_T loop_ub;
  int32_T loop_ub_0;
  int32_T tmp;
  cfromc = cfrom;
  ctoc = cto;
  notdone = true;
  while (notdone) {
    cfrom1 = cfromc * 2.0041683600089728E-292;
    cto1 = ctoc / 4.9896007738368E+291;
    if ((fabs(cfrom1) > fabs(ctoc)) && (ctoc != 0.0)) {
      mul = 2.0041683600089728E-292;
      cfromc = cfrom1;
    } else if (fabs(cto1) > fabs(cfromc)) {
      mul = 4.9896007738368E+291;
      ctoc = cto1;
    } else {
      mul = ctoc / cfromc;
      notdone = false;
    }

    loop_ub = A_size[1];
    for (i_0 = 0; i_0 < loop_ub; i_0++) {
      loop_ub_0 = A_size[0];
      for (i = 0; i < loop_ub_0; i++) {
        tmp = A_size[0] * i_0 + i;
        A_data[tmp].re *= mul;
        A_data[tmp].im *= mul;
      }
    }
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_xzggbal(creal_T A_data[], const int32_T A_size[2],
  int32_T *ilo, int32_T *ihi, int32_T rscale_data[], int32_T *rscale_size)
{
  int32_T i;
  int32_T j;
  boolean_T found;
  int32_T ii;
  int32_T nzcount;
  int32_T loop_ub;
  real_T atmp_re;
  real_T atmp_im;
  int32_T atmp_im_tmp;
  int32_T b_A_data_tmp;
  int32_T exitg1;
  int32_T exitg2;
  boolean_T exitg3;
  boolean_T exitg4;
  *rscale_size = A_size[0];
  loop_ub = A_size[0];
  for (b_A_data_tmp = 0; b_A_data_tmp < loop_ub; b_A_data_tmp++) {
    rscale_data[b_A_data_tmp] = 1;
  }

  *ilo = 1;
  *ihi = A_size[0];
  if (A_size[0] <= 1) {
    *ihi = 1;
  } else {
    do {
      exitg2 = 0;
      i = 0;
      j = 0;
      found = false;
      ii = *ihi;
      exitg3 = false;
      while ((!exitg3) && (ii > 0)) {
        nzcount = 0;
        i = ii;
        j = *ihi;
        loop_ub = 0;
        exitg4 = false;
        while ((!exitg4) && (loop_ub <= *ihi - 1)) {
          b_A_data_tmp = (A_size[0] * loop_ub + ii) - 1;
          if ((A_data[b_A_data_tmp].re != 0.0) || (A_data[b_A_data_tmp].im !=
               0.0) || (loop_ub + 1 == ii)) {
            if (nzcount == 0) {
              j = loop_ub + 1;
              nzcount = 1;
              loop_ub++;
            } else {
              nzcount = 2;
              exitg4 = true;
            }
          } else {
            loop_ub++;
          }
        }

        if (nzcount < 2) {
          found = true;
          exitg3 = true;
        } else {
          ii--;
        }
      }

      if (!found) {
        exitg2 = 2;
      } else {
        ii = A_size[0];
        nzcount = A_size[1];
        loop_ub = A_size[0] * A_size[1] - 1;
        if (0 <= loop_ub) {
          memcpy(&Planner_B.b_A_data_c[0], &A_data[0], (loop_ub + 1) * sizeof
                 (creal_T));
        }

        if (i != *ihi) {
          for (loop_ub = 0; loop_ub < A_size[0]; loop_ub++) {
            atmp_re = Planner_B.b_A_data_c[(ii * loop_ub + i) - 1].re;
            b_A_data_tmp = ii * loop_ub;
            atmp_im_tmp = (b_A_data_tmp + i) - 1;
            atmp_im = Planner_B.b_A_data_c[atmp_im_tmp].im;
            b_A_data_tmp = (b_A_data_tmp + *ihi) - 1;
            Planner_B.b_A_data_c[atmp_im_tmp] =
              Planner_B.b_A_data_c[b_A_data_tmp];
            Planner_B.b_A_data_c[b_A_data_tmp].re = atmp_re;
            Planner_B.b_A_data_c[b_A_data_tmp].im = atmp_im;
          }
        }

        if (j != *ihi) {
          for (i = 0; i < *ihi; i++) {
            loop_ub = (j - 1) * ii + i;
            atmp_re = Planner_B.b_A_data_c[loop_ub].re;
            atmp_im = Planner_B.b_A_data_c[loop_ub].im;
            b_A_data_tmp = (*ihi - 1) * ii + i;
            Planner_B.b_A_data_c[loop_ub] = Planner_B.b_A_data_c[b_A_data_tmp];
            Planner_B.b_A_data_c[b_A_data_tmp].re = atmp_re;
            Planner_B.b_A_data_c[b_A_data_tmp].im = atmp_im;
          }
        }

        for (b_A_data_tmp = 0; b_A_data_tmp < nzcount; b_A_data_tmp++) {
          for (i = 0; i < ii; i++) {
            A_data[i + A_size[0] * b_A_data_tmp] = Planner_B.b_A_data_c[ii *
              b_A_data_tmp + i];
          }
        }

        rscale_data[*ihi - 1] = j;
        (*ihi)--;
        if (*ihi == 1) {
          rscale_data[0] = 1;
          exitg2 = 1;
        }
      }
    } while (exitg2 == 0);

    if (exitg2 == 1) {
    } else {
      do {
        exitg1 = 0;
        i = 0;
        j = 0;
        found = false;
        ii = *ilo;
        exitg3 = false;
        while ((!exitg3) && (ii <= *ihi)) {
          nzcount = 0;
          i = *ihi;
          j = ii;
          loop_ub = *ilo;
          exitg4 = false;
          while ((!exitg4) && (loop_ub <= *ihi)) {
            b_A_data_tmp = ((ii - 1) * A_size[0] + loop_ub) - 1;
            if ((A_data[b_A_data_tmp].re != 0.0) || (A_data[b_A_data_tmp].im !=
                 0.0) || (loop_ub == ii)) {
              if (nzcount == 0) {
                i = loop_ub;
                nzcount = 1;
                loop_ub++;
              } else {
                nzcount = 2;
                exitg4 = true;
              }
            } else {
              loop_ub++;
            }
          }

          if (nzcount < 2) {
            found = true;
            exitg3 = true;
          } else {
            ii++;
          }
        }

        if (!found) {
          exitg1 = 1;
        } else {
          ii = A_size[0];
          nzcount = A_size[1];
          loop_ub = A_size[0] * A_size[1] - 1;
          if (0 <= loop_ub) {
            memcpy(&Planner_B.b_A_data_c[0], &A_data[0], (loop_ub + 1) * sizeof
                   (creal_T));
          }

          if (i != *ilo) {
            for (atmp_im_tmp = *ilo - 1; atmp_im_tmp < A_size[0]; atmp_im_tmp++)
            {
              b_A_data_tmp = ii * atmp_im_tmp;
              loop_ub = (b_A_data_tmp + i) - 1;
              atmp_re = Planner_B.b_A_data_c[loop_ub].re;
              atmp_im = Planner_B.b_A_data_c[loop_ub].im;
              b_A_data_tmp = (b_A_data_tmp + *ilo) - 1;
              Planner_B.b_A_data_c[loop_ub] = Planner_B.b_A_data_c[b_A_data_tmp];
              Planner_B.b_A_data_c[b_A_data_tmp].re = atmp_re;
              Planner_B.b_A_data_c[b_A_data_tmp].im = atmp_im;
            }
          }

          if (j != *ilo) {
            for (i = 0; i < *ihi; i++) {
              loop_ub = (j - 1) * ii + i;
              atmp_re = Planner_B.b_A_data_c[loop_ub].re;
              atmp_im = Planner_B.b_A_data_c[loop_ub].im;
              b_A_data_tmp = (*ilo - 1) * ii + i;
              Planner_B.b_A_data_c[loop_ub] = Planner_B.b_A_data_c[b_A_data_tmp];
              Planner_B.b_A_data_c[b_A_data_tmp].re = atmp_re;
              Planner_B.b_A_data_c[b_A_data_tmp].im = atmp_im;
            }
          }

          for (b_A_data_tmp = 0; b_A_data_tmp < nzcount; b_A_data_tmp++) {
            for (i = 0; i < ii; i++) {
              A_data[i + A_size[0] * b_A_data_tmp] = Planner_B.b_A_data_c[ii *
                b_A_data_tmp + i];
            }
          }

          rscale_data[*ilo - 1] = j;
          (*ilo)++;
          if (*ilo == *ihi) {
            rscale_data[*ilo - 1] = *ilo;
            exitg1 = 1;
          }
        }
      } while (exitg1 == 0);
    }
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_xzlartg(const creal_T f, const creal_T g, real_T
  *cs, creal_T *sn, creal_T *r)
{
  boolean_T guard1 = false;
  Planner_B.f2s = fabs(f.re);
  Planner_B.di = fabs(f.im);
  Planner_B.scale_o = Planner_B.f2s;
  if (Planner_B.di > Planner_B.f2s) {
    Planner_B.scale_o = Planner_B.di;
  }

  Planner_B.gs_re = fabs(g.re);
  Planner_B.gs_im = fabs(g.im);
  if (Planner_B.gs_im > Planner_B.gs_re) {
    Planner_B.gs_re = Planner_B.gs_im;
  }

  if (Planner_B.gs_re > Planner_B.scale_o) {
    Planner_B.scale_o = Planner_B.gs_re;
  }

  Planner_B.fs_re = f.re;
  Planner_B.fs_im = f.im;
  Planner_B.gs_re = g.re;
  Planner_B.gs_im = g.im;
  Planner_B.count = -1;
  Planner_B.rescaledir = 0;
  guard1 = false;
  if (Planner_B.scale_o >= 7.4428285367870146E+137) {
    do {
      Planner_B.count++;
      Planner_B.fs_re *= 1.3435752215134178E-138;
      Planner_B.fs_im *= 1.3435752215134178E-138;
      Planner_B.gs_re *= 1.3435752215134178E-138;
      Planner_B.gs_im *= 1.3435752215134178E-138;
      Planner_B.scale_o *= 1.3435752215134178E-138;
    } while (!(Planner_B.scale_o < 7.4428285367870146E+137));

    Planner_B.rescaledir = 1;
    guard1 = true;
  } else if (Planner_B.scale_o <= 1.3435752215134178E-138) {
    if ((g.re == 0.0) && (g.im == 0.0)) {
      *cs = 1.0;
      sn->re = 0.0;
      sn->im = 0.0;
      *r = f;
    } else {
      do {
        Planner_B.count++;
        Planner_B.fs_re *= 7.4428285367870146E+137;
        Planner_B.fs_im *= 7.4428285367870146E+137;
        Planner_B.gs_re *= 7.4428285367870146E+137;
        Planner_B.gs_im *= 7.4428285367870146E+137;
        Planner_B.scale_o *= 7.4428285367870146E+137;
      } while (!(Planner_B.scale_o > 1.3435752215134178E-138));

      Planner_B.rescaledir = -1;
      guard1 = true;
    }
  } else {
    guard1 = true;
  }

  if (guard1) {
    Planner_B.scale_o = Planner_B.fs_re * Planner_B.fs_re + Planner_B.fs_im *
      Planner_B.fs_im;
    Planner_B.g2 = Planner_B.gs_re * Planner_B.gs_re + Planner_B.gs_im *
      Planner_B.gs_im;
    Planner_B.x = Planner_B.g2;
    if (1.0 > Planner_B.g2) {
      Planner_B.x = 1.0;
    }

    if (Planner_B.scale_o <= Planner_B.x * 2.0041683600089728E-292) {
      if ((f.re == 0.0) && (f.im == 0.0)) {
        *cs = 0.0;
        r->re = Planner_rt_hypotd_snf(g.re, g.im);
        r->im = 0.0;
        Planner_B.f2s = Planner_rt_hypotd_snf(Planner_B.gs_re, Planner_B.gs_im);
        sn->re = Planner_B.gs_re / Planner_B.f2s;
        sn->im = -Planner_B.gs_im / Planner_B.f2s;
      } else {
        Planner_B.scale_o = sqrt(Planner_B.g2);
        *cs = Planner_rt_hypotd_snf(Planner_B.fs_re, Planner_B.fs_im) /
          Planner_B.scale_o;
        if (Planner_B.di > Planner_B.f2s) {
          Planner_B.f2s = Planner_B.di;
        }

        if (Planner_B.f2s > 1.0) {
          Planner_B.f2s = Planner_rt_hypotd_snf(f.re, f.im);
          Planner_B.fs_re = f.re / Planner_B.f2s;
          Planner_B.fs_im = f.im / Planner_B.f2s;
        } else {
          Planner_B.fs_re = 7.4428285367870146E+137 * f.re;
          Planner_B.di = 7.4428285367870146E+137 * f.im;
          Planner_B.f2s = Planner_rt_hypotd_snf(Planner_B.fs_re, Planner_B.di);
          Planner_B.fs_re /= Planner_B.f2s;
          Planner_B.fs_im = Planner_B.di / Planner_B.f2s;
        }

        Planner_B.gs_re /= Planner_B.scale_o;
        Planner_B.gs_im = -Planner_B.gs_im / Planner_B.scale_o;
        sn->re = Planner_B.fs_re * Planner_B.gs_re - Planner_B.fs_im *
          Planner_B.gs_im;
        sn->im = Planner_B.fs_re * Planner_B.gs_im + Planner_B.fs_im *
          Planner_B.gs_re;
        r->re = (sn->re * g.re - sn->im * g.im) + *cs * f.re;
        r->im = (sn->re * g.im + sn->im * g.re) + *cs * f.im;
      }
    } else {
      Planner_B.f2s = sqrt(Planner_B.g2 / Planner_B.scale_o + 1.0);
      r->re = Planner_B.f2s * Planner_B.fs_re;
      r->im = Planner_B.f2s * Planner_B.fs_im;
      *cs = 1.0 / Planner_B.f2s;
      Planner_B.f2s = Planner_B.scale_o + Planner_B.g2;
      Planner_B.fs_re = r->re / Planner_B.f2s;
      Planner_B.f2s = r->im / Planner_B.f2s;
      sn->re = Planner_B.fs_re * Planner_B.gs_re - Planner_B.f2s *
        -Planner_B.gs_im;
      sn->im = Planner_B.fs_re * -Planner_B.gs_im + Planner_B.f2s *
        Planner_B.gs_re;
      if (Planner_B.rescaledir > 0) {
        Planner_B.rescaledir = 0;
        while (Planner_B.rescaledir <= Planner_B.count) {
          r->re *= 7.4428285367870146E+137;
          r->im *= 7.4428285367870146E+137;
          Planner_B.rescaledir++;
        }
      } else {
        if (Planner_B.rescaledir < 0) {
          Planner_B.rescaledir = 0;
          while (Planner_B.rescaledir <= Planner_B.count) {
            r->re *= 1.3435752215134178E-138;
            r->im *= 1.3435752215134178E-138;
            Planner_B.rescaledir++;
          }
        }
      }
    }
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_xzgghrd(int32_T ilo, int32_T ihi, creal_T
  A_data[], const int32_T A_size[2])
{
  int32_T jrow;
  real_T c;
  creal_T s;
  int32_T jcol;
  int32_T j;
  real_T tmp;
  real_T tmp_0;
  real_T stemp_re;
  real_T stemp_im;
  int32_T stemp_re_tmp;
  int32_T stemp_re_tmp_0;
  if ((A_size[0] > 1) && (ihi >= ilo + 2)) {
    for (jcol = ilo - 1; jcol + 1 < ihi - 1; jcol++) {
      for (jrow = ihi - 1; jrow + 1 > jcol + 2; jrow--) {
        Planner_xzlartg(A_data[(jrow + A_size[0] * jcol) - 1], A_data[jrow +
                        A_size[0] * jcol], &c, &s, &A_data[(jrow + A_size[0] *
          jcol) - 1]);
        stemp_re_tmp = jrow + A_size[0] * jcol;
        A_data[stemp_re_tmp].re = 0.0;
        A_data[stemp_re_tmp].im = 0.0;
        for (j = jcol + 1; j < A_size[0]; j++) {
          stemp_re_tmp = A_size[0] * j + jrow;
          stemp_re_tmp_0 = stemp_re_tmp - 1;
          stemp_re = A_data[stemp_re_tmp_0].re * c + (A_data[stemp_re_tmp].re *
            s.re - A_data[stemp_re_tmp].im * s.im);
          stemp_im = A_data[stemp_re_tmp_0].im * c + (A_data[stemp_re_tmp].im *
            s.re + A_data[stemp_re_tmp].re * s.im);
          tmp = A_data[stemp_re_tmp_0].im;
          tmp_0 = A_data[stemp_re_tmp_0].re;
          A_data[stemp_re_tmp].re = A_data[stemp_re_tmp].re * c -
            (A_data[stemp_re_tmp_0].re * s.re + A_data[stemp_re_tmp_0].im * s.im);
          A_data[stemp_re_tmp].im = A_data[stemp_re_tmp].im * c - (s.re * tmp -
            s.im * tmp_0);
          A_data[stemp_re_tmp_0].re = stemp_re;
          A_data[stemp_re_tmp_0].im = stemp_im;
        }

        s.re = -s.re;
        s.im = -s.im;
        for (j = 0; j < ihi; j++) {
          stemp_re_tmp = (jrow - 1) * A_size[0] + j;
          stemp_re_tmp_0 = A_size[0] * jrow + j;
          stemp_re = (A_data[stemp_re_tmp].re * s.re - A_data[stemp_re_tmp].im *
                      s.im) + A_data[stemp_re_tmp_0].re * c;
          stemp_im = (A_data[stemp_re_tmp].im * s.re + A_data[stemp_re_tmp].re *
                      s.im) + A_data[stemp_re_tmp_0].im * c;
          tmp = A_data[stemp_re_tmp_0].im;
          tmp_0 = A_data[stemp_re_tmp_0].re;
          A_data[stemp_re_tmp].re = A_data[stemp_re_tmp].re * c -
            (A_data[stemp_re_tmp_0].re * s.re + A_data[stemp_re_tmp_0].im * s.im);
          A_data[stemp_re_tmp].im = A_data[stemp_re_tmp].im * c - (s.re * tmp -
            s.im * tmp_0);
          A_data[stemp_re_tmp_0].re = stemp_re;
          A_data[stemp_re_tmp_0].im = stemp_im;
        }
      }
    }
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
real_T PlannerModelClass::Planner_xzlanhs(const creal_T A_data[], const int32_T
  A_size[2], int32_T ilo, int32_T ihi)
{
  real_T f;
  real_T scale;
  real_T sumsq;
  boolean_T firstNonZero;
  real_T temp1;
  real_T temp2;
  int32_T j;
  int32_T b;
  int32_T i;
  int32_T reAij_tmp;
  f = 0.0;
  if (ilo <= ihi) {
    scale = 0.0;
    sumsq = 0.0;
    firstNonZero = true;
    for (j = ilo; j <= ihi; j++) {
      b = j + 1;
      if (ihi < j + 1) {
        b = ihi;
      }

      for (i = ilo; i <= b; i++) {
        reAij_tmp = ((j - 1) * A_size[0] + i) - 1;
        if (A_data[reAij_tmp].re != 0.0) {
          temp1 = fabs(A_data[reAij_tmp].re);
          if (firstNonZero) {
            sumsq = 1.0;
            scale = temp1;
            firstNonZero = false;
          } else if (scale < temp1) {
            temp2 = scale / temp1;
            sumsq = sumsq * temp2 * temp2 + 1.0;
            scale = temp1;
          } else {
            temp2 = temp1 / scale;
            sumsq += temp2 * temp2;
          }
        }

        if (A_data[reAij_tmp].im != 0.0) {
          temp1 = fabs(A_data[reAij_tmp].im);
          if (firstNonZero) {
            sumsq = 1.0;
            scale = temp1;
            firstNonZero = false;
          } else if (scale < temp1) {
            temp2 = scale / temp1;
            sumsq = sumsq * temp2 * temp2 + 1.0;
            scale = temp1;
          } else {
            temp2 = temp1 / scale;
            sumsq += temp2 * temp2;
          }
        }
      }
    }

    f = scale * sqrt(sumsq);
  }

  return f;
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
int32_T PlannerModelClass::Planner_mod_k(int32_T x)
{
  return x - x / 10 * 10;
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_xzlartg_n(const creal_T f, const creal_T g,
  real_T *cs, creal_T *sn)
{
  real_T scale;
  real_T g2;
  real_T f2s;
  real_T di;
  real_T x;
  real_T fs_re;
  real_T fs_im;
  real_T gs_re;
  real_T gs_im;
  boolean_T guard1 = false;
  f2s = fabs(f.re);
  di = fabs(f.im);
  scale = f2s;
  if (di > f2s) {
    scale = di;
  }

  gs_re = fabs(g.re);
  gs_im = fabs(g.im);
  if (gs_im > gs_re) {
    gs_re = gs_im;
  }

  if (gs_re > scale) {
    scale = gs_re;
  }

  fs_re = f.re;
  fs_im = f.im;
  gs_re = g.re;
  gs_im = g.im;
  guard1 = false;
  if (scale >= 7.4428285367870146E+137) {
    do {
      fs_re *= 1.3435752215134178E-138;
      fs_im *= 1.3435752215134178E-138;
      gs_re *= 1.3435752215134178E-138;
      gs_im *= 1.3435752215134178E-138;
      scale *= 1.3435752215134178E-138;
    } while (!(scale < 7.4428285367870146E+137));

    guard1 = true;
  } else if (scale <= 1.3435752215134178E-138) {
    if ((g.re == 0.0) && (g.im == 0.0)) {
      *cs = 1.0;
      sn->re = 0.0;
      sn->im = 0.0;
    } else {
      do {
        fs_re *= 7.4428285367870146E+137;
        fs_im *= 7.4428285367870146E+137;
        gs_re *= 7.4428285367870146E+137;
        gs_im *= 7.4428285367870146E+137;
        scale *= 7.4428285367870146E+137;
      } while (!(scale > 1.3435752215134178E-138));

      guard1 = true;
    }
  } else {
    guard1 = true;
  }

  if (guard1) {
    scale = fs_re * fs_re + fs_im * fs_im;
    g2 = gs_re * gs_re + gs_im * gs_im;
    x = g2;
    if (1.0 > g2) {
      x = 1.0;
    }

    if (scale <= x * 2.0041683600089728E-292) {
      if ((f.re == 0.0) && (f.im == 0.0)) {
        *cs = 0.0;
        f2s = Planner_rt_hypotd_snf(gs_re, gs_im);
        sn->re = gs_re / f2s;
        sn->im = -gs_im / f2s;
      } else {
        scale = sqrt(g2);
        *cs = Planner_rt_hypotd_snf(fs_re, fs_im) / scale;
        if (di > f2s) {
          f2s = di;
        }

        if (f2s > 1.0) {
          f2s = Planner_rt_hypotd_snf(f.re, f.im);
          fs_re = f.re / f2s;
          fs_im = f.im / f2s;
        } else {
          fs_re = 7.4428285367870146E+137 * f.re;
          di = 7.4428285367870146E+137 * f.im;
          f2s = Planner_rt_hypotd_snf(fs_re, di);
          fs_re /= f2s;
          fs_im = di / f2s;
        }

        gs_re /= scale;
        gs_im = -gs_im / scale;
        sn->re = fs_re * gs_re - fs_im * gs_im;
        sn->im = fs_re * gs_im + fs_im * gs_re;
      }
    } else {
      f2s = sqrt(g2 / scale + 1.0);
      fs_re *= f2s;
      fs_im *= f2s;
      *cs = 1.0 / f2s;
      f2s = scale + g2;
      fs_re /= f2s;
      fs_im /= f2s;
      sn->re = fs_re * gs_re - fs_im * -gs_im;
      sn->im = fs_re * -gs_im + fs_im * gs_re;
    }
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_xzhgeqz(const creal_T A_data[], const int32_T
  A_size[2], int32_T ilo, int32_T ihi, int32_T *info, creal_T alpha1_data[],
  int32_T *alpha1_size, creal_T beta1_data[], int32_T *beta1_size)
{
  boolean_T guard1 = false;
  boolean_T guard2 = false;
  boolean_T guard3 = false;
  int32_T exitg1;
  boolean_T exitg2;
  Planner_B.b_A_size_idx_0 = A_size[0];
  Planner_B.ilast = A_size[0] * A_size[1] - 1;
  if (0 <= Planner_B.ilast) {
    memcpy(&Planner_B.b_A_data[0], &A_data[0], (Planner_B.ilast + 1) * sizeof
           (creal_T));
  }

  *info = 0;
  if ((A_size[0] == 1) && (A_size[1] == 1)) {
    ihi = 1;
  }

  *alpha1_size = A_size[0];
  Planner_B.ilast = A_size[0];
  if (0 <= Planner_B.ilast - 1) {
    memset(&alpha1_data[0], 0, Planner_B.ilast * sizeof(creal_T));
  }

  *beta1_size = A_size[0];
  Planner_B.ilast = A_size[0];
  for (Planner_B.jp1 = 0; Planner_B.jp1 < Planner_B.ilast; Planner_B.jp1++) {
    beta1_data[Planner_B.jp1].re = 1.0;
    beta1_data[Planner_B.jp1].im = 0.0;
  }

  Planner_B.eshift_re = 0.0;
  Planner_B.eshift_im = 0.0;
  Planner_B.ctemp.re = 0.0;
  Planner_B.ctemp.im = 0.0;
  Planner_B.anorm = Planner_xzlanhs(A_data, A_size, ilo, ihi);
  Planner_B.bscale = 2.2204460492503131E-16 * Planner_B.anorm;
  Planner_B.b_atol = 2.2250738585072014E-308;
  if (Planner_B.bscale > 2.2250738585072014E-308) {
    Planner_B.b_atol = Planner_B.bscale;
  }

  Planner_B.bscale = 2.2250738585072014E-308;
  if (Planner_B.anorm > 2.2250738585072014E-308) {
    Planner_B.bscale = Planner_B.anorm;
  }

  Planner_B.anorm = 1.0 / Planner_B.bscale;
  Planner_B.bscale = 1.0 / sqrt(static_cast<real_T>(A_size[0]));
  Planner_B.failed = true;
  Planner_B.ilast = ihi;
  while (Planner_B.ilast + 1 <= A_size[0]) {
    alpha1_data[Planner_B.ilast] = A_data[A_size[0] * Planner_B.ilast +
      Planner_B.ilast];
    Planner_B.ilast++;
  }

  guard1 = false;
  guard2 = false;
  if (ihi >= ilo) {
    Planner_B.ifirst = ilo;
    Planner_B.istart = ilo;
    Planner_B.ilast = ihi - 1;
    Planner_B.ilastm1 = ihi - 2;
    Planner_B.ilastm = ihi;
    Planner_B.iiter = 0;
    Planner_B.goto60 = false;
    Planner_B.goto70 = false;
    Planner_B.goto90 = false;
    Planner_B.jiter = 0;
    do {
      exitg1 = 0;
      if (Planner_B.jiter <= ((ihi - ilo) + 1) * 30 - 1) {
        if (Planner_B.ilast + 1 == ilo) {
          Planner_B.goto60 = true;
        } else {
          Planner_B.jp1 = Planner_B.b_A_size_idx_0 * Planner_B.ilastm1 +
            Planner_B.ilast;
          if (fabs(Planner_B.b_A_data[Planner_B.jp1].re) + fabs
              (Planner_B.b_A_data[Planner_B.jp1].im) <= Planner_B.b_atol) {
            Planner_B.b_A_data[Planner_B.jp1].re = 0.0;
            Planner_B.b_A_data[Planner_B.jp1].im = 0.0;
            Planner_B.goto60 = true;
          } else {
            Planner_B.j_f = Planner_B.ilastm1;
            guard3 = false;
            exitg2 = false;
            while ((!exitg2) && (Planner_B.j_f + 1 >= ilo)) {
              if (Planner_B.j_f + 1 == ilo) {
                guard3 = true;
                exitg2 = true;
              } else {
                Planner_B.jp1 = (Planner_B.j_f - 1) * Planner_B.b_A_size_idx_0 +
                  Planner_B.j_f;
                if (fabs(Planner_B.b_A_data[Planner_B.jp1].re) + fabs
                    (Planner_B.b_A_data[Planner_B.jp1].im) <= Planner_B.b_atol)
                {
                  Planner_B.b_A_data[Planner_B.jp1].re = 0.0;
                  Planner_B.b_A_data[Planner_B.jp1].im = 0.0;
                  guard3 = true;
                  exitg2 = true;
                } else {
                  Planner_B.j_f--;
                  guard3 = false;
                }
              }
            }

            if (guard3) {
              Planner_B.ifirst = Planner_B.j_f + 1;
              Planner_B.goto70 = true;
            }
          }
        }

        if ((!Planner_B.goto60) && (!Planner_B.goto70)) {
          Planner_B.ilast = *alpha1_size;
          for (Planner_B.jp1 = 0; Planner_B.jp1 < Planner_B.ilast; Planner_B.jp1
               ++) {
            alpha1_data[Planner_B.jp1].re = (rtNaN);
            alpha1_data[Planner_B.jp1].im = 0.0;
          }

          Planner_B.ilast = *beta1_size;
          for (Planner_B.jp1 = 0; Planner_B.jp1 < Planner_B.ilast; Planner_B.jp1
               ++) {
            beta1_data[Planner_B.jp1].re = (rtNaN);
            beta1_data[Planner_B.jp1].im = 0.0;
          }

          *info = 1;
          exitg1 = 1;
        } else if (Planner_B.goto60) {
          Planner_B.goto60 = false;
          alpha1_data[Planner_B.ilast] =
            Planner_B.b_A_data[Planner_B.b_A_size_idx_0 * Planner_B.ilast +
            Planner_B.ilast];
          Planner_B.ilast = Planner_B.ilastm1;
          Planner_B.ilastm1--;
          if (Planner_B.ilast + 1 < ilo) {
            Planner_B.failed = false;
            guard2 = true;
            exitg1 = 1;
          } else {
            Planner_B.iiter = 0;
            Planner_B.eshift_re = 0.0;
            Planner_B.eshift_im = 0.0;
            Planner_B.ilastm = Planner_B.ilast + 1;
            Planner_B.jiter++;
          }
        } else {
          if (Planner_B.goto70) {
            Planner_B.goto70 = false;
            Planner_B.iiter++;
            if (Planner_mod_k(Planner_B.iiter) != 0) {
              Planner_B.j_f = Planner_B.b_A_size_idx_0 * Planner_B.ilastm1 +
                Planner_B.ilastm1;
              Planner_B.ar = Planner_B.b_A_data[Planner_B.j_f].re *
                Planner_B.anorm;
              Planner_B.ai = Planner_B.b_A_data[Planner_B.j_f].im *
                Planner_B.anorm;
              if (Planner_B.ai == 0.0) {
                Planner_B.shift.re = Planner_B.ar / Planner_B.bscale;
                Planner_B.shift.im = 0.0;
              } else if (Planner_B.ar == 0.0) {
                Planner_B.shift.re = 0.0;
                Planner_B.shift.im = Planner_B.ai / Planner_B.bscale;
              } else {
                Planner_B.shift.re = Planner_B.ar / Planner_B.bscale;
                Planner_B.shift.im = Planner_B.ai / Planner_B.bscale;
              }

              Planner_B.j_f = Planner_B.b_A_size_idx_0 * Planner_B.ilast +
                Planner_B.ilast;
              Planner_B.ar = Planner_B.b_A_data[Planner_B.j_f].re *
                Planner_B.anorm;
              Planner_B.ai = Planner_B.b_A_data[Planner_B.j_f].im *
                Planner_B.anorm;
              if (Planner_B.ai == 0.0) {
                Planner_B.ad22.re = Planner_B.ar / Planner_B.bscale;
                Planner_B.ad22.im = 0.0;
              } else if (Planner_B.ar == 0.0) {
                Planner_B.ad22.re = 0.0;
                Planner_B.ad22.im = Planner_B.ai / Planner_B.bscale;
              } else {
                Planner_B.ad22.re = Planner_B.ar / Planner_B.bscale;
                Planner_B.ad22.im = Planner_B.ai / Planner_B.bscale;
              }

              Planner_B.t1_re = (Planner_B.shift.re + Planner_B.ad22.re) * 0.5;
              Planner_B.t1_im = (Planner_B.shift.im + Planner_B.ad22.im) * 0.5;
              Planner_B.j_f = Planner_B.b_A_size_idx_0 * Planner_B.ilast +
                Planner_B.ilastm1;
              Planner_B.ar = Planner_B.b_A_data[Planner_B.j_f].re *
                Planner_B.anorm;
              Planner_B.ai = Planner_B.b_A_data[Planner_B.j_f].im *
                Planner_B.anorm;
              if (Planner_B.ai == 0.0) {
                Planner_B.temp = Planner_B.ar / Planner_B.bscale;
                Planner_B.temp2 = 0.0;
              } else if (Planner_B.ar == 0.0) {
                Planner_B.temp = 0.0;
                Planner_B.temp2 = Planner_B.ai / Planner_B.bscale;
              } else {
                Planner_B.temp = Planner_B.ar / Planner_B.bscale;
                Planner_B.temp2 = Planner_B.ai / Planner_B.bscale;
              }

              Planner_B.j_f = Planner_B.b_A_size_idx_0 * Planner_B.ilastm1 +
                Planner_B.ilast;
              Planner_B.ar = Planner_B.b_A_data[Planner_B.j_f].re *
                Planner_B.anorm;
              Planner_B.ai = Planner_B.b_A_data[Planner_B.j_f].im *
                Planner_B.anorm;
              if (Planner_B.ai == 0.0) {
                Planner_B.ar /= Planner_B.bscale;
                Planner_B.ai = 0.0;
              } else if (Planner_B.ar == 0.0) {
                Planner_B.ar = 0.0;
                Planner_B.ai /= Planner_B.bscale;
              } else {
                Planner_B.ar /= Planner_B.bscale;
                Planner_B.ai /= Planner_B.bscale;
              }

              Planner_B.shift_im = Planner_B.shift.re * Planner_B.ad22.im +
                Planner_B.shift.im * Planner_B.ad22.re;
              Planner_B.shift.re = ((Planner_B.t1_re * Planner_B.t1_re -
                Planner_B.t1_im * Planner_B.t1_im) + (Planner_B.temp *
                Planner_B.ar - Planner_B.temp2 * Planner_B.ai)) -
                (Planner_B.shift.re * Planner_B.ad22.re - Planner_B.shift.im *
                 Planner_B.ad22.im);
              Planner_B.shift_tmp = Planner_B.t1_re * Planner_B.t1_im;
              Planner_B.shift.im = ((Planner_B.shift_tmp + Planner_B.shift_tmp)
                                    + (Planner_B.temp * Planner_B.ai +
                Planner_B.temp2 * Planner_B.ar)) - Planner_B.shift_im;
              Planner_sqrt_p(&Planner_B.shift);
              if ((Planner_B.t1_re - Planner_B.ad22.re) * Planner_B.shift.re +
                  (Planner_B.t1_im - Planner_B.ad22.im) * Planner_B.shift.im <=
                  0.0) {
                Planner_B.shift.re += Planner_B.t1_re;
                Planner_B.shift.im += Planner_B.t1_im;
              } else {
                Planner_B.shift.re = Planner_B.t1_re - Planner_B.shift.re;
                Planner_B.shift.im = Planner_B.t1_im - Planner_B.shift.im;
              }
            } else {
              Planner_B.j_f = Planner_B.b_A_size_idx_0 * Planner_B.ilastm1 +
                Planner_B.ilast;
              Planner_B.ar = Planner_B.b_A_data[Planner_B.j_f].re *
                Planner_B.anorm;
              Planner_B.ai = Planner_B.b_A_data[Planner_B.j_f].im *
                Planner_B.anorm;
              if (Planner_B.ai == 0.0) {
                Planner_B.temp = Planner_B.ar / Planner_B.bscale;
                Planner_B.temp2 = 0.0;
              } else if (Planner_B.ar == 0.0) {
                Planner_B.temp = 0.0;
                Planner_B.temp2 = Planner_B.ai / Planner_B.bscale;
              } else {
                Planner_B.temp = Planner_B.ar / Planner_B.bscale;
                Planner_B.temp2 = Planner_B.ai / Planner_B.bscale;
              }

              Planner_B.eshift_re += Planner_B.temp;
              Planner_B.eshift_im += Planner_B.temp2;
              Planner_B.shift.re = Planner_B.eshift_re;
              Planner_B.shift.im = Planner_B.eshift_im;
            }

            Planner_B.j_f = Planner_B.ilastm1;
            Planner_B.jp1 = Planner_B.ilastm1 + 1;
            exitg2 = false;
            while ((!exitg2) && (Planner_B.j_f + 1 > Planner_B.ifirst)) {
              Planner_B.istart = Planner_B.j_f + 1;
              Planner_B.ctemp_tmp_tmp = Planner_B.b_A_size_idx_0 * Planner_B.j_f;
              Planner_B.ctemp_tmp = Planner_B.ctemp_tmp_tmp + Planner_B.j_f;
              Planner_B.ctemp.re = Planner_B.b_A_data[Planner_B.ctemp_tmp].re *
                Planner_B.anorm - Planner_B.shift.re * Planner_B.bscale;
              Planner_B.ctemp.im = Planner_B.b_A_data[Planner_B.ctemp_tmp].im *
                Planner_B.anorm - Planner_B.shift.im * Planner_B.bscale;
              Planner_B.temp = fabs(Planner_B.ctemp.re) + fabs
                (Planner_B.ctemp.im);
              Planner_B.jp1 += Planner_B.ctemp_tmp_tmp;
              Planner_B.temp2 = (fabs(Planner_B.b_A_data[Planner_B.jp1].re) +
                                 fabs(Planner_B.b_A_data[Planner_B.jp1].im)) *
                Planner_B.anorm;
              Planner_B.t1_re = Planner_B.temp;
              if (Planner_B.temp2 > Planner_B.temp) {
                Planner_B.t1_re = Planner_B.temp2;
              }

              if ((Planner_B.t1_re < 1.0) && (Planner_B.t1_re != 0.0)) {
                Planner_B.temp /= Planner_B.t1_re;
                Planner_B.temp2 /= Planner_B.t1_re;
              }

              Planner_B.jp1 = (Planner_B.j_f - 1) * Planner_B.b_A_size_idx_0 +
                Planner_B.j_f;
              if ((fabs(Planner_B.b_A_data[Planner_B.jp1].re) + fabs
                   (Planner_B.b_A_data[Planner_B.jp1].im)) * Planner_B.temp2 <=
                  Planner_B.temp * Planner_B.b_atol) {
                Planner_B.goto90 = true;
                exitg2 = true;
              } else {
                Planner_B.jp1 = Planner_B.j_f;
                Planner_B.j_f--;
              }
            }

            if (!Planner_B.goto90) {
              Planner_B.istart = Planner_B.ifirst;
              Planner_B.ctemp_tmp = ((Planner_B.ifirst - 1) *
                Planner_B.b_A_size_idx_0 + Planner_B.ifirst) - 1;
              Planner_B.ctemp.re = Planner_B.b_A_data[Planner_B.ctemp_tmp].re *
                Planner_B.anorm - Planner_B.shift.re * Planner_B.bscale;
              Planner_B.ctemp.im = Planner_B.b_A_data[Planner_B.ctemp_tmp].im *
                Planner_B.anorm - Planner_B.shift.im * Planner_B.bscale;
            }

            Planner_B.goto90 = false;
            Planner_B.j_f = (Planner_B.istart - 1) * Planner_B.b_A_size_idx_0 +
              Planner_B.istart;
            Planner_B.ascale.re = Planner_B.b_A_data[Planner_B.j_f].re *
              Planner_B.anorm;
            Planner_B.ascale.im = Planner_B.b_A_data[Planner_B.j_f].im *
              Planner_B.anorm;
            Planner_xzlartg_n(Planner_B.ctemp, Planner_B.ascale, &Planner_B.temp,
                              &Planner_B.ad22);
            Planner_B.j_f = Planner_B.istart;
            Planner_B.jp1 = Planner_B.istart - 2;
            while (Planner_B.j_f < Planner_B.ilast + 1) {
              if (Planner_B.j_f > Planner_B.istart) {
                Planner_xzlartg(Planner_B.b_A_data[(Planner_B.j_f +
                  Planner_B.b_A_size_idx_0 * Planner_B.jp1) - 1],
                                Planner_B.b_A_data[Planner_B.j_f +
                                Planner_B.b_A_size_idx_0 * Planner_B.jp1],
                                &Planner_B.temp, &Planner_B.ad22,
                                &Planner_B.b_A_data[(Planner_B.j_f +
                  Planner_B.b_A_size_idx_0 * Planner_B.jp1) - 1]);
                Planner_B.jp1 = Planner_B.j_f + Planner_B.b_A_size_idx_0 *
                  Planner_B.jp1;
                Planner_B.b_A_data[Planner_B.jp1].re = 0.0;
                Planner_B.b_A_data[Planner_B.jp1].im = 0.0;
              }

              Planner_B.ctemp_tmp = Planner_B.j_f - 1;
              while (Planner_B.ctemp_tmp + 1 <= Planner_B.ilastm) {
                Planner_B.jp1 = Planner_B.b_A_size_idx_0 * Planner_B.ctemp_tmp +
                  Planner_B.j_f;
                Planner_B.ctemp_tmp_tmp = Planner_B.jp1 - 1;
                Planner_B.shift.re = Planner_B.b_A_data[Planner_B.ctemp_tmp_tmp]
                  .re * Planner_B.temp + (Planner_B.b_A_data[Planner_B.jp1].re *
                  Planner_B.ad22.re - Planner_B.b_A_data[Planner_B.jp1].im *
                  Planner_B.ad22.im);
                Planner_B.shift.im = Planner_B.b_A_data[Planner_B.ctemp_tmp_tmp]
                  .im * Planner_B.temp + (Planner_B.b_A_data[Planner_B.jp1].im *
                  Planner_B.ad22.re + Planner_B.b_A_data[Planner_B.jp1].re *
                  Planner_B.ad22.im);
                Planner_B.temp2 = Planner_B.b_A_data[Planner_B.ctemp_tmp_tmp].re;
                Planner_B.b_A_data[Planner_B.jp1].re =
                  Planner_B.b_A_data[Planner_B.jp1].re * Planner_B.temp -
                  (Planner_B.b_A_data[Planner_B.ctemp_tmp_tmp].re *
                   Planner_B.ad22.re +
                   Planner_B.b_A_data[Planner_B.ctemp_tmp_tmp].im *
                   Planner_B.ad22.im);
                Planner_B.b_A_data[Planner_B.jp1].im =
                  Planner_B.b_A_data[Planner_B.jp1].im * Planner_B.temp -
                  (Planner_B.b_A_data[Planner_B.ctemp_tmp_tmp].im *
                   Planner_B.ad22.re - Planner_B.ad22.im * Planner_B.temp2);
                Planner_B.b_A_data[Planner_B.ctemp_tmp_tmp] = Planner_B.shift;
                Planner_B.ctemp_tmp++;
              }

              Planner_B.ad22.re = -Planner_B.ad22.re;
              Planner_B.ad22.im = -Planner_B.ad22.im;
              Planner_B.ctemp_tmp = Planner_B.j_f;
              if (Planner_B.ilast + 1 < Planner_B.j_f + 2) {
                Planner_B.ctemp_tmp = Planner_B.ilast - 1;
              }

              Planner_B.i_i = Planner_B.ifirst - 1;
              while (Planner_B.i_i + 1 <= Planner_B.ctemp_tmp + 2) {
                Planner_B.jp1 = (Planner_B.j_f - 1) * Planner_B.b_A_size_idx_0 +
                  Planner_B.i_i;
                Planner_B.ctemp_tmp_tmp = Planner_B.b_A_size_idx_0 *
                  Planner_B.j_f + Planner_B.i_i;
                Planner_B.shift.re = (Planner_B.b_A_data[Planner_B.jp1].re *
                                      Planner_B.ad22.re -
                                      Planner_B.b_A_data[Planner_B.jp1].im *
                                      Planner_B.ad22.im) +
                  Planner_B.b_A_data[Planner_B.ctemp_tmp_tmp].re *
                  Planner_B.temp;
                Planner_B.shift.im = (Planner_B.b_A_data[Planner_B.jp1].im *
                                      Planner_B.ad22.re +
                                      Planner_B.b_A_data[Planner_B.jp1].re *
                                      Planner_B.ad22.im) +
                  Planner_B.b_A_data[Planner_B.ctemp_tmp_tmp].im *
                  Planner_B.temp;
                Planner_B.temp2 = Planner_B.b_A_data[Planner_B.ctemp_tmp_tmp].re;
                Planner_B.b_A_data[Planner_B.jp1].re =
                  Planner_B.b_A_data[Planner_B.jp1].re * Planner_B.temp -
                  (Planner_B.b_A_data[Planner_B.ctemp_tmp_tmp].re *
                   Planner_B.ad22.re +
                   Planner_B.b_A_data[Planner_B.ctemp_tmp_tmp].im *
                   Planner_B.ad22.im);
                Planner_B.b_A_data[Planner_B.jp1].im =
                  Planner_B.b_A_data[Planner_B.jp1].im * Planner_B.temp -
                  (Planner_B.b_A_data[Planner_B.ctemp_tmp_tmp].im *
                   Planner_B.ad22.re - Planner_B.ad22.im * Planner_B.temp2);
                Planner_B.b_A_data[Planner_B.ctemp_tmp_tmp] = Planner_B.shift;
                Planner_B.i_i++;
              }

              Planner_B.jp1 = Planner_B.j_f - 1;
              Planner_B.j_f++;
            }
          }

          Planner_B.jiter++;
        }
      } else {
        guard2 = true;
        exitg1 = 1;
      }
    } while (exitg1 == 0);
  } else {
    guard1 = true;
  }

  if (guard2) {
    if (Planner_B.failed) {
      *info = Planner_B.ilast + 1;
      Planner_B.b_A_size_idx_0 = 0;
      while (Planner_B.b_A_size_idx_0 <= Planner_B.ilast) {
        alpha1_data[Planner_B.b_A_size_idx_0].re = (rtNaN);
        alpha1_data[Planner_B.b_A_size_idx_0].im = 0.0;
        beta1_data[Planner_B.b_A_size_idx_0].re = (rtNaN);
        beta1_data[Planner_B.b_A_size_idx_0].im = 0.0;
        Planner_B.b_A_size_idx_0++;
      }
    } else {
      guard1 = true;
    }
  }

  if (guard1) {
    Planner_B.ilast = 0;
    while (Planner_B.ilast <= ilo - 2) {
      alpha1_data[Planner_B.ilast] = Planner_B.b_A_data[Planner_B.b_A_size_idx_0
        * Planner_B.ilast + Planner_B.ilast];
      Planner_B.ilast++;
    }
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_xzlascl_m(real_T cfrom, real_T cto, creal_T
  A_data[], const int32_T *A_size)
{
  real_T cfromc;
  real_T ctoc;
  boolean_T notdone;
  real_T cfrom1;
  real_T cto1;
  real_T mul;
  int32_T i;
  int32_T loop_ub;
  cfromc = cfrom;
  ctoc = cto;
  notdone = true;
  while (notdone) {
    cfrom1 = cfromc * 2.0041683600089728E-292;
    cto1 = ctoc / 4.9896007738368E+291;
    if ((fabs(cfrom1) > fabs(ctoc)) && (ctoc != 0.0)) {
      mul = 2.0041683600089728E-292;
      cfromc = cfrom1;
    } else if (fabs(cto1) > fabs(cfromc)) {
      mul = 4.9896007738368E+291;
      ctoc = cto1;
    } else {
      mul = ctoc / cfromc;
      notdone = false;
    }

    loop_ub = *A_size;
    for (i = 0; i < loop_ub; i++) {
      A_data[i].re *= mul;
      A_data[i].im *= mul;
    }
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_xzgeev(const real_T A_data[], const int32_T
  A_size[2], int32_T *info, creal_T alpha1_data[], int32_T *alpha1_size, creal_T
  beta1_data[], int32_T *beta1_size)
{
  Planner_B.At_size[0] = A_size[0];
  Planner_B.At_size[1] = A_size[1];
  Planner_B.loop_ub_pt = A_size[0] * A_size[1] - 1;
  for (Planner_B.ilo = 0; Planner_B.ilo <= Planner_B.loop_ub_pt; Planner_B.ilo++)
  {
    Planner_B.At_data[Planner_B.ilo].re = A_data[Planner_B.ilo];
    Planner_B.At_data[Planner_B.ilo].im = 0.0;
  }

  *info = 0;
  Planner_B.anrm = Planner_xzlangeM(Planner_B.At_data, Planner_B.At_size);
  if (!Planner_isfinite(Planner_B.anrm)) {
    *alpha1_size = A_size[0];
    Planner_B.loop_ub_pt = A_size[0];
    for (Planner_B.ilo = 0; Planner_B.ilo < Planner_B.loop_ub_pt; Planner_B.ilo
         ++) {
      alpha1_data[Planner_B.ilo].re = (rtNaN);
      alpha1_data[Planner_B.ilo].im = 0.0;
    }

    *beta1_size = A_size[0];
    Planner_B.loop_ub_pt = A_size[0];
    for (Planner_B.ilo = 0; Planner_B.ilo < Planner_B.loop_ub_pt; Planner_B.ilo
         ++) {
      beta1_data[Planner_B.ilo].re = (rtNaN);
      beta1_data[Planner_B.ilo].im = 0.0;
    }
  } else {
    Planner_B.ilascl = false;
    Planner_B.anrmto = Planner_B.anrm;
    if ((Planner_B.anrm > 0.0) && (Planner_B.anrm < 6.7178761075670888E-139)) {
      Planner_B.anrmto = 6.7178761075670888E-139;
      Planner_B.ilascl = true;
      Planner_xzlascl(Planner_B.anrm, Planner_B.anrmto, Planner_B.At_data,
                      Planner_B.At_size);
    } else {
      if (Planner_B.anrm > 1.4885657073574029E+138) {
        Planner_B.anrmto = 1.4885657073574029E+138;
        Planner_B.ilascl = true;
        Planner_xzlascl(Planner_B.anrm, Planner_B.anrmto, Planner_B.At_data,
                        Planner_B.At_size);
      }
    }

    Planner_xzggbal(Planner_B.At_data, Planner_B.At_size, &Planner_B.ilo,
                    &Planner_B.loop_ub_pt, Planner_B.rscale_data,
                    &Planner_B.rscale_size);
    Planner_xzgghrd(Planner_B.ilo, Planner_B.loop_ub_pt, Planner_B.At_data,
                    Planner_B.At_size);
    Planner_xzhgeqz(Planner_B.At_data, Planner_B.At_size, Planner_B.ilo,
                    Planner_B.loop_ub_pt, info, alpha1_data, alpha1_size,
                    beta1_data, beta1_size);
    if ((*info == 0) && Planner_B.ilascl) {
      Planner_xzlascl_m(Planner_B.anrmto, Planner_B.anrm, alpha1_data,
                        alpha1_size);
    }
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
real_T PlannerModelClass::Planner_xnrm2(int32_T n, const real_T x_data[],
  int32_T ix0)
{
  real_T y;
  y = 0.0;
  if (n >= 1) {
    if (n == 1) {
      y = fabs(x_data[ix0 - 1]);
    } else {
      Planner_B.scale = 3.3121686421112381E-170;
      Planner_B.kend = (ix0 + n) - 1;
      Planner_B.k_pe = ix0;
      while (Planner_B.k_pe <= Planner_B.kend) {
        Planner_B.absxk = fabs(x_data[Planner_B.k_pe - 1]);
        if (Planner_B.absxk > Planner_B.scale) {
          Planner_B.t = Planner_B.scale / Planner_B.absxk;
          y = y * Planner_B.t * Planner_B.t + 1.0;
          Planner_B.scale = Planner_B.absxk;
        } else {
          Planner_B.t = Planner_B.absxk / Planner_B.scale;
          y += Planner_B.t * Planner_B.t;
        }

        Planner_B.k_pe++;
      }

      y = Planner_B.scale * sqrt(y);
    }
  }

  return y;
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
real_T PlannerModelClass::Planner_xzlarfg(int32_T n, real_T *alpha1, real_T
  x_data[], int32_T ix0)
{
  real_T tau;
  tau = 0.0;
  if (n > 0) {
    Planner_B.xnorm = Planner_xnrm2(n - 1, x_data, ix0);
    if (Planner_B.xnorm != 0.0) {
      Planner_B.xnorm = Planner_rt_hypotd_snf(*alpha1, Planner_B.xnorm);
      if (*alpha1 >= 0.0) {
        Planner_B.xnorm = -Planner_B.xnorm;
      }

      if (fabs(Planner_B.xnorm) < 1.0020841800044864E-292) {
        Planner_B.knt = -1;
        Planner_B.b_k_n = (ix0 + n) - 2;
        do {
          Planner_B.knt++;
          Planner_B.c_k_l = ix0;
          while (Planner_B.c_k_l <= Planner_B.b_k_n) {
            x_data[Planner_B.c_k_l - 1] *= 9.9792015476736E+291;
            Planner_B.c_k_l++;
          }

          Planner_B.xnorm *= 9.9792015476736E+291;
          *alpha1 *= 9.9792015476736E+291;
        } while (!(fabs(Planner_B.xnorm) >= 1.0020841800044864E-292));

        Planner_B.xnorm = Planner_rt_hypotd_snf(*alpha1, Planner_xnrm2(n - 1,
          x_data, ix0));
        if (*alpha1 >= 0.0) {
          Planner_B.xnorm = -Planner_B.xnorm;
        }

        tau = (Planner_B.xnorm - *alpha1) / Planner_B.xnorm;
        *alpha1 = 1.0 / (*alpha1 - Planner_B.xnorm);
        Planner_B.c_k_l = ix0;
        while (Planner_B.c_k_l <= Planner_B.b_k_n) {
          x_data[Planner_B.c_k_l - 1] *= *alpha1;
          Planner_B.c_k_l++;
        }

        Planner_B.b_k_n = 0;
        while (Planner_B.b_k_n <= Planner_B.knt) {
          Planner_B.xnorm *= 1.0020841800044864E-292;
          Planner_B.b_k_n++;
        }

        *alpha1 = Planner_B.xnorm;
      } else {
        tau = (Planner_B.xnorm - *alpha1) / Planner_B.xnorm;
        *alpha1 = 1.0 / (*alpha1 - Planner_B.xnorm);
        Planner_B.knt = (ix0 + n) - 2;
        Planner_B.b_k_n = ix0;
        while (Planner_B.b_k_n <= Planner_B.knt) {
          x_data[Planner_B.b_k_n - 1] *= *alpha1;
          Planner_B.b_k_n++;
        }

        *alpha1 = Planner_B.xnorm;
      }
    }
  }

  return tau;
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
int32_T PlannerModelClass::Planner_ilazlr(int32_T m, int32_T n, const real_T
  A_data[], int32_T ia0, int32_T lda)
{
  int32_T i;
  int32_T rowleft;
  int32_T rowright;
  int32_T exitg1;
  boolean_T exitg2;
  i = m;
  exitg2 = false;
  while ((!exitg2) && (i > 0)) {
    rowleft = (ia0 + i) - 1;
    rowright = (n - 1) * lda + rowleft;
    do {
      exitg1 = 0;
      if (((lda > 0) && (rowleft <= rowright)) || ((lda < 0) && (rowleft >=
            rowright))) {
        if (A_data[rowleft - 1] != 0.0) {
          exitg1 = 1;
        } else {
          rowleft += lda;
        }
      } else {
        i--;
        exitg1 = 2;
      }
    } while (exitg1 == 0);

    if (exitg1 == 1) {
      exitg2 = true;
    }
  }

  return i;
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_xgemv_h(int32_T m, int32_T n, const real_T
  A_data[], int32_T ia0, int32_T lda, const real_T x_data[], int32_T ix0, real_T
  y_data[])
{
  int32_T iy;
  int32_T ix;
  int32_T b;
  int32_T iac;
  int32_T c;
  int32_T ia;
  if (m != 0) {
    for (ix = 0; ix < m; ix++) {
      y_data[ix] = 0.0;
    }

    ix = ix0;
    b = (n - 1) * lda + ia0;
    iac = ia0;
    while (((lda > 0) && (iac <= b)) || ((lda < 0) && (iac >= b))) {
      iy = 0;
      c = (iac + m) - 1;
      for (ia = iac; ia <= c; ia++) {
        y_data[iy] += A_data[ia - 1] * x_data[ix - 1];
        iy++;
      }

      ix++;
      iac += lda;
    }
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_xgerc_l(int32_T m, int32_T n, real_T alpha1,
  const real_T x_data[], int32_T iy0, real_T A_data[], int32_T ia0, int32_T lda)
{
  int32_T jA;
  int32_T jy;
  real_T temp;
  int32_T ix;
  int32_T j;
  int32_T b;
  int32_T ijA;
  if (!(alpha1 == 0.0)) {
    jA = ia0 - 1;
    jy = iy0 - 1;
    for (j = 0; j < n; j++) {
      if (A_data[jy] != 0.0) {
        temp = A_data[jy] * alpha1;
        ix = 0;
        b = m + jA;
        for (ijA = jA; ijA < b; ijA++) {
          A_data[ijA] += x_data[ix] * temp;
          ix++;
        }
      }

      jy++;
      jA += lda;
    }
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_xzlarf_b(int32_T m, int32_T n, int32_T iv0,
  real_T tau, real_T C_data[], int32_T ic0, int32_T ldc, real_T work_data[])
{
  int32_T lastv;
  int32_T lastc;
  if (tau != 0.0) {
    lastv = n;
    lastc = iv0 + n;
    while ((lastv > 0) && (C_data[lastc - 2] == 0.0)) {
      lastv--;
      lastc--;
    }

    lastc = Planner_ilazlr(m, lastv, C_data, ic0, ldc);
  } else {
    lastv = 0;
    lastc = 0;
  }

  if (lastv > 0) {
    Planner_xgemv_h(lastc, lastv, C_data, ic0, ldc, C_data, iv0, work_data);
    Planner_xgerc_l(lastc, lastv, -tau, work_data, iv0, C_data, ic0, ldc);
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
int32_T PlannerModelClass::Planner_ilazlc(int32_T m, int32_T n, const real_T
  A_data[], int32_T ia0, int32_T lda)
{
  int32_T j;
  int32_T coltop;
  int32_T ia;
  int32_T exitg1;
  boolean_T exitg2;
  j = n;
  exitg2 = false;
  while ((!exitg2) && (j > 0)) {
    coltop = (j - 1) * lda + ia0;
    ia = coltop;
    do {
      exitg1 = 0;
      if (ia <= (coltop + m) - 1) {
        if (A_data[ia - 1] != 0.0) {
          exitg1 = 1;
        } else {
          ia++;
        }
      } else {
        j--;
        exitg1 = 2;
      }
    } while (exitg1 == 0);

    if (exitg1 == 1) {
      exitg2 = true;
    }
  }

  return j;
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_xgemv_h0(int32_T m, int32_T n, const real_T
  A_data[], int32_T ia0, int32_T lda, const real_T x_data[], int32_T ix0, real_T
  y_data[])
{
  int32_T ix;
  real_T c;
  int32_T b_iy;
  int32_T b;
  int32_T iac;
  int32_T d;
  int32_T ia;
  if (n != 0) {
    for (b_iy = 0; b_iy < n; b_iy++) {
      y_data[b_iy] = 0.0;
    }

    b_iy = 0;
    b = (n - 1) * lda + ia0;
    iac = ia0;
    while (((lda > 0) && (iac <= b)) || ((lda < 0) && (iac >= b))) {
      ix = ix0;
      c = 0.0;
      d = (iac + m) - 1;
      for (ia = iac; ia <= d; ia++) {
        c += A_data[ia - 1] * x_data[ix - 1];
        ix++;
      }

      y_data[b_iy] += c;
      b_iy++;
      iac += lda;
    }
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_xgerc(int32_T m, int32_T n, real_T alpha1,
  int32_T ix0, const real_T y_data[], real_T A_data[], int32_T ia0, int32_T lda)
{
  int32_T jA;
  int32_T jy;
  real_T temp;
  int32_T ix;
  int32_T j;
  int32_T b;
  int32_T ijA;
  if (!(alpha1 == 0.0)) {
    jA = ia0 - 1;
    jy = 0;
    for (j = 0; j < n; j++) {
      if (y_data[jy] != 0.0) {
        temp = y_data[jy] * alpha1;
        ix = ix0;
        b = m + jA;
        for (ijA = jA; ijA < b; ijA++) {
          A_data[ijA] += A_data[ix - 1] * temp;
          ix++;
        }
      }

      jy++;
      jA += lda;
    }
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_xzlarf_bg(int32_T m, int32_T n, int32_T iv0,
  real_T tau, real_T C_data[], int32_T ic0, int32_T ldc, real_T work_data[])
{
  int32_T lastv;
  int32_T lastc;
  if (tau != 0.0) {
    lastv = m;
    lastc = iv0 + m;
    while ((lastv > 0) && (C_data[lastc - 2] == 0.0)) {
      lastv--;
      lastc--;
    }

    lastc = Planner_ilazlc(lastv, n, C_data, ic0, ldc);
  } else {
    lastv = 0;
    lastc = 0;
  }

  if (lastv > 0) {
    Planner_xgemv_h0(lastv, lastc, C_data, ic0, ldc, C_data, iv0, work_data);
    Planner_xgerc(lastv, lastc, -tau, iv0, work_data, C_data, ic0, ldc);
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_xgehrd(real_T a_data[], const int32_T a_size[2])
{
  Planner_B.n_ms = a_size[0];
  Planner_B.c_idx_0 = static_cast<int8_T>(a_size[0]);
  Planner_B.loop_ub_o3 = Planner_B.c_idx_0;
  if (0 <= Planner_B.loop_ub_o3 - 1) {
    memset(&Planner_B.work_data[0], 0, Planner_B.loop_ub_o3 * sizeof(real_T));
  }

  Planner_B.loop_ub_o3 = 1;
  while (Planner_B.loop_ub_o3 - 1 <= Planner_B.n_ms - 2) {
    Planner_B.im1n = (Planner_B.loop_ub_o3 - 1) * Planner_B.n_ms + 1;
    Planner_B.in = Planner_B.loop_ub_o3 * Planner_B.n_ms + 1;
    Planner_B.alpha1_tmp = (Planner_B.loop_ub_o3 - 1) * a_size[0] +
      Planner_B.loop_ub_o3;
    Planner_B.alpha1 = a_data[Planner_B.alpha1_tmp];
    Planner_B.u0 = Planner_B.loop_ub_o3 + 2;
    if (Planner_B.u0 >= Planner_B.n_ms) {
      Planner_B.u0 = Planner_B.n_ms;
    }

    Planner_B.tau_data[Planner_B.loop_ub_o3 - 1] = Planner_xzlarfg
      (Planner_B.n_ms - Planner_B.loop_ub_o3, &Planner_B.alpha1, a_data,
       (Planner_B.loop_ub_o3 - 1) * Planner_B.n_ms + Planner_B.u0);
    a_data[Planner_B.alpha1_tmp] = 1.0;
    Planner_xzlarf_b(Planner_B.n_ms, Planner_B.n_ms - Planner_B.loop_ub_o3,
                     Planner_B.loop_ub_o3 + Planner_B.im1n,
                     Planner_B.tau_data[Planner_B.loop_ub_o3 - 1], a_data,
                     Planner_B.in, Planner_B.n_ms, Planner_B.work_data);
    Planner_xzlarf_bg(Planner_B.n_ms - Planner_B.loop_ub_o3, Planner_B.n_ms -
                      Planner_B.loop_ub_o3, Planner_B.loop_ub_o3 +
                      Planner_B.im1n, Planner_B.tau_data[Planner_B.loop_ub_o3 -
                      1], a_data, Planner_B.loop_ub_o3 + Planner_B.in,
                      Planner_B.n_ms, Planner_B.work_data);
    a_data[Planner_B.alpha1_tmp] = Planner_B.alpha1;
    Planner_B.loop_ub_o3++;
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
real_T PlannerModelClass::Planner_xnrm2_kd(int32_T n, const real_T x[3])
{
  real_T y;
  real_T scale;
  real_T absxk;
  real_T t;
  y = 0.0;
  if (n >= 1) {
    if (n == 1) {
      y = fabs(x[1]);
    } else {
      scale = 3.3121686421112381E-170;
      absxk = fabs(x[1]);
      if (absxk > 3.3121686421112381E-170) {
        y = 1.0;
        scale = absxk;
      } else {
        t = absxk / 3.3121686421112381E-170;
        y = t * t;
      }

      absxk = fabs(x[2]);
      if (absxk > scale) {
        t = scale / absxk;
        y = y * t * t + 1.0;
        scale = absxk;
      } else {
        t = absxk / scale;
        y += t * t;
      }

      y = scale * sqrt(y);
    }
  }

  return y;
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
real_T PlannerModelClass::Planner_xzlarfg_c(int32_T n, real_T *alpha1, real_T x
  [3])
{
  real_T tau;
  real_T xnorm;
  int32_T knt;
  int32_T c_k;
  tau = 0.0;
  if (n > 0) {
    xnorm = Planner_xnrm2_kd(n - 1, x);
    if (xnorm != 0.0) {
      xnorm = Planner_rt_hypotd_snf(*alpha1, xnorm);
      if (*alpha1 >= 0.0) {
        xnorm = -xnorm;
      }

      if (fabs(xnorm) < 1.0020841800044864E-292) {
        knt = -1;
        do {
          knt++;
          for (c_k = 1; c_k < n; c_k++) {
            x[c_k] *= 9.9792015476736E+291;
          }

          xnorm *= 9.9792015476736E+291;
          *alpha1 *= 9.9792015476736E+291;
        } while (!(fabs(xnorm) >= 1.0020841800044864E-292));

        xnorm = Planner_rt_hypotd_snf(*alpha1, Planner_xnrm2_kd(n - 1, x));
        if (*alpha1 >= 0.0) {
          xnorm = -xnorm;
        }

        tau = (xnorm - *alpha1) / xnorm;
        *alpha1 = 1.0 / (*alpha1 - xnorm);
        for (c_k = 1; c_k < n; c_k++) {
          x[c_k] *= *alpha1;
        }

        for (c_k = 0; c_k <= knt; c_k++) {
          xnorm *= 1.0020841800044864E-292;
        }

        *alpha1 = xnorm;
      } else {
        tau = (xnorm - *alpha1) / xnorm;
        *alpha1 = 1.0 / (*alpha1 - xnorm);
        for (knt = 1; knt < n; knt++) {
          x[knt] *= *alpha1;
        }

        *alpha1 = xnorm;
      }
    }
  }

  return tau;
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_xdlanv2(real_T *a, real_T *b, real_T *c, real_T *
  d, real_T *rt1r, real_T *rt1i, real_T *rt2r, real_T *rt2i, real_T *cs, real_T *
  sn)
{
  if (*c == 0.0) {
    *cs = 1.0;
    *sn = 0.0;
  } else if (*b == 0.0) {
    *cs = 0.0;
    *sn = 1.0;
    Planner_B.bcmax = *d;
    *d = *a;
    *a = Planner_B.bcmax;
    *b = -*c;
    *c = 0.0;
  } else {
    Planner_B.tau = *a - *d;
    if ((Planner_B.tau == 0.0) && ((*b < 0.0) != (*c < 0.0))) {
      *cs = 1.0;
      *sn = 0.0;
    } else {
      Planner_B.p = 0.5 * Planner_B.tau;
      Planner_B.bcmis = fabs(*b);
      Planner_B.z_p = fabs(*c);
      Planner_B.b_jp = rtIsNaN(Planner_B.z_p);
      if ((Planner_B.bcmis > Planner_B.z_p) || Planner_B.b_jp) {
        Planner_B.bcmax = Planner_B.bcmis;
      } else {
        Planner_B.bcmax = Planner_B.z_p;
      }

      if ((Planner_B.bcmis < Planner_B.z_p) || Planner_B.b_jp) {
        Planner_B.z_p = Planner_B.bcmis;
      }

      if (!(*b < 0.0)) {
        Planner_B.b_m = 1;
      } else {
        Planner_B.b_m = -1;
      }

      if (!(*c < 0.0)) {
        Planner_B.c_j = 1;
      } else {
        Planner_B.c_j = -1;
      }

      Planner_B.bcmis = Planner_B.z_p * static_cast<real_T>(Planner_B.b_m) *
        static_cast<real_T>(Planner_B.c_j);
      Planner_B.scale_c = fabs(Planner_B.p);
      if ((!(Planner_B.scale_c > Planner_B.bcmax)) && (!rtIsNaN(Planner_B.bcmax)))
      {
        Planner_B.scale_c = Planner_B.bcmax;
      }

      Planner_B.z_p = Planner_B.p / Planner_B.scale_c * Planner_B.p +
        Planner_B.bcmax / Planner_B.scale_c * Planner_B.bcmis;
      if (Planner_B.z_p >= 8.8817841970012523E-16) {
        if (!(Planner_B.p < 0.0)) {
          Planner_B.tau = sqrt(Planner_B.scale_c) * sqrt(Planner_B.z_p);
        } else {
          Planner_B.tau = -(sqrt(Planner_B.scale_c) * sqrt(Planner_B.z_p));
        }

        Planner_B.z_p = Planner_B.p + Planner_B.tau;
        *a = *d + Planner_B.z_p;
        *d -= Planner_B.bcmax / Planner_B.z_p * Planner_B.bcmis;
        Planner_B.tau = Planner_rt_hypotd_snf(*c, Planner_B.z_p);
        *cs = Planner_B.z_p / Planner_B.tau;
        *sn = *c / Planner_B.tau;
        *b -= *c;
        *c = 0.0;
      } else {
        Planner_B.bcmax = *b + *c;
        Planner_B.tau = Planner_rt_hypotd_snf(Planner_B.bcmax, Planner_B.tau);
        *cs = sqrt((fabs(Planner_B.bcmax) / Planner_B.tau + 1.0) * 0.5);
        if (!(Planner_B.bcmax < 0.0)) {
          Planner_B.b_m = 1;
        } else {
          Planner_B.b_m = -1;
        }

        *sn = -(Planner_B.p / (Planner_B.tau * *cs)) * static_cast<real_T>
          (Planner_B.b_m);
        Planner_B.p = *a * *cs + *b * *sn;
        Planner_B.tau = -*a * *sn + *b * *cs;
        Planner_B.bcmax = *c * *cs + *d * *sn;
        Planner_B.bcmis = -*c * *sn + *d * *cs;
        *b = Planner_B.tau * *cs + Planner_B.bcmis * *sn;
        *c = -Planner_B.p * *sn + Planner_B.bcmax * *cs;
        Planner_B.bcmax = ((Planner_B.p * *cs + Planner_B.bcmax * *sn) +
                           (-Planner_B.tau * *sn + Planner_B.bcmis * *cs)) * 0.5;
        *a = Planner_B.bcmax;
        *d = Planner_B.bcmax;
        if (*c != 0.0) {
          if (*b != 0.0) {
            if ((*b < 0.0) == (*c < 0.0)) {
              Planner_B.z_p = sqrt(fabs(*b));
              Planner_B.bcmis = sqrt(fabs(*c));
              if (!(*c < 0.0)) {
                Planner_B.p = Planner_B.z_p * Planner_B.bcmis;
              } else {
                Planner_B.p = -(Planner_B.z_p * Planner_B.bcmis);
              }

              Planner_B.tau = 1.0 / sqrt(fabs(*b + *c));
              *a = Planner_B.bcmax + Planner_B.p;
              *d = Planner_B.bcmax - Planner_B.p;
              *b -= *c;
              *c = 0.0;
              Planner_B.p = Planner_B.z_p * Planner_B.tau;
              Planner_B.tau *= Planner_B.bcmis;
              Planner_B.bcmax = *cs * Planner_B.p - *sn * Planner_B.tau;
              *sn = *cs * Planner_B.tau + *sn * Planner_B.p;
              *cs = Planner_B.bcmax;
            }
          } else {
            *b = -*c;
            *c = 0.0;
            Planner_B.bcmax = *cs;
            *cs = -*sn;
            *sn = Planner_B.bcmax;
          }
        }
      }
    }
  }

  *rt1r = *a;
  *rt2r = *d;
  if (*c == 0.0) {
    *rt1i = 0.0;
    *rt2i = 0.0;
  } else {
    *rt1i = sqrt(fabs(*b)) * sqrt(fabs(*c));
    *rt2i = -*rt1i;
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_xrot(int32_T n, real_T x_data[], int32_T ix0,
  int32_T incx, int32_T iy0, int32_T incy, real_T c, real_T s)
{
  int32_T ix;
  int32_T iy;
  real_T temp;
  int32_T k;
  if (n >= 1) {
    ix = ix0 - 1;
    iy = iy0 - 1;
    for (k = 0; k < n; k++) {
      temp = c * x_data[ix] + s * x_data[iy];
      x_data[iy] = c * x_data[iy] - s * x_data[ix];
      x_data[ix] = temp;
      iy += incx;
      ix += incy;
    }
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_xrot_o(int32_T n, real_T x_data[], int32_T ix0,
  int32_T iy0, real_T c, real_T s)
{
  int32_T ix;
  int32_T iy;
  real_T temp;
  int32_T k;
  if (n >= 1) {
    ix = ix0 - 1;
    iy = iy0 - 1;
    for (k = 0; k < n; k++) {
      temp = c * x_data[ix] + s * x_data[iy];
      x_data[iy] = c * x_data[iy] - s * x_data[ix];
      x_data[ix] = temp;
      iy++;
      ix++;
    }
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
int32_T PlannerModelClass::Planner_eml_dlahqr(real_T h_data[], const int32_T
  h_size[2])
{
  int32_T info;
  boolean_T exitg1;
  boolean_T exitg2;
  boolean_T exitg3;
  Planner_B.n_i = h_size[0];
  Planner_B.ldh = h_size[0];
  info = 0;
  if (1 != h_size[0]) {
    Planner_B.v[0] = 0.0;
    Planner_B.v[1] = 0.0;
    Planner_B.v[2] = 0.0;
    Planner_B.itmax = 0;
    while (Planner_B.itmax <= Planner_B.n_i - 4) {
      Planner_B.hoffset = Planner_B.itmax + h_size[0] * Planner_B.itmax;
      h_data[Planner_B.hoffset + 2] = 0.0;
      h_data[Planner_B.hoffset + 3] = 0.0;
      Planner_B.itmax++;
    }

    if (1 <= h_size[0] - 2) {
      h_data[(h_size[0] + h_size[0] * (h_size[0] - 3)) - 1] = 0.0;
    }

    if (10.0 > h_size[0]) {
      Planner_B.htmp2 = 10.0;
    } else {
      Planner_B.htmp2 = h_size[0];
    }

    Planner_B.itmax = 30 * static_cast<int32_T>(Planner_B.htmp2);
    Planner_B.SMLNUM = static_cast<real_T>(h_size[0]) / 2.2204460492503131E-16 *
      2.2250738585072014E-308;
    Planner_B.i_m = h_size[0] - 1;
    exitg1 = false;
    while ((!exitg1) && (Planner_B.i_m + 1 >= 1)) {
      Planner_B.L = 1;
      Planner_B.goto150 = false;
      Planner_B.its = 0;
      exitg2 = false;
      while ((!exitg2) && (Planner_B.its <= Planner_B.itmax)) {
        Planner_B.k_j = Planner_B.i_m;
        exitg3 = false;
        while ((!exitg3) && (Planner_B.k_j + 1 > Planner_B.L)) {
          Planner_B.hoffset = (Planner_B.k_j - 1) * h_size[0] + Planner_B.k_j;
          Planner_B.htmp2 = fabs(h_data[Planner_B.hoffset]);
          if (Planner_B.htmp2 <= Planner_B.SMLNUM) {
            exitg3 = true;
          } else {
            Planner_B.m_e = h_size[0] * Planner_B.k_j + Planner_B.k_j;
            Planner_B.tst_tmp = Planner_B.hoffset - 1;
            Planner_B.tst = fabs(h_data[Planner_B.tst_tmp]) + fabs
              (h_data[Planner_B.m_e]);
            if (Planner_B.tst == 0.0) {
              if (Planner_B.k_j - 1 >= 1) {
                Planner_B.tst = fabs(h_data[((Planner_B.k_j - 2) * h_size[0] +
                  Planner_B.k_j) - 1]);
              }

              if (Planner_B.k_j + 2 <= Planner_B.n_i) {
                Planner_B.tst += fabs(h_data[(h_size[0] * Planner_B.k_j +
                  Planner_B.k_j) + 1]);
              }
            }

            if (Planner_B.htmp2 <= 2.2204460492503131E-16 * Planner_B.tst) {
              Planner_B.htmp1 = fabs(h_data[Planner_B.hoffset]);
              Planner_B.htmp2 = fabs(h_data[Planner_B.m_e - 1]);
              if (Planner_B.htmp1 > Planner_B.htmp2) {
                Planner_B.tst = Planner_B.htmp1;
                Planner_B.ba = Planner_B.htmp2;
              } else {
                Planner_B.tst = Planner_B.htmp2;
                Planner_B.ba = Planner_B.htmp1;
              }

              Planner_B.htmp1 = fabs(h_data[Planner_B.m_e]);
              Planner_B.htmp2 = fabs(h_data[Planner_B.tst_tmp] -
                h_data[Planner_B.m_e]);
              if (Planner_B.htmp1 > Planner_B.htmp2) {
                Planner_B.aa = Planner_B.htmp1;
                Planner_B.htmp1 = Planner_B.htmp2;
              } else {
                Planner_B.aa = Planner_B.htmp2;
              }

              Planner_B.htmp2 = Planner_B.aa + Planner_B.tst;
              Planner_B.htmp1 = Planner_B.aa / Planner_B.htmp2 * Planner_B.htmp1
                * 2.2204460492503131E-16;
              if ((Planner_B.SMLNUM > Planner_B.htmp1) || rtIsNaN
                  (Planner_B.htmp1)) {
                Planner_B.htmp1 = Planner_B.SMLNUM;
              }

              if (Planner_B.tst / Planner_B.htmp2 * Planner_B.ba <=
                  Planner_B.htmp1) {
                exitg3 = true;
              } else {
                Planner_B.k_j--;
              }
            } else {
              Planner_B.k_j--;
            }
          }
        }

        Planner_B.L = Planner_B.k_j + 1;
        if (Planner_B.k_j + 1 > 1) {
          h_data[Planner_B.k_j + h_size[0] * (Planner_B.k_j - 1)] = 0.0;
        }

        if (Planner_B.k_j + 1 >= Planner_B.i_m) {
          Planner_B.goto150 = true;
          exitg2 = true;
        } else {
          switch (Planner_B.its) {
           case 10:
            Planner_B.hoffset = h_size[0] * Planner_B.k_j + Planner_B.k_j;
            Planner_B.htmp2 = fabs(h_data[((Planner_B.k_j + 1) * h_size[0] +
              Planner_B.k_j) + 2]) + fabs(h_data[Planner_B.hoffset + 1]);
            Planner_B.ba = h_data[Planner_B.hoffset] + 0.75 * Planner_B.htmp2;
            Planner_B.h12 = -0.4375 * Planner_B.htmp2;
            Planner_B.aa = Planner_B.htmp2;
            Planner_B.tst = Planner_B.ba;
            break;

           case 20:
            Planner_B.htmp2 = fabs(h_data[((Planner_B.i_m - 2) * h_size[0] +
              Planner_B.i_m) - 1]) + fabs(h_data[(Planner_B.i_m - 1) * h_size[0]
              + Planner_B.i_m]);
            Planner_B.ba = h_data[h_size[0] * Planner_B.i_m + Planner_B.i_m] +
              0.75 * Planner_B.htmp2;
            Planner_B.h12 = -0.4375 * Planner_B.htmp2;
            Planner_B.aa = Planner_B.htmp2;
            Planner_B.tst = Planner_B.ba;
            break;

           default:
            Planner_B.ba = h_data[((Planner_B.i_m - 1) * h_size[0] +
              Planner_B.i_m) - 1];
            Planner_B.aa = h_data[(Planner_B.i_m - 1) * h_size[0] +
              Planner_B.i_m];
            Planner_B.h12 = h_data[(h_size[0] * Planner_B.i_m + Planner_B.i_m) -
              1];
            Planner_B.tst = h_data[h_size[0] * Planner_B.i_m + Planner_B.i_m];
            break;
          }

          Planner_B.htmp2 = ((fabs(Planner_B.ba) + fabs(Planner_B.h12)) + fabs
                             (Planner_B.aa)) + fabs(Planner_B.tst);
          if (Planner_B.htmp2 == 0.0) {
            Planner_B.ba = 0.0;
            Planner_B.tst = 0.0;
            Planner_B.htmp1 = 0.0;
            Planner_B.aa = 0.0;
          } else {
            Planner_B.ba /= Planner_B.htmp2;
            Planner_B.aa /= Planner_B.htmp2;
            Planner_B.h12 /= Planner_B.htmp2;
            Planner_B.tst /= Planner_B.htmp2;
            Planner_B.htmp1 = (Planner_B.ba + Planner_B.tst) / 2.0;
            Planner_B.ba = (Planner_B.ba - Planner_B.htmp1) * (Planner_B.tst -
              Planner_B.htmp1) - Planner_B.h12 * Planner_B.aa;
            Planner_B.aa = sqrt(fabs(Planner_B.ba));
            if (Planner_B.ba >= 0.0) {
              Planner_B.ba = Planner_B.htmp1 * Planner_B.htmp2;
              Planner_B.htmp1 = Planner_B.ba;
              Planner_B.tst = Planner_B.aa * Planner_B.htmp2;
              Planner_B.aa = -Planner_B.tst;
            } else {
              Planner_B.ba = Planner_B.htmp1 + Planner_B.aa;
              Planner_B.htmp1 -= Planner_B.aa;
              if (fabs(Planner_B.ba - Planner_B.tst) <= fabs(Planner_B.htmp1 -
                   Planner_B.tst)) {
                Planner_B.ba *= Planner_B.htmp2;
                Planner_B.htmp1 = Planner_B.ba;
              } else {
                Planner_B.htmp1 *= Planner_B.htmp2;
                Planner_B.ba = Planner_B.htmp1;
              }

              Planner_B.tst = 0.0;
              Planner_B.aa = 0.0;
            }
          }

          Planner_B.m_e = Planner_B.i_m - 1;
          exitg3 = false;
          while ((!exitg3) && (Planner_B.m_e >= Planner_B.k_j + 1)) {
            Planner_B.hoffset = (Planner_B.m_e - 1) * h_size[0] + Planner_B.m_e;
            Planner_B.tst_tmp = Planner_B.hoffset - 1;
            Planner_B.h12 = h_data[Planner_B.tst_tmp] - Planner_B.htmp1;
            Planner_B.htmp2 = (fabs(Planner_B.h12) + fabs(Planner_B.aa)) + fabs
              (h_data[Planner_B.hoffset]);
            Planner_B.h21s = h_data[Planner_B.hoffset] / Planner_B.htmp2;
            Planner_B.nr = h_size[0] * Planner_B.m_e + Planner_B.m_e;
            Planner_B.v[0] = (Planner_B.h12 / Planner_B.htmp2 *
                              (h_data[Planner_B.tst_tmp] - Planner_B.ba) +
                              h_data[Planner_B.nr - 1] * Planner_B.h21s) -
              Planner_B.aa / Planner_B.htmp2 * Planner_B.tst;
            Planner_B.v[1] = (((h_data[Planner_B.tst_tmp] + h_data[Planner_B.nr])
                               - Planner_B.ba) - Planner_B.htmp1) *
              Planner_B.h21s;
            Planner_B.v[2] = h_data[Planner_B.nr + 1] * Planner_B.h21s;
            Planner_B.htmp2 = (fabs(Planner_B.v[0]) + fabs(Planner_B.v[1])) +
              fabs(Planner_B.v[2]);
            Planner_B.v[0] /= Planner_B.htmp2;
            Planner_B.v[1] /= Planner_B.htmp2;
            Planner_B.v[2] /= Planner_B.htmp2;
            if (Planner_B.k_j + 1 == Planner_B.m_e) {
              exitg3 = true;
            } else {
              Planner_B.hoffset = (Planner_B.m_e - 2) * h_size[0] +
                Planner_B.m_e;
              if (fabs(h_data[Planner_B.hoffset - 1]) * (fabs(Planner_B.v[1]) +
                   fabs(Planner_B.v[2])) <= ((fabs(h_data[Planner_B.hoffset - 2])
                    + fabs(h_data[Planner_B.tst_tmp])) + fabs
                   (h_data[Planner_B.nr])) * (2.2204460492503131E-16 * fabs
                   (Planner_B.v[0]))) {
                exitg3 = true;
              } else {
                Planner_B.m_e--;
              }
            }
          }

          Planner_B.tst_tmp = Planner_B.m_e;
          while (Planner_B.tst_tmp <= Planner_B.i_m) {
            Planner_B.nr = (Planner_B.i_m - Planner_B.tst_tmp) + 2;
            if (3 < Planner_B.nr) {
              Planner_B.nr = 3;
            }

            if (Planner_B.tst_tmp > Planner_B.m_e) {
              Planner_B.hoffset = (Planner_B.tst_tmp - 2) * Planner_B.ldh +
                Planner_B.tst_tmp;
              Planner_B.b_j_m = 0;
              while (Planner_B.b_j_m <= Planner_B.nr - 1) {
                Planner_B.v[Planner_B.b_j_m] = h_data[(Planner_B.b_j_m +
                  Planner_B.hoffset) - 1];
                Planner_B.b_j_m++;
              }
            }

            Planner_B.tst = Planner_B.v[0];
            Planner_B.b_v[0] = Planner_B.v[0];
            Planner_B.b_v[1] = Planner_B.v[1];
            Planner_B.b_v[2] = Planner_B.v[2];
            Planner_B.htmp2 = Planner_xzlarfg_c(Planner_B.nr, &Planner_B.tst,
              Planner_B.b_v);
            Planner_B.v[1] = Planner_B.b_v[1];
            Planner_B.v[2] = Planner_B.b_v[2];
            Planner_B.v[0] = Planner_B.tst;
            if (Planner_B.tst_tmp > Planner_B.m_e) {
              Planner_B.hoffset = Planner_B.tst_tmp + h_size[0] *
                (Planner_B.tst_tmp - 2);
              h_data[Planner_B.hoffset - 1] = Planner_B.tst;
              h_data[Planner_B.hoffset] = 0.0;
              if (Planner_B.tst_tmp < Planner_B.i_m) {
                h_data[Planner_B.hoffset + 1] = 0.0;
              }
            } else {
              if (Planner_B.m_e > Planner_B.k_j + 1) {
                Planner_B.hoffset = ((Planner_B.tst_tmp - 2) * h_size[0] +
                                     Planner_B.tst_tmp) - 1;
                h_data[Planner_B.hoffset] *= 1.0 - Planner_B.htmp2;
              }
            }

            Planner_B.tst = Planner_B.b_v[1];
            Planner_B.ba = Planner_B.htmp2 * Planner_B.b_v[1];
            switch (Planner_B.nr) {
             case 3:
              Planner_B.htmp1 = Planner_B.b_v[2];
              Planner_B.aa = Planner_B.htmp2 * Planner_B.b_v[2];
              Planner_B.b_j_m = Planner_B.tst_tmp - 1;
              while (Planner_B.b_j_m + 1 <= Planner_B.n_i) {
                Planner_B.hoffset = h_size[0] * Planner_B.b_j_m +
                  Planner_B.tst_tmp;
                Planner_B.nr = Planner_B.hoffset - 1;
                Planner_B.sum1_tmp = Planner_B.hoffset + 1;
                Planner_B.h12 = (h_data[Planner_B.nr] + h_data[Planner_B.hoffset]
                                 * Planner_B.tst) + h_data[Planner_B.sum1_tmp] *
                  Planner_B.htmp1;
                h_data[Planner_B.nr] -= Planner_B.h12 * Planner_B.htmp2;
                h_data[Planner_B.hoffset] -= Planner_B.h12 * Planner_B.ba;
                h_data[Planner_B.sum1_tmp] -= Planner_B.h12 * Planner_B.aa;
                Planner_B.b_j_m++;
              }

              Planner_B.hoffset = Planner_B.tst_tmp + 3;
              Planner_B.b_j_m = Planner_B.i_m + 1;
              if (Planner_B.hoffset < Planner_B.b_j_m) {
                Planner_B.b_j_m = Planner_B.hoffset;
              }

              Planner_B.d_j = 0;
              while (Planner_B.d_j <= Planner_B.b_j_m - 1) {
                Planner_B.hoffset = (Planner_B.tst_tmp - 1) * h_size[0] +
                  Planner_B.d_j;
                Planner_B.nr = h_size[0] * Planner_B.tst_tmp + Planner_B.d_j;
                Planner_B.sum1_tmp = (Planner_B.tst_tmp + 1) * h_size[0] +
                  Planner_B.d_j;
                Planner_B.h12 = (h_data[Planner_B.hoffset] + h_data[Planner_B.nr]
                                 * Planner_B.tst) + h_data[Planner_B.sum1_tmp] *
                  Planner_B.htmp1;
                h_data[Planner_B.hoffset] -= Planner_B.h12 * Planner_B.htmp2;
                h_data[Planner_B.nr] -= Planner_B.h12 * Planner_B.ba;
                h_data[Planner_B.sum1_tmp] -= Planner_B.h12 * Planner_B.aa;
                Planner_B.d_j++;
              }
              break;

             case 2:
              Planner_B.b_j_m = Planner_B.tst_tmp - 1;
              while (Planner_B.b_j_m + 1 <= Planner_B.n_i) {
                Planner_B.hoffset = h_size[0] * Planner_B.b_j_m +
                  Planner_B.tst_tmp;
                Planner_B.nr = Planner_B.hoffset - 1;
                Planner_B.h12 = h_data[Planner_B.nr] + h_data[Planner_B.hoffset]
                  * Planner_B.tst;
                h_data[Planner_B.nr] -= Planner_B.h12 * Planner_B.htmp2;
                h_data[Planner_B.hoffset] -= Planner_B.h12 * Planner_B.ba;
                Planner_B.b_j_m++;
              }

              Planner_B.b_j_m = 0;
              while (Planner_B.b_j_m <= Planner_B.i_m) {
                Planner_B.hoffset = (Planner_B.tst_tmp - 1) * h_size[0] +
                  Planner_B.b_j_m;
                Planner_B.nr = h_size[0] * Planner_B.tst_tmp + Planner_B.b_j_m;
                Planner_B.h12 = h_data[Planner_B.hoffset] + h_data[Planner_B.nr]
                  * Planner_B.tst;
                h_data[Planner_B.hoffset] -= Planner_B.h12 * Planner_B.htmp2;
                h_data[Planner_B.nr] -= Planner_B.h12 * Planner_B.ba;
                Planner_B.b_j_m++;
              }
              break;
            }

            Planner_B.tst_tmp++;
          }

          Planner_B.its++;
        }
      }

      if (!Planner_B.goto150) {
        info = Planner_B.i_m + 1;
        exitg1 = true;
      } else {
        if ((Planner_B.i_m + 1 != Planner_B.L) && (Planner_B.L == Planner_B.i_m))
        {
          Planner_B.its = (Planner_B.i_m - 1) * h_size[0] + Planner_B.i_m;
          Planner_B.k_j = Planner_B.its - 1;
          Planner_B.htmp2 = h_data[Planner_B.k_j];
          Planner_B.m_e = h_size[0] * Planner_B.i_m + Planner_B.i_m;
          Planner_B.tst_tmp = Planner_B.m_e - 1;
          Planner_B.tst = h_data[Planner_B.tst_tmp];
          Planner_B.ba = h_data[Planner_B.its];
          Planner_B.htmp1 = h_data[Planner_B.m_e];
          Planner_xdlanv2(&Planner_B.htmp2, &Planner_B.tst, &Planner_B.ba,
                          &Planner_B.htmp1, &Planner_B.aa, &Planner_B.h12,
                          &Planner_B.h21s, &Planner_B.unusedU3, &Planner_B.cs,
                          &Planner_B.sn);
          h_data[Planner_B.k_j] = Planner_B.htmp2;
          h_data[Planner_B.tst_tmp] = Planner_B.tst;
          h_data[Planner_B.its] = Planner_B.ba;
          h_data[Planner_B.m_e] = Planner_B.htmp1;
          if (Planner_B.n_i > Planner_B.i_m + 1) {
            Planner_xrot((Planner_B.n_i - Planner_B.i_m) - 1, h_data,
                         Planner_B.i_m + (Planner_B.i_m + 1) * Planner_B.ldh,
                         Planner_B.ldh, (Planner_B.i_m + (Planner_B.i_m + 1) *
              Planner_B.ldh) + 1, Planner_B.ldh, Planner_B.cs, Planner_B.sn);
          }

          Planner_xrot_o(Planner_B.i_m - 1, h_data, (Planner_B.i_m - 1) *
                         Planner_B.ldh + 1, Planner_B.i_m * Planner_B.ldh + 1,
                         Planner_B.cs, Planner_B.sn);
        }

        Planner_B.i_m = Planner_B.L - 2;
      }
    }
  }

  return info;
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
int32_T PlannerModelClass::Planner_xhseqr(real_T h_data[], const int32_T h_size
  [2])
{
  int32_T info;
  info = Planner_eml_dlahqr(h_data, h_size);
  Planner_B.b_h_size_idx_0 = h_size[0];
  Planner_B.b_h_size_idx_1 = h_size[1];
  Planner_B.istart_b = h_size[0] * h_size[1] - 1;
  if (0 <= Planner_B.istart_b) {
    memcpy(&Planner_B.b_h_data[0], &h_data[0], (Planner_B.istart_b + 1) * sizeof
           (real_T));
  }

  if (3 < h_size[0]) {
    Planner_B.istart_b = 4;
    Planner_B.u0_n = h_size[0] - 4;
    Planner_B.jend = h_size[1] - 1;
    if (Planner_B.u0_n < Planner_B.jend) {
      Planner_B.jend = Planner_B.u0_n;
    }

    Planner_B.u0_n = 0;
    while (Planner_B.u0_n <= Planner_B.jend) {
      Planner_B.i_c = Planner_B.istart_b;
      while (Planner_B.i_c <= h_size[0]) {
        Planner_B.b_h_data[(Planner_B.i_c + Planner_B.b_h_size_idx_0 *
                            Planner_B.u0_n) - 1] = 0.0;
        Planner_B.i_c++;
      }

      Planner_B.istart_b++;
      Planner_B.u0_n++;
    }
  }

  for (Planner_B.istart_b = 0; Planner_B.istart_b < Planner_B.b_h_size_idx_1;
       Planner_B.istart_b++) {
    for (Planner_B.jend = 0; Planner_B.jend < Planner_B.b_h_size_idx_0;
         Planner_B.jend++) {
      h_data[Planner_B.jend + h_size[0] * Planner_B.istart_b] =
        Planner_B.b_h_data[Planner_B.b_h_size_idx_0 * Planner_B.istart_b +
        Planner_B.jend];
    }
  }

  return info;
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_triu(real_T x_data[], const int32_T x_size[2])
{
  int32_T istart;
  int32_T jend;
  int32_T i;
  int32_T u0;
  if (1 < x_size[0]) {
    istart = 2;
    u0 = x_size[0] - 2;
    jend = x_size[1] - 1;
    if (u0 < jend) {
      jend = u0;
    }

    for (u0 = 0; u0 <= jend; u0++) {
      for (i = istart; i <= x_size[0]; i++) {
        x_data[(i + x_size[0] * u0) - 1] = 0.0;
      }

      istart++;
    }
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_schur(real_T A_data[], const int32_T A_size[2],
  real_T V_data[], int32_T V_size[2])
{
  if (Planner_anyNonFinite(A_data, A_size)) {
    Planner_B.b_idx_0_c = static_cast<int8_T>(A_size[0]);
    Planner_B.b_idx_1 = static_cast<int8_T>(A_size[1]);
    V_size[0] = Planner_B.b_idx_0_c;
    V_size[1] = Planner_B.b_idx_1;
    Planner_B.loop_ub_pb = Planner_B.b_idx_0_c * Planner_B.b_idx_1 - 1;
    for (Planner_B.i4 = 0; Planner_B.i4 <= Planner_B.loop_ub_pb; Planner_B.i4++)
    {
      V_data[Planner_B.i4] = (rtNaN);
    }

    Planner_triu(V_data, V_size);
  } else {
    Planner_xgehrd(A_data, A_size);
    V_size[0] = A_size[0];
    V_size[1] = A_size[1];
    Planner_B.loop_ub_pb = A_size[0] * A_size[1] - 1;
    if (0 <= Planner_B.loop_ub_pb) {
      memcpy(&V_data[0], &A_data[0], (Planner_B.loop_ub_pb + 1) * sizeof(real_T));
    }

    Planner_xhseqr(V_data, V_size);
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_mainDiagZeroImag(const real_T D_data[], const
  int32_T D_size[2], real_T d_data[], int32_T *d_size)
{
  int32_T k;
  *d_size = D_size[0];
  for (k = 0; k < D_size[0]; k++) {
    d_data[k] = D_data[D_size[0] * k + k];
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_tridisolve(const emxArray_real_T_Planner_T *a,
  emxArray_real_T_Planner_T *b, const emxArray_real_T_Planner_T *c, const
  emxArray_real_T_Planner_T *d, emxArray_real_T_Planner_T *x)
{
  int32_T j;
  real_T mu;
  int32_T b_j;
  int32_T loop_ub;
  b_j = x->size[0];
  x->size[0] = d->size[0];
  Planne_emxEnsureCapacity_real_T(x, b_j);
  loop_ub = d->size[0];
  for (b_j = 0; b_j < loop_ub; b_j++) {
    x->data[b_j] = d->data[b_j];
  }

  for (b_j = 0; b_j <= d->size[0] - 2; b_j++) {
    mu = a->data[b_j] / b->data[b_j];
    b->data[b_j + 1] -= mu * c->data[b_j];
    x->data[b_j + 1] -= mu * x->data[b_j];
  }

  x->data[d->size[0] - 1] /= b->data[d->size[0] - 1];
  b_j = static_cast<int32_T>(((-1.0 - (static_cast<real_T>(d->size[0]) - 1.0)) +
    1.0) / -1.0);
  for (loop_ub = 0; loop_ub < b_j; loop_ub++) {
    j = (d->size[0] - loop_ub) - 2;
    x->data[j] = (x->data[j] - x->data[j + 1] * c->data[j]) / b->data[j];
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_cyctridisolve(const emxArray_real_T_Planner_T *a,
  emxArray_real_T_Planner_T *b, const emxArray_real_T_Planner_T *c, const
  emxArray_real_T_Planner_T *d, emxArray_real_T_Planner_T *x)
{
  real_T b_gamma;
  emxArray_real_T_Planner_T *u;
  emxArray_real_T_Planner_T *z;
  int32_T e;
  emxArray_real_T_Planner_T *b_0;
  emxArray_real_T_Planner_T *b_1;
  int32_T loop_ub;
  int32_T tmp;
  Planner_emxInit_real_T(&b_1, 1);
  b_gamma = -b->data[0];
  b->data[0] -= -b->data[0];
  b->data[d->size[0] - 1] -= a->data[d->size[0] - 1] * c->data[d->size[0] - 1] /
    b_gamma;
  e = b_1->size[0];
  b_1->size[0] = b->size[0];
  Planne_emxEnsureCapacity_real_T(b_1, e);
  loop_ub = b->size[0];
  for (e = 0; e < loop_ub; e++) {
    b_1->data[e] = b->data[e];
  }

  Planner_emxInit_real_T(&u, 1);
  Planner_tridisolve(a, b_1, c, d, x);
  e = u->size[0];
  u->size[0] = d->size[0];
  Planne_emxEnsureCapacity_real_T(u, e);
  loop_ub = d->size[0];
  Planner_emxFree_real_T(&b_1);
  for (e = 0; e < loop_ub; e++) {
    u->data[e] = 0.0;
  }

  u->data[0] = b_gamma;
  u->data[d->size[0] - 1] = c->data[d->size[0] - 1];
  if (2 > d->size[0] - 1) {
    loop_ub = -1;
    e = 1;
  } else {
    loop_ub = 0;
    e = d->size[0];
  }

  tmp = (e - loop_ub) - 2;
  for (e = 0; e < tmp; e++) {
    u->data[(loop_ub + e) + 1] = 0.0;
  }

  Planner_emxInit_real_T(&b_0, 1);
  e = b_0->size[0];
  b_0->size[0] = b->size[0];
  Planne_emxEnsureCapacity_real_T(b_0, e);
  loop_ub = b->size[0];
  for (e = 0; e < loop_ub; e++) {
    b_0->data[e] = b->data[e];
  }

  Planner_emxInit_real_T(&z, 1);
  Planner_tridisolve(a, b_0, c, u, z);
  b_gamma = (a->data[d->size[0] - 1] * x->data[d->size[0] - 1] / b_gamma +
             x->data[0]) / (a->data[d->size[0] - 1] * z->data[d->size[0] - 1] /
    b_gamma + (z->data[0] + 1.0));
  e = x->size[0];
  Planne_emxEnsureCapacity_real_T(x, e);
  loop_ub = x->size[0];
  Planner_emxFree_real_T(&b_0);
  Planner_emxFree_real_T(&u);
  for (e = 0; e < loop_ub; e++) {
    x->data[e] -= b_gamma * z->data[e];
  }

  Planner_emxFree_real_T(&z);
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
real_T PlannerModelClass::Planner_leastEigvJtJ(const emxArray_real_T_Planner_T
  *Jtri, real_T n)
{
  emxArray_real_T_Planner_T *oldq;
  emxArray_real_T_Planner_T *b;
  emxArray_real_T_Planner_T *q;
  emxArray_real_T_Planner_T *y;
  emxArray_real_T_Planner_T *b_y;
  emxArray_real_T_Planner_T *c_y;
  emxArray_real_T_Planner_T *d_y;
  emxArray_real_T_Planner_T *e_y;
  emxArray_real_T_Planner_T *f_y;
  emxArray_real_T_Planner_T *tmp;
  emxArray_real_T_Planner_T *Jtri_0;
  emxArray_real_T_Planner_T *Jtri_1;
  emxArray_real_T_Planner_T *Jtri_2;
  emxArray_real_T_Planner_T *Jtri_3;
  emxArray_real_T_Planner_T *Jtri_4;
  emxArray_real_T_Planner_T *Jtri_5;
  emxArray_real_T_Planner_T *Jtri_6;
  emxArray_real_T_Planner_T *Jtri_7;
  emxArray_real_T_Planner_T *Jtri_8;
  emxArray_real_T_Planner_T *Jtri_9;
  emxArray_real_T_Planner_T *Jtri_a;
  emxArray_real_T_Planner_T *Jtri_b;
  boolean_T exitg1;
  Planner_emxInit_real_T(&oldq, 1);
  Planner_B.bet = 0.0;
  Planner_B.idx = oldq->size[0];
  oldq->size[0] = Jtri->size[0];
  Planne_emxEnsureCapacity_real_T(oldq, Planner_B.idx);
  Planner_B.loop_ub_iz = Jtri->size[0];
  for (Planner_B.idx = 0; Planner_B.idx < Planner_B.loop_ub_iz; Planner_B.idx++)
  {
    oldq->data[Planner_B.idx] = 0.0;
  }

  Planner_emxInit_real_T(&b, 1);
  Planner_B.idx = b->size[0];
  b->size[0] = Jtri->size[0];
  Planne_emxEnsureCapacity_real_T(b, Planner_B.idx);
  Planner_B.loop_ub_iz = Jtri->size[0];
  for (Planner_B.idx = 0; Planner_B.idx < Planner_B.loop_ub_iz; Planner_B.idx++)
  {
    b->data[Planner_B.idx] = 1.0;
  }

  Planner_emxInit_real_T(&q, 1);
  Planner_B.brm = Planner_norm(b);
  Planner_B.idx = q->size[0];
  q->size[0] = Jtri->size[0];
  Planne_emxEnsureCapacity_real_T(q, Planner_B.idx);
  Planner_B.loop_ub_iz = Jtri->size[0];
  for (Planner_B.idx = 0; Planner_B.idx < Planner_B.loop_ub_iz; Planner_B.idx++)
  {
    q->data[Planner_B.idx] = 1.0 / Planner_B.brm;
  }

  Planner_B.alpha_size_tmp = static_cast<int32_T>(n);
  Planner_B.i_f = 0;
  Planner_emxInit_real_T(&tmp, 1);
  Planner_emxInit_real_T(&Jtri_0, 1);
  Planner_emxInit_real_T(&Jtri_1, 1);
  Planner_emxInit_real_T(&Jtri_2, 1);
  Planner_emxInit_real_T(&Jtri_3, 1);
  Planner_emxInit_real_T(&Jtri_4, 1);
  Planner_emxInit_real_T(&Jtri_5, 1);
  Planner_emxInit_real_T(&Jtri_6, 1);
  Planner_emxInit_real_T(&Jtri_7, 1);
  Planner_emxInit_real_T(&Jtri_8, 1);
  Planner_emxInit_real_T(&Jtri_9, 1);
  Planner_emxInit_real_T(&Jtri_a, 1);
  Planner_emxInit_real_T(&Jtri_b, 1);
  while (Planner_B.i_f <= Planner_B.alpha_size_tmp - 1) {
    if ((Jtri->data[Jtri->size[0] - 1] == 0.0) && (Jtri->data[((Jtri->size[0] <<
           1) + Jtri->size[0]) - 1] == 0.0)) {
      Planner_B.loop_ub_iz = Jtri->size[0];
      Planner_B.idx = Jtri_3->size[0];
      Jtri_3->size[0] = Planner_B.loop_ub_iz;
      Planne_emxEnsureCapacity_real_T(Jtri_3, Planner_B.idx);
      for (Planner_B.idx = 0; Planner_B.idx < Planner_B.loop_ub_iz;
           Planner_B.idx++) {
        Jtri_3->data[Planner_B.idx] = Jtri->data[(Jtri->size[0] << 1) +
          Planner_B.idx];
      }

      Planner_B.loop_ub_iz = Jtri->size[0];
      Planner_B.idx = Jtri_4->size[0];
      Jtri_4->size[0] = Planner_B.loop_ub_iz;
      Planne_emxEnsureCapacity_real_T(Jtri_4, Planner_B.idx);
      for (Planner_B.idx = 0; Planner_B.idx < Planner_B.loop_ub_iz;
           Planner_B.idx++) {
        Jtri_4->data[Planner_B.idx] = Jtri->data[Planner_B.idx + Jtri->size[0]];
      }

      Planner_B.loop_ub_iz = Jtri->size[0];
      Planner_B.idx = Jtri_5->size[0];
      Jtri_5->size[0] = Planner_B.loop_ub_iz;
      Planne_emxEnsureCapacity_real_T(Jtri_5, Planner_B.idx);
      for (Planner_B.idx = 0; Planner_B.idx < Planner_B.loop_ub_iz;
           Planner_B.idx++) {
        Jtri_5->data[Planner_B.idx] = Jtri->data[Planner_B.idx];
      }

      Planner_tridisolve(Jtri_3, Jtri_4, Jtri_5, q, tmp);
      Planner_B.loop_ub_iz = Jtri->size[0];
      Planner_B.idx = Jtri_9->size[0];
      Jtri_9->size[0] = Planner_B.loop_ub_iz;
      Planne_emxEnsureCapacity_real_T(Jtri_9, Planner_B.idx);
      for (Planner_B.idx = 0; Planner_B.idx < Planner_B.loop_ub_iz;
           Planner_B.idx++) {
        Jtri_9->data[Planner_B.idx] = Jtri->data[Planner_B.idx];
      }

      Planner_B.loop_ub_iz = Jtri->size[0];
      Planner_B.idx = Jtri_a->size[0];
      Jtri_a->size[0] = Planner_B.loop_ub_iz;
      Planne_emxEnsureCapacity_real_T(Jtri_a, Planner_B.idx);
      for (Planner_B.idx = 0; Planner_B.idx < Planner_B.loop_ub_iz;
           Planner_B.idx++) {
        Jtri_a->data[Planner_B.idx] = Jtri->data[Planner_B.idx + Jtri->size[0]];
      }

      Planner_B.loop_ub_iz = Jtri->size[0];
      Planner_B.idx = Jtri_b->size[0];
      Jtri_b->size[0] = Planner_B.loop_ub_iz;
      Planne_emxEnsureCapacity_real_T(Jtri_b, Planner_B.idx);
      for (Planner_B.idx = 0; Planner_B.idx < Planner_B.loop_ub_iz;
           Planner_B.idx++) {
        Jtri_b->data[Planner_B.idx] = Jtri->data[(Jtri->size[0] << 1) +
          Planner_B.idx];
      }

      Planner_tridisolve(Jtri_9, Jtri_a, Jtri_b, tmp, b);
    } else {
      Planner_B.loop_ub_iz = Jtri->size[0];
      Planner_B.idx = Jtri_0->size[0];
      Jtri_0->size[0] = Planner_B.loop_ub_iz;
      Planne_emxEnsureCapacity_real_T(Jtri_0, Planner_B.idx);
      for (Planner_B.idx = 0; Planner_B.idx < Planner_B.loop_ub_iz;
           Planner_B.idx++) {
        Jtri_0->data[Planner_B.idx] = Jtri->data[(Jtri->size[0] << 1) +
          Planner_B.idx];
      }

      Planner_B.loop_ub_iz = Jtri->size[0];
      Planner_B.idx = Jtri_1->size[0];
      Jtri_1->size[0] = Planner_B.loop_ub_iz;
      Planne_emxEnsureCapacity_real_T(Jtri_1, Planner_B.idx);
      for (Planner_B.idx = 0; Planner_B.idx < Planner_B.loop_ub_iz;
           Planner_B.idx++) {
        Jtri_1->data[Planner_B.idx] = Jtri->data[Planner_B.idx + Jtri->size[0]];
      }

      Planner_B.loop_ub_iz = Jtri->size[0];
      Planner_B.idx = Jtri_2->size[0];
      Jtri_2->size[0] = Planner_B.loop_ub_iz;
      Planne_emxEnsureCapacity_real_T(Jtri_2, Planner_B.idx);
      for (Planner_B.idx = 0; Planner_B.idx < Planner_B.loop_ub_iz;
           Planner_B.idx++) {
        Jtri_2->data[Planner_B.idx] = Jtri->data[Planner_B.idx];
      }

      Planner_cyctridisolve(Jtri_0, Jtri_1, Jtri_2, q, tmp);
      Planner_B.loop_ub_iz = Jtri->size[0];
      Planner_B.idx = Jtri_6->size[0];
      Jtri_6->size[0] = Planner_B.loop_ub_iz;
      Planne_emxEnsureCapacity_real_T(Jtri_6, Planner_B.idx);
      for (Planner_B.idx = 0; Planner_B.idx < Planner_B.loop_ub_iz;
           Planner_B.idx++) {
        Jtri_6->data[Planner_B.idx] = Jtri->data[Planner_B.idx];
      }

      Planner_B.loop_ub_iz = Jtri->size[0];
      Planner_B.idx = Jtri_7->size[0];
      Jtri_7->size[0] = Planner_B.loop_ub_iz;
      Planne_emxEnsureCapacity_real_T(Jtri_7, Planner_B.idx);
      for (Planner_B.idx = 0; Planner_B.idx < Planner_B.loop_ub_iz;
           Planner_B.idx++) {
        Jtri_7->data[Planner_B.idx] = Jtri->data[Planner_B.idx + Jtri->size[0]];
      }

      Planner_B.loop_ub_iz = Jtri->size[0];
      Planner_B.idx = Jtri_8->size[0];
      Jtri_8->size[0] = Planner_B.loop_ub_iz;
      Planne_emxEnsureCapacity_real_T(Jtri_8, Planner_B.idx);
      for (Planner_B.idx = 0; Planner_B.idx < Planner_B.loop_ub_iz;
           Planner_B.idx++) {
        Jtri_8->data[Planner_B.idx] = Jtri->data[(Jtri->size[0] << 1) +
          Planner_B.idx];
      }

      Planner_cyctridisolve(Jtri_6, Jtri_7, Jtri_8, tmp, b);
    }

    Planner_B.brm = 0.0;
    Planner_B.loop_ub_iz = q->size[0];
    for (Planner_B.idx = 0; Planner_B.idx < Planner_B.loop_ub_iz; Planner_B.idx
         ++) {
      Planner_B.brm += q->data[Planner_B.idx] * b->data[Planner_B.idx];
    }

    Planner_B.alpha_data[Planner_B.i_f] = Planner_B.brm;
    Planner_B.idx = b->size[0];
    Planne_emxEnsureCapacity_real_T(b, Planner_B.idx);
    Planner_B.loop_ub_iz = b->size[0];
    for (Planner_B.idx = 0; Planner_B.idx < Planner_B.loop_ub_iz; Planner_B.idx
         ++) {
      b->data[Planner_B.idx] = (b->data[Planner_B.idx] - Planner_B.bet *
        oldq->data[Planner_B.idx]) - Planner_B.alpha_data[Planner_B.i_f] *
        q->data[Planner_B.idx];
    }

    Planner_B.bet = Planner_norm(b);
    Planner_B.idx = oldq->size[0];
    oldq->size[0] = q->size[0];
    Planne_emxEnsureCapacity_real_T(oldq, Planner_B.idx);
    Planner_B.loop_ub_iz = q->size[0];
    for (Planner_B.idx = 0; Planner_B.idx < Planner_B.loop_ub_iz; Planner_B.idx
         ++) {
      oldq->data[Planner_B.idx] = q->data[Planner_B.idx];
    }

    Planner_B.idx = q->size[0];
    q->size[0] = b->size[0];
    Planne_emxEnsureCapacity_real_T(q, Planner_B.idx);
    Planner_B.loop_ub_iz = b->size[0];
    for (Planner_B.idx = 0; Planner_B.idx < Planner_B.loop_ub_iz; Planner_B.idx
         ++) {
      q->data[Planner_B.idx] = b->data[Planner_B.idx] / Planner_B.bet;
    }

    Planner_B.beta_data_c[Planner_B.i_f] = Planner_B.bet;
    Planner_B.i_f++;
  }

  Planner_emxFree_real_T(&Jtri_b);
  Planner_emxFree_real_T(&Jtri_a);
  Planner_emxFree_real_T(&Jtri_9);
  Planner_emxFree_real_T(&Jtri_8);
  Planner_emxFree_real_T(&Jtri_7);
  Planner_emxFree_real_T(&Jtri_6);
  Planner_emxFree_real_T(&Jtri_5);
  Planner_emxFree_real_T(&Jtri_4);
  Planner_emxFree_real_T(&Jtri_3);
  Planner_emxFree_real_T(&Jtri_2);
  Planner_emxFree_real_T(&Jtri_1);
  Planner_emxFree_real_T(&Jtri_0);
  Planner_emxFree_real_T(&tmp);
  Planner_emxFree_real_T(&q);
  Planner_emxFree_real_T(&oldq);
  Planner_emxInit_real_T(&y, 2);
  if (rtIsNaN(n - 1.0)) {
    Planner_B.idx = y->size[0] * y->size[1];
    y->size[0] = 1;
    y->size[1] = 1;
    Planne_emxEnsureCapacity_real_T(y, Planner_B.idx);
    y->data[0] = (rtNaN);
  } else if (n - 1.0 < 1.0) {
    y->size[0] = 1;
    y->size[1] = 0;
  } else if (rtIsInf(n - 1.0)) {
    if (n - 1.0 == 1.0) {
      Planner_B.idx = y->size[0] * y->size[1];
      y->size[0] = 1;
      y->size[1] = 1;
      Planne_emxEnsureCapacity_real_T(y, Planner_B.idx);
      y->data[0] = (rtNaN);
    } else {
      Planner_B.idx = y->size[0] * y->size[1];
      y->size[0] = 1;
      y->size[1] = static_cast<int32_T>(floor((n - 1.0) - 1.0)) + 1;
      Planne_emxEnsureCapacity_real_T(y, Planner_B.idx);
      Planner_B.loop_ub_iz = static_cast<int32_T>(floor((n - 1.0) - 1.0));
      for (Planner_B.idx = 0; Planner_B.idx <= Planner_B.loop_ub_iz;
           Planner_B.idx++) {
        y->data[Planner_B.idx] = static_cast<real_T>(Planner_B.idx) + 1.0;
      }
    }
  } else {
    Planner_B.idx = y->size[0] * y->size[1];
    y->size[0] = 1;
    Planner_B.loop_ub_iz = static_cast<int32_T>(floor((n - 1.0) - 1.0));
    y->size[1] = Planner_B.loop_ub_iz + 1;
    Planne_emxEnsureCapacity_real_T(y, Planner_B.idx);
    for (Planner_B.idx = 0; Planner_B.idx <= Planner_B.loop_ub_iz; Planner_B.idx
         ++) {
      y->data[Planner_B.idx] = static_cast<real_T>(Planner_B.idx) + 1.0;
    }
  }

  Planner_emxInit_real_T(&b_y, 2);
  if (rtIsNaN(n)) {
    Planner_B.idx = b_y->size[0] * b_y->size[1];
    b_y->size[0] = 1;
    b_y->size[1] = 1;
    Planne_emxEnsureCapacity_real_T(b_y, Planner_B.idx);
    b_y->data[0] = (rtNaN);
  } else if (n < 1.0) {
    b_y->size[0] = 1;
    b_y->size[1] = 0;
  } else if (rtIsInf(n)) {
    if (1.0 == n) {
      Planner_B.idx = b_y->size[0] * b_y->size[1];
      b_y->size[0] = 1;
      b_y->size[1] = 1;
      Planne_emxEnsureCapacity_real_T(b_y, Planner_B.idx);
      b_y->data[0] = (rtNaN);
    } else {
      Planner_B.idx = b_y->size[0] * b_y->size[1];
      b_y->size[0] = 1;
      b_y->size[1] = static_cast<int32_T>(floor(n - 1.0)) + 1;
      Planne_emxEnsureCapacity_real_T(b_y, Planner_B.idx);
      Planner_B.loop_ub_iz = static_cast<int32_T>(floor(n - 1.0));
      for (Planner_B.idx = 0; Planner_B.idx <= Planner_B.loop_ub_iz;
           Planner_B.idx++) {
        b_y->data[Planner_B.idx] = static_cast<real_T>(Planner_B.idx) + 1.0;
      }
    }
  } else {
    Planner_B.idx = b_y->size[0] * b_y->size[1];
    b_y->size[0] = 1;
    Planner_B.loop_ub_iz = static_cast<int32_T>(floor(n - 1.0));
    b_y->size[1] = Planner_B.loop_ub_iz + 1;
    Planne_emxEnsureCapacity_real_T(b_y, Planner_B.idx);
    for (Planner_B.idx = 0; Planner_B.idx <= Planner_B.loop_ub_iz; Planner_B.idx
         ++) {
      b_y->data[Planner_B.idx] = static_cast<real_T>(Planner_B.idx) + 1.0;
    }
  }

  Planner_emxInit_real_T(&c_y, 2);
  if (rtIsNaN(n)) {
    Planner_B.idx = c_y->size[0] * c_y->size[1];
    c_y->size[0] = 1;
    c_y->size[1] = 1;
    Planne_emxEnsureCapacity_real_T(c_y, Planner_B.idx);
    c_y->data[0] = (rtNaN);
  } else if (n < 2.0) {
    c_y->size[0] = 1;
    c_y->size[1] = 0;
  } else if (rtIsInf(n)) {
    if (2.0 == n) {
      Planner_B.idx = c_y->size[0] * c_y->size[1];
      c_y->size[0] = 1;
      c_y->size[1] = 1;
      Planne_emxEnsureCapacity_real_T(c_y, Planner_B.idx);
      c_y->data[0] = (rtNaN);
    } else {
      Planner_B.idx = c_y->size[0] * c_y->size[1];
      c_y->size[0] = 1;
      c_y->size[1] = static_cast<int32_T>(floor(n - 2.0)) + 1;
      Planne_emxEnsureCapacity_real_T(c_y, Planner_B.idx);
      Planner_B.loop_ub_iz = static_cast<int32_T>(floor(n - 2.0));
      for (Planner_B.idx = 0; Planner_B.idx <= Planner_B.loop_ub_iz;
           Planner_B.idx++) {
        c_y->data[Planner_B.idx] = static_cast<real_T>(Planner_B.idx) + 2.0;
      }
    }
  } else {
    Planner_B.idx = c_y->size[0] * c_y->size[1];
    c_y->size[0] = 1;
    Planner_B.loop_ub_iz = static_cast<int32_T>(floor(n - 2.0));
    c_y->size[1] = Planner_B.loop_ub_iz + 1;
    Planne_emxEnsureCapacity_real_T(c_y, Planner_B.idx);
    for (Planner_B.idx = 0; Planner_B.idx <= Planner_B.loop_ub_iz; Planner_B.idx
         ++) {
      c_y->data[Planner_B.idx] = static_cast<real_T>(Planner_B.idx) + 2.0;
    }
  }

  Planner_emxInit_real_T(&d_y, 2);
  if (rtIsNaN(n)) {
    Planner_B.idx = d_y->size[0] * d_y->size[1];
    d_y->size[0] = 1;
    d_y->size[1] = 1;
    Planne_emxEnsureCapacity_real_T(d_y, Planner_B.idx);
    d_y->data[0] = (rtNaN);
  } else if (n < 2.0) {
    d_y->size[0] = 1;
    d_y->size[1] = 0;
  } else if (rtIsInf(n)) {
    if (2.0 == n) {
      Planner_B.idx = d_y->size[0] * d_y->size[1];
      d_y->size[0] = 1;
      d_y->size[1] = 1;
      Planne_emxEnsureCapacity_real_T(d_y, Planner_B.idx);
      d_y->data[0] = (rtNaN);
    } else {
      Planner_B.idx = d_y->size[0] * d_y->size[1];
      d_y->size[0] = 1;
      d_y->size[1] = static_cast<int32_T>(floor(n - 2.0)) + 1;
      Planne_emxEnsureCapacity_real_T(d_y, Planner_B.idx);
      Planner_B.loop_ub_iz = static_cast<int32_T>(floor(n - 2.0));
      for (Planner_B.idx = 0; Planner_B.idx <= Planner_B.loop_ub_iz;
           Planner_B.idx++) {
        d_y->data[Planner_B.idx] = static_cast<real_T>(Planner_B.idx) + 2.0;
      }
    }
  } else {
    Planner_B.idx = d_y->size[0] * d_y->size[1];
    d_y->size[0] = 1;
    d_y->size[1] = static_cast<int32_T>(floor(n - 2.0)) + 1;
    Planne_emxEnsureCapacity_real_T(d_y, Planner_B.idx);
    Planner_B.loop_ub_iz = static_cast<int32_T>(floor(n - 2.0));
    for (Planner_B.idx = 0; Planner_B.idx <= Planner_B.loop_ub_iz; Planner_B.idx
         ++) {
      d_y->data[Planner_B.idx] = static_cast<real_T>(Planner_B.idx) + 2.0;
    }
  }

  Planner_emxInit_real_T(&e_y, 2);
  if (rtIsNaN(n)) {
    Planner_B.idx = e_y->size[0] * e_y->size[1];
    e_y->size[0] = 1;
    e_y->size[1] = 1;
    Planne_emxEnsureCapacity_real_T(e_y, Planner_B.idx);
    e_y->data[0] = (rtNaN);
  } else if (n < 1.0) {
    e_y->size[0] = 1;
    e_y->size[1] = 0;
  } else if (rtIsInf(n)) {
    if (1.0 == n) {
      Planner_B.idx = e_y->size[0] * e_y->size[1];
      e_y->size[0] = 1;
      e_y->size[1] = 1;
      Planne_emxEnsureCapacity_real_T(e_y, Planner_B.idx);
      e_y->data[0] = (rtNaN);
    } else {
      Planner_B.idx = e_y->size[0] * e_y->size[1];
      e_y->size[0] = 1;
      e_y->size[1] = static_cast<int32_T>(floor(n - 1.0)) + 1;
      Planne_emxEnsureCapacity_real_T(e_y, Planner_B.idx);
      Planner_B.loop_ub_iz = static_cast<int32_T>(floor(n - 1.0));
      for (Planner_B.idx = 0; Planner_B.idx <= Planner_B.loop_ub_iz;
           Planner_B.idx++) {
        e_y->data[Planner_B.idx] = static_cast<real_T>(Planner_B.idx) + 1.0;
      }
    }
  } else {
    Planner_B.idx = e_y->size[0] * e_y->size[1];
    e_y->size[0] = 1;
    e_y->size[1] = static_cast<int32_T>(floor(n - 1.0)) + 1;
    Planne_emxEnsureCapacity_real_T(e_y, Planner_B.idx);
    Planner_B.loop_ub_iz = static_cast<int32_T>(floor(n - 1.0));
    for (Planner_B.idx = 0; Planner_B.idx <= Planner_B.loop_ub_iz; Planner_B.idx
         ++) {
      e_y->data[Planner_B.idx] = static_cast<real_T>(Planner_B.idx) + 1.0;
    }
  }

  Planner_emxInit_real_T(&f_y, 2);
  if (rtIsNaN(n - 1.0)) {
    Planner_B.idx = f_y->size[0] * f_y->size[1];
    f_y->size[0] = 1;
    f_y->size[1] = 1;
    Planne_emxEnsureCapacity_real_T(f_y, Planner_B.idx);
    f_y->data[0] = (rtNaN);
  } else if (n - 1.0 < 1.0) {
    f_y->size[0] = 1;
    f_y->size[1] = 0;
  } else if (rtIsInf(n - 1.0)) {
    if (n - 1.0 == 1.0) {
      Planner_B.idx = f_y->size[0] * f_y->size[1];
      f_y->size[0] = 1;
      f_y->size[1] = 1;
      Planne_emxEnsureCapacity_real_T(f_y, Planner_B.idx);
      f_y->data[0] = (rtNaN);
    } else {
      Planner_B.idx = f_y->size[0] * f_y->size[1];
      f_y->size[0] = 1;
      f_y->size[1] = static_cast<int32_T>(floor((n - 1.0) - 1.0)) + 1;
      Planne_emxEnsureCapacity_real_T(f_y, Planner_B.idx);
      Planner_B.loop_ub_iz = static_cast<int32_T>(floor((n - 1.0) - 1.0));
      for (Planner_B.idx = 0; Planner_B.idx <= Planner_B.loop_ub_iz;
           Planner_B.idx++) {
        f_y->data[Planner_B.idx] = static_cast<real_T>(Planner_B.idx) + 1.0;
      }
    }
  } else {
    Planner_B.idx = f_y->size[0] * f_y->size[1];
    f_y->size[0] = 1;
    f_y->size[1] = static_cast<int32_T>(floor((n - 1.0) - 1.0)) + 1;
    Planne_emxEnsureCapacity_real_T(f_y, Planner_B.idx);
    Planner_B.loop_ub_iz = static_cast<int32_T>(floor((n - 1.0) - 1.0));
    for (Planner_B.idx = 0; Planner_B.idx <= Planner_B.loop_ub_iz; Planner_B.idx
         ++) {
      f_y->data[Planner_B.idx] = static_cast<real_T>(Planner_B.idx) + 1.0;
    }
  }

  Planner_B.y_size[0] = (y->size[1] + b_y->size[1]) + c_y->size[1];
  Planner_B.y_size[1] = 2;
  Planner_B.loop_ub_iz = y->size[1];
  for (Planner_B.idx = 0; Planner_B.idx < Planner_B.loop_ub_iz; Planner_B.idx++)
  {
    Planner_B.y_data[Planner_B.idx] = y->data[Planner_B.idx];
  }

  Planner_B.loop_ub_iz = b_y->size[1];
  for (Planner_B.idx = 0; Planner_B.idx < Planner_B.loop_ub_iz; Planner_B.idx++)
  {
    Planner_B.y_data[Planner_B.idx + y->size[1]] = b_y->data[Planner_B.idx];
  }

  Planner_B.loop_ub_iz = c_y->size[1];
  for (Planner_B.idx = 0; Planner_B.idx < Planner_B.loop_ub_iz; Planner_B.idx++)
  {
    Planner_B.y_data[(Planner_B.idx + y->size[1]) + b_y->size[1]] = c_y->
      data[Planner_B.idx];
  }

  Planner_emxFree_real_T(&c_y);
  Planner_emxFree_real_T(&b_y);
  Planner_emxFree_real_T(&y);
  Planner_B.loop_ub_iz = d_y->size[1];
  for (Planner_B.idx = 0; Planner_B.idx < Planner_B.loop_ub_iz; Planner_B.idx++)
  {
    Planner_B.y_data[Planner_B.idx + Planner_B.y_size[0]] = d_y->
      data[Planner_B.idx];
  }

  Planner_B.loop_ub_iz = e_y->size[1];
  for (Planner_B.idx = 0; Planner_B.idx < Planner_B.loop_ub_iz; Planner_B.idx++)
  {
    Planner_B.y_data[(Planner_B.idx + d_y->size[1]) + Planner_B.y_size[0]] =
      e_y->data[Planner_B.idx];
  }

  Planner_B.loop_ub_iz = f_y->size[1];
  for (Planner_B.idx = 0; Planner_B.idx < Planner_B.loop_ub_iz; Planner_B.idx++)
  {
    Planner_B.y_data[((Planner_B.idx + d_y->size[1]) + e_y->size[1]) +
      Planner_B.y_size[0]] = f_y->data[Planner_B.idx];
  }

  Planner_emxFree_real_T(&f_y);
  Planner_emxFree_real_T(&e_y);
  Planner_emxFree_real_T(&d_y);
  if (1.0 > n - 1.0) {
    Planner_B.idx = -1;
    Planner_B.i_f = -1;
  } else {
    Planner_B.idx = static_cast<int32_T>(n - 1.0) - 1;
    Planner_B.i_f = static_cast<int32_T>(n - 1.0) - 1;
  }

  Planner_B.loop_ub_iz = Planner_B.idx + 1;
  Planner_B.beta_size = ((Planner_B.loop_ub_iz + Planner_B.alpha_size_tmp) +
    Planner_B.i_f) + 1;
  if (0 <= Planner_B.loop_ub_iz - 1) {
    memcpy(&Planner_B.beta_data[0], &Planner_B.beta_data_c[0],
           Planner_B.loop_ub_iz * sizeof(real_T));
  }

  for (Planner_B.idx = 0; Planner_B.idx < Planner_B.alpha_size_tmp;
       Planner_B.idx++) {
    Planner_B.beta_data[Planner_B.idx + Planner_B.loop_ub_iz] =
      Planner_B.alpha_data[Planner_B.idx];
  }

  for (Planner_B.idx = 0; Planner_B.idx <= Planner_B.i_f; Planner_B.idx++) {
    Planner_B.beta_data[(Planner_B.idx + Planner_B.loop_ub_iz) +
      Planner_B.alpha_size_tmp] = Planner_B.beta_data_c[Planner_B.idx];
  }

  Planner_B.n[0] = n;
  Planner_B.n[1] = n;
  Planner_B.beta_data_m.data = &Planner_B.beta_data[0];
  Planner_B.beta_data_m.size = &Planner_B.beta_size;
  Planner_B.beta_data_m.allocatedSize = 118;
  Planner_B.beta_data_m.numDimensions = 1;
  Planner_B.beta_data_m.canFreeData = false;
  Planner_accumarray(Planner_B.y_data, Planner_B.y_size, &Planner_B.beta_data_m,
                     Planner_B.n, Planner_B.T_data, Planner_B.T_size);
  if (Planner_anyNonFinite(Planner_B.T_data, Planner_B.T_size)) {
    if ((Planner_B.T_size[0] == 1) && (Planner_B.T_size[1] == 1)) {
      Planner_B.alpha1_size = 1;
      Planner_B.alpha1_data[0].re = (rtNaN);
      Planner_B.alpha1_data[0].im = 0.0;
    } else {
      Planner_B.alpha1_size = Planner_B.T_size[0];
      Planner_B.loop_ub_iz = Planner_B.T_size[0];
      for (Planner_B.idx = 0; Planner_B.idx < Planner_B.loop_ub_iz;
           Planner_B.idx++) {
        Planner_B.alpha1_data[Planner_B.idx].re = (rtNaN);
        Planner_B.alpha1_data[Planner_B.idx].im = 0.0;
      }
    }
  } else if ((Planner_B.T_size[0] == 1) && (Planner_B.T_size[1] == 1)) {
    Planner_B.alpha1_size = 1;
    Planner_B.alpha1_data[0].re = Planner_B.T_data[0];
    Planner_B.alpha1_data[0].im = 0.0;
  } else if (Planner_ishermitian(Planner_B.T_data, Planner_B.T_size)) {
    Planner_schur(Planner_B.T_data, Planner_B.T_size, Planner_B.b_T_data,
                  Planner_B.y_size);
    Planner_mainDiagZeroImag(Planner_B.b_T_data, Planner_B.y_size,
      Planner_B.alpha_data, &Planner_B.beta_size);
    Planner_B.alpha1_size = Planner_B.beta_size;
    Planner_B.loop_ub_iz = Planner_B.beta_size;
    for (Planner_B.idx = 0; Planner_B.idx < Planner_B.loop_ub_iz; Planner_B.idx
         ++) {
      Planner_B.alpha1_data[Planner_B.idx].re =
        Planner_B.alpha_data[Planner_B.idx];
      Planner_B.alpha1_data[Planner_B.idx].im = 0.0;
    }
  } else {
    Planner_xzgeev(Planner_B.T_data, Planner_B.T_size, &Planner_B.idx,
                   Planner_B.alpha1_data, &Planner_B.alpha1_size,
                   Planner_B.beta1_data, &Planner_B.beta_size);
    Planner_B.loop_ub_iz = Planner_B.alpha1_size;
    for (Planner_B.idx = 0; Planner_B.idx < Planner_B.loop_ub_iz; Planner_B.idx
         ++) {
      if (Planner_B.beta1_data[Planner_B.idx].im == 0.0) {
        if (Planner_B.alpha1_data[Planner_B.idx].im == 0.0) {
          Planner_B.bet = Planner_B.alpha1_data[Planner_B.idx].re /
            Planner_B.beta1_data[Planner_B.idx].re;
          Planner_B.brm = 0.0;
        } else if (Planner_B.alpha1_data[Planner_B.idx].re == 0.0) {
          Planner_B.bet = 0.0;
          Planner_B.brm = Planner_B.alpha1_data[Planner_B.idx].im /
            Planner_B.beta1_data[Planner_B.idx].re;
        } else {
          Planner_B.bet = Planner_B.alpha1_data[Planner_B.idx].re /
            Planner_B.beta1_data[Planner_B.idx].re;
          Planner_B.brm = Planner_B.alpha1_data[Planner_B.idx].im /
            Planner_B.beta1_data[Planner_B.idx].re;
        }
      } else if (Planner_B.beta1_data[Planner_B.idx].re == 0.0) {
        if (Planner_B.alpha1_data[Planner_B.idx].re == 0.0) {
          Planner_B.bet = Planner_B.alpha1_data[Planner_B.idx].im /
            Planner_B.beta1_data[Planner_B.idx].im;
          Planner_B.brm = 0.0;
        } else if (Planner_B.alpha1_data[Planner_B.idx].im == 0.0) {
          Planner_B.bet = 0.0;
          Planner_B.brm = -(Planner_B.alpha1_data[Planner_B.idx].re /
                            Planner_B.beta1_data[Planner_B.idx].im);
        } else {
          Planner_B.bet = Planner_B.alpha1_data[Planner_B.idx].im /
            Planner_B.beta1_data[Planner_B.idx].im;
          Planner_B.brm = -(Planner_B.alpha1_data[Planner_B.idx].re /
                            Planner_B.beta1_data[Planner_B.idx].im);
        }
      } else {
        Planner_B.brm = fabs(Planner_B.beta1_data[Planner_B.idx].re);
        Planner_B.bet = fabs(Planner_B.beta1_data[Planner_B.idx].im);
        if (Planner_B.brm > Planner_B.bet) {
          Planner_B.brm = Planner_B.beta1_data[Planner_B.idx].im /
            Planner_B.beta1_data[Planner_B.idx].re;
          Planner_B.d = Planner_B.brm * Planner_B.beta1_data[Planner_B.idx].im +
            Planner_B.beta1_data[Planner_B.idx].re;
          Planner_B.bet = (Planner_B.brm * Planner_B.alpha1_data[Planner_B.idx].
                           im + Planner_B.alpha1_data[Planner_B.idx].re) /
            Planner_B.d;
          Planner_B.brm = (Planner_B.alpha1_data[Planner_B.idx].im -
                           Planner_B.brm * Planner_B.alpha1_data[Planner_B.idx].
                           re) / Planner_B.d;
        } else if (Planner_B.bet == Planner_B.brm) {
          Planner_B.d = Planner_B.beta1_data[Planner_B.idx].re > 0.0 ? 0.5 :
            -0.5;
          Planner_B.sgnbi = Planner_B.beta1_data[Planner_B.idx].im > 0.0 ? 0.5 :
            -0.5;
          Planner_B.bet = (Planner_B.alpha1_data[Planner_B.idx].re * Planner_B.d
                           + Planner_B.alpha1_data[Planner_B.idx].im *
                           Planner_B.sgnbi) / Planner_B.brm;
          Planner_B.brm = (Planner_B.alpha1_data[Planner_B.idx].im * Planner_B.d
                           - Planner_B.alpha1_data[Planner_B.idx].re *
                           Planner_B.sgnbi) / Planner_B.brm;
        } else {
          Planner_B.brm = Planner_B.beta1_data[Planner_B.idx].re /
            Planner_B.beta1_data[Planner_B.idx].im;
          Planner_B.d = Planner_B.brm * Planner_B.beta1_data[Planner_B.idx].re +
            Planner_B.beta1_data[Planner_B.idx].im;
          Planner_B.bet = (Planner_B.brm * Planner_B.alpha1_data[Planner_B.idx].
                           re + Planner_B.alpha1_data[Planner_B.idx].im) /
            Planner_B.d;
          Planner_B.brm = (Planner_B.brm * Planner_B.alpha1_data[Planner_B.idx].
                           im - Planner_B.alpha1_data[Planner_B.idx].re) /
            Planner_B.d;
        }
      }

      Planner_B.alpha1_data_j.re = Planner_B.bet;
      Planner_B.alpha1_data_j.im = Planner_B.brm;
      Planner_B.alpha1_data[Planner_B.idx] = Planner_B.alpha1_data_j;
    }
  }

  Planner_B.idx = b->size[0];
  b->size[0] = Planner_B.alpha1_size;
  Planne_emxEnsureCapacity_real_T(b, Planner_B.idx);
  Planner_B.idx = 0;
  while (Planner_B.idx <= Planner_B.alpha1_size - 1) {
    b->data[Planner_B.idx] = Planner_rt_hypotd_snf
      (Planner_B.alpha1_data[Planner_B.idx].re,
       Planner_B.alpha1_data[Planner_B.idx].im);
    Planner_B.idx++;
  }

  if (b->size[0] <= 2) {
    if (b->size[0] == 1) {
      Planner_B.bet = b->data[0];
    } else if (b->data[0] > b->data[1]) {
      Planner_B.bet = b->data[1];
    } else if (rtIsNaN(b->data[0])) {
      if (!rtIsNaN(b->data[1])) {
        Planner_B.bet = b->data[1];
      } else {
        Planner_B.bet = b->data[0];
      }
    } else {
      Planner_B.bet = b->data[0];
    }
  } else {
    if (!rtIsNaN(b->data[0])) {
      Planner_B.idx = 1;
    } else {
      Planner_B.idx = 0;
      Planner_B.loop_ub_iz = 2;
      exitg1 = false;
      while ((!exitg1) && (Planner_B.loop_ub_iz <= b->size[0])) {
        if (!rtIsNaN(b->data[Planner_B.loop_ub_iz - 1])) {
          Planner_B.idx = Planner_B.loop_ub_iz;
          exitg1 = true;
        } else {
          Planner_B.loop_ub_iz++;
        }
      }
    }

    if (Planner_B.idx == 0) {
      Planner_B.bet = b->data[0];
    } else {
      Planner_B.bet = b->data[Planner_B.idx - 1];
      while (Planner_B.idx + 1 <= b->size[0]) {
        if (Planner_B.bet > b->data[Planner_B.idx]) {
          Planner_B.bet = b->data[Planner_B.idx];
        }

        Planner_B.idx++;
      }
    }
  }

  Planner_emxFree_real_T(&b);
  return 1.0 / Planner_B.bet;
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_fletcher(real_T S, real_T Snew, const
  emxArray_real_T_Planner_T *dx, const emxArray_real_T_Planner_T *v, const
  emxArray_real_T_Planner_T *Jtri, real_T *lambda, real_T *lambdac)
{
  emxArray_real_T_Planner_T *z;
  emxArray_real_T_Planner_T *y;
  emxArray_real_T_Planner_T *b_y;
  emxArray_real_T_Planner_T *c_y;
  emxArray_int32_T_Planner_T *y_0;
  emxArray_int32_T_Planner_T *dx_0;
  emxArray_int32_T_Planner_T *dx_1;
  emxArray_int32_T_Planner_T *y_1;
  emxArray_int32_T_Planner_T *dx_2;
  emxArray_int32_T_Planner_T *dx_3;
  Planner_emxInit_real_T(&y, 2);
  if (dx->size[0] < 2) {
    y->size[0] = 1;
    y->size[1] = 0;
  } else {
    Planner_B.i1 = dx->size[0];
    Planner_B.loop_ub_i = y->size[0] * y->size[1];
    y->size[0] = 1;
    y->size[1] = Planner_B.i1 - 1;
    Planne_emxEnsureCapacity_real_T(y, Planner_B.loop_ub_i);
    Planner_B.loop_ub_i = Planner_B.i1 - 2;
    for (Planner_B.i1 = 0; Planner_B.i1 <= Planner_B.loop_ub_i; Planner_B.i1++)
    {
      y->data[Planner_B.i1] = static_cast<real_T>(Planner_B.i1) + 2.0;
    }
  }

  Planner_emxInit_real_T(&b_y, 2);
  if (dx->size[0] - 1 < 1) {
    b_y->size[0] = 1;
    b_y->size[1] = 0;
  } else {
    Planner_B.R = static_cast<real_T>(dx->size[0]) - 1.0;
    Planner_B.i1 = b_y->size[0] * b_y->size[1];
    b_y->size[0] = 1;
    Planner_B.loop_ub_i = static_cast<int32_T>(Planner_B.R - 1.0);
    b_y->size[1] = Planner_B.loop_ub_i + 1;
    Planne_emxEnsureCapacity_real_T(b_y, Planner_B.i1);
    for (Planner_B.i1 = 0; Planner_B.i1 <= Planner_B.loop_ub_i; Planner_B.i1++)
    {
      b_y->data[Planner_B.i1] = static_cast<real_T>(Planner_B.i1) + 1.0;
    }
  }

  Planner_emxInit_real_T(&c_y, 2);
  if (dx->size[0] - 1 < 1) {
    c_y->size[0] = 1;
    c_y->size[1] = 0;
  } else {
    Planner_B.R = static_cast<real_T>(dx->size[0]) - 1.0;
    Planner_B.i1 = c_y->size[0] * c_y->size[1];
    c_y->size[0] = 1;
    Planner_B.loop_ub_i = static_cast<int32_T>(Planner_B.R - 1.0);
    c_y->size[1] = Planner_B.loop_ub_i + 1;
    Planne_emxEnsureCapacity_real_T(c_y, Planner_B.i1);
    for (Planner_B.i1 = 0; Planner_B.i1 <= Planner_B.loop_ub_i; Planner_B.i1++)
    {
      c_y->data[Planner_B.i1] = static_cast<real_T>(Planner_B.i1) + 1.0;
    }
  }

  Planner_emxInit_int32_T(&y_0, 1);
  Planner_B.i1 = y_0->size[0];
  y_0->size[0] = y->size[1] + 1;
  Plann_emxEnsureCapacity_int32_T(y_0, Planner_B.i1);
  Planner_B.loop_ub_i = y->size[1];
  for (Planner_B.i1 = 0; Planner_B.i1 < Planner_B.loop_ub_i; Planner_B.i1++) {
    y_0->data[Planner_B.i1] = static_cast<int32_T>(y->data[Planner_B.i1]) - 1;
  }

  Planner_emxInit_int32_T(&dx_0, 1);
  y_0->data[y->size[1]] = 0;
  Planner_B.i1 = dx_0->size[0];
  dx_0->size[0] = b_y->size[1] + 1;
  Plann_emxEnsureCapacity_int32_T(dx_0, Planner_B.i1);
  dx_0->data[0] = dx->size[0] - 1;
  Planner_B.loop_ub_i = b_y->size[1];
  for (Planner_B.i1 = 0; Planner_B.i1 < Planner_B.loop_ub_i; Planner_B.i1++) {
    dx_0->data[Planner_B.i1 + 1] = static_cast<int32_T>(b_y->data[Planner_B.i1])
      - 1;
  }

  Planner_emxInit_int32_T(&dx_1, 1);
  Planner_B.i1 = dx_1->size[0];
  dx_1->size[0] = c_y->size[1] + 1;
  Plann_emxEnsureCapacity_int32_T(dx_1, Planner_B.i1);
  dx_1->data[0] = dx->size[0] - 1;
  Planner_B.loop_ub_i = c_y->size[1];
  for (Planner_B.i1 = 0; Planner_B.i1 < Planner_B.loop_ub_i; Planner_B.i1++) {
    dx_1->data[Planner_B.i1 + 1] = static_cast<int32_T>(c_y->data[Planner_B.i1])
      - 1;
  }

  Planner_emxInit_real_T(&z, 1);
  Planner_B.loop_ub_i = Jtri->size[0];
  Planner_B.i1 = z->size[0];
  z->size[0] = Planner_B.loop_ub_i;
  Planne_emxEnsureCapacity_real_T(z, Planner_B.i1);
  for (Planner_B.i1 = 0; Planner_B.i1 < Planner_B.loop_ub_i; Planner_B.i1++) {
    z->data[Planner_B.i1] = (Jtri->data[(Jtri->size[0] << 1) + Planner_B.i1] *
      dx->data[y_0->data[Planner_B.i1]] + Jtri->data[Planner_B.i1 + Jtri->size[0]]
      * dx->data[Planner_B.i1]) + Jtri->data[dx_0->data[Planner_B.i1]] *
      dx->data[dx_1->data[Planner_B.i1]];
  }

  Planner_emxFree_int32_T(&dx_1);
  Planner_emxFree_int32_T(&dx_0);
  Planner_emxFree_int32_T(&y_0);
  if (dx->size[0] < 2) {
    y->size[0] = 1;
    y->size[1] = 0;
  } else {
    Planner_B.i1 = dx->size[0];
    Planner_B.loop_ub_i = y->size[0] * y->size[1];
    y->size[0] = 1;
    y->size[1] = Planner_B.i1 - 1;
    Planne_emxEnsureCapacity_real_T(y, Planner_B.loop_ub_i);
    Planner_B.loop_ub_i = Planner_B.i1 - 2;
    for (Planner_B.i1 = 0; Planner_B.i1 <= Planner_B.loop_ub_i; Planner_B.i1++)
    {
      y->data[Planner_B.i1] = static_cast<real_T>(Planner_B.i1) + 2.0;
    }
  }

  if (dx->size[0] - 1 < 1) {
    b_y->size[0] = 1;
    b_y->size[1] = 0;
    c_y->size[0] = 1;
    c_y->size[1] = 0;
  } else {
    Planner_B.R = static_cast<real_T>(dx->size[0]) - 1.0;
    Planner_B.i1 = b_y->size[0] * b_y->size[1];
    b_y->size[0] = 1;
    Planner_B.loop_ub_i = static_cast<int32_T>(Planner_B.R - 1.0);
    b_y->size[1] = Planner_B.loop_ub_i + 1;
    Planne_emxEnsureCapacity_real_T(b_y, Planner_B.i1);
    for (Planner_B.i1 = 0; Planner_B.i1 <= Planner_B.loop_ub_i; Planner_B.i1++)
    {
      b_y->data[Planner_B.i1] = static_cast<real_T>(Planner_B.i1) + 1.0;
    }

    Planner_B.R = static_cast<real_T>(dx->size[0]) - 1.0;
    Planner_B.i1 = c_y->size[0] * c_y->size[1];
    c_y->size[0] = 1;
    Planner_B.loop_ub_i = static_cast<int32_T>(Planner_B.R - 1.0);
    c_y->size[1] = Planner_B.loop_ub_i + 1;
    Planne_emxEnsureCapacity_real_T(c_y, Planner_B.i1);
    for (Planner_B.i1 = 0; Planner_B.i1 <= Planner_B.loop_ub_i; Planner_B.i1++)
    {
      c_y->data[Planner_B.i1] = static_cast<real_T>(Planner_B.i1) + 1.0;
    }
  }

  Planner_emxInit_int32_T(&y_1, 1);
  Planner_B.i1 = y_1->size[0];
  y_1->size[0] = y->size[1] + 1;
  Plann_emxEnsureCapacity_int32_T(y_1, Planner_B.i1);
  Planner_B.loop_ub_i = y->size[1];
  for (Planner_B.i1 = 0; Planner_B.i1 < Planner_B.loop_ub_i; Planner_B.i1++) {
    y_1->data[Planner_B.i1] = static_cast<int32_T>(y->data[Planner_B.i1]) - 1;
  }

  Planner_emxInit_int32_T(&dx_2, 1);
  y_1->data[y->size[1]] = 0;
  Planner_B.i1 = dx_2->size[0];
  dx_2->size[0] = b_y->size[1] + 1;
  Plann_emxEnsureCapacity_int32_T(dx_2, Planner_B.i1);
  dx_2->data[0] = dx->size[0] - 1;
  Planner_B.loop_ub_i = b_y->size[1];
  Planner_emxFree_real_T(&y);
  for (Planner_B.i1 = 0; Planner_B.i1 < Planner_B.loop_ub_i; Planner_B.i1++) {
    dx_2->data[Planner_B.i1 + 1] = static_cast<int32_T>(b_y->data[Planner_B.i1])
      - 1;
  }

  Planner_emxFree_real_T(&b_y);
  Planner_emxInit_int32_T(&dx_3, 1);
  Planner_B.i1 = dx_3->size[0];
  dx_3->size[0] = c_y->size[1] + 1;
  Plann_emxEnsureCapacity_int32_T(dx_3, Planner_B.i1);
  dx_3->data[0] = dx->size[0] - 1;
  Planner_B.loop_ub_i = c_y->size[1];
  for (Planner_B.i1 = 0; Planner_B.i1 < Planner_B.loop_ub_i; Planner_B.i1++) {
    dx_3->data[Planner_B.i1 + 1] = static_cast<int32_T>(c_y->data[Planner_B.i1])
      - 1;
  }

  Planner_emxFree_real_T(&c_y);
  Planner_B.R = 0.0;
  Planner_B.loop_ub_i = dx->size[0];
  for (Planner_B.i1 = 0; Planner_B.i1 < Planner_B.loop_ub_i; Planner_B.i1++) {
    Planner_B.R += (2.0 * v->data[Planner_B.i1] - ((Jtri->data[Planner_B.i1 +
      Jtri->size[0]] * z->data[Planner_B.i1] + Jtri->data[Planner_B.i1] *
      z->data[y_1->data[Planner_B.i1]]) + Jtri->data[(Jtri->size[0] << 1) +
      dx_2->data[Planner_B.i1]] * z->data[dx_3->data[Planner_B.i1]])) * dx->
      data[Planner_B.i1];
  }

  Planner_emxFree_int32_T(&dx_3);
  Planner_emxFree_int32_T(&dx_2);
  Planner_emxFree_int32_T(&y_1);
  Planner_emxFree_real_T(&z);
  Planner_B.R = (S - Snew) / Planner_B.R;
  if (Planner_B.R > 0.75) {
    *lambda /= 2.0;
    if (*lambda < *lambdac) {
      *lambda = 0.0;
    }
  } else {
    if (Planner_B.R < 0.25) {
      Planner_B.R = 0.0;
      Planner_B.loop_ub_i = dx->size[0];
      for (Planner_B.i1 = 0; Planner_B.i1 < Planner_B.loop_ub_i; Planner_B.i1++)
      {
        Planner_B.R += dx->data[Planner_B.i1] * v->data[Planner_B.i1];
      }

      Planner_B.R = (Snew - S) / Planner_B.R + 2.0;
      if ((2.0 > Planner_B.R) || rtIsNaN(Planner_B.R)) {
        Planner_B.R = 2.0;
      }

      if (!(Planner_B.R < 10.0)) {
        Planner_B.R = 10.0;
      }

      if (*lambda == 0.0) {
        Planner_B.u1 = Jtri->size[0];
        if (40.0 < Planner_B.u1) {
          Planner_B.u1 = 40.0;
        }

        *lambdac = Planner_leastEigvJtJ(Jtri, Planner_B.u1);
        *lambda = *lambdac;
        Planner_B.R /= 2.0;
      }

      *lambda *= Planner_B.R;
    }
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_LMFsolve_n(const cell_wrap_39_Planner_T
  *FUN_tunableEnvironment, emxArray_real_T_Planner_T *x)
{
  emxArray_real_T_Planner_T *Jtri;
  emxArray_real_T_Planner_T *v;
  emxArray_real_T_Planner_T *dx;
  emxArray_real_T_Planner_T *xnew;
  emxArray_real_T_Planner_T *r;
  emxArray_real_T_Planner_T *epsx;
  emxArray_real_T_Planner_T *epsr;
  emxArray_real_T_Planner_T *varargout_2;
  emxArray_creal_T_Planner_T *hip;
  emxArray_real_T_Planner_T *unusedU1;
  emxArray_real_T_Planner_T *k0;
  emxArray_real_T_Planner_T *k1;
  emxArray_real_T_Planner_T *dk0_dc0;
  emxArray_real_T_Planner_T *dk0_dc1;
  emxArray_real_T_Planner_T *dk1_dc0;
  emxArray_real_T_Planner_T *dk1_dc1;
  emxArray_creal_T_Planner_T *hip_0;
  emxArray_real_T_Planner_T *x_0;
  emxArray_creal_T_Planner_T *hip_1;
  emxArray_real_T_Planner_T *x_1;
  emxArray_boolean_T_Planner_T *unusedU1_0;
  emxArray_boolean_T_Planner_T *unusedU1_1;
  emxArray_creal_T_Planner_T *hip_2;
  emxArray_real_T_Planner_T *xnew_0;
  emxArray_creal_T_Planner_T *hip_3;
  emxArray_real_T_Planner_T *xnew_1;
  boolean_T exitg1;
  Planner_emxInit_creal_T(&hip, 1);
  Planner_B.maxiter_b = 100.0 * static_cast<real_T>(x->size[0]);
  Planner_B.loop_ub_ol = FUN_tunableEnvironment->f1->size[0];
  Planner_B.k_p = hip->size[0];
  hip->size[0] = Planner_B.loop_ub_ol;
  Plann_emxEnsureCapacity_creal_T(hip, Planner_B.k_p);
  for (Planner_B.k_p = 0; Planner_B.k_p < Planner_B.loop_ub_ol; Planner_B.k_p++)
  {
    hip->data[Planner_B.k_p].re = FUN_tunableEnvironment->f1->data[Planner_B.k_p];
    hip->data[Planner_B.k_p].im = FUN_tunableEnvironment->f1->data[Planner_B.k_p
      + FUN_tunableEnvironment->f1->size[0]];
  }

  if (2 > FUN_tunableEnvironment->f1->size[0]) {
    Planner_B.e_j = 0;
    Planner_B.d_a = 0;
    Planner_B.g = 0;
    Planner_B.f_e = 0;
  } else {
    Planner_B.e_j = 1;
    Planner_B.d_a = FUN_tunableEnvironment->f1->size[0];
    Planner_B.g = 1;
    Planner_B.f_e = FUN_tunableEnvironment->f1->size[0];
  }

  Planner_emxInit_creal_T(&hip_0, 1);
  if (1 > FUN_tunableEnvironment->f1->size[0] - 1) {
    Planner_B.loop_ub_ol = -1;
  } else {
    Planner_B.loop_ub_ol = FUN_tunableEnvironment->f1->size[0] - 2;
  }

  Planner_B.k_p = hip_0->size[0];
  hip_0->size[0] = Planner_B.loop_ub_ol + 1;
  Plann_emxEnsureCapacity_creal_T(hip_0, Planner_B.k_p);
  for (Planner_B.k_p = 0; Planner_B.k_p <= Planner_B.loop_ub_ol; Planner_B.k_p++)
  {
    hip_0->data[Planner_B.k_p] = hip->data[Planner_B.k_p];
  }

  Planner_emxInit_real_T(&x_0, 1);
  if (1 > FUN_tunableEnvironment->f1->size[0] - 1) {
    Planner_B.loop_ub_ol = -1;
  } else {
    Planner_B.loop_ub_ol = FUN_tunableEnvironment->f1->size[0] - 2;
  }

  Planner_B.k_p = x_0->size[0];
  x_0->size[0] = Planner_B.loop_ub_ol + 1;
  Planne_emxEnsureCapacity_real_T(x_0, Planner_B.k_p);
  for (Planner_B.k_p = 0; Planner_B.k_p <= Planner_B.loop_ub_ol; Planner_B.k_p++)
  {
    x_0->data[Planner_B.k_p] = x->data[Planner_B.k_p];
  }

  Planner_emxInit_creal_T(&hip_1, 1);
  Planner_B.k_p = hip_1->size[0];
  Planner_B.loop_ub_ol = Planner_B.d_a - Planner_B.e_j;
  hip_1->size[0] = Planner_B.loop_ub_ol;
  Plann_emxEnsureCapacity_creal_T(hip_1, Planner_B.k_p);
  for (Planner_B.k_p = 0; Planner_B.k_p < Planner_B.loop_ub_ol; Planner_B.k_p++)
  {
    hip_1->data[Planner_B.k_p] = hip->data[Planner_B.e_j + Planner_B.k_p];
  }

  Planner_emxInit_real_T(&x_1, 1);
  Planner_B.k_p = x_1->size[0];
  Planner_B.loop_ub_ol = Planner_B.f_e - Planner_B.g;
  x_1->size[0] = Planner_B.loop_ub_ol;
  Planne_emxEnsureCapacity_real_T(x_1, Planner_B.k_p);
  for (Planner_B.k_p = 0; Planner_B.k_p < Planner_B.loop_ub_ol; Planner_B.k_p++)
  {
    x_1->data[Planner_B.k_p] = x->data[Planner_B.g + Planner_B.k_p];
  }

  Planner_emxInit_real_T(&unusedU1, 1);
  Planner_emxInit_real_T(&k0, 1);
  Planner_emxInit_real_T(&k1, 1);
  Planner_emxInit_real_T(&dk0_dc0, 1);
  Planner_emxInit_real_T(&dk0_dc1, 1);
  Planner_emxInit_real_T(&dk1_dc0, 1);
  Planner_emxInit_real_T(&dk1_dc1, 1);
  Planner_clothoidG1fit2(hip_0, x_0, hip_1, x_1, k0, k1, unusedU1, dk0_dc0,
    dk0_dc1, dk1_dc0, dk1_dc1);
  Planner_emxFree_real_T(&x_1);
  Planner_emxFree_creal_T(&hip_1);
  Planner_emxFree_real_T(&x_0);
  Planner_emxFree_creal_T(&hip_0);
  if (2 > k0->size[0]) {
    Planner_B.e_j = 0;
  } else {
    Planner_B.e_j = 1;
  }

  Planner_emxInit_real_T(&r, 1);
  if (1 > k1->size[0] - 1) {
    Planner_B.loop_ub_ol = -1;
  } else {
    Planner_B.loop_ub_ol = k1->size[0] - 2;
  }

  Planner_B.k_p = r->size[0];
  r->size[0] = Planner_B.loop_ub_ol + 3;
  Planne_emxEnsureCapacity_real_T(r, Planner_B.k_p);
  r->data[0] = 0.0 - k0->data[0];
  for (Planner_B.k_p = 0; Planner_B.k_p <= Planner_B.loop_ub_ol; Planner_B.k_p++)
  {
    r->data[Planner_B.k_p + 1] = k1->data[Planner_B.k_p] - k0->
      data[Planner_B.e_j + Planner_B.k_p];
  }

  r->data[Planner_B.loop_ub_ol + 2] = k1->data[k1->size[0] - 1];
  if (2 > FUN_tunableEnvironment->f1->size[0] - 1) {
    Planner_B.d_a = 0;
  } else {
    Planner_B.d_a = 1;
  }

  Planner_emxInit_real_T(&Jtri, 2);
  if (1 > FUN_tunableEnvironment->f1->size[0] - 2) {
    Planner_B.loop_ub_ol = -1;
  } else {
    Planner_B.loop_ub_ol = FUN_tunableEnvironment->f1->size[0] - 3;
  }

  Planner_B.k_p = Jtri->size[0] * Jtri->size[1];
  Jtri->size[0] = dk1_dc0->size[0] + 1;
  Jtri->size[1] = 3;
  Planne_emxEnsureCapacity_real_T(Jtri, Planner_B.k_p);
  Planner_B.e_j = dk1_dc0->size[0];
  for (Planner_B.k_p = 0; Planner_B.k_p < Planner_B.e_j; Planner_B.k_p++) {
    Jtri->data[Planner_B.k_p] = dk1_dc0->data[Planner_B.k_p];
  }

  Jtri->data[dk1_dc0->size[0]] = 0.0;
  Jtri->data[Jtri->size[0]] = 0.0 - dk0_dc0->data[0];
  for (Planner_B.k_p = 0; Planner_B.k_p <= Planner_B.loop_ub_ol; Planner_B.k_p++)
  {
    Jtri->data[(Planner_B.k_p + Jtri->size[0]) + 1] = dk1_dc1->
      data[Planner_B.k_p] - dk0_dc0->data[Planner_B.d_a + Planner_B.k_p];
  }

  Jtri->data[(Planner_B.loop_ub_ol + Jtri->size[0]) + 2] = dk1_dc1->
    data[FUN_tunableEnvironment->f1->size[0] - 2];
  Planner_B.loop_ub_ol = dk0_dc1->size[0];
  for (Planner_B.k_p = 0; Planner_B.k_p < Planner_B.loop_ub_ol; Planner_B.k_p++)
  {
    Jtri->data[Planner_B.k_p + (Jtri->size[0] << 1)] = -dk0_dc1->
      data[Planner_B.k_p];
  }

  Planner_emxInit_real_T(&v, 1);
  Jtri->data[dk0_dc1->size[0] + (Jtri->size[0] << 1)] = 0.0;
  Planner_mulJt(Jtri, r, v);
  Planner_B.S_j = 0.0;
  Planner_B.loop_ub_ol = r->size[0];
  for (Planner_B.k_p = 0; Planner_B.k_p < Planner_B.loop_ub_ol; Planner_B.k_p++)
  {
    Planner_B.S_j += r->data[Planner_B.k_p] * r->data[Planner_B.k_p];
  }

  Planner_emxInit_real_T(&dx, 1);
  Planner_emxInit_real_T(&epsx, 1);
  Planner_emxInit_real_T(&epsr, 1);
  Planner_B.lambda_j = 0.0;
  Planner_B.lambdac_f = 0.75;
  Planner_B.iter_a = 0.0;
  Planner_repmat_j(static_cast<real_T>(x->size[0]), epsx);
  Planner_repmat_j(static_cast<real_T>(x->size[0]), epsr);
  Planner_B.k_p = dx->size[0];
  dx->size[0] = epsx->size[0];
  Planne_emxEnsureCapacity_real_T(dx, Planner_B.k_p);
  Planner_B.loop_ub_ol = epsx->size[0];
  for (Planner_B.k_p = 0; Planner_B.k_p < Planner_B.loop_ub_ol; Planner_B.k_p++)
  {
    dx->data[Planner_B.k_p] = epsx->data[Planner_B.k_p];
  }

  Planner_emxInit_real_T(&xnew, 1);
  Planner_emxInit_real_T(&varargout_2, 2);
  Planner_emxInit_boolean_T(&unusedU1_0, 1);
  Planner_emxInit_boolean_T(&unusedU1_1, 1);
  Planner_emxInit_creal_T(&hip_2, 1);
  Planner_emxInit_real_T(&xnew_0, 1);
  Planner_emxInit_creal_T(&hip_3, 1);
  Planner_emxInit_real_T(&xnew_1, 1);
  exitg1 = false;
  while ((!exitg1) && (Planner_B.iter_a < Planner_B.maxiter_b)) {
    Planner_B.k_p = unusedU1->size[0];
    unusedU1->size[0] = dx->size[0];
    Planne_emxEnsureCapacity_real_T(unusedU1, Planner_B.k_p);
    Planner_B.k_p = 0;
    while (Planner_B.k_p <= dx->size[0] - 1) {
      unusedU1->data[Planner_B.k_p] = fabs(dx->data[Planner_B.k_p]);
      Planner_B.k_p++;
    }

    Planner_B.k_p = unusedU1_0->size[0];
    unusedU1_0->size[0] = unusedU1->size[0];
    Pla_emxEnsureCapacity_boolean_T(unusedU1_0, Planner_B.k_p);
    Planner_B.loop_ub_ol = unusedU1->size[0];
    for (Planner_B.k_p = 0; Planner_B.k_p < Planner_B.loop_ub_ol; Planner_B.k_p
         ++) {
      unusedU1_0->data[Planner_B.k_p] = (unusedU1->data[Planner_B.k_p] >=
        epsx->data[Planner_B.k_p]);
    }

    if (Planner_any(unusedU1_0)) {
      Planner_B.k_p = unusedU1->size[0];
      unusedU1->size[0] = r->size[0];
      Planne_emxEnsureCapacity_real_T(unusedU1, Planner_B.k_p);
      Planner_B.k_p = 0;
      while (Planner_B.k_p <= r->size[0] - 1) {
        unusedU1->data[Planner_B.k_p] = fabs(r->data[Planner_B.k_p]);
        Planner_B.k_p++;
      }

      Planner_B.k_p = unusedU1_1->size[0];
      unusedU1_1->size[0] = unusedU1->size[0];
      Pla_emxEnsureCapacity_boolean_T(unusedU1_1, Planner_B.k_p);
      Planner_B.loop_ub_ol = unusedU1->size[0];
      for (Planner_B.k_p = 0; Planner_B.k_p < Planner_B.loop_ub_ol;
           Planner_B.k_p++) {
        unusedU1_1->data[Planner_B.k_p] = (unusedU1->data[Planner_B.k_p] >=
          epsr->data[Planner_B.k_p]);
      }

      if (Planner_any(unusedU1_1)) {
        Planner_B.iter_a++;
        Planner_solveDampenedHessian(Jtri, Planner_B.lambda_j, v, dx);
        Planner_B.k_p = xnew->size[0];
        xnew->size[0] = x->size[0];
        Planne_emxEnsureCapacity_real_T(xnew, Planner_B.k_p);
        Planner_B.loop_ub_ol = x->size[0];
        for (Planner_B.k_p = 0; Planner_B.k_p < Planner_B.loop_ub_ol;
             Planner_B.k_p++) {
          xnew->data[Planner_B.k_p] = x->data[Planner_B.k_p] - dx->
            data[Planner_B.k_p];
        }

        Planner_B.loop_ub_ol = FUN_tunableEnvironment->f1->size[0];
        Planner_B.k_p = hip->size[0];
        hip->size[0] = Planner_B.loop_ub_ol;
        Plann_emxEnsureCapacity_creal_T(hip, Planner_B.k_p);
        for (Planner_B.k_p = 0; Planner_B.k_p < Planner_B.loop_ub_ol;
             Planner_B.k_p++) {
          hip->data[Planner_B.k_p].re = FUN_tunableEnvironment->f1->
            data[Planner_B.k_p];
          hip->data[Planner_B.k_p].im = FUN_tunableEnvironment->f1->
            data[Planner_B.k_p + FUN_tunableEnvironment->f1->size[0]];
        }

        if (2 > FUN_tunableEnvironment->f1->size[0]) {
          Planner_B.e_j = 0;
          Planner_B.d_a = 0;
          Planner_B.g = 0;
          Planner_B.f_e = 0;
        } else {
          Planner_B.e_j = 1;
          Planner_B.d_a = FUN_tunableEnvironment->f1->size[0];
          Planner_B.g = 1;
          Planner_B.f_e = FUN_tunableEnvironment->f1->size[0];
        }

        if (1 > FUN_tunableEnvironment->f1->size[0] - 1) {
          Planner_B.loop_ub_ol = -1;
        } else {
          Planner_B.loop_ub_ol = FUN_tunableEnvironment->f1->size[0] - 2;
        }

        Planner_B.k_p = hip_2->size[0];
        hip_2->size[0] = Planner_B.loop_ub_ol + 1;
        Plann_emxEnsureCapacity_creal_T(hip_2, Planner_B.k_p);
        for (Planner_B.k_p = 0; Planner_B.k_p <= Planner_B.loop_ub_ol;
             Planner_B.k_p++) {
          hip_2->data[Planner_B.k_p] = hip->data[Planner_B.k_p];
        }

        if (1 > FUN_tunableEnvironment->f1->size[0] - 1) {
          Planner_B.loop_ub_ol = -1;
        } else {
          Planner_B.loop_ub_ol = FUN_tunableEnvironment->f1->size[0] - 2;
        }

        Planner_B.k_p = xnew_0->size[0];
        xnew_0->size[0] = Planner_B.loop_ub_ol + 1;
        Planne_emxEnsureCapacity_real_T(xnew_0, Planner_B.k_p);
        for (Planner_B.k_p = 0; Planner_B.k_p <= Planner_B.loop_ub_ol;
             Planner_B.k_p++) {
          xnew_0->data[Planner_B.k_p] = xnew->data[Planner_B.k_p];
        }

        Planner_B.k_p = hip_3->size[0];
        Planner_B.loop_ub_ol = Planner_B.d_a - Planner_B.e_j;
        hip_3->size[0] = Planner_B.loop_ub_ol;
        Plann_emxEnsureCapacity_creal_T(hip_3, Planner_B.k_p);
        for (Planner_B.k_p = 0; Planner_B.k_p < Planner_B.loop_ub_ol;
             Planner_B.k_p++) {
          hip_3->data[Planner_B.k_p] = hip->data[Planner_B.e_j + Planner_B.k_p];
        }

        Planner_B.k_p = xnew_1->size[0];
        Planner_B.loop_ub_ol = Planner_B.f_e - Planner_B.g;
        xnew_1->size[0] = Planner_B.loop_ub_ol;
        Planne_emxEnsureCapacity_real_T(xnew_1, Planner_B.k_p);
        for (Planner_B.k_p = 0; Planner_B.k_p < Planner_B.loop_ub_ol;
             Planner_B.k_p++) {
          xnew_1->data[Planner_B.k_p] = xnew->data[Planner_B.g + Planner_B.k_p];
        }

        Planner_clothoidG1fit2(hip_2, xnew_0, hip_3, xnew_1, k0, k1, unusedU1,
          dk0_dc0, dk0_dc1, dk1_dc0, dk1_dc1);
        if (2 > k0->size[0]) {
          Planner_B.e_j = 0;
        } else {
          Planner_B.e_j = 1;
        }

        if (1 > k1->size[0] - 1) {
          Planner_B.loop_ub_ol = -1;
        } else {
          Planner_B.loop_ub_ol = k1->size[0] - 2;
        }

        Planner_B.k_p = unusedU1->size[0];
        unusedU1->size[0] = Planner_B.loop_ub_ol + 3;
        Planne_emxEnsureCapacity_real_T(unusedU1, Planner_B.k_p);
        unusedU1->data[0] = 0.0 - k0->data[0];
        for (Planner_B.k_p = 0; Planner_B.k_p <= Planner_B.loop_ub_ol;
             Planner_B.k_p++) {
          unusedU1->data[Planner_B.k_p + 1] = k1->data[Planner_B.k_p] - k0->
            data[Planner_B.e_j + Planner_B.k_p];
        }

        unusedU1->data[Planner_B.loop_ub_ol + 2] = k1->data[k1->size[0] - 1];
        if (2 > FUN_tunableEnvironment->f1->size[0] - 1) {
          Planner_B.d_a = 0;
        } else {
          Planner_B.d_a = 1;
        }

        if (1 > FUN_tunableEnvironment->f1->size[0] - 2) {
          Planner_B.loop_ub_ol = -1;
        } else {
          Planner_B.loop_ub_ol = FUN_tunableEnvironment->f1->size[0] - 3;
        }

        Planner_B.k_p = varargout_2->size[0] * varargout_2->size[1];
        varargout_2->size[0] = dk1_dc0->size[0] + 1;
        varargout_2->size[1] = 3;
        Planne_emxEnsureCapacity_real_T(varargout_2, Planner_B.k_p);
        Planner_B.e_j = dk1_dc0->size[0];
        for (Planner_B.k_p = 0; Planner_B.k_p < Planner_B.e_j; Planner_B.k_p++)
        {
          varargout_2->data[Planner_B.k_p] = dk1_dc0->data[Planner_B.k_p];
        }

        varargout_2->data[dk1_dc0->size[0]] = 0.0;
        varargout_2->data[varargout_2->size[0]] = 0.0 - dk0_dc0->data[0];
        for (Planner_B.k_p = 0; Planner_B.k_p <= Planner_B.loop_ub_ol;
             Planner_B.k_p++) {
          varargout_2->data[(Planner_B.k_p + varargout_2->size[0]) + 1] =
            dk1_dc1->data[Planner_B.k_p] - dk0_dc0->data[Planner_B.d_a +
            Planner_B.k_p];
        }

        varargout_2->data[(Planner_B.loop_ub_ol + varargout_2->size[0]) + 2] =
          dk1_dc1->data[FUN_tunableEnvironment->f1->size[0] - 2];
        Planner_B.loop_ub_ol = dk0_dc1->size[0];
        for (Planner_B.k_p = 0; Planner_B.k_p < Planner_B.loop_ub_ol;
             Planner_B.k_p++) {
          varargout_2->data[Planner_B.k_p + (varargout_2->size[0] << 1)] =
            -dk0_dc1->data[Planner_B.k_p];
        }

        varargout_2->data[dk0_dc1->size[0] + (varargout_2->size[0] << 1)] = 0.0;
        Planner_B.unusedU1 = 0.0;
        Planner_B.loop_ub_ol = unusedU1->size[0];
        for (Planner_B.k_p = 0; Planner_B.k_p < Planner_B.loop_ub_ol;
             Planner_B.k_p++) {
          Planner_B.unusedU1 += unusedU1->data[Planner_B.k_p] * unusedU1->
            data[Planner_B.k_p];
        }

        Planner_fletcher(Planner_B.S_j, Planner_B.unusedU1, dx, v, Jtri,
                         &Planner_B.lambda_j, &Planner_B.lambdac_f);
        if (Planner_B.unusedU1 < Planner_B.S_j) {
          Planner_B.S_j = Planner_B.unusedU1;
          Planner_B.k_p = x->size[0];
          x->size[0] = xnew->size[0];
          Planne_emxEnsureCapacity_real_T(x, Planner_B.k_p);
          Planner_B.loop_ub_ol = xnew->size[0];
          for (Planner_B.k_p = 0; Planner_B.k_p < Planner_B.loop_ub_ol;
               Planner_B.k_p++) {
            x->data[Planner_B.k_p] = xnew->data[Planner_B.k_p];
          }

          Planner_B.k_p = r->size[0];
          r->size[0] = unusedU1->size[0];
          Planne_emxEnsureCapacity_real_T(r, Planner_B.k_p);
          Planner_B.loop_ub_ol = unusedU1->size[0];
          for (Planner_B.k_p = 0; Planner_B.k_p < Planner_B.loop_ub_ol;
               Planner_B.k_p++) {
            r->data[Planner_B.k_p] = unusedU1->data[Planner_B.k_p];
          }

          Planner_B.k_p = Jtri->size[0] * Jtri->size[1];
          Jtri->size[0] = varargout_2->size[0];
          Jtri->size[1] = 3;
          Planne_emxEnsureCapacity_real_T(Jtri, Planner_B.k_p);
          Planner_B.loop_ub_ol = varargout_2->size[0] * varargout_2->size[1] - 1;
          for (Planner_B.k_p = 0; Planner_B.k_p <= Planner_B.loop_ub_ol;
               Planner_B.k_p++) {
            Jtri->data[Planner_B.k_p] = varargout_2->data[Planner_B.k_p];
          }

          Planner_mulJt(varargout_2, unusedU1, v);
        }
      } else {
        exitg1 = true;
      }
    } else {
      exitg1 = true;
    }
  }

  Planner_emxFree_real_T(&xnew_1);
  Planner_emxFree_creal_T(&hip_3);
  Planner_emxFree_real_T(&xnew_0);
  Planner_emxFree_creal_T(&hip_2);
  Planner_emxFree_boolean_T(&unusedU1_1);
  Planner_emxFree_boolean_T(&unusedU1_0);
  Planner_emxFree_real_T(&dk1_dc1);
  Planner_emxFree_real_T(&dk1_dc0);
  Planner_emxFree_real_T(&dk0_dc1);
  Planner_emxFree_real_T(&dk0_dc0);
  Planner_emxFree_real_T(&k1);
  Planner_emxFree_real_T(&k0);
  Planner_emxFree_real_T(&unusedU1);
  Planner_emxFree_creal_T(&hip);
  Planner_emxFree_real_T(&varargout_2);
  Planner_emxFree_real_T(&epsr);
  Planner_emxFree_real_T(&epsx);
  Planner_emxFree_real_T(&r);
  Planner_emxFree_real_T(&xnew);
  Planner_emxFree_real_T(&dx);
  Planner_emxFree_real_T(&v);
  Planner_emxFree_real_T(&Jtri);
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_LMFsolve(const cell_wrap_39_Planner_T
  *FUN_tunableEnvironment, emxArray_real_T_Planner_T *x)
{
  emxArray_real_T_Planner_T *Jtri;
  emxArray_real_T_Planner_T *v;
  emxArray_real_T_Planner_T *dx;
  emxArray_real_T_Planner_T *xnew;
  emxArray_real_T_Planner_T *r;
  emxArray_real_T_Planner_T *epsx;
  emxArray_real_T_Planner_T *epsr;
  emxArray_real_T_Planner_T *varargout_2;
  emxArray_creal_T_Planner_T *hip;
  emxArray_real_T_Planner_T *unusedU0;
  emxArray_real_T_Planner_T *k0;
  emxArray_real_T_Planner_T *k1;
  emxArray_real_T_Planner_T *dk0_dc0;
  emxArray_real_T_Planner_T *dk0_dc1;
  emxArray_real_T_Planner_T *dk1_dc0;
  emxArray_real_T_Planner_T *dk1_dc1;
  emxArray_real_T_Planner_T *y;
  emxArray_int32_T_Planner_T *y_0;
  emxArray_creal_T_Planner_T *hip_0;
  emxArray_real_T_Planner_T *x_0;
  emxArray_creal_T_Planner_T *hip_1;
  emxArray_real_T_Planner_T *x_1;
  emxArray_int32_T_Planner_T *FUN_tunableEnvironment_0;
  emxArray_boolean_T_Planner_T *unusedU0_0;
  emxArray_boolean_T_Planner_T *unusedU0_1;
  emxArray_int32_T_Planner_T *y_1;
  emxArray_creal_T_Planner_T *hip_2;
  emxArray_real_T_Planner_T *xnew_0;
  emxArray_creal_T_Planner_T *hip_3;
  emxArray_real_T_Planner_T *xnew_1;
  emxArray_int32_T_Planner_T *FUN_tunableEnvironment_1;
  boolean_T exitg1;
  Planner_emxInit_creal_T(&hip, 1);
  Planner_B.maxiter = 100.0 * static_cast<real_T>(x->size[0]);
  Planner_B.loop_ub_o = FUN_tunableEnvironment->f1->size[0];
  Planner_B.k_i = hip->size[0];
  hip->size[0] = Planner_B.loop_ub_o;
  Plann_emxEnsureCapacity_creal_T(hip, Planner_B.k_i);
  for (Planner_B.k_i = 0; Planner_B.k_i < Planner_B.loop_ub_o; Planner_B.k_i++)
  {
    hip->data[Planner_B.k_i].re = FUN_tunableEnvironment->f1->data[Planner_B.k_i];
    hip->data[Planner_B.k_i].im = FUN_tunableEnvironment->f1->data[Planner_B.k_i
      + FUN_tunableEnvironment->f1->size[0]];
  }

  if (2 > FUN_tunableEnvironment->f1->size[0]) {
    Planner_B.e_o = 0;
    Planner_B.d_l = 0;
  } else {
    Planner_B.e_o = 1;
    Planner_B.d_l = FUN_tunableEnvironment->f1->size[0];
  }

  Planner_emxInit_real_T(&y, 2);
  if (FUN_tunableEnvironment->f1->size[0] - 1 < 2) {
    y->size[0] = 1;
    y->size[1] = 0;
  } else {
    Planner_B.unusedU0 = static_cast<real_T>(FUN_tunableEnvironment->f1->size[0])
      - 1.0;
    Planner_B.k_i = y->size[0] * y->size[1];
    y->size[0] = 1;
    Planner_B.loop_ub_o = static_cast<int32_T>(Planner_B.unusedU0 - 2.0);
    y->size[1] = Planner_B.loop_ub_o + 1;
    Planne_emxEnsureCapacity_real_T(y, Planner_B.k_i);
    for (Planner_B.k_i = 0; Planner_B.k_i <= Planner_B.loop_ub_o; Planner_B.k_i
         ++) {
      y->data[Planner_B.k_i] = static_cast<real_T>(Planner_B.k_i) + 2.0;
    }
  }

  Planner_emxInit_int32_T(&y_0, 1);
  Planner_B.k_i = y_0->size[0];
  y_0->size[0] = y->size[1] + 1;
  Plann_emxEnsureCapacity_int32_T(y_0, Planner_B.k_i);
  Planner_B.loop_ub_o = y->size[1];
  for (Planner_B.k_i = 0; Planner_B.k_i < Planner_B.loop_ub_o; Planner_B.k_i++)
  {
    y_0->data[Planner_B.k_i] = static_cast<int32_T>(y->data[Planner_B.k_i]) - 1;
  }

  Planner_emxInit_creal_T(&hip_0, 1);
  y_0->data[y->size[1]] = 0;
  if (1 > FUN_tunableEnvironment->f1->size[0] - 1) {
    Planner_B.loop_ub_o = -1;
  } else {
    Planner_B.loop_ub_o = FUN_tunableEnvironment->f1->size[0] - 2;
  }

  Planner_B.k_i = hip_0->size[0];
  hip_0->size[0] = Planner_B.loop_ub_o + 1;
  Plann_emxEnsureCapacity_creal_T(hip_0, Planner_B.k_i);
  for (Planner_B.k_i = 0; Planner_B.k_i <= Planner_B.loop_ub_o; Planner_B.k_i++)
  {
    hip_0->data[Planner_B.k_i] = hip->data[Planner_B.k_i];
  }

  Planner_emxInit_real_T(&x_0, 1);
  if (1 > FUN_tunableEnvironment->f1->size[0] - 1) {
    Planner_B.loop_ub_o = -1;
  } else {
    Planner_B.loop_ub_o = FUN_tunableEnvironment->f1->size[0] - 2;
  }

  Planner_B.k_i = x_0->size[0];
  x_0->size[0] = Planner_B.loop_ub_o + 1;
  Planne_emxEnsureCapacity_real_T(x_0, Planner_B.k_i);
  for (Planner_B.k_i = 0; Planner_B.k_i <= Planner_B.loop_ub_o; Planner_B.k_i++)
  {
    x_0->data[Planner_B.k_i] = x->data[Planner_B.k_i];
  }

  Planner_emxInit_creal_T(&hip_1, 1);
  Planner_B.k_i = hip_1->size[0];
  Planner_B.loop_ub_o = Planner_B.d_l - Planner_B.e_o;
  hip_1->size[0] = Planner_B.loop_ub_o;
  Plann_emxEnsureCapacity_creal_T(hip_1, Planner_B.k_i);
  for (Planner_B.k_i = 0; Planner_B.k_i < Planner_B.loop_ub_o; Planner_B.k_i++)
  {
    hip_1->data[Planner_B.k_i] = hip->data[Planner_B.e_o + Planner_B.k_i];
  }

  Planner_emxInit_real_T(&x_1, 1);
  Planner_B.k_i = x_1->size[0];
  x_1->size[0] = y_0->size[0];
  Planne_emxEnsureCapacity_real_T(x_1, Planner_B.k_i);
  Planner_B.loop_ub_o = y_0->size[0];
  for (Planner_B.k_i = 0; Planner_B.k_i < Planner_B.loop_ub_o; Planner_B.k_i++)
  {
    x_1->data[Planner_B.k_i] = x->data[y_0->data[Planner_B.k_i]];
  }

  Planner_emxFree_int32_T(&y_0);
  Planner_emxInit_real_T(&unusedU0, 1);
  Planner_emxInit_real_T(&k0, 1);
  Planner_emxInit_real_T(&k1, 1);
  Planner_emxInit_real_T(&dk0_dc0, 1);
  Planner_emxInit_real_T(&dk0_dc1, 1);
  Planner_emxInit_real_T(&dk1_dc0, 1);
  Planner_emxInit_real_T(&dk1_dc1, 1);
  Planner_clothoidG1fit2(hip_0, x_0, hip_1, x_1, k0, k1, unusedU0, dk0_dc0,
    dk0_dc1, dk1_dc0, dk1_dc1);
  Planner_emxFree_real_T(&x_1);
  Planner_emxFree_creal_T(&hip_1);
  Planner_emxFree_real_T(&x_0);
  Planner_emxFree_creal_T(&hip_0);
  if (2 > k0->size[0]) {
    Planner_B.e_o = 0;
  } else {
    Planner_B.e_o = 1;
  }

  Planner_emxInit_real_T(&r, 1);
  if (1 > k1->size[0] - 1) {
    Planner_B.loop_ub_o = -1;
  } else {
    Planner_B.loop_ub_o = k1->size[0] - 2;
  }

  Planner_B.k_i = r->size[0];
  r->size[0] = Planner_B.loop_ub_o + 2;
  Planne_emxEnsureCapacity_real_T(r, Planner_B.k_i);
  r->data[0] = k1->data[k1->size[0] - 1] - k0->data[0];
  for (Planner_B.k_i = 0; Planner_B.k_i <= Planner_B.loop_ub_o; Planner_B.k_i++)
  {
    r->data[Planner_B.k_i + 1] = k1->data[Planner_B.k_i] - k0->
      data[Planner_B.e_o + Planner_B.k_i];
  }

  if (FUN_tunableEnvironment->f1->size[0] - 2 < 1) {
    y->size[0] = 1;
    y->size[1] = 0;
  } else {
    Planner_B.unusedU0 = static_cast<real_T>(FUN_tunableEnvironment->f1->size[0])
      - 2.0;
    Planner_B.k_i = y->size[0] * y->size[1];
    y->size[0] = 1;
    Planner_B.loop_ub_o = static_cast<int32_T>(Planner_B.unusedU0 - 1.0);
    y->size[1] = Planner_B.loop_ub_o + 1;
    Planne_emxEnsureCapacity_real_T(y, Planner_B.k_i);
    for (Planner_B.k_i = 0; Planner_B.k_i <= Planner_B.loop_ub_o; Planner_B.k_i
         ++) {
      y->data[Planner_B.k_i] = static_cast<real_T>(Planner_B.k_i) + 1.0;
    }
  }

  Planner_emxInit_int32_T(&FUN_tunableEnvironment_0, 1);
  Planner_B.k_i = FUN_tunableEnvironment_0->size[0];
  FUN_tunableEnvironment_0->size[0] = y->size[1] + 1;
  Plann_emxEnsureCapacity_int32_T(FUN_tunableEnvironment_0, Planner_B.k_i);
  FUN_tunableEnvironment_0->data[0] = FUN_tunableEnvironment->f1->size[0] - 2;
  Planner_B.loop_ub_o = y->size[1];
  for (Planner_B.k_i = 0; Planner_B.k_i < Planner_B.loop_ub_o; Planner_B.k_i++)
  {
    FUN_tunableEnvironment_0->data[Planner_B.k_i + 1] = static_cast<int32_T>
      (y->data[Planner_B.k_i]) - 1;
  }

  Planner_emxInit_real_T(&Jtri, 2);
  Planner_B.k_i = Jtri->size[0] * Jtri->size[1];
  Jtri->size[0] = dk1_dc0->size[0];
  Jtri->size[1] = 3;
  Planne_emxEnsureCapacity_real_T(Jtri, Planner_B.k_i);
  Planner_B.loop_ub_o = dk1_dc0->size[0];
  for (Planner_B.k_i = 0; Planner_B.k_i < Planner_B.loop_ub_o; Planner_B.k_i++)
  {
    Jtri->data[Planner_B.k_i] = dk1_dc0->data[Planner_B.k_i];
  }

  Planner_B.loop_ub_o = FUN_tunableEnvironment_0->size[0];
  for (Planner_B.k_i = 0; Planner_B.k_i < Planner_B.loop_ub_o; Planner_B.k_i++)
  {
    Jtri->data[Planner_B.k_i + dk1_dc0->size[0]] = dk1_dc1->
      data[FUN_tunableEnvironment_0->data[Planner_B.k_i]] - dk0_dc0->
      data[Planner_B.k_i];
  }

  Planner_B.loop_ub_o = dk0_dc1->size[0];
  for (Planner_B.k_i = 0; Planner_B.k_i < Planner_B.loop_ub_o; Planner_B.k_i++)
  {
    Jtri->data[(Planner_B.k_i + dk1_dc0->size[0]) +
      FUN_tunableEnvironment_0->size[0]] = -dk0_dc1->data[Planner_B.k_i];
  }

  Planner_emxFree_int32_T(&FUN_tunableEnvironment_0);
  Planner_emxInit_real_T(&v, 1);
  Planner_mulJt(Jtri, r, v);
  Planner_B.S = 0.0;
  Planner_B.loop_ub_o = r->size[0];
  for (Planner_B.k_i = 0; Planner_B.k_i < Planner_B.loop_ub_o; Planner_B.k_i++)
  {
    Planner_B.S += r->data[Planner_B.k_i] * r->data[Planner_B.k_i];
  }

  Planner_emxInit_real_T(&dx, 1);
  Planner_emxInit_real_T(&epsx, 1);
  Planner_emxInit_real_T(&epsr, 1);
  Planner_B.lambda = 0.0;
  Planner_B.lambdac = 0.75;
  Planner_B.iter = 0.0;
  Planner_repmat_j(static_cast<real_T>(x->size[0]), epsx);
  Planner_repmat_j(static_cast<real_T>(x->size[0]), epsr);
  Planner_B.k_i = dx->size[0];
  dx->size[0] = epsx->size[0];
  Planne_emxEnsureCapacity_real_T(dx, Planner_B.k_i);
  Planner_B.loop_ub_o = epsx->size[0];
  for (Planner_B.k_i = 0; Planner_B.k_i < Planner_B.loop_ub_o; Planner_B.k_i++)
  {
    dx->data[Planner_B.k_i] = epsx->data[Planner_B.k_i];
  }

  Planner_emxInit_real_T(&xnew, 1);
  Planner_emxInit_real_T(&varargout_2, 2);
  Planner_emxInit_boolean_T(&unusedU0_0, 1);
  Planner_emxInit_boolean_T(&unusedU0_1, 1);
  Planner_emxInit_int32_T(&y_1, 1);
  Planner_emxInit_creal_T(&hip_2, 1);
  Planner_emxInit_real_T(&xnew_0, 1);
  Planner_emxInit_creal_T(&hip_3, 1);
  Planner_emxInit_real_T(&xnew_1, 1);
  Planner_emxInit_int32_T(&FUN_tunableEnvironment_1, 1);
  exitg1 = false;
  while ((!exitg1) && (Planner_B.iter < Planner_B.maxiter)) {
    Planner_B.k_i = unusedU0->size[0];
    unusedU0->size[0] = dx->size[0];
    Planne_emxEnsureCapacity_real_T(unusedU0, Planner_B.k_i);
    Planner_B.k_i = 0;
    while (Planner_B.k_i <= dx->size[0] - 1) {
      unusedU0->data[Planner_B.k_i] = fabs(dx->data[Planner_B.k_i]);
      Planner_B.k_i++;
    }

    Planner_B.k_i = unusedU0_0->size[0];
    unusedU0_0->size[0] = unusedU0->size[0];
    Pla_emxEnsureCapacity_boolean_T(unusedU0_0, Planner_B.k_i);
    Planner_B.loop_ub_o = unusedU0->size[0];
    for (Planner_B.k_i = 0; Planner_B.k_i < Planner_B.loop_ub_o; Planner_B.k_i++)
    {
      unusedU0_0->data[Planner_B.k_i] = (unusedU0->data[Planner_B.k_i] >=
        epsx->data[Planner_B.k_i]);
    }

    if (Planner_any(unusedU0_0)) {
      Planner_B.k_i = unusedU0->size[0];
      unusedU0->size[0] = r->size[0];
      Planne_emxEnsureCapacity_real_T(unusedU0, Planner_B.k_i);
      Planner_B.k_i = 0;
      while (Planner_B.k_i <= r->size[0] - 1) {
        unusedU0->data[Planner_B.k_i] = fabs(r->data[Planner_B.k_i]);
        Planner_B.k_i++;
      }

      Planner_B.k_i = unusedU0_1->size[0];
      unusedU0_1->size[0] = unusedU0->size[0];
      Pla_emxEnsureCapacity_boolean_T(unusedU0_1, Planner_B.k_i);
      Planner_B.loop_ub_o = unusedU0->size[0];
      for (Planner_B.k_i = 0; Planner_B.k_i < Planner_B.loop_ub_o; Planner_B.k_i
           ++) {
        unusedU0_1->data[Planner_B.k_i] = (unusedU0->data[Planner_B.k_i] >=
          epsr->data[Planner_B.k_i]);
      }

      if (Planner_any(unusedU0_1)) {
        Planner_B.iter++;
        Planner_solveDampenedHessian(Jtri, Planner_B.lambda, v, dx);
        Planner_B.k_i = xnew->size[0];
        xnew->size[0] = x->size[0];
        Planne_emxEnsureCapacity_real_T(xnew, Planner_B.k_i);
        Planner_B.loop_ub_o = x->size[0];
        for (Planner_B.k_i = 0; Planner_B.k_i < Planner_B.loop_ub_o;
             Planner_B.k_i++) {
          xnew->data[Planner_B.k_i] = x->data[Planner_B.k_i] - dx->
            data[Planner_B.k_i];
        }

        Planner_B.loop_ub_o = FUN_tunableEnvironment->f1->size[0];
        Planner_B.k_i = hip->size[0];
        hip->size[0] = Planner_B.loop_ub_o;
        Plann_emxEnsureCapacity_creal_T(hip, Planner_B.k_i);
        for (Planner_B.k_i = 0; Planner_B.k_i < Planner_B.loop_ub_o;
             Planner_B.k_i++) {
          hip->data[Planner_B.k_i].re = FUN_tunableEnvironment->f1->
            data[Planner_B.k_i];
          hip->data[Planner_B.k_i].im = FUN_tunableEnvironment->f1->
            data[Planner_B.k_i + FUN_tunableEnvironment->f1->size[0]];
        }

        if (2 > FUN_tunableEnvironment->f1->size[0]) {
          Planner_B.e_o = 0;
          Planner_B.d_l = 0;
        } else {
          Planner_B.e_o = 1;
          Planner_B.d_l = FUN_tunableEnvironment->f1->size[0];
        }

        if (FUN_tunableEnvironment->f1->size[0] - 1 < 2) {
          y->size[0] = 1;
          y->size[1] = 0;
        } else {
          Planner_B.unusedU0 = static_cast<real_T>(FUN_tunableEnvironment->
            f1->size[0]) - 1.0;
          Planner_B.k_i = y->size[0] * y->size[1];
          y->size[0] = 1;
          Planner_B.loop_ub_o = static_cast<int32_T>(Planner_B.unusedU0 - 2.0);
          y->size[1] = Planner_B.loop_ub_o + 1;
          Planne_emxEnsureCapacity_real_T(y, Planner_B.k_i);
          for (Planner_B.k_i = 0; Planner_B.k_i <= Planner_B.loop_ub_o;
               Planner_B.k_i++) {
            y->data[Planner_B.k_i] = static_cast<real_T>(Planner_B.k_i) + 2.0;
          }
        }

        Planner_B.k_i = y_1->size[0];
        y_1->size[0] = y->size[1] + 1;
        Plann_emxEnsureCapacity_int32_T(y_1, Planner_B.k_i);
        Planner_B.loop_ub_o = y->size[1];
        for (Planner_B.k_i = 0; Planner_B.k_i < Planner_B.loop_ub_o;
             Planner_B.k_i++) {
          y_1->data[Planner_B.k_i] = static_cast<int32_T>(y->data[Planner_B.k_i])
            - 1;
        }

        y_1->data[y->size[1]] = 0;
        if (1 > FUN_tunableEnvironment->f1->size[0] - 1) {
          Planner_B.loop_ub_o = -1;
        } else {
          Planner_B.loop_ub_o = FUN_tunableEnvironment->f1->size[0] - 2;
        }

        Planner_B.k_i = hip_2->size[0];
        hip_2->size[0] = Planner_B.loop_ub_o + 1;
        Plann_emxEnsureCapacity_creal_T(hip_2, Planner_B.k_i);
        for (Planner_B.k_i = 0; Planner_B.k_i <= Planner_B.loop_ub_o;
             Planner_B.k_i++) {
          hip_2->data[Planner_B.k_i] = hip->data[Planner_B.k_i];
        }

        if (1 > FUN_tunableEnvironment->f1->size[0] - 1) {
          Planner_B.loop_ub_o = -1;
        } else {
          Planner_B.loop_ub_o = FUN_tunableEnvironment->f1->size[0] - 2;
        }

        Planner_B.k_i = xnew_0->size[0];
        xnew_0->size[0] = Planner_B.loop_ub_o + 1;
        Planne_emxEnsureCapacity_real_T(xnew_0, Planner_B.k_i);
        for (Planner_B.k_i = 0; Planner_B.k_i <= Planner_B.loop_ub_o;
             Planner_B.k_i++) {
          xnew_0->data[Planner_B.k_i] = xnew->data[Planner_B.k_i];
        }

        Planner_B.k_i = hip_3->size[0];
        Planner_B.loop_ub_o = Planner_B.d_l - Planner_B.e_o;
        hip_3->size[0] = Planner_B.loop_ub_o;
        Plann_emxEnsureCapacity_creal_T(hip_3, Planner_B.k_i);
        for (Planner_B.k_i = 0; Planner_B.k_i < Planner_B.loop_ub_o;
             Planner_B.k_i++) {
          hip_3->data[Planner_B.k_i] = hip->data[Planner_B.e_o + Planner_B.k_i];
        }

        Planner_B.k_i = xnew_1->size[0];
        xnew_1->size[0] = y_1->size[0];
        Planne_emxEnsureCapacity_real_T(xnew_1, Planner_B.k_i);
        Planner_B.loop_ub_o = y_1->size[0];
        for (Planner_B.k_i = 0; Planner_B.k_i < Planner_B.loop_ub_o;
             Planner_B.k_i++) {
          xnew_1->data[Planner_B.k_i] = xnew->data[y_1->data[Planner_B.k_i]];
        }

        Planner_clothoidG1fit2(hip_2, xnew_0, hip_3, xnew_1, k0, k1, unusedU0,
          dk0_dc0, dk0_dc1, dk1_dc0, dk1_dc1);
        if (2 > k0->size[0]) {
          Planner_B.e_o = 0;
        } else {
          Planner_B.e_o = 1;
        }

        if (1 > k1->size[0] - 1) {
          Planner_B.loop_ub_o = -1;
        } else {
          Planner_B.loop_ub_o = k1->size[0] - 2;
        }

        Planner_B.k_i = unusedU0->size[0];
        unusedU0->size[0] = Planner_B.loop_ub_o + 2;
        Planne_emxEnsureCapacity_real_T(unusedU0, Planner_B.k_i);
        unusedU0->data[0] = k1->data[k1->size[0] - 1] - k0->data[0];
        for (Planner_B.k_i = 0; Planner_B.k_i <= Planner_B.loop_ub_o;
             Planner_B.k_i++) {
          unusedU0->data[Planner_B.k_i + 1] = k1->data[Planner_B.k_i] - k0->
            data[Planner_B.e_o + Planner_B.k_i];
        }

        if (FUN_tunableEnvironment->f1->size[0] - 2 < 1) {
          y->size[0] = 1;
          y->size[1] = 0;
        } else {
          Planner_B.unusedU0 = static_cast<real_T>(FUN_tunableEnvironment->
            f1->size[0]) - 2.0;
          Planner_B.k_i = y->size[0] * y->size[1];
          y->size[0] = 1;
          Planner_B.loop_ub_o = static_cast<int32_T>(Planner_B.unusedU0 - 1.0);
          y->size[1] = Planner_B.loop_ub_o + 1;
          Planne_emxEnsureCapacity_real_T(y, Planner_B.k_i);
          for (Planner_B.k_i = 0; Planner_B.k_i <= Planner_B.loop_ub_o;
               Planner_B.k_i++) {
            y->data[Planner_B.k_i] = static_cast<real_T>(Planner_B.k_i) + 1.0;
          }
        }

        Planner_B.k_i = FUN_tunableEnvironment_1->size[0];
        FUN_tunableEnvironment_1->size[0] = y->size[1] + 1;
        Plann_emxEnsureCapacity_int32_T(FUN_tunableEnvironment_1, Planner_B.k_i);
        FUN_tunableEnvironment_1->data[0] = FUN_tunableEnvironment->f1->size[0]
          - 2;
        Planner_B.loop_ub_o = y->size[1];
        for (Planner_B.k_i = 0; Planner_B.k_i < Planner_B.loop_ub_o;
             Planner_B.k_i++) {
          FUN_tunableEnvironment_1->data[Planner_B.k_i + 1] =
            static_cast<int32_T>(y->data[Planner_B.k_i]) - 1;
        }

        Planner_B.k_i = varargout_2->size[0] * varargout_2->size[1];
        varargout_2->size[0] = dk1_dc0->size[0];
        varargout_2->size[1] = 3;
        Planne_emxEnsureCapacity_real_T(varargout_2, Planner_B.k_i);
        Planner_B.loop_ub_o = dk1_dc0->size[0];
        for (Planner_B.k_i = 0; Planner_B.k_i < Planner_B.loop_ub_o;
             Planner_B.k_i++) {
          varargout_2->data[Planner_B.k_i] = dk1_dc0->data[Planner_B.k_i];
        }

        Planner_B.loop_ub_o = FUN_tunableEnvironment_1->size[0];
        for (Planner_B.k_i = 0; Planner_B.k_i < Planner_B.loop_ub_o;
             Planner_B.k_i++) {
          varargout_2->data[Planner_B.k_i + dk1_dc0->size[0]] = dk1_dc1->
            data[FUN_tunableEnvironment_1->data[Planner_B.k_i]] - dk0_dc0->
            data[Planner_B.k_i];
        }

        Planner_B.loop_ub_o = dk0_dc1->size[0];
        for (Planner_B.k_i = 0; Planner_B.k_i < Planner_B.loop_ub_o;
             Planner_B.k_i++) {
          varargout_2->data[(Planner_B.k_i + dk1_dc0->size[0]) +
            FUN_tunableEnvironment_1->size[0]] = -dk0_dc1->data[Planner_B.k_i];
        }

        Planner_B.unusedU0 = 0.0;
        Planner_B.loop_ub_o = unusedU0->size[0];
        for (Planner_B.k_i = 0; Planner_B.k_i < Planner_B.loop_ub_o;
             Planner_B.k_i++) {
          Planner_B.unusedU0 += unusedU0->data[Planner_B.k_i] * unusedU0->
            data[Planner_B.k_i];
        }

        Planner_fletcher(Planner_B.S, Planner_B.unusedU0, dx, v, Jtri,
                         &Planner_B.lambda, &Planner_B.lambdac);
        if (Planner_B.unusedU0 < Planner_B.S) {
          Planner_B.S = Planner_B.unusedU0;
          Planner_B.k_i = x->size[0];
          x->size[0] = xnew->size[0];
          Planne_emxEnsureCapacity_real_T(x, Planner_B.k_i);
          Planner_B.loop_ub_o = xnew->size[0];
          for (Planner_B.k_i = 0; Planner_B.k_i < Planner_B.loop_ub_o;
               Planner_B.k_i++) {
            x->data[Planner_B.k_i] = xnew->data[Planner_B.k_i];
          }

          Planner_B.k_i = r->size[0];
          r->size[0] = unusedU0->size[0];
          Planne_emxEnsureCapacity_real_T(r, Planner_B.k_i);
          Planner_B.loop_ub_o = unusedU0->size[0];
          for (Planner_B.k_i = 0; Planner_B.k_i < Planner_B.loop_ub_o;
               Planner_B.k_i++) {
            r->data[Planner_B.k_i] = unusedU0->data[Planner_B.k_i];
          }

          Planner_B.k_i = Jtri->size[0] * Jtri->size[1];
          Jtri->size[0] = varargout_2->size[0];
          Jtri->size[1] = 3;
          Planne_emxEnsureCapacity_real_T(Jtri, Planner_B.k_i);
          Planner_B.loop_ub_o = varargout_2->size[0] * varargout_2->size[1] - 1;
          for (Planner_B.k_i = 0; Planner_B.k_i <= Planner_B.loop_ub_o;
               Planner_B.k_i++) {
            Jtri->data[Planner_B.k_i] = varargout_2->data[Planner_B.k_i];
          }

          Planner_mulJt(varargout_2, unusedU0, v);
        }
      } else {
        exitg1 = true;
      }
    } else {
      exitg1 = true;
    }
  }

  Planner_emxFree_int32_T(&FUN_tunableEnvironment_1);
  Planner_emxFree_real_T(&xnew_1);
  Planner_emxFree_creal_T(&hip_3);
  Planner_emxFree_real_T(&xnew_0);
  Planner_emxFree_creal_T(&hip_2);
  Planner_emxFree_int32_T(&y_1);
  Planner_emxFree_boolean_T(&unusedU0_1);
  Planner_emxFree_boolean_T(&unusedU0_0);
  Planner_emxFree_real_T(&y);
  Planner_emxFree_real_T(&dk1_dc1);
  Planner_emxFree_real_T(&dk1_dc0);
  Planner_emxFree_real_T(&dk0_dc1);
  Planner_emxFree_real_T(&dk0_dc0);
  Planner_emxFree_real_T(&k1);
  Planner_emxFree_real_T(&k0);
  Planner_emxFree_real_T(&unusedU0);
  Planner_emxFree_creal_T(&hip);
  Planner_emxFree_real_T(&varargout_2);
  Planner_emxFree_real_T(&epsr);
  Planner_emxFree_real_T(&epsx);
  Planner_emxFree_real_T(&r);
  Planner_emxFree_real_T(&xnew);
  Planner_emxFree_real_T(&dx);
  Planner_emxFree_real_T(&v);
  Planner_emxFree_real_T(&Jtri);
}

void PlannerModelClass::Plan_emxFreeStruct_cell_wrap_39(cell_wrap_39_Planner_T
  *pStruct)
{
  Planner_emxFree_real_T(&pStruct->f1);
}

void PlannerModelClass::Plan_emxFreeMatrix_cell_wrap_39(cell_wrap_39_Planner_T
  *pMatrix)
{
  Plan_emxFreeStruct_cell_wrap_39(pMatrix);
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_clothoidG2fitCourse(const
  emxArray_real_T_Planner_T *waypoints, emxArray_real_T_Planner_T *course)
{
  emxArray_creal_T_Planner_T *z;
  emxArray_real_T_Planner_T *r;
  emxArray_real_T_Planner_T *s;
  emxArray_real_T_Planner_T *waypoints_0;
  emxArray_real_T_Planner_T *waypoints_1;
  emxArray_real_T_Planner_T *course_0;
  emxArray_creal_T_Planner_T *Zout;
  emxArray_creal_T_Planner_T *Zout_0;
  emxArray_creal_T_Planner_T *Zout_1;
  emxArray_creal_T_Planner_T *Zout_2;
  emxArray_creal_T_Planner_T *Zout_3;
  emxArray_creal_T_Planner_T *Zout_4;
  emxArray_creal_T_Planner_T *Zout_5;
  emxArray_creal_T_Planner_T *Zout_6;
  emxArray_creal_T_Planner_T *Zout_7;
  emxArray_creal_T_Planner_T *Zout_8;
  emxArray_creal_T_Planner_T *Zout_9;
  emxArray_creal_T_Planner_T *Zout_a;
  emxArray_creal_T_Planner_T *Zout_b;
  emxArray_creal_T_Planner_T *Zout_c;
  emxArray_creal_T_Planner_T *Zout_d;
  emxArray_creal_T_Planner_T *Zout_e;
  emxArray_creal_T_Planner_T *Zout_f;
  emxArray_creal_T_Planner_T *Zout_g;
  emxArray_creal_T_Planner_T *Zout_h;
  emxArray_creal_T_Planner_T *Zout_i;
  emxArray_creal_T_Planner_T *Zout_j;
  emxArray_creal_T_Planner_T *Zout_k;
  emxArray_creal_T_Planner_T *Zout_l;
  emxArray_creal_T_Planner_T *Zout_m;
  emxArray_creal_T_Planner_T *Zout_n;
  emxArray_creal_T_Planner_T *Zout_o;
  emxArray_creal_T_Planner_T *Zout_p;
  emxArray_creal_T_Planner_T *Zout_q;
  emxArray_creal_T_Planner_T *Zout_r;
  emxArray_creal_T_Planner_T *Zout_s;
  Planner_B.i_a = course->size[0];
  course->size[0] = waypoints->size[0];
  Planne_emxEnsureCapacity_real_T(course, Planner_B.i_a);
  Planner_B.loop_ub_as = waypoints->size[0];
  for (Planner_B.i_a = 0; Planner_B.i_a < Planner_B.loop_ub_as; Planner_B.i_a++)
  {
    course->data[Planner_B.i_a] = 0.0;
  }

  if (waypoints->size[0] == 2) {
    Planner_B.x_re = waypoints->data[1] - waypoints->data[0];
    Planner_B.x_im = waypoints->data[waypoints->size[0] + 1] - waypoints->
      data[waypoints->size[0]];
    course->data[0] = rt_atan2d_snf(Planner_B.x_im, Planner_B.x_re);
    course->data[1] = course->data[0];
  } else {
    Planner_emxInit_creal_T(&z, 1);
    Planner_B.loop_ub_as = waypoints->size[0];
    Planner_B.i_a = z->size[0];
    z->size[0] = Planner_B.loop_ub_as;
    Plann_emxEnsureCapacity_creal_T(z, Planner_B.i_a);
    for (Planner_B.i_a = 0; Planner_B.i_a < Planner_B.loop_ub_as; Planner_B.i_a
         ++) {
      z->data[Planner_B.i_a].re = waypoints->data[Planner_B.i_a];
      z->data[Planner_B.i_a].im = waypoints->data[Planner_B.i_a +
        waypoints->size[0]];
    }

    Plan_emxInitMatrix_cell_wrap_38(Planner_B.Zout);
    Planner_emxInit_creal_T(&Zout_s, 2);
    Planner_B.unnamed_idx_1 = z->size[0];
    Planner_B.z = *z;
    Planner_B.iv[0] = 1;
    Planner_B.iv[1] = Planner_B.unnamed_idx_1;
    Planner_B.z.size = &Planner_B.iv[0];
    Planner_B.z.numDimensions = 2;
    Planner_insert(&Planner_B.z, Planner_B.Zout[1].f1);
    Planner_B.unnamed_idx_1 = z->size[0];
    Planner_B.i_a = Zout_s->size[0] * Zout_s->size[1];
    Zout_s->size[0] = 1;
    Zout_s->size[1] = Planner_B.Zout[1].f1->size[1];
    Plann_emxEnsureCapacity_creal_T(Zout_s, Planner_B.i_a);
    Planner_B.loop_ub_as = Planner_B.Zout[1].f1->size[0] * Planner_B.Zout[1].
      f1->size[1];
    for (Planner_B.i_a = 0; Planner_B.i_a < Planner_B.loop_ub_as; Planner_B.i_a
         ++) {
      Zout_s->data[Planner_B.i_a] = Planner_B.Zout[1].f1->data[Planner_B.i_a];
    }

    Planner_emxInit_creal_T(&Zout_r, 2);
    Planner_B.z = *z;
    Planner_B.iv1[0] = 1;
    Planner_B.iv1[1] = Planner_B.unnamed_idx_1;
    Planner_B.z.size = &Planner_B.iv1[0];
    Planner_B.z.numDimensions = 2;
    Planner_optimize(Zout_s, &Planner_B.z, Planner_B.Zout[1].f1);
    Planner_B.unnamed_idx_1 = z->size[0];
    Planner_B.i_a = Zout_r->size[0] * Zout_r->size[1];
    Zout_r->size[0] = 1;
    Zout_r->size[1] = Planner_B.Zout[1].f1->size[1];
    Plann_emxEnsureCapacity_creal_T(Zout_r, Planner_B.i_a);
    Planner_B.loop_ub_as = Planner_B.Zout[1].f1->size[0] * Planner_B.Zout[1].
      f1->size[1];
    Planner_emxFree_creal_T(&Zout_s);
    for (Planner_B.i_a = 0; Planner_B.i_a < Planner_B.loop_ub_as; Planner_B.i_a
         ++) {
      Zout_r->data[Planner_B.i_a] = Planner_B.Zout[1].f1->data[Planner_B.i_a];
    }

    Planner_emxInit_creal_T(&Zout_q, 2);
    Planner_B.z = *z;
    Planner_B.iv2[0] = 1;
    Planner_B.iv2[1] = Planner_B.unnamed_idx_1;
    Planner_B.z.size = &Planner_B.iv2[0];
    Planner_B.z.numDimensions = 2;
    Planner_optimize(Zout_r, &Planner_B.z, Planner_B.Zout[1].f1);
    Planner_B.unnamed_idx_1 = z->size[0];
    Planner_B.i_a = Zout_q->size[0] * Zout_q->size[1];
    Zout_q->size[0] = 1;
    Zout_q->size[1] = Planner_B.Zout[1].f1->size[1];
    Plann_emxEnsureCapacity_creal_T(Zout_q, Planner_B.i_a);
    Planner_B.loop_ub_as = Planner_B.Zout[1].f1->size[0] * Planner_B.Zout[1].
      f1->size[1];
    Planner_emxFree_creal_T(&Zout_r);
    for (Planner_B.i_a = 0; Planner_B.i_a < Planner_B.loop_ub_as; Planner_B.i_a
         ++) {
      Zout_q->data[Planner_B.i_a] = Planner_B.Zout[1].f1->data[Planner_B.i_a];
    }

    Planner_emxInit_creal_T(&Zout_p, 2);
    Planner_B.z = *z;
    Planner_B.iv3[0] = 1;
    Planner_B.iv3[1] = Planner_B.unnamed_idx_1;
    Planner_B.z.size = &Planner_B.iv3[0];
    Planner_B.z.numDimensions = 2;
    Planner_optimize(Zout_q, &Planner_B.z, Planner_B.Zout[1].f1);
    Planner_insert(Planner_B.Zout[1].f1, Planner_B.Zout[2].f1);
    Planner_B.unnamed_idx_1 = z->size[0];
    Planner_B.i_a = Zout_p->size[0] * Zout_p->size[1];
    Zout_p->size[0] = 1;
    Zout_p->size[1] = Planner_B.Zout[2].f1->size[1];
    Plann_emxEnsureCapacity_creal_T(Zout_p, Planner_B.i_a);
    Planner_B.loop_ub_as = Planner_B.Zout[2].f1->size[0] * Planner_B.Zout[2].
      f1->size[1];
    Planner_emxFree_creal_T(&Zout_q);
    for (Planner_B.i_a = 0; Planner_B.i_a < Planner_B.loop_ub_as; Planner_B.i_a
         ++) {
      Zout_p->data[Planner_B.i_a] = Planner_B.Zout[2].f1->data[Planner_B.i_a];
    }

    Planner_emxInit_creal_T(&Zout_o, 2);
    Planner_B.z = *z;
    Planner_B.iv4[0] = 1;
    Planner_B.iv4[1] = Planner_B.unnamed_idx_1;
    Planner_B.z.size = &Planner_B.iv4[0];
    Planner_B.z.numDimensions = 2;
    Planner_optimize(Zout_p, &Planner_B.z, Planner_B.Zout[2].f1);
    Planner_B.unnamed_idx_1 = z->size[0];
    Planner_B.i_a = Zout_o->size[0] * Zout_o->size[1];
    Zout_o->size[0] = 1;
    Zout_o->size[1] = Planner_B.Zout[2].f1->size[1];
    Plann_emxEnsureCapacity_creal_T(Zout_o, Planner_B.i_a);
    Planner_B.loop_ub_as = Planner_B.Zout[2].f1->size[0] * Planner_B.Zout[2].
      f1->size[1];
    Planner_emxFree_creal_T(&Zout_p);
    for (Planner_B.i_a = 0; Planner_B.i_a < Planner_B.loop_ub_as; Planner_B.i_a
         ++) {
      Zout_o->data[Planner_B.i_a] = Planner_B.Zout[2].f1->data[Planner_B.i_a];
    }

    Planner_emxInit_creal_T(&Zout_n, 2);
    Planner_B.z = *z;
    Planner_B.iv5[0] = 1;
    Planner_B.iv5[1] = Planner_B.unnamed_idx_1;
    Planner_B.z.size = &Planner_B.iv5[0];
    Planner_B.z.numDimensions = 2;
    Planner_optimize(Zout_o, &Planner_B.z, Planner_B.Zout[2].f1);
    Planner_B.unnamed_idx_1 = z->size[0];
    Planner_B.i_a = Zout_n->size[0] * Zout_n->size[1];
    Zout_n->size[0] = 1;
    Zout_n->size[1] = Planner_B.Zout[2].f1->size[1];
    Plann_emxEnsureCapacity_creal_T(Zout_n, Planner_B.i_a);
    Planner_B.loop_ub_as = Planner_B.Zout[2].f1->size[0] * Planner_B.Zout[2].
      f1->size[1];
    Planner_emxFree_creal_T(&Zout_o);
    for (Planner_B.i_a = 0; Planner_B.i_a < Planner_B.loop_ub_as; Planner_B.i_a
         ++) {
      Zout_n->data[Planner_B.i_a] = Planner_B.Zout[2].f1->data[Planner_B.i_a];
    }

    Planner_emxInit_creal_T(&Zout_m, 2);
    Planner_B.z = *z;
    Planner_B.iv6[0] = 1;
    Planner_B.iv6[1] = Planner_B.unnamed_idx_1;
    Planner_B.z.size = &Planner_B.iv6[0];
    Planner_B.z.numDimensions = 2;
    Planner_optimize(Zout_n, &Planner_B.z, Planner_B.Zout[2].f1);
    Planner_insert(Planner_B.Zout[2].f1, Planner_B.Zout[3].f1);
    Planner_B.unnamed_idx_1 = z->size[0];
    Planner_B.i_a = Zout_m->size[0] * Zout_m->size[1];
    Zout_m->size[0] = 1;
    Zout_m->size[1] = Planner_B.Zout[3].f1->size[1];
    Plann_emxEnsureCapacity_creal_T(Zout_m, Planner_B.i_a);
    Planner_B.loop_ub_as = Planner_B.Zout[3].f1->size[0] * Planner_B.Zout[3].
      f1->size[1];
    Planner_emxFree_creal_T(&Zout_n);
    for (Planner_B.i_a = 0; Planner_B.i_a < Planner_B.loop_ub_as; Planner_B.i_a
         ++) {
      Zout_m->data[Planner_B.i_a] = Planner_B.Zout[3].f1->data[Planner_B.i_a];
    }

    Planner_emxInit_creal_T(&Zout_l, 2);
    Planner_B.z = *z;
    Planner_B.iv7[0] = 1;
    Planner_B.iv7[1] = Planner_B.unnamed_idx_1;
    Planner_B.z.size = &Planner_B.iv7[0];
    Planner_B.z.numDimensions = 2;
    Planner_optimize(Zout_m, &Planner_B.z, Planner_B.Zout[3].f1);
    Planner_B.unnamed_idx_1 = z->size[0];
    Planner_B.i_a = Zout_l->size[0] * Zout_l->size[1];
    Zout_l->size[0] = 1;
    Zout_l->size[1] = Planner_B.Zout[3].f1->size[1];
    Plann_emxEnsureCapacity_creal_T(Zout_l, Planner_B.i_a);
    Planner_B.loop_ub_as = Planner_B.Zout[3].f1->size[0] * Planner_B.Zout[3].
      f1->size[1];
    Planner_emxFree_creal_T(&Zout_m);
    for (Planner_B.i_a = 0; Planner_B.i_a < Planner_B.loop_ub_as; Planner_B.i_a
         ++) {
      Zout_l->data[Planner_B.i_a] = Planner_B.Zout[3].f1->data[Planner_B.i_a];
    }

    Planner_emxInit_creal_T(&Zout_k, 2);
    Planner_B.z = *z;
    Planner_B.iv8[0] = 1;
    Planner_B.iv8[1] = Planner_B.unnamed_idx_1;
    Planner_B.z.size = &Planner_B.iv8[0];
    Planner_B.z.numDimensions = 2;
    Planner_optimize(Zout_l, &Planner_B.z, Planner_B.Zout[3].f1);
    Planner_B.unnamed_idx_1 = z->size[0];
    Planner_B.i_a = Zout_k->size[0] * Zout_k->size[1];
    Zout_k->size[0] = 1;
    Zout_k->size[1] = Planner_B.Zout[3].f1->size[1];
    Plann_emxEnsureCapacity_creal_T(Zout_k, Planner_B.i_a);
    Planner_B.loop_ub_as = Planner_B.Zout[3].f1->size[0] * Planner_B.Zout[3].
      f1->size[1];
    Planner_emxFree_creal_T(&Zout_l);
    for (Planner_B.i_a = 0; Planner_B.i_a < Planner_B.loop_ub_as; Planner_B.i_a
         ++) {
      Zout_k->data[Planner_B.i_a] = Planner_B.Zout[3].f1->data[Planner_B.i_a];
    }

    Planner_emxInit_creal_T(&Zout_j, 2);
    Planner_B.z = *z;
    Planner_B.iv9[0] = 1;
    Planner_B.iv9[1] = Planner_B.unnamed_idx_1;
    Planner_B.z.size = &Planner_B.iv9[0];
    Planner_B.z.numDimensions = 2;
    Planner_optimize(Zout_k, &Planner_B.z, Planner_B.Zout[3].f1);
    Planner_insert(Planner_B.Zout[3].f1, Planner_B.Zout[4].f1);
    Planner_B.unnamed_idx_1 = z->size[0];
    Planner_B.i_a = Zout_j->size[0] * Zout_j->size[1];
    Zout_j->size[0] = 1;
    Zout_j->size[1] = Planner_B.Zout[4].f1->size[1];
    Plann_emxEnsureCapacity_creal_T(Zout_j, Planner_B.i_a);
    Planner_B.loop_ub_as = Planner_B.Zout[4].f1->size[0] * Planner_B.Zout[4].
      f1->size[1];
    Planner_emxFree_creal_T(&Zout_k);
    for (Planner_B.i_a = 0; Planner_B.i_a < Planner_B.loop_ub_as; Planner_B.i_a
         ++) {
      Zout_j->data[Planner_B.i_a] = Planner_B.Zout[4].f1->data[Planner_B.i_a];
    }

    Planner_emxInit_creal_T(&Zout_i, 2);
    Planner_B.z = *z;
    Planner_B.iv10[0] = 1;
    Planner_B.iv10[1] = Planner_B.unnamed_idx_1;
    Planner_B.z.size = &Planner_B.iv10[0];
    Planner_B.z.numDimensions = 2;
    Planner_optimize(Zout_j, &Planner_B.z, Planner_B.Zout[4].f1);
    Planner_B.unnamed_idx_1 = z->size[0];
    Planner_B.i_a = Zout_i->size[0] * Zout_i->size[1];
    Zout_i->size[0] = 1;
    Zout_i->size[1] = Planner_B.Zout[4].f1->size[1];
    Plann_emxEnsureCapacity_creal_T(Zout_i, Planner_B.i_a);
    Planner_B.loop_ub_as = Planner_B.Zout[4].f1->size[0] * Planner_B.Zout[4].
      f1->size[1];
    Planner_emxFree_creal_T(&Zout_j);
    for (Planner_B.i_a = 0; Planner_B.i_a < Planner_B.loop_ub_as; Planner_B.i_a
         ++) {
      Zout_i->data[Planner_B.i_a] = Planner_B.Zout[4].f1->data[Planner_B.i_a];
    }

    Planner_emxInit_creal_T(&Zout_h, 2);
    Planner_B.z = *z;
    Planner_B.iv11[0] = 1;
    Planner_B.iv11[1] = Planner_B.unnamed_idx_1;
    Planner_B.z.size = &Planner_B.iv11[0];
    Planner_B.z.numDimensions = 2;
    Planner_optimize(Zout_i, &Planner_B.z, Planner_B.Zout[4].f1);
    Planner_B.unnamed_idx_1 = z->size[0];
    Planner_B.i_a = Zout_h->size[0] * Zout_h->size[1];
    Zout_h->size[0] = 1;
    Zout_h->size[1] = Planner_B.Zout[4].f1->size[1];
    Plann_emxEnsureCapacity_creal_T(Zout_h, Planner_B.i_a);
    Planner_B.loop_ub_as = Planner_B.Zout[4].f1->size[0] * Planner_B.Zout[4].
      f1->size[1];
    Planner_emxFree_creal_T(&Zout_i);
    for (Planner_B.i_a = 0; Planner_B.i_a < Planner_B.loop_ub_as; Planner_B.i_a
         ++) {
      Zout_h->data[Planner_B.i_a] = Planner_B.Zout[4].f1->data[Planner_B.i_a];
    }

    Planner_emxInit_creal_T(&Zout_g, 2);
    Planner_B.z = *z;
    Planner_B.iv12[0] = 1;
    Planner_B.iv12[1] = Planner_B.unnamed_idx_1;
    Planner_B.z.size = &Planner_B.iv12[0];
    Planner_B.z.numDimensions = 2;
    Planner_optimize(Zout_h, &Planner_B.z, Planner_B.Zout[4].f1);
    Planner_insert(Planner_B.Zout[4].f1, Planner_B.Zout[5].f1);
    Planner_B.unnamed_idx_1 = z->size[0];
    Planner_B.i_a = Zout_g->size[0] * Zout_g->size[1];
    Zout_g->size[0] = 1;
    Zout_g->size[1] = Planner_B.Zout[5].f1->size[1];
    Plann_emxEnsureCapacity_creal_T(Zout_g, Planner_B.i_a);
    Planner_B.loop_ub_as = Planner_B.Zout[5].f1->size[0] * Planner_B.Zout[5].
      f1->size[1];
    Planner_emxFree_creal_T(&Zout_h);
    for (Planner_B.i_a = 0; Planner_B.i_a < Planner_B.loop_ub_as; Planner_B.i_a
         ++) {
      Zout_g->data[Planner_B.i_a] = Planner_B.Zout[5].f1->data[Planner_B.i_a];
    }

    Planner_emxInit_creal_T(&Zout_f, 2);
    Planner_B.z = *z;
    Planner_B.iv13[0] = 1;
    Planner_B.iv13[1] = Planner_B.unnamed_idx_1;
    Planner_B.z.size = &Planner_B.iv13[0];
    Planner_B.z.numDimensions = 2;
    Planner_optimize(Zout_g, &Planner_B.z, Planner_B.Zout[5].f1);
    Planner_B.unnamed_idx_1 = z->size[0];
    Planner_B.i_a = Zout_f->size[0] * Zout_f->size[1];
    Zout_f->size[0] = 1;
    Zout_f->size[1] = Planner_B.Zout[5].f1->size[1];
    Plann_emxEnsureCapacity_creal_T(Zout_f, Planner_B.i_a);
    Planner_B.loop_ub_as = Planner_B.Zout[5].f1->size[0] * Planner_B.Zout[5].
      f1->size[1];
    Planner_emxFree_creal_T(&Zout_g);
    for (Planner_B.i_a = 0; Planner_B.i_a < Planner_B.loop_ub_as; Planner_B.i_a
         ++) {
      Zout_f->data[Planner_B.i_a] = Planner_B.Zout[5].f1->data[Planner_B.i_a];
    }

    Planner_emxInit_creal_T(&Zout_e, 2);
    Planner_B.z = *z;
    Planner_B.iv14[0] = 1;
    Planner_B.iv14[1] = Planner_B.unnamed_idx_1;
    Planner_B.z.size = &Planner_B.iv14[0];
    Planner_B.z.numDimensions = 2;
    Planner_optimize(Zout_f, &Planner_B.z, Planner_B.Zout[5].f1);
    Planner_B.unnamed_idx_1 = z->size[0];
    Planner_B.i_a = Zout_e->size[0] * Zout_e->size[1];
    Zout_e->size[0] = 1;
    Zout_e->size[1] = Planner_B.Zout[5].f1->size[1];
    Plann_emxEnsureCapacity_creal_T(Zout_e, Planner_B.i_a);
    Planner_B.loop_ub_as = Planner_B.Zout[5].f1->size[0] * Planner_B.Zout[5].
      f1->size[1];
    Planner_emxFree_creal_T(&Zout_f);
    for (Planner_B.i_a = 0; Planner_B.i_a < Planner_B.loop_ub_as; Planner_B.i_a
         ++) {
      Zout_e->data[Planner_B.i_a] = Planner_B.Zout[5].f1->data[Planner_B.i_a];
    }

    Planner_emxInit_creal_T(&Zout_d, 2);
    Planner_B.z = *z;
    Planner_B.iv15[0] = 1;
    Planner_B.iv15[1] = Planner_B.unnamed_idx_1;
    Planner_B.z.size = &Planner_B.iv15[0];
    Planner_B.z.numDimensions = 2;
    Planner_optimize(Zout_e, &Planner_B.z, Planner_B.Zout[5].f1);
    Planner_insert(Planner_B.Zout[5].f1, Planner_B.Zout[6].f1);
    Planner_B.unnamed_idx_1 = z->size[0];
    Planner_B.i_a = Zout_d->size[0] * Zout_d->size[1];
    Zout_d->size[0] = 1;
    Zout_d->size[1] = Planner_B.Zout[6].f1->size[1];
    Plann_emxEnsureCapacity_creal_T(Zout_d, Planner_B.i_a);
    Planner_B.loop_ub_as = Planner_B.Zout[6].f1->size[0] * Planner_B.Zout[6].
      f1->size[1];
    Planner_emxFree_creal_T(&Zout_e);
    for (Planner_B.i_a = 0; Planner_B.i_a < Planner_B.loop_ub_as; Planner_B.i_a
         ++) {
      Zout_d->data[Planner_B.i_a] = Planner_B.Zout[6].f1->data[Planner_B.i_a];
    }

    Planner_emxInit_creal_T(&Zout_c, 2);
    Planner_B.z = *z;
    Planner_B.iv16[0] = 1;
    Planner_B.iv16[1] = Planner_B.unnamed_idx_1;
    Planner_B.z.size = &Planner_B.iv16[0];
    Planner_B.z.numDimensions = 2;
    Planner_optimize(Zout_d, &Planner_B.z, Planner_B.Zout[6].f1);
    Planner_B.unnamed_idx_1 = z->size[0];
    Planner_B.i_a = Zout_c->size[0] * Zout_c->size[1];
    Zout_c->size[0] = 1;
    Zout_c->size[1] = Planner_B.Zout[6].f1->size[1];
    Plann_emxEnsureCapacity_creal_T(Zout_c, Planner_B.i_a);
    Planner_B.loop_ub_as = Planner_B.Zout[6].f1->size[0] * Planner_B.Zout[6].
      f1->size[1];
    Planner_emxFree_creal_T(&Zout_d);
    for (Planner_B.i_a = 0; Planner_B.i_a < Planner_B.loop_ub_as; Planner_B.i_a
         ++) {
      Zout_c->data[Planner_B.i_a] = Planner_B.Zout[6].f1->data[Planner_B.i_a];
    }

    Planner_emxInit_creal_T(&Zout_b, 2);
    Planner_B.z = *z;
    Planner_B.iv17[0] = 1;
    Planner_B.iv17[1] = Planner_B.unnamed_idx_1;
    Planner_B.z.size = &Planner_B.iv17[0];
    Planner_B.z.numDimensions = 2;
    Planner_optimize(Zout_c, &Planner_B.z, Planner_B.Zout[6].f1);
    Planner_B.unnamed_idx_1 = z->size[0];
    Planner_B.i_a = Zout_b->size[0] * Zout_b->size[1];
    Zout_b->size[0] = 1;
    Zout_b->size[1] = Planner_B.Zout[6].f1->size[1];
    Plann_emxEnsureCapacity_creal_T(Zout_b, Planner_B.i_a);
    Planner_B.loop_ub_as = Planner_B.Zout[6].f1->size[0] * Planner_B.Zout[6].
      f1->size[1];
    Planner_emxFree_creal_T(&Zout_c);
    for (Planner_B.i_a = 0; Planner_B.i_a < Planner_B.loop_ub_as; Planner_B.i_a
         ++) {
      Zout_b->data[Planner_B.i_a] = Planner_B.Zout[6].f1->data[Planner_B.i_a];
    }

    Planner_emxInit_creal_T(&Zout_a, 2);
    Planner_B.z = *z;
    Planner_B.iv18[0] = 1;
    Planner_B.iv18[1] = Planner_B.unnamed_idx_1;
    Planner_B.z.size = &Planner_B.iv18[0];
    Planner_B.z.numDimensions = 2;
    Planner_optimize(Zout_b, &Planner_B.z, Planner_B.Zout[6].f1);
    Planner_insert(Planner_B.Zout[6].f1, Planner_B.Zout[7].f1);
    Planner_B.unnamed_idx_1 = z->size[0];
    Planner_B.i_a = Zout_a->size[0] * Zout_a->size[1];
    Zout_a->size[0] = 1;
    Zout_a->size[1] = Planner_B.Zout[7].f1->size[1];
    Plann_emxEnsureCapacity_creal_T(Zout_a, Planner_B.i_a);
    Planner_B.loop_ub_as = Planner_B.Zout[7].f1->size[0] * Planner_B.Zout[7].
      f1->size[1];
    Planner_emxFree_creal_T(&Zout_b);
    for (Planner_B.i_a = 0; Planner_B.i_a < Planner_B.loop_ub_as; Planner_B.i_a
         ++) {
      Zout_a->data[Planner_B.i_a] = Planner_B.Zout[7].f1->data[Planner_B.i_a];
    }

    Planner_emxInit_creal_T(&Zout_9, 2);
    Planner_B.z = *z;
    Planner_B.iv19[0] = 1;
    Planner_B.iv19[1] = Planner_B.unnamed_idx_1;
    Planner_B.z.size = &Planner_B.iv19[0];
    Planner_B.z.numDimensions = 2;
    Planner_optimize(Zout_a, &Planner_B.z, Planner_B.Zout[7].f1);
    Planner_B.unnamed_idx_1 = z->size[0];
    Planner_B.i_a = Zout_9->size[0] * Zout_9->size[1];
    Zout_9->size[0] = 1;
    Zout_9->size[1] = Planner_B.Zout[7].f1->size[1];
    Plann_emxEnsureCapacity_creal_T(Zout_9, Planner_B.i_a);
    Planner_B.loop_ub_as = Planner_B.Zout[7].f1->size[0] * Planner_B.Zout[7].
      f1->size[1];
    Planner_emxFree_creal_T(&Zout_a);
    for (Planner_B.i_a = 0; Planner_B.i_a < Planner_B.loop_ub_as; Planner_B.i_a
         ++) {
      Zout_9->data[Planner_B.i_a] = Planner_B.Zout[7].f1->data[Planner_B.i_a];
    }

    Planner_emxInit_creal_T(&Zout_8, 2);
    Planner_B.z = *z;
    Planner_B.iv20[0] = 1;
    Planner_B.iv20[1] = Planner_B.unnamed_idx_1;
    Planner_B.z.size = &Planner_B.iv20[0];
    Planner_B.z.numDimensions = 2;
    Planner_optimize(Zout_9, &Planner_B.z, Planner_B.Zout[7].f1);
    Planner_B.unnamed_idx_1 = z->size[0];
    Planner_B.i_a = Zout_8->size[0] * Zout_8->size[1];
    Zout_8->size[0] = 1;
    Zout_8->size[1] = Planner_B.Zout[7].f1->size[1];
    Plann_emxEnsureCapacity_creal_T(Zout_8, Planner_B.i_a);
    Planner_B.loop_ub_as = Planner_B.Zout[7].f1->size[0] * Planner_B.Zout[7].
      f1->size[1];
    Planner_emxFree_creal_T(&Zout_9);
    for (Planner_B.i_a = 0; Planner_B.i_a < Planner_B.loop_ub_as; Planner_B.i_a
         ++) {
      Zout_8->data[Planner_B.i_a] = Planner_B.Zout[7].f1->data[Planner_B.i_a];
    }

    Planner_emxInit_creal_T(&Zout_7, 2);
    Planner_B.z = *z;
    Planner_B.iv21[0] = 1;
    Planner_B.iv21[1] = Planner_B.unnamed_idx_1;
    Planner_B.z.size = &Planner_B.iv21[0];
    Planner_B.z.numDimensions = 2;
    Planner_optimize(Zout_8, &Planner_B.z, Planner_B.Zout[7].f1);
    Planner_insert(Planner_B.Zout[7].f1, Planner_B.Zout[8].f1);
    Planner_B.unnamed_idx_1 = z->size[0];
    Planner_B.i_a = Zout_7->size[0] * Zout_7->size[1];
    Zout_7->size[0] = 1;
    Zout_7->size[1] = Planner_B.Zout[8].f1->size[1];
    Plann_emxEnsureCapacity_creal_T(Zout_7, Planner_B.i_a);
    Planner_B.loop_ub_as = Planner_B.Zout[8].f1->size[0] * Planner_B.Zout[8].
      f1->size[1];
    Planner_emxFree_creal_T(&Zout_8);
    for (Planner_B.i_a = 0; Planner_B.i_a < Planner_B.loop_ub_as; Planner_B.i_a
         ++) {
      Zout_7->data[Planner_B.i_a] = Planner_B.Zout[8].f1->data[Planner_B.i_a];
    }

    Planner_emxInit_creal_T(&Zout_6, 2);
    Planner_B.z = *z;
    Planner_B.iv22[0] = 1;
    Planner_B.iv22[1] = Planner_B.unnamed_idx_1;
    Planner_B.z.size = &Planner_B.iv22[0];
    Planner_B.z.numDimensions = 2;
    Planner_optimize(Zout_7, &Planner_B.z, Planner_B.Zout[8].f1);
    Planner_B.unnamed_idx_1 = z->size[0];
    Planner_B.i_a = Zout_6->size[0] * Zout_6->size[1];
    Zout_6->size[0] = 1;
    Zout_6->size[1] = Planner_B.Zout[8].f1->size[1];
    Plann_emxEnsureCapacity_creal_T(Zout_6, Planner_B.i_a);
    Planner_B.loop_ub_as = Planner_B.Zout[8].f1->size[0] * Planner_B.Zout[8].
      f1->size[1];
    Planner_emxFree_creal_T(&Zout_7);
    for (Planner_B.i_a = 0; Planner_B.i_a < Planner_B.loop_ub_as; Planner_B.i_a
         ++) {
      Zout_6->data[Planner_B.i_a] = Planner_B.Zout[8].f1->data[Planner_B.i_a];
    }

    Planner_emxInit_creal_T(&Zout_5, 2);
    Planner_B.z = *z;
    Planner_B.iv23[0] = 1;
    Planner_B.iv23[1] = Planner_B.unnamed_idx_1;
    Planner_B.z.size = &Planner_B.iv23[0];
    Planner_B.z.numDimensions = 2;
    Planner_optimize(Zout_6, &Planner_B.z, Planner_B.Zout[8].f1);
    Planner_B.unnamed_idx_1 = z->size[0];
    Planner_B.i_a = Zout_5->size[0] * Zout_5->size[1];
    Zout_5->size[0] = 1;
    Zout_5->size[1] = Planner_B.Zout[8].f1->size[1];
    Plann_emxEnsureCapacity_creal_T(Zout_5, Planner_B.i_a);
    Planner_B.loop_ub_as = Planner_B.Zout[8].f1->size[0] * Planner_B.Zout[8].
      f1->size[1];
    Planner_emxFree_creal_T(&Zout_6);
    for (Planner_B.i_a = 0; Planner_B.i_a < Planner_B.loop_ub_as; Planner_B.i_a
         ++) {
      Zout_5->data[Planner_B.i_a] = Planner_B.Zout[8].f1->data[Planner_B.i_a];
    }

    Planner_emxInit_creal_T(&Zout_4, 2);
    Planner_B.z = *z;
    Planner_B.iv24[0] = 1;
    Planner_B.iv24[1] = Planner_B.unnamed_idx_1;
    Planner_B.z.size = &Planner_B.iv24[0];
    Planner_B.z.numDimensions = 2;
    Planner_optimize(Zout_5, &Planner_B.z, Planner_B.Zout[8].f1);
    Planner_insert(Planner_B.Zout[8].f1, Planner_B.Zout[9].f1);
    Planner_B.unnamed_idx_1 = z->size[0];
    Planner_B.i_a = Zout_4->size[0] * Zout_4->size[1];
    Zout_4->size[0] = 1;
    Zout_4->size[1] = Planner_B.Zout[9].f1->size[1];
    Plann_emxEnsureCapacity_creal_T(Zout_4, Planner_B.i_a);
    Planner_B.loop_ub_as = Planner_B.Zout[9].f1->size[0] * Planner_B.Zout[9].
      f1->size[1];
    Planner_emxFree_creal_T(&Zout_5);
    for (Planner_B.i_a = 0; Planner_B.i_a < Planner_B.loop_ub_as; Planner_B.i_a
         ++) {
      Zout_4->data[Planner_B.i_a] = Planner_B.Zout[9].f1->data[Planner_B.i_a];
    }

    Planner_emxInit_creal_T(&Zout_3, 2);
    Planner_B.z = *z;
    Planner_B.iv25[0] = 1;
    Planner_B.iv25[1] = Planner_B.unnamed_idx_1;
    Planner_B.z.size = &Planner_B.iv25[0];
    Planner_B.z.numDimensions = 2;
    Planner_optimize(Zout_4, &Planner_B.z, Planner_B.Zout[9].f1);
    Planner_B.unnamed_idx_1 = z->size[0];
    Planner_B.i_a = Zout_3->size[0] * Zout_3->size[1];
    Zout_3->size[0] = 1;
    Zout_3->size[1] = Planner_B.Zout[9].f1->size[1];
    Plann_emxEnsureCapacity_creal_T(Zout_3, Planner_B.i_a);
    Planner_B.loop_ub_as = Planner_B.Zout[9].f1->size[0] * Planner_B.Zout[9].
      f1->size[1];
    Planner_emxFree_creal_T(&Zout_4);
    for (Planner_B.i_a = 0; Planner_B.i_a < Planner_B.loop_ub_as; Planner_B.i_a
         ++) {
      Zout_3->data[Planner_B.i_a] = Planner_B.Zout[9].f1->data[Planner_B.i_a];
    }

    Planner_emxInit_creal_T(&Zout_2, 2);
    Planner_B.z = *z;
    Planner_B.iv26[0] = 1;
    Planner_B.iv26[1] = Planner_B.unnamed_idx_1;
    Planner_B.z.size = &Planner_B.iv26[0];
    Planner_B.z.numDimensions = 2;
    Planner_optimize(Zout_3, &Planner_B.z, Planner_B.Zout[9].f1);
    Planner_B.unnamed_idx_1 = z->size[0];
    Planner_B.i_a = Zout_2->size[0] * Zout_2->size[1];
    Zout_2->size[0] = 1;
    Zout_2->size[1] = Planner_B.Zout[9].f1->size[1];
    Plann_emxEnsureCapacity_creal_T(Zout_2, Planner_B.i_a);
    Planner_B.loop_ub_as = Planner_B.Zout[9].f1->size[0] * Planner_B.Zout[9].
      f1->size[1];
    Planner_emxFree_creal_T(&Zout_3);
    for (Planner_B.i_a = 0; Planner_B.i_a < Planner_B.loop_ub_as; Planner_B.i_a
         ++) {
      Zout_2->data[Planner_B.i_a] = Planner_B.Zout[9].f1->data[Planner_B.i_a];
    }

    Planner_emxInit_creal_T(&Zout_1, 2);
    Planner_B.z = *z;
    Planner_B.iv27[0] = 1;
    Planner_B.iv27[1] = Planner_B.unnamed_idx_1;
    Planner_B.z.size = &Planner_B.iv27[0];
    Planner_B.z.numDimensions = 2;
    Planner_optimize(Zout_2, &Planner_B.z, Planner_B.Zout[9].f1);
    Planner_insert(Planner_B.Zout[9].f1, Planner_B.Zout[10].f1);
    Planner_B.unnamed_idx_1 = z->size[0];
    Planner_B.i_a = Zout_1->size[0] * Zout_1->size[1];
    Zout_1->size[0] = 1;
    Zout_1->size[1] = Planner_B.Zout[10].f1->size[1];
    Plann_emxEnsureCapacity_creal_T(Zout_1, Planner_B.i_a);
    Planner_B.loop_ub_as = Planner_B.Zout[10].f1->size[0] * Planner_B.Zout[10].
      f1->size[1];
    Planner_emxFree_creal_T(&Zout_2);
    for (Planner_B.i_a = 0; Planner_B.i_a < Planner_B.loop_ub_as; Planner_B.i_a
         ++) {
      Zout_1->data[Planner_B.i_a] = Planner_B.Zout[10].f1->data[Planner_B.i_a];
    }

    Planner_emxInit_creal_T(&Zout_0, 2);
    Planner_B.z = *z;
    Planner_B.iv28[0] = 1;
    Planner_B.iv28[1] = Planner_B.unnamed_idx_1;
    Planner_B.z.size = &Planner_B.iv28[0];
    Planner_B.z.numDimensions = 2;
    Planner_optimize(Zout_1, &Planner_B.z, Planner_B.Zout[10].f1);
    Planner_B.unnamed_idx_1 = z->size[0];
    Planner_B.i_a = Zout_0->size[0] * Zout_0->size[1];
    Zout_0->size[0] = 1;
    Zout_0->size[1] = Planner_B.Zout[10].f1->size[1];
    Plann_emxEnsureCapacity_creal_T(Zout_0, Planner_B.i_a);
    Planner_B.loop_ub_as = Planner_B.Zout[10].f1->size[0] * Planner_B.Zout[10].
      f1->size[1];
    Planner_emxFree_creal_T(&Zout_1);
    for (Planner_B.i_a = 0; Planner_B.i_a < Planner_B.loop_ub_as; Planner_B.i_a
         ++) {
      Zout_0->data[Planner_B.i_a] = Planner_B.Zout[10].f1->data[Planner_B.i_a];
    }

    Planner_emxInit_creal_T(&Zout, 2);
    Planner_B.z = *z;
    Planner_B.iv29[0] = 1;
    Planner_B.iv29[1] = Planner_B.unnamed_idx_1;
    Planner_B.z.size = &Planner_B.iv29[0];
    Planner_B.z.numDimensions = 2;
    Planner_optimize(Zout_0, &Planner_B.z, Planner_B.Zout[10].f1);
    Planner_B.unnamed_idx_1 = z->size[0];
    Planner_B.i_a = Zout->size[0] * Zout->size[1];
    Zout->size[0] = 1;
    Zout->size[1] = Planner_B.Zout[10].f1->size[1];
    Plann_emxEnsureCapacity_creal_T(Zout, Planner_B.i_a);
    Planner_B.loop_ub_as = Planner_B.Zout[10].f1->size[0] * Planner_B.Zout[10].
      f1->size[1];
    Planner_emxFree_creal_T(&Zout_0);
    for (Planner_B.i_a = 0; Planner_B.i_a < Planner_B.loop_ub_as; Planner_B.i_a
         ++) {
      Zout->data[Planner_B.i_a] = Planner_B.Zout[10].f1->data[Planner_B.i_a];
    }

    Planner_emxInit_real_T(&r, 2);
    Planner_B.z = *z;
    Planner_B.iv30[0] = 1;
    Planner_B.iv30[1] = Planner_B.unnamed_idx_1;
    Planner_B.z.size = &Planner_B.iv30[0];
    Planner_B.z.numDimensions = 2;
    Planner_optimize(Zout, &Planner_B.z, Planner_B.Zout[10].f1);
    Planner_B.i_a = r->size[0] * r->size[1];
    r->size[0] = 1;
    r->size[1] = Planner_B.Zout[10].f1->size[1];
    Planne_emxEnsureCapacity_real_T(r, Planner_B.i_a);
    Planner_B.loop_ub_as = Planner_B.Zout[10].f1->size[0] * Planner_B.Zout[10].
      f1->size[1] - 1;
    Planner_emxFree_creal_T(&Zout);
    Planner_emxFree_creal_T(&z);
    for (Planner_B.i_a = 0; Planner_B.i_a <= Planner_B.loop_ub_as; Planner_B.i_a
         ++) {
      r->data[Planner_B.i_a] = Planner_B.Zout[10].f1->data[Planner_B.i_a].re;
    }

    Planner_emxInit_real_T(&s, 2);
    Planner_B.i_a = s->size[0] * s->size[1];
    s->size[0] = 1;
    s->size[1] = Planner_B.Zout[10].f1->size[1];
    Planne_emxEnsureCapacity_real_T(s, Planner_B.i_a);
    Planner_B.loop_ub_as = Planner_B.Zout[10].f1->size[0] * Planner_B.Zout[10].
      f1->size[1] - 1;
    for (Planner_B.i_a = 0; Planner_B.i_a <= Planner_B.loop_ub_as; Planner_B.i_a
         ++) {
      s->data[Planner_B.i_a] = Planner_B.Zout[10].f1->data[Planner_B.i_a].im;
    }

    Plan_emxFreeMatrix_cell_wrap_38(Planner_B.Zout);
    Planner_B.x_re = r->data[1] - r->data[0];
    Planner_B.x_im = s->data[1] - s->data[0];
    course->data[0] = rt_atan2d_snf(Planner_B.x_im, Planner_B.x_re);
    Planner_B.x_re = r->data[r->size[1] - 1] - r->data[r->size[1] - 2];
    Planner_B.x_im = s->data[s->size[1] - 1] - s->data[s->size[1] - 2];
    course->data[waypoints->size[0] - 1] = rt_atan2d_snf(Planner_B.x_im,
      Planner_B.x_re);
    Planner_B.i_a = 1;
    while (Planner_B.i_a - 1 <= waypoints->size[0] - 3) {
      Planner_B.loop_ub_as = Planner_B.i_a << 10;
      Planner_B.unnamed_idx_1 = Planner_B.loop_ub_as - 1;
      Planner_B.x_re = r->data[Planner_B.loop_ub_as] - r->
        data[Planner_B.unnamed_idx_1];
      Planner_B.x_im = s->data[Planner_B.loop_ub_as] - s->
        data[Planner_B.unnamed_idx_1];
      course->data[Planner_B.i_a] = rt_atan2d_snf(Planner_B.x_im, Planner_B.x_re);
      Planner_B.i_a++;
    }

    Planner_emxFree_real_T(&s);
    Planner_emxFree_real_T(&r);
    Planner_emxInit_real_T(&waypoints_0, 2);
    Planner_B.unnamed_idx_1 = waypoints->size[0];
    Planner_B.loop_ub_as = waypoints->size[1];
    Planner_B.i_a = waypoints_0->size[0] * waypoints_0->size[1];
    waypoints_0->size[0] = 1;
    waypoints_0->size[1] = Planner_B.loop_ub_as;
    Planne_emxEnsureCapacity_real_T(waypoints_0, Planner_B.i_a);
    for (Planner_B.i_a = 0; Planner_B.i_a < Planner_B.loop_ub_as; Planner_B.i_a
         ++) {
      waypoints_0->data[Planner_B.i_a] = waypoints->data[waypoints->size[0] *
        Planner_B.i_a];
    }

    Planner_emxInit_real_T(&waypoints_1, 2);
    Planner_B.loop_ub_as = waypoints->size[1];
    Planner_B.i_a = waypoints_1->size[0] * waypoints_1->size[1];
    waypoints_1->size[0] = 1;
    waypoints_1->size[1] = Planner_B.loop_ub_as;
    Planne_emxEnsureCapacity_real_T(waypoints_1, Planner_B.i_a);
    for (Planner_B.i_a = 0; Planner_B.i_a < Planner_B.loop_ub_as; Planner_B.i_a
         ++) {
      waypoints_1->data[Planner_B.i_a] = waypoints->data[(waypoints->size[0] *
        Planner_B.i_a + Planner_B.unnamed_idx_1) - 1];
    }

    Plan_emxInitMatrix_cell_wrap_39(&Planner_B.tunableEnvironment);
    if (Planner_isequal(waypoints_0, waypoints_1)) {
      Planner_B.i_a = Planner_B.tunableEnvironment.f1->size[0] *
        Planner_B.tunableEnvironment.f1->size[1];
      Planner_B.tunableEnvironment.f1->size[0] = waypoints->size[0];
      Planner_B.tunableEnvironment.f1->size[1] = waypoints->size[1];
      Planne_emxEnsureCapacity_real_T(Planner_B.tunableEnvironment.f1,
        Planner_B.i_a);
      Planner_B.loop_ub_as = waypoints->size[0] * waypoints->size[1] - 1;
      for (Planner_B.i_a = 0; Planner_B.i_a <= Planner_B.loop_ub_as;
           Planner_B.i_a++) {
        Planner_B.tunableEnvironment.f1->data[Planner_B.i_a] = waypoints->
          data[Planner_B.i_a];
      }

      Planner_emxInit_real_T(&course_0, 1);
      Planner_B.i_a = course->size[0];
      if (1 > waypoints->size[0] - 1) {
        Planner_B.loop_ub_as = 1;
      } else {
        Planner_B.loop_ub_as = waypoints->size[0];
      }

      course->size[0] = Planner_B.loop_ub_as - 1;
      Planne_emxEnsureCapacity_real_T(course, Planner_B.i_a);
      Planner_LMFsolve(&Planner_B.tunableEnvironment, course);
      Planner_B.x_re = course->data[0];
      Planner_B.i_a = course_0->size[0];
      course_0->size[0] = course->size[0] + 1;
      Planne_emxEnsureCapacity_real_T(course_0, Planner_B.i_a);
      Planner_B.loop_ub_as = course->size[0];
      for (Planner_B.i_a = 0; Planner_B.i_a < Planner_B.loop_ub_as;
           Planner_B.i_a++) {
        course_0->data[Planner_B.i_a] = course->data[Planner_B.i_a];
      }

      course_0->data[course->size[0]] = Planner_B.x_re;
      Planner_B.i_a = course->size[0];
      course->size[0] = course_0->size[0];
      Planne_emxEnsureCapacity_real_T(course, Planner_B.i_a);
      Planner_B.loop_ub_as = course_0->size[0];
      for (Planner_B.i_a = 0; Planner_B.i_a < Planner_B.loop_ub_as;
           Planner_B.i_a++) {
        course->data[Planner_B.i_a] = course_0->data[Planner_B.i_a];
      }

      Planner_emxFree_real_T(&course_0);
    } else {
      Planner_B.i_a = Planner_B.tunableEnvironment.f1->size[0] *
        Planner_B.tunableEnvironment.f1->size[1];
      Planner_B.tunableEnvironment.f1->size[0] = waypoints->size[0];
      Planner_B.tunableEnvironment.f1->size[1] = waypoints->size[1];
      Planne_emxEnsureCapacity_real_T(Planner_B.tunableEnvironment.f1,
        Planner_B.i_a);
      Planner_B.loop_ub_as = waypoints->size[0] * waypoints->size[1] - 1;
      for (Planner_B.i_a = 0; Planner_B.i_a <= Planner_B.loop_ub_as;
           Planner_B.i_a++) {
        Planner_B.tunableEnvironment.f1->data[Planner_B.i_a] = waypoints->
          data[Planner_B.i_a];
      }

      Planner_LMFsolve_n(&Planner_B.tunableEnvironment, course);
    }

    Planner_emxFree_real_T(&waypoints_1);
    Planner_emxFree_real_T(&waypoints_0);
    Plan_emxFreeMatrix_cell_wrap_39(&Planner_B.tunableEnvironment);
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_fetchA(const emxArray_real_T_Planner_T *x, const
  emxArray_real_T_Planner_T *y, emxArray_real_T_Planner_T *a)
{
  emxArray_real_T_Planner_T *v;
  int32_T n;
  real_T i;
  real_T j;
  emxArray_real_T_Planner_T *result;
  emxArray_real_T_Planner_T *varargin_2;
  emxArray_real_T_Planner_T *b_x;
  emxArray_real_T_Planner_T *c_x;
  boolean_T empty_non_axis_sizes;
  int32_T c_k;
  emxArray_real_T_Planner_T *tmp;
  emxArray_real_T_Planner_T *x_0;
  real_T b_c;
  int32_T loop_ub;
  int32_T empty_non_axis_sizes_0;
  uint32_T b_idx_0;
  int32_T subsb_idx_0;
  int32_T u0;
  static const real_T b_c_0[351] = { -1.5361481088532109E-40,
    -5.1782003708968662E-38, 5.8080516979367073E-38, -6.2922109794702842E-36,
    1.7744129415359022E-35, -9.8266873453160865E-36, -3.0557011816989596E-34,
    1.9988681524430764E-33, -2.7007621230825949E-33, 9.6497076628562535E-34,
    -8.50146594503621E-33, 8.7613736854720049E-32, -2.8258679893784358E-31,
    2.3637604856716169E-31, -5.8556266604372106E-32, -1.2863962524996432E-31,
    2.229093841830142E-30, -1.1057059963507232E-29, 2.3139349101185755E-29,
    -1.2630223562649489E-29, 2.0068564650639364E-30, -1.1052377502159136E-30,
    3.0309726719642508E-29, -2.57153235020298E-28, 7.9357820762496212E-28,
    -1.1834423538462616E-27, 3.7518152500494656E-28, -9.5988758699827141E-30,
    -5.8444661902772888E-30, 2.2799302267031842E-28, -3.118708591261201E-27,
    1.6937953593997347E-26, -3.4234259338177584E-26, 3.675290577810477E-26,
    -1.6183294340108731E-27, -2.9209077909746285E-27, -2.0493494333051533E-29,
    1.0232091530758262E-27, -2.0119872415420161E-26, 1.8157191663212143E-25,
    -6.8278782273948665E-25, 7.9289707228553727E-25, -5.1713140278139824E-25,
    -3.5757401738269863E-25, 1.7191521549607673E-25, -5.001307006229815E-29,
    2.9234616420394369E-27, -7.3372627735809734E-26, 9.6978563886575261E-25,
    -6.3976458551757164E-24, 1.6073455072306433E-23, -7.37463587795066E-25,
    -7.0522343048774666E-24, 1.4805755563608624E-23, -5.1965352404273039E-24,
    -8.5391792173019132E-29, 5.4962692899068422E-27, -1.5546891778194411E-25,
    2.6049795261751296E-24, -2.6172058881327836E-23, 1.2985982037510549E-22,
    -1.423772303418446E-22, -5.8282903661876709E-22, 4.1133508360308628E-22,
    -1.742659308147939E-22, 8.07786256209318E-23, -9.7738126735700558E-29,
    6.6212355845436972E-27, -1.7707072436748613E-25, 2.8057133511879665E-24,
    -3.4869970759687543E-23, 3.0241871214865029E-22, -9.92012310209099E-22,
    -3.2149566866116185E-21, 1.8710249707031661E-20, -1.2453541845369618E-21,
    -7.5062472154050874E-21, 2.8499865852964518E-22, -6.9207112182904389E-29,
    4.4179830835754724E-27, -4.4762524882779791E-26, -2.450817653228083E-24,
    7.1914140604820392E-23, -7.2673875098954476E-22, 3.3571441047866719E-21,
    -1.5906878744538782E-20, 1.0715370660853569E-19, -2.1813900762258771E-19,
    -3.7882773476137619E-19, 4.4188357957185649E-19, -5.2046323054922296E-20,
    -2.8170935396816464E-29, 7.8914114794548443E-28, 1.528966070127476E-25,
    -1.1332880987718864E-23, 3.3104475572268851E-22, -4.9647512138578754E-21,
    3.9715384015216385E-20, -1.6290821269847189E-19, 3.36612516663913E-19,
    -3.36275918384194E-19, -2.8323208988729979E-18, 1.5348780107717589E-17,
    -1.2231243924447674E-17, 1.5460269152965008E-18, -1.0350259940425787E-29,
    -4.7414043171551787E-28, 1.9707672417753685E-25, -1.4495788889042659E-23,
    5.1378340796211685E-22, -1.0210774519786583E-20, 1.165542649503511E-19,
    -7.1421779330877591E-19, 1.6365283191176908E-18, 4.9170568130837211E-18,
    -4.4186234291063853E-17, 1.6247947613884891E-16, -3.4187835062780104E-16,
    2.2495563268135524E-16, -2.8304172442233909E-17, -9.54190907880087E-30,
    4.33416352213585E-28, 7.30606772876727E-26, -8.4789175470441986E-24,
    3.9746370968729408E-22, -1.0350198533651566E-20, 1.589371276512773E-19,
    -1.3721089740423357E-18, 4.7868869804965763E-18, 1.9699426816042335E-17,
    -2.7595647699194014E-16, 1.2612122765846683E-15, -3.3199758280144047E-15,
    5.1284109097493322E-15, -2.9773954125181772E-15, 3.6686222388116938E-16,
    -7.13761114432792E-30, 8.6070327678610011E-28, -2.5253411261423782E-26,
    -1.429985806399278E-24, 1.4200678258817658E-22, -5.2901273901739912E-21,
    1.0879148930261737E-19, -1.2468905412479112E-18, 5.651703115185149E-18,
    4.073824764700649E-17, -7.7193016891576893E-16, 5.1280294092344238E-15,
    -1.8830251965098877E-14, 4.2082102420983456E-14, -5.4816521831539046E-14,
    2.9056289127761095E-14, -3.5049036301087839E-15, -2.7032712394278119E-30,
    4.4439845217679321E-28, -2.8561533629781625E-26, 7.4263493149653183E-25,
    7.7648205291611823E-24, -1.1313407629960782E-21, 3.4992489982228452E-20,
    -5.11237062122324E-19, 1.9082838069139238E-18, 6.02161124473958E-17,
    -1.1855133738581856E-15, 1.0647602057665829E-14, -5.5915318620809614E-14,
    1.8096099090326831E-13, -3.6385985586845819E-13, 4.2410069501559273E-13,
    -2.106362282048389E-13, 2.4385529408308407E-14, -4.8547818044528891E-31,
    9.5570081279537094E-29, -7.8572054752482576E-27, 3.3174769183447452E-25,
    -6.2142341258768858E-24, -5.0991712996566211E-23, 5.1392990708290932E-21,
    -8.807706142947147E-20, -5.8182766640448854E-19, 5.1419279154935842E-17,
    -1.04407697522146E-15, 1.1898094238539857E-14, -8.5367937011271162E-14,
    3.9513126620957262E-13, -1.1748533341492665E-12, 2.1917257282808794E-12,
    -2.3566809884820566E-12, 1.0795020408261728E-12, -1.5837465906955864E-13,
    -2.7533507225420422E-32, 5.7619182837708977E-30, -4.6471657116787863E-28,
    1.4048422360791874E-26, 3.7650962241144584E-25, -4.9228435831327322E-23,
    1.9071729205179347E-21, -3.3490783882201909E-20, -7.018689437542322E-20,
    1.8324124104655822E-17, -4.7883976550407734E-16, 7.0487303907715931E-15,
    -6.735734123826801E-14, 4.3114382655453385E-13, -1.8436618496422663E-12,
    5.1655481921478335E-12, -9.1498502333527442E-12, 9.53768065186612E-12,
    -5.5096965823391316E-12, -1.9256688414961511E-12, 2.6993907913031997E-33,
    -8.3658508533748674E-31, 1.2360111759498158E-28, -1.1391057286564071E-26,
    7.1943116140837765E-25, -3.2278401611187206E-23, 1.0313736180462972E-21,
    -2.2595952680170383E-20, 2.9013328570466337E-19, -1.4189880636575127E-19,
    -8.2575877751974837E-17, 1.9535524420193836E-15, -2.60333162544509E-14,
    2.2905798368369833E-13, -1.3730942326110817E-12, 5.5797967300488639E-12,
    -1.5044456366394642E-11, 2.5612747661164289E-11, -1.9627816796196334E-11,
    -2.8036172295220303E-11, -1.9615478304946413E-10, 3.8934925377973957E-34,
    -1.2639609126235819E-31, 1.9287682878359229E-29, -1.8332237204928374E-27,
    1.2092531131064511E-25, -5.8236835135326278E-24, 2.0915581782354698E-22,
    -5.5964099612773872E-21, 1.0833579869797173E-19, -1.3736666335311385E-18,
    6.6209633655847283E-18, 1.4362053626673917E-16, -4.0159095765450877E-15,
    5.320276578988179E-14, -4.5399145021925304E-13, 2.6343951113716903E-12,
    -1.0426603808524378E-11, 2.7378813158203465E-11, -2.4213032965198892E-11,
    -6.43589148489966E-11, 8.7111108876109732E-11, -1.58880825805031E-8,
    1.2049379324305816E-35, -4.3610770108214582E-33, 7.4936434757448969E-31,
    -8.1105245364317889E-29, 6.1705088386370215E-27, -3.480752271664829E-25,
    1.4948191338667704E-23, -4.9368146563727049E-22, 1.2499110582545291E-20,
    -2.3793207120554828E-19, 3.2322327482741956E-18, -2.6498507726404211E-17,
    7.8731033015748051E-18, 3.2775331491296092E-15, -5.1807698267687295E-14,
    4.62732644627914E-13, -2.7239785524170987E-12, 1.0896716883650769E-11,
    -1.8645986337651637E-11, 2.5459617591435155E-12, -1.3347654837468073E-8,
    1.3161132276731047E-7, -1.3227534741608429E-6, -9.7984625010885519E-38,
    3.2900432333335651E-35, -4.4581754057254838E-33, 2.5824817729473294E-31,
    5.2049615357860253E-30, -2.1583876518311414E-27, 1.9476950757610683E-25,
    -1.0716316264212252E-23, 4.1440657240625748E-22, -1.1817624319451798E-20,
    2.5249339155046378E-19, -4.0233948389965105E-18, 4.64169135391771E-17,
    -3.5476759515651092E-16, 1.1999262837080123E-15, 8.516412269170767E-15,
    -1.527199343162684E-13, 1.1449867637138848E-12, -3.6599461401055181E-12,
    -4.6103940452468584E-11, -4.7424213964325014E-9, 1.4095535848735113E-8,
    1.1415162393763462E-5, -0.00011904761791914855, -7.7487127476207258E-39,
    3.1576790378728681E-36, -5.9250135047007422E-34, 6.7643789484475193E-32,
    -5.220570875188387E-30, 2.8506788574160792E-28, -1.1098370767710674E-26,
    2.9468645436878283E-25, -4.2328657438375513E-24, -3.3901276335768838E-23,
    3.8407990599986091E-21, -1.1933448342985106E-19, 2.3702576054378613E-18,
    -3.3709086299905129E-17, 3.5240422748635714E-16, -2.688297081936284E-15,
    1.4426938768292247E-14, -4.5785087028675909E-14, 1.6710103243486247E-14,
    -1.1024143067873009E-11, -3.3079062392811025E-10, 2.8376658214791753E-8,
    2.8265347449301076E-6, 3.9682541488440042E-5, -0.016666666666889381,
    -8.6841596356231729E-42, 3.1939131296905081E-39, -4.8490390875687847E-37,
    3.2729122440862841E-35, 5.3980586162289553E-34, -3.3686936226391223E-31,
    3.7197707807256541E-29, -2.5380412938111731E-27, 1.2494404817163045E-25,
    -4.6966036280739172E-24, 1.3852307187625331E-22, -3.2509821682467773E-21,
    6.1100085267801761E-20, -9.20594856358596E-19, 1.1081925404564449E-17,
    -1.0575868027372313E-16, 7.920139233623936E-16, -4.5514965597202215E-15,
    1.3296256931854534E-14, -3.345171633728989E-13, 1.7101904098836834E-11,
    2.4300392651460408E-9, 4.6155748216027864E-8, -1.5460729722609369E-5,
    -0.00238095238099261, 1.0000000000000047 };

  Planner_emxInit_real_T(&v, 1);
  subsb_idx_0 = v->size[0];
  v->size[0] = x->size[0];
  Planne_emxEnsureCapacity_real_T(v, subsb_idx_0);
  loop_ub = x->size[0];
  for (subsb_idx_0 = 0; subsb_idx_0 < loop_ub; subsb_idx_0++) {
    v->data[subsb_idx_0] = x->data[subsb_idx_0] + y->data[subsb_idx_0];
  }

  Planner_emxInit_real_T(&result, 2);
  Planner_emxInit_real_T(&x_0, 1);
  n = 351;
  b_idx_0 = static_cast<uint32_T>(x->size[0]);
  subsb_idx_0 = x_0->size[0];
  x_0->size[0] = x->size[0];
  Planne_emxEnsureCapacity_real_T(x_0, subsb_idx_0);
  loop_ub = x->size[0];
  for (subsb_idx_0 = 0; subsb_idx_0 < loop_ub; subsb_idx_0++) {
    x_0->data[subsb_idx_0] = x->data[subsb_idx_0] - y->data[subsb_idx_0];
  }

  Planner_emxInit_real_T(&varargin_2, 2);
  Planner_emxInit_real_T(&tmp, 1);
  Planner_power(x_0, tmp);
  Planner_repmat(tmp, varargin_2);
  if (static_cast<int32_T>(b_idx_0) != 0) {
    u0 = static_cast<int32_T>(b_idx_0);
  } else if (varargin_2->size[0] != 0) {
    u0 = varargin_2->size[0];
  } else {
    u0 = static_cast<int32_T>(b_idx_0);
    if (u0 <= 0) {
      u0 = 0;
    }
  }

  empty_non_axis_sizes = (u0 == 0);
  if (empty_non_axis_sizes) {
    loop_ub = 1;
    empty_non_axis_sizes_0 = 25;
  } else {
    loop_ub = (static_cast<int32_T>(b_idx_0) != 0);
    if (varargin_2->size[0] != 0) {
      empty_non_axis_sizes_0 = 25;
    } else {
      empty_non_axis_sizes_0 = 0;
    }
  }

  subsb_idx_0 = result->size[0] * result->size[1];
  result->size[0] = u0;
  result->size[1] = loop_ub + empty_non_axis_sizes_0;
  Planne_emxEnsureCapacity_real_T(result, subsb_idx_0);
  loop_ub *= u0;
  if (empty_non_axis_sizes) {
    empty_non_axis_sizes_0 = 25;
  } else if (varargin_2->size[0] != 0) {
    empty_non_axis_sizes_0 = 25;
  } else {
    empty_non_axis_sizes_0 = 0;
  }

  u0 = u0 * empty_non_axis_sizes_0 - 1;
  Planner_emxFree_real_T(&x_0);
  for (subsb_idx_0 = 0; subsb_idx_0 < loop_ub; subsb_idx_0++) {
    result->data[subsb_idx_0] = 1.0;
  }

  for (subsb_idx_0 = 0; subsb_idx_0 <= u0; subsb_idx_0++) {
    result->data[subsb_idx_0 + loop_ub] = varargin_2->data[subsb_idx_0];
  }

  Planner_emxInit_real_T(&b_x, 2);
  subsb_idx_0 = b_x->size[0] * b_x->size[1];
  b_x->size[0] = result->size[0];
  b_x->size[1] = result->size[1];
  Planne_emxEnsureCapacity_real_T(b_x, subsb_idx_0);
  loop_ub = result->size[0] * result->size[1] - 1;
  for (subsb_idx_0 = 0; subsb_idx_0 <= loop_ub; subsb_idx_0++) {
    b_x->data[subsb_idx_0] = result->data[subsb_idx_0];
  }

  if ((result->size[0] != 0) && (result->size[1] != 0)) {
    for (u0 = 0; u0 <= result->size[1] - 2; u0++) {
      empty_non_axis_sizes_0 = b_x->size[0];
      for (c_k = 0; c_k < empty_non_axis_sizes_0; c_k++) {
        subsb_idx_0 = c_k + 1;
        loop_ub = u0 + 1;
        b_x->data[(subsb_idx_0 + b_x->size[0] * loop_ub) - 1] *= b_x->data
          [b_x->size[0] * u0 + c_k];
      }
    }
  }

  Planner_power(v, tmp);
  Planner_repmat(tmp, varargin_2);
  if (static_cast<int32_T>(b_idx_0) != 0) {
    u0 = static_cast<int32_T>(b_idx_0);
  } else if (varargin_2->size[0] != 0) {
    u0 = varargin_2->size[0];
  } else {
    u0 = static_cast<int32_T>(b_idx_0);
    if (u0 <= 0) {
      u0 = 0;
    }
  }

  empty_non_axis_sizes = (u0 == 0);
  if (empty_non_axis_sizes) {
    loop_ub = 1;
    empty_non_axis_sizes_0 = 25;
  } else {
    loop_ub = (static_cast<int32_T>(b_idx_0) != 0);
    if (varargin_2->size[0] != 0) {
      empty_non_axis_sizes_0 = 25;
    } else {
      empty_non_axis_sizes_0 = 0;
    }
  }

  subsb_idx_0 = result->size[0] * result->size[1];
  result->size[0] = u0;
  result->size[1] = loop_ub + empty_non_axis_sizes_0;
  Planne_emxEnsureCapacity_real_T(result, subsb_idx_0);
  loop_ub *= u0;
  if (empty_non_axis_sizes) {
    empty_non_axis_sizes_0 = 25;
  } else if (varargin_2->size[0] != 0) {
    empty_non_axis_sizes_0 = 25;
  } else {
    empty_non_axis_sizes_0 = 0;
  }

  u0 = u0 * empty_non_axis_sizes_0 - 1;
  Planner_emxFree_real_T(&tmp);
  for (subsb_idx_0 = 0; subsb_idx_0 < loop_ub; subsb_idx_0++) {
    result->data[subsb_idx_0] = 1.0;
  }

  for (subsb_idx_0 = 0; subsb_idx_0 <= u0; subsb_idx_0++) {
    result->data[subsb_idx_0 + loop_ub] = varargin_2->data[subsb_idx_0];
  }

  Planner_emxFree_real_T(&varargin_2);
  Planner_emxInit_real_T(&c_x, 2);
  subsb_idx_0 = c_x->size[0] * c_x->size[1];
  c_x->size[0] = result->size[0];
  c_x->size[1] = result->size[1];
  Planne_emxEnsureCapacity_real_T(c_x, subsb_idx_0);
  loop_ub = result->size[0] * result->size[1] - 1;
  for (subsb_idx_0 = 0; subsb_idx_0 <= loop_ub; subsb_idx_0++) {
    c_x->data[subsb_idx_0] = result->data[subsb_idx_0];
  }

  if ((result->size[0] != 0) && (result->size[1] != 0)) {
    for (u0 = 0; u0 <= result->size[1] - 2; u0++) {
      empty_non_axis_sizes_0 = c_x->size[0];
      for (c_k = 0; c_k < empty_non_axis_sizes_0; c_k++) {
        subsb_idx_0 = c_k + 1;
        loop_ub = u0 + 1;
        c_x->data[(subsb_idx_0 + c_x->size[0] * loop_ub) - 1] *= c_x->data
          [c_x->size[0] * u0 + c_k];
      }
    }
  }

  Planner_emxFree_real_T(&result);
  subsb_idx_0 = a->size[0];
  a->size[0] = static_cast<int32_T>(b_idx_0);
  Planne_emxEnsureCapacity_real_T(a, subsb_idx_0);
  loop_ub = static_cast<int32_T>(b_idx_0);
  for (subsb_idx_0 = 0; subsb_idx_0 < loop_ub; subsb_idx_0++) {
    a->data[subsb_idx_0] = 0.0;
  }

  i = 0.0;
  j = 0.0;
  while (n > 0) {
    b_c = b_c_0[n - 1];
    u0 = static_cast<int32_T>(i + 1.0);
    empty_non_axis_sizes_0 = static_cast<int32_T>(j + 1.0);
    subsb_idx_0 = a->size[0];
    Planne_emxEnsureCapacity_real_T(a, subsb_idx_0);
    loop_ub = a->size[0];
    for (subsb_idx_0 = 0; subsb_idx_0 < loop_ub; subsb_idx_0++) {
      a->data[subsb_idx_0] += b_x->data[(u0 - 1) * b_x->size[0] + subsb_idx_0] *
        b_c * c_x->data[(empty_non_axis_sizes_0 - 1) * c_x->size[0] +
        subsb_idx_0];
    }

    j++;
    if (i + j > 25.0) {
      i++;
      j = 0.0;
    }

    n--;
  }

  Planner_emxFree_real_T(&c_x);
  Planner_emxFree_real_T(&b_x);
  subsb_idx_0 = a->size[0];
  a->size[0] = v->size[0];
  Planne_emxEnsureCapacity_real_T(a, subsb_idx_0);
  loop_ub = v->size[0];
  for (subsb_idx_0 = 0; subsb_idx_0 < loop_ub; subsb_idx_0++) {
    a->data[subsb_idx_0] *= 3.0 * v->data[subsb_idx_0];
  }

  Planner_emxFree_real_T(&v);
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_clothoidG1fit2_c(const
  emxArray_creal_T_Planner_T *z0, const emxArray_real_T_Planner_T *theta0, const
  emxArray_creal_T_Planner_T *z1, const emxArray_real_T_Planner_T *theta1,
  emxArray_real_T_Planner_T *k0, emxArray_real_T_Planner_T *k1,
  emxArray_real_T_Planner_T *l)
{
  emxArray_creal_T_Planner_T *z;
  emxArray_real_T_Planner_T *phi;
  emxArray_real_T_Planner_T *phi0;
  emxArray_real_T_Planner_T *a;
  emxArray_creal_T_Planner_T *f;
  emxArray_boolean_T_Planner_T *criteria;
  emxArray_real_T_Planner_T *ismall;
  emxArray_uint32_T_Planner_T *izero;
  emxArray_creal_T_Planner_T *b;
  emxArray_creal_T_Planner_T *c;
  int32_T k;
  emxArray_int32_T_Planner_T *ii;
  int32_T nx;
  int32_T idx;
  emxArray_real_T_Planner_T *a_0;
  emxArray_real_T_Planner_T *k1_0;
  emxArray_real_T_Planner_T *phi0_0;
  emxArray_real_T_Planner_T *a_1;
  emxArray_real_T_Planner_T *k1_1;
  emxArray_real_T_Planner_T *phi0_1;
  uint32_T d_idx_0;
  boolean_T exitg1;
  Planner_emxInit_creal_T(&z, 1);
  k = z->size[0];
  z->size[0] = z1->size[0];
  Plann_emxEnsureCapacity_creal_T(z, k);
  nx = z1->size[0];
  for (k = 0; k < nx; k++) {
    z->data[k].re = z1->data[k].re - z0->data[k].re;
    z->data[k].im = z1->data[k].im - z0->data[k].im;
  }

  Planner_emxInit_real_T(&phi, 1);
  k = phi->size[0];
  phi->size[0] = z->size[0];
  Planne_emxEnsureCapacity_real_T(phi, k);
  for (k = 0; k < z->size[0]; k++) {
    phi->data[k] = rt_atan2d_snf(z->data[k].im, z->data[k].re);
  }

  Planner_emxInit_creal_T(&f, 1);
  k = f->size[0];
  f->size[0] = theta0->size[0];
  Plann_emxEnsureCapacity_creal_T(f, k);
  nx = theta0->size[0];
  for (k = 0; k < nx; k++) {
    f->data[k].re = (theta0->data[k] - phi->data[k]) * 0.0;
    f->data[k].im = theta0->data[k] - phi->data[k];
  }

  Planner_emxInit_real_T(&phi0, 1);
  Planner_exp(f);
  k = phi0->size[0];
  phi0->size[0] = f->size[0];
  Planne_emxEnsureCapacity_real_T(phi0, k);
  for (k = 0; k < f->size[0]; k++) {
    phi0->data[k] = rt_atan2d_snf(f->data[k].im, f->data[k].re);
  }

  k = f->size[0];
  f->size[0] = theta1->size[0];
  Plann_emxEnsureCapacity_creal_T(f, k);
  nx = theta1->size[0];
  for (k = 0; k < nx; k++) {
    f->data[k].re = (theta1->data[k] - phi->data[k]) * 0.0;
    f->data[k].im = theta1->data[k] - phi->data[k];
  }

  Planner_exp(f);
  k = phi->size[0];
  phi->size[0] = f->size[0];
  Planne_emxEnsureCapacity_real_T(phi, k);
  for (k = 0; k < f->size[0]; k++) {
    phi->data[k] = rt_atan2d_snf(f->data[k].im, f->data[k].re);
  }

  k = k1->size[0];
  k1->size[0] = phi->size[0];
  Planne_emxEnsureCapacity_real_T(k1, k);
  nx = phi->size[0];
  for (k = 0; k < nx; k++) {
    k1->data[k] = phi->data[k] - phi0->data[k];
  }

  Planner_emxInit_real_T(&a, 1);
  Planner_fetchA(phi0, phi, a);
  d_idx_0 = static_cast<uint32_T>(a->size[0]);
  k = f->size[0];
  f->size[0] = static_cast<int32_T>(d_idx_0);
  Plann_emxEnsureCapacity_creal_T(f, k);
  nx = static_cast<int32_T>(d_idx_0);
  for (k = 0; k < nx; k++) {
    f->data[k].re = 0.0;
    f->data[k].im = 0.0;
  }

  k = k0->size[0];
  k0->size[0] = k1->size[0];
  Planne_emxEnsureCapacity_real_T(k0, k);
  nx = k1->size[0];
  for (k = 0; k < nx; k++) {
    k0->data[k] = k1->data[k] - a->data[k];
  }

  Planner_power(k0, phi);
  k = phi->size[0];
  Planne_emxEnsureCapacity_real_T(phi, k);
  nx = phi->size[0];
  for (k = 0; k < nx; k++) {
    phi->data[k] /= 4.0 * a->data[k];
  }

  Planner_emxInit_real_T(&ismall, 1);
  k = ismall->size[0];
  ismall->size[0] = phi->size[0];
  Planne_emxEnsureCapacity_real_T(ismall, k);
  for (k = 0; k < phi->size[0]; k++) {
    ismall->data[k] = fabs(phi->data[k]);
  }

  Planner_emxInit_boolean_T(&criteria, 1);
  k = criteria->size[0];
  criteria->size[0] = ismall->size[0];
  Pla_emxEnsureCapacity_boolean_T(criteria, k);
  nx = ismall->size[0];
  for (k = 0; k < nx; k++) {
    criteria->data[k] = (ismall->data[k] < 628.31853071795865);
  }

  Planner_emxInit_int32_T(&ii, 1);
  nx = criteria->size[0];
  idx = 0;
  k = ii->size[0];
  ii->size[0] = criteria->size[0];
  Plann_emxEnsureCapacity_int32_T(ii, k);
  k = 0;
  exitg1 = false;
  while ((!exitg1) && (k <= nx - 1)) {
    if (criteria->data[k]) {
      idx++;
      ii->data[idx - 1] = k + 1;
      if (idx >= nx) {
        exitg1 = true;
      } else {
        k++;
      }
    } else {
      k++;
    }
  }

  if (criteria->size[0] == 1) {
    if (idx == 0) {
      ii->size[0] = 0;
    }
  } else {
    k = ii->size[0];
    if (1 > idx) {
      ii->size[0] = 0;
    } else {
      ii->size[0] = idx;
    }

    Plann_emxEnsureCapacity_int32_T(ii, k);
  }

  k = phi->size[0];
  phi->size[0] = ii->size[0];
  Planne_emxEnsureCapacity_real_T(phi, k);
  nx = ii->size[0];
  for (k = 0; k < nx; k++) {
    phi->data[k] = ii->data[k];
  }

  k = criteria->size[0];
  Pla_emxEnsureCapacity_boolean_T(criteria, k);
  nx = criteria->size[0];
  for (k = 0; k < nx; k++) {
    criteria->data[k] = !criteria->data[k];
  }

  nx = criteria->size[0];
  idx = 0;
  k = ii->size[0];
  ii->size[0] = criteria->size[0];
  Plann_emxEnsureCapacity_int32_T(ii, k);
  k = 0;
  exitg1 = false;
  while ((!exitg1) && (k <= nx - 1)) {
    if (criteria->data[k]) {
      idx++;
      ii->data[idx - 1] = k + 1;
      if (idx >= nx) {
        exitg1 = true;
      } else {
        k++;
      }
    } else {
      k++;
    }
  }

  if (criteria->size[0] == 1) {
    if (idx == 0) {
      ii->size[0] = 0;
    }
  } else {
    k = ii->size[0];
    if (1 > idx) {
      ii->size[0] = 0;
    } else {
      ii->size[0] = idx;
    }

    Plann_emxEnsureCapacity_int32_T(ii, k);
  }

  k = ismall->size[0];
  ismall->size[0] = ii->size[0];
  Planne_emxEnsureCapacity_real_T(ismall, k);
  nx = ii->size[0];
  for (k = 0; k < nx; k++) {
    ismall->data[k] = ii->data[k];
  }

  k = criteria->size[0];
  criteria->size[0] = k1->size[0];
  Pla_emxEnsureCapacity_boolean_T(criteria, k);
  nx = k1->size[0];
  for (k = 0; k < nx; k++) {
    criteria->data[k] = ((k1->data[k] == 0.0) && (a->data[k] == 0.0));
  }

  nx = criteria->size[0];
  idx = 0;
  k = ii->size[0];
  ii->size[0] = criteria->size[0];
  Plann_emxEnsureCapacity_int32_T(ii, k);
  k = 0;
  exitg1 = false;
  while ((!exitg1) && (k <= nx - 1)) {
    if (criteria->data[k]) {
      idx++;
      ii->data[idx - 1] = k + 1;
      if (idx >= nx) {
        exitg1 = true;
      } else {
        k++;
      }
    } else {
      k++;
    }
  }

  if (criteria->size[0] == 1) {
    if (idx == 0) {
      ii->size[0] = 0;
    }
  } else {
    k = ii->size[0];
    if (1 > idx) {
      ii->size[0] = 0;
    } else {
      ii->size[0] = idx;
    }

    Plann_emxEnsureCapacity_int32_T(ii, k);
  }

  Planner_emxFree_boolean_T(&criteria);
  Planner_emxInit_uint32_T(&izero, 1);
  k = izero->size[0];
  izero->size[0] = ii->size[0];
  Plan_emxEnsureCapacity_uint32_T(izero, k);
  nx = ii->size[0];
  for (k = 0; k < nx; k++) {
    izero->data[k] = static_cast<uint32_T>(ii->data[k]);
  }

  Planner_emxFree_int32_T(&ii);
  Planner_emxInit_creal_T(&b, 1);
  Planner_emxInit_creal_T(&c, 1);
  if (phi->size[0] != 0) {
    Planner_emxInit_real_T(&a_0, 1);
    k = a_0->size[0];
    a_0->size[0] = phi->size[0];
    Planne_emxEnsureCapacity_real_T(a_0, k);
    nx = phi->size[0];
    for (k = 0; k < nx; k++) {
      a_0->data[k] = a->data[static_cast<int32_T>(phi->data[k]) - 1];
    }

    Planner_emxInit_real_T(&k1_0, 1);
    k = k1_0->size[0];
    k1_0->size[0] = phi->size[0];
    Planne_emxEnsureCapacity_real_T(k1_0, k);
    nx = phi->size[0];
    for (k = 0; k < nx; k++) {
      k1_0->data[k] = k1->data[static_cast<int32_T>(phi->data[k]) - 1];
    }

    Planner_emxInit_real_T(&phi0_0, 1);
    k = phi0_0->size[0];
    phi0_0->size[0] = phi->size[0];
    Planne_emxEnsureCapacity_real_T(phi0_0, k);
    nx = phi->size[0];
    for (k = 0; k < nx; k++) {
      phi0_0->data[k] = phi0->data[static_cast<int32_T>(phi->data[k]) - 1];
    }

    Planner_fresnelgLargea1(a_0, k1_0, phi0_0, b, c);
    nx = b->size[0];
    Planner_emxFree_real_T(&phi0_0);
    Planner_emxFree_real_T(&k1_0);
    Planner_emxFree_real_T(&a_0);
    for (k = 0; k < nx; k++) {
      f->data[static_cast<int32_T>(phi->data[k]) - 1] = b->data[k];
    }
  }

  Planner_emxFree_real_T(&phi);
  if (ismall->size[0] != 0) {
    Planner_emxInit_real_T(&a_1, 1);
    k = a_1->size[0];
    a_1->size[0] = ismall->size[0];
    Planne_emxEnsureCapacity_real_T(a_1, k);
    nx = ismall->size[0];
    for (k = 0; k < nx; k++) {
      a_1->data[k] = a->data[static_cast<int32_T>(ismall->data[k]) - 1];
    }

    Planner_emxInit_real_T(&k1_1, 1);
    k = k1_1->size[0];
    k1_1->size[0] = ismall->size[0];
    Planne_emxEnsureCapacity_real_T(k1_1, k);
    nx = ismall->size[0];
    for (k = 0; k < nx; k++) {
      k1_1->data[k] = k1->data[static_cast<int32_T>(ismall->data[k]) - 1];
    }

    Planner_emxInit_real_T(&phi0_1, 1);
    k = phi0_1->size[0];
    phi0_1->size[0] = ismall->size[0];
    Planne_emxEnsureCapacity_real_T(phi0_1, k);
    nx = ismall->size[0];
    for (k = 0; k < nx; k++) {
      phi0_1->data[k] = phi0->data[static_cast<int32_T>(ismall->data[k]) - 1];
    }

    Planner_fresnelgSmalla1(a_1, k1_1, phi0_1, b, c);
    nx = b->size[0];
    Planner_emxFree_real_T(&phi0_1);
    Planner_emxFree_real_T(&k1_1);
    Planner_emxFree_real_T(&a_1);
    for (k = 0; k < nx; k++) {
      f->data[static_cast<int32_T>(ismall->data[k]) - 1] = b->data[k];
    }
  }

  Planner_emxFree_creal_T(&c);
  Planner_emxFree_real_T(&ismall);
  if (izero->size[0] != 0) {
    k = b->size[0];
    b->size[0] = izero->size[0];
    Plann_emxEnsureCapacity_creal_T(b, k);
    nx = izero->size[0];
    for (k = 0; k < nx; k++) {
      b->data[k].re = phi0->data[static_cast<int32_T>(izero->data[k]) - 1] * 0.0;
      b->data[k].im = phi0->data[static_cast<int32_T>(izero->data[k]) - 1];
    }

    Planner_exp(b);
    nx = b->size[0];
    for (k = 0; k < nx; k++) {
      f->data[static_cast<int32_T>(izero->data[k]) - 1] = b->data[k];
    }
  }

  Planner_emxFree_creal_T(&b);
  Planner_emxFree_uint32_T(&izero);
  Planner_emxFree_real_T(&phi0);
  k = l->size[0];
  l->size[0] = z->size[0];
  Planne_emxEnsureCapacity_real_T(l, k);
  for (k = 0; k < z->size[0]; k++) {
    l->data[k] = Planner_rt_hypotd_snf(z->data[k].re, z->data[k].im);
  }

  Planner_emxFree_creal_T(&z);
  k = l->size[0];
  Planne_emxEnsureCapacity_real_T(l, k);
  nx = l->size[0];
  for (k = 0; k < nx; k++) {
    l->data[k] /= f->data[k].re;
  }

  Planner_emxFree_creal_T(&f);
  k = k0->size[0];
  Planne_emxEnsureCapacity_real_T(k0, k);
  nx = k0->size[0];
  for (k = 0; k < nx; k++) {
    k0->data[k] /= l->data[k];
  }

  k = k1->size[0];
  Planne_emxEnsureCapacity_real_T(k1, k);
  nx = k1->size[0];
  for (k = 0; k < nx; k++) {
    k1->data[k] = (k1->data[k] + a->data[k]) / l->data[k];
  }

  Planner_emxFree_real_T(&a);
  for (k = 0; k < l->size[0]; k++) {
    if (l->data[k] == 0.0) {
      k0->data[k] = 0.0;
    }
  }

  for (k = 0; k < l->size[0]; k++) {
    if (l->data[k] == 0.0) {
      k1->data[k] = 0.0;
    }
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
real_T PlannerModelClass::Planner_sum_a(const emxArray_real_T_Planner_T *x)
{
  real_T y;
  int32_T k;
  if (x->size[0] == 0) {
    y = 0.0;
  } else {
    y = x->data[0];
    for (k = 2; k <= x->size[0]; k++) {
      y += x->data[k - 1];
    }
  }

  return y;
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_gradient(const emxArray_real_T_Planner_T *x,
  emxArray_real_T_Planner_T *varargout_1)
{
  int32_T j;
  int32_T loop_ub;
  j = varargout_1->size[0];
  varargout_1->size[0] = x->size[0];
  Planne_emxEnsureCapacity_real_T(varargout_1, j);
  if (x->size[0] >= 2) {
    varargout_1->data[0] = x->data[1] - x->data[0];
    for (j = 2; j < x->size[0]; j++) {
      varargout_1->data[j - 1] = (x->data[j] - x->data[j - 2]) / 2.0;
    }

    varargout_1->data[x->size[0] - 1] = x->data[x->size[0] - 1] - x->data
      [x->size[0] - 2];
  } else {
    loop_ub = varargout_1->size[0];
    j = varargout_1->size[0];
    varargout_1->size[0] = loop_ub;
    Planne_emxEnsureCapacity_real_T(varargout_1, j);
    for (j = 0; j < loop_ub; j++) {
      varargout_1->data[j] = 0.0;
    }
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_exp_n(creal_T x_data[], const int32_T x_size[2])
{
  int32_T nx;
  int32_T k;
  real_T r;
  real_T b_x_re;
  nx = x_size[0] * x_size[1];
  k = 0;
  while (k <= nx - 1) {
    if (x_data[0].im == 0.0) {
      b_x_re = exp(x_data[0].re);
      r = 0.0;
    } else if (rtIsInf(x_data[0].im) && rtIsInf(x_data[0].re) && (x_data[0].re <
                0.0)) {
      b_x_re = 0.0;
      r = 0.0;
    } else {
      r = exp(x_data[0].re / 2.0);
      b_x_re = r * cos(x_data[0].im) * r;
      r *= r * sin(x_data[0].im);
    }

    x_data[0].re = b_x_re;
    x_data[0].im = r;
    k = 1;
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
creal_T PlannerModelClass::Planner_fresnel_k(real_T x)
{
  creal_T z;
  real_T xabs;
  real_T x4_data;
  real_T u_data;
  creal_T c;
  creal_T d;
  int32_T o_size[2];
  int32_T ii_size_idx_0;
  int32_T ii_size_idx_1;
  real_T u_data_re;
  real_T tmp;
  int32_T loop_ub_tmp;
  xabs = fabs(x);
  tmp = xabs * xabs;
  if (tmp < 2.5625) {
    ii_size_idx_0 = 1;
    ii_size_idx_1 = 1;
  } else {
    ii_size_idx_0 = 0;
    ii_size_idx_1 = 0;
  }

  c.re = (rtNaN);
  c.im = 0.0;
  if (0 <= ii_size_idx_0 * ii_size_idx_1 - 1) {
    x4_data = tmp * tmp;
    c.re = (((((-4.9884311457357354E-8 * x4_data + 9.5042806282985963E-6) *
               x4_data + -0.00064519143568396507) * x4_data +
              0.018884331939670384) * x4_data + -0.20552590095501388) * x4_data
            + 1.0) / ((((((3.99982968972496E-12 * x4_data +
      9.1543921577465745E-10) * x4_data + 1.2500186247959882E-7) * x4_data +
                         1.2226278902417902E-5) * x4_data +
                        0.00086802954294178428) * x4_data + 0.041214209072219982)
                      * x4_data + 1.0) * xabs;
    c.im = (((((-2991.8191940101983 * x4_data + 708840.04525773856) * x4_data +
               -6.2974148620586254E+7) * x4_data + 2.5489088057337637E+9) *
             x4_data + -4.429795180596978E+10) * x4_data +
            3.1801629787656781E+11) * tmp / ((((((x4_data + 281.37626888999432) *
      x4_data + 45584.781080653258) * x4_data + 5.1734388877009638E+6) * x4_data
      + 4.1932024589811122E+8) * x4_data + 2.2441179564534092E+10) * x4_data +
      6.0736638949008459E+11) * xabs;
  }

  if ((2.5625 <= tmp) && (tmp <= 1.367076676E+9)) {
    ii_size_idx_0 = 1;
    ii_size_idx_1 = 1;
  } else {
    ii_size_idx_0 = 0;
    ii_size_idx_1 = 0;
  }

  loop_ub_tmp = ii_size_idx_0 * ii_size_idx_1 - 1;
  if (0 <= loop_ub_tmp) {
    x4_data = 1.0 / (tmp * 3.1415926535897931);
  }

  d = c;
  o_size[0] = ii_size_idx_0;
  o_size[1] = ii_size_idx_1;
  if (0 <= loop_ub_tmp) {
    u_data = x4_data * x4_data;
    c.re = tmp * 0.0;
    c.im = tmp * 1.5707963267948966;
  }

  Planner_exp_n(&c, o_size);
  if (0 <= ii_size_idx_0 * ii_size_idx_1 - 1) {
    u_data_re = (((((((((0.42154355504367752 * u_data + 0.1434079197807589) *
                        u_data + 0.011522095507358577) * u_data +
                       0.000345017939782574) * u_data + 4.6361374928786735E-6) *
                     u_data + 3.0556898379025758E-8) * u_data +
                    1.0230451416490724E-10) * u_data + 1.7201074326816183E-13) *
                  u_data + 1.3428327623306275E-16) * u_data +
                 3.763297112699879E-20) * u_data / ((((((((((u_data +
      0.75158639835337893) * u_data + 0.11688892585919138) * u_data +
      0.0064405152650885865) * u_data + 0.00015593440916415301) * u_data +
      1.8462756734893055E-6) * u_data + 1.1269922476399903E-8) * u_data +
      3.6014002958937136E-11) * u_data + 5.8875453362157839E-14) * u_data +
      4.5200143407412973E-17) * u_data + 1.2544323709001127E-20) - 1.0;
    x4_data = ((((((((((0.50444207364338323 * u_data + 0.19710283352552341) *
                       u_data + 0.018764858409257526) * u_data +
                      0.00068407938091539307) * u_data + 1.1513882611188428E-5) *
                    u_data + 9.8285244368842225E-8) * u_data +
                   4.4534441586175015E-10) * u_data + 1.0826804113902088E-12) *
                 u_data + 1.375554606332618E-15) * u_data +
                8.3635443563067741E-19) * u_data + 1.8695871016278324E-22) *
      x4_data / (((((((((((u_data + 1.4749575992512833) * u_data +
                          0.33774898912002) * u_data + 0.025360374142033879) *
                        u_data + 0.00081467910718430615) * u_data +
                       1.2754507566772912E-5) * u_data + 1.0431458965757199E-7) *
                     u_data + 4.6068072814652043E-10) * u_data +
                    1.1027321506624028E-12) * u_data + 1.3879653125957886E-15) *
                  u_data + 8.3915881628311874E-19) * u_data +
                 1.8695871016278324E-22);
    u_data = 0.0 * u_data_re - x4_data;
    u_data_re += 0.0 * x4_data;
    x4_data = u_data * c.re - u_data_re * c.im;
    u_data_re = u_data * c.im + u_data_re * c.re;
    xabs *= 3.1415926535897931;
    if (u_data_re == 0.0) {
      u_data = x4_data / xabs;
      u_data_re = 0.0;
    } else if (x4_data == 0.0) {
      u_data = 0.0;
      u_data_re /= xabs;
    } else {
      u_data = x4_data / xabs;
      u_data_re /= xabs;
    }

    d.re = 0.5 + u_data;
    d.im = 0.5 + u_data_re;
  }

  c = d;
  ii_size_idx_0 = 0;
  if (tmp > 1.367076676E+9) {
    ii_size_idx_0 = 1;
  }

  if (0 <= ii_size_idx_0 - 1) {
    c.re = 0.5;
    c.im = 0.5;
  }

  ii_size_idx_0 = 0;
  if (x < 0.0) {
    ii_size_idx_0 = 1;
  }

  if (0 <= ii_size_idx_0 - 1) {
    d.re = -c.re;
    d.im = -c.im;
  }

  z.re = c.re;
  z.im = c.im;
  if (x < 0.0) {
    z.re = d.re;
    z.im = d.im;
  }

  return z;
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_repmat_jl(const creal_T a_data[], const int32_T *
  a_size, creal_T b_data[], int32_T b_size[2])
{
  int32_T jtilecol;
  b_size[0] = static_cast<int8_T>(*a_size);
  b_size[1] = 5;
  for (jtilecol = 0; jtilecol < 5; jtilecol++) {
    if (0 <= *a_size - 1) {
      b_data[jtilecol * *a_size] = a_data[0];
    }
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_bsxfun(const creal_T a_data[], const int32_T
  a_size[2], creal_T c_data[], int32_T c_size[2])
{
  int32_T k;
  int8_T csz_idx_0;
  int32_T br;
  int32_T ar_tmp;
  int32_T tmp;
  csz_idx_0 = static_cast<int8_T>(a_size[0]);
  c_size[0] = static_cast<int8_T>(a_size[0]);
  c_size[1] = 5;
  if (csz_idx_0 != 0) {
    for (k = 0; k < 5; k++) {
      ar_tmp = a_size[0] * k;
      br = k + 1;
      if (a_data[ar_tmp].im == 0.0) {
        tmp = csz_idx_0 * k;
        c_data[tmp].re = a_data[ar_tmp].re / static_cast<real_T>(br);
        c_data[tmp].im = 0.0;
      } else if (a_data[ar_tmp].re == 0.0) {
        tmp = csz_idx_0 * k;
        c_data[tmp].re = 0.0;
        c_data[tmp].im = a_data[ar_tmp].im / static_cast<real_T>(br);
      } else {
        tmp = csz_idx_0 * k;
        c_data[tmp].re = a_data[ar_tmp].re / static_cast<real_T>(br);
        c_data[tmp].im = a_data[ar_tmp].im / static_cast<real_T>(br);
      }
    }
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
creal_T PlannerModelClass::Planner_fresnelg(real_T x, real_T dk, real_T k,
  real_T theta)
{
  creal_T z;
  creal_T A_data[5];
  creal_T B_data[5];
  creal_T e;
  creal_T b_c;
  int32_T n;
  int32_T y;
  real_T f_r;
  real_T g_r;
  emxArray_real_T_Planner_T *tmp;
  creal_T tmp_data[5];
  emxArray_real_T_Planner_T *x_0;
  emxArray_creal_T_Planner_T *r;
  creal_T r_data;
  int32_T A_size[2];
  int32_T B_size[2];
  int32_T tmp_size[2];
  real_T C_re;
  real_T C_im;
  real_T nikx_re;
  real_T nikx_im;
  real_T s_im;
  real_T im;
  real_T t_re;
  real_T t_im;
  creal_T b_data;
  creal_T b_data_0;
  creal_T b_data_1;
  creal_T b_data_2;
  real_T re_tmp;
  int32_T t_re_tmp;
  real_T e_tmp;
  real_T t_re_tmp_0;
  real_T t_re_tmp_1;
  s_im = k * k;
  f_r = dk / s_im;
  if (f_r > 1.0E-6) {
    e = Planner_fresnel_k(sqrt(dk / 3.1415926535897931) * x + k / sqrt
                          (3.1415926535897931 * dk));
    b_c = Planner_fresnel_k(k / sqrt(3.1415926535897931 * dk));
    f_r = theta - s_im / (2.0 * dk);
    if (f_r == 0.0) {
      C_re = exp((theta - k * k / (2.0 * dk)) * 0.0);
      g_r = 0.0;
    } else {
      s_im = exp(f_r * 0.0 / 2.0);
      C_re = s_im * cos(f_r) * s_im;
      g_r = s_im * sin(f_r) * s_im;
    }

    re_tmp = sqrt(3.1415926535897931 / dk);
    f_r = re_tmp * C_re;
    g_r *= re_tmp;
    s_im = e.re - b_c.re;
    C_re = e.im - b_c.im;
    z.re = f_r * s_im - g_r * C_re;
    z.im = f_r * C_re + g_r * s_im;
  } else if (f_r < -1.0E-6) {
    e = Planner_fresnel_k(sqrt(-dk / 3.1415926535897931) * x - k / sqrt
                          (-3.1415926535897931 * dk));
    b_c = Planner_fresnel_k(-k / sqrt(-3.1415926535897931 * dk));
    g_r = -(theta - k * k / (2.0 * dk));
    if (g_r == 0.0) {
      C_re = exp((theta - k * k / (2.0 * dk)) * 0.0);
      g_r = 0.0;
    } else {
      f_r = exp((theta - k * k / (2.0 * dk)) * 0.0 / 2.0);
      C_re = f_r * cos(g_r) * f_r;
      g_r = f_r * sin(g_r) * f_r;
    }

    re_tmp = sqrt(-3.1415926535897931 / dk);
    f_r = re_tmp * C_re;
    g_r *= re_tmp;
    s_im = e.re - b_c.re;
    C_re = e.im - b_c.im;
    z.re = f_r * s_im - g_r * C_re;
    z.im = -(f_r * C_re + g_r * s_im);
  } else if (k == 0.0) {
    if (theta == 0.0) {
      C_re = exp(theta * 0.0);
      g_r = 0.0;
    } else {
      f_r = exp(theta * 0.0 / 2.0);
      C_re = f_r * cos(theta) * f_r;
      g_r = f_r * sin(theta) * f_r;
    }

    z.re = x * C_re;
    z.im = x * g_r;
  } else {
    f_r = 0.5 * dk;
    if (f_r == 0.0) {
      C_re = 0.0 * dk / s_im;
      C_im = 0.0;
    } else if (0.0 * dk == 0.0) {
      C_re = 0.0;
      C_im = f_r / s_im;
    } else {
      C_re = (rtNaN);
      C_im = f_r / s_im;
    }

    nikx_re = k * 0.0 * x;
    nikx_im = x * -k;
    if (-nikx_im == 0.0) {
      e.re = exp(-nikx_re);
      e.im = 0.0;
    } else {
      f_r = exp(-nikx_re / 2.0);
      e.re = f_r * cos(-nikx_im) * f_r;
      e.im = f_r * sin(-nikx_im) * f_r;
    }

    t_re = 1.0 - e.re;
    t_im = 0.0 - e.im;
    e.re = -e.re;
    e.im = -e.im;
    b_c.re = 1.0;
    b_c.im = 0.0;
    f_r = t_re - 0.0 * t_im;
    s_im = 0.0 * t_re + t_im;
    for (n = 0; n < 10; n++) {
      re_tmp = e.re * nikx_re - e.im * nikx_im;
      g_r = e.re * nikx_im + e.im * nikx_re;
      im = re_tmp * nikx_im + g_r * nikx_re;
      e_tmp = g_r * nikx_im;
      e.re = re_tmp * nikx_re - e_tmp;
      e.im = im;
      t_re_tmp = (n + 1) << 1;
      t_re_tmp_0 = (t_re_tmp - 1) * t_re_tmp;
      t_re_tmp_1 = (static_cast<real_T>(n) + 1.0) * 2.0;
      t_re = (t_re_tmp_0 * t_re + t_re_tmp_1 * re_tmp) + (re_tmp * nikx_re -
        e_tmp);
      t_im = (t_re_tmp_0 * t_im + t_re_tmp_1 * g_r) + im;
      g_r = b_c.re * C_re - b_c.im * C_im;
      re_tmp = b_c.re * C_im + b_c.im * C_re;
      t_re_tmp = -(n + 1);
      if (re_tmp == 0.0) {
        b_c.re = g_r / static_cast<real_T>(t_re_tmp);
        b_c.im = 0.0;
      } else if (g_r == 0.0) {
        b_c.re = 0.0;
        b_c.im = re_tmp / static_cast<real_T>(t_re_tmp);
      } else {
        b_c.re = g_r / static_cast<real_T>(t_re_tmp);
        b_c.im = re_tmp / static_cast<real_T>(t_re_tmp);
      }

      f_r += b_c.re * t_re - b_c.im * t_im;
      s_im += b_c.re * t_im + b_c.im * t_re;
    }

    if (theta == 0.0) {
      C_re = exp(theta * 0.0);
      g_r = 0.0;
    } else {
      g_r = exp(theta * 0.0 / 2.0);
      C_re = g_r * cos(theta) * g_r;
      g_r *= g_r * sin(theta);
    }

    C_im = f_r * 0.0 - s_im;
    s_im = s_im * 0.0 + f_r;
    if (s_im == 0.0) {
      f_r = C_im / k;
      s_im = 0.0;
    } else if (C_im == 0.0) {
      f_r = 0.0;
      s_im /= k;
    } else {
      f_r = C_im / k;
      s_im /= k;
    }

    z.re = f_r * C_re - s_im * g_r;
    z.im = f_r * g_r + s_im * C_re;
  }

  f_r = k * x;
  if ((x * x * fabs(dk) < 0.001) && (fabs(f_r) < 0.001)) {
    Planner_emxInit_real_T(&x_0, 1);
    C_re = dk * 0.0;
    g_r = dk * 0.5;
    n = x_0->size[0];
    x_0->size[0] = 1;
    Planne_emxEnsureCapacity_real_T(x_0, n);
    x_0->data[0] = x;
    Planner_emxInit_real_T(&tmp, 1);
    Planner_emxInit_creal_T(&r, 1);
    Planner_power(x_0, tmp);
    n = r->size[0];
    r->size[0] = tmp->size[0];
    Plann_emxEnsureCapacity_creal_T(r, n);
    t_re_tmp = tmp->size[0];
    Planner_emxFree_real_T(&x_0);
    for (n = 0; n < t_re_tmp; n++) {
      r->data[n].re = tmp->data[n] * C_re;
      r->data[n].im = tmp->data[n] * g_r;
    }

    Planner_emxFree_real_T(&tmp);
    Planner_repmat_jl(r->data, r->size, tmp_data, tmp_size);
    Planner_bsxfun(tmp_data, tmp_size, A_data, A_size);
    Planner_emxFree_creal_T(&r);
    if (A_size[0] != 0) {
      g_r = A_data[0].re * A_data[A_size[0]].im + A_data[0].im * A_data[A_size[0]]
        .re;
      A_data[A_size[0]].re = A_data[0].re * A_data[A_size[0]].re - A_data[0].im *
        A_data[A_size[0]].im;
      A_data[A_size[0]].im = g_r;
      n = A_size[0] << 1;
      g_r = A_data[n].im * A_data[A_size[0]].re + A_data[n].re * A_data[A_size[0]]
        .im;
      A_data[n].re = A_data[n].re * A_data[A_size[0]].re - A_data[n].im *
        A_data[A_size[0]].im;
      A_data[n].im = g_r;
      g_r = A_data[n].re * A_data[A_size[0] * 3].im + A_data[n].im *
        A_data[A_size[0] * 3].re;
      A_data[A_size[0] * 3].re = A_data[n].re * A_data[A_size[0] * 3].re -
        A_data[n].im * A_data[A_size[0] * 3].im;
      A_data[A_size[0] * 3].im = g_r;
      n = A_size[0] << 2;
      g_r = A_data[A_size[0] * 3].re * A_data[n].im + A_data[A_size[0] * 3].im *
        A_data[n].re;
      A_data[n].re = A_data[A_size[0] * 3].re * A_data[n].re - A_data[A_size[0] *
        3].im * A_data[n].im;
      A_data[n].im = g_r;
    }

    n = 1;
    r_data.re = x * (k * 0.0);
    r_data.im = f_r;
    Planner_repmat_jl(&r_data, &n, tmp_data, tmp_size);
    Planner_bsxfun(tmp_data, tmp_size, B_data, B_size);
    if (B_size[0] != 0) {
      g_r = B_data[0].re * B_data[B_size[0]].im + B_data[0].im * B_data[B_size[0]]
        .re;
      B_data[B_size[0]].re = B_data[0].re * B_data[B_size[0]].re - B_data[0].im *
        B_data[B_size[0]].im;
      B_data[B_size[0]].im = g_r;
      n = B_size[0] << 1;
      g_r = B_data[n].im * B_data[B_size[0]].re + B_data[n].re * B_data[B_size[0]]
        .im;
      B_data[n].re = B_data[n].re * B_data[B_size[0]].re - B_data[n].im *
        B_data[B_size[0]].im;
      B_data[n].im = g_r;
      g_r = B_data[n].re * B_data[B_size[0] * 3].im + B_data[n].im *
        B_data[B_size[0] * 3].re;
      B_data[B_size[0] * 3].re = B_data[n].re * B_data[B_size[0] * 3].re -
        B_data[n].im * B_data[B_size[0] * 3].im;
      B_data[B_size[0] * 3].im = g_r;
      n = B_size[0] << 2;
      g_r = B_data[B_size[0] * 3].re * B_data[n].im + B_data[B_size[0] * 3].im *
        B_data[n].re;
      B_data[n].re = B_data[B_size[0] * 3].re * B_data[n].re - B_data[B_size[0] *
        3].im * B_data[n].im;
      B_data[n].im = g_r;
    }

    r_data.re = 1.0;
    r_data.im = 0.0;
    for (t_re_tmp = 0; t_re_tmp < 5; t_re_tmp++) {
      y = ((t_re_tmp + 1) << 1) + 1;
      n = A_size[0] * t_re_tmp;
      if (A_data[n].im == 0.0) {
        f_r = A_data[n].re / static_cast<real_T>(y);
        s_im = 0.0;
      } else if (A_data[n].re == 0.0) {
        f_r = 0.0;
        s_im = A_data[n].im / static_cast<real_T>(y);
      } else {
        f_r = A_data[n].re / static_cast<real_T>(y);
        s_im = A_data[n].im / static_cast<real_T>(y);
      }

      for (n = 0; n < 1; n++) {
        b_data.re = r_data.re + f_r;
        b_data.im = r_data.im + s_im;
        r_data = b_data;
      }
    }

    for (t_re_tmp = 0; t_re_tmp < 5; t_re_tmp++) {
      y = t_re_tmp + 2;
      n = B_size[0] * t_re_tmp;
      if (B_data[n].im == 0.0) {
        f_r = B_data[n].re / static_cast<real_T>(y);
        s_im = 0.0;
      } else if (B_data[n].re == 0.0) {
        f_r = 0.0;
        s_im = B_data[n].im / static_cast<real_T>(y);
      } else {
        f_r = B_data[n].re / static_cast<real_T>(y);
        s_im = B_data[n].im / static_cast<real_T>(y);
      }

      for (n = 0; n < 1; n++) {
        b_data_0.re = r_data.re + f_r;
        b_data_0.im = r_data.im + s_im;
        r_data = b_data_0;
      }
    }

    for (t_re_tmp = 0; t_re_tmp < 3; t_re_tmp++) {
      n = t_re_tmp + 4;
      y = B_size[0] * t_re_tmp;
      f_r = B_data[y].re * A_data[0].re - B_data[y].im * A_data[0].im;
      s_im = B_data[y].im * A_data[0].re + B_data[y].re * A_data[0].im;
      if (s_im == 0.0) {
        f_r /= static_cast<real_T>(n);
        s_im = 0.0;
      } else if (f_r == 0.0) {
        f_r = 0.0;
        s_im /= static_cast<real_T>(n);
      } else {
        f_r /= static_cast<real_T>(n);
        s_im /= static_cast<real_T>(n);
      }

      for (n = 0; n < 1; n++) {
        b_data_2.re = r_data.re + f_r;
        b_data_2.im = r_data.im + s_im;
        r_data = b_data_2;
      }
    }

    f_r = A_data[A_size[0]].re * B_data[0].re - A_data[A_size[0]].im * B_data[0]
      .im;
    s_im = A_data[A_size[0]].re * B_data[0].im + A_data[A_size[0]].im * B_data[0]
      .re;
    if (s_im == 0.0) {
      f_r /= 6.0;
      s_im = 0.0;
    } else if (f_r == 0.0) {
      f_r = 0.0;
      s_im /= 6.0;
    } else {
      f_r /= 6.0;
      s_im /= 6.0;
    }

    for (n = 0; n < 1; n++) {
      b_data_1.re = r_data.re + f_r;
      b_data_1.im = r_data.im + s_im;
      r_data = b_data_1;
    }

    if (theta == 0.0) {
      C_re = exp(theta * 0.0);
      g_r = 0.0;
    } else {
      f_r = exp(theta * 0.0 / 2.0);
      C_re = f_r * cos(theta) * f_r;
      g_r = f_r * sin(theta) * f_r;
    }

    for (n = 0; n < 1; n++) {
      f_r = x * r_data.re;
      s_im = x * r_data.im;
      r_data.re = f_r * C_re - s_im * g_r;
      r_data.im = f_r * g_r + s_im * C_re;
    }

    z = r_data;
  }

  return z;
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_wrapToPi(real_T *theta)
{
  real_T thetaWrap;
  boolean_T rEQ0;
  real_T q;
  if (fabs(*theta) > 3.1415926535897931) {
    if (rtIsNaN(*theta + 3.1415926535897931)) {
      thetaWrap = (rtNaN);
    } else if (rtIsInf(*theta + 3.1415926535897931)) {
      thetaWrap = (rtNaN);
    } else if (*theta + 3.1415926535897931 == 0.0) {
      thetaWrap = 0.0;
    } else {
      thetaWrap = fmod(*theta + 3.1415926535897931, 6.2831853071795862);
      rEQ0 = (thetaWrap == 0.0);
      if (!rEQ0) {
        q = fabs((*theta + 3.1415926535897931) / 6.2831853071795862);
        rEQ0 = !(fabs(q - floor(q + 0.5)) > 2.2204460492503131E-16 * q);
      }

      if (rEQ0) {
        thetaWrap = 0.0;
      } else {
        if (*theta + 3.1415926535897931 < 0.0) {
          thetaWrap += 6.2831853071795862;
        }
      }
    }

    if ((thetaWrap == 0.0) && (*theta + 3.1415926535897931 > 0.0)) {
      thetaWrap = 6.2831853071795862;
    }

    *theta = thetaWrap - 3.1415926535897931;
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::FrenetReferencePath_fitClothoid(const
  emxArray_real_T_Planner_T *waypoints, emxArray_real_T_Planner_T *x,
  emxArray_real_T_Planner_T *y, emxArray_real_T_Planner_T *theta,
  emxArray_real_T_Planner_T *kappa, emxArray_real_T_Planner_T *dkappa,
  emxArray_real_T_Planner_T *s)
{
  emxArray_real_T_Planner_T *course;
  emxArray_creal_T_Planner_T *horizontalInitialPosition;
  emxArray_real_T_Planner_T *cumulativeLength;
  emxArray_real_T_Planner_T *initialCurvature;
  emxArray_real_T_Planner_T *finalCurvature;
  emxArray_real_T_Planner_T *horizontalLength;
  emxArray_real_T_Planner_T *b_y;
  emxArray_creal_T_Planner_T *horizontalInitialPosition_0;
  emxArray_real_T_Planner_T *course_0;
  emxArray_creal_T_Planner_T *horizontalInitialPosition_1;
  emxArray_real_T_Planner_T *course_1;
  Planner_emxInit_real_T(&course, 1);
  Planner_emxInit_creal_T(&horizontalInitialPosition, 1);
  Planner_clothoidG2fitCourse(waypoints, course);
  Planner_B.low_i = waypoints->size[0];
  Planner_B.nm1d2_e = horizontalInitialPosition->size[0];
  horizontalInitialPosition->size[0] = Planner_B.low_i;
  Plann_emxEnsureCapacity_creal_T(horizontalInitialPosition, Planner_B.nm1d2_e);
  for (Planner_B.nm1d2_e = 0; Planner_B.nm1d2_e < Planner_B.low_i;
       Planner_B.nm1d2_e++) {
    horizontalInitialPosition->data[Planner_B.nm1d2_e].re = waypoints->
      data[Planner_B.nm1d2_e];
    horizontalInitialPosition->data[Planner_B.nm1d2_e].im = waypoints->
      data[Planner_B.nm1d2_e + waypoints->size[0]];
  }

  if (2 > waypoints->size[0]) {
    Planner_B.low_ip1 = 0;
    Planner_B.high_i = 0;
    Planner_B.mid_i = 0;
    Planner_B.f = 0;
  } else {
    Planner_B.low_ip1 = 1;
    Planner_B.high_i = waypoints->size[0];
    Planner_B.mid_i = 1;
    Planner_B.f = waypoints->size[0];
  }

  Planner_emxInit_creal_T(&horizontalInitialPosition_0, 1);
  if (1 > waypoints->size[0] - 1) {
    Planner_B.low_i = -1;
  } else {
    Planner_B.low_i = waypoints->size[0] - 2;
  }

  Planner_B.nm1d2_e = horizontalInitialPosition_0->size[0];
  horizontalInitialPosition_0->size[0] = Planner_B.low_i + 1;
  Plann_emxEnsureCapacity_creal_T(horizontalInitialPosition_0, Planner_B.nm1d2_e);
  for (Planner_B.nm1d2_e = 0; Planner_B.nm1d2_e <= Planner_B.low_i;
       Planner_B.nm1d2_e++) {
    horizontalInitialPosition_0->data[Planner_B.nm1d2_e] =
      horizontalInitialPosition->data[Planner_B.nm1d2_e];
  }

  Planner_emxInit_real_T(&course_0, 1);
  if (1 > waypoints->size[0] - 1) {
    Planner_B.low_i = -1;
  } else {
    Planner_B.low_i = waypoints->size[0] - 2;
  }

  Planner_B.nm1d2_e = course_0->size[0];
  course_0->size[0] = Planner_B.low_i + 1;
  Planne_emxEnsureCapacity_real_T(course_0, Planner_B.nm1d2_e);
  for (Planner_B.nm1d2_e = 0; Planner_B.nm1d2_e <= Planner_B.low_i;
       Planner_B.nm1d2_e++) {
    course_0->data[Planner_B.nm1d2_e] = course->data[Planner_B.nm1d2_e];
  }

  Planner_emxInit_creal_T(&horizontalInitialPosition_1, 1);
  Planner_B.nm1d2_e = horizontalInitialPosition_1->size[0];
  Planner_B.low_i = Planner_B.high_i - Planner_B.low_ip1;
  horizontalInitialPosition_1->size[0] = Planner_B.low_i;
  Plann_emxEnsureCapacity_creal_T(horizontalInitialPosition_1, Planner_B.nm1d2_e);
  for (Planner_B.nm1d2_e = 0; Planner_B.nm1d2_e < Planner_B.low_i;
       Planner_B.nm1d2_e++) {
    horizontalInitialPosition_1->data[Planner_B.nm1d2_e] =
      horizontalInitialPosition->data[Planner_B.low_ip1 + Planner_B.nm1d2_e];
  }

  Planner_emxInit_real_T(&course_1, 1);
  Planner_B.nm1d2_e = course_1->size[0];
  Planner_B.low_i = Planner_B.f - Planner_B.mid_i;
  course_1->size[0] = Planner_B.low_i;
  Planne_emxEnsureCapacity_real_T(course_1, Planner_B.nm1d2_e);
  for (Planner_B.nm1d2_e = 0; Planner_B.nm1d2_e < Planner_B.low_i;
       Planner_B.nm1d2_e++) {
    course_1->data[Planner_B.nm1d2_e] = course->data[Planner_B.mid_i +
      Planner_B.nm1d2_e];
  }

  Planner_emxInit_real_T(&initialCurvature, 1);
  Planner_emxInit_real_T(&finalCurvature, 1);
  Planner_emxInit_real_T(&horizontalLength, 1);
  Planner_clothoidG1fit2_c(horizontalInitialPosition_0, course_0,
    horizontalInitialPosition_1, course_1, initialCurvature, finalCurvature,
    horizontalLength);
  Planner_emxFree_real_T(&course_1);
  Planner_emxFree_creal_T(&horizontalInitialPosition_1);
  Planner_emxFree_real_T(&course_0);
  Planner_emxFree_creal_T(&horizontalInitialPosition_0);
  if (horizontalLength->size[0] != 1) {
    Planner_B.nm1d2_e = x->size[0];
    x->size[0] = horizontalLength->size[0];
    Planne_emxEnsureCapacity_real_T(x, Planner_B.nm1d2_e);
    Planner_B.low_i = horizontalLength->size[0];
    for (Planner_B.nm1d2_e = 0; Planner_B.nm1d2_e < Planner_B.low_i;
         Planner_B.nm1d2_e++) {
      x->data[Planner_B.nm1d2_e] = horizontalLength->data[Planner_B.nm1d2_e];
    }

    switch (horizontalLength->size[0]) {
     case 0:
     case 1:
      break;

     default:
      Planner_B.nm1d2_e = 0;
      while (Planner_B.nm1d2_e <= horizontalLength->size[0] - 2) {
        x->data[Planner_B.nm1d2_e + 1] += x->data[Planner_B.nm1d2_e];
        Planner_B.nm1d2_e++;
      }
      break;
    }
  } else {
    Planner_B.nm1d2_e = x->size[0];
    x->size[0] = horizontalLength->size[0];
    Planne_emxEnsureCapacity_real_T(x, Planner_B.nm1d2_e);
    Planner_B.low_i = horizontalLength->size[0];
    for (Planner_B.nm1d2_e = 0; Planner_B.nm1d2_e < Planner_B.low_i;
         Planner_B.nm1d2_e++) {
      x->data[Planner_B.nm1d2_e] = horizontalLength->data[Planner_B.nm1d2_e];
    }
  }

  Planner_emxInit_real_T(&cumulativeLength, 1);
  Planner_B.nm1d2_e = cumulativeLength->size[0];
  cumulativeLength->size[0] = x->size[0] + 1;
  Planne_emxEnsureCapacity_real_T(cumulativeLength, Planner_B.nm1d2_e);
  cumulativeLength->data[0] = 0.0;
  Planner_B.low_i = x->size[0];
  for (Planner_B.nm1d2_e = 0; Planner_B.nm1d2_e < Planner_B.low_i;
       Planner_B.nm1d2_e++) {
    cumulativeLength->data[Planner_B.nm1d2_e + 1] = x->data[Planner_B.nm1d2_e];
  }

  Planner_emxInit_real_T(&b_y, 2);
  Planner_B.kd = Planner_sum_a(horizontalLength);
  if (rtIsNaN(Planner_B.kd)) {
    Planner_B.nm1d2_e = b_y->size[0] * b_y->size[1];
    b_y->size[0] = 1;
    b_y->size[1] = 1;
    Planne_emxEnsureCapacity_real_T(b_y, Planner_B.nm1d2_e);
    b_y->data[0] = (rtNaN);
  } else if (Planner_B.kd < 0.0) {
    b_y->size[0] = 1;
    b_y->size[1] = 0;
  } else if (rtIsInf(Planner_B.kd) && (0.0 == Planner_B.kd)) {
    Planner_B.nm1d2_e = b_y->size[0] * b_y->size[1];
    b_y->size[0] = 1;
    b_y->size[1] = 1;
    Planne_emxEnsureCapacity_real_T(b_y, Planner_B.nm1d2_e);
    b_y->data[0] = (rtNaN);
  } else {
    Planner_B.ndbl_o = floor(Planner_B.kd / 0.005 + 0.5);
    Planner_B.apnd_b = Planner_B.ndbl_o * 0.005;
    Planner_B.cdiff_n = Planner_B.apnd_b - Planner_B.kd;
    if (fabs(Planner_B.cdiff_n) < 4.4408920985006262E-16 * Planner_B.kd) {
      Planner_B.ndbl_o++;
      Planner_B.apnd_b = Planner_B.kd;
    } else if (Planner_B.cdiff_n > 0.0) {
      Planner_B.apnd_b = (Planner_B.ndbl_o - 1.0) * 0.005;
    } else {
      Planner_B.ndbl_o++;
    }

    if (Planner_B.ndbl_o >= 0.0) {
      Planner_B.low_i = static_cast<int32_T>(Planner_B.ndbl_o) - 1;
    } else {
      Planner_B.low_i = -1;
    }

    Planner_B.nm1d2_e = b_y->size[0] * b_y->size[1];
    b_y->size[0] = 1;
    b_y->size[1] = Planner_B.low_i + 1;
    Planne_emxEnsureCapacity_real_T(b_y, Planner_B.nm1d2_e);
    if (Planner_B.low_i + 1 > 0) {
      b_y->data[0] = 0.0;
      if (Planner_B.low_i + 1 > 1) {
        b_y->data[Planner_B.low_i] = Planner_B.apnd_b;
        Planner_B.nm1d2_e = Planner_B.low_i / 2;
        Planner_B.low_ip1 = 1;
        while (Planner_B.low_ip1 - 1 <= Planner_B.nm1d2_e - 2) {
          Planner_B.kd = static_cast<real_T>(Planner_B.low_ip1) * 0.005;
          b_y->data[Planner_B.low_ip1] = Planner_B.kd;
          b_y->data[Planner_B.low_i - Planner_B.low_ip1] = Planner_B.apnd_b -
            Planner_B.kd;
          Planner_B.low_ip1++;
        }

        if (Planner_B.nm1d2_e << 1 == Planner_B.low_i) {
          b_y->data[Planner_B.nm1d2_e] = Planner_B.apnd_b / 2.0;
        } else {
          Planner_B.kd = static_cast<real_T>(Planner_B.nm1d2_e) * 0.005;
          b_y->data[Planner_B.nm1d2_e] = Planner_B.kd;
          b_y->data[Planner_B.nm1d2_e + 1] = Planner_B.apnd_b - Planner_B.kd;
        }
      }
    }
  }

  Planner_B.nm1d2_e = s->size[0];
  s->size[0] = b_y->size[1];
  Planne_emxEnsureCapacity_real_T(s, Planner_B.nm1d2_e);
  Planner_B.low_i = b_y->size[1];
  for (Planner_B.nm1d2_e = 0; Planner_B.nm1d2_e < Planner_B.low_i;
       Planner_B.nm1d2_e++) {
    s->data[Planner_B.nm1d2_e] = b_y->data[Planner_B.nm1d2_e];
  }

  Planner_emxFree_real_T(&b_y);
  Planner_B.nm1d2_e = kappa->size[0];
  kappa->size[0] = s->size[0];
  Planne_emxEnsureCapacity_real_T(kappa, Planner_B.nm1d2_e);
  Planner_B.nm1d2_e = x->size[0];
  x->size[0] = s->size[0];
  Planne_emxEnsureCapacity_real_T(x, Planner_B.nm1d2_e);
  Planner_B.nm1d2_e = y->size[0];
  y->size[0] = s->size[0];
  Planne_emxEnsureCapacity_real_T(y, Planner_B.nm1d2_e);
  Planner_B.nm1d2_e = theta->size[0];
  theta->size[0] = s->size[0];
  Planne_emxEnsureCapacity_real_T(theta, Planner_B.nm1d2_e);
  Planner_B.nm1d2_e = 0;
  while (Planner_B.nm1d2_e <= s->size[0] - 1) {
    Planner_B.apnd_b = (rtNaN);
    if ((s->data[Planner_B.nm1d2_e] >= cumulativeLength->data[0]) && (s->
         data[Planner_B.nm1d2_e] <= cumulativeLength->data
         [cumulativeLength->size[0] - 1])) {
      Planner_B.apnd_b = ceil((s->data[Planner_B.nm1d2_e] -
        cumulativeLength->data[0]) / (cumulativeLength->data[1] -
        cumulativeLength->data[0]));
      if ((Planner_B.apnd_b >= 1.0) && (Planner_B.apnd_b <
           cumulativeLength->size[0]) && (s->data[Planner_B.nm1d2_e] >=
           cumulativeLength->data[static_cast<int32_T>(Planner_B.apnd_b) - 1]) &&
          (s->data[Planner_B.nm1d2_e] < cumulativeLength->data
           [static_cast<int32_T>(Planner_B.apnd_b)])) {
      } else {
        Planner_B.low_i = 1;
        Planner_B.low_ip1 = 2;
        Planner_B.high_i = cumulativeLength->size[0];
        while (Planner_B.high_i > Planner_B.low_ip1) {
          Planner_B.mid_i = (Planner_B.low_i >> 1) + (Planner_B.high_i >> 1);
          if (((Planner_B.low_i & 1) == 1) && ((Planner_B.high_i & 1) == 1)) {
            Planner_B.mid_i++;
          }

          if (s->data[Planner_B.nm1d2_e] >= cumulativeLength->
              data[Planner_B.mid_i - 1]) {
            Planner_B.low_i = Planner_B.mid_i;
            Planner_B.low_ip1 = Planner_B.mid_i + 1;
          } else {
            Planner_B.high_i = Planner_B.mid_i;
          }
        }

        Planner_B.apnd_b = Planner_B.low_i;
      }
    }

    Planner_B.low_i = static_cast<int32_T>(Planner_B.apnd_b) - 1;
    Planner_B.kd = (finalCurvature->data[Planner_B.low_i] -
                    initialCurvature->data[Planner_B.low_i]) /
      horizontalLength->data[Planner_B.low_i];
    Planner_B.ndbl_o = s->data[Planner_B.nm1d2_e] - cumulativeLength->
      data[Planner_B.low_i];
    kappa->data[Planner_B.nm1d2_e] = initialCurvature->data[Planner_B.low_i] +
      Planner_B.ndbl_o * Planner_B.kd;
    Planner_B.xy = Planner_fresnelg(Planner_B.ndbl_o, Planner_B.kd,
      initialCurvature->data[static_cast<int32_T>(Planner_B.apnd_b) - 1],
      course->data[static_cast<int32_T>(Planner_B.apnd_b) - 1]);
    Planner_B.apnd_b = ((Planner_B.kd / 2.0 * Planner_B.ndbl_o +
                         initialCurvature->data[Planner_B.low_i]) *
                        Planner_B.ndbl_o + course->data[Planner_B.low_i]) * 0.0;
    Planner_B.kd = (Planner_B.kd / 2.0 * Planner_B.ndbl_o +
                    initialCurvature->data[Planner_B.low_i]) * Planner_B.ndbl_o
      + course->data[Planner_B.low_i];
    if (Planner_B.kd == 0.0) {
      Planner_B.apnd_b = exp(Planner_B.apnd_b);
      Planner_B.kd = 0.0;
    } else {
      Planner_B.ndbl_o = exp(Planner_B.apnd_b / 2.0);
      Planner_B.apnd_b = Planner_B.ndbl_o * cos(Planner_B.kd) * Planner_B.ndbl_o;
      Planner_B.kd = Planner_B.ndbl_o * sin(Planner_B.kd) * Planner_B.ndbl_o;
    }

    x->data[Planner_B.nm1d2_e] = horizontalInitialPosition->data[Planner_B.low_i]
      .re + Planner_B.xy.re;
    y->data[Planner_B.nm1d2_e] = horizontalInitialPosition->data[Planner_B.low_i]
      .im + Planner_B.xy.im;
    theta->data[Planner_B.nm1d2_e] = rt_atan2d_snf(Planner_B.kd,
      Planner_B.apnd_b);
    Planner_wrapToPi(&theta->data[Planner_B.nm1d2_e]);
    Planner_B.nm1d2_e++;
  }

  Planner_emxFree_real_T(&horizontalLength);
  Planner_emxFree_real_T(&finalCurvature);
  Planner_emxFree_real_T(&initialCurvature);
  Planner_emxFree_real_T(&cumulativeLength);
  Planner_emxFree_creal_T(&horizontalInitialPosition);
  Planner_gradient(kappa, dkappa);
  Planner_gradient(s, course);
  Planner_B.nm1d2_e = dkappa->size[0];
  Planne_emxEnsureCapacity_real_T(dkappa, Planner_B.nm1d2_e);
  Planner_B.low_i = dkappa->size[0];
  for (Planner_B.nm1d2_e = 0; Planner_B.nm1d2_e < Planner_B.low_i;
       Planner_B.nm1d2_e++) {
    dkappa->data[Planner_B.nm1d2_e] /= course->data[Planner_B.nm1d2_e];
  }

  Planner_emxFree_real_T(&course);
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::trajectoryOptimalFrenet_initial
  (trajectoryOptimalFrenet_Plann_T *obj, c_nav_algs_internal_FrenetRef_T *iobj_0)
{
  emxArray_real_T_Planner_T *Waypoints;
  emxArray_real_T_Planner_T *x;
  emxArray_real_T_Planner_T *y;
  emxArray_real_T_Planner_T *theta;
  emxArray_real_T_Planner_T *kappa;
  emxArray_real_T_Planner_T *dkappa;
  emxArray_real_T_Planner_T *s;
  Planner_emxInit_real_T(&Waypoints, 2);
  Planner_B.i = Waypoints->size[0] * Waypoints->size[1];
  Waypoints->size[0] = obj->InternalWaypoints->size[0];
  Waypoints->size[1] = obj->InternalWaypoints->size[1];
  Planne_emxEnsureCapacity_real_T(Waypoints, Planner_B.i);
  Planner_B.loop_ub_a = obj->InternalWaypoints->size[0] * obj->
    InternalWaypoints->size[1] - 1;
  for (Planner_B.i = 0; Planner_B.i <= Planner_B.loop_ub_a; Planner_B.i++) {
    Waypoints->data[Planner_B.i] = obj->InternalWaypoints->data[Planner_B.i];
  }

  Planner_emxInit_real_T(&x, 1);
  Planner_emxInit_real_T(&y, 1);
  Planner_emxInit_real_T(&theta, 1);
  Planner_emxInit_real_T(&kappa, 1);
  Planner_emxInit_real_T(&dkappa, 1);
  Planner_emxInit_real_T(&s, 1);
  FrenetReferencePath_fitClothoid(Waypoints, x, y, theta, kappa, dkappa, s);
  Planner_B.i = iobj_0->ReferencePathPoints->size[0] *
    iobj_0->ReferencePathPoints->size[1];
  iobj_0->ReferencePathPoints->size[0] = x->size[0];
  iobj_0->ReferencePathPoints->size[1] = 6;
  Planne_emxEnsureCapacity_real_T(iobj_0->ReferencePathPoints, Planner_B.i);
  Planner_B.loop_ub_a = x->size[0];
  Planner_emxFree_real_T(&Waypoints);
  for (Planner_B.i = 0; Planner_B.i < Planner_B.loop_ub_a; Planner_B.i++) {
    iobj_0->ReferencePathPoints->data[Planner_B.i] = x->data[Planner_B.i];
  }

  Planner_B.loop_ub_a = y->size[0];
  for (Planner_B.i = 0; Planner_B.i < Planner_B.loop_ub_a; Planner_B.i++) {
    iobj_0->ReferencePathPoints->data[Planner_B.i + x->size[0]] = y->
      data[Planner_B.i];
  }

  Planner_B.loop_ub_a = theta->size[0];
  for (Planner_B.i = 0; Planner_B.i < Planner_B.loop_ub_a; Planner_B.i++) {
    iobj_0->ReferencePathPoints->data[(Planner_B.i + x->size[0]) + y->size[0]] =
      theta->data[Planner_B.i];
  }

  Planner_B.loop_ub_a = kappa->size[0];
  for (Planner_B.i = 0; Planner_B.i < Planner_B.loop_ub_a; Planner_B.i++) {
    iobj_0->ReferencePathPoints->data[((Planner_B.i + x->size[0]) + y->size[0])
      + theta->size[0]] = kappa->data[Planner_B.i];
  }

  Planner_B.loop_ub_a = dkappa->size[0];
  for (Planner_B.i = 0; Planner_B.i < Planner_B.loop_ub_a; Planner_B.i++) {
    iobj_0->ReferencePathPoints->data[(((Planner_B.i + x->size[0]) + y->size[0])
      + theta->size[0]) + kappa->size[0]] = dkappa->data[Planner_B.i];
  }

  Planner_B.loop_ub_a = s->size[0];
  for (Planner_B.i = 0; Planner_B.i < Planner_B.loop_ub_a; Planner_B.i++) {
    iobj_0->ReferencePathPoints->data[((((Planner_B.i + x->size[0]) + y->size[0])
      + theta->size[0]) + kappa->size[0]) + dkappa->size[0]] = s->
      data[Planner_B.i];
  }

  Planner_emxFree_real_T(&s);
  Planner_emxFree_real_T(&dkappa);
  Planner_emxFree_real_T(&kappa);
  Planner_emxFree_real_T(&theta);
  Planner_emxFree_real_T(&y);
  Planner_emxFree_real_T(&x);
  obj->ReferencePathObject = iobj_0;
}

void PlannerModelClass::emxInitStruct_s_fhzYLGPfn7BCotW
  (s_fhzYLGPfn7BCotWpMIpy4B_Plan_T *pStruct)
{
  Planner_emxInit_real_T(&pStruct->Trajectory, 2);
}

void PlannerModelClass::Planner_emxCopy_real_T(emxArray_real_T_Planner_T **dst,
  emxArray_real_T_Planner_T * const *src)
{
  int32_T i;
  int32_T numElDst;
  int32_T numElSrc;
  numElDst = 1;
  numElSrc = 1;
  for (i = 0; i < (*dst)->numDimensions; i++) {
    numElDst *= (*dst)->size[i];
    numElSrc *= (*src)->size[i];
  }

  for (i = 0; i < (*dst)->numDimensions; i++) {
    (*dst)->size[i] = (*src)->size[i];
  }

  Planne_emxEnsureCapacity_real_T(*dst, numElDst);
  for (i = 0; i < numElSrc; i++) {
    (*dst)->data[i] = (*src)->data[i];
  }
}

void PlannerModelClass::emxCopyStruct_s_5o3TTXhvGmcFoCq
  (s_5o3TTXhvGmcFoCqAuLVwJE_Plan_T *dst, const s_5o3TTXhvGmcFoCqAuLVwJE_Plan_T
   *src)
{
  Planner_emxCopy_real_T(&dst->Longitudinal, &src->Longitudinal);
  Planner_emxCopy_real_T(&dst->Lateral, &src->Lateral);
  Planner_emxCopy_real_T(&dst->Time, &src->Time);
  dst->Speed = src->Speed;
  dst->Acceleration = src->Acceleration;
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::FrenetSampler_set_TerminalState
  (nav_algs_internal_FrenetSampl_T *obj, const emxArray_real_T_Planner_T
   *TerminalStates_Longitudinal, const emxArray_real_T_Planner_T
   *TerminalStates_Lateral, const emxArray_real_T_Planner_T *TerminalStates_Time,
   real_T TerminalStates_Speed, real_T TerminalStates_Acceleration)
{
  int32_T loop_ub;
  int32_T i;
  i = obj->TerminalStates.Longitudinal->size[0] *
    obj->TerminalStates.Longitudinal->size[1];
  obj->TerminalStates.Longitudinal->size[0] = 1;
  obj->TerminalStates.Longitudinal->size[1] = TerminalStates_Longitudinal->size
    [1];
  Planne_emxEnsureCapacity_real_T(obj->TerminalStates.Longitudinal, i);
  loop_ub = TerminalStates_Longitudinal->size[0] *
    TerminalStates_Longitudinal->size[1] - 1;
  for (i = 0; i <= loop_ub; i++) {
    obj->TerminalStates.Longitudinal->data[i] =
      TerminalStates_Longitudinal->data[i];
  }

  i = obj->TerminalStates.Lateral->size[0] * obj->TerminalStates.Lateral->size[1];
  obj->TerminalStates.Lateral->size[0] = 1;
  obj->TerminalStates.Lateral->size[1] = TerminalStates_Lateral->size[1];
  Planne_emxEnsureCapacity_real_T(obj->TerminalStates.Lateral, i);
  loop_ub = TerminalStates_Lateral->size[0] * TerminalStates_Lateral->size[1] -
    1;
  for (i = 0; i <= loop_ub; i++) {
    obj->TerminalStates.Lateral->data[i] = TerminalStates_Lateral->data[i];
  }

  i = obj->TerminalStates.Time->size[0] * obj->TerminalStates.Time->size[1];
  obj->TerminalStates.Time->size[0] = TerminalStates_Time->size[0];
  obj->TerminalStates.Time->size[1] = TerminalStates_Time->size[1];
  Planne_emxEnsureCapacity_real_T(obj->TerminalStates.Time, i);
  loop_ub = TerminalStates_Time->size[0] * TerminalStates_Time->size[1] - 1;
  for (i = 0; i <= loop_ub; i++) {
    obj->TerminalStates.Time->data[i] = TerminalStates_Time->data[i];
  }

  obj->TerminalStates.Speed = TerminalStates_Speed;
  obj->TerminalStates.Acceleration = TerminalStates_Acceleration;
}

void PlannerModelClass::emxFreeStruct_s_5o3TTXhvGmcFoCq
  (s_5o3TTXhvGmcFoCqAuLVwJE_Plan_T *pStruct)
{
  Planner_emxFree_real_T(&pStruct->Longitudinal);
  Planner_emxFree_real_T(&pStruct->Lateral);
  Planner_emxFree_real_T(&pStruct->Time);
}

void PlannerModelClass::emxExpand_s_fhzYLGPfn7BCotWpMIp
  (emxArray_s_fhzYLGPfn7BCotWpMI_T *emxArray, int32_T fromIndex, int32_T toIndex)
{
  int32_T i;
  for (i = fromIndex; i < toIndex; i++) {
    emxInitStruct_s_fhzYLGPfn7BCotW(&emxArray->data[i]);
  }
}

void PlannerModelClass::emxFreeStruct_s_fhzYLGPfn7BCotW
  (s_fhzYLGPfn7BCotWpMIpy4B_Plan_T *pStruct)
{
  Planner_emxFree_real_T(&pStruct->Trajectory);
}

void PlannerModelClass::emxTrim_s_fhzYLGPfn7BCotWpMIpy4
  (emxArray_s_fhzYLGPfn7BCotWpMI_T *emxArray, int32_T fromIndex, int32_T toIndex)
{
  int32_T i;
  for (i = fromIndex; i < toIndex; i++) {
    emxFreeStruct_s_fhzYLGPfn7BCotW(&emxArray->data[i]);
  }
}

void PlannerModelClass::emxEnsureCapacity_s_fhzYLGPfn7B
  (emxArray_s_fhzYLGPfn7BCotWpMI_T *emxArray, int32_T oldNumel)
{
  int32_T newNumel;
  int32_T i;
  void *newData;
  if (oldNumel < 0) {
    oldNumel = 0;
  }

  newNumel = 1;
  for (i = 0; i < emxArray->numDimensions; i++) {
    newNumel *= emxArray->size[i];
  }

  if (newNumel > emxArray->allocatedSize) {
    i = emxArray->allocatedSize;
    if (i < 16) {
      i = 16;
    }

    while (i < newNumel) {
      if (i > 1073741823) {
        i = MAX_int32_T;
      } else {
        i <<= 1;
      }
    }

    newData = calloc(static_cast<uint32_T>(i), sizeof
                     (s_fhzYLGPfn7BCotWpMIpy4B_Plan_T));
    if (emxArray->data != NULL) {
      memcpy(newData, emxArray->data, sizeof(s_fhzYLGPfn7BCotWpMIpy4B_Plan_T)
             * oldNumel);
      if (emxArray->canFreeData) {
        free(emxArray->data);
      }
    }

    emxArray->data = (s_fhzYLGPfn7BCotWpMIpy4B_Plan_T *)newData;
    emxArray->allocatedSize = i;
    emxArray->canFreeData = true;
  }

  if (oldNumel > newNumel) {
    emxTrim_s_fhzYLGPfn7BCotWpMIpy4(emxArray, newNumel, oldNumel);
  } else {
    if (oldNumel < newNumel) {
      emxExpand_s_fhzYLGPfn7BCotWpMIp(emxArray, oldNumel, newNumel);
    }
  }
}

void PlannerModelClass::Planner_emxCopyMatrix_real_T(real_T dst[4], const real_T
  src[4])
{
  dst[0] = src[0];
  dst[1] = src[1];
  dst[2] = src[2];
  dst[3] = src[3];
}

void PlannerModelClass::emxCopyStruct_s_fhzYLGPfn7BCotW
  (s_fhzYLGPfn7BCotWpMIpy4B_Plan_T *dst, const s_fhzYLGPfn7BCotWpMIpy4B_Plan_T
   *src)
{
  Planner_emxCopy_real_T(&dst->Trajectory, &src->Trajectory);
  dst->Cost = src->Cost;
  dst->MaxAcceleration = src->MaxAcceleration;
  dst->MaxCurvature = src->MaxCurvature;
  Planner_emxCopyMatrix_real_T(dst->Feasible, src->Feasible);
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
trajectoryOptimalFrenet_Plann_T *PlannerModelClass::
  trajectoryOptimalFrenet_traject(trajectoryOptimalFrenet_Plann_T *obj, const
  real_T refPath_data[], const int32_T refPath_size[2],
  validatorOccupancyMap_Planner_T *stateValidator,
  nav_algs_internal_FrenetSampl_T *iobj_0, c_nav_algs_internal_FrenetRef_T
  *iobj_1)
{
  trajectoryOptimalFrenet_Plann_T *b_obj;
  emxArray_real_T_Planner_T *x;
  c_nav_algs_internal_FrenetRef_T *referencePathObject;
  nav_algs_internal_FrenetSampl_T *c_obj;
  int32_T exitg1;
  b_obj = obj;
  Planner_B.diffDist_size[0] = refPath_size[0];
  Planner_B.diffDist_size[1] = 2;
  Planner_B.loop_ub_tmp = refPath_size[0] * refPath_size[1] - 1;
  if (0 <= Planner_B.loop_ub_tmp) {
    memcpy(&Planner_B.diffDist_data[0], &refPath_data[0], (Planner_B.loop_ub_tmp
            + 1) * sizeof(real_T));
  }

  Planner_circshift(Planner_B.diffDist_data, Planner_B.diffDist_size);
  for (Planner_B.varargin_1 = 0; Planner_B.varargin_1 <= Planner_B.loop_ub_tmp;
       Planner_B.varargin_1++) {
    Planner_B.diffDist_data[Planner_B.varargin_1] =
      refPath_data[Planner_B.varargin_1] -
      Planner_B.diffDist_data[Planner_B.varargin_1];
  }

  Planner_B.diffDist_size_l[0] = refPath_size[0];
  Planner_B.diffDist_size_l[1] = 2;
  Planner_B.khi = refPath_size[0] << 1;
  for (Planner_B.varargin_1 = 0; Planner_B.varargin_1 < Planner_B.khi;
       Planner_B.varargin_1++) {
    Planner_B.diffDist_data_m[Planner_B.varargin_1] =
      Planner_B.diffDist_data[Planner_B.varargin_1] *
      Planner_B.diffDist_data[Planner_B.varargin_1];
  }

  Planner_emxInit_real_T(&x, 1);
  Planner_B.diffDist_data_g.data = &Planner_B.diffDist_data_m[0];
  Planner_B.diffDist_data_g.size = &Planner_B.diffDist_size_l[0];
  Planner_B.diffDist_data_g.allocatedSize = 3866;
  Planner_B.diffDist_data_g.numDimensions = 2;
  Planner_B.diffDist_data_g.canFreeData = false;
  Planner_sum(&Planner_B.diffDist_data_g, x);
  Planner_sqrt(x);
  if ((x->size[0] != 1) && (x->size[0] != 0)) {
    Planner_B.varargin_1 = x->size[0];
    if (x->size[0] != 1) {
      Planner_B.khi = 0;
      while (Planner_B.khi <= Planner_B.varargin_1 - 2) {
        x->data[Planner_B.khi + 1] += x->data[Planner_B.khi];
        Planner_B.khi++;
      }
    }
  }

  Planner_sortIdx(x->data, x->size, Planner_B.idx_data, &Planner_B.idx_size);
  Planner_B.varargin_1 = 0;
  while (Planner_B.varargin_1 <= x->size[0] - 1) {
    Planner_B.b_b_data[Planner_B.varargin_1] = x->
      data[Planner_B.idx_data[Planner_B.varargin_1] - 1];
    Planner_B.varargin_1++;
  }

  Planner_count_nonfinites(Planner_B.b_b_data, x->size[0], &Planner_B.varargin_1,
    &Planner_B.khi, &Planner_B.nb, &Planner_B.nNaN);
  Planner_B.nb = -1;
  Planner_emxFree_real_T(&x);
  if (Planner_B.varargin_1 > 0) {
    Planner_B.nb = 0;
  }

  Planner_B.khi += Planner_B.varargin_1;
  while (Planner_B.varargin_1 + 1 <= Planner_B.khi) {
    Planner_B.b_x_l = Planner_B.b_b_data[Planner_B.varargin_1];
    do {
      exitg1 = 0;
      Planner_B.varargin_1++;
      if (Planner_B.varargin_1 + 1 > Planner_B.khi) {
        exitg1 = 1;
      } else {
        Planner_B.absx = fabs(Planner_B.b_x_l / 2.0);
        if ((!rtIsInf(Planner_B.absx)) && (!rtIsNaN(Planner_B.absx))) {
          if (Planner_B.absx <= 2.2250738585072014E-308) {
            Planner_B.absx = 4.94065645841247E-324;
          } else {
            frexp(Planner_B.absx, &Planner_B.exponent);
            Planner_B.absx = ldexp(1.0, Planner_B.exponent - 53);
          }
        } else {
          Planner_B.absx = (rtNaN);
        }

        if ((fabs(Planner_B.b_x_l - Planner_B.b_b_data[Planner_B.varargin_1]) <
             Planner_B.absx) || (rtIsInf(Planner_B.b_b_data[Planner_B.varargin_1])
             && rtIsInf(Planner_B.b_x_l) &&
             ((Planner_B.b_b_data[Planner_B.varargin_1] > 0.0) ==
              (Planner_B.b_x_l > 0.0)))) {
        } else {
          exitg1 = 1;
        }
      }
    } while (exitg1 == 0);

    Planner_B.nb++;
    Planner_B.b_b_data[Planner_B.nb] = Planner_B.b_x_l;
  }

  Planner_B.varargin_1 = obj->InternalWaypoints->size[0] *
    obj->InternalWaypoints->size[1];
  obj->InternalWaypoints->size[0] = refPath_size[0];
  obj->InternalWaypoints->size[1] = 2;
  Planne_emxEnsureCapacity_real_T(obj->InternalWaypoints, Planner_B.varargin_1);
  for (Planner_B.varargin_1 = 0; Planner_B.varargin_1 <= Planner_B.loop_ub_tmp;
       Planner_B.varargin_1++) {
    obj->InternalWaypoints->data[Planner_B.varargin_1] =
      refPath_data[Planner_B.varargin_1];
  }

  emxInitStruct_s_5o3TTXhvGmcFoCq(&Planner_B.TerminalStates_g);
  trajectoryOptimalFrenet_initial(obj, iobj_1);
  obj->StateValidator = stateValidator;
  Planner_B.varargin_1 = Planner_B.TerminalStates_g.Longitudinal->size[0] *
    Planner_B.TerminalStates_g.Longitudinal->size[1];
  Planner_B.TerminalStates_g.Longitudinal->size[0] = 1;
  Planner_B.TerminalStates_g.Longitudinal->size[1] = 5;
  Planne_emxEnsureCapacity_real_T(Planner_B.TerminalStates_g.Longitudinal,
    Planner_B.varargin_1);
  for (Planner_B.varargin_1 = 0; Planner_B.varargin_1 < 5; Planner_B.varargin_1
       ++) {
    Planner_B.TerminalStates_g.Longitudinal->data[Planner_B.varargin_1] = 15.0 *
      static_cast<real_T>(Planner_B.varargin_1) + 30.0;
  }

  Planner_B.varargin_1 = Planner_B.TerminalStates_g.Lateral->size[0] *
    Planner_B.TerminalStates_g.Lateral->size[1];
  Planner_B.TerminalStates_g.Lateral->size[0] = 1;
  Planner_B.TerminalStates_g.Lateral->size[1] = 5;
  Planne_emxEnsureCapacity_real_T(Planner_B.TerminalStates_g.Lateral,
    Planner_B.varargin_1);
  for (Planner_B.varargin_1 = 0; Planner_B.varargin_1 < 5; Planner_B.varargin_1
       ++) {
    Planner_B.TerminalStates_g.Lateral->data[Planner_B.varargin_1] =
      static_cast<real_T>(Planner_B.varargin_1) + -2.0;
  }

  emxInitStruct_s_fhzYLGPfn7BCotW(&Planner_B.b);
  Planner_B.varargin_1 = Planner_B.TerminalStates_g.Time->size[0] *
    Planner_B.TerminalStates_g.Time->size[1];
  Planner_B.TerminalStates_g.Time->size[0] = 1;
  Planner_B.TerminalStates_g.Time->size[1] = 1;
  Planne_emxEnsureCapacity_real_T(Planner_B.TerminalStates_g.Time,
    Planner_B.varargin_1);
  Planner_B.TerminalStates_g.Time->data[0] = 7.0;
  Planner_B.TerminalStates_g.Speed = 10.0;
  Planner_B.TerminalStates_g.Acceleration = 0.0;
  emxCopyStruct_s_5o3TTXhvGmcFoCq(&obj->InternalTerminalStates,
    &Planner_B.TerminalStates_g);
  emxCopyStruct_s_5o3TTXhvGmcFoCq(&Planner_B.TerminalStates_g,
    &obj->InternalTerminalStates);
  referencePathObject = obj->ReferencePathObject;
  iobj_0->ReferencePathObject = referencePathObject;
  iobj_0->TimeResolution = 0.1;
  FrenetSampler_set_TerminalState(iobj_0,
    Planner_B.TerminalStates_g.Longitudinal, Planner_B.TerminalStates_g.Lateral,
    Planner_B.TerminalStates_g.Time, Planner_B.TerminalStates_g.Speed,
    Planner_B.TerminalStates_g.Acceleration);
  iobj_0->Weights.Time = 0.0;
  iobj_0->Weights.Deviation = 1.0;
  iobj_0->Weights.ArcLength = 0.0;
  iobj_0->Weights.LateralSmoothness = 0.0;
  iobj_0->Weights.LongitudinalSmoothness = 0.0;
  iobj_0->NumSegments = 1.0;
  iobj_0->DeviationOffset = 0.0;
  obj->SamplerObject = iobj_0;
  c_obj = obj->SamplerObject;
  c_obj->Weights.Time = 0.0;
  c_obj->Weights.Deviation = 1.0;
  c_obj->Weights.ArcLength = 0.0;
  c_obj->Weights.LateralSmoothness = 0.0;
  c_obj->Weights.LongitudinalSmoothness = 0.0;
  c_obj = obj->SamplerObject;
  c_obj->TimeResolution = 0.1;
  obj->FeasibilityParameters.MaxCurvature = 0.1;
  obj->FeasibilityParameters.MaxAcceleration = 2.5;
  Planner_B.varargin_1 = Planner_B.b.Trajectory->size[0] *
    Planner_B.b.Trajectory->size[1];
  Planner_B.b.Trajectory->size[0] = 10;
  Planner_B.b.Trajectory->size[1] = 7;
  Planne_emxEnsureCapacity_real_T(Planner_B.b.Trajectory, Planner_B.varargin_1);
  emxFreeStruct_s_5o3TTXhvGmcFoCq(&Planner_B.TerminalStates_g);
  for (Planner_B.varargin_1 = 0; Planner_B.varargin_1 < 70; Planner_B.varargin_1
       ++) {
    Planner_B.b.Trajectory->data[Planner_B.varargin_1] = 0.0;
  }

  Planner_B.b.Cost = 0.0;
  Planner_B.b.MaxAcceleration = 0.0;
  Planner_B.b.MaxCurvature = 0.0;
  Planner_B.b.Feasible[0] = 0.0;
  Planner_B.b.Feasible[1] = 0.0;
  Planner_B.b.Feasible[2] = 0.0;
  Planner_B.b.Feasible[3] = 0.0;
  Planner_B.varargin_1 = obj->TrajectoryList->size[0] * obj->
    TrajectoryList->size[1];
  obj->TrajectoryList->size[0] = 1;
  obj->TrajectoryList->size[1] = 1;
  emxEnsureCapacity_s_fhzYLGPfn7B(obj->TrajectoryList, Planner_B.varargin_1);
  emxCopyStruct_s_fhzYLGPfn7BCotW(&obj->TrajectoryList->data[0], &Planner_B.b);
  obj->NumSegments = 1.0;
  obj->SamplerObject->NumSegments = 1.0;
  obj->SamplerObject->DeviationOffset = 0.0;
  emxFreeStruct_s_fhzYLGPfn7BCotW(&Planner_B.b);
  return b_obj;
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_wrapToPi_g(emxArray_real_T_Planner_T *theta)
{
  emxArray_real_T_Planner_T *y;
  int32_T b_k;
  boolean_T b_y;
  emxArray_boolean_T_Planner_T *x;
  emxArray_real_T_Planner_T *z1;
  int32_T loop_ub;
  boolean_T exitg1;
  Planner_emxInit_real_T(&y, 1);
  b_k = y->size[0];
  y->size[0] = theta->size[0];
  Planne_emxEnsureCapacity_real_T(y, b_k);
  for (b_k = 0; b_k < theta->size[0]; b_k++) {
    y->data[b_k] = fabs(theta->data[b_k]);
  }

  Planner_emxInit_boolean_T(&x, 1);
  b_k = x->size[0];
  x->size[0] = y->size[0];
  Pla_emxEnsureCapacity_boolean_T(x, b_k);
  loop_ub = y->size[0];
  for (b_k = 0; b_k < loop_ub; b_k++) {
    x->data[b_k] = (y->data[b_k] > 3.1415926535897931);
  }

  b_y = false;
  b_k = 1;
  exitg1 = false;
  while ((!exitg1) && (b_k <= x->size[0])) {
    if (!x->data[b_k - 1]) {
      b_k++;
    } else {
      b_y = true;
      exitg1 = true;
    }
  }

  if (b_y) {
    b_k = theta->size[0];
    Planne_emxEnsureCapacity_real_T(theta, b_k);
    loop_ub = theta->size[0];
    for (b_k = 0; b_k < loop_ub; b_k++) {
      theta->data[b_k] += 3.1415926535897931;
    }

    Planner_emxInit_real_T(&z1, 1);
    b_k = y->size[0];
    y->size[0] = theta->size[0];
    Planne_emxEnsureCapacity_real_T(y, b_k);
    b_k = z1->size[0];
    z1->size[0] = y->size[0];
    Planne_emxEnsureCapacity_real_T(z1, b_k);
    loop_ub = y->size[0];
    for (b_k = 0; b_k < loop_ub; b_k++) {
      z1->data[b_k] = y->data[b_k];
    }

    for (b_k = 0; b_k < y->size[0]; b_k++) {
      z1->data[b_k] = Planner_mod(theta->data[b_k], 6.2831853071795862);
    }

    b_k = y->size[0];
    y->size[0] = z1->size[0];
    Planne_emxEnsureCapacity_real_T(y, b_k);
    loop_ub = z1->size[0];
    for (b_k = 0; b_k < loop_ub; b_k++) {
      y->data[b_k] = z1->data[b_k];
    }

    b_k = x->size[0];
    x->size[0] = z1->size[0];
    Pla_emxEnsureCapacity_boolean_T(x, b_k);
    loop_ub = z1->size[0];
    for (b_k = 0; b_k < loop_ub; b_k++) {
      x->data[b_k] = (z1->data[b_k] == 0.0);
    }

    Planner_emxFree_real_T(&z1);
    for (b_k = 0; b_k < x->size[0]; b_k++) {
      if (x->data[b_k] && (theta->data[b_k] > 0.0)) {
        y->data[b_k] = 6.2831853071795862;
      }
    }

    b_k = theta->size[0];
    theta->size[0] = y->size[0];
    Planne_emxEnsureCapacity_real_T(theta, b_k);
    loop_ub = y->size[0];
    for (b_k = 0; b_k < loop_ub; b_k++) {
      theta->data[b_k] = y->data[b_k] - 3.1415926535897931;
    }
  }

  Planner_emxFree_boolean_T(&x);
  Planner_emxFree_real_T(&y);
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_angdiff(const emxArray_real_T_Planner_T *x,
  const emxArray_real_T_Planner_T *y, emxArray_real_T_Planner_T *delta)
{
  int32_T loop_ub;
  int32_T i;
  i = delta->size[0];
  delta->size[0] = y->size[0];
  Planne_emxEnsureCapacity_real_T(delta, i);
  loop_ub = y->size[0];
  for (i = 0; i < loop_ub; i++) {
    delta->data[i] = y->data[i] - x->data[i];
  }

  Planner_wrapToPi_g(delta);
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::FrenetReferencePath_interpolate(const
  emxArray_real_T_Planner_T *pathPoints, const real_T startIdx_data[], const
  int32_T startIdx_size[2], const real_T endIdx_data[], const int32_T
  endIdx_size[2], const real_T s_data[], const int32_T s_size[2], real_T
  pathPoint_data[], int32_T pathPoint_size[2])
{
  real_T startPoint_data[6];
  real_T endPoint_data[6];
  real_T weight_data;
  real_T x_data;
  real_T y_data;
  real_T kappa_data;
  real_T b_y;
  real_T a0n_data;
  emxArray_real_T_Planner_T *c_y;
  emxArray_real_T_Planner_T *b_x;
  int32_T k;
  boolean_T d_y;
  emxArray_boolean_T_Planner_T *c_x;
  int32_T loop_ub;
  int32_T loop_ub_0;
  int32_T loop_ub_1;
  int32_T loop_ub_2;
  emxArray_real_T_Planner_T *b_x_0;
  emxArray_real_T_Planner_T a0n_data_0;
  int32_T startPoint_size_idx_0;
  int32_T endPoint_size_idx_0;
  real_T b_y_tmp;
  boolean_T exitg1;
  startPoint_size_idx_0 = startIdx_size[1];
  endPoint_size_idx_0 = endIdx_size[1];
  loop_ub_1 = startIdx_size[1];
  loop_ub_2 = endIdx_size[1];
  for (k = 0; k < 6; k++) {
    for (loop_ub = 0; loop_ub < loop_ub_1; loop_ub++) {
      startPoint_data[loop_ub + startPoint_size_idx_0 * k] = pathPoints->data
        [(pathPoints->size[0] * k + static_cast<int32_T>(startIdx_data[loop_ub]))
        - 1];
    }

    for (loop_ub = 0; loop_ub < loop_ub_2; loop_ub++) {
      endPoint_data[loop_ub + endPoint_size_idx_0 * k] = pathPoints->data
        [(pathPoints->size[0] * k + static_cast<int32_T>(endIdx_data[loop_ub]))
        - 1];
    }
  }

  b_y_tmp = s_data[0] - startPoint_data[startIdx_size[1] * 5];
  b_y = fabs(b_y_tmp);
  loop_ub_1 = endIdx_size[1];
  for (k = 0; k < loop_ub_1; k++) {
    weight_data = b_y / (endPoint_data[endPoint_size_idx_0 * 5 + k] -
                         startPoint_data[startPoint_size_idx_0 * 5 + k]);
    x_data = (1.0 - weight_data) * startPoint_data[k] + weight_data *
      endPoint_data[k];
    y_data = (1.0 - weight_data) * startPoint_data[k + startPoint_size_idx_0] +
      endPoint_data[k + endPoint_size_idx_0] * weight_data;
    kappa_data = startPoint_data[startPoint_size_idx_0 * 3 + k] * (1.0 -
      weight_data) + endPoint_data[endPoint_size_idx_0 * 3 + k] * weight_data;
    weight_data = startPoint_data[(startPoint_size_idx_0 << 2) + k] * (1.0 -
      weight_data) + endPoint_data[(endPoint_size_idx_0 << 2) + k] * weight_data;
  }

  Planner_emxInit_real_T(&b_x, 1);
  loop_ub_1 = endIdx_size[1];
  k = b_x->size[0];
  b_x->size[0] = endIdx_size[1];
  Planne_emxEnsureCapacity_real_T(b_x, k);
  for (k = 0; k < loop_ub_1; k++) {
    b_x->data[k] = endPoint_data[endPoint_size_idx_0 * 5 + k] -
      startPoint_data[startPoint_size_idx_0 * 5 + k];
  }

  Planner_emxInit_real_T(&c_y, 1);
  k = c_y->size[0];
  c_y->size[0] = b_x->size[0];
  Planne_emxEnsureCapacity_real_T(c_y, k);
  k = 0;
  while (k <= b_x->size[0] - 1) {
    c_y->data[0] = fabs(b_x->data[0]);
    k = 1;
  }

  Planner_emxInit_boolean_T(&c_x, 1);
  k = c_x->size[0];
  c_x->size[0] = c_y->size[0];
  Pla_emxEnsureCapacity_boolean_T(c_x, k);
  loop_ub_1 = c_y->size[0];
  for (k = 0; k < loop_ub_1; k++) {
    c_x->data[k] = (c_y->data[k] <= 2.2204460492503131E-16);
  }

  Planner_emxFree_real_T(&c_y);
  d_y = (c_x->size[0] != 0);
  if (d_y) {
    k = 0;
    exitg1 = false;
    while ((!exitg1) && (k <= c_x->size[0] - 1)) {
      if (!c_x->data[0]) {
        d_y = false;
        exitg1 = true;
      } else {
        k = 1;
      }
    }
  }

  Planner_emxFree_boolean_T(&c_x);
  if (d_y) {
    loop_ub_1 = startIdx_size[1];
    loop_ub = startIdx_size[1];
    for (k = 0; k < loop_ub_1; k++) {
      a0n_data = startPoint_data[(startPoint_size_idx_0 << 1) + k];
    }
  } else {
    loop_ub_1 = startIdx_size[1];
    k = b_x->size[0];
    b_x->size[0] = startIdx_size[1];
    Planne_emxEnsureCapacity_real_T(b_x, k);
    for (k = 0; k < loop_ub_1; k++) {
      b_x->data[k] = startPoint_data[(startPoint_size_idx_0 << 1) + k];
    }

    Planner_wrapToPi_g(b_x);
    loop_ub = b_x->size[0];
    loop_ub_1 = b_x->size[0];
    for (k = 0; k < loop_ub_1; k++) {
      a0n_data = b_x->data[k];
    }

    loop_ub_1 = endIdx_size[1];
    k = b_x->size[0];
    b_x->size[0] = endIdx_size[1];
    Planne_emxEnsureCapacity_real_T(b_x, k);
    for (k = 0; k < loop_ub_1; k++) {
      b_x->data[k] = endPoint_data[(endPoint_size_idx_0 << 1) + k];
    }

    Planner_emxInit_real_T(&b_x_0, 1);
    Planner_wrapToPi_g(b_x);
    k = b_x_0->size[0];
    b_x_0->size[0] = b_x->size[0];
    Planne_emxEnsureCapacity_real_T(b_x_0, k);
    loop_ub_1 = b_x->size[0];
    for (k = 0; k < loop_ub_1; k++) {
      b_x_0->data[k] = b_x->data[k];
    }

    a0n_data_0.data = &a0n_data;
    a0n_data_0.size = &loop_ub;
    a0n_data_0.allocatedSize = 1;
    a0n_data_0.numDimensions = 1;
    a0n_data_0.canFreeData = false;
    Planner_angdiff(&a0n_data_0, b_x_0, b_x);
    k = b_x->size[0];
    b_x->size[0] = loop_ub;
    Planne_emxEnsureCapacity_real_T(b_x, k);
    loop_ub_1 = loop_ub;
    Planner_emxFree_real_T(&b_x_0);
    for (k = 0; k < loop_ub_1; k++) {
      b_x->data[k] = b_y_tmp / (endPoint_data[endPoint_size_idx_0 * 5 + k] -
        startPoint_data[startPoint_size_idx_0 * 5 + k]) * b_x->data[k] +
        a0n_data;
    }

    Planner_wrapToPi_g(b_x);
    loop_ub = b_x->size[0];
    loop_ub_1 = b_x->size[0];
    for (k = 0; k < loop_ub_1; k++) {
      a0n_data = b_x->data[k];
    }
  }

  Planner_emxFree_real_T(&b_x);
  pathPoint_size[0] = 1;
  if (s_size[1] != 0) {
    k = s_size[1];
  } else {
    k = 0;
  }

  pathPoint_size[1] = (((((endIdx_size[1] != 0) + (endIdx_size[1] != 0)) +
    (loop_ub != 0)) + (endIdx_size[1] != 0)) + (endIdx_size[1] != 0)) + k;
  loop_ub_1 = (endIdx_size[1] != 0);
  loop_ub_2 = (endIdx_size[1] != 0);
  loop_ub = (loop_ub != 0);
  startPoint_size_idx_0 = (endIdx_size[1] != 0);
  endPoint_size_idx_0 = (endIdx_size[1] != 0);
  if (s_size[1] != 0) {
    k = s_size[1];
  } else {
    k = 0;
  }

  loop_ub_0 = k - 1;
  if (0 <= loop_ub_1 - 1) {
    pathPoint_data[0] = x_data;
  }

  if (0 <= loop_ub_2 - 1) {
    pathPoint_data[loop_ub_1] = y_data;
  }

  for (k = 0; k < loop_ub; k++) {
    pathPoint_data[loop_ub_1 + loop_ub_2] = a0n_data;
  }

  if (0 <= startPoint_size_idx_0 - 1) {
    pathPoint_data[(loop_ub_1 + loop_ub_2) + loop_ub] = kappa_data;
  }

  if (0 <= endPoint_size_idx_0 - 1) {
    pathPoint_data[((loop_ub_1 + loop_ub_2) + loop_ub) + startPoint_size_idx_0] =
      weight_data;
  }

  for (k = 0; k <= loop_ub_0; k++) {
    pathPoint_data[((((k + loop_ub_1) + loop_ub_2) + loop_ub) +
                    startPoint_size_idx_0) + endPoint_size_idx_0] = s_data[k];
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_merge(emxArray_int32_T_Planner_T *idx,
  emxArray_real_T_Planner_T *x, int32_T offset, int32_T np, int32_T nq,
  emxArray_int32_T_Planner_T *iwork, emxArray_real_T_Planner_T *xwork)
{
  int32_T exitg1;
  if (nq != 0) {
    Planner_B.offset1 = np + nq;
    Planner_B.p_p = 0;
    while (Planner_B.p_p <= Planner_B.offset1 - 1) {
      Planner_B.q_p = offset + Planner_B.p_p;
      iwork->data[Planner_B.p_p] = idx->data[Planner_B.q_p];
      xwork->data[Planner_B.p_p] = x->data[Planner_B.q_p];
      Planner_B.p_p++;
    }

    Planner_B.p_p = 0;
    Planner_B.q_p = np;
    Planner_B.iout = offset - 1;
    do {
      exitg1 = 0;
      Planner_B.iout++;
      if (xwork->data[Planner_B.p_p] <= xwork->data[Planner_B.q_p]) {
        idx->data[Planner_B.iout] = iwork->data[Planner_B.p_p];
        x->data[Planner_B.iout] = xwork->data[Planner_B.p_p];
        if (Planner_B.p_p + 1 < np) {
          Planner_B.p_p++;
        } else {
          exitg1 = 1;
        }
      } else {
        idx->data[Planner_B.iout] = iwork->data[Planner_B.q_p];
        x->data[Planner_B.iout] = xwork->data[Planner_B.q_p];
        if (Planner_B.q_p + 1 < Planner_B.offset1) {
          Planner_B.q_p++;
        } else {
          Planner_B.offset1 = Planner_B.iout - Planner_B.p_p;
          while (Planner_B.p_p + 1 <= np) {
            Planner_B.q_p = (Planner_B.offset1 + Planner_B.p_p) + 1;
            idx->data[Planner_B.q_p] = iwork->data[Planner_B.p_p];
            x->data[Planner_B.q_p] = xwork->data[Planner_B.p_p];
            Planner_B.p_p++;
          }

          exitg1 = 1;
        }
      }
    } while (exitg1 == 0);
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_merge_block(emxArray_int32_T_Planner_T *idx,
  emxArray_real_T_Planner_T *x, int32_T offset, int32_T n, int32_T preSortLevel,
  emxArray_int32_T_Planner_T *iwork, emxArray_real_T_Planner_T *xwork)
{
  Planner_B.nPairs_k = n >> preSortLevel;
  Planner_B.bLen_c = 1 << preSortLevel;
  while (Planner_B.nPairs_k > 1) {
    if ((Planner_B.nPairs_k & 1U) != 0U) {
      Planner_B.nPairs_k--;
      Planner_B.tailOffset = Planner_B.bLen_c * Planner_B.nPairs_k;
      Planner_B.nTail = n - Planner_B.tailOffset;
      if (Planner_B.nTail > Planner_B.bLen_c) {
        Planner_merge(idx, x, offset + Planner_B.tailOffset, Planner_B.bLen_c,
                      Planner_B.nTail - Planner_B.bLen_c, iwork, xwork);
      }
    }

    Planner_B.tailOffset = Planner_B.bLen_c << 1;
    Planner_B.nPairs_k >>= 1;
    Planner_B.nTail = 0;
    while (Planner_B.nTail <= Planner_B.nPairs_k - 1) {
      Planner_merge(idx, x, offset + Planner_B.nTail * Planner_B.tailOffset,
                    Planner_B.bLen_c, Planner_B.bLen_c, iwork, xwork);
      Planner_B.nTail++;
    }

    Planner_B.bLen_c = Planner_B.tailOffset;
  }

  if (n > Planner_B.bLen_c) {
    Planner_merge(idx, x, offset, Planner_B.bLen_c, n - Planner_B.bLen_c, iwork,
                  xwork);
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_sortIdx_n(emxArray_real_T_Planner_T *x,
  emxArray_int32_T_Planner_T *idx)
{
  emxArray_int32_T_Planner_T *iwork;
  emxArray_real_T_Planner_T *xwork;
  emxArray_real_T_Planner_T *b_x;
  int32_T exitg1;
  Planner_B.nLastBlock = x->size[0];
  Planner_B.preSortLevel = idx->size[0];
  idx->size[0] = Planner_B.nLastBlock;
  Plann_emxEnsureCapacity_int32_T(idx, Planner_B.preSortLevel);
  for (Planner_B.preSortLevel = 0; Planner_B.preSortLevel < Planner_B.nLastBlock;
       Planner_B.preSortLevel++) {
    idx->data[Planner_B.preSortLevel] = 0;
  }

  if (x->size[0] != 0) {
    Planner_emxInit_real_T(&b_x, 1);
    Planner_B.preSortLevel = b_x->size[0];
    b_x->size[0] = x->size[0];
    Planne_emxEnsureCapacity_real_T(b_x, Planner_B.preSortLevel);
    Planner_B.nBlocks = x->size[0];
    for (Planner_B.preSortLevel = 0; Planner_B.preSortLevel < Planner_B.nBlocks;
         Planner_B.preSortLevel++) {
      b_x->data[Planner_B.preSortLevel] = x->data[Planner_B.preSortLevel];
    }

    Planner_B.n_m = x->size[0];
    Planner_B.x4[0] = 0.0;
    Planner_B.idx4[0] = 0;
    Planner_B.x4[1] = 0.0;
    Planner_B.idx4[1] = 0;
    Planner_B.x4[2] = 0.0;
    Planner_B.idx4[2] = 0;
    Planner_B.x4[3] = 0.0;
    Planner_B.idx4[3] = 0;
    Planner_emxInit_real_T(&xwork, 1);
    Planner_B.preSortLevel = xwork->size[0];
    xwork->size[0] = x->size[0];
    Planne_emxEnsureCapacity_real_T(xwork, Planner_B.preSortLevel);
    Planner_B.nBlocks = x->size[0];
    for (Planner_B.preSortLevel = 0; Planner_B.preSortLevel < Planner_B.nBlocks;
         Planner_B.preSortLevel++) {
      xwork->data[Planner_B.preSortLevel] = 0.0;
    }

    Planner_B.nBlocks = 0;
    Planner_B.ib = 0;
    Planner_B.wOffset = 0;
    while (Planner_B.wOffset <= Planner_B.n_m - 1) {
      if (rtIsNaN(b_x->data[Planner_B.wOffset])) {
        Planner_B.preSortLevel = (Planner_B.n_m - Planner_B.nBlocks) - 1;
        idx->data[Planner_B.preSortLevel] = Planner_B.wOffset + 1;
        xwork->data[Planner_B.preSortLevel] = b_x->data[Planner_B.wOffset];
        Planner_B.nBlocks++;
      } else {
        Planner_B.ib++;
        Planner_B.idx4[Planner_B.ib - 1] = Planner_B.wOffset + 1;
        Planner_B.x4[Planner_B.ib - 1] = b_x->data[Planner_B.wOffset];
        if (Planner_B.ib == 4) {
          Planner_B.ib = Planner_B.wOffset - Planner_B.nBlocks;
          if (Planner_B.x4[0] <= Planner_B.x4[1]) {
            Planner_B.preSortLevel = 1;
            Planner_B.bLen = 2;
          } else {
            Planner_B.preSortLevel = 2;
            Planner_B.bLen = 1;
          }

          if (Planner_B.x4[2] <= Planner_B.x4[3]) {
            Planner_B.bLen2 = 3;
            Planner_B.nPairs = 4;
          } else {
            Planner_B.bLen2 = 4;
            Planner_B.nPairs = 3;
          }

          Planner_B.d_e = Planner_B.x4[Planner_B.preSortLevel - 1];
          Planner_B.d1 = Planner_B.x4[Planner_B.bLen2 - 1];
          if (Planner_B.d_e <= Planner_B.d1) {
            Planner_B.d_e = Planner_B.x4[Planner_B.bLen - 1];
            if (Planner_B.d_e <= Planner_B.d1) {
              Planner_B.perm[0] = static_cast<int8_T>(Planner_B.preSortLevel);
              Planner_B.perm[1] = static_cast<int8_T>(Planner_B.bLen);
              Planner_B.perm[2] = static_cast<int8_T>(Planner_B.bLen2);
              Planner_B.perm[3] = static_cast<int8_T>(Planner_B.nPairs);
            } else if (Planner_B.d_e <= Planner_B.x4[Planner_B.nPairs - 1]) {
              Planner_B.perm[0] = static_cast<int8_T>(Planner_B.preSortLevel);
              Planner_B.perm[1] = static_cast<int8_T>(Planner_B.bLen2);
              Planner_B.perm[2] = static_cast<int8_T>(Planner_B.bLen);
              Planner_B.perm[3] = static_cast<int8_T>(Planner_B.nPairs);
            } else {
              Planner_B.perm[0] = static_cast<int8_T>(Planner_B.preSortLevel);
              Planner_B.perm[1] = static_cast<int8_T>(Planner_B.bLen2);
              Planner_B.perm[2] = static_cast<int8_T>(Planner_B.nPairs);
              Planner_B.perm[3] = static_cast<int8_T>(Planner_B.bLen);
            }
          } else {
            Planner_B.d1 = Planner_B.x4[Planner_B.nPairs - 1];
            if (Planner_B.d_e <= Planner_B.d1) {
              if (Planner_B.x4[Planner_B.bLen - 1] <= Planner_B.d1) {
                Planner_B.perm[0] = static_cast<int8_T>(Planner_B.bLen2);
                Planner_B.perm[1] = static_cast<int8_T>(Planner_B.preSortLevel);
                Planner_B.perm[2] = static_cast<int8_T>(Planner_B.bLen);
                Planner_B.perm[3] = static_cast<int8_T>(Planner_B.nPairs);
              } else {
                Planner_B.perm[0] = static_cast<int8_T>(Planner_B.bLen2);
                Planner_B.perm[1] = static_cast<int8_T>(Planner_B.preSortLevel);
                Planner_B.perm[2] = static_cast<int8_T>(Planner_B.nPairs);
                Planner_B.perm[3] = static_cast<int8_T>(Planner_B.bLen);
              }
            } else {
              Planner_B.perm[0] = static_cast<int8_T>(Planner_B.bLen2);
              Planner_B.perm[1] = static_cast<int8_T>(Planner_B.nPairs);
              Planner_B.perm[2] = static_cast<int8_T>(Planner_B.preSortLevel);
              Planner_B.perm[3] = static_cast<int8_T>(Planner_B.bLen);
            }
          }

          Planner_B.preSortLevel = Planner_B.perm[0] - 1;
          idx->data[Planner_B.ib - 3] = Planner_B.idx4[Planner_B.preSortLevel];
          Planner_B.bLen = Planner_B.perm[1] - 1;
          idx->data[Planner_B.ib - 2] = Planner_B.idx4[Planner_B.bLen];
          Planner_B.bLen2 = Planner_B.perm[2] - 1;
          idx->data[Planner_B.ib - 1] = Planner_B.idx4[Planner_B.bLen2];
          Planner_B.nPairs = Planner_B.perm[3] - 1;
          idx->data[Planner_B.ib] = Planner_B.idx4[Planner_B.nPairs];
          b_x->data[Planner_B.ib - 3] = Planner_B.x4[Planner_B.preSortLevel];
          b_x->data[Planner_B.ib - 2] = Planner_B.x4[Planner_B.bLen];
          b_x->data[Planner_B.ib - 1] = Planner_B.x4[Planner_B.bLen2];
          b_x->data[Planner_B.ib] = Planner_B.x4[Planner_B.nPairs];
          Planner_B.ib = 0;
        }
      }

      Planner_B.wOffset++;
    }

    Planner_B.wOffset = (x->size[0] - Planner_B.nBlocks) - 1;
    if (Planner_B.ib > 0) {
      Planner_B.perm[1] = 0;
      Planner_B.perm[2] = 0;
      Planner_B.perm[3] = 0;
      switch (Planner_B.ib) {
       case 1:
        Planner_B.perm[0] = 1;
        break;

       case 2:
        if (Planner_B.x4[0] <= Planner_B.x4[1]) {
          Planner_B.perm[0] = 1;
          Planner_B.perm[1] = 2;
        } else {
          Planner_B.perm[0] = 2;
          Planner_B.perm[1] = 1;
        }
        break;

       default:
        if (Planner_B.x4[0] <= Planner_B.x4[1]) {
          if (Planner_B.x4[1] <= Planner_B.x4[2]) {
            Planner_B.perm[0] = 1;
            Planner_B.perm[1] = 2;
            Planner_B.perm[2] = 3;
          } else if (Planner_B.x4[0] <= Planner_B.x4[2]) {
            Planner_B.perm[0] = 1;
            Planner_B.perm[1] = 3;
            Planner_B.perm[2] = 2;
          } else {
            Planner_B.perm[0] = 3;
            Planner_B.perm[1] = 1;
            Planner_B.perm[2] = 2;
          }
        } else if (Planner_B.x4[0] <= Planner_B.x4[2]) {
          Planner_B.perm[0] = 2;
          Planner_B.perm[1] = 1;
          Planner_B.perm[2] = 3;
        } else if (Planner_B.x4[1] <= Planner_B.x4[2]) {
          Planner_B.perm[0] = 2;
          Planner_B.perm[1] = 3;
          Planner_B.perm[2] = 1;
        } else {
          Planner_B.perm[0] = 3;
          Planner_B.perm[1] = 2;
          Planner_B.perm[2] = 1;
        }
        break;
      }

      Planner_B.bLen2 = 0;
      while (Planner_B.bLen2 <= Planner_B.ib - 1) {
        Planner_B.preSortLevel = Planner_B.perm[Planner_B.bLen2] - 1;
        Planner_B.bLen = ((Planner_B.wOffset - Planner_B.ib) + Planner_B.bLen2)
          + 1;
        idx->data[Planner_B.bLen] = Planner_B.idx4[Planner_B.preSortLevel];
        b_x->data[Planner_B.bLen] = Planner_B.x4[Planner_B.preSortLevel];
        Planner_B.bLen2++;
      }
    }

    Planner_B.ib = (Planner_B.nBlocks >> 1) + 1;
    Planner_B.bLen = 1;
    while (Planner_B.bLen - 1 <= Planner_B.ib - 2) {
      Planner_B.bLen2 = Planner_B.wOffset + Planner_B.bLen;
      Planner_B.nPairs = idx->data[Planner_B.bLen2];
      Planner_B.preSortLevel = Planner_B.n_m - Planner_B.bLen;
      idx->data[Planner_B.bLen2] = idx->data[Planner_B.preSortLevel];
      idx->data[Planner_B.preSortLevel] = Planner_B.nPairs;
      b_x->data[Planner_B.bLen2] = xwork->data[Planner_B.preSortLevel];
      b_x->data[Planner_B.preSortLevel] = xwork->data[Planner_B.bLen2];
      Planner_B.bLen++;
    }

    if ((Planner_B.nBlocks & 1U) != 0U) {
      Planner_B.preSortLevel = Planner_B.wOffset + Planner_B.ib;
      b_x->data[Planner_B.preSortLevel] = xwork->data[Planner_B.preSortLevel];
    }

    Planner_emxInit_int32_T(&iwork, 1);
    Planner_B.preSortLevel = iwork->size[0];
    iwork->size[0] = Planner_B.nLastBlock;
    Plann_emxEnsureCapacity_int32_T(iwork, Planner_B.preSortLevel);
    for (Planner_B.preSortLevel = 0; Planner_B.preSortLevel <
         Planner_B.nLastBlock; Planner_B.preSortLevel++) {
      iwork->data[Planner_B.preSortLevel] = 0;
    }

    Planner_B.n_m = x->size[0] - Planner_B.nBlocks;
    Planner_B.preSortLevel = 2;
    if (Planner_B.n_m > 1) {
      if (x->size[0] >= 256) {
        Planner_B.nBlocks = Planner_B.n_m >> 8;
        if (Planner_B.nBlocks > 0) {
          Planner_B.wOffset = 0;
          while (Planner_B.wOffset <= Planner_B.nBlocks - 1) {
            Planner_B.ib = (Planner_B.wOffset << 8) - 1;
            for (Planner_B.nLastBlock = 0; Planner_B.nLastBlock < 6;
                 Planner_B.nLastBlock++) {
              Planner_B.bLen = 1 << (Planner_B.nLastBlock + 2);
              Planner_B.bLen2 = Planner_B.bLen << 1;
              Planner_B.nPairs = 256 >> (Planner_B.nLastBlock + 3);
              Planner_B.e_k = 0;
              while (Planner_B.e_k <= Planner_B.nPairs - 1) {
                Planner_B.preSortLevel = Planner_B.e_k * Planner_B.bLen2 +
                  Planner_B.ib;
                Planner_B.p_h = 0;
                while (Planner_B.p_h <= Planner_B.bLen2 - 1) {
                  Planner_B.q = (Planner_B.preSortLevel + Planner_B.p_h) + 1;
                  Planner_B.b_iwork[Planner_B.p_h] = idx->data[Planner_B.q];
                  Planner_B.b_xwork[Planner_B.p_h] = b_x->data[Planner_B.q];
                  Planner_B.p_h++;
                }

                Planner_B.p_h = 0;
                Planner_B.q = Planner_B.bLen;
                do {
                  exitg1 = 0;
                  Planner_B.preSortLevel++;
                  if (Planner_B.b_xwork[Planner_B.p_h] <=
                      Planner_B.b_xwork[Planner_B.q]) {
                    idx->data[Planner_B.preSortLevel] =
                      Planner_B.b_iwork[Planner_B.p_h];
                    b_x->data[Planner_B.preSortLevel] =
                      Planner_B.b_xwork[Planner_B.p_h];
                    if (Planner_B.p_h + 1 < Planner_B.bLen) {
                      Planner_B.p_h++;
                    } else {
                      exitg1 = 1;
                    }
                  } else {
                    idx->data[Planner_B.preSortLevel] =
                      Planner_B.b_iwork[Planner_B.q];
                    b_x->data[Planner_B.preSortLevel] =
                      Planner_B.b_xwork[Planner_B.q];
                    if (Planner_B.q + 1 < Planner_B.bLen2) {
                      Planner_B.q++;
                    } else {
                      Planner_B.q = Planner_B.preSortLevel - Planner_B.p_h;
                      while (Planner_B.p_h + 1 <= Planner_B.bLen) {
                        Planner_B.preSortLevel = (Planner_B.q + Planner_B.p_h) +
                          1;
                        idx->data[Planner_B.preSortLevel] =
                          Planner_B.b_iwork[Planner_B.p_h];
                        b_x->data[Planner_B.preSortLevel] =
                          Planner_B.b_xwork[Planner_B.p_h];
                        Planner_B.p_h++;
                      }

                      exitg1 = 1;
                    }
                  }
                } while (exitg1 == 0);

                Planner_B.e_k++;
              }
            }

            Planner_B.wOffset++;
          }

          Planner_B.preSortLevel = Planner_B.nBlocks << 8;
          Planner_B.nLastBlock = Planner_B.n_m - Planner_B.preSortLevel;
          if (Planner_B.nLastBlock > 0) {
            Planner_merge_block(idx, b_x, Planner_B.preSortLevel,
                                Planner_B.nLastBlock, 2, iwork, xwork);
          }

          Planner_B.preSortLevel = 8;
        }
      }

      Planner_merge_block(idx, b_x, 0, Planner_B.n_m, Planner_B.preSortLevel,
                          iwork, xwork);
    }

    Planner_emxFree_real_T(&xwork);
    Planner_emxFree_int32_T(&iwork);
    Planner_B.preSortLevel = x->size[0];
    x->size[0] = b_x->size[0];
    Planne_emxEnsureCapacity_real_T(x, Planner_B.preSortLevel);
    Planner_B.nBlocks = b_x->size[0];
    for (Planner_B.preSortLevel = 0; Planner_B.preSortLevel < Planner_B.nBlocks;
         Planner_B.preSortLevel++) {
      x->data[Planner_B.preSortLevel] = b_x->data[Planner_B.preSortLevel];
    }

    Planner_emxFree_real_T(&b_x);
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_sort(real_T x_data[], const int32_T x_size[2],
  int32_T idx_data[], int32_T idx_size[2])
{
  int32_T dim;
  real_T vwork_data[2];
  int32_T vstride;
  int32_T npages;
  int32_T b;
  int32_T b_j;
  emxArray_int32_T_Planner_T *iidx;
  emxArray_real_T_Planner_T *b_vwork;
  int32_T loop_ub;
  int32_T vwork_size_idx_0;
  dim = 1;
  if (x_size[0] != 1) {
    dim = 0;
  }

  b = x_size[dim] - 1;
  vwork_size_idx_0 = x_size[dim];
  idx_size[0] = static_cast<int8_T>(x_size[0]);
  idx_size[1] = static_cast<int8_T>(x_size[1]);
  vstride = 1;
  npages = 0;
  while (npages <= dim - 1) {
    vstride *= x_size[0];
    npages = 1;
  }

  npages = 1;
  dim += 2;
  while (dim < 3) {
    npages *= x_size[1];
    dim = 3;
  }

  dim = 0;
  Planner_emxInit_int32_T(&iidx, 1);
  Planner_emxInit_real_T(&b_vwork, 1);
  while (dim <= npages - 1) {
    for (b_j = 0; b_j < vstride; b_j++) {
      for (dim = 0; dim <= b; dim++) {
        vwork_data[dim] = x_data[dim * vstride + b_j];
      }

      dim = b_vwork->size[0];
      b_vwork->size[0] = vwork_size_idx_0;
      Planne_emxEnsureCapacity_real_T(b_vwork, dim);
      for (dim = 0; dim < vwork_size_idx_0; dim++) {
        b_vwork->data[dim] = vwork_data[dim];
      }

      Planner_sortIdx_n(b_vwork, iidx);
      vwork_size_idx_0 = b_vwork->size[0];
      loop_ub = b_vwork->size[0];
      for (dim = 0; dim < loop_ub; dim++) {
        vwork_data[dim] = b_vwork->data[dim];
      }

      for (loop_ub = 0; loop_ub <= b; loop_ub++) {
        dim = b_j + loop_ub * vstride;
        x_data[dim] = b_vwork->data[loop_ub];
        idx_data[dim] = iidx->data[loop_ub];
      }
    }

    dim = 1;
  }

  Planner_emxFree_real_T(&b_vwork);
  Planner_emxFree_int32_T(&iidx);
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::FrenetReferencePath_getCloses_l(const
  c_nav_algs_internal_FrenetRef_T *obj, real_T arcLength, real_T pathPoint[6])
{
  real_T pathPointBoundary_data[6];
  real_T pathPointIntermediate_data[6];
  real_T pathPointsConcatenated_data[12];
  real_T b_index;
  boolean_T f;
  boolean_T g;
  int32_T trueCount;
  int32_T b_trueCount;
  real_T x_data[2];
  int32_T d_result;
  real_T c_data;
  real_T pathPointsConcatenated_data_0[12];
  int32_T pathPointIntermediate_size[2];
  int32_T x_size[2];
  int32_T c_size[2];
  int32_T c_size_0[2];
  int32_T arcLength_size[2];
  int32_T pathPointBoundary_idx_0;
  int32_T pathPointIntermediate_idx_0;
  int32_T pathPointsConcatenated_size_idx;
  int32_T i_size_idx_0;
  boolean_T tmp;
  boolean_T tmp_0;
  b_index = ceil(arcLength / 0.005);
  if (b_index <= 0.0) {
    b_index = 1.0;
  }

  g = (b_index > obj->ReferencePathPoints->size[0]);
  trueCount = 0;
  if (g) {
    trueCount = 1;
  }

  if (0 <= trueCount - 1) {
    b_index = obj->ReferencePathPoints->size[0];
  }

  g = (b_index == 1.0);
  f = (b_index == obj->ReferencePathPoints->size[0]);
  b_trueCount = 0;
  pathPointIntermediate_size[0] = 0;
  pathPointIntermediate_size[1] = 6;
  if (g || f) {
    b_trueCount = 0;
    if (g || f) {
      b_trueCount = 1;
    }

    for (i_size_idx_0 = 0; i_size_idx_0 < 6; i_size_idx_0++) {
      if (0 <= b_trueCount - 1) {
        pathPointBoundary_data[b_trueCount * i_size_idx_0] =
          obj->ReferencePathPoints->data[(obj->ReferencePathPoints->size[0] *
          i_size_idx_0 + static_cast<int32_T>(b_index)) - 1];
      }
    }
  }

  tmp = !g;
  tmp_0 = !f;
  if (tmp && tmp_0) {
    trueCount = 0;
    if (tmp && tmp_0) {
      trueCount = 1;
    }

    c_size[0] = 1;
    c_size[1] = trueCount;
    c_size_0[0] = 1;
    c_size_0[1] = trueCount;
    arcLength_size[0] = 1;
    arcLength_size[1] = trueCount;
    if (0 <= trueCount - 1) {
      c_data = b_index - 1.0;
    }

    FrenetReferencePath_interpolate(obj->ReferencePathPoints, &c_data, c_size,
      &b_index, c_size_0, &arcLength, arcLength_size, pathPointIntermediate_data,
      pathPointIntermediate_size);
  }

  if (b_trueCount != 0) {
    trueCount = 6;
    pathPointBoundary_idx_0 = 1;
  } else {
    if ((pathPointIntermediate_size[0] != 0) && (pathPointIntermediate_size[1]
         != 0)) {
      trueCount = pathPointIntermediate_size[1];
    } else {
      trueCount = 6;
    }

    pathPointBoundary_idx_0 = 0;
  }

  if ((pathPointIntermediate_size[0] != 0) && (pathPointIntermediate_size[1] !=
       0)) {
    pathPointIntermediate_idx_0 = pathPointIntermediate_size[0];
  } else {
    pathPointIntermediate_idx_0 = 0;
  }

  pathPointsConcatenated_size_idx = pathPointBoundary_idx_0 +
    pathPointIntermediate_idx_0;
  for (i_size_idx_0 = 0; i_size_idx_0 < trueCount; i_size_idx_0++) {
    if (0 <= pathPointBoundary_idx_0 - 1) {
      pathPointsConcatenated_data[pathPointsConcatenated_size_idx * i_size_idx_0]
        = pathPointBoundary_data[b_trueCount * i_size_idx_0];
    }
  }

  for (i_size_idx_0 = 0; i_size_idx_0 < trueCount; i_size_idx_0++) {
    for (b_trueCount = 0; b_trueCount < pathPointIntermediate_idx_0; b_trueCount
         ++) {
      pathPointsConcatenated_data[(b_trueCount + pathPointBoundary_idx_0) +
        pathPointsConcatenated_size_idx * i_size_idx_0] =
        pathPointIntermediate_data[pathPointIntermediate_size[0] * i_size_idx_0
        + b_trueCount];
    }
  }

  if (g || f) {
    i_size_idx_0 = 1;
    b_trueCount = 1;
  } else {
    i_size_idx_0 = 0;
    b_trueCount = 0;
  }

  if (tmp && tmp_0) {
    pathPointBoundary_idx_0 = 1;
    pathPointIntermediate_idx_0 = 1;
  } else {
    pathPointBoundary_idx_0 = 0;
    pathPointIntermediate_idx_0 = 0;
  }

  if ((i_size_idx_0 != 0) && (b_trueCount != 0)) {
    d_result = 1;
  } else if ((pathPointBoundary_idx_0 != 0) && (pathPointIntermediate_idx_0 != 0))
  {
    d_result = 1;
  } else {
    d_result = (b_trueCount > 0);
    if (pathPointIntermediate_idx_0 > d_result) {
      d_result = 1;
    }
  }

  if (d_result != 0) {
    if ((i_size_idx_0 != 0) && (b_trueCount != 0)) {
      i_size_idx_0 = 1;
    } else {
      i_size_idx_0 = 0;
    }

    if ((pathPointBoundary_idx_0 != 0) && (pathPointIntermediate_idx_0 != 0)) {
      pathPointBoundary_idx_0 = 1;
    } else {
      pathPointBoundary_idx_0 = 0;
    }
  }

  x_size[0] = i_size_idx_0 + pathPointBoundary_idx_0;
  x_size[1] = d_result;
  if (0 <= d_result - 1) {
    if (0 <= i_size_idx_0 - 1) {
      x_data[0] = 1.0;
    }

    if (0 <= pathPointBoundary_idx_0 - 1) {
      x_data[i_size_idx_0] = 1.0;
    }
  }

  Planner_sort(x_data, x_size, pathPointIntermediate_size, c_size);
  pathPointBoundary_idx_0 = c_size[0] * c_size[1];
  pathPointIntermediate_idx_0 = pathPointBoundary_idx_0 - 1;
  for (i_size_idx_0 = 0; i_size_idx_0 <= pathPointIntermediate_idx_0;
       i_size_idx_0++) {
    x_data[i_size_idx_0] = pathPointIntermediate_size[i_size_idx_0];
  }

  pathPointIntermediate_idx_0 = trueCount - 1;
  for (i_size_idx_0 = 0; i_size_idx_0 <= pathPointIntermediate_idx_0;
       i_size_idx_0++) {
    for (b_trueCount = 0; b_trueCount < pathPointBoundary_idx_0; b_trueCount++)
    {
      pathPointsConcatenated_data_0[b_trueCount + pathPointBoundary_idx_0 *
        i_size_idx_0] = pathPointsConcatenated_data
        [(pathPointsConcatenated_size_idx * i_size_idx_0 + static_cast<int32_T>
          (x_data[b_trueCount])) - 1];
    }
  }

  pathPointIntermediate_idx_0 = (pathPointIntermediate_idx_0 + 1) *
    pathPointBoundary_idx_0;
  if (0 <= pathPointIntermediate_idx_0 - 1) {
    memcpy(&pathPointsConcatenated_data[0], &pathPointsConcatenated_data_0[0],
           pathPointIntermediate_idx_0 * sizeof(real_T));
  }

  for (i_size_idx_0 = 0; i_size_idx_0 < 6; i_size_idx_0++) {
    pathPoint[i_size_idx_0] =
      pathPointsConcatenated_data[pathPointBoundary_idx_0 * i_size_idx_0];
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::FrenetReferencePath_getClosestP(const
  c_nav_algs_internal_FrenetRef_T *obj, const real_T xyPoints[2], real_T
  pathPoints[6])
{
  int32_T startIdx;
  emxArray_real_T_Planner_T *result;
  emxArray_real_T_Planner_T *varargin_1;
  emxArray_real_T_Planner_T *y;
  real_T v1x;
  real_T v1y;
  int32_T nx;
  int32_T loop_ub;
  boolean_T exitg1;
  Planner_emxInit_real_T(&result, 2);
  startIdx = obj->ReferencePathPoints->size[0];
  loop_ub = obj->ReferencePathPoints->size[0];
  nx = result->size[0] * result->size[1];
  result->size[0] = startIdx;
  result->size[1] = 2;
  Planne_emxEnsureCapacity_real_T(result, nx);
  for (nx = 0; nx < startIdx; nx++) {
    result->data[nx] = obj->ReferencePathPoints->data[nx] - xyPoints[0];
  }

  for (nx = 0; nx < loop_ub; nx++) {
    result->data[nx + result->size[0]] = obj->ReferencePathPoints->data[nx +
      obj->ReferencePathPoints->size[0]] - xyPoints[1];
  }

  Planner_emxInit_real_T(&y, 2);
  nx = y->size[0] * y->size[1];
  y->size[0] = result->size[0];
  y->size[1] = 2;
  Planne_emxEnsureCapacity_real_T(y, nx);
  nx = result->size[0] << 1;
  for (startIdx = 0; startIdx < nx; startIdx++) {
    y->data[startIdx] = result->data[startIdx] * result->data[startIdx];
  }

  Planner_emxFree_real_T(&result);
  Planner_emxInit_real_T(&varargin_1, 1);
  Planner_sum(y, varargin_1);
  Planner_emxFree_real_T(&y);
  if (varargin_1->size[0] <= 2) {
    if (varargin_1->size[0] == 1) {
      nx = 1;
    } else if (varargin_1->data[0] > varargin_1->data[1]) {
      nx = 2;
    } else if (rtIsNaN(varargin_1->data[0])) {
      if (!rtIsNaN(varargin_1->data[1])) {
        nx = 2;
      } else {
        nx = 1;
      }
    } else {
      nx = 1;
    }
  } else {
    if (!rtIsNaN(varargin_1->data[0])) {
      nx = 1;
    } else {
      nx = 0;
      startIdx = 2;
      exitg1 = false;
      while ((!exitg1) && (startIdx <= varargin_1->size[0])) {
        if (!rtIsNaN(varargin_1->data[startIdx - 1])) {
          nx = startIdx;
          exitg1 = true;
        } else {
          startIdx++;
        }
      }
    }

    if (nx == 0) {
      nx = 1;
    } else {
      v1x = varargin_1->data[nx - 1];
      for (startIdx = nx; startIdx < varargin_1->size[0]; startIdx++) {
        if (v1x > varargin_1->data[startIdx]) {
          v1x = varargin_1->data[startIdx];
          nx = startIdx + 1;
        }
      }
    }
  }

  Planner_emxFree_real_T(&varargin_1);
  if (static_cast<real_T>(nx) - 1.0 > 1.0) {
    v1x = static_cast<real_T>(nx) - 1.0;
  } else {
    v1x = 1.0;
  }

  startIdx = static_cast<int32_T>(v1x) - 1;
  v1x = obj->ReferencePathPoints->size[0];
  if (static_cast<real_T>(nx) + 1.0 < v1x) {
    v1x = static_cast<real_T>(nx) + 1.0;
  }

  nx = static_cast<int32_T>(v1x) - 1;
  v1x = obj->ReferencePathPoints->data[nx] - obj->ReferencePathPoints->
    data[startIdx];
  v1y = obj->ReferencePathPoints->data[nx + obj->ReferencePathPoints->size[0]] -
    obj->ReferencePathPoints->data[startIdx + obj->ReferencePathPoints->size[0]];
  FrenetReferencePath_getCloses_l(obj, ((xyPoints[1] - obj->
    ReferencePathPoints->data[startIdx + obj->ReferencePathPoints->size[0]]) *
    v1y + (xyPoints[0] - obj->ReferencePathPoints->data[startIdx]) * v1x) / sqrt
    (v1x * v1x + v1y * v1y) + obj->ReferencePathPoints->data
    [obj->ReferencePathPoints->size[0] * 5 + startIdx], pathPoints);
}

void PlannerModelClass::Planner_emxInit_char_T(emxArray_char_T_Planner_T
  **pEmxArray, int32_T numDimensions)
{
  emxArray_char_T_Planner_T *emxArray;
  int32_T i;
  *pEmxArray = (emxArray_char_T_Planner_T *)malloc(sizeof
    (emxArray_char_T_Planner_T));
  emxArray = *pEmxArray;
  emxArray->data = (char_T *)NULL;
  emxArray->numDimensions = numDimensions;
  emxArray->size = (int32_T *)malloc(sizeof(int32_T) * numDimensions);
  emxArray->allocatedSize = 0;
  emxArray->canFreeData = true;
  for (i = 0; i < numDimensions; i++) {
    emxArray->size[i] = 0;
  }
}

void PlannerModelClass::Planne_emxEnsureCapacity_char_T
  (emxArray_char_T_Planner_T *emxArray, int32_T oldNumel)
{
  int32_T newNumel;
  int32_T i;
  void *newData;
  if (oldNumel < 0) {
    oldNumel = 0;
  }

  newNumel = 1;
  for (i = 0; i < emxArray->numDimensions; i++) {
    newNumel *= emxArray->size[i];
  }

  if (newNumel > emxArray->allocatedSize) {
    i = emxArray->allocatedSize;
    if (i < 16) {
      i = 16;
    }

    while (i < newNumel) {
      if (i > 1073741823) {
        i = MAX_int32_T;
      } else {
        i <<= 1;
      }
    }

    newData = calloc(static_cast<uint32_T>(i), sizeof(char_T));
    if (emxArray->data != NULL) {
      memcpy(newData, emxArray->data, sizeof(char_T) * oldNumel);
      if (emxArray->canFreeData) {
        free(emxArray->data);
      }
    }

    emxArray->data = (char_T *)newData;
    emxArray->allocatedSize = i;
    emxArray->canFreeData = true;
  }
}

void PlannerModelClass::Planner_emxFree_char_T(emxArray_char_T_Planner_T
  **pEmxArray)
{
  if (*pEmxArray != (emxArray_char_T_Planner_T *)NULL) {
    if (((*pEmxArray)->data != (char_T *)NULL) && (*pEmxArray)->canFreeData) {
      free((*pEmxArray)->data);
    }

    free((*pEmxArray)->size);
    free(*pEmxArray);
    *pEmxArray = (emxArray_char_T_Planner_T *)NULL;
  }
}

real_T rt_roundd_snf(real_T u)
{
  real_T y;
  if (fabs(u) < 4.503599627370496E+15) {
    if (u >= 0.5) {
      y = floor(u + 0.5);
    } else if (u > -0.5) {
      y = u * 0.0;
    } else {
      y = ceil(u - 0.5);
    }
  } else {
    y = u;
  }

  return y;
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::trajectoryOptimalFrenet_cart2fr
  (trajectoryOptimalFrenet_Plann_T *obj, const real_T cartesianStates[6], real_T
   frenetStates[6])
{
  real_T pathPoint[6];
  real_T deltaTheta;
  c_nav_algs_internal_FrenetRef_T *b_obj;
  emxArray_char_T_Planner_T *charStr;
  real_T refTheta;
  real_T dx;
  real_T dy;
  int32_T nbytes;
  real_T scale;
  real_T absxk;
  real_T t;
  int32_T tmp;
  real_T frenetStates_tmp;
  FrenetReferencePath_getClosestP(obj->ReferencePathObject, &cartesianStates[0],
    pathPoint);
  deltaTheta = cartesianStates[2] - pathPoint[2];
  Planner_wrapToPi(&deltaTheta);
  if ((deltaTheta <= -1.5707963267948966) || (deltaTheta >= 1.5707963267948966))
  {
    Planner_emxInit_char_T(&charStr, 2);
    nbytes = (int32_T)snprintf(NULL, 0, "%.2f", deltaTheta) + 1;
    tmp = charStr->size[0] * charStr->size[1];
    charStr->size[0] = 1;
    charStr->size[1] = nbytes;
    Planne_emxEnsureCapacity_char_T(charStr, tmp);
    snprintf(&charStr->data[0], (size_t)nbytes, "%.2f", deltaTheta);
    Planner_emxFree_char_T(&charStr);
  }

  b_obj = obj->ReferencePathObject;
  FrenetReferencePath_getClosestP(b_obj, &cartesianStates[0], pathPoint);
  refTheta = pathPoint[2];
  Planner_wrapToPi(&refTheta);
  dx = cartesianStates[0] - pathPoint[0];
  dy = cartesianStates[1] - pathPoint[1];
  scale = 3.3121686421112381E-170;
  absxk = fabs(dx);
  if (absxk > 3.3121686421112381E-170) {
    deltaTheta = 1.0;
    scale = absxk;
  } else {
    t = absxk / 3.3121686421112381E-170;
    deltaTheta = t * t;
  }

  absxk = fabs(dy);
  if (absxk > scale) {
    t = scale / absxk;
    deltaTheta = deltaTheta * t * t + 1.0;
    scale = absxk;
  } else {
    t = absxk / scale;
    deltaTheta += t * t;
  }

  deltaTheta = scale * sqrt(deltaTheta);
  dx = cos(refTheta) * dy - sin(refTheta) * dx;
  if (dx < 0.0) {
    dx = -1.0;
  } else if (dx > 0.0) {
    dx = 1.0;
  } else if (dx == 0.0) {
    dx = 0.0;
  } else {
    dx = (rtNaN);
  }

  deltaTheta *= dx;
  dx = cartesianStates[2];
  Planner_wrapToPi(&dx);
  dx -= refTheta;
  Planner_wrapToPi(&dx);
  refTheta = tan(dx);
  dx = cos(dx);
  dy = 1.0 - pathPoint[3] * deltaTheta;
  scale = dy * refTheta;
  absxk = pathPoint[4] * deltaTheta + pathPoint[3] * scale;
  t = cartesianStates[4] * dx / dy;
  frenetStates[0] = pathPoint[5] * 1.0E+8;
  frenetStates[1] = t * 1.0E+8;
  frenetStates_tmp = dy / dx;
  frenetStates[2] = (0.0 * dx - ((frenetStates_tmp * cartesianStates[3] -
    pathPoint[3]) * scale - absxk) * (t * t)) / dy * 1.0E+8;
  frenetStates[3] = deltaTheta * 1.0E+8;
  frenetStates[4] = scale * 1.0E+8;
  frenetStates[5] = ((cartesianStates[3] * dy / dx - pathPoint[3]) *
                     (frenetStates_tmp / dx) + -absxk * refTheta) * 1.0E+8;
  for (nbytes = 0; nbytes < 6; nbytes++) {
    frenetStates[nbytes] = rt_roundd_snf(frenetStates[nbytes]) / 1.0E+8;
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_abs_l(const real_T x_data[], const int32_T
  x_size[2], real_T y_data[], int32_T y_size[2])
{
  int32_T k;
  y_size[0] = 1;
  y_size[1] = static_cast<int16_T>(x_size[1]);
  for (k = 0; k < x_size[1]; k++) {
    y_data[k] = fabs(x_data[k]);
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::trajectoryOptimalFrenet_set_Ter
  (trajectoryOptimalFrenet_Plann_T *obj, const s_5o3TTXhvGmcFoCqAuLVwJE_Plan_T
   TerminalStates)
{
  emxCopyStruct_s_5o3TTXhvGmcFoCq(&obj->InternalTerminalStates, &TerminalStates);
  FrenetSampler_set_TerminalState(obj->SamplerObject,
    TerminalStates.Longitudinal, TerminalStates.Lateral, TerminalStates.Time,
    TerminalStates.Speed, TerminalStates.Acceleration);
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_mod_ks(const emxArray_real_T_Planner_T *x,
  real_T y, emxArray_real_T_Planner_T *r)
{
  emxArray_real_T_Planner_T *z1;
  int32_T k;
  int32_T loop_ub;
  Planner_emxInit_real_T(&z1, 1);
  k = r->size[0];
  r->size[0] = x->size[0];
  Planne_emxEnsureCapacity_real_T(r, k);
  k = z1->size[0];
  z1->size[0] = r->size[0];
  Planne_emxEnsureCapacity_real_T(z1, k);
  loop_ub = r->size[0];
  for (k = 0; k < loop_ub; k++) {
    z1->data[k] = r->data[k];
  }

  for (k = 0; k < r->size[0]; k++) {
    z1->data[k] = Planner_mod(x->data[k], y);
  }

  k = r->size[0];
  r->size[0] = z1->size[0];
  Planne_emxEnsureCapacity_real_T(r, k);
  loop_ub = z1->size[0];
  for (k = 0; k < loop_ub; k++) {
    r->data[k] = z1->data[k];
  }

  Planner_emxFree_real_T(&z1);
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::CircularBuffer_getValueAtIndice
  (d_matlabshared_autonomous_int_T *obj, const emxArray_real_T_Planner_T
   *indices, emxArray_boolean_T_Planner_T *values)
{
  c_matlabshared_autonomous_int_T *b_obj;
  emxArray_real_T_Planner_T *mapStart;
  emxArray_real_T_Planner_T *varargin_1;
  emxArray_real_T_Planner_T *varargin_2;
  real_T b_obj_0;
  emxArray_real_T_Planner_T *mapStart_0;
  emxArray_real_T_Planner_T *mapStart_1;
  int32_T loop_ub;
  int32_T i;
  Planner_emxInit_real_T(&varargin_1, 1);
  b_obj = obj->Index;
  b_obj_0 = b_obj->Head[0];
  loop_ub = indices->size[0];
  i = varargin_1->size[0];
  varargin_1->size[0] = loop_ub;
  Planne_emxEnsureCapacity_real_T(varargin_1, i);
  for (i = 0; i < loop_ub; i++) {
    varargin_1->data[i] = (b_obj_0 + indices->data[i]) - 1.0;
  }

  Planner_emxInit_real_T(&varargin_2, 1);
  b_obj_0 = b_obj->Head[1];
  loop_ub = indices->size[0];
  i = varargin_2->size[0];
  varargin_2->size[0] = loop_ub;
  Planne_emxEnsureCapacity_real_T(varargin_2, i);
  for (i = 0; i < loop_ub; i++) {
    varargin_2->data[i] = (indices->data[i + indices->size[0]] + b_obj_0) - 1.0;
  }

  Planner_emxInit_real_T(&mapStart, 2);
  i = mapStart->size[0] * mapStart->size[1];
  mapStart->size[0] = varargin_1->size[0];
  mapStart->size[1] = 2;
  Planne_emxEnsureCapacity_real_T(mapStart, i);
  loop_ub = varargin_1->size[0];
  for (i = 0; i < loop_ub; i++) {
    mapStart->data[i] = varargin_1->data[i];
  }

  loop_ub = varargin_2->size[0];
  for (i = 0; i < loop_ub; i++) {
    mapStart->data[i + varargin_1->size[0]] = varargin_2->data[i];
  }

  Planner_emxInit_real_T(&mapStart_0, 1);
  loop_ub = mapStart->size[0];
  i = mapStart_0->size[0];
  mapStart_0->size[0] = loop_ub;
  Planne_emxEnsureCapacity_real_T(mapStart_0, i);
  for (i = 0; i < loop_ub; i++) {
    mapStart_0->data[i] = mapStart->data[i] - 1.0;
  }

  Planner_mod_ks(mapStart_0, b_obj->Size[0], varargin_1);
  i = varargin_1->size[0];
  Planne_emxEnsureCapacity_real_T(varargin_1, i);
  loop_ub = varargin_1->size[0];
  Planner_emxFree_real_T(&mapStart_0);
  for (i = 0; i < loop_ub; i++) {
    varargin_1->data[i]++;
  }

  Planner_emxInit_real_T(&mapStart_1, 1);
  loop_ub = mapStart->size[0];
  i = mapStart_1->size[0];
  mapStart_1->size[0] = loop_ub;
  Planne_emxEnsureCapacity_real_T(mapStart_1, i);
  for (i = 0; i < loop_ub; i++) {
    mapStart_1->data[i] = mapStart->data[i + mapStart->size[0]] - 1.0;
  }

  Planner_mod_ks(mapStart_1, b_obj->Size[1], varargin_2);
  i = varargin_2->size[0];
  Planne_emxEnsureCapacity_real_T(varargin_2, i);
  loop_ub = varargin_2->size[0];
  Planner_emxFree_real_T(&mapStart_1);
  for (i = 0; i < loop_ub; i++) {
    varargin_2->data[i]++;
  }

  i = mapStart->size[0] * mapStart->size[1];
  mapStart->size[0] = varargin_1->size[0];
  mapStart->size[1] = 2;
  Planne_emxEnsureCapacity_real_T(mapStart, i);
  loop_ub = varargin_1->size[0];
  for (i = 0; i < loop_ub; i++) {
    mapStart->data[i] = varargin_1->data[i];
  }

  loop_ub = varargin_2->size[0];
  for (i = 0; i < loop_ub; i++) {
    mapStart->data[i + varargin_1->size[0]] = varargin_2->data[i];
  }

  Planner_emxFree_real_T(&varargin_2);
  Planner_emxFree_real_T(&varargin_1);
  b_obj_0 = obj->Index->Size[0];
  loop_ub = mapStart->size[0];
  i = values->size[0];
  values->size[0] = loop_ub;
  Pla_emxEnsureCapacity_boolean_T(values, i);
  for (i = 0; i < loop_ub; i++) {
    values->data[i] = obj->Buffer->data[static_cast<int32_T>((mapStart->data[i +
      mapStart->size[0]] - 1.0) * b_obj_0 + mapStart->data[i]) - 1];
  }

  Planner_emxFree_real_T(&mapStart);
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
boolean_T PlannerModelClass::validatorOccupancyMap_isStateVa
  (validatorOccupancyMap_Planner_T *obj, const real_T state[3])
{
  boolean_T isValid;
  binaryOccupancyMap_Planner_T *b_obj;
  boolean_T b;
  boolean_T c;
  real_T localGridInd[2];
  boolean_T j;
  boolean_T originIdx[2];
  real_T c_b;
  boolean_T b_y;
  int32_T g_k;
  emxArray_boolean_T_Planner_T *q;
  real_T b_obj_0;
  real_T b_obj_1;
  real_T localGridInd_data[2];
  int32_T localGridInd_size[2];
  emxArray_real_T_Planner_T localGridInd_data_0;
  int8_T g_idx_0;
  real_T xlims_idx_1;
  real_T ylims_idx_1;
  real_T xyInd_idx_0;
  real_T xyInd_idx_1;
  real_T xlimit_idx_0;
  real_T ylimit_idx_0;
  int32_T localXY_idx_0_tmp;
  int32_T localXY_idx_1_tmp;
  boolean_T exitg1;
  xyInd_idx_0 = obj->XYIndices[0];
  xyInd_idx_1 = obj->XYIndices[1];
  if (obj->SkipStateValidation) {
    g_k = static_cast<int32_T>(xyInd_idx_0) - 1;
    b_y = (state[g_k] >= obj->MapBounds[0]);
    j = (state[g_k] <= obj->MapBounds[2]);
    localXY_idx_0_tmp = static_cast<int32_T>(xyInd_idx_1) - 1;
    c = (state[localXY_idx_0_tmp] >= obj->MapBounds[1]);
    b = (state[localXY_idx_0_tmp] <= obj->MapBounds[3]);
    isValid = (b_y && j && c && b);
    xyInd_idx_0 = state[localXY_idx_0_tmp] + -obj->MapBounds[1];
    xyInd_idx_1 = state[g_k] + -obj->MapBounds[0];
    b_obj_0 = obj->Map->Resolution;
    xlims_idx_1 = ceil(xyInd_idx_0 * b_obj_0);
    originIdx[0] = (fabs(xlims_idx_1) < 2.2204460492503131E-16);
    xyInd_idx_0 = xlims_idx_1;
    xlims_idx_1 = ceil(xyInd_idx_1 * b_obj_0);
    originIdx[1] = (fabs(xlims_idx_1) < 2.2204460492503131E-16);
    xyInd_idx_1 = xlims_idx_1;
    b_y = false;
    g_k = 0;
    exitg1 = false;
    while ((!exitg1) && (g_k < 2)) {
      if (!originIdx[g_k]) {
        g_k++;
      } else {
        b_y = true;
        exitg1 = true;
      }
    }

    if (b_y) {
      if (originIdx[0]) {
        xyInd_idx_0 = 1.0;
      }

      if (originIdx[1]) {
        xyInd_idx_1 = 1.0;
      }
    }

    xyInd_idx_0 = (obj->Map->GridSize[0] + 1.0) - xyInd_idx_0;
    xyInd_idx_0 += (xyInd_idx_1 - 1.0) * obj->Map->Buffer.Index->Size[0];
    if (isValid) {
      isValid = !obj->ValidMatrix->data[static_cast<int32_T>(xyInd_idx_0) - 1];
    }
  } else {
    b_obj = obj->Map;
    b_obj_0 = b_obj->LocalOriginInWorld[0] + b_obj->GridOriginInLocal[0];
    xlims_idx_1 = b_obj->GridSize[1] / b_obj->Resolution + b_obj_0;
    b_obj_1 = b_obj->LocalOriginInWorld[1] + b_obj->GridOriginInLocal[1];
    ylims_idx_1 = b_obj->GridSize[0] / b_obj->Resolution + b_obj_1;
    localXY_idx_0_tmp = static_cast<int32_T>(xyInd_idx_0) - 1;
    xyInd_idx_0 = state[localXY_idx_0_tmp] - b_obj->LocalOriginInWorld[0];
    localXY_idx_1_tmp = static_cast<int32_T>(xyInd_idx_1) - 1;
    xyInd_idx_1 = state[localXY_idx_1_tmp] - b_obj->LocalOriginInWorld[1];
    xlimit_idx_0 = b_obj->GridOriginInLocal[0];
    ylimit_idx_0 = b_obj->GridOriginInLocal[1];
    c_b = b_obj->Resolution;
    xyInd_idx_1 = ceil((-ylimit_idx_0 + xyInd_idx_1) * c_b);
    originIdx[0] = (fabs(xyInd_idx_1) < 2.2204460492503131E-16);
    localGridInd[0] = xyInd_idx_1;
    xyInd_idx_1 = ceil((-xlimit_idx_0 + xyInd_idx_0) * c_b);
    originIdx[1] = (fabs(xyInd_idx_1) < 2.2204460492503131E-16);
    localGridInd[1] = xyInd_idx_1;
    b_y = false;
    g_k = 0;
    exitg1 = false;
    while ((!exitg1) && (g_k < 2)) {
      if (!originIdx[g_k]) {
        g_k++;
      } else {
        b_y = true;
        exitg1 = true;
      }
    }

    if (b_y) {
      if (originIdx[0]) {
        localGridInd[0] = 1.0;
      }

      if (originIdx[1]) {
        localGridInd[1] = 1.0;
      }
    }

    localGridInd[0] = (b_obj->GridSize[0] + 1.0) - localGridInd[0];
    b_y = (localGridInd[0] < b_obj->GridSize[0] + 1.0);
    j = (localGridInd[1] < b_obj->GridSize[1] + 1.0);
    g_k = -1;
    if ((localGridInd[0] > 0.0) && b_y && (localGridInd[1] > 0.0) && j) {
      localGridInd_size[0] = 1;
      localGridInd_size[1] = 2;
      for (g_k = 0; g_k < 1; g_k++) {
        localGridInd_data[0] = localGridInd[0];
      }

      for (g_k = 0; g_k < 1; g_k++) {
        localGridInd_data[localGridInd_size[0]] = localGridInd[1];
      }

      Planner_emxInit_boolean_T(&q, 1);
      localGridInd_data_0.data = &localGridInd_data[0];
      localGridInd_data_0.size = &localGridInd_size[0];
      localGridInd_data_0.allocatedSize = 2;
      localGridInd_data_0.numDimensions = 2;
      localGridInd_data_0.canFreeData = false;
      CircularBuffer_getValueAtIndice(&b_obj->Buffer, &localGridInd_data_0, q);
      g_idx_0 = static_cast<int8_T>(q->data[0]);
      Planner_emxFree_boolean_T(&q);
      g_k = g_idx_0;
    }

    isValid = ((state[localXY_idx_0_tmp] >= b_obj_0) && (state[localXY_idx_0_tmp]
                <= xlims_idx_1) && (state[localXY_idx_1_tmp] >= b_obj_1) &&
               (state[localXY_idx_1_tmp] <= ylims_idx_1) && (g_k == 0));
  }

  return isValid;
}

void PlannerModelClass::emxInit_c_nav_algs_internal_Qui
  (emxArray_c_nav_algs_internal__T **pEmxArray, int32_T numDimensions)
{
  emxArray_c_nav_algs_internal__T *emxArray;
  int32_T i;
  *pEmxArray = (emxArray_c_nav_algs_internal__T *)malloc(sizeof
    (emxArray_c_nav_algs_internal__T));
  emxArray = *pEmxArray;
  emxArray->data = (c_nav_algs_internal_QuinticQu_T *)NULL;
  emxArray->numDimensions = numDimensions;
  emxArray->size = (int32_T *)malloc(sizeof(int32_T) * numDimensions);
  emxArray->allocatedSize = 0;
  emxArray->canFreeData = true;
  for (i = 0; i < numDimensions; i++) {
    emxArray->size[i] = 0;
  }
}

void PlannerModelClass::emxEnsureCapacity_c_nav_algs_in
  (emxArray_c_nav_algs_internal__T *emxArray, int32_T oldNumel)
{
  int32_T newNumel;
  int32_T i;
  void *newData;
  if (oldNumel < 0) {
    oldNumel = 0;
  }

  newNumel = 1;
  for (i = 0; i < emxArray->numDimensions; i++) {
    newNumel *= emxArray->size[i];
  }

  if (newNumel > emxArray->allocatedSize) {
    i = emxArray->allocatedSize;
    if (i < 16) {
      i = 16;
    }

    while (i < newNumel) {
      if (i > 1073741823) {
        i = MAX_int32_T;
      } else {
        i <<= 1;
      }
    }

    newData = calloc(static_cast<uint32_T>(i), sizeof
                     (c_nav_algs_internal_QuinticQu_T));
    if (emxArray->data != NULL) {
      memcpy(newData, emxArray->data, sizeof(c_nav_algs_internal_QuinticQu_T)
             * oldNumel);
      if (emxArray->canFreeData) {
        free(emxArray->data);
      }
    }

    emxArray->data = (c_nav_algs_internal_QuinticQu_T *)newData;
    emxArray->allocatedSize = i;
    emxArray->canFreeData = true;
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_repmat_jlc(real_T varargin_1,
  emxArray_c_nav_algs_internal__T *b)
{
  int32_T itilerow;
  int32_T i;
  int32_T tmp;
  static const real_T d[6] = { 0.0, 0.0, 0.0, 6.5, -9.0, 3.5 };

  i = b->size[0];
  tmp = static_cast<int32_T>(varargin_1);
  b->size[0] = tmp;
  emxEnsureCapacity_c_nav_algs_in(b, i);
  if (tmp != 0) {
    for (itilerow = 0; itilerow < tmp; itilerow++) {
      for (i = 0; i < 6; i++) {
        b->data[itilerow].Coefficients[i] = d[i];
      }

      b->data[itilerow].StartCondition[0] = 0.0;
      b->data[itilerow].EndCondition[0] = 1.0;
      b->data[itilerow].StartCondition[1] = 0.0;
      b->data[itilerow].EndCondition[1] = 1.0;
      b->data[itilerow].StartCondition[2] = 0.0;
      b->data[itilerow].EndCondition[2] = 1.0;
      b->data[itilerow].Variable = 1.0;
    }
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_repmat_jlcn(const emxArray_real_T_Planner_T *a,
  real_T varargin_1, emxArray_real_T_Planner_T *b)
{
  int32_T ibmat;
  int32_T itilerow;
  int32_T outsize_idx_1;
  int32_T tmp;
  outsize_idx_1 = a->size[1];
  ibmat = b->size[0] * b->size[1];
  tmp = static_cast<int32_T>(varargin_1);
  b->size[0] = tmp;
  b->size[1] = outsize_idx_1;
  Planne_emxEnsureCapacity_real_T(b, ibmat);
  for (outsize_idx_1 = 0; outsize_idx_1 < a->size[1]; outsize_idx_1++) {
    ibmat = outsize_idx_1 * tmp;
    for (itilerow = 0; itilerow < tmp; itilerow++) {
      b->data[ibmat + itilerow] = a->data[outsize_idx_1];
    }
  }
}

void PlannerModelClass::emxInit_szqnTJIHd2dpptWN9NLoEHF
  (emxArray_szqnTJIHd2dpptWN9NLo_T **pEmxArray, int32_T numDimensions)
{
  emxArray_szqnTJIHd2dpptWN9NLo_T *emxArray;
  int32_T i;
  *pEmxArray = (emxArray_szqnTJIHd2dpptWN9NLo_T *)malloc(sizeof
    (emxArray_szqnTJIHd2dpptWN9NLo_T));
  emxArray = *pEmxArray;
  emxArray->data = (szqnTJIHd2dpptWN9NLoEHF_Plann_T *)NULL;
  emxArray->numDimensions = numDimensions;
  emxArray->size = (int32_T *)malloc(sizeof(int32_T) * numDimensions);
  emxArray->allocatedSize = 0;
  emxArray->canFreeData = true;
  for (i = 0; i < numDimensions; i++) {
    emxArray->size[i] = 0;
  }
}

void PlannerModelClass::emxEnsureCapacity_szqnTJIHd2dpp
  (emxArray_szqnTJIHd2dpptWN9NLo_T *emxArray, int32_T oldNumel)
{
  int32_T newNumel;
  int32_T i;
  void *newData;
  if (oldNumel < 0) {
    oldNumel = 0;
  }

  newNumel = 1;
  for (i = 0; i < emxArray->numDimensions; i++) {
    newNumel *= emxArray->size[i];
  }

  if (newNumel > emxArray->allocatedSize) {
    i = emxArray->allocatedSize;
    if (i < 16) {
      i = 16;
    }

    while (i < newNumel) {
      if (i > 1073741823) {
        i = MAX_int32_T;
      } else {
        i <<= 1;
      }
    }

    newData = calloc(static_cast<uint32_T>(i), sizeof
                     (szqnTJIHd2dpptWN9NLoEHF_Plann_T));
    if (emxArray->data != NULL) {
      memcpy(newData, emxArray->data, sizeof(szqnTJIHd2dpptWN9NLoEHF_Plann_T)
             * oldNumel);
      if (emxArray->canFreeData) {
        free(emxArray->data);
      }
    }

    emxArray->data = (szqnTJIHd2dpptWN9NLoEHF_Plann_T *)newData;
    emxArray->allocatedSize = i;
    emxArray->canFreeData = true;
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_repmat_jlcnh(real_T varargin_1,
  emxArray_szqnTJIHd2dpptWN9NLo_T *b)
{
  int32_T i;
  int32_T outsize_idx_0;
  static szqnTJIHd2dpptWN9NLoEHF_Plann_T tmp = { 0.0,// Cost
    0.0,                               // MaxAcceleration
    0.0,                               // MaxCurvature
    { -1.0, -1.0, -1.0, -1.0 }         // Feasible
  };

  tmp.MaxCurvature = (rtInf);
  tmp.MaxAcceleration = (rtInf);
  tmp.Cost = (rtNaN);
  outsize_idx_0 = static_cast<int32_T>(varargin_1);
  i = b->size[0];
  b->size[0] = outsize_idx_0;
  emxEnsureCapacity_szqnTJIHd2dpp(b, i);
  for (i = 0; i < outsize_idx_0; i++) {
    b->data[i] = tmp;
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_cast(const emxArray_szqnTJIHd2dpptWN9NLo_T *x,
  emxArray_s_fhzYLGPfn7BCotWpMI_T *y)
{
  int32_T j;
  j = y->size[0];
  y->size[0] = x->size[0];
  emxEnsureCapacity_s_fhzYLGPfn7B(y, j);
  for (j = 0; j < x->size[0]; j++) {
    y->data[j].Trajectory->size[0] = 0;
    y->data[j].Trajectory->size[1] = 0;
    y->data[j].Cost = x->data[j].Cost;
    y->data[j].MaxAcceleration = x->data[j].MaxAcceleration;
    y->data[j].MaxCurvature = x->data[j].MaxCurvature;
    y->data[j].Feasible[0] = x->data[j].Feasible[0];
    y->data[j].Feasible[1] = x->data[j].Feasible[1];
    y->data[j].Feasible[2] = x->data[j].Feasible[2];
    y->data[j].Feasible[3] = x->data[j].Feasible[3];
  }
}

void PlannerModelClass::emxFree_szqnTJIHd2dpptWN9NLoEHF
  (emxArray_szqnTJIHd2dpptWN9NLo_T **pEmxArray)
{
  if (*pEmxArray != (emxArray_szqnTJIHd2dpptWN9NLo_T *)NULL) {
    if (((*pEmxArray)->data != (szqnTJIHd2dpptWN9NLoEHF_Plann_T *)NULL) &&
        (*pEmxArray)->canFreeData) {
      free((*pEmxArray)->data);
    }

    free((*pEmxArray)->size);
    free(*pEmxArray);
    *pEmxArray = (emxArray_szqnTJIHd2dpptWN9NLo_T *)NULL;
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_linspace(real_T d2, real_T n1,
  emxArray_real_T_Planner_T *y)
{
  int32_T n;
  real_T delta1;
  int32_T c_k;
  if (n1 < 0.0) {
    n1 = 0.0;
  }

  n = y->size[0] * y->size[1];
  y->size[0] = 1;
  y->size[1] = static_cast<int32_T>(floor(n1));
  Planne_emxEnsureCapacity_real_T(y, n);
  n = y->size[1];
  if (y->size[1] >= 1) {
    y->data[y->size[1] - 1] = d2;
    if (y->size[1] >= 2) {
      y->data[0] = 0.0;
      if (y->size[1] >= 3) {
        if ((0.0 == -d2) && (n > 2)) {
          for (c_k = 2; c_k < n; c_k++) {
            y->data[c_k - 1] = static_cast<real_T>(((c_k << 1) - n) - 1) / (
              static_cast<real_T>(n) - 1.0) * d2;
          }

          if ((n & 1) == 1) {
            y->data[n >> 1] = 0.0;
          }
        } else if ((d2 < 0.0) && (fabs(d2) > 8.9884656743115785E+307)) {
          delta1 = d2 / (static_cast<real_T>(y->size[1]) - 1.0);
          n = y->size[1];
          for (c_k = 0; c_k <= n - 3; c_k++) {
            y->data[c_k + 1] = (static_cast<real_T>(c_k) + 1.0) * delta1;
          }
        } else {
          delta1 = d2 / (static_cast<real_T>(y->size[1]) - 1.0);
          n = y->size[1];
          for (c_k = 0; c_k <= n - 3; c_k++) {
            y->data[c_k + 1] = (static_cast<real_T>(c_k) + 1.0) * delta1;
          }
        }
      }
    }
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::QuinticQuarticTrajectory_evalua(const real_T
  obj_Coefficients[6], const emxArray_real_T_Planner_T *variable,
  emxArray_real_T_Planner_T *result)
{
  int32_T i;
  int32_T loop_ub;
  real_T tmp;
  real_T tmp_0;
  real_T tmp_1;
  real_T tmp_2;
  int32_T i_0;
  i_0 = result->size[0] * result->size[1];
  result->size[0] = 3;
  result->size[1] = variable->size[1];
  Planne_emxEnsureCapacity_real_T(result, i_0);
  loop_ub = 3 * variable->size[1] - 1;
  for (i_0 = 0; i_0 <= loop_ub; i_0++) {
    result->data[i_0] = 0.0;
  }

  for (i = 0; i < 3; i++) {
    switch (i) {
     case 0:
      loop_ub = variable->size[1];
      for (i_0 = 0; i_0 < loop_ub; i_0++) {
        result->data[i + 3 * i_0] = ((((obj_Coefficients[5] * variable->data[i_0]
          + obj_Coefficients[4]) * variable->data[i_0] + obj_Coefficients[3]) *
          variable->data[i_0] + obj_Coefficients[2]) * variable->data[i_0] +
          obj_Coefficients[1]) * variable->data[i_0] + obj_Coefficients[0];
      }
      break;

     case 1:
      tmp = 5.0 * obj_Coefficients[5];
      tmp_0 = 4.0 * obj_Coefficients[4];
      tmp_1 = 3.0 * obj_Coefficients[3];
      tmp_2 = 2.0 * obj_Coefficients[2];
      loop_ub = variable->size[1];
      for (i_0 = 0; i_0 < loop_ub; i_0++) {
        result->data[i + 3 * i_0] = (((tmp * variable->data[i_0] + tmp_0) *
          variable->data[i_0] + tmp_1) * variable->data[i_0] + tmp_2) *
          variable->data[i_0] + obj_Coefficients[1];
      }
      break;

     default:
      tmp = 20.0 * obj_Coefficients[5];
      tmp_0 = 12.0 * obj_Coefficients[4];
      tmp_1 = 6.0 * obj_Coefficients[3];
      tmp_2 = 2.0 * obj_Coefficients[2];
      loop_ub = variable->size[1];
      for (i_0 = 0; i_0 < loop_ub; i_0++) {
        result->data[i + 3 * i_0] = ((tmp * variable->data[i_0] + tmp_0) *
          variable->data[i_0] + tmp_1) * variable->data[i_0] + tmp_2;
      }
      break;
    }
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_ceil(emxArray_real_T_Planner_T *x)
{
  int32_T nx;
  int32_T b_k;
  nx = x->size[0];
  for (b_k = 0; b_k < nx; b_k++) {
    x->data[b_k] = ceil(x->data[b_k]);
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_sort_h(emxArray_real_T_Planner_T *x,
  emxArray_int32_T_Planner_T *idx)
{
  emxArray_real_T_Planner_T *vwork;
  emxArray_int32_T_Planner_T *iidx;
  Planner_B.dim = 2;
  if (x->size[0] != 1) {
    Planner_B.dim = 1;
  }

  Planner_emxInit_real_T(&vwork, 1);
  if (Planner_B.dim <= 1) {
    Planner_B.b_h = x->size[0] - 1;
  } else {
    Planner_B.b_h = 0;
  }

  Planner_B.d_k = vwork->size[0];
  vwork->size[0] = Planner_B.b_h + 1;
  Planne_emxEnsureCapacity_real_T(vwork, Planner_B.d_k);
  Planner_B.d_k = idx->size[0];
  idx->size[0] = x->size[0];
  Plann_emxEnsureCapacity_int32_T(idx, Planner_B.d_k);
  Planner_B.vstride = 1;
  Planner_B.d_k = 0;
  while (Planner_B.d_k <= Planner_B.dim - 2) {
    Planner_B.vstride *= x->size[0];
    Planner_B.d_k = 1;
  }

  Planner_B.dim = 0;
  Planner_emxInit_int32_T(&iidx, 1);
  while (Planner_B.dim <= Planner_B.vstride - 1) {
    Planner_B.d_k = 0;
    while (Planner_B.d_k <= Planner_B.b_h) {
      vwork->data[Planner_B.d_k] = x->data[Planner_B.d_k * Planner_B.vstride +
        Planner_B.dim];
      Planner_B.d_k++;
    }

    Planner_sortIdx_n(vwork, iidx);
    Planner_B.c_k_m = 0;
    while (Planner_B.c_k_m <= Planner_B.b_h) {
      Planner_B.d_k = Planner_B.dim + Planner_B.c_k_m * Planner_B.vstride;
      x->data[Planner_B.d_k] = vwork->data[Planner_B.c_k_m];
      idx->data[Planner_B.d_k] = iidx->data[Planner_B.c_k_m];
      Planner_B.c_k_m++;
    }

    Planner_B.dim++;
  }

  Planner_emxFree_int32_T(&iidx);
  Planner_emxFree_real_T(&vwork);
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::FrenetReferencePath_getClose_lb(const
  c_nav_algs_internal_FrenetRef_T *obj, const emxArray_real_T_Planner_T
  *arcLength, emxArray_real_T_Planner_T *pathPoint)
{
  emxArray_real_T_Planner_T *pathPointBoundary;
  emxArray_real_T_Planner_T *pathPointIntermediate;
  emxArray_real_T_Planner_T *b_index;
  emxArray_boolean_T_Planner_T *c;
  emxArray_int32_T_Planner_T *d;
  emxArray_boolean_T_Planner_T *x;
  emxArray_int32_T_Planner_T *ii;
  emxArray_boolean_T_Planner_T *b_x;
  emxArray_int32_T_Planner_T *b_ii;
  emxArray_real_T_Planner_T *s;
  emxArray_real_T_Planner_T *startPoint;
  emxArray_real_T_Planner_T *endPoint;
  emxArray_real_T_Planner_T *weight;
  emxArray_real_T_Planner_T *a0n;
  emxArray_real_T_Planner_T *a1n;
  emxArray_real_T_Planner_T *b_d;
  emxArray_int32_T_Planner_T *x_tmp;
  emxArray_boolean_T_Planner_T *x_tmp_tmp;
  emxArray_real_T_Planner_T *startIdx_tmp;
  emxArray_real_T_Planner_T *pathPointBoundary_0;
  boolean_T exitg1;
  Planner_emxInit_real_T(&b_index, 1);
  Planner_B.end = b_index->size[0];
  b_index->size[0] = arcLength->size[0];
  Planne_emxEnsureCapacity_real_T(b_index, Planner_B.end);
  Planner_B.idx_l = arcLength->size[0];
  for (Planner_B.end = 0; Planner_B.end < Planner_B.idx_l; Planner_B.end++) {
    b_index->data[Planner_B.end] = arcLength->data[Planner_B.end] / 0.005;
  }

  Planner_ceil(b_index);
  Planner_B.end = b_index->size[0];
  Planner_B.k_h = 0;
  while (Planner_B.k_h <= Planner_B.end - 1) {
    if (b_index->data[Planner_B.k_h] <= 0.0) {
      b_index->data[Planner_B.k_h] = 1.0;
    }

    Planner_B.k_h++;
  }

  Planner_emxInit_boolean_T(&c, 1);
  Planner_B.k_h = obj->ReferencePathPoints->size[0];
  Planner_B.end = c->size[0];
  c->size[0] = b_index->size[0];
  Pla_emxEnsureCapacity_boolean_T(c, Planner_B.end);
  Planner_B.idx_l = b_index->size[0];
  for (Planner_B.end = 0; Planner_B.end < Planner_B.idx_l; Planner_B.end++) {
    c->data[Planner_B.end] = (b_index->data[Planner_B.end] > Planner_B.k_h);
  }

  Planner_B.k_h = c->size[0] - 1;
  Planner_B.idx_l = 0;
  Planner_B.end = 0;
  while (Planner_B.end <= Planner_B.k_h) {
    if (c->data[Planner_B.end]) {
      Planner_B.idx_l++;
    }

    Planner_B.end++;
  }

  Planner_emxInit_int32_T(&ii, 1);
  Planner_B.end = ii->size[0];
  ii->size[0] = Planner_B.idx_l;
  Plann_emxEnsureCapacity_int32_T(ii, Planner_B.end);
  Planner_B.end = 0;
  Planner_B.idx_l = 0;
  while (Planner_B.idx_l <= Planner_B.k_h) {
    if (c->data[Planner_B.idx_l]) {
      ii->data[Planner_B.end] = Planner_B.idx_l + 1;
      Planner_B.end++;
    }

    Planner_B.idx_l++;
  }

  Planner_B.idx_l = ii->size[0];
  for (Planner_B.end = 0; Planner_B.end < Planner_B.idx_l; Planner_B.end++) {
    b_index->data[ii->data[Planner_B.end] - 1] = obj->ReferencePathPoints->size
      [0];
  }

  Planner_emxInit_boolean_T(&b_x, 1);
  Planner_B.end = b_x->size[0];
  b_x->size[0] = b_index->size[0];
  Pla_emxEnsureCapacity_boolean_T(b_x, Planner_B.end);
  Planner_B.idx_l = b_index->size[0];
  for (Planner_B.end = 0; Planner_B.end < Planner_B.idx_l; Planner_B.end++) {
    b_x->data[Planner_B.end] = (b_index->data[Planner_B.end] == 1.0);
  }

  Planner_B.k_h = obj->ReferencePathPoints->size[0];
  Planner_B.end = c->size[0];
  c->size[0] = b_index->size[0];
  Pla_emxEnsureCapacity_boolean_T(c, Planner_B.end);
  Planner_B.idx_l = b_index->size[0];
  for (Planner_B.end = 0; Planner_B.end < Planner_B.idx_l; Planner_B.end++) {
    c->data[Planner_B.end] = (b_index->data[Planner_B.end] == Planner_B.k_h);
  }

  Planner_emxInit_real_T(&pathPointBoundary, 2);
  pathPointBoundary->size[0] = 0;
  pathPointBoundary->size[1] = 6;
  Planner_emxInit_real_T(&pathPointIntermediate, 2);
  pathPointIntermediate->size[0] = 0;
  pathPointIntermediate->size[1] = 6;
  Planner_emxInit_boolean_T(&x_tmp_tmp, 1);
  Planner_B.end = x_tmp_tmp->size[0];
  x_tmp_tmp->size[0] = b_x->size[0];
  Pla_emxEnsureCapacity_boolean_T(x_tmp_tmp, Planner_B.end);
  Planner_B.idx_l = b_x->size[0];
  for (Planner_B.end = 0; Planner_B.end < Planner_B.idx_l; Planner_B.end++) {
    x_tmp_tmp->data[Planner_B.end] = (b_x->data[Planner_B.end] || c->
      data[Planner_B.end]);
  }

  Planner_emxInit_int32_T(&x_tmp, 1);
  Planner_B.end = x_tmp->size[0];
  x_tmp->size[0] = x_tmp_tmp->size[0];
  Plann_emxEnsureCapacity_int32_T(x_tmp, Planner_B.end);
  Planner_B.idx_l = x_tmp_tmp->size[0];
  for (Planner_B.end = 0; Planner_B.end < Planner_B.idx_l; Planner_B.end++) {
    x_tmp->data[Planner_B.end] = x_tmp_tmp->data[Planner_B.end];
  }

  Planner_emxInit_boolean_T(&x, 1);
  Planner_B.end = x->size[0];
  x->size[0] = x_tmp->size[0];
  Pla_emxEnsureCapacity_boolean_T(x, Planner_B.end);
  Planner_B.idx_l = x_tmp->size[0];
  for (Planner_B.end = 0; Planner_B.end < Planner_B.idx_l; Planner_B.end++) {
    x->data[Planner_B.end] = (x_tmp->data[Planner_B.end] == 1);
  }

  Planner_B.k_h = (1 <= x->size[0]);
  Planner_B.idx_l = 0;
  Planner_B.end = ii->size[0];
  ii->size[0] = Planner_B.k_h;
  Plann_emxEnsureCapacity_int32_T(ii, Planner_B.end);
  Planner_B.end = 0;
  exitg1 = false;
  while ((!exitg1) && (Planner_B.end <= x->size[0] - 1)) {
    if (x->data[Planner_B.end]) {
      Planner_B.idx_l++;
      ii->data[Planner_B.idx_l - 1] = Planner_B.end + 1;
      if (Planner_B.idx_l >= Planner_B.k_h) {
        exitg1 = true;
      } else {
        Planner_B.end++;
      }
    } else {
      Planner_B.end++;
    }
  }

  if (Planner_B.k_h == 1) {
    if (Planner_B.idx_l == 0) {
      ii->size[0] = 0;
    }
  } else {
    Planner_B.end = ii->size[0];
    ii->size[0] = (1 <= Planner_B.idx_l);
    Plann_emxEnsureCapacity_int32_T(ii, Planner_B.end);
  }

  Planner_emxInit_int32_T(&b_ii, 1);
  if (ii->size[0] != 0) {
    Planner_B.k_h = b_x->size[0] - 1;
    Planner_B.idx_l = 0;
    Planner_B.end = 0;
    while (Planner_B.end <= Planner_B.k_h) {
      if (b_x->data[Planner_B.end] || c->data[Planner_B.end]) {
        Planner_B.idx_l++;
      }

      Planner_B.end++;
    }

    Planner_B.end = b_ii->size[0];
    b_ii->size[0] = Planner_B.idx_l;
    Plann_emxEnsureCapacity_int32_T(b_ii, Planner_B.end);
    Planner_B.end = 0;
    Planner_B.idx_l = 0;
    while (Planner_B.idx_l <= Planner_B.k_h) {
      if (b_x->data[Planner_B.idx_l] || c->data[Planner_B.idx_l]) {
        b_ii->data[Planner_B.end] = Planner_B.idx_l + 1;
        Planner_B.end++;
      }

      Planner_B.idx_l++;
    }

    Planner_B.end = pathPointBoundary->size[0] * pathPointBoundary->size[1];
    pathPointBoundary->size[0] = b_ii->size[0];
    pathPointBoundary->size[1] = 6;
    Planne_emxEnsureCapacity_real_T(pathPointBoundary, Planner_B.end);
    Planner_B.idx_l = b_ii->size[0];
    for (Planner_B.end = 0; Planner_B.end < 6; Planner_B.end++) {
      for (Planner_B.k_h = 0; Planner_B.k_h < Planner_B.idx_l; Planner_B.k_h++)
      {
        pathPointBoundary->data[Planner_B.k_h + pathPointBoundary->size[0] *
          Planner_B.end] = obj->ReferencePathPoints->data[(static_cast<int32_T>
          (b_index->data[b_ii->data[Planner_B.k_h] - 1]) +
          obj->ReferencePathPoints->size[0] * Planner_B.end) - 1];
      }
    }
  }

  Planner_B.end = x->size[0];
  x->size[0] = x_tmp->size[0];
  Pla_emxEnsureCapacity_boolean_T(x, Planner_B.end);
  Planner_B.idx_l = x_tmp->size[0];
  for (Planner_B.end = 0; Planner_B.end < Planner_B.idx_l; Planner_B.end++) {
    x->data[Planner_B.end] = (x_tmp->data[Planner_B.end] == 0);
  }

  Planner_emxFree_int32_T(&x_tmp);
  Planner_B.k_h = (1 <= x->size[0]);
  Planner_B.idx_l = 0;
  Planner_B.end = ii->size[0];
  ii->size[0] = Planner_B.k_h;
  Plann_emxEnsureCapacity_int32_T(ii, Planner_B.end);
  Planner_B.end = 0;
  exitg1 = false;
  while ((!exitg1) && (Planner_B.end <= x->size[0] - 1)) {
    if (x->data[Planner_B.end]) {
      Planner_B.idx_l++;
      ii->data[Planner_B.idx_l - 1] = Planner_B.end + 1;
      if (Planner_B.idx_l >= Planner_B.k_h) {
        exitg1 = true;
      } else {
        Planner_B.end++;
      }
    } else {
      Planner_B.end++;
    }
  }

  if (Planner_B.k_h == 1) {
    if (Planner_B.idx_l == 0) {
      ii->size[0] = 0;
    }
  } else {
    Planner_B.end = ii->size[0];
    ii->size[0] = (1 <= Planner_B.idx_l);
    Plann_emxEnsureCapacity_int32_T(ii, Planner_B.end);
  }

  Planner_emxInit_real_T(&a0n, 1);
  if (ii->size[0] != 0) {
    Planner_B.k_h = b_x->size[0] - 1;
    Planner_B.idx_l = 0;
    Planner_B.end = 0;
    while (Planner_B.end <= Planner_B.k_h) {
      if ((!b_x->data[Planner_B.end]) && (!c->data[Planner_B.end])) {
        Planner_B.idx_l++;
      }

      Planner_B.end++;
    }

    Planner_emxInit_int32_T(&d, 1);
    Planner_B.end = d->size[0];
    d->size[0] = Planner_B.idx_l;
    Plann_emxEnsureCapacity_int32_T(d, Planner_B.end);
    Planner_B.end = 0;
    Planner_B.idx_l = 0;
    while (Planner_B.idx_l <= Planner_B.k_h) {
      if ((!b_x->data[Planner_B.idx_l]) && (!c->data[Planner_B.idx_l])) {
        d->data[Planner_B.end] = Planner_B.idx_l + 1;
        Planner_B.end++;
      }

      Planner_B.idx_l++;
    }

    Planner_emxInit_real_T(&startIdx_tmp, 1);
    Planner_B.end = startIdx_tmp->size[0];
    startIdx_tmp->size[0] = d->size[0];
    Planne_emxEnsureCapacity_real_T(startIdx_tmp, Planner_B.end);
    Planner_B.idx_l = d->size[0];
    for (Planner_B.end = 0; Planner_B.end < Planner_B.idx_l; Planner_B.end++) {
      startIdx_tmp->data[Planner_B.end] = b_index->data[d->data[Planner_B.end] -
        1] - 1.0;
    }

    Planner_emxInit_real_T(&s, 1);
    Planner_B.end = s->size[0];
    s->size[0] = d->size[0];
    Planne_emxEnsureCapacity_real_T(s, Planner_B.end);
    Planner_B.idx_l = d->size[0];
    for (Planner_B.end = 0; Planner_B.end < Planner_B.idx_l; Planner_B.end++) {
      s->data[Planner_B.end] = arcLength->data[d->data[Planner_B.end] - 1];
    }

    Planner_emxInit_real_T(&startPoint, 2);
    Planner_B.end = startPoint->size[0] * startPoint->size[1];
    startPoint->size[0] = startIdx_tmp->size[0];
    startPoint->size[1] = 6;
    Planne_emxEnsureCapacity_real_T(startPoint, Planner_B.end);
    for (Planner_B.end = 0; Planner_B.end < 6; Planner_B.end++) {
      Planner_B.idx_l = startIdx_tmp->size[0];
      for (Planner_B.k_h = 0; Planner_B.k_h < Planner_B.idx_l; Planner_B.k_h++)
      {
        startPoint->data[Planner_B.k_h + startPoint->size[0] * Planner_B.end] =
          obj->ReferencePathPoints->data[(obj->ReferencePathPoints->size[0] *
          Planner_B.end + static_cast<int32_T>(startIdx_tmp->data[Planner_B.k_h]))
          - 1];
      }
    }

    Planner_emxInit_real_T(&endPoint, 2);
    Planner_B.end = endPoint->size[0] * endPoint->size[1];
    endPoint->size[0] = d->size[0];
    endPoint->size[1] = 6;
    Planne_emxEnsureCapacity_real_T(endPoint, Planner_B.end);
    Planner_B.idx_l = d->size[0];
    for (Planner_B.end = 0; Planner_B.end < 6; Planner_B.end++) {
      for (Planner_B.k_h = 0; Planner_B.k_h < Planner_B.idx_l; Planner_B.k_h++)
      {
        endPoint->data[Planner_B.k_h + endPoint->size[0] * Planner_B.end] =
          obj->ReferencePathPoints->data[(static_cast<int32_T>(b_index->data
          [d->data[Planner_B.k_h] - 1]) + obj->ReferencePathPoints->size[0] *
          Planner_B.end) - 1];
      }
    }

    Planner_B.end = a0n->size[0];
    a0n->size[0] = s->size[0];
    Planne_emxEnsureCapacity_real_T(a0n, Planner_B.end);
    Planner_B.idx_l = s->size[0];
    for (Planner_B.end = 0; Planner_B.end < Planner_B.idx_l; Planner_B.end++) {
      a0n->data[Planner_B.end] = s->data[Planner_B.end] - startPoint->
        data[startPoint->size[0] * 5 + Planner_B.end];
    }

    Planner_emxInit_real_T(&weight, 1);
    Planner_B.end = weight->size[0];
    weight->size[0] = a0n->size[0];
    Planne_emxEnsureCapacity_real_T(weight, Planner_B.end);
    Planner_B.end = 0;
    while (Planner_B.end <= a0n->size[0] - 1) {
      weight->data[Planner_B.end] = fabs(a0n->data[Planner_B.end]);
      Planner_B.end++;
    }

    Planner_B.end = weight->size[0];
    Planne_emxEnsureCapacity_real_T(weight, Planner_B.end);
    Planner_B.idx_l = weight->size[0];
    for (Planner_B.end = 0; Planner_B.end < Planner_B.idx_l; Planner_B.end++) {
      weight->data[Planner_B.end] /= endPoint->data[endPoint->size[0] * 5 +
        Planner_B.end] - startPoint->data[startPoint->size[0] * 5 +
        Planner_B.end];
    }

    Planner_B.idx_l = d->size[0];
    Planner_B.end = a0n->size[0];
    a0n->size[0] = Planner_B.idx_l;
    Planne_emxEnsureCapacity_real_T(a0n, Planner_B.end);
    for (Planner_B.end = 0; Planner_B.end < Planner_B.idx_l; Planner_B.end++) {
      a0n->data[Planner_B.end] = endPoint->data[endPoint->size[0] * 5 +
        Planner_B.end] - startPoint->data[startPoint->size[0] * 5 +
        Planner_B.end];
    }

    Planner_emxInit_real_T(&a1n, 1);
    Planner_B.end = a1n->size[0];
    a1n->size[0] = a0n->size[0];
    Planne_emxEnsureCapacity_real_T(a1n, Planner_B.end);
    Planner_B.end = 0;
    while (Planner_B.end <= a0n->size[0] - 1) {
      a1n->data[Planner_B.end] = fabs(a0n->data[Planner_B.end]);
      Planner_B.end++;
    }

    Planner_B.end = x->size[0];
    x->size[0] = a1n->size[0];
    Pla_emxEnsureCapacity_boolean_T(x, Planner_B.end);
    Planner_B.idx_l = a1n->size[0];
    for (Planner_B.end = 0; Planner_B.end < Planner_B.idx_l; Planner_B.end++) {
      x->data[Planner_B.end] = (a1n->data[Planner_B.end] <=
        2.2204460492503131E-16);
    }

    Planner_B.y_m = (x->size[0] != 0);
    if (Planner_B.y_m) {
      Planner_B.end = 0;
      exitg1 = false;
      while ((!exitg1) && (Planner_B.end <= x->size[0] - 1)) {
        if (!x->data[Planner_B.end]) {
          Planner_B.y_m = false;
          exitg1 = true;
        } else {
          Planner_B.end++;
        }
      }
    }

    if (Planner_B.y_m) {
      Planner_B.idx_l = d->size[0];
      Planner_B.end = a0n->size[0];
      a0n->size[0] = Planner_B.idx_l;
      Planne_emxEnsureCapacity_real_T(a0n, Planner_B.end);
      for (Planner_B.end = 0; Planner_B.end < Planner_B.idx_l; Planner_B.end++)
      {
        a0n->data[Planner_B.end] = startPoint->data[(startPoint->size[0] << 1) +
          Planner_B.end];
      }
    } else {
      Planner_B.idx_l = d->size[0];
      Planner_B.end = a0n->size[0];
      a0n->size[0] = Planner_B.idx_l;
      Planne_emxEnsureCapacity_real_T(a0n, Planner_B.end);
      for (Planner_B.end = 0; Planner_B.end < Planner_B.idx_l; Planner_B.end++)
      {
        a0n->data[Planner_B.end] = startPoint->data[(startPoint->size[0] << 1) +
          Planner_B.end];
      }

      Planner_wrapToPi_g(a0n);
      Planner_B.idx_l = d->size[0];
      Planner_B.end = a1n->size[0];
      a1n->size[0] = Planner_B.idx_l;
      Planne_emxEnsureCapacity_real_T(a1n, Planner_B.end);
      for (Planner_B.end = 0; Planner_B.end < Planner_B.idx_l; Planner_B.end++)
      {
        a1n->data[Planner_B.end] = endPoint->data[(endPoint->size[0] << 1) +
          Planner_B.end];
      }

      Planner_emxInit_real_T(&b_d, 1);
      Planner_wrapToPi_g(a1n);
      Planner_angdiff(a0n, a1n, b_d);
      Planner_B.end = a0n->size[0];
      Planne_emxEnsureCapacity_real_T(a0n, Planner_B.end);
      Planner_B.idx_l = a0n->size[0];
      for (Planner_B.end = 0; Planner_B.end < Planner_B.idx_l; Planner_B.end++)
      {
        a0n->data[Planner_B.end] += (s->data[Planner_B.end] - startPoint->
          data[startPoint->size[0] * 5 + Planner_B.end]) / (endPoint->
          data[endPoint->size[0] * 5 + Planner_B.end] - startPoint->
          data[startPoint->size[0] * 5 + Planner_B.end]) * b_d->
          data[Planner_B.end];
      }

      Planner_emxFree_real_T(&b_d);
      Planner_wrapToPi_g(a0n);
    }

    Planner_emxFree_real_T(&a1n);
    Planner_B.end = pathPointIntermediate->size[0] * pathPointIntermediate->
      size[1];
    pathPointIntermediate->size[0] = weight->size[0];
    pathPointIntermediate->size[1] = 6;
    Planne_emxEnsureCapacity_real_T(pathPointIntermediate, Planner_B.end);
    Planner_B.idx_l = weight->size[0];
    Planner_emxFree_real_T(&startIdx_tmp);
    Planner_emxFree_int32_T(&d);
    for (Planner_B.end = 0; Planner_B.end < Planner_B.idx_l; Planner_B.end++) {
      pathPointIntermediate->data[Planner_B.end] = (1.0 - weight->
        data[Planner_B.end]) * startPoint->data[Planner_B.end] + weight->
        data[Planner_B.end] * endPoint->data[Planner_B.end];
    }

    Planner_B.idx_l = weight->size[0];
    for (Planner_B.end = 0; Planner_B.end < Planner_B.idx_l; Planner_B.end++) {
      pathPointIntermediate->data[Planner_B.end + pathPointIntermediate->size[0]]
        = (1.0 - weight->data[Planner_B.end]) * startPoint->data[Planner_B.end +
        startPoint->size[0]] + endPoint->data[Planner_B.end + endPoint->size[0]]
        * weight->data[Planner_B.end];
    }

    Planner_B.idx_l = a0n->size[0];
    for (Planner_B.end = 0; Planner_B.end < Planner_B.idx_l; Planner_B.end++) {
      pathPointIntermediate->data[Planner_B.end + (pathPointIntermediate->size[0]
        << 1)] = a0n->data[Planner_B.end];
    }

    Planner_B.idx_l = weight->size[0];
    for (Planner_B.end = 0; Planner_B.end < Planner_B.idx_l; Planner_B.end++) {
      pathPointIntermediate->data[Planner_B.end + pathPointIntermediate->size[0]
        * 3] = startPoint->data[startPoint->size[0] * 3 + Planner_B.end] * (1.0
        - weight->data[Planner_B.end]) + endPoint->data[endPoint->size[0] * 3 +
        Planner_B.end] * weight->data[Planner_B.end];
    }

    Planner_B.idx_l = weight->size[0];
    for (Planner_B.end = 0; Planner_B.end < Planner_B.idx_l; Planner_B.end++) {
      pathPointIntermediate->data[Planner_B.end + (pathPointIntermediate->size[0]
        << 2)] = startPoint->data[(startPoint->size[0] << 2) + Planner_B.end] *
        (1.0 - weight->data[Planner_B.end]) + endPoint->data[(endPoint->size[0] <<
        2) + Planner_B.end] * weight->data[Planner_B.end];
    }

    Planner_emxFree_real_T(&weight);
    Planner_emxFree_real_T(&endPoint);
    Planner_emxFree_real_T(&startPoint);
    Planner_B.idx_l = s->size[0];
    for (Planner_B.end = 0; Planner_B.end < Planner_B.idx_l; Planner_B.end++) {
      pathPointIntermediate->data[Planner_B.end + pathPointIntermediate->size[0]
        * 5] = s->data[Planner_B.end];
    }

    Planner_emxFree_real_T(&s);
  }

  Planner_emxFree_boolean_T(&x);
  Planner_emxFree_real_T(&b_index);
  Planner_B.k_h = x_tmp_tmp->size[0];
  Planner_B.idx_l = 0;
  Planner_B.end = ii->size[0];
  ii->size[0] = x_tmp_tmp->size[0];
  Plann_emxEnsureCapacity_int32_T(ii, Planner_B.end);
  Planner_B.end = 0;
  exitg1 = false;
  while ((!exitg1) && (Planner_B.end <= Planner_B.k_h - 1)) {
    if (x_tmp_tmp->data[Planner_B.end]) {
      Planner_B.idx_l++;
      ii->data[Planner_B.idx_l - 1] = Planner_B.end + 1;
      if (Planner_B.idx_l >= Planner_B.k_h) {
        exitg1 = true;
      } else {
        Planner_B.end++;
      }
    } else {
      Planner_B.end++;
    }
  }

  if (x_tmp_tmp->size[0] == 1) {
    if (Planner_B.idx_l == 0) {
      ii->size[0] = 0;
    }
  } else {
    Planner_B.end = ii->size[0];
    if (1 > Planner_B.idx_l) {
      ii->size[0] = 0;
    } else {
      ii->size[0] = Planner_B.idx_l;
    }

    Plann_emxEnsureCapacity_int32_T(ii, Planner_B.end);
  }

  Planner_emxFree_boolean_T(&x_tmp_tmp);
  Planner_B.end = b_x->size[0];
  Pla_emxEnsureCapacity_boolean_T(b_x, Planner_B.end);
  Planner_B.idx_l = b_x->size[0];
  for (Planner_B.end = 0; Planner_B.end < Planner_B.idx_l; Planner_B.end++) {
    b_x->data[Planner_B.end] = ((!b_x->data[Planner_B.end]) && (!c->
      data[Planner_B.end]));
  }

  Planner_emxFree_boolean_T(&c);
  Planner_B.k_h = b_x->size[0];
  Planner_B.idx_l = 0;
  Planner_B.end = b_ii->size[0];
  b_ii->size[0] = b_x->size[0];
  Plann_emxEnsureCapacity_int32_T(b_ii, Planner_B.end);
  Planner_B.end = 0;
  exitg1 = false;
  while ((!exitg1) && (Planner_B.end <= Planner_B.k_h - 1)) {
    if (b_x->data[Planner_B.end]) {
      Planner_B.idx_l++;
      b_ii->data[Planner_B.idx_l - 1] = Planner_B.end + 1;
      if (Planner_B.idx_l >= Planner_B.k_h) {
        exitg1 = true;
      } else {
        Planner_B.end++;
      }
    } else {
      Planner_B.end++;
    }
  }

  if (b_x->size[0] == 1) {
    if (Planner_B.idx_l == 0) {
      b_ii->size[0] = 0;
    }
  } else {
    Planner_B.end = b_ii->size[0];
    if (1 > Planner_B.idx_l) {
      b_ii->size[0] = 0;
    } else {
      b_ii->size[0] = Planner_B.idx_l;
    }

    Plann_emxEnsureCapacity_int32_T(b_ii, Planner_B.end);
  }

  Planner_emxFree_boolean_T(&b_x);
  Planner_B.end = a0n->size[0];
  a0n->size[0] = ii->size[0] + b_ii->size[0];
  Planne_emxEnsureCapacity_real_T(a0n, Planner_B.end);
  Planner_B.idx_l = ii->size[0];
  for (Planner_B.end = 0; Planner_B.end < Planner_B.idx_l; Planner_B.end++) {
    a0n->data[Planner_B.end] = ii->data[Planner_B.end];
  }

  Planner_B.idx_l = b_ii->size[0];
  for (Planner_B.end = 0; Planner_B.end < Planner_B.idx_l; Planner_B.end++) {
    a0n->data[Planner_B.end + ii->size[0]] = b_ii->data[Planner_B.end];
  }

  Planner_emxFree_int32_T(&b_ii);
  Planner_emxInit_real_T(&pathPointBoundary_0, 2);
  Planner_sort_h(a0n, ii);
  Planner_B.end = pathPointBoundary_0->size[0] * pathPointBoundary_0->size[1];
  pathPointBoundary_0->size[0] = pathPointBoundary->size[0] +
    pathPointIntermediate->size[0];
  pathPointBoundary_0->size[1] = 6;
  Planne_emxEnsureCapacity_real_T(pathPointBoundary_0, Planner_B.end);
  Planner_emxFree_real_T(&a0n);
  for (Planner_B.end = 0; Planner_B.end < 6; Planner_B.end++) {
    Planner_B.idx_l = pathPointBoundary->size[0];
    for (Planner_B.k_h = 0; Planner_B.k_h < Planner_B.idx_l; Planner_B.k_h++) {
      pathPointBoundary_0->data[Planner_B.k_h + pathPointBoundary_0->size[0] *
        Planner_B.end] = pathPointBoundary->data[pathPointBoundary->size[0] *
        Planner_B.end + Planner_B.k_h];
    }
  }

  for (Planner_B.end = 0; Planner_B.end < 6; Planner_B.end++) {
    Planner_B.idx_l = pathPointIntermediate->size[0];
    for (Planner_B.k_h = 0; Planner_B.k_h < Planner_B.idx_l; Planner_B.k_h++) {
      pathPointBoundary_0->data[(Planner_B.k_h + pathPointBoundary->size[0]) +
        pathPointBoundary_0->size[0] * Planner_B.end] =
        pathPointIntermediate->data[pathPointIntermediate->size[0] *
        Planner_B.end + Planner_B.k_h];
    }
  }

  Planner_emxFree_real_T(&pathPointIntermediate);
  Planner_emxFree_real_T(&pathPointBoundary);
  if (1 > arcLength->size[0]) {
    Planner_B.idx_l = -1;
  } else {
    Planner_B.idx_l = arcLength->size[0] - 1;
  }

  Planner_B.end = pathPoint->size[0] * pathPoint->size[1];
  pathPoint->size[0] = Planner_B.idx_l + 1;
  pathPoint->size[1] = 6;
  Planne_emxEnsureCapacity_real_T(pathPoint, Planner_B.end);
  for (Planner_B.end = 0; Planner_B.end < 6; Planner_B.end++) {
    for (Planner_B.k_h = 0; Planner_B.k_h <= Planner_B.idx_l; Planner_B.k_h++) {
      pathPoint->data[Planner_B.k_h + pathPoint->size[0] * Planner_B.end] =
        pathPointBoundary_0->data[(pathPointBoundary_0->size[0] * Planner_B.end
        + ii->data[Planner_B.k_h]) - 1];
    }
  }

  Planner_emxFree_real_T(&pathPointBoundary_0);
  Planner_emxFree_int32_T(&ii);
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::CartesianFrenetConversions_fren(const
  emxArray_real_T_Planner_T *refState, const emxArray_real_T_Planner_T
  *queryState, emxArray_real_T_Planner_T *cartesianStates)
{
  emxArray_real_T_Planner_T *refTheta;
  emxArray_real_T_Planner_T *refCosTheta;
  emxArray_real_T_Planner_T *refSinTheta;
  emxArray_real_T_Planner_T *oneMinusKappaRefL;
  emxArray_real_T_Planner_T *deltaTheta;
  emxArray_real_T_Planner_T *cosDeltaTheta;
  emxArray_real_T_Planner_T *theta;
  int32_T nx;
  emxArray_real_T_Planner_T *cartesianStates_tmp;
  emxArray_real_T_Planner_T *tmp;
  emxArray_real_T_Planner_T *queryState_0;
  int32_T loop_ub;
  int32_T loop_ub_0;
  int32_T loop_ub_1;
  int32_T csz_idx_0;
  Planner_emxInit_real_T(&refTheta, 1);
  csz_idx_0 = refState->size[0];
  nx = refTheta->size[0];
  refTheta->size[0] = csz_idx_0;
  Planne_emxEnsureCapacity_real_T(refTheta, nx);
  for (nx = 0; nx < csz_idx_0; nx++) {
    refTheta->data[nx] = refState->data[(refState->size[0] << 1) + nx];
  }

  Planner_emxInit_real_T(&refCosTheta, 1);
  Planner_wrapToPi_g(refTheta);
  nx = refCosTheta->size[0];
  refCosTheta->size[0] = refTheta->size[0];
  Planne_emxEnsureCapacity_real_T(refCosTheta, nx);
  csz_idx_0 = refTheta->size[0];
  for (nx = 0; nx < csz_idx_0; nx++) {
    refCosTheta->data[nx] = refTheta->data[nx];
  }

  for (nx = 0; nx < refTheta->size[0]; nx++) {
    refCosTheta->data[nx] = cos(refCosTheta->data[nx]);
  }

  Planner_emxInit_real_T(&refSinTheta, 1);
  nx = refSinTheta->size[0];
  refSinTheta->size[0] = refTheta->size[0];
  Planne_emxEnsureCapacity_real_T(refSinTheta, nx);
  csz_idx_0 = refTheta->size[0];
  for (nx = 0; nx < csz_idx_0; nx++) {
    refSinTheta->data[nx] = refTheta->data[nx];
  }

  for (nx = 0; nx < refTheta->size[0]; nx++) {
    refSinTheta->data[nx] = sin(refSinTheta->data[nx]);
  }

  Planner_emxInit_real_T(&oneMinusKappaRefL, 1);
  csz_idx_0 = refState->size[0];
  nx = oneMinusKappaRefL->size[0];
  oneMinusKappaRefL->size[0] = csz_idx_0;
  Planne_emxEnsureCapacity_real_T(oneMinusKappaRefL, nx);
  for (nx = 0; nx < csz_idx_0; nx++) {
    oneMinusKappaRefL->data[nx] = 1.0 - refState->data[refState->size[0] * 3 +
      nx] * queryState->data[queryState->size[0] * 3 + nx];
  }

  Planner_emxInit_real_T(&deltaTheta, 1);
  Planner_emxInit_real_T(&theta, 1);
  if (queryState->size[0] <= oneMinusKappaRefL->size[0]) {
    csz_idx_0 = queryState->size[0];
  } else {
    csz_idx_0 = oneMinusKappaRefL->size[0];
  }

  nx = deltaTheta->size[0];
  deltaTheta->size[0] = csz_idx_0;
  Planne_emxEnsureCapacity_real_T(deltaTheta, nx);
  nx = theta->size[0];
  theta->size[0] = deltaTheta->size[0];
  Planne_emxEnsureCapacity_real_T(theta, nx);
  csz_idx_0 = deltaTheta->size[0];
  for (nx = 0; nx < csz_idx_0; nx++) {
    theta->data[nx] = deltaTheta->data[nx];
  }

  for (nx = 0; nx < deltaTheta->size[0]; nx++) {
    theta->data[nx] = rt_atan2d_snf(queryState->data[(queryState->size[0] << 2)
      + nx], oneMinusKappaRefL->data[nx]);
  }

  Planner_emxInit_real_T(&cosDeltaTheta, 1);
  nx = cosDeltaTheta->size[0];
  cosDeltaTheta->size[0] = theta->size[0];
  Planne_emxEnsureCapacity_real_T(cosDeltaTheta, nx);
  csz_idx_0 = theta->size[0];
  for (nx = 0; nx < csz_idx_0; nx++) {
    cosDeltaTheta->data[nx] = theta->data[nx];
  }

  for (nx = 0; nx < theta->size[0]; nx++) {
    cosDeltaTheta->data[nx] = cos(cosDeltaTheta->data[nx]);
  }

  nx = theta->size[0];
  Planne_emxEnsureCapacity_real_T(theta, nx);
  csz_idx_0 = theta->size[0];
  for (nx = 0; nx < csz_idx_0; nx++) {
    theta->data[nx] = (theta->data[nx] + refTheta->data[nx]) +
      6.2831853071795862;
  }

  Planner_wrapToPi_g(theta);
  csz_idx_0 = refState->size[0];
  nx = deltaTheta->size[0];
  deltaTheta->size[0] = csz_idx_0;
  Planne_emxEnsureCapacity_real_T(deltaTheta, nx);
  for (nx = 0; nx < csz_idx_0; nx++) {
    deltaTheta->data[nx] = refState->data[(refState->size[0] << 2) + nx] *
      queryState->data[queryState->size[0] * 3 + nx] + refState->data
      [refState->size[0] * 3 + nx] * queryState->data[(queryState->size[0] << 2)
      + nx];
  }

  Planner_power(cosDeltaTheta, refTheta);
  csz_idx_0 = queryState->size[0];
  nx = refTheta->size[0];
  refTheta->size[0] = csz_idx_0;
  Planne_emxEnsureCapacity_real_T(refTheta, nx);
  for (nx = 0; nx < csz_idx_0; nx++) {
    refTheta->data[nx] = ((queryState->data[(queryState->size[0] << 2) + nx] /
      oneMinusKappaRefL->data[nx] * deltaTheta->data[nx] + queryState->
      data[queryState->size[0] * 5 + nx]) * refTheta->data[nx] /
                          oneMinusKappaRefL->data[nx] + refState->data
                          [refState->size[0] * 3 + nx]) * cosDeltaTheta->data[nx]
      / oneMinusKappaRefL->data[nx];
  }

  Planner_emxInit_real_T(&cartesianStates_tmp, 1);
  nx = cartesianStates_tmp->size[0];
  cartesianStates_tmp->size[0] = oneMinusKappaRefL->size[0];
  Planne_emxEnsureCapacity_real_T(cartesianStates_tmp, nx);
  csz_idx_0 = oneMinusKappaRefL->size[0];
  for (nx = 0; nx < csz_idx_0; nx++) {
    cartesianStates_tmp->data[nx] = oneMinusKappaRefL->data[nx] /
      cosDeltaTheta->data[nx];
  }

  Planner_emxInit_real_T(&queryState_0, 1);
  csz_idx_0 = queryState->size[0];
  nx = queryState_0->size[0];
  queryState_0->size[0] = csz_idx_0;
  Planne_emxEnsureCapacity_real_T(queryState_0, nx);
  for (nx = 0; nx < csz_idx_0; nx++) {
    queryState_0->data[nx] = queryState->data[nx + queryState->size[0]];
  }

  Planner_emxInit_real_T(&tmp, 1);
  Planner_power(queryState_0, tmp);
  csz_idx_0 = refState->size[0];
  loop_ub = refState->size[0];
  loop_ub_0 = queryState->size[0];
  loop_ub_1 = queryState->size[0];
  nx = cartesianStates->size[0] * cartesianStates->size[1];
  cartesianStates->size[0] = csz_idx_0;
  cartesianStates->size[1] = 6;
  Planne_emxEnsureCapacity_real_T(cartesianStates, nx);
  Planner_emxFree_real_T(&queryState_0);
  for (nx = 0; nx < csz_idx_0; nx++) {
    cartesianStates->data[nx] = (refState->data[nx] - queryState->
      data[queryState->size[0] * 3 + nx] * refSinTheta->data[nx]) * 1.0E+8;
  }

  Planner_emxFree_real_T(&refSinTheta);
  for (nx = 0; nx < loop_ub; nx++) {
    cartesianStates->data[nx + cartesianStates->size[0]] = (queryState->
      data[queryState->size[0] * 3 + nx] * refCosTheta->data[nx] +
      refState->data[nx + refState->size[0]]) * 1.0E+8;
  }

  Planner_emxFree_real_T(&refCosTheta);
  csz_idx_0 = theta->size[0];
  for (nx = 0; nx < csz_idx_0; nx++) {
    cartesianStates->data[nx + (cartesianStates->size[0] << 1)] = theta->data[nx]
      * 1.0E+8;
  }

  Planner_emxFree_real_T(&theta);
  csz_idx_0 = refTheta->size[0];
  for (nx = 0; nx < csz_idx_0; nx++) {
    cartesianStates->data[nx + cartesianStates->size[0] * 3] = refTheta->data[nx]
      * 1.0E+8;
  }

  for (nx = 0; nx < loop_ub_0; nx++) {
    cartesianStates->data[nx + (cartesianStates->size[0] << 2)] =
      queryState->data[nx + queryState->size[0]] * cartesianStates_tmp->data[nx]
      * 1.0E+8;
  }

  for (nx = 0; nx < loop_ub_1; nx++) {
    cartesianStates->data[nx + cartesianStates->size[0] * 5] =
      (((cartesianStates_tmp->data[nx] * refTheta->data[nx] - refState->
         data[refState->size[0] * 3 + nx]) * queryState->data[(queryState->size
         [0] << 2) + nx] - deltaTheta->data[nx]) * (tmp->data[nx] /
        cosDeltaTheta->data[nx]) + queryState->data[(queryState->size[0] << 1) +
       nx] * oneMinusKappaRefL->data[nx] / cosDeltaTheta->data[nx]) * 1.0E+8;
  }

  Planner_emxFree_real_T(&tmp);
  Planner_emxFree_real_T(&cartesianStates_tmp);
  Planner_emxFree_real_T(&cosDeltaTheta);
  Planner_emxFree_real_T(&deltaTheta);
  Planner_emxFree_real_T(&oneMinusKappaRefL);
  Planner_emxFree_real_T(&refTheta);
  nx = cartesianStates->size[0] * 6;
  for (csz_idx_0 = 0; csz_idx_0 < nx; csz_idx_0++) {
    cartesianStates->data[csz_idx_0] = rt_roundd_snf(cartesianStates->
      data[csz_idx_0]);
  }

  nx = cartesianStates->size[0] * cartesianStates->size[1];
  csz_idx_0 = cartesianStates->size[0] * cartesianStates->size[1];
  cartesianStates->size[1] = 6;
  Planne_emxEnsureCapacity_real_T(cartesianStates, csz_idx_0);
  csz_idx_0 = nx - 1;
  for (nx = 0; nx <= csz_idx_0; nx++) {
    cartesianStates->data[nx] /= 1.0E+8;
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_gradient_o(const emxArray_real_T_Planner_T *x,
  const emxArray_real_T_Planner_T *varargin_1, emxArray_real_T_Planner_T
  *varargout_1)
{
  int32_T n;
  emxArray_real_T_Planner_T *den;
  int32_T b_k;
  real_T varargin_1_0;
  int32_T loop_ub;
  Planner_emxInit_real_T(&den, 1);
  n = x->size[0] - 1;
  b_k = den->size[0];
  den->size[0] = x->size[0];
  Planne_emxEnsureCapacity_real_T(den, b_k);
  if (varargin_1->size[0] == 1) {
    den->data[0] = 1.0;
    for (b_k = 2; b_k <= n; b_k++) {
      den->data[b_k - 1] = 2.0;
    }

    den->data[x->size[0] - 1] = 1.0;
    varargin_1_0 = varargin_1->data[0];
    b_k = den->size[0];
    Planne_emxEnsureCapacity_real_T(den, b_k);
    loop_ub = den->size[0];
    for (b_k = 0; b_k < loop_ub; b_k++) {
      den->data[b_k] *= varargin_1_0;
    }
  } else {
    den->data[0] = varargin_1->data[1] - varargin_1->data[0];
    for (b_k = 2; b_k < varargin_1->size[0]; b_k++) {
      den->data[b_k - 1] = varargin_1->data[b_k] - varargin_1->data[b_k - 2];
    }

    den->data[x->size[0] - 1] = varargin_1->data[x->size[0] - 1] -
      varargin_1->data[x->size[0] - 2];
  }

  b_k = varargout_1->size[0];
  varargout_1->size[0] = x->size[0];
  Planne_emxEnsureCapacity_real_T(varargout_1, b_k);
  if (x->size[0] >= 2) {
    varargout_1->data[0] = (x->data[1] - x->data[0]) / den->data[0];
    for (b_k = 2; b_k <= n; b_k++) {
      varargout_1->data[b_k - 1] = (x->data[b_k] - x->data[b_k - 2]) / den->
        data[b_k - 1];
    }

    varargout_1->data[x->size[0] - 1] = (x->data[x->size[0] - 1] - x->data
      [x->size[0] - 2]) / den->data[x->size[0] - 1];
  } else {
    loop_ub = varargout_1->size[0];
    b_k = varargout_1->size[0];
    varargout_1->size[0] = loop_ub;
    Planne_emxEnsureCapacity_real_T(varargout_1, b_k);
    for (b_k = 0; b_k < loop_ub; b_k++) {
      varargout_1->data[b_k] = 0.0;
    }
  }

  Planner_emxFree_real_T(&den);
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::FrenetSampler_combineTrajectori(const
  nav_algs_internal_FrenetSampl_T *obj, const emxArray_c_nav_algs_internal__T
  *longitudinalTrajectories, const emxArray_c_nav_algs_internal__T
  *lateralTrajectories, const emxArray_real_T_Planner_T
  *cartesianTrajectoryMapping, emxArray_s_fhzYLGPfn7BCotWpMI_T
  *combinedTrajectories)
{
  emxArray_real_T_Planner_T *timeSteps;
  emxArray_real_T_Planner_T *longitudinalStates;
  emxArray_real_T_Planner_T *sParam;
  emxArray_real_T_Planner_T *refPathPoints;
  emxArray_real_T_Planner_T *sIntermediateIndex;
  emxArray_real_T_Planner_T *sIntermediate;
  emxArray_real_T_Planner_T *lateralStates;
  emxArray_real_T_Planner_T *currentFrenetTrajectory;
  emxArray_real_T_Planner_T *cartesianStates;
  emxArray_real_T_Planner_T *currentCartesianTrajectory;
  emxArray_boolean_T_Planner_T *b_x;
  emxArray_real_T_Planner_T *varargin_2;
  emxArray_real_T_Planner_T *d_result;
  emxArray_real_T_Planner_T *varargin_2_tmp;
  emxArray_szqnTJIHd2dpptWN9NLo_T *tmp;
  emxArray_real_T_Planner_T *tmp_0;
  emxArray_real_T_Planner_T *longitudinalStates_0;
  emxArray_real_T_Planner_T *sParam_0;
  emxArray_real_T_Planner_T *tmp_1;
  emxArray_real_T_Planner_T *currentCartesianTrajectory_0;
  emxArray_real_T_Planner_T *d_result_0;
  emxArray_real_T_Planner_T *d_result_1;
  emxArray_real_T_Planner_T *d_result_2;
  emxArray_real_T_Planner_T *d_result_3;
  boolean_T guard1 = false;
  boolean_T exitg1;
  emxInit_szqnTJIHd2dpptWN9NLoEHF(&tmp, 1);
  Planner_repmat_jlcnh(static_cast<real_T>(cartesianTrajectoryMapping->size[0]),
                       tmp);
  Planner_cast(tmp, combinedTrajectories);
  Planner_B.trajectoryIndex = 0;
  emxFree_szqnTJIHd2dpptWN9NLoEHF(&tmp);
  Planner_emxInit_real_T(&timeSteps, 2);
  Planner_emxInit_real_T(&longitudinalStates, 2);
  Planner_emxInit_real_T(&sParam, 2);
  Planner_emxInit_real_T(&refPathPoints, 2);
  Planner_emxInit_real_T(&sIntermediateIndex, 2);
  Planner_emxInit_real_T(&sIntermediate, 2);
  Planner_emxInit_real_T(&lateralStates, 2);
  Planner_emxInit_real_T(&currentFrenetTrajectory, 2);
  Planner_emxInit_real_T(&cartesianStates, 2);
  Planner_emxInit_real_T(&currentCartesianTrajectory, 2);
  Planner_emxInit_boolean_T(&b_x, 2);
  Planner_emxInit_real_T(&varargin_2, 1);
  Planner_emxInit_real_T(&d_result, 2);
  Planner_emxInit_real_T(&varargin_2_tmp, 1);
  Planner_emxInit_real_T(&tmp_0, 1);
  Planner_emxInit_real_T(&longitudinalStates_0, 1);
  Planner_emxInit_real_T(&sParam_0, 2);
  Planner_emxInit_real_T(&tmp_1, 2);
  Planner_emxInit_real_T(&currentCartesianTrajectory_0, 1);
  Planner_emxInit_real_T(&d_result_0, 1);
  Planner_emxInit_real_T(&d_result_1, 1);
  Planner_emxInit_real_T(&d_result_2, 1);
  Planner_emxInit_real_T(&d_result_3, 1);
  while (Planner_B.trajectoryIndex <= cartesianTrajectoryMapping->size[0] - 1) {
    Planner_B.expl_temp = longitudinalTrajectories->data[static_cast<int32_T>
      (cartesianTrajectoryMapping->data[Planner_B.trajectoryIndex]) - 1];
    Planner_linspace(Planner_B.expl_temp.Variable, ceil
                     (Planner_B.expl_temp.Variable / obj->TimeResolution) + 1.0,
                     timeSteps);
    QuinticQuarticTrajectory_evalua(Planner_B.expl_temp.Coefficients, timeSteps,
      longitudinalStates);
    if (!(longitudinalStates->data[(longitudinalStates->size[1] - 1) * 3] >
          obj->ReferencePathObject->ReferencePathPoints->data
          [(obj->ReferencePathObject->ReferencePathPoints->size[0] * 5 +
            obj->ReferencePathObject->ReferencePathPoints->size[0]) - 1])) {
      Planner_B.sLength_l = longitudinalStates->data[0];
      Planner_B.loop_ub_f = longitudinalStates->size[1];
      Planner_B.nm1d2_m = sParam->size[0] * sParam->size[1];
      sParam->size[0] = 1;
      sParam->size[1] = Planner_B.loop_ub_f;
      Planne_emxEnsureCapacity_real_T(sParam, Planner_B.nm1d2_m);
      for (Planner_B.nm1d2_m = 0; Planner_B.nm1d2_m < Planner_B.loop_ub_f;
           Planner_B.nm1d2_m++) {
        sParam->data[Planner_B.nm1d2_m] = longitudinalStates->data[3 *
          Planner_B.nm1d2_m] - Planner_B.sLength_l;
      }

      Planner_B.loop_ub_f = longitudinalStates->size[1];
      Planner_B.nm1d2_m = longitudinalStates_0->size[0];
      longitudinalStates_0->size[0] = Planner_B.loop_ub_f;
      Planne_emxEnsureCapacity_real_T(longitudinalStates_0, Planner_B.nm1d2_m);
      for (Planner_B.nm1d2_m = 0; Planner_B.nm1d2_m < Planner_B.loop_ub_f;
           Planner_B.nm1d2_m++) {
        longitudinalStates_0->data[Planner_B.nm1d2_m] = longitudinalStates->
          data[3 * Planner_B.nm1d2_m];
      }

      FrenetReferencePath_getClose_lb(obj->ReferencePathObject,
        longitudinalStates_0, refPathPoints);
      Planner_B.sLength_l = sParam->data[sParam->size[1] - 1] /
        (static_cast<real_T>(cartesianTrajectoryMapping->size[1]) - 1.0);
      if (Planner_B.sLength_l == 0.0) {
        Planner_B.loop_ub_f = sParam->size[1];
        Planner_B.nm1d2_m = sIntermediateIndex->size[0] *
          sIntermediateIndex->size[1];
        sIntermediateIndex->size[0] = 1;
        sIntermediateIndex->size[1] = 2;
        Planne_emxEnsureCapacity_real_T(sIntermediateIndex, Planner_B.nm1d2_m);
        sIntermediateIndex->data[0] = 1.0;
        sIntermediateIndex->data[1] = Planner_B.loop_ub_f;
      } else if (sParam->data[sParam->size[1] - 1] == 0.0) {
        Planner_B.loop_ub_f = sParam->size[1];
        Planner_B.nm1d2_m = sIntermediateIndex->size[0] *
          sIntermediateIndex->size[1];
        sIntermediateIndex->size[0] = 1;
        sIntermediateIndex->size[1] = 2;
        Planne_emxEnsureCapacity_real_T(sIntermediateIndex, Planner_B.nm1d2_m);
        sIntermediateIndex->data[0] = 1.0;
        sIntermediateIndex->data[1] = Planner_B.loop_ub_f;
      } else {
        if (rtIsNaN(Planner_B.sLength_l)) {
          Planner_B.nm1d2_m = sIntermediate->size[0] * sIntermediate->size[1];
          sIntermediate->size[0] = 1;
          sIntermediate->size[1] = 1;
          Planne_emxEnsureCapacity_real_T(sIntermediate, Planner_B.nm1d2_m);
          sIntermediate->data[0] = (rtNaN);
        } else if (rtIsNaN(sParam->data[sParam->size[1] - 1])) {
          Planner_B.nm1d2_m = sIntermediate->size[0] * sIntermediate->size[1];
          sIntermediate->size[0] = 1;
          sIntermediate->size[1] = 1;
          Planne_emxEnsureCapacity_real_T(sIntermediate, Planner_B.nm1d2_m);
          sIntermediate->data[0] = (rtNaN);
        } else if (Planner_B.sLength_l == 0.0) {
          sIntermediate->size[0] = 1;
          sIntermediate->size[1] = 0;
        } else if ((0.0 < sParam->data[sParam->size[1] - 1]) &&
                   (Planner_B.sLength_l < 0.0)) {
          sIntermediate->size[0] = 1;
          sIntermediate->size[1] = 0;
        } else if ((sParam->data[sParam->size[1] - 1] < 0.0) &&
                   (Planner_B.sLength_l > 0.0)) {
          sIntermediate->size[0] = 1;
          sIntermediate->size[1] = 0;
        } else {
          guard1 = false;
          if (rtIsInf(sParam->data[sParam->size[1] - 1])) {
            if (rtIsInf(Planner_B.sLength_l)) {
              Planner_B.nm1d2_m = sIntermediate->size[0] * sIntermediate->size[1];
              sIntermediate->size[0] = 1;
              sIntermediate->size[1] = 1;
              Planne_emxEnsureCapacity_real_T(sIntermediate, Planner_B.nm1d2_m);
              sIntermediate->data[0] = (rtNaN);
            } else if (sParam->data[sParam->size[1] - 1] == 0.0) {
              Planner_B.nm1d2_m = sIntermediate->size[0] * sIntermediate->size[1];
              sIntermediate->size[0] = 1;
              sIntermediate->size[1] = 1;
              Planne_emxEnsureCapacity_real_T(sIntermediate, Planner_B.nm1d2_m);
              sIntermediate->data[0] = (rtNaN);
            } else {
              guard1 = true;
            }
          } else {
            guard1 = true;
          }

          if (guard1) {
            if (rtIsInf(Planner_B.sLength_l)) {
              Planner_B.nm1d2_m = sIntermediate->size[0] * sIntermediate->size[1];
              sIntermediate->size[0] = 1;
              sIntermediate->size[1] = 1;
              Planne_emxEnsureCapacity_real_T(sIntermediate, Planner_B.nm1d2_m);
              sIntermediate->data[0] = 0.0;
            } else if (floor(Planner_B.sLength_l) == Planner_B.sLength_l) {
              Planner_B.nm1d2_m = sIntermediate->size[0] * sIntermediate->size[1];
              sIntermediate->size[0] = 1;
              sIntermediate->size[1] = static_cast<int32_T>(floor(sParam->
                data[sParam->size[1] - 1] / Planner_B.sLength_l)) + 1;
              Planne_emxEnsureCapacity_real_T(sIntermediate, Planner_B.nm1d2_m);
              Planner_B.loop_ub_f = static_cast<int32_T>(floor(sParam->
                data[sParam->size[1] - 1] / Planner_B.sLength_l));
              for (Planner_B.nm1d2_m = 0; Planner_B.nm1d2_m <=
                   Planner_B.loop_ub_f; Planner_B.nm1d2_m++) {
                sIntermediate->data[Planner_B.nm1d2_m] = Planner_B.sLength_l *
                  static_cast<real_T>(Planner_B.nm1d2_m);
              }
            } else {
              Planner_B.ndbl_h = floor(sParam->data[sParam->size[1] - 1] /
                Planner_B.sLength_l + 0.5);
              Planner_B.apnd_bn = Planner_B.ndbl_h * Planner_B.sLength_l;
              if (Planner_B.sLength_l > 0.0) {
                Planner_B.cdiff_d = Planner_B.apnd_bn - sParam->data
                  [sParam->size[1] - 1];
              } else {
                Planner_B.cdiff_d = sParam->data[sParam->size[1] - 1] -
                  Planner_B.apnd_bn;
              }

              if (fabs(Planner_B.cdiff_d) < fabs(sParam->data[sParam->size[1] -
                   1]) * 4.4408920985006262E-16) {
                Planner_B.ndbl_h++;
                Planner_B.apnd_bn = sParam->data[sParam->size[1] - 1];
              } else if (Planner_B.cdiff_d > 0.0) {
                Planner_B.apnd_bn = (Planner_B.ndbl_h - 1.0) *
                  Planner_B.sLength_l;
              } else {
                Planner_B.ndbl_h++;
              }

              if (Planner_B.ndbl_h >= 0.0) {
                Planner_B.loop_ub_f = static_cast<int32_T>(Planner_B.ndbl_h) - 1;
              } else {
                Planner_B.loop_ub_f = -1;
              }

              Planner_B.nm1d2_m = sIntermediate->size[0] * sIntermediate->size[1];
              sIntermediate->size[0] = 1;
              sIntermediate->size[1] = Planner_B.loop_ub_f + 1;
              Planne_emxEnsureCapacity_real_T(sIntermediate, Planner_B.nm1d2_m);
              if (Planner_B.loop_ub_f + 1 > 0) {
                sIntermediate->data[0] = 0.0;
                if (Planner_B.loop_ub_f + 1 > 1) {
                  sIntermediate->data[Planner_B.loop_ub_f] = Planner_B.apnd_bn;
                  Planner_B.nm1d2_m = Planner_B.loop_ub_f / 2;
                  Planner_B.c_k_c = 1;
                  while (Planner_B.c_k_c - 1 <= Planner_B.nm1d2_m - 2) {
                    Planner_B.ndbl_h = static_cast<real_T>(Planner_B.c_k_c) *
                      Planner_B.sLength_l;
                    sIntermediate->data[Planner_B.c_k_c] = Planner_B.ndbl_h;
                    sIntermediate->data[Planner_B.loop_ub_f - Planner_B.c_k_c] =
                      Planner_B.apnd_bn - Planner_B.ndbl_h;
                    Planner_B.c_k_c++;
                  }

                  if (Planner_B.nm1d2_m << 1 == Planner_B.loop_ub_f) {
                    sIntermediate->data[Planner_B.nm1d2_m] = Planner_B.apnd_bn /
                      2.0;
                  } else {
                    Planner_B.ndbl_h = static_cast<real_T>(Planner_B.nm1d2_m) *
                      Planner_B.sLength_l;
                    sIntermediate->data[Planner_B.nm1d2_m] = Planner_B.ndbl_h;
                    sIntermediate->data[Planner_B.nm1d2_m + 1] =
                      Planner_B.apnd_bn - Planner_B.ndbl_h;
                  }
                }
              }
            }
          }
        }

        Planner_B.nm1d2_m = sIntermediateIndex->size[0] *
          sIntermediateIndex->size[1];
        sIntermediateIndex->size[0] = sIntermediate->size[1];
        sIntermediateIndex->size[1] = 1;
        Planne_emxEnsureCapacity_real_T(sIntermediateIndex, Planner_B.nm1d2_m);
        Planner_B.loop_ub_f = sIntermediate->size[1] - 1;
        for (Planner_B.nm1d2_m = 0; Planner_B.nm1d2_m <= Planner_B.loop_ub_f;
             Planner_B.nm1d2_m++) {
          sIntermediateIndex->data[Planner_B.nm1d2_m] = 1.0;
        }

        Planner_B.c_k_c = 1;
        while (Planner_B.c_k_c - 1 <= sIntermediate->size[1] - 2) {
          if (sIntermediateIndex->data[Planner_B.c_k_c] + 1.0 > sParam->size[1])
          {
            Planner_B.c = 0;
            Planner_B.loop_ub_f = 0;
          } else {
            Planner_B.c = static_cast<int32_T>(sIntermediateIndex->
              data[Planner_B.c_k_c] + 1.0) - 1;
            Planner_B.loop_ub_f = sParam->size[1];
          }

          Planner_B.apnd_bn = sIntermediate->data[Planner_B.c_k_c];
          Planner_B.nm1d2_m = b_x->size[0] * b_x->size[1];
          b_x->size[0] = 1;
          Planner_B.loop_ub_f -= Planner_B.c;
          b_x->size[1] = Planner_B.loop_ub_f;
          Pla_emxEnsureCapacity_boolean_T(b_x, Planner_B.nm1d2_m);
          for (Planner_B.nm1d2_m = 0; Planner_B.nm1d2_m < Planner_B.loop_ub_f;
               Planner_B.nm1d2_m++) {
            b_x->data[Planner_B.nm1d2_m] = (sParam->data[Planner_B.c +
              Planner_B.nm1d2_m] >= Planner_B.apnd_bn);
          }

          Planner_B.nm1d2_m = 0;
          exitg1 = false;
          while ((!exitg1) && (Planner_B.nm1d2_m <= b_x->size[1] - 1)) {
            if (b_x->data[Planner_B.nm1d2_m]) {
              Planner_B.ii_data_idx_0 = Planner_B.nm1d2_m + 1;
              exitg1 = true;
            } else {
              Planner_B.nm1d2_m++;
            }
          }

          sIntermediateIndex->data[Planner_B.c_k_c] += static_cast<real_T>
            (Planner_B.ii_data_idx_0);
          Planner_B.c_k_c++;
        }
      }

      Planner_B.nm1d2_m = lateralStates->size[0] * lateralStates->size[1];
      lateralStates->size[0] = 3;
      lateralStates->size[1] = sParam->size[1];
      Planne_emxEnsureCapacity_real_T(lateralStates, Planner_B.nm1d2_m);
      Planner_B.loop_ub_f = 3 * sParam->size[1] - 1;
      for (Planner_B.nm1d2_m = 0; Planner_B.nm1d2_m <= Planner_B.loop_ub_f;
           Planner_B.nm1d2_m++) {
        lateralStates->data[Planner_B.nm1d2_m] = 0.0;
      }

      Planner_B.c_k_c = 0;
      while (Planner_B.c_k_c <= cartesianTrajectoryMapping->size[1] - 2) {
        if (sIntermediateIndex->data[Planner_B.c_k_c + 1] <
            sIntermediateIndex->data[Planner_B.c_k_c]) {
          sIntermediate->size[0] = 1;
          sIntermediate->size[1] = 0;
        } else if ((rtIsInf(sIntermediateIndex->data[Planner_B.c_k_c]) ||
                    rtIsInf(sIntermediateIndex->data[Planner_B.c_k_c + 1])) &&
                   (sIntermediateIndex->data[Planner_B.c_k_c + 1] ==
                    sIntermediateIndex->data[Planner_B.c_k_c])) {
          Planner_B.nm1d2_m = sIntermediate->size[0] * sIntermediate->size[1];
          sIntermediate->size[0] = 1;
          sIntermediate->size[1] = 1;
          Planne_emxEnsureCapacity_real_T(sIntermediate, Planner_B.nm1d2_m);
          sIntermediate->data[0] = (rtNaN);
        } else if (sIntermediateIndex->data[Planner_B.c_k_c] ==
                   sIntermediateIndex->data[Planner_B.c_k_c]) {
          Planner_B.apnd_bn = sIntermediateIndex->data[Planner_B.c_k_c];
          Planner_B.ndbl_h = sIntermediateIndex->data[Planner_B.c_k_c + 1];
          Planner_B.nm1d2_m = sIntermediate->size[0] * sIntermediate->size[1];
          sIntermediate->size[0] = 1;
          Planner_B.loop_ub_f = static_cast<int32_T>(floor(Planner_B.ndbl_h -
            Planner_B.apnd_bn));
          sIntermediate->size[1] = Planner_B.loop_ub_f + 1;
          Planne_emxEnsureCapacity_real_T(sIntermediate, Planner_B.nm1d2_m);
          for (Planner_B.nm1d2_m = 0; Planner_B.nm1d2_m <= Planner_B.loop_ub_f;
               Planner_B.nm1d2_m++) {
            sIntermediate->data[Planner_B.nm1d2_m] = Planner_B.apnd_bn +
              static_cast<real_T>(Planner_B.nm1d2_m);
          }
        } else {
          Planner_B.apnd_bn = floor((sIntermediateIndex->data[Planner_B.c_k_c +
            1] - sIntermediateIndex->data[Planner_B.c_k_c]) + 0.5);
          Planner_B.ndbl_h = sIntermediateIndex->data[Planner_B.c_k_c] +
            Planner_B.apnd_bn;
          Planner_B.cdiff_d = Planner_B.ndbl_h - sIntermediateIndex->
            data[Planner_B.c_k_c + 1];
          if (sIntermediateIndex->data[Planner_B.c_k_c] >
              sIntermediateIndex->data[Planner_B.c_k_c + 1]) {
            Planner_B.b_c = sIntermediateIndex->data[Planner_B.c_k_c];
          } else {
            Planner_B.b_c = sIntermediateIndex->data[Planner_B.c_k_c + 1];
          }

          if (fabs(Planner_B.cdiff_d) < 4.4408920985006262E-16 * Planner_B.b_c)
          {
            Planner_B.apnd_bn++;
            Planner_B.ndbl_h = sIntermediateIndex->data[Planner_B.c_k_c + 1];
          } else if (Planner_B.cdiff_d > 0.0) {
            Planner_B.ndbl_h = (Planner_B.apnd_bn - 1.0) +
              sIntermediateIndex->data[Planner_B.c_k_c];
          } else {
            Planner_B.apnd_bn++;
          }

          if (Planner_B.apnd_bn >= 0.0) {
            Planner_B.loop_ub_f = static_cast<int32_T>(Planner_B.apnd_bn) - 1;
          } else {
            Planner_B.loop_ub_f = -1;
          }

          Planner_B.nm1d2_m = sIntermediate->size[0] * sIntermediate->size[1];
          sIntermediate->size[0] = 1;
          sIntermediate->size[1] = Planner_B.loop_ub_f + 1;
          Planne_emxEnsureCapacity_real_T(sIntermediate, Planner_B.nm1d2_m);
          if (Planner_B.loop_ub_f + 1 > 0) {
            sIntermediate->data[0] = sIntermediateIndex->data[Planner_B.c_k_c];
            if (Planner_B.loop_ub_f + 1 > 1) {
              sIntermediate->data[Planner_B.loop_ub_f] = Planner_B.ndbl_h;
              Planner_B.nm1d2_m = Planner_B.loop_ub_f / 2;
              Planner_B.c = 1;
              while (Planner_B.c - 1 <= Planner_B.nm1d2_m - 2) {
                sIntermediate->data[Planner_B.c] = sIntermediateIndex->
                  data[Planner_B.c_k_c] + static_cast<real_T>(Planner_B.c);
                sIntermediate->data[Planner_B.loop_ub_f - Planner_B.c] =
                  Planner_B.ndbl_h - static_cast<real_T>(Planner_B.c);
                Planner_B.c++;
              }

              if (Planner_B.nm1d2_m << 1 == Planner_B.loop_ub_f) {
                sIntermediate->data[Planner_B.nm1d2_m] =
                  (sIntermediateIndex->data[Planner_B.c_k_c] + Planner_B.ndbl_h)
                  / 2.0;
              } else {
                sIntermediate->data[Planner_B.nm1d2_m] =
                  sIntermediateIndex->data[Planner_B.c_k_c] + static_cast<real_T>
                  (Planner_B.nm1d2_m);
                sIntermediate->data[Planner_B.nm1d2_m + 1] = Planner_B.ndbl_h -
                  static_cast<real_T>(Planner_B.nm1d2_m);
              }
            }
          }
        }

        Planner_B.apnd_bn = ((static_cast<real_T>(Planner_B.c_k_c) + 2.0) - 2.0)
          * Planner_B.sLength_l;
        Planner_B.nm1d2_m = sParam_0->size[0] * sParam_0->size[1];
        sParam_0->size[0] = 1;
        sParam_0->size[1] = sIntermediate->size[1];
        Planne_emxEnsureCapacity_real_T(sParam_0, Planner_B.nm1d2_m);
        Planner_B.loop_ub_f = sIntermediate->size[0] * sIntermediate->size[1];
        for (Planner_B.nm1d2_m = 0; Planner_B.nm1d2_m < Planner_B.loop_ub_f;
             Planner_B.nm1d2_m++) {
          sParam_0->data[Planner_B.nm1d2_m] = sParam->data[static_cast<int32_T>
            (sIntermediate->data[Planner_B.nm1d2_m]) - 1] - Planner_B.apnd_bn;
        }

        QuinticQuarticTrajectory_evalua(lateralTrajectories->data
          [static_cast<int32_T>(cartesianTrajectoryMapping->
          data[Planner_B.trajectoryIndex + cartesianTrajectoryMapping->size[0] *
          (Planner_B.c_k_c + 1)]) - 1].Coefficients, sParam_0, tmp_1);
        Planner_B.loop_ub_f = tmp_1->size[1];
        for (Planner_B.nm1d2_m = 0; Planner_B.nm1d2_m < Planner_B.loop_ub_f;
             Planner_B.nm1d2_m++) {
          lateralStates->data[3 * (static_cast<int32_T>(sIntermediate->
            data[Planner_B.nm1d2_m]) - 1)] = tmp_1->data[3 * Planner_B.nm1d2_m];
          lateralStates->data[3 * (static_cast<int32_T>(sIntermediate->
            data[Planner_B.nm1d2_m]) - 1) + 1] = tmp_1->data[3 *
            Planner_B.nm1d2_m + 1];
          lateralStates->data[3 * (static_cast<int32_T>(sIntermediate->
            data[Planner_B.nm1d2_m]) - 1) + 2] = tmp_1->data[3 *
            Planner_B.nm1d2_m + 2];
        }

        Planner_B.c_k_c++;
      }

      Planner_B.loop_ub_f = longitudinalStates->size[1];
      Planner_B.c_k_c = longitudinalStates->size[1];
      Planner_B.c = longitudinalStates->size[1];
      Planner_B.loop_ub_p = lateralStates->size[1];
      Planner_B.loop_ub_e = lateralStates->size[1];
      Planner_B.loop_ub_o4 = lateralStates->size[1];
      Planner_B.nm1d2_m = currentFrenetTrajectory->size[0] *
        currentFrenetTrajectory->size[1];
      currentFrenetTrajectory->size[0] = Planner_B.loop_ub_f;
      currentFrenetTrajectory->size[1] = 6;
      Planne_emxEnsureCapacity_real_T(currentFrenetTrajectory, Planner_B.nm1d2_m);
      for (Planner_B.nm1d2_m = 0; Planner_B.nm1d2_m < Planner_B.loop_ub_f;
           Planner_B.nm1d2_m++) {
        currentFrenetTrajectory->data[Planner_B.nm1d2_m] =
          longitudinalStates->data[3 * Planner_B.nm1d2_m];
      }

      for (Planner_B.nm1d2_m = 0; Planner_B.nm1d2_m < Planner_B.c_k_c;
           Planner_B.nm1d2_m++) {
        currentFrenetTrajectory->data[Planner_B.nm1d2_m +
          currentFrenetTrajectory->size[0]] = longitudinalStates->data[3 *
          Planner_B.nm1d2_m + 1];
      }

      for (Planner_B.nm1d2_m = 0; Planner_B.nm1d2_m < Planner_B.c;
           Planner_B.nm1d2_m++) {
        currentFrenetTrajectory->data[Planner_B.nm1d2_m +
          (currentFrenetTrajectory->size[0] << 1)] = longitudinalStates->data[3 *
          Planner_B.nm1d2_m + 2];
      }

      for (Planner_B.nm1d2_m = 0; Planner_B.nm1d2_m < Planner_B.loop_ub_p;
           Planner_B.nm1d2_m++) {
        currentFrenetTrajectory->data[Planner_B.nm1d2_m +
          currentFrenetTrajectory->size[0] * 3] = lateralStates->data[3 *
          Planner_B.nm1d2_m];
      }

      for (Planner_B.nm1d2_m = 0; Planner_B.nm1d2_m < Planner_B.loop_ub_e;
           Planner_B.nm1d2_m++) {
        currentFrenetTrajectory->data[Planner_B.nm1d2_m +
          (currentFrenetTrajectory->size[0] << 2)] = lateralStates->data[3 *
          Planner_B.nm1d2_m + 1];
      }

      for (Planner_B.nm1d2_m = 0; Planner_B.nm1d2_m < Planner_B.loop_ub_o4;
           Planner_B.nm1d2_m++) {
        currentFrenetTrajectory->data[Planner_B.nm1d2_m +
          currentFrenetTrajectory->size[0] * 5] = lateralStates->data[3 *
          Planner_B.nm1d2_m + 2];
      }

      CartesianFrenetConversions_fren(refPathPoints, currentFrenetTrajectory,
        cartesianStates);
      Planner_B.nm1d2_m = varargin_2_tmp->size[0];
      varargin_2_tmp->size[0] = timeSteps->size[1];
      Planne_emxEnsureCapacity_real_T(varargin_2_tmp, Planner_B.nm1d2_m);
      Planner_B.loop_ub_f = timeSteps->size[1];
      for (Planner_B.nm1d2_m = 0; Planner_B.nm1d2_m < Planner_B.loop_ub_f;
           Planner_B.nm1d2_m++) {
        varargin_2_tmp->data[Planner_B.nm1d2_m] = timeSteps->
          data[Planner_B.nm1d2_m];
      }

      if (cartesianStates->size[0] != 0) {
        Planner_B.c = cartesianStates->size[0];
      } else if (varargin_2_tmp->size[0] != 0) {
        Planner_B.c = varargin_2_tmp->size[0];
      } else {
        Planner_B.c = 0;
      }

      if (Planner_B.c == 0) {
        Planner_B.c_k_c = 6;
        Planner_B.loop_ub_p = 1;
      } else {
        if (cartesianStates->size[0] != 0) {
          Planner_B.c_k_c = 6;
        } else {
          Planner_B.c_k_c = 0;
        }

        Planner_B.loop_ub_p = (varargin_2_tmp->size[0] != 0);
      }

      Planner_B.nm1d2_m = d_result->size[0] * d_result->size[1];
      d_result->size[0] = Planner_B.c;
      Planner_B.loop_ub_f = Planner_B.c_k_c + Planner_B.loop_ub_p;
      d_result->size[1] = Planner_B.loop_ub_f;
      Planne_emxEnsureCapacity_real_T(d_result, Planner_B.nm1d2_m);
      Planner_B.c_k_c *= Planner_B.c;
      Planner_B.loop_ub_p = Planner_B.c * Planner_B.loop_ub_p - 1;
      for (Planner_B.nm1d2_m = 0; Planner_B.nm1d2_m < Planner_B.c_k_c;
           Planner_B.nm1d2_m++) {
        d_result->data[Planner_B.nm1d2_m] = cartesianStates->
          data[Planner_B.nm1d2_m];
      }

      for (Planner_B.nm1d2_m = 0; Planner_B.nm1d2_m <= Planner_B.loop_ub_p;
           Planner_B.nm1d2_m++) {
        d_result->data[Planner_B.nm1d2_m + Planner_B.c_k_c] =
          varargin_2_tmp->data[Planner_B.nm1d2_m];
      }

      Planner_B.nm1d2_m = currentCartesianTrajectory->size[0] *
        currentCartesianTrajectory->size[1];
      currentCartesianTrajectory->size[0] = Planner_B.c;
      currentCartesianTrajectory->size[1] = Planner_B.loop_ub_f;
      Planne_emxEnsureCapacity_real_T(currentCartesianTrajectory,
        Planner_B.nm1d2_m);
      for (Planner_B.nm1d2_m = 0; Planner_B.nm1d2_m < Planner_B.c_k_c;
           Planner_B.nm1d2_m++) {
        currentCartesianTrajectory->data[Planner_B.nm1d2_m] =
          cartesianStates->data[Planner_B.nm1d2_m];
      }

      for (Planner_B.nm1d2_m = 0; Planner_B.nm1d2_m <= Planner_B.loop_ub_p;
           Planner_B.nm1d2_m++) {
        currentCartesianTrajectory->data[Planner_B.nm1d2_m + Planner_B.c_k_c] =
          varargin_2_tmp->data[Planner_B.nm1d2_m];
      }

      Planner_B.nm1d2_m = combinedTrajectories->data[Planner_B.trajectoryIndex].
        Trajectory->size[0] * combinedTrajectories->
        data[Planner_B.trajectoryIndex].Trajectory->size[1];
      combinedTrajectories->data[Planner_B.trajectoryIndex].Trajectory->size[0] =
        d_result->size[0];
      combinedTrajectories->data[Planner_B.trajectoryIndex].Trajectory->size[1] =
        d_result->size[1];
      Planne_emxEnsureCapacity_real_T(combinedTrajectories->
        data[Planner_B.trajectoryIndex].Trajectory, Planner_B.nm1d2_m);
      Planner_B.loop_ub_f = d_result->size[0] * d_result->size[1] - 1;
      for (Planner_B.nm1d2_m = 0; Planner_B.nm1d2_m <= Planner_B.loop_ub_f;
           Planner_B.nm1d2_m++) {
        combinedTrajectories->data[Planner_B.trajectoryIndex].Trajectory->
          data[Planner_B.nm1d2_m] = d_result->data[Planner_B.nm1d2_m];
      }

      Planner_B.nm1d2_m = varargin_2->size[0];
      varargin_2->size[0] = d_result->size[0];
      Planne_emxEnsureCapacity_real_T(varargin_2, Planner_B.nm1d2_m);
      Planner_B.nm1d2_m = 0;
      while (Planner_B.nm1d2_m <= d_result->size[0] - 1) {
        varargin_2->data[Planner_B.nm1d2_m] = fabs
          (currentCartesianTrajectory->data[currentCartesianTrajectory->size[0] *
           5 + Planner_B.nm1d2_m]);
        Planner_B.nm1d2_m++;
      }

      if (varargin_2->size[0] <= 2) {
        if (varargin_2->size[0] == 1) {
          combinedTrajectories->data[Planner_B.trajectoryIndex].MaxAcceleration =
            varargin_2->data[0];
        } else if (varargin_2->data[0] < varargin_2->data[1]) {
          combinedTrajectories->data[Planner_B.trajectoryIndex].MaxAcceleration =
            varargin_2->data[1];
        } else if (rtIsNaN(varargin_2->data[0])) {
          if (!rtIsNaN(varargin_2->data[1])) {
            combinedTrajectories->data[Planner_B.trajectoryIndex].
              MaxAcceleration = varargin_2->data[1];
          } else {
            combinedTrajectories->data[Planner_B.trajectoryIndex].
              MaxAcceleration = varargin_2->data[0];
          }
        } else {
          combinedTrajectories->data[Planner_B.trajectoryIndex].MaxAcceleration =
            varargin_2->data[0];
        }
      } else {
        if (!rtIsNaN(varargin_2->data[0])) {
          Planner_B.nm1d2_m = 1;
        } else {
          Planner_B.nm1d2_m = 0;
          Planner_B.loop_ub_f = 2;
          exitg1 = false;
          while ((!exitg1) && (Planner_B.loop_ub_f <= varargin_2->size[0])) {
            if (!rtIsNaN(varargin_2->data[Planner_B.loop_ub_f - 1])) {
              Planner_B.nm1d2_m = Planner_B.loop_ub_f;
              exitg1 = true;
            } else {
              Planner_B.loop_ub_f++;
            }
          }
        }

        if (Planner_B.nm1d2_m == 0) {
          combinedTrajectories->data[Planner_B.trajectoryIndex].MaxAcceleration =
            varargin_2->data[0];
        } else {
          Planner_B.sLength_l = varargin_2->data[Planner_B.nm1d2_m - 1];
          while (Planner_B.nm1d2_m + 1 <= varargin_2->size[0]) {
            if (Planner_B.sLength_l < varargin_2->data[Planner_B.nm1d2_m]) {
              Planner_B.sLength_l = varargin_2->data[Planner_B.nm1d2_m];
            }

            Planner_B.nm1d2_m++;
          }

          combinedTrajectories->data[Planner_B.trajectoryIndex].MaxAcceleration =
            Planner_B.sLength_l;
        }
      }

      Planner_B.nm1d2_m = varargin_2->size[0];
      varargin_2->size[0] = d_result->size[0];
      Planne_emxEnsureCapacity_real_T(varargin_2, Planner_B.nm1d2_m);
      Planner_B.nm1d2_m = 0;
      while (Planner_B.nm1d2_m <= d_result->size[0] - 1) {
        varargin_2->data[Planner_B.nm1d2_m] = fabs
          (currentCartesianTrajectory->data[currentCartesianTrajectory->size[0] *
           3 + Planner_B.nm1d2_m]);
        Planner_B.nm1d2_m++;
      }

      if (varargin_2->size[0] <= 2) {
        if (varargin_2->size[0] == 1) {
          combinedTrajectories->data[Planner_B.trajectoryIndex].MaxCurvature =
            varargin_2->data[0];
        } else if (varargin_2->data[0] < varargin_2->data[1]) {
          combinedTrajectories->data[Planner_B.trajectoryIndex].MaxCurvature =
            varargin_2->data[1];
        } else if (rtIsNaN(varargin_2->data[0])) {
          if (!rtIsNaN(varargin_2->data[1])) {
            combinedTrajectories->data[Planner_B.trajectoryIndex].MaxCurvature =
              varargin_2->data[1];
          } else {
            combinedTrajectories->data[Planner_B.trajectoryIndex].MaxCurvature =
              varargin_2->data[0];
          }
        } else {
          combinedTrajectories->data[Planner_B.trajectoryIndex].MaxCurvature =
            varargin_2->data[0];
        }
      } else {
        if (!rtIsNaN(varargin_2->data[0])) {
          Planner_B.nm1d2_m = 1;
        } else {
          Planner_B.nm1d2_m = 0;
          Planner_B.loop_ub_f = 2;
          exitg1 = false;
          while ((!exitg1) && (Planner_B.loop_ub_f <= varargin_2->size[0])) {
            if (!rtIsNaN(varargin_2->data[Planner_B.loop_ub_f - 1])) {
              Planner_B.nm1d2_m = Planner_B.loop_ub_f;
              exitg1 = true;
            } else {
              Planner_B.loop_ub_f++;
            }
          }
        }

        if (Planner_B.nm1d2_m == 0) {
          combinedTrajectories->data[Planner_B.trajectoryIndex].MaxCurvature =
            varargin_2->data[0];
        } else {
          Planner_B.sLength_l = varargin_2->data[Planner_B.nm1d2_m - 1];
          while (Planner_B.nm1d2_m + 1 <= varargin_2->size[0]) {
            if (Planner_B.sLength_l < varargin_2->data[Planner_B.nm1d2_m]) {
              Planner_B.sLength_l = varargin_2->data[Planner_B.nm1d2_m];
            }

            Planner_B.nm1d2_m++;
          }

          combinedTrajectories->data[Planner_B.trajectoryIndex].MaxCurvature =
            Planner_B.sLength_l;
        }
      }

      if (currentFrenetTrajectory->size[0] != 0) {
        Planner_B.c = currentFrenetTrajectory->size[0];
      } else if (varargin_2_tmp->size[0] != 0) {
        Planner_B.c = varargin_2_tmp->size[0];
      } else {
        Planner_B.c = 0;
      }

      if (Planner_B.c == 0) {
        Planner_B.c_k_c = 6;
        Planner_B.loop_ub_p = 1;
      } else {
        if (currentFrenetTrajectory->size[0] != 0) {
          Planner_B.c_k_c = 6;
        } else {
          Planner_B.c_k_c = 0;
        }

        Planner_B.loop_ub_p = (varargin_2_tmp->size[0] != 0);
      }

      Planner_B.nm1d2_m = d_result->size[0] * d_result->size[1];
      d_result->size[0] = Planner_B.c;
      Planner_B.loop_ub_f = Planner_B.c_k_c + Planner_B.loop_ub_p;
      d_result->size[1] = Planner_B.loop_ub_f;
      Planne_emxEnsureCapacity_real_T(d_result, Planner_B.nm1d2_m);
      Planner_B.c_k_c *= Planner_B.c;
      Planner_B.loop_ub_p = Planner_B.c * Planner_B.loop_ub_p - 1;
      for (Planner_B.nm1d2_m = 0; Planner_B.nm1d2_m < Planner_B.c_k_c;
           Planner_B.nm1d2_m++) {
        d_result->data[Planner_B.nm1d2_m] = currentFrenetTrajectory->
          data[Planner_B.nm1d2_m];
      }

      for (Planner_B.nm1d2_m = 0; Planner_B.nm1d2_m <= Planner_B.loop_ub_p;
           Planner_B.nm1d2_m++) {
        d_result->data[Planner_B.nm1d2_m + Planner_B.c_k_c] =
          varargin_2_tmp->data[Planner_B.nm1d2_m];
      }

      Planner_B.nm1d2_m = currentCartesianTrajectory->size[0] *
        currentCartesianTrajectory->size[1];
      currentCartesianTrajectory->size[0] = Planner_B.c;
      currentCartesianTrajectory->size[1] = Planner_B.loop_ub_f;
      Planne_emxEnsureCapacity_real_T(currentCartesianTrajectory,
        Planner_B.nm1d2_m);
      for (Planner_B.nm1d2_m = 0; Planner_B.nm1d2_m < Planner_B.c_k_c;
           Planner_B.nm1d2_m++) {
        currentCartesianTrajectory->data[Planner_B.nm1d2_m] =
          currentFrenetTrajectory->data[Planner_B.nm1d2_m];
      }

      for (Planner_B.nm1d2_m = 0; Planner_B.nm1d2_m <= Planner_B.loop_ub_p;
           Planner_B.nm1d2_m++) {
        currentCartesianTrajectory->data[Planner_B.nm1d2_m + Planner_B.c_k_c] =
          varargin_2_tmp->data[Planner_B.nm1d2_m];
      }

      Planner_B.sLength_l = currentCartesianTrajectory->
        data[currentCartesianTrajectory->size[0] * 6 + 1] -
        currentCartesianTrajectory->data[currentCartesianTrajectory->size[0] * 6];
      Planner_B.apnd_bn = d_result->data[(d_result->size[0] * 3 + d_result->
        size[0]) - 1] - obj->DeviationOffset;
      Planner_B.loop_ub_f = currentCartesianTrajectory->size[0];
      Planner_B.nm1d2_m = currentCartesianTrajectory_0->size[0];
      currentCartesianTrajectory_0->size[0] = Planner_B.loop_ub_f;
      Planne_emxEnsureCapacity_real_T(currentCartesianTrajectory_0,
        Planner_B.nm1d2_m);
      for (Planner_B.nm1d2_m = 0; Planner_B.nm1d2_m < Planner_B.loop_ub_f;
           Planner_B.nm1d2_m++) {
        currentCartesianTrajectory_0->data[Planner_B.nm1d2_m] =
          currentCartesianTrajectory->data[Planner_B.nm1d2_m +
          currentCartesianTrajectory->size[0]];
      }

      Planner_power(currentCartesianTrajectory_0, varargin_2_tmp);
      Planner_B.loop_ub_f = d_result->size[0];
      Planner_B.nm1d2_m = d_result_0->size[0];
      d_result_0->size[0] = Planner_B.loop_ub_f;
      Planne_emxEnsureCapacity_real_T(d_result_0, Planner_B.nm1d2_m);
      for (Planner_B.nm1d2_m = 0; Planner_B.nm1d2_m < Planner_B.loop_ub_f;
           Planner_B.nm1d2_m++) {
        d_result_0->data[Planner_B.nm1d2_m] = d_result->data[d_result->size[0] *
          5 + Planner_B.nm1d2_m] * varargin_2_tmp->data[Planner_B.nm1d2_m] +
          d_result->data[(d_result->size[0] << 2) + Planner_B.nm1d2_m] *
          d_result->data[(d_result->size[0] << 1) + Planner_B.nm1d2_m];
      }

      Planner_B.loop_ub_f = d_result->size[0];
      Planner_B.nm1d2_m = d_result_1->size[0];
      d_result_1->size[0] = Planner_B.loop_ub_f;
      Planne_emxEnsureCapacity_real_T(d_result_1, Planner_B.nm1d2_m);
      for (Planner_B.nm1d2_m = 0; Planner_B.nm1d2_m < Planner_B.loop_ub_f;
           Planner_B.nm1d2_m++) {
        d_result_1->data[Planner_B.nm1d2_m] = d_result->data[d_result->size[0] *
          6 + Planner_B.nm1d2_m];
      }

      Planner_gradient_o(d_result_0, d_result_1, varargin_2_tmp);
      Planner_power(varargin_2_tmp, varargin_2);
      Planner_B.loop_ub_f = d_result->size[0];
      Planner_B.nm1d2_m = d_result_2->size[0];
      d_result_2->size[0] = Planner_B.loop_ub_f;
      Planne_emxEnsureCapacity_real_T(d_result_2, Planner_B.nm1d2_m);
      for (Planner_B.nm1d2_m = 0; Planner_B.nm1d2_m < Planner_B.loop_ub_f;
           Planner_B.nm1d2_m++) {
        d_result_2->data[Planner_B.nm1d2_m] = d_result->data[(d_result->size[0] <<
          1) + Planner_B.nm1d2_m];
      }

      Planner_B.loop_ub_f = d_result->size[0];
      Planner_B.nm1d2_m = d_result_3->size[0];
      d_result_3->size[0] = Planner_B.loop_ub_f;
      Planne_emxEnsureCapacity_real_T(d_result_3, Planner_B.nm1d2_m);
      for (Planner_B.nm1d2_m = 0; Planner_B.nm1d2_m < Planner_B.loop_ub_f;
           Planner_B.nm1d2_m++) {
        d_result_3->data[Planner_B.nm1d2_m] = d_result->data[d_result->size[0] *
          6 + Planner_B.nm1d2_m];
      }

      Planner_gradient_o(d_result_2, d_result_3, varargin_2_tmp);
      Planner_power(varargin_2_tmp, tmp_0);
      combinedTrajectories->data[Planner_B.trajectoryIndex].Cost = rt_roundd_snf
        (((((Planner_sum_a(varargin_2) * Planner_B.sLength_l *
             obj->Weights.LateralSmoothness + Planner_sum_a(tmp_0) *
             Planner_B.sLength_l * obj->Weights.LongitudinalSmoothness) +
            Planner_B.apnd_bn * Planner_B.apnd_bn * obj->Weights.Deviation) +
           currentCartesianTrajectory->data[(currentCartesianTrajectory->size[0]
            * 6 + currentCartesianTrajectory->size[0]) - 1] * obj->Weights.Time)
          + currentCartesianTrajectory->data[currentCartesianTrajectory->size[0]
          - 1] * obj->Weights.ArcLength) * 1.0E+8) / 1.0E+8;
    }

    Planner_B.trajectoryIndex++;
  }

  Planner_emxFree_real_T(&d_result_3);
  Planner_emxFree_real_T(&d_result_2);
  Planner_emxFree_real_T(&d_result_1);
  Planner_emxFree_real_T(&d_result_0);
  Planner_emxFree_real_T(&currentCartesianTrajectory_0);
  Planner_emxFree_real_T(&tmp_1);
  Planner_emxFree_real_T(&sParam_0);
  Planner_emxFree_real_T(&longitudinalStates_0);
  Planner_emxFree_real_T(&tmp_0);
  Planner_emxFree_real_T(&varargin_2_tmp);
  Planner_emxFree_real_T(&d_result);
  Planner_emxFree_real_T(&varargin_2);
  Planner_emxFree_boolean_T(&b_x);
  Planner_emxFree_real_T(&currentCartesianTrajectory);
  Planner_emxFree_real_T(&cartesianStates);
  Planner_emxFree_real_T(&currentFrenetTrajectory);
  Planner_emxFree_real_T(&lateralStates);
  Planner_emxFree_real_T(&sIntermediate);
  Planner_emxFree_real_T(&sIntermediateIndex);
  Planner_emxFree_real_T(&refPathPoints);
  Planner_emxFree_real_T(&sParam);
  Planner_emxFree_real_T(&longitudinalStates);
  Planner_emxFree_real_T(&timeSteps);
}

void PlannerModelClass::emxFree_c_nav_algs_internal_Qui
  (emxArray_c_nav_algs_internal__T **pEmxArray)
{
  if (*pEmxArray != (emxArray_c_nav_algs_internal__T *)NULL) {
    if (((*pEmxArray)->data != (c_nav_algs_internal_QuinticQu_T *)NULL) &&
        (*pEmxArray)->canFreeData) {
      free((*pEmxArray)->data);
    }

    free((*pEmxArray)->size);
    free(*pEmxArray);
    *pEmxArray = (emxArray_c_nav_algs_internal__T *)NULL;
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::QuinticQuarticTrajectory_Quinti(const real_T
  startCondition[3], const real_T endCondition[3], real_T variable, real_T
  obj_Coefficients[6], real_T obj_StartCondition[3], real_T obj_EndCondition[3],
  real_T *obj_Variable)
{
  real_T b_coeffVec[5];
  real_T coeffVec_tmp;
  real_T coeffVec_tmp_0;
  real_T tmp[6];
  real_T endCondition_0[2];
  real_T endCondition_1[2];
  real_T tmp_0[9];
  real_T endCondition_2[3];
  real_T tmp_1[9];
  real_T endCondition_3[3];
  int32_T i;
  real_T tmp_2;
  obj_StartCondition[0] = startCondition[0];
  obj_EndCondition[0] = endCondition[0];
  obj_StartCondition[1] = startCondition[1];
  obj_EndCondition[1] = endCondition[1];
  obj_StartCondition[2] = startCondition[2];
  obj_EndCondition[2] = endCondition[2];
  *obj_Variable = variable;
  if (rtIsNaN(endCondition[0])) {
    b_coeffVec[0] = startCondition[0];
    b_coeffVec[1] = startCondition[1];
    b_coeffVec[2] = startCondition[2] / 2.0;
    coeffVec_tmp = 1.0 / (12.0 * rt_powd_snf(variable, 4.0));
    tmp[0] = 0.0;
    tmp[2] = 1.0;
    tmp[4] = 2.0 * variable;
    tmp[1] = 0.0;
    tmp[3] = 0.0;
    tmp[5] = 2.0;
    endCondition_0[0] = endCondition[1];
    endCondition_0[1] = endCondition[2];
    for (i = 0; i < 2; i++) {
      endCondition_1[i] = endCondition_0[i] - (tmp[i + 4] * b_coeffVec[2] +
        (tmp[i + 2] * b_coeffVec[1] + 0.0 * b_coeffVec[0]));
    }

    coeffVec_tmp_0 = variable * variable;
    b_coeffVec[3] = coeffVec_tmp_0 * 12.0 * coeffVec_tmp * endCondition_1[0] +
      -4.0 * rt_powd_snf(variable, 3.0) * coeffVec_tmp * endCondition_1[1];
    b_coeffVec[4] = coeffVec_tmp_0 * 3.0 * coeffVec_tmp * endCondition_1[1] +
      -6.0 * variable * coeffVec_tmp * endCondition_1[0];
    for (i = 0; i < 5; i++) {
      obj_Coefficients[i] = b_coeffVec[i];
    }

    obj_Coefficients[5] = 0.0;
  } else {
    obj_Coefficients[0] = startCondition[0];
    obj_Coefficients[1] = startCondition[1];
    obj_Coefficients[2] = startCondition[2] / 2.0;
    obj_Coefficients[3] = 0.0;
    obj_Coefficients[4] = 0.0;
    obj_Coefficients[5] = 0.0;
    coeffVec_tmp = rt_powd_snf(variable, 3.0);
    coeffVec_tmp_0 = rt_powd_snf(variable, 4.0);
    tmp_0[0] = 1.0;
    tmp_0[3] = variable;
    tmp_2 = variable * variable;
    tmp_0[6] = tmp_2;
    tmp_0[1] = 0.0;
    tmp_0[4] = 1.0;
    tmp_0[7] = 2.0 * variable;
    tmp_0[2] = 0.0;
    tmp_0[5] = 0.0;
    tmp_0[8] = 2.0;
    endCondition_2[0] = endCondition[0];
    endCondition_2[1] = endCondition[1];
    endCondition_2[2] = endCondition[2];
    tmp_1[0] = 10.0 / coeffVec_tmp;
    tmp_1[3] = -4.0 / tmp_2;
    tmp_1[6] = 1.0 / (2.0 * variable);
    tmp_1[1] = -15.0 / coeffVec_tmp_0;
    tmp_1[4] = 7.0 / coeffVec_tmp;
    tmp_1[7] = -1.0 / tmp_2;
    tmp_1[2] = 6.0 / rt_powd_snf(variable, 5.0);
    tmp_1[5] = -3.0 / coeffVec_tmp_0;
    tmp_1[8] = 1.0 / (2.0 * coeffVec_tmp);
    for (i = 0; i < 3; i++) {
      endCondition_3[i] = endCondition_2[i] - (tmp_0[i + 6] * obj_Coefficients[2]
        + (tmp_0[i + 3] * obj_Coefficients[1] + tmp_0[i] * obj_Coefficients[0]));
    }

    for (i = 0; i < 3; i++) {
      obj_Coefficients[i + 3] = tmp_1[i + 6] * endCondition_3[2] + (tmp_1[i + 3]
        * endCondition_3[1] + tmp_1[i] * endCondition_3[0]);
    }
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::FrenetSampler_generateTrajector(const
  nav_algs_internal_FrenetSampl_T *obj, const real_T initFrenetStates[6],
  emxArray_s_fhzYLGPfn7BCotWpMI_T *combinedTrajectories)
{
  emxArray_c_nav_algs_internal__T *longitudinalTrajectories;
  emxArray_c_nav_algs_internal__T *lateralTrajectories;
  emxArray_real_T_Planner_T *lateralPairs;
  emxArray_real_T_Planner_T *x;
  emxArray_real_T_Planner_T *n;
  emxArray_real_T_Planner_T *y;
  emxArray_real_T_Planner_T *x_0;
  emxInit_c_nav_algs_internal_Qui(&longitudinalTrajectories, 1);
  emxInit_c_nav_algs_internal_Qui(&lateralTrajectories, 1);
  Planner_B.numlongitudinalTrajectories = static_cast<real_T>
    (obj->TerminalStates.Longitudinal->size[1]) * static_cast<real_T>
    (obj->TerminalStates.Time->size[1]);
  Planner_B.numLateralStates = obj->TerminalStates.Lateral->size[1];
  Planner_B.c_numIntermediateLateralTraject = static_cast<real_T>
    (obj->NumSegments - 1.0 > 0.0) * (static_cast<real_T>
    (obj->TerminalStates.Lateral->size[1]) * static_cast<real_T>
    (obj->TerminalStates.Lateral->size[1])) + static_cast<real_T>
    (obj->TerminalStates.Lateral->size[1]);
  Planner_repmat_jlc(Planner_B.numlongitudinalTrajectories,
                     longitudinalTrajectories);
  Planner_repmat_jlc(Planner_B.c_numIntermediateLateralTraject *
                     Planner_B.numlongitudinalTrajectories, lateralTrajectories);
  Planner_B.nx = 0;
  while (Planner_B.nx <= obj->TerminalStates.Longitudinal->size[1] - 1) {
    if (0 <= obj->TerminalStates.Time->size[1] - 1) {
      Planner_B.obj[0] = obj->TerminalStates.Longitudinal->data[Planner_B.nx] +
        initFrenetStates[0];
      Planner_B.obj[1] = obj->TerminalStates.Speed;
      Planner_B.obj[2] = obj->TerminalStates.Acceleration;
    }

    Planner_B.result_idx_1 = 0;
    while (Planner_B.result_idx_1 <= obj->TerminalStates.Time->size[1] - 1) {
      QuinticQuarticTrajectory_Quinti(&initFrenetStates[0], Planner_B.obj,
        obj->TerminalStates.Time->data[Planner_B.result_idx_1],
        longitudinalTrajectories->data[static_cast<int32_T>((static_cast<real_T>
        (Planner_B.result_idx_1) + 1.0) + ((static_cast<real_T>(Planner_B.nx) +
        1.0) - 1.0) * static_cast<real_T>(obj->TerminalStates.Time->size[1])) -
        1].Coefficients, longitudinalTrajectories->data[static_cast<int32_T>((
        static_cast<real_T>(Planner_B.result_idx_1) + 1.0) +
        ((static_cast<real_T>(Planner_B.nx) + 1.0) - 1.0) * static_cast<real_T>
        (obj->TerminalStates.Time->size[1])) - 1].StartCondition,
        longitudinalTrajectories->data[static_cast<int32_T>((static_cast<real_T>
        (Planner_B.result_idx_1) + 1.0) + ((static_cast<real_T>(Planner_B.nx) +
        1.0) - 1.0) * static_cast<real_T>(obj->TerminalStates.Time->size[1])) -
        1].EndCondition, &longitudinalTrajectories->data[static_cast<int32_T>((
        static_cast<real_T>(Planner_B.result_idx_1) + 1.0) +
        ((static_cast<real_T>(Planner_B.nx) + 1.0) - 1.0) * static_cast<real_T>
        (obj->TerminalStates.Time->size[1])) - 1].Variable);
      Planner_B.result_idx_1++;
    }

    Planner_B.nx++;
  }

  Planner_emxInit_real_T(&lateralPairs, 2);
  Planner_B.numLateralTrajectories = rt_powd_snf(static_cast<real_T>
    (obj->TerminalStates.Lateral->size[1]), obj->NumSegments);
  Planner_B.nx = lateralPairs->size[0] * lateralPairs->size[1];
  Planner_B.loop_ub_m = static_cast<int32_T>(Planner_B.numLateralTrajectories *
    Planner_B.numlongitudinalTrajectories);
  lateralPairs->size[0] = Planner_B.loop_ub_m;
  Planner_B.result_idx_1 = static_cast<int32_T>(obj->NumSegments);
  lateralPairs->size[1] = Planner_B.result_idx_1;
  Planne_emxEnsureCapacity_real_T(lateralPairs, Planner_B.nx);
  Planner_B.loop_ub_m = Planner_B.loop_ub_m * Planner_B.result_idx_1 - 1;
  for (Planner_B.nx = 0; Planner_B.nx <= Planner_B.loop_ub_m; Planner_B.nx++) {
    lateralPairs->data[Planner_B.nx] = 0.0;
  }

  Planner_B.longTrajIndex = 0;
  Planner_emxInit_real_T(&x, 2);
  Planner_emxInit_real_T(&n, 1);
  Planner_emxInit_real_T(&y, 2);
  while (Planner_B.longTrajIndex <= static_cast<int32_T>
         (Planner_B.numlongitudinalTrajectories) - 1) {
    Planner_B.sLength = ((((((longitudinalTrajectories->
      data[Planner_B.longTrajIndex].Coefficients[5] *
      longitudinalTrajectories->data[Planner_B.longTrajIndex].Variable +
      longitudinalTrajectories->data[Planner_B.longTrajIndex].Coefficients[4]) *
      longitudinalTrajectories->data[Planner_B.longTrajIndex].Variable +
      longitudinalTrajectories->data[Planner_B.longTrajIndex].Coefficients[3]) *
      longitudinalTrajectories->data[Planner_B.longTrajIndex].Variable +
      longitudinalTrajectories->data[Planner_B.longTrajIndex].Coefficients[2]) *
      longitudinalTrajectories->data[Planner_B.longTrajIndex].Variable +
      longitudinalTrajectories->data[Planner_B.longTrajIndex].Coefficients[1]) *
                          longitudinalTrajectories->data[Planner_B.longTrajIndex]
                          .Variable + longitudinalTrajectories->
                          data[Planner_B.longTrajIndex].Coefficients[0]) -
                         initFrenetStates[0]) / obj->NumSegments;
    if (0 <= Planner_B.numLateralStates - 1) {
      Planner_B.obj_n[1] = 0.0;
      Planner_B.obj_n[2] = 0.0;
    }

    Planner_B.nx = 0;
    while (Planner_B.nx <= Planner_B.numLateralStates - 1) {
      Planner_B.obj_n[0] = obj->TerminalStates.Lateral->data[Planner_B.nx];
      QuinticQuarticTrajectory_Quinti(&initFrenetStates[3], Planner_B.obj_n,
        Planner_B.sLength, lateralTrajectories->data[static_cast<int32_T>((
        static_cast<real_T>(Planner_B.nx) + 1.0) + ((static_cast<real_T>
        (Planner_B.longTrajIndex) + 1.0) - 1.0) *
        Planner_B.c_numIntermediateLateralTraject) - 1].Coefficients,
        lateralTrajectories->data[static_cast<int32_T>((static_cast<real_T>
        (Planner_B.nx) + 1.0) + ((static_cast<real_T>(Planner_B.longTrajIndex) +
        1.0) - 1.0) * Planner_B.c_numIntermediateLateralTraject) - 1].
        StartCondition, lateralTrajectories->data[static_cast<int32_T>((
        static_cast<real_T>(Planner_B.nx) + 1.0) + ((static_cast<real_T>
        (Planner_B.longTrajIndex) + 1.0) - 1.0) *
        Planner_B.c_numIntermediateLateralTraject) - 1].EndCondition,
        &lateralTrajectories->data[static_cast<int32_T>((static_cast<real_T>
        (Planner_B.nx) + 1.0) + ((static_cast<real_T>(Planner_B.longTrajIndex) +
        1.0) - 1.0) * Planner_B.c_numIntermediateLateralTraject) - 1].Variable);
      Planner_B.nx++;
    }

    if (Planner_B.c_numIntermediateLateralTraject != Planner_B.numLateralStates)
    {
      Planner_B.nx = 0;
      while (Planner_B.nx <= Planner_B.numLateralStates - 1) {
        if (0 <= Planner_B.numLateralStates - 1) {
          Planner_B.obj_p[0] = obj->TerminalStates.Lateral->data[Planner_B.nx];
          Planner_B.obj_p[1] = 0.0;
          Planner_B.obj_p[2] = 0.0;
          Planner_B.obj_l[1] = 0.0;
          Planner_B.obj_l[2] = 0.0;
        }

        Planner_B.c_i = 0;
        while (Planner_B.c_i <= Planner_B.numLateralStates - 1) {
          Planner_B.obj_l[0] = obj->TerminalStates.Lateral->data[Planner_B.c_i];
          QuinticQuarticTrajectory_Quinti(Planner_B.obj_p, Planner_B.obj_l,
            Planner_B.sLength, lateralTrajectories->data[static_cast<int32_T>(((
            static_cast<real_T>(Planner_B.nx) + 1.0) * static_cast<real_T>
            (Planner_B.numLateralStates) + (static_cast<real_T>(Planner_B.c_i) +
            1.0)) + ((static_cast<real_T>(Planner_B.longTrajIndex) + 1.0) - 1.0)
            * Planner_B.c_numIntermediateLateralTraject) - 1].Coefficients,
            lateralTrajectories->data[static_cast<int32_T>(((static_cast<real_T>
            (Planner_B.nx) + 1.0) * static_cast<real_T>
            (Planner_B.numLateralStates) + (static_cast<real_T>(Planner_B.c_i) +
            1.0)) + ((static_cast<real_T>(Planner_B.longTrajIndex) + 1.0) - 1.0)
            * Planner_B.c_numIntermediateLateralTraject) - 1].StartCondition,
            lateralTrajectories->data[static_cast<int32_T>(((static_cast<real_T>
            (Planner_B.nx) + 1.0) * static_cast<real_T>
            (Planner_B.numLateralStates) + (static_cast<real_T>(Planner_B.c_i) +
            1.0)) + ((static_cast<real_T>(Planner_B.longTrajIndex) + 1.0) - 1.0)
            * Planner_B.c_numIntermediateLateralTraject) - 1].EndCondition,
            &lateralTrajectories->data[static_cast<int32_T>(((static_cast<real_T>
            (Planner_B.nx) + 1.0) * static_cast<real_T>
            (Planner_B.numLateralStates) + (static_cast<real_T>(Planner_B.c_i) +
            1.0)) + ((static_cast<real_T>(Planner_B.longTrajIndex) + 1.0) - 1.0)
            * Planner_B.c_numIntermediateLateralTraject) - 1].Variable);
          Planner_B.c_i++;
        }

        Planner_B.nx++;
      }
    }

    Planner_B.c_i = 0;
    while (Planner_B.c_i <= Planner_B.result_idx_1 - 1) {
      if (static_cast<real_T>(Planner_B.c_i) + 1.0 == 1.0) {
        if (Planner_B.numLateralStates < 1) {
          y->size[0] = 1;
          y->size[1] = 0;
        } else {
          Planner_B.nx = y->size[0] * y->size[1];
          y->size[0] = 1;
          y->size[1] = Planner_B.numLateralStates;
          Planne_emxEnsureCapacity_real_T(y, Planner_B.nx);
          Planner_B.loop_ub_m = Planner_B.numLateralStates - 1;
          for (Planner_B.nx = 0; Planner_B.nx <= Planner_B.loop_ub_m;
               Planner_B.nx++) {
            y->data[Planner_B.nx] = static_cast<real_T>(Planner_B.nx) + 1.0;
          }
        }

        Planner_repmat_jlcn(y, Planner_B.numLateralTrajectories /
                            static_cast<real_T>(Planner_B.numLateralStates), x);
        Planner_B.sLength = ((static_cast<real_T>(Planner_B.longTrajIndex) + 1.0)
                             - 1.0) * Planner_B.numLateralTrajectories + 1.0;
        if (Planner_B.sLength > (static_cast<real_T>(Planner_B.longTrajIndex) +
             1.0) * Planner_B.numLateralTrajectories) {
          Planner_B.m = 1;
        } else {
          Planner_B.m = static_cast<int32_T>(Planner_B.sLength);
        }

        Planner_B.loop_ub_m = x->size[0] * x->size[1];
        Planner_B.sLength = ((static_cast<real_T>(Planner_B.longTrajIndex) + 1.0)
                             - 1.0) * Planner_B.c_numIntermediateLateralTraject;
        for (Planner_B.nx = 0; Planner_B.nx < Planner_B.loop_ub_m; Planner_B.nx
             ++) {
          lateralPairs->data[(Planner_B.m + Planner_B.nx) - 1] = x->
            data[Planner_B.nx] + Planner_B.sLength;
        }
      } else {
        Planner_B.sLength = static_cast<real_T>(Planner_B.numLateralStates) *
          static_cast<real_T>(Planner_B.numLateralStates);
        if (Planner_B.sLength < 1.0) {
          y->size[0] = 1;
          y->size[1] = 0;
        } else {
          Planner_B.nx = y->size[0] * y->size[1];
          y->size[0] = 1;
          Planner_B.loop_ub_m = static_cast<int32_T>(Planner_B.sLength - 1.0);
          y->size[1] = Planner_B.loop_ub_m + 1;
          Planne_emxEnsureCapacity_real_T(y, Planner_B.nx);
          for (Planner_B.nx = 0; Planner_B.nx <= Planner_B.loop_ub_m;
               Planner_B.nx++) {
            y->data[Planner_B.nx] = static_cast<real_T>(Planner_B.nx) + 1.0;
          }
        }

        Planner_repmat_jlcn(y, Planner_B.numLateralTrajectories / rt_powd_snf(
          static_cast<real_T>(Planner_B.numLateralStates), static_cast<real_T>
          (Planner_B.c_i) + 1.0), x);
        Planner_B.b_nx = x->size[0] * x->size[1];
        Planner_B.sLength = ((static_cast<real_T>(Planner_B.longTrajIndex) + 1.0)
                             - 1.0) * Planner_B.numLateralTrajectories + 1.0;
        if (Planner_B.sLength > (static_cast<real_T>(Planner_B.longTrajIndex) +
             1.0) * Planner_B.numLateralTrajectories) {
          Planner_B.m = 1;
        } else {
          Planner_B.m = static_cast<int32_T>(Planner_B.sLength);
        }

        Planner_B.nx = n->size[0];
        Planner_B.loop_ub_m = static_cast<int32_T>(rt_powd_snf
          (static_cast<real_T>(Planner_B.numLateralStates), (static_cast<real_T>
          (Planner_B.c_i) + 1.0) - 2.0));
        n->size[0] = Planner_B.b_nx * Planner_B.loop_ub_m;
        Planne_emxEnsureCapacity_real_T(n, Planner_B.nx);
        Planner_B.nx = 0;
        while (Planner_B.nx <= Planner_B.loop_ub_m - 1) {
          Planner_B.ibcol = Planner_B.nx * Planner_B.b_nx;
          Planner_B.b_k = 0;
          while (Planner_B.b_k <= Planner_B.b_nx - 1) {
            n->data[Planner_B.ibcol + Planner_B.b_k] = x->data[Planner_B.b_k];
            Planner_B.b_k++;
          }

          Planner_B.nx++;
        }

        Planner_B.sLength = ((static_cast<real_T>(Planner_B.longTrajIndex) + 1.0)
                             - 1.0) * Planner_B.c_numIntermediateLateralTraject;
        Planner_B.loop_ub_m = n->size[0];
        for (Planner_B.nx = 0; Planner_B.nx < Planner_B.loop_ub_m; Planner_B.nx
             ++) {
          lateralPairs->data[((Planner_B.m + Planner_B.nx) + lateralPairs->size
                              [0] * Planner_B.c_i) - 1] = (n->data[Planner_B.nx]
            + static_cast<real_T>(Planner_B.numLateralStates)) +
            Planner_B.sLength;
        }
      }

      Planner_B.c_i++;
    }

    Planner_B.longTrajIndex++;
  }

  Planner_emxFree_real_T(&n);
  if (Planner_B.numlongitudinalTrajectories < 1.0) {
    y->size[0] = 1;
    y->size[1] = 0;
  } else {
    Planner_B.nx = y->size[0] * y->size[1];
    y->size[0] = 1;
    Planner_B.loop_ub_m = static_cast<int32_T>
      (Planner_B.numlongitudinalTrajectories - 1.0);
    y->size[1] = Planner_B.loop_ub_m + 1;
    Planne_emxEnsureCapacity_real_T(y, Planner_B.nx);
    for (Planner_B.nx = 0; Planner_B.nx <= Planner_B.loop_ub_m; Planner_B.nx++)
    {
      y->data[Planner_B.nx] = static_cast<real_T>(Planner_B.nx) + 1.0;
    }
  }

  Planner_repmat_jlcn(y, Planner_B.numLateralTrajectories, x);
  Planner_B.nx = x->size[0] * x->size[1];
  Planner_emxFree_real_T(&y);
  if (Planner_B.nx != 0) {
    Planner_B.numLateralStates = Planner_B.nx;
  } else if ((lateralPairs->size[0] != 0) && (lateralPairs->size[1] != 0)) {
    Planner_B.numLateralStates = lateralPairs->size[0];
  } else {
    Planner_B.numLateralStates = 0;
    if (lateralPairs->size[0] > 0) {
      Planner_B.numLateralStates = lateralPairs->size[0];
    }
  }

  Planner_emxInit_real_T(&x_0, 2);
  if (Planner_B.numLateralStates == 0) {
    Planner_B.longTrajIndex = 1;
    Planner_B.result_idx_1 = lateralPairs->size[1];
  } else {
    Planner_B.longTrajIndex = (Planner_B.nx != 0);
    if ((lateralPairs->size[0] != 0) && (lateralPairs->size[1] != 0)) {
      Planner_B.result_idx_1 = lateralPairs->size[1];
    } else {
      Planner_B.result_idx_1 = 0;
    }
  }

  Planner_B.nx = x_0->size[0] * x_0->size[1];
  x_0->size[0] = Planner_B.numLateralStates;
  x_0->size[1] = Planner_B.longTrajIndex + Planner_B.result_idx_1;
  Planne_emxEnsureCapacity_real_T(x_0, Planner_B.nx);
  Planner_B.longTrajIndex *= Planner_B.numLateralStates;
  for (Planner_B.nx = 0; Planner_B.nx < Planner_B.longTrajIndex; Planner_B.nx++)
  {
    x_0->data[Planner_B.nx] = x->data[Planner_B.nx];
  }

  Planner_emxFree_real_T(&x);
  Planner_B.loop_ub_m = Planner_B.numLateralStates * Planner_B.result_idx_1;
  for (Planner_B.nx = 0; Planner_B.nx < Planner_B.loop_ub_m; Planner_B.nx++) {
    x_0->data[Planner_B.nx + Planner_B.longTrajIndex] = lateralPairs->
      data[Planner_B.nx];
  }

  Planner_emxFree_real_T(&lateralPairs);
  FrenetSampler_combineTrajectori(obj, longitudinalTrajectories,
    lateralTrajectories, x_0, combinedTrajectories);
  Planner_emxFree_real_T(&x_0);
  emxFree_c_nav_algs_internal_Qui(&lateralTrajectories);
  emxFree_c_nav_algs_internal_Qui(&longitudinalTrajectories);
}

void PlannerModelClass::emxFree_s_fhzYLGPfn7BCotWpMIpy4
  (emxArray_s_fhzYLGPfn7BCotWpMI_T **pEmxArray)
{
  int32_T numEl;
  int32_T i;
  if (*pEmxArray != (emxArray_s_fhzYLGPfn7BCotWpMI_T *)NULL) {
    if ((*pEmxArray)->data != (s_fhzYLGPfn7BCotWpMIpy4B_Plan_T *)NULL) {
      numEl = 1;
      for (i = 0; i < (*pEmxArray)->numDimensions; i++) {
        numEl *= (*pEmxArray)->size[i];
      }

      for (i = 0; i < numEl; i++) {
        emxFreeStruct_s_fhzYLGPfn7BCotW(&(*pEmxArray)->data[i]);
      }

      if ((*pEmxArray)->canFreeData) {
        free((*pEmxArray)->data);
      }
    }

    free((*pEmxArray)->size);
    free(*pEmxArray);
    *pEmxArray = (emxArray_s_fhzYLGPfn7BCotWpMI_T *)NULL;
  }
}

void PlannerModelClass::Planner_emxInit_int8_T(emxArray_int8_T_Planner_T
  **pEmxArray, int32_T numDimensions)
{
  emxArray_int8_T_Planner_T *emxArray;
  int32_T i;
  *pEmxArray = (emxArray_int8_T_Planner_T *)malloc(sizeof
    (emxArray_int8_T_Planner_T));
  emxArray = *pEmxArray;
  emxArray->data = (int8_T *)NULL;
  emxArray->numDimensions = numDimensions;
  emxArray->size = (int32_T *)malloc(sizeof(int32_T) * numDimensions);
  emxArray->allocatedSize = 0;
  emxArray->canFreeData = true;
  for (i = 0; i < numDimensions; i++) {
    emxArray->size[i] = 0;
  }
}

void PlannerModelClass::Planne_emxEnsureCapacity_int8_T
  (emxArray_int8_T_Planner_T *emxArray, int32_T oldNumel)
{
  int32_T newNumel;
  int32_T i;
  void *newData;
  if (oldNumel < 0) {
    oldNumel = 0;
  }

  newNumel = 1;
  for (i = 0; i < emxArray->numDimensions; i++) {
    newNumel *= emxArray->size[i];
  }

  if (newNumel > emxArray->allocatedSize) {
    i = emxArray->allocatedSize;
    if (i < 16) {
      i = 16;
    }

    while (i < newNumel) {
      if (i > 1073741823) {
        i = MAX_int32_T;
      } else {
        i <<= 1;
      }
    }

    newData = calloc(static_cast<uint32_T>(i), sizeof(int8_T));
    if (emxArray->data != NULL) {
      memcpy(newData, emxArray->data, sizeof(int8_T) * oldNumel);
      if (emxArray->canFreeData) {
        free(emxArray->data);
      }
    }

    emxArray->data = (int8_T *)newData;
    emxArray->allocatedSize = i;
    emxArray->canFreeData = true;
  }
}

void PlannerModelClass::Plan_emxInitStruct_cell_wrap_40(cell_wrap_40_Planner_T
  *pStruct)
{
  Planner_emxInit_real_T(&pStruct->f1, 1);
}

void PlannerModelClass::Plan_emxInitMatrix_cell_wrap_40(cell_wrap_40_Planner_T
  pMatrix[2])
{
  Plan_emxInitStruct_cell_wrap_40(&pMatrix[0]);
  Plan_emxInitStruct_cell_wrap_40(&pMatrix[1]);
}

void PlannerModelClass::Plan_emxFreeStruct_cell_wrap_40(cell_wrap_40_Planner_T
  *pStruct)
{
  Planner_emxFree_real_T(&pStruct->f1);
}

void PlannerModelClass::Plan_emxFreeMatrix_cell_wrap_40(cell_wrap_40_Planner_T
  pMatrix[2])
{
  Plan_emxFreeStruct_cell_wrap_40(&pMatrix[0]);
  Plan_emxFreeStruct_cell_wrap_40(&pMatrix[1]);
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::validatorOccupancyMap_checkMapO(const
  validatorOccupancyMap_Planner_T *obj, const emxArray_real_T_Planner_T *stateXY,
  emxArray_boolean_T_Planner_T *validPos)
{
  emxArray_real_T_Planner_T *gridInd;
  emxArray_boolean_T_Planner_T *originIdx;
  emxArray_real_T_Planner_T *linIdx;
  emxArray_boolean_T_Planner_T *b;
  emxArray_int32_T_Planner_T *e;
  emxArray_int32_T_Planner_T *f;
  real_T b_b;
  emxArray_real_T_Planner_T *y;
  boolean_T b_y[2];
  boolean_T c_y;
  int32_T nx;
  int32_T b_nx;
  emxArray_real_T_Planner_T *obj_0;
  int32_T loop_ub;
  boolean_T exitg1;
  b_nx = stateXY->size[0];
  nx = validPos->size[0];
  validPos->size[0] = b_nx;
  Pla_emxEnsureCapacity_boolean_T(validPos, nx);
  for (nx = 0; nx < b_nx; nx++) {
    validPos->data[nx] = ((stateXY->data[nx] >= obj->MapBounds[0]) &&
                          (stateXY->data[nx] <= obj->MapBounds[2]) &&
                          (stateXY->data[nx + stateXY->size[0]] >=
      obj->MapBounds[1]) && (stateXY->data[nx + stateXY->size[0]] <=
      obj->MapBounds[3]));
  }

  Planner_emxInit_real_T(&gridInd, 2);
  b_b = obj->Map->Resolution;
  b_nx = stateXY->size[0];
  loop_ub = stateXY->size[0];
  nx = gridInd->size[0] * gridInd->size[1];
  gridInd->size[0] = b_nx;
  gridInd->size[1] = 2;
  Planne_emxEnsureCapacity_real_T(gridInd, nx);
  for (nx = 0; nx < b_nx; nx++) {
    gridInd->data[nx] = (stateXY->data[nx + stateXY->size[0]] + -obj->MapBounds
                         [1]) * b_b;
  }

  for (nx = 0; nx < loop_ub; nx++) {
    gridInd->data[nx + gridInd->size[0]] = (-obj->MapBounds[0] + stateXY->
      data[nx]) * b_b;
  }

  nx = gridInd->size[0] << 1;
  for (b_nx = 0; b_nx < nx; b_nx++) {
    gridInd->data[b_nx] = ceil(gridInd->data[b_nx]);
  }

  Planner_emxInit_real_T(&y, 2);
  b_nx = gridInd->size[0] << 1;
  nx = y->size[0] * y->size[1];
  y->size[0] = gridInd->size[0];
  y->size[1] = 2;
  Planne_emxEnsureCapacity_real_T(y, nx);
  for (nx = 0; nx < b_nx; nx++) {
    y->data[nx] = fabs(gridInd->data[nx]);
  }

  Planner_emxInit_boolean_T(&originIdx, 2);
  nx = originIdx->size[0] * originIdx->size[1];
  originIdx->size[0] = y->size[0];
  originIdx->size[1] = 2;
  Pla_emxEnsureCapacity_boolean_T(originIdx, nx);
  b_nx = y->size[0] * y->size[1] - 1;
  for (nx = 0; nx <= b_nx; nx++) {
    originIdx->data[nx] = (y->data[nx] < 2.2204460492503131E-16);
  }

  Planner_emxFree_real_T(&y);
  b_y[0] = false;
  b_y[1] = false;
  nx = 1;
  b_nx = originIdx->size[0] + 1;
  exitg1 = false;
  while ((!exitg1) && (nx <= b_nx - 1)) {
    if (!originIdx->data[nx - 1]) {
      nx++;
    } else {
      b_y[0] = true;
      exitg1 = true;
    }
  }

  nx = b_nx;
  b_nx += originIdx->size[0];
  exitg1 = false;
  while ((!exitg1) && (nx <= b_nx - 1)) {
    if (!originIdx->data[nx - 1]) {
      nx++;
    } else {
      b_y[1] = true;
      exitg1 = true;
    }
  }

  c_y = false;
  nx = 0;
  exitg1 = false;
  while ((!exitg1) && (nx < 2)) {
    if (!b_y[nx]) {
      nx++;
    } else {
      c_y = true;
      exitg1 = true;
    }
  }

  if (c_y) {
    b_nx = (originIdx->size[0] << 1) - 1;
    loop_ub = 0;
    for (nx = 0; nx <= b_nx; nx++) {
      if (originIdx->data[nx]) {
        loop_ub++;
      }
    }

    Planner_emxInit_int32_T(&e, 1);
    nx = e->size[0];
    e->size[0] = loop_ub;
    Plann_emxEnsureCapacity_int32_T(e, nx);
    nx = 0;
    for (loop_ub = 0; loop_ub <= b_nx; loop_ub++) {
      if (originIdx->data[loop_ub]) {
        e->data[nx] = loop_ub + 1;
        nx++;
      }
    }

    nx = e->size[0];
    b_nx = nx - 1;
    for (nx = 0; nx <= b_nx; nx++) {
      gridInd->data[e->data[nx] - 1] = 1.0;
    }

    Planner_emxFree_int32_T(&e);
  }

  Planner_emxFree_boolean_T(&originIdx);
  Planner_emxInit_real_T(&obj_0, 1);
  b_b = obj->Map->GridSize[0] + 1.0;
  b_nx = gridInd->size[0] - 1;
  nx = obj_0->size[0];
  obj_0->size[0] = b_nx + 1;
  Planne_emxEnsureCapacity_real_T(obj_0, nx);
  for (nx = 0; nx <= b_nx; nx++) {
    obj_0->data[nx] = b_b - gridInd->data[nx];
  }

  b_nx = obj_0->size[0];
  for (nx = 0; nx < b_nx; nx++) {
    gridInd->data[nx] = obj_0->data[nx];
  }

  Planner_emxFree_real_T(&obj_0);
  Planner_emxInit_real_T(&linIdx, 1);
  b_b = obj->Map->Buffer.Index->Size[0];
  b_nx = gridInd->size[0];
  nx = linIdx->size[0];
  linIdx->size[0] = b_nx;
  Planne_emxEnsureCapacity_real_T(linIdx, nx);
  for (nx = 0; nx < b_nx; nx++) {
    linIdx->data[nx] = (gridInd->data[nx + gridInd->size[0]] - 1.0) * b_b +
      gridInd->data[nx];
  }

  Planner_emxFree_real_T(&gridInd);
  c_y = true;
  nx = 1;
  exitg1 = false;
  while ((!exitg1) && (nx <= validPos->size[0])) {
    if (!validPos->data[nx - 1]) {
      c_y = false;
      exitg1 = true;
    } else {
      nx++;
    }
  }

  if (c_y) {
    nx = validPos->size[0];
    validPos->size[0] = linIdx->size[0];
    Pla_emxEnsureCapacity_boolean_T(validPos, nx);
    b_nx = linIdx->size[0];
    for (nx = 0; nx < b_nx; nx++) {
      validPos->data[nx] = !obj->ValidMatrix->data[static_cast<int32_T>
        (linIdx->data[nx]) - 1];
    }
  } else {
    b_nx = validPos->size[0] - 1;
    loop_ub = 0;
    for (nx = 0; nx <= b_nx; nx++) {
      if (validPos->data[nx]) {
        loop_ub++;
      }
    }

    Planner_emxInit_int32_T(&f, 1);
    nx = f->size[0];
    f->size[0] = loop_ub;
    Plann_emxEnsureCapacity_int32_T(f, nx);
    nx = 0;
    for (loop_ub = 0; loop_ub <= b_nx; loop_ub++) {
      if (validPos->data[loop_ub]) {
        f->data[nx] = loop_ub + 1;
        nx++;
      }
    }

    Planner_emxInit_boolean_T(&b, 1);
    nx = b->size[0];
    b->size[0] = f->size[0];
    Pla_emxEnsureCapacity_boolean_T(b, nx);
    b_nx = f->size[0];
    for (nx = 0; nx < b_nx; nx++) {
      b->data[nx] = !obj->ValidMatrix->data[static_cast<int32_T>(linIdx->data
        [f->data[nx] - 1]) - 1];
    }

    Planner_emxFree_int32_T(&f);
    nx = validPos->size[0];
    b_nx = 0;
    for (loop_ub = 0; loop_ub < nx; loop_ub++) {
      if (validPos->data[loop_ub]) {
        validPos->data[loop_ub] = b->data[b_nx];
        b_nx++;
      }
    }

    Planner_emxFree_boolean_T(&b);
  }

  Planner_emxFree_real_T(&linIdx);
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::validatorOccupancyMap_isState_p
  (validatorOccupancyMap_Planner_T *obj, const emxArray_real_T_Planner_T *state,
   emxArray_boolean_T_Planner_T *isValid)
{
  binaryOccupancyMap_Planner_T *b_obj;
  emxArray_real_T_Planner_T *varargin_1;
  emxArray_real_T_Planner_T *localXY;
  emxArray_boolean_T_Planner_T *b;
  emxArray_boolean_T_Planner_T *c;
  emxArray_int32_T_Planner_T *d;
  emxArray_boolean_T_Planner_T *originIdx;
  emxArray_int32_T_Planner_T *e;
  int32_T b_trueCount;
  emxArray_real_T_Planner_T *b_varargin_1;
  emxArray_real_T_Planner_T *varargin_2;
  emxArray_real_T_Planner_T *y;
  cell_wrap_40_Planner_T reshapes[2];
  int32_T nx;
  int32_T b_nx;
  emxArray_boolean_T_Planner_T *f;
  emxArray_real_T_Planner_T *state_0;
  real_T b_obj_0;
  emxArray_real_T_Planner_T *b_obj_1;
  emxArray_boolean_T_Planner_T *b_0;
  emxArray_real_T_Planner_T *localXY_0;
  emxArray_boolean_T_Planner_T originIdx_0;
  real_T xyInd_idx_0;
  real_T xyInd_idx_1;
  real_T ylims_idx_1;
  real_T xlimit_idx_0;
  real_T ylimit_idx_0;
  int32_T outsize_idx_0;
  xyInd_idx_0 = obj->XYIndices[0];
  xyInd_idx_1 = obj->XYIndices[1];
  if (obj->SkipStateValidation) {
    Planner_emxInit_real_T(&state_0, 2);
    outsize_idx_0 = state->size[0];
    nx = state_0->size[0] * state_0->size[1];
    state_0->size[0] = outsize_idx_0;
    state_0->size[1] = 2;
    Planne_emxEnsureCapacity_real_T(state_0, nx);
    for (nx = 0; nx < outsize_idx_0; nx++) {
      state_0->data[nx] = state->data[(static_cast<int32_T>(xyInd_idx_0) - 1) *
        state->size[0] + nx];
    }

    for (nx = 0; nx < outsize_idx_0; nx++) {
      state_0->data[nx + state_0->size[0]] = state->data[(static_cast<int32_T>
        (xyInd_idx_1) - 1) * state->size[0] + nx];
    }

    validatorOccupancyMap_checkMapO(obj, state_0, isValid);
    Planner_emxFree_real_T(&state_0);
  } else {
    Planner_emxInit_real_T(&varargin_1, 2);
    b_obj = obj->Map;
    outsize_idx_0 = state->size[0];
    nx = varargin_1->size[0] * varargin_1->size[1];
    varargin_1->size[0] = outsize_idx_0;
    varargin_1->size[1] = 2;
    Planne_emxEnsureCapacity_real_T(varargin_1, nx);
    for (nx = 0; nx < outsize_idx_0; nx++) {
      varargin_1->data[nx] = state->data[(static_cast<int32_T>(xyInd_idx_0) - 1)
        * state->size[0] + nx];
    }

    for (nx = 0; nx < outsize_idx_0; nx++) {
      varargin_1->data[nx + varargin_1->size[0]] = state->data
        [(static_cast<int32_T>(xyInd_idx_1) - 1) * state->size[0] + nx];
    }

    Planner_emxInit_real_T(&b_varargin_1, 1);
    xyInd_idx_0 = b_obj->LocalOriginInWorld[0] + b_obj->GridOriginInLocal[0];
    xyInd_idx_1 = b_obj->GridSize[1] / b_obj->Resolution + xyInd_idx_0;
    b_obj_0 = b_obj->LocalOriginInWorld[1] + b_obj->GridOriginInLocal[1];
    ylims_idx_1 = b_obj->GridSize[0] / b_obj->Resolution + b_obj_0;
    xlimit_idx_0 = b_obj->LocalOriginInWorld[0];
    outsize_idx_0 = state->size[0];
    nx = b_varargin_1->size[0];
    b_varargin_1->size[0] = outsize_idx_0;
    Planne_emxEnsureCapacity_real_T(b_varargin_1, nx);
    for (nx = 0; nx < outsize_idx_0; nx++) {
      b_varargin_1->data[nx] = varargin_1->data[nx] - xlimit_idx_0;
    }

    Planner_emxInit_real_T(&varargin_2, 1);
    xlimit_idx_0 = b_obj->LocalOriginInWorld[1];
    outsize_idx_0 = state->size[0];
    nx = varargin_2->size[0];
    varargin_2->size[0] = outsize_idx_0;
    Planne_emxEnsureCapacity_real_T(varargin_2, nx);
    for (nx = 0; nx < outsize_idx_0; nx++) {
      varargin_2->data[nx] = varargin_1->data[nx + varargin_1->size[0]] -
        xlimit_idx_0;
    }

    Planner_emxInit_real_T(&localXY, 2);
    nx = localXY->size[0] * localXY->size[1];
    localXY->size[0] = b_varargin_1->size[0];
    localXY->size[1] = 2;
    Planne_emxEnsureCapacity_real_T(localXY, nx);
    outsize_idx_0 = b_varargin_1->size[0];
    for (nx = 0; nx < outsize_idx_0; nx++) {
      localXY->data[nx] = b_varargin_1->data[nx];
    }

    outsize_idx_0 = varargin_2->size[0];
    for (nx = 0; nx < outsize_idx_0; nx++) {
      localXY->data[nx + b_varargin_1->size[0]] = varargin_2->data[nx];
    }

    Plan_emxInitMatrix_cell_wrap_40(reshapes);
    xlimit_idx_0 = b_obj->GridOriginInLocal[0];
    ylimit_idx_0 = b_obj->GridOriginInLocal[1];
    outsize_idx_0 = localXY->size[0];
    nx = reshapes[0].f1->size[0];
    reshapes[0].f1->size[0] = outsize_idx_0;
    Planne_emxEnsureCapacity_real_T(reshapes[0].f1, nx);
    for (nx = 0; nx < outsize_idx_0; nx++) {
      reshapes[0].f1->data[nx] = localXY->data[nx + localXY->size[0]] +
        -ylimit_idx_0;
    }

    outsize_idx_0 = localXY->size[0];
    nx = reshapes[1].f1->size[0];
    reshapes[1].f1->size[0] = outsize_idx_0;
    Planne_emxEnsureCapacity_real_T(reshapes[1].f1, nx);
    for (nx = 0; nx < outsize_idx_0; nx++) {
      reshapes[1].f1->data[nx] = -xlimit_idx_0 + localXY->data[nx];
    }

    xlimit_idx_0 = b_obj->Resolution;
    nx = localXY->size[0] * localXY->size[1];
    localXY->size[0] = reshapes[0].f1->size[0];
    localXY->size[1] = 2;
    Planne_emxEnsureCapacity_real_T(localXY, nx);
    outsize_idx_0 = reshapes[0].f1->size[0];
    for (nx = 0; nx < outsize_idx_0; nx++) {
      localXY->data[nx] = reshapes[0].f1->data[nx] * xlimit_idx_0;
    }

    outsize_idx_0 = reshapes[1].f1->size[0];
    for (nx = 0; nx < outsize_idx_0; nx++) {
      localXY->data[nx + reshapes[0].f1->size[0]] = reshapes[1].f1->data[nx] *
        xlimit_idx_0;
    }

    Plan_emxFreeMatrix_cell_wrap_40(reshapes);
    nx = localXY->size[0] << 1;
    for (b_nx = 0; b_nx < nx; b_nx++) {
      localXY->data[b_nx] = ceil(localXY->data[b_nx]);
    }

    Planner_emxInit_real_T(&y, 2);
    b_nx = localXY->size[0] << 1;
    nx = y->size[0] * y->size[1];
    y->size[0] = localXY->size[0];
    y->size[1] = 2;
    Planne_emxEnsureCapacity_real_T(y, nx);
    for (nx = 0; nx < b_nx; nx++) {
      y->data[nx] = fabs(localXY->data[nx]);
    }

    Planner_emxInit_boolean_T(&originIdx, 2);
    nx = originIdx->size[0] * originIdx->size[1];
    originIdx->size[0] = y->size[0];
    originIdx->size[1] = 2;
    Pla_emxEnsureCapacity_boolean_T(originIdx, nx);
    outsize_idx_0 = y->size[0] * y->size[1] - 1;
    for (nx = 0; nx <= outsize_idx_0; nx++) {
      originIdx->data[nx] = (y->data[nx] < 2.2204460492503131E-16);
    }

    Planner_emxFree_real_T(&y);
    originIdx_0 = *originIdx;
    b_nx = originIdx->size[0] << 1;
    originIdx_0.size = &b_nx;
    originIdx_0.numDimensions = 1;
    if (Planner_any(&originIdx_0)) {
      outsize_idx_0 = (originIdx->size[0] << 1) - 1;
      b_trueCount = 0;
      for (nx = 0; nx <= outsize_idx_0; nx++) {
        if (originIdx->data[nx]) {
          b_trueCount++;
        }
      }

      Planner_emxInit_int32_T(&e, 1);
      nx = e->size[0];
      e->size[0] = b_trueCount;
      Plann_emxEnsureCapacity_int32_T(e, nx);
      nx = 0;
      for (b_trueCount = 0; b_trueCount <= outsize_idx_0; b_trueCount++) {
        if (originIdx->data[b_trueCount]) {
          e->data[nx] = b_trueCount + 1;
          nx++;
        }
      }

      nx = e->size[0];
      outsize_idx_0 = nx - 1;
      for (nx = 0; nx <= outsize_idx_0; nx++) {
        localXY->data[e->data[nx] - 1] = 1.0;
      }

      Planner_emxFree_int32_T(&e);
    }

    Planner_emxFree_boolean_T(&originIdx);
    Planner_emxInit_real_T(&b_obj_1, 1);
    xlimit_idx_0 = b_obj->GridSize[0] + 1.0;
    outsize_idx_0 = localXY->size[0] - 1;
    nx = b_obj_1->size[0];
    b_obj_1->size[0] = outsize_idx_0 + 1;
    Planne_emxEnsureCapacity_real_T(b_obj_1, nx);
    for (nx = 0; nx <= outsize_idx_0; nx++) {
      b_obj_1->data[nx] = xlimit_idx_0 - localXY->data[nx];
    }

    outsize_idx_0 = b_obj_1->size[0];
    for (nx = 0; nx < outsize_idx_0; nx++) {
      localXY->data[nx] = b_obj_1->data[nx];
    }

    Planner_emxFree_real_T(&b_obj_1);
    Planner_emxInit_boolean_T(&b, 1);
    xlimit_idx_0 = b_obj->GridSize[0] + 1.0;
    outsize_idx_0 = localXY->size[0];
    nx = b->size[0];
    b->size[0] = outsize_idx_0;
    Pla_emxEnsureCapacity_boolean_T(b, nx);
    for (nx = 0; nx < outsize_idx_0; nx++) {
      b->data[nx] = (localXY->data[nx] < xlimit_idx_0);
    }

    outsize_idx_0 = localXY->size[0];
    nx = b->size[0];
    b->size[0] = outsize_idx_0;
    Pla_emxEnsureCapacity_boolean_T(b, nx);
    for (nx = 0; nx < outsize_idx_0; nx++) {
      b->data[nx] = ((localXY->data[nx] > 0.0) && b->data[nx] && (localXY->
        data[nx + localXY->size[0]] > 0.0));
    }

    Planner_emxInit_boolean_T(&c, 1);
    xlimit_idx_0 = b_obj->GridSize[1] + 1.0;
    outsize_idx_0 = localXY->size[0];
    nx = c->size[0];
    c->size[0] = outsize_idx_0;
    Pla_emxEnsureCapacity_boolean_T(c, nx);
    for (nx = 0; nx < outsize_idx_0; nx++) {
      c->data[nx] = (localXY->data[nx + localXY->size[0]] < xlimit_idx_0);
    }

    outsize_idx_0 = localXY->size[0];
    nx = b_varargin_1->size[0];
    b_varargin_1->size[0] = outsize_idx_0;
    Planne_emxEnsureCapacity_real_T(b_varargin_1, nx);
    for (nx = 0; nx < outsize_idx_0; nx++) {
      b_varargin_1->data[nx] = -1.0;
    }

    Planner_emxInit_boolean_T(&b_0, 1);
    nx = b_0->size[0];
    b_0->size[0] = b->size[0];
    Pla_emxEnsureCapacity_boolean_T(b_0, nx);
    outsize_idx_0 = b->size[0];
    for (nx = 0; nx < outsize_idx_0; nx++) {
      b_0->data[nx] = (b->data[nx] && c->data[nx]);
    }

    if (Planner_any(b_0)) {
      outsize_idx_0 = b->size[0] - 1;
      b_trueCount = 0;
      for (nx = 0; nx <= outsize_idx_0; nx++) {
        if (b->data[nx] && c->data[nx]) {
          b_trueCount++;
        }
      }

      Planner_emxInit_int32_T(&d, 1);
      nx = d->size[0];
      d->size[0] = b_trueCount;
      Plann_emxEnsureCapacity_int32_T(d, nx);
      nx = 0;
      for (b_trueCount = 0; b_trueCount <= outsize_idx_0; b_trueCount++) {
        if (b->data[b_trueCount] && c->data[b_trueCount]) {
          d->data[nx] = b_trueCount + 1;
          nx++;
        }
      }

      Planner_emxInit_real_T(&localXY_0, 2);
      nx = localXY_0->size[0] * localXY_0->size[1];
      localXY_0->size[0] = d->size[0];
      localXY_0->size[1] = 2;
      Planne_emxEnsureCapacity_real_T(localXY_0, nx);
      outsize_idx_0 = d->size[0];
      for (nx = 0; nx < outsize_idx_0; nx++) {
        localXY_0->data[nx] = localXY->data[d->data[nx] - 1];
      }

      outsize_idx_0 = d->size[0];
      for (nx = 0; nx < outsize_idx_0; nx++) {
        localXY_0->data[nx + localXY_0->size[0]] = localXY->data[(d->data[nx] +
          localXY->size[0]) - 1];
      }

      Planner_emxFree_int32_T(&d);
      Planner_emxInit_boolean_T(&f, 1);
      CircularBuffer_getValueAtIndice(&b_obj->Buffer, localXY_0, f);
      nx = varargin_2->size[0];
      varargin_2->size[0] = f->size[0];
      Planne_emxEnsureCapacity_real_T(varargin_2, nx);
      outsize_idx_0 = f->size[0];
      Planner_emxFree_real_T(&localXY_0);
      for (nx = 0; nx < outsize_idx_0; nx++) {
        varargin_2->data[nx] = f->data[nx];
      }

      Planner_emxFree_boolean_T(&f);
      nx = 0;
      for (b_nx = 0; b_nx < b->size[0]; b_nx++) {
        if (b->data[b_nx] && c->data[b_nx]) {
          b_varargin_1->data[b_nx] = varargin_2->data[nx];
          nx++;
        }
      }
    }

    Planner_emxFree_boolean_T(&b_0);
    Planner_emxFree_real_T(&varargin_2);
    Planner_emxFree_boolean_T(&c);
    Planner_emxFree_boolean_T(&b);
    Planner_emxFree_real_T(&localXY);
    outsize_idx_0 = state->size[0];
    nx = isValid->size[0];
    isValid->size[0] = outsize_idx_0;
    Pla_emxEnsureCapacity_boolean_T(isValid, nx);
    for (nx = 0; nx < outsize_idx_0; nx++) {
      isValid->data[nx] = ((varargin_1->data[nx] >= xyInd_idx_0) &&
                           (varargin_1->data[nx] <= xyInd_idx_1) &&
                           (varargin_1->data[nx + varargin_1->size[0]] >=
                            b_obj_0) && (varargin_1->data[nx + varargin_1->size
        [0]] <= ylims_idx_1) && (!(b_varargin_1->data[nx] != 0.0)));
    }

    Planner_emxFree_real_T(&b_varargin_1);
    Planner_emxFree_real_T(&varargin_1);
  }
}

void PlannerModelClass::Planner_emxFree_int8_T(emxArray_int8_T_Planner_T
  **pEmxArray)
{
  if (*pEmxArray != (emxArray_int8_T_Planner_T *)NULL) {
    if (((*pEmxArray)->data != (int8_T *)NULL) && (*pEmxArray)->canFreeData) {
      free((*pEmxArray)->data);
    }

    free((*pEmxArray)->size);
    free(*pEmxArray);
    *pEmxArray = (emxArray_int8_T_Planner_T *)NULL;
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Pl_trajectoryOptimalFrenet_plan
  (trajectoryOptimalFrenet_Plann_T *obj, const real_T startState[6],
   emxArray_real_T_Planner_T *trajectory, real_T *b_index, real_T *cost, real_T *
   exitFlag)
{
  emxArray_real_T_Planner_T *costs;
  emxArray_int8_T_Planner_T *feasibilityConditions;
  emxArray_boolean_T_Planner_T *isValid;
  emxArray_s_fhzYLGPfn7BCotWpMI_T *b;
  emxArray_int32_T_Planner_T *iidx;
  c_nav_algs_internal_FrenetRef_T *b_obj;
  emxArray_real_T_Planner_T *trajectory_0;
  emxArray_boolean_T_Planner_T *isValid_0;
  boolean_T exitg1;
  boolean_T exitg2;
  FrenetReferencePath_getCloses_l(obj->ReferencePathObject, startState[0],
    Planner_B.refPathPoint);
  b_obj = obj->ReferencePathObject;
  FrenetReferencePath_getCloses_l(b_obj, startState[0], Planner_B.refPathPoint);
  Planner_B.refTheta = Planner_B.refPathPoint[2];
  Planner_wrapToPi(&Planner_B.refTheta);
  Planner_B.oneMinusKappaRefL = 1.0 - Planner_B.refPathPoint[3] * startState[3];
  Planner_B.deltaTheta = rt_atan2d_snf(startState[4],
    Planner_B.oneMinusKappaRefL);
  Planner_B.cosDeltaTheta = cos(Planner_B.deltaTheta);
  Planner_B.kappaRefLPrime = Planner_B.refPathPoint[4] * startState[3] +
    Planner_B.refPathPoint[3] * startState[4];
  Planner_B.kappa_b = ((startState[4] / Planner_B.oneMinusKappaRefL *
                        Planner_B.kappaRefLPrime + startState[5]) *
                       (Planner_B.cosDeltaTheta * Planner_B.cosDeltaTheta) /
                       Planner_B.oneMinusKappaRefL + Planner_B.refPathPoint[3]) *
    Planner_B.cosDeltaTheta / Planner_B.oneMinusKappaRefL;
  Planner_B.deltaTheta = (Planner_B.deltaTheta + Planner_B.refTheta) +
    6.2831853071795862;
  Planner_wrapToPi(&Planner_B.deltaTheta);
  Planner_B.b_x_f[0] = (Planner_B.refPathPoint[0] - sin(Planner_B.refTheta) *
                        startState[3]) * 1.0E+8;
  Planner_B.b_x_f[1] = (cos(Planner_B.refTheta) * startState[3] +
                        Planner_B.refPathPoint[1]) * 1.0E+8;
  Planner_B.b_x_f[2] = Planner_B.deltaTheta * 1.0E+8;
  Planner_B.b_x_f[3] = Planner_B.kappa_b * 1.0E+8;
  Planner_B.refTheta = Planner_B.oneMinusKappaRefL / Planner_B.cosDeltaTheta;
  Planner_B.b_x_f[4] = Planner_B.refTheta * startState[1] * 1.0E+8;
  Planner_B.b_x_f[5] = (((Planner_B.refTheta * Planner_B.kappa_b -
    Planner_B.refPathPoint[3]) * startState[4] - Planner_B.kappaRefLPrime) *
                        (startState[1] * startState[1] / Planner_B.cosDeltaTheta)
                        + startState[2] * Planner_B.oneMinusKappaRefL /
                        Planner_B.cosDeltaTheta) * 1.0E+8;
  for (Planner_B.c_k = 0; Planner_B.c_k < 6; Planner_B.c_k++) {
    Planner_B.b_x_f[Planner_B.c_k] = rt_roundd_snf(Planner_B.b_x_f[Planner_B.c_k]);
  }

  obj->BestTrajectoryIndex = (rtNaN);
  obj->BestTrajectoryCost = (rtInf);
  for (Planner_B.c_k = 0; Planner_B.c_k < 6; Planner_B.c_k++) {
    Planner_B.b_x[Planner_B.c_k] = Planner_B.b_x_f[Planner_B.c_k] / 1.0E+8;
  }

  emxInit_s_fhzYLGPfn7BCotWpMIpy4(&b, 1);
  Planner_B.b_x[6] = 0.0;
  validatorOccupancyMap_isStateVa(obj->StateValidator, &Planner_B.b_x[0]);
  FrenetSampler_generateTrajector(obj->SamplerObject, startState, b);
  Planner_B.c_k = obj->TrajectoryList->size[0] * obj->TrajectoryList->size[1];
  obj->TrajectoryList->size[0] = b->size[0];
  obj->TrajectoryList->size[1] = 1;
  emxEnsureCapacity_s_fhzYLGPfn7B(obj->TrajectoryList, Planner_B.c_k);
  Planner_B.loop_ub_l = b->size[0] - 1;
  for (Planner_B.c_k = 0; Planner_B.c_k <= Planner_B.loop_ub_l; Planner_B.c_k++)
  {
    emxCopyStruct_s_fhzYLGPfn7BCotW(&obj->TrajectoryList->data[Planner_B.c_k],
      &b->data[Planner_B.c_k]);
  }

  emxFree_s_fhzYLGPfn7BCotWpMIpy4(&b);
  Planner_emxInit_real_T(&costs, 1);
  Planner_B.c_k = costs->size[0];
  costs->size[0] = obj->TrajectoryList->size[0] * obj->TrajectoryList->size[1];
  Planne_emxEnsureCapacity_real_T(costs, Planner_B.c_k);
  Planner_B.loop_ub_l = obj->TrajectoryList->size[0] * obj->TrajectoryList->
    size[1];
  for (Planner_B.c_k = 0; Planner_B.c_k < Planner_B.loop_ub_l; Planner_B.c_k++)
  {
    costs->data[Planner_B.c_k] = 0.0;
  }

  Planner_B.c_k = obj->TrajectoryList->size[0] * obj->TrajectoryList->size[1];
  Planner_B.i_o = 0;
  while (Planner_B.i_o <= Planner_B.c_k - 1) {
    costs->data[Planner_B.i_o] = obj->TrajectoryList->data[Planner_B.i_o].Cost;
    Planner_B.i_o++;
  }

  Planner_emxInit_int8_T(&feasibilityConditions, 2);
  Planner_emxInit_int32_T(&iidx, 1);
  Planner_sort_h(costs, iidx);
  Planner_B.c_k = obj->TrajectoryList->size[0];
  Planner_B.i_o = obj->TrajectoryList->size[1];
  if ((Planner_B.c_k == 0) || (Planner_B.i_o == 0)) {
    Planner_B.i_o = 0;
  } else {
    if (Planner_B.c_k > Planner_B.i_o) {
      Planner_B.i_o = Planner_B.c_k;
    }
  }

  Planner_B.c_k = feasibilityConditions->size[0] * feasibilityConditions->size[1];
  feasibilityConditions->size[0] = Planner_B.i_o;
  feasibilityConditions->size[1] = 4;
  Planne_emxEnsureCapacity_int8_T(feasibilityConditions, Planner_B.c_k);
  Planner_B.loop_ub_l = (Planner_B.i_o << 2) - 1;
  for (Planner_B.c_k = 0; Planner_B.c_k <= Planner_B.loop_ub_l; Planner_B.c_k++)
  {
    feasibilityConditions->data[Planner_B.c_k] = 1;
  }

  for (Planner_B.c_k = 0; Planner_B.c_k < Planner_B.i_o; Planner_B.c_k++) {
    feasibilityConditions->data[Planner_B.c_k + feasibilityConditions->size[0] *
      3] = -1;
  }

  Planner_B.c_k = obj->TrajectoryList->size[0];
  Planner_B.i_o = obj->TrajectoryList->size[1];
  if ((Planner_B.c_k == 0) || (Planner_B.i_o == 0)) {
    Planner_B.i_o = 0;
  } else {
    if (Planner_B.c_k > Planner_B.i_o) {
      Planner_B.i_o = Planner_B.c_k;
    }
  }

  Planner_B.i_o--;
  Planner_B.j = 0;
  Planner_emxInit_boolean_T(&isValid, 1);
  while (Planner_B.j <= Planner_B.i_o) {
    Planner_B.c_k = trajectory->size[0] * trajectory->size[1];
    trajectory->size[0] = obj->TrajectoryList->data[iidx->data[Planner_B.j] - 1]
      .Trajectory->size[0];
    trajectory->size[1] = obj->TrajectoryList->data[iidx->data[Planner_B.j] - 1]
      .Trajectory->size[1];
    Planne_emxEnsureCapacity_real_T(trajectory, Planner_B.c_k);
    Planner_B.loop_ub_l = obj->TrajectoryList->data[iidx->data[Planner_B.j] - 1]
      .Trajectory->size[0] * obj->TrajectoryList->data[iidx->data[Planner_B.j] -
      1].Trajectory->size[1] - 1;
    for (Planner_B.c_k = 0; Planner_B.c_k <= Planner_B.loop_ub_l; Planner_B.c_k
         ++) {
      trajectory->data[Planner_B.c_k] = obj->TrajectoryList->data[iidx->
        data[Planner_B.j] - 1].Trajectory->data[Planner_B.c_k];
    }

    if ((trajectory->size[0] != 0) && (trajectory->size[1] != 0)) {
      Planner_B.loop_ub_l = trajectory->size[0];
      Planner_B.c_k = isValid->size[0];
      isValid->size[0] = Planner_B.loop_ub_l;
      Pla_emxEnsureCapacity_boolean_T(isValid, Planner_B.c_k);
      for (Planner_B.c_k = 0; Planner_B.c_k < Planner_B.loop_ub_l; Planner_B.c_k
           ++) {
        isValid->data[Planner_B.c_k] = (trajectory->data[(trajectory->size[0] <<
          2) + Planner_B.c_k] >= 0.0);
      }

      Planner_B.b_p_c = false;
      Planner_B.e_p = false;
      if (isValid->size[0] == trajectory->size[0]) {
        Planner_B.e_p = true;
      }

      if (Planner_B.e_p) {
        Planner_B.c_k = 0;
        exitg1 = false;
        while ((!exitg1) && (Planner_B.c_k <= trajectory->size[0] - 1)) {
          if (!isValid->data[Planner_B.c_k]) {
            Planner_B.e_p = false;
            exitg1 = true;
          } else {
            Planner_B.c_k++;
          }
        }
      }

      if (Planner_B.e_p) {
        Planner_B.b_p_c = true;
      }

      if (!Planner_B.b_p_c) {
        feasibilityConditions->data[Planner_B.j] = 0;
        obj->TrajectoryList->data[iidx->data[Planner_B.j] - 1].Cost = (rtNaN);
      }

      feasibilityConditions->data[Planner_B.j + feasibilityConditions->size[0]] =
        static_cast<int8_T>(obj->TrajectoryList->data[iidx->data[Planner_B.j] -
                            1].MaxAcceleration <=
                            obj->FeasibilityParameters.MaxAcceleration);
      feasibilityConditions->data[Planner_B.j + (feasibilityConditions->size[0] <<
        1)] = static_cast<int8_T>(obj->TrajectoryList->data[iidx->
        data[Planner_B.j] - 1].MaxCurvature <=
        obj->FeasibilityParameters.MaxCurvature);
      obj->TrajectoryList->data[iidx->data[Planner_B.j] - 1].Feasible[0] =
        feasibilityConditions->data[Planner_B.j];
      obj->TrajectoryList->data[iidx->data[Planner_B.j] - 1].Feasible[1] =
        feasibilityConditions->data[Planner_B.j + feasibilityConditions->size[0]];
      obj->TrajectoryList->data[iidx->data[Planner_B.j] - 1].Feasible[2] =
        feasibilityConditions->data[(feasibilityConditions->size[0] << 1) +
        Planner_B.j];
      obj->TrajectoryList->data[iidx->data[Planner_B.j] - 1].Feasible[3] =
        feasibilityConditions->data[feasibilityConditions->size[0] * 3 +
        Planner_B.j];
    } else {
      feasibilityConditions->data[Planner_B.j] = 0;
      feasibilityConditions->data[Planner_B.j + feasibilityConditions->size[0]] =
        0;
      feasibilityConditions->data[Planner_B.j + (feasibilityConditions->size[0] <<
        1)] = 0;
      feasibilityConditions->data[Planner_B.j + feasibilityConditions->size[0] *
        3] = -1;
    }

    Planner_B.j++;
  }

  Planner_B.c_k = obj->TrajectoryList->size[0];
  Planner_B.i_o = obj->TrajectoryList->size[1];
  if ((Planner_B.c_k == 0) || (Planner_B.i_o == 0)) {
    Planner_B.i_o = 0;
  } else {
    if (Planner_B.c_k > Planner_B.i_o) {
      Planner_B.i_o = Planner_B.c_k;
    }
  }

  Planner_B.j = Planner_B.i_o - 1;
  Planner_B.b_j = 0;
  Planner_emxInit_real_T(&trajectory_0, 2);
  Planner_emxInit_boolean_T(&isValid_0, 1);
  exitg1 = false;
  while ((!exitg1) && (Planner_B.b_j <= Planner_B.j)) {
    Planner_B.c_k = trajectory->size[0] * trajectory->size[1];
    trajectory->size[0] = obj->TrajectoryList->data[iidx->data[Planner_B.b_j] -
      1].Trajectory->size[0];
    trajectory->size[1] = obj->TrajectoryList->data[iidx->data[Planner_B.b_j] -
      1].Trajectory->size[1];
    Planne_emxEnsureCapacity_real_T(trajectory, Planner_B.c_k);
    Planner_B.loop_ub_l = obj->TrajectoryList->data[iidx->data[Planner_B.b_j] -
      1].Trajectory->size[0] * obj->TrajectoryList->data[iidx->
      data[Planner_B.b_j] - 1].Trajectory->size[1] - 1;
    for (Planner_B.c_k = 0; Planner_B.c_k <= Planner_B.loop_ub_l; Planner_B.c_k
         ++) {
      trajectory->data[Planner_B.c_k] = obj->TrajectoryList->data[iidx->
        data[Planner_B.b_j] - 1].Trajectory->data[Planner_B.c_k];
    }

    Planner_B.b_p_c = false;
    Planner_B.e_p = true;
    Planner_B.c_k = 0;
    exitg2 = false;
    while ((!exitg2) && (Planner_B.c_k < 3)) {
      if (feasibilityConditions->data[feasibilityConditions->size[0] *
          Planner_B.c_k + Planner_B.b_j] != 1) {
        Planner_B.e_p = false;
        exitg2 = true;
      } else {
        Planner_B.c_k++;
      }
    }

    if (Planner_B.e_p) {
      Planner_B.b_p_c = true;
    }

    if (Planner_B.b_p_c) {
      Planner_B.loop_ub_l = trajectory->size[0];
      Planner_B.c_k = trajectory_0->size[0] * trajectory_0->size[1];
      trajectory_0->size[0] = Planner_B.loop_ub_l;
      trajectory_0->size[1] = 3;
      Planne_emxEnsureCapacity_real_T(trajectory_0, Planner_B.c_k);
      for (Planner_B.c_k = 0; Planner_B.c_k < 3; Planner_B.c_k++) {
        for (Planner_B.i_o = 0; Planner_B.i_o < Planner_B.loop_ub_l;
             Planner_B.i_o++) {
          trajectory_0->data[Planner_B.i_o + trajectory_0->size[0] *
            Planner_B.c_k] = trajectory->data[trajectory->size[0] *
            Planner_B.c_k + Planner_B.i_o];
        }
      }

      validatorOccupancyMap_isState_p(obj->StateValidator, trajectory_0, isValid);
      Planner_B.c_k = isValid_0->size[0];
      isValid_0->size[0] = isValid->size[0];
      Pla_emxEnsureCapacity_boolean_T(isValid_0, Planner_B.c_k);
      Planner_B.loop_ub_l = isValid->size[0];
      for (Planner_B.c_k = 0; Planner_B.c_k < Planner_B.loop_ub_l; Planner_B.c_k
           ++) {
        isValid_0->data[Planner_B.c_k] = !isValid->data[Planner_B.c_k];
      }

      if (Planner_any(isValid_0)) {
        obj->TrajectoryList->data[iidx->data[Planner_B.b_j] - 1].Feasible[3] =
          0.0;
        Planner_B.b_j++;
      } else {
        obj->BestTrajectoryIndex = iidx->data[Planner_B.b_j];
        obj->BestTrajectoryCost = costs->data[Planner_B.b_j];
        obj->TrajectoryList->data[iidx->data[Planner_B.b_j] - 1].Feasible[3] =
          1.0;
        exitg1 = true;
      }
    } else {
      Planner_B.b_j++;
    }
  }

  Planner_emxFree_boolean_T(&isValid_0);
  Planner_emxFree_real_T(&trajectory_0);
  Planner_emxFree_int32_T(&iidx);
  Planner_emxFree_boolean_T(&isValid);
  Planner_emxFree_int8_T(&feasibilityConditions);
  Planner_emxFree_real_T(&costs);
  *b_index = obj->BestTrajectoryIndex;
  *cost = obj->BestTrajectoryCost;
  Planner_B.oneMinusKappaRefL = obj->BestTrajectoryIndex;
  if (rtIsInf(Planner_B.oneMinusKappaRefL) || rtIsNaN
      (Planner_B.oneMinusKappaRefL)) {
    trajectory->size[0] = 0;
    trajectory->size[1] = 0;
    Planner_B.c_k = 1;
  } else {
    Planner_B.c_k = trajectory->size[0] * trajectory->size[1];
    Planner_B.i_o = static_cast<int32_T>(*b_index) - 1;
    trajectory->size[0] = obj->TrajectoryList->data[Planner_B.i_o]
      .Trajectory->size[0];
    trajectory->size[1] = obj->TrajectoryList->data[Planner_B.i_o]
      .Trajectory->size[1];
    Planne_emxEnsureCapacity_real_T(trajectory, Planner_B.c_k);
    Planner_B.loop_ub_l = obj->TrajectoryList->data[Planner_B.i_o]
      .Trajectory->size[0] * obj->TrajectoryList->data[Planner_B.i_o].
      Trajectory->size[1] - 1;
    for (Planner_B.c_k = 0; Planner_B.c_k <= Planner_B.loop_ub_l; Planner_B.c_k
         ++) {
      trajectory->data[Planner_B.c_k] = obj->TrajectoryList->data[Planner_B.i_o]
        .Trajectory->data[Planner_B.c_k];
    }

    Planner_B.c_k = 0;
  }

  *exitFlag = Planner_B.c_k;
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_cumtrapz(const emxArray_real_T_Planner_T *x,
  const emxArray_real_T_Planner_T *y, emxArray_real_T_Planner_T *z)
{
  emxArray_real_T_Planner_T *b_x;
  int32_T vstride;
  int32_T iyz;
  real_T s;
  int32_T ix;
  real_T ylast;
  int32_T dim;
  int32_T k;
  int32_T b_k;
  int32_T loop_ub;
  Planner_emxInit_real_T(&b_x, 1);
  vstride = b_x->size[0];
  b_x->size[0] = x->size[0];
  Planne_emxEnsureCapacity_real_T(b_x, vstride);
  loop_ub = x->size[0];
  for (vstride = 0; vstride < loop_ub; vstride++) {
    b_x->data[vstride] = x->data[vstride];
  }

  dim = 2;
  if (y->size[0] != 1) {
    dim = 1;
    loop_ub = y->size[0] - 2;
  } else {
    loop_ub = -1;
  }

  for (vstride = 0; vstride <= loop_ub; vstride++) {
    b_x->data[vstride] = b_x->data[vstride + 1] - b_x->data[vstride];
  }

  vstride = z->size[0];
  z->size[0] = y->size[0];
  Planne_emxEnsureCapacity_real_T(z, vstride);
  if (y->size[0] != 0) {
    vstride = 1;
    b_k = 0;
    while (b_k <= dim - 2) {
      vstride *= y->size[0];
      b_k = 1;
    }

    dim = -1;
    for (b_k = 0; b_k < vstride; b_k++) {
      dim++;
      s = 0.0;
      ix = -1;
      iyz = dim;
      ylast = y->data[dim];
      z->data[dim] = 0.0;
      for (k = 0; k <= loop_ub; k++) {
        iyz += vstride;
        if (b_x->size[0] == 0) {
          s += (ylast + y->data[iyz]) / 2.0;
        } else {
          ix++;
          s += (ylast + y->data[iyz]) / 2.0 * b_x->data[ix];
        }

        ylast = y->data[iyz];
        z->data[iyz] = s;
      }
    }
  }

  Planner_emxFree_real_T(&b_x);
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_degenerateSpline(const emxArray_real_T_Planner_T
  *x, const emxArray_real_T_Planner_T *y, emxArray_real_T_Planner_T *pp_breaks,
  real_T pp_coefs_data[], int32_T pp_coefs_size[3])
{
  boolean_T has_endslopes;
  real_T c_data[8];
  int32_T pgend;
  emxArray_real_T_Planner_T *pp1_coefs;
  real_T d31;
  real_T d21;
  real_T d32;
  real_T dvdf1;
  int32_T cpage;
  real_T dxj;
  real_T divdifij;
  real_T dzzdx;
  int32_T loop_ub;
  int8_T szc_idx_2;
  int8_T b_szc_idx_1;
  has_endslopes = (x->size[0] + 2 == y->size[1]);
  if (x->size[0] <= 2) {
    if (has_endslopes) {
      szc_idx_2 = 4;
    } else {
      szc_idx_2 = 2;
    }
  } else {
    szc_idx_2 = 3;
  }

  cpage = szc_idx_2;
  if (x->size[0] <= 2) {
    if (has_endslopes) {
      pgend = (y->size[1] - 1) << 1;
      d31 = y->data[0];
      d21 = y->data[pgend];
      d32 = y->data[1];
      dvdf1 = y->data[pgend + 1];
      Planner_emxInit_real_T(&pp1_coefs, 3);
      cpage = (x->size[0] - 1) << 1;
      b_szc_idx_1 = static_cast<int8_T>(x->size[0] - 1);
      pgend = pp1_coefs->size[0] * pp1_coefs->size[1] * pp1_coefs->size[2];
      pp1_coefs->size[0] = 2;
      pp1_coefs->size[1] = b_szc_idx_1;
      pp1_coefs->size[2] = 4;
      Planne_emxEnsureCapacity_real_T(pp1_coefs, pgend);
      pgend = 0;
      while (pgend <= x->size[0] - 2) {
        dxj = x->data[1] - x->data[0];
        divdifij = (y->data[4] - y->data[2]) / dxj;
        dzzdx = (divdifij - d31) / dxj;
        divdifij = (d21 - divdifij) / dxj;
        pp1_coefs->data[0] = (divdifij - dzzdx) / dxj;
        pp1_coefs->data[cpage] = 2.0 * dzzdx - divdifij;
        pgend = cpage << 1;
        pp1_coefs->data[pgend] = d31;
        pp1_coefs->data[3 * cpage] = y->data[2];
        divdifij = (y->data[5] - y->data[3]) / dxj;
        dzzdx = (divdifij - d32) / dxj;
        divdifij = (dvdf1 - divdifij) / dxj;
        pp1_coefs->data[1] = (divdifij - dzzdx) / dxj;
        pp1_coefs->data[cpage + 1] = 2.0 * dzzdx - divdifij;
        pp1_coefs->data[pgend + 1] = d32;
        pp1_coefs->data[3 * cpage + 1] = y->data[3];
        pgend = 1;
      }

      cpage = szc_idx_2;
      loop_ub = szc_idx_2 << 1;
      for (pgend = 0; pgend < loop_ub; pgend++) {
        c_data[pgend] = pp1_coefs->data[pgend];
      }

      Planner_emxFree_real_T(&pp1_coefs);
    } else {
      d31 = x->data[1] - x->data[0];
      c_data[0] = (y->data[2] - y->data[0]) / d31;
      c_data[2] = y->data[0];
      c_data[1] = (y->data[3] - y->data[1]) / d31;
      c_data[3] = y->data[1];
    }

    pgend = pp_breaks->size[0] * pp_breaks->size[1];
    pp_breaks->size[0] = 1;
    pp_breaks->size[1] = x->size[0];
    Planne_emxEnsureCapacity_real_T(pp_breaks, pgend);
    loop_ub = x->size[0];
    for (pgend = 0; pgend < loop_ub; pgend++) {
      pp_breaks->data[pgend] = x->data[pgend];
    }

    pp_coefs_size[0] = 2;
    pp_coefs_size[1] = 1;
    pp_coefs_size[2] = cpage;
    loop_ub = (cpage << 1) - 1;
    if (0 <= loop_ub) {
      memcpy(&pp_coefs_data[0], &c_data[0], (loop_ub + 1) * sizeof(real_T));
    }
  } else {
    d31 = x->data[2] - x->data[0];
    d21 = x->data[1] - x->data[0];
    d32 = x->data[2] - x->data[1];
    dvdf1 = (y->data[2] - y->data[0]) / d21;
    c_data[0] = ((y->data[4] - y->data[2]) / d32 - dvdf1) / d31;
    c_data[2] = dvdf1 - c_data[0] * d21;
    c_data[4] = y->data[0];
    dvdf1 = (y->data[3] - y->data[1]) / d21;
    c_data[1] = ((y->data[5] - y->data[3]) / d32 - dvdf1) / d31;
    c_data[3] = dvdf1 - c_data[1] * d21;
    c_data[5] = y->data[1];
    d31 = x->data[0];
    d21 = x->data[2];
    pgend = pp_breaks->size[0] * pp_breaks->size[1];
    pp_breaks->size[0] = 1;
    pp_breaks->size[1] = 2;
    Planne_emxEnsureCapacity_real_T(pp_breaks, pgend);
    pp_breaks->data[0] = d31;
    pp_breaks->data[1] = d21;
    pp_coefs_size[0] = 2;
    pp_coefs_size[1] = 1;
    pp_coefs_size[2] = szc_idx_2;
    loop_ub = (szc_idx_2 << 1) - 1;
    if (0 <= loop_ub) {
      memcpy(&pp_coefs_data[0], &c_data[0], (loop_ub + 1) * sizeof(real_T));
    }
  }
}

// Function for MATLAB Function: '<S1>/MATLAB Function'
void PlannerModelClass::Planner_spline(const emxArray_real_T_Planner_T *x, const
  emxArray_real_T_Planner_T *y, emxArray_real_T_Planner_T *output_breaks,
  emxArray_real_T_Planner_T *output_coefs)
{
  int32_T nx;
  boolean_T has_endslopes;
  int32_T yoffset;
  emxArray_real_T_Planner_T *s;
  emxArray_real_T_Planner_T *dvdf;
  emxArray_real_T_Planner_T *dx;
  int32_T dpg;
  int32_T pg;
  real_T d1;
  real_T d31;
  real_T dnnm2;
  emxArray_real_T_Planner_T *md;
  real_T b_coefs_data[8];
  emxArray_real_T_Planner_T *c_coefs;
  int32_T b_coefs_size[3];
  int32_T szdvdf_idx_1;
  int32_T szs_idx_1;
  real_T tmp;
  int32_T tmp_0;
  int32_T tmp_1;
  nx = x->size[0] - 1;
  has_endslopes = (x->size[0] + 2 == y->size[1]);
  Planner_emxInit_real_T(&s, 2);
  Planner_emxInit_real_T(&dvdf, 2);
  Planner_emxInit_real_T(&dx, 1);
  Planner_emxInit_real_T(&md, 1);
  Planner_emxInit_real_T(&c_coefs, 3);
  if ((x->size[0] <= 2) || ((x->size[0] <= 3) && (!has_endslopes))) {
    Planner_degenerateSpline(x, y, output_breaks, b_coefs_data, b_coefs_size);
    pg = output_coefs->size[0] * output_coefs->size[1] * output_coefs->size[2];
    output_coefs->size[0] = 2;
    output_coefs->size[1] = 1;
    output_coefs->size[2] = b_coefs_size[2];
    Planne_emxEnsureCapacity_real_T(output_coefs, pg);
    yoffset = b_coefs_size[0] * b_coefs_size[1] * b_coefs_size[2] - 1;
    for (pg = 0; pg <= yoffset; pg++) {
      output_coefs->data[pg] = b_coefs_data[pg];
    }
  } else {
    if (has_endslopes) {
      szdvdf_idx_1 = y->size[1] - 3;
      szs_idx_1 = y->size[1] - 2;
      yoffset = 1;
    } else {
      szdvdf_idx_1 = y->size[1] - 1;
      szs_idx_1 = y->size[1];
      yoffset = -1;
    }

    pg = s->size[0] * s->size[1];
    s->size[0] = 2;
    s->size[1] = szs_idx_1;
    Planne_emxEnsureCapacity_real_T(s, pg);
    pg = dvdf->size[0] * dvdf->size[1];
    dvdf->size[0] = 2;
    dvdf->size[1] = szdvdf_idx_1;
    Planne_emxEnsureCapacity_real_T(dvdf, pg);
    pg = dx->size[0];
    dx->size[0] = x->size[0] - 1;
    Planne_emxEnsureCapacity_real_T(dx, pg);
    for (szs_idx_1 = 0; szs_idx_1 < nx; szs_idx_1++) {
      dx->data[szs_idx_1] = x->data[szs_idx_1 + 1] - x->data[szs_idx_1];
      dpg = szs_idx_1 << 1;
      pg = (yoffset + dpg) + 1;
      szdvdf_idx_1 = (((szs_idx_1 + 1) << 1) + yoffset) + 1;
      dvdf->data[dpg] = (y->data[szdvdf_idx_1] - y->data[pg]) / dx->
        data[szs_idx_1];
      dvdf->data[dpg + 1] = (y->data[szdvdf_idx_1 + 1] - y->data[pg + 1]) /
        dx->data[szs_idx_1];
    }

    for (szs_idx_1 = 1; szs_idx_1 < nx; szs_idx_1++) {
      pg = szs_idx_1 << 1;
      szdvdf_idx_1 = (szs_idx_1 - 1) << 1;
      s->data[pg] = (dx->data[szs_idx_1 - 1] * dvdf->data[pg] + dx->
                     data[szs_idx_1] * dvdf->data[szdvdf_idx_1]) * 3.0;
      s->data[pg + 1] = (dvdf->data[szdvdf_idx_1 + 1] * dx->data[szs_idx_1] +
                         dx->data[szs_idx_1 - 1] * dvdf->data[pg + 1]) * 3.0;
    }

    if (has_endslopes) {
      d31 = 0.0;
      dnnm2 = 0.0;
      s->data[0] = dx->data[1] * y->data[0];
      s->data[1] = dx->data[1] * y->data[1];
      pg = (x->size[0] + 1) << 1;
      szdvdf_idx_1 = (x->size[0] - 1) << 1;
      s->data[szdvdf_idx_1] = dx->data[nx - 2] * y->data[pg];
      s->data[szdvdf_idx_1 + 1] = dx->data[nx - 2] * y->data[pg + 1];
    } else {
      d31 = x->data[2] - x->data[0];
      dnnm2 = x->data[x->size[0] - 1] - x->data[x->size[0] - 3];
      d1 = dx->data[0];
      tmp = d1 * d1;
      s->data[0] = ((2.0 * d31 + d1) * dx->data[1] * dvdf->data[0] + tmp *
                    dvdf->data[2]) / d31;
      s->data[1] = ((2.0 * d31 + d1) * dx->data[1] * dvdf->data[1] + tmp *
                    dvdf->data[3]) / d31;
      pg = (x->size[0] - 1) << 1;
      szdvdf_idx_1 = (x->size[0] - 2) << 1;
      szs_idx_1 = (x->size[0] - 3) << 1;
      d1 = dx->data[x->size[0] - 2];
      tmp = d1 * d1;
      s->data[pg] = ((2.0 * dnnm2 + d1) * dx->data[x->size[0] - 3] * dvdf->
                     data[szdvdf_idx_1] + tmp * dvdf->data[szs_idx_1]) / dnnm2;
      s->data[pg + 1] = ((2.0 * dnnm2 + d1) * dx->data[x->size[0] - 3] *
                         dvdf->data[szdvdf_idx_1 + 1] + tmp * dvdf->
                         data[szs_idx_1 + 1]) / dnnm2;
    }

    pg = md->size[0];
    md->size[0] = x->size[0];
    Planne_emxEnsureCapacity_real_T(md, pg);
    md->data[0] = dx->data[1];
    md->data[x->size[0] - 1] = dx->data[x->size[0] - 3];
    for (pg = 1; pg < nx; pg++) {
      md->data[pg] = (dx->data[pg - 1] + dx->data[pg]) * 2.0;
    }

    d1 = dx->data[1] / md->data[0];
    md->data[1] -= d1 * d31;
    s->data[2] -= d1 * s->data[0];
    s->data[3] -= d1 * s->data[1];
    for (szs_idx_1 = 2; szs_idx_1 < nx; szs_idx_1++) {
      d1 = dx->data[szs_idx_1] / md->data[szs_idx_1 - 1];
      md->data[szs_idx_1] -= dx->data[szs_idx_1 - 2] * d1;
      pg = szs_idx_1 << 1;
      szdvdf_idx_1 = (szs_idx_1 - 1) << 1;
      s->data[pg] -= d1 * s->data[szdvdf_idx_1];
      s->data[pg + 1] -= s->data[szdvdf_idx_1 + 1] * d1;
    }

    d1 = dnnm2 / md->data[x->size[0] - 2];
    md->data[x->size[0] - 1] -= dx->data[x->size[0] - 3] * d1;
    pg = (x->size[0] - 1) << 1;
    szdvdf_idx_1 = (x->size[0] - 2) << 1;
    s->data[pg] -= d1 * s->data[szdvdf_idx_1];
    s->data[pg + 1] -= s->data[szdvdf_idx_1 + 1] * d1;
    s->data[pg] /= md->data[nx];
    s->data[pg + 1] /= md->data[nx];
    for (nx = x->size[0] - 1; nx > 1; nx--) {
      pg = (nx - 1) << 1;
      szdvdf_idx_1 = nx << 1;
      s->data[pg] = (s->data[pg] - dx->data[nx - 2] * s->data[szdvdf_idx_1]) /
        md->data[nx - 1];
      s->data[pg + 1] = (s->data[pg + 1] - dx->data[nx - 2] * s->
                         data[szdvdf_idx_1 + 1]) / md->data[nx - 1];
    }

    s->data[0] = (s->data[0] - d31 * s->data[2]) / md->data[0];
    s->data[1] = (s->data[1] - d31 * s->data[3]) / md->data[0];
    nx = (x->size[0] - 1) << 1;
    szdvdf_idx_1 = x->size[0] - 1;
    pg = c_coefs->size[0] * c_coefs->size[1] * c_coefs->size[2];
    c_coefs->size[0] = 2;
    c_coefs->size[1] = szdvdf_idx_1;
    c_coefs->size[2] = 4;
    Planne_emxEnsureCapacity_real_T(c_coefs, pg);
    for (szdvdf_idx_1 = 0; szdvdf_idx_1 <= x->size[0] - 2; szdvdf_idx_1++) {
      d31 = dx->data[szdvdf_idx_1];
      szs_idx_1 = szdvdf_idx_1 << 1;
      d1 = dvdf->data[szs_idx_1];
      dnnm2 = (d1 - s->data[szs_idx_1]) / d31;
      d1 = (s->data[szs_idx_1 + 2] - d1) / d31;
      c_coefs->data[szs_idx_1] = (d1 - dnnm2) / d31;
      pg = nx + szs_idx_1;
      c_coefs->data[pg] = 2.0 * dnnm2 - d1;
      dpg = (nx << 1) + szs_idx_1;
      c_coefs->data[dpg] = s->data[szs_idx_1];
      tmp_0 = yoffset + szs_idx_1;
      tmp_1 = 3 * nx + szs_idx_1;
      c_coefs->data[tmp_1] = y->data[tmp_0 + 1];
      d1 = dvdf->data[szs_idx_1 + 1];
      dnnm2 = (d1 - s->data[szs_idx_1 + 1]) / d31;
      d1 = (s->data[szs_idx_1 + 3] - d1) / d31;
      c_coefs->data[szs_idx_1 + 1] = (d1 - dnnm2) / d31;
      c_coefs->data[pg + 1] = 2.0 * dnnm2 - d1;
      c_coefs->data[dpg + 1] = s->data[szs_idx_1 + 1];
      c_coefs->data[tmp_1 + 1] = y->data[tmp_0 + 2];
    }

    pg = output_breaks->size[0] * output_breaks->size[1];
    output_breaks->size[0] = 1;
    output_breaks->size[1] = x->size[0];
    Planne_emxEnsureCapacity_real_T(output_breaks, pg);
    yoffset = x->size[0];
    for (pg = 0; pg < yoffset; pg++) {
      output_breaks->data[pg] = x->data[pg];
    }

    pg = output_coefs->size[0] * output_coefs->size[1] * output_coefs->size[2];
    output_coefs->size[0] = 2;
    output_coefs->size[1] = c_coefs->size[1];
    output_coefs->size[2] = 4;
    Planne_emxEnsureCapacity_real_T(output_coefs, pg);
    yoffset = c_coefs->size[0] * c_coefs->size[1] * c_coefs->size[2] - 1;
    for (pg = 0; pg <= yoffset; pg++) {
      output_coefs->data[pg] = c_coefs->data[pg];
    }
  }

  Planner_emxFree_real_T(&c_coefs);
  Planner_emxFree_real_T(&md);
  Planner_emxFree_real_T(&dx);
  Planner_emxFree_real_T(&dvdf);
  Planner_emxFree_real_T(&s);
}

void PlannerModelClass::emxFreeStruct_validatorOccupanc
  (validatorOccupancyMap_Planner_T *pStruct)
{
  Planner_emxFree_boolean_T(&pStruct->ValidMatrix);
}

void PlannerModelClass::emxFreeStruct_c_nav_algs_intern
  (c_nav_algs_internal_FrenetRef_T *pStruct)
{
  Planner_emxFree_real_T(&pStruct->ReferencePathPoints);
}

void PlannerModelClass::emxFreeMatrix_c_nav_algs_intern
  (c_nav_algs_internal_FrenetRef_T pMatrix[2])
{
  emxFreeStruct_c_nav_algs_intern(&pMatrix[0]);
  emxFreeStruct_c_nav_algs_intern(&pMatrix[1]);
}

void PlannerModelClass::emxFreeStruct_nav_algs_internal
  (nav_algs_internal_FrenetSampl_T *pStruct)
{
  emxFreeStruct_s_5o3TTXhvGmcFoCq(&pStruct->TerminalStates);
}

void PlannerModelClass::emxFreeMatrix_nav_algs_internal
  (nav_algs_internal_FrenetSampl_T pMatrix[2])
{
  emxFreeStruct_nav_algs_internal(&pMatrix[0]);
  emxFreeStruct_nav_algs_internal(&pMatrix[1]);
}

void PlannerModelClass::emxFreeStruct_trajectoryOptimal
  (trajectoryOptimalFrenet_Plann_T *pStruct)
{
  emxFree_s_fhzYLGPfn7BCotWpMIpy4(&pStruct->TrajectoryList);
  emxFreeStruct_s_5o3TTXhvGmcFoCq(&pStruct->InternalTerminalStates);
  Planner_emxFree_real_T(&pStruct->InternalWaypoints);
}

void PlannerModelClass::emxFreeMatrix_trajectoryOptimal
  (trajectoryOptimalFrenet_Plann_T pMatrix[2])
{
  emxFreeStruct_trajectoryOptimal(&pMatrix[0]);
  emxFreeStruct_trajectoryOptimal(&pMatrix[1]);
}

void PlannerModelClass::emxFreeStruct_d_matlabshared_au
  (d_matlabshared_autonomous_int_T *pStruct)
{
  Planner_emxFree_boolean_T(&pStruct->Buffer);
}

void PlannerModelClass::emxFreeStruct_binaryOccupancyMa
  (binaryOccupancyMap_Planner_T *pStruct)
{
  emxFreeStruct_d_matlabshared_au(&pStruct->Buffer);
}

void PlannerModelClass::emxFreeMatrix_binaryOccupancyMa
  (binaryOccupancyMap_Planner_T pMatrix[2])
{
  emxFreeStruct_binaryOccupancyMa(&pMatrix[0]);
  emxFreeStruct_binaryOccupancyMa(&pMatrix[1]);
}

// Model step function for TID0
void PlannerModelClass::step0()        // Sample time: [0.02s, 0.0s]
{
  real_T u0;

  {                                    // Sample time: [0.02s, 0.0s]
    rate_monotonic_scheduler((&Planner_M));
  }

  // Outputs for Atomic SubSystem: '<Root>/Planner'
  // RateTransition generated from: '<S1>/MATLAB Function'
  if ((&Planner_M)->Timing.RateInteraction.TID0_1) {
    // Gain: '<S1>/Gain' incorporates:
    //   Inport: '<Root>/steering'

    u0 = P_p_delta_max * Planner_U.steering.steering;

    // Saturate: '<S1>/Angle Limiter'
    if (u0 > P_p_delta_max) {
      Planner_DW.TmpRTBAtMATLABFunctionInport3_B = P_p_delta_max;
    } else if (u0 < P_p_delta_min) {
      Planner_DW.TmpRTBAtMATLABFunctionInport3_B = P_p_delta_min;
    } else {
      Planner_DW.TmpRTBAtMATLABFunctionInport3_B = u0;
    }

    // End of Saturate: '<S1>/Angle Limiter'
  }

  // End of RateTransition generated from: '<S1>/MATLAB Function'
  // End of Outputs for SubSystem: '<Root>/Planner'
}

// Model step function for TID1
void PlannerModelClass::step1()        // Sample time: [0.1s, 0.0s]
{
  binaryOccupancyMap_Planner_T *map;
  trajectoryOptimalFrenet_Plann_T *planner;
  emxArray_real_T_Planner_T *path_vector;
  emxArray_real_T_Planner_T *traj_cartesian_coords;
  emxArray_real_T_Planner_T *pp_coefs;
  emxArray_real_T_Planner_T *pts;
  emxArray_real_T_Planner_T *traj;
  emxArray_real_T_Planner_T *y;
  nav_algs_internal_FrenetSampl_T *obj;
  emxArray_real_T_Planner_T *traj_0;
  emxArray_real_T_Planner_T *traj_1;
  emxArray_real_T_Planner_T *path_vector_0;
  emxArray_real_T_Planner_T *pp_coefs_0;
  emxArray_real_T_Planner_T *pp_coefs_1;
  boolean_T guard1 = false;
  boolean_T exitg1;
  emxInitMatrix_binaryOccupancyMa(Planner_B.lobj_5);
  emxInitMatrix_trajectoryOptimal(Planner_B.lobj_3);
  emxInitMatrix_nav_algs_internal(Planner_B.lobj_2);
  emxInitMatrix_c_nav_algs_intern(Planner_B.lobj_1);
  emxInitStruct_validatorOccupanc(&Planner_B.stateValidator);

  // Outputs for Atomic SubSystem: '<Root>/Planner'
  // MATLAB Function: '<S1>/MATLAB Function' incorporates:
  //   Inport: '<Root>/caroutputsext'
  //   Inport: '<Root>/center_line'
  //   Inport: '<Root>/grid'
  //   Inport: '<Root>/resolution'
  //   RateTransition generated from: '<S1>/MATLAB Function'

  Planner_B.v_dy = Planner_U.caroutputsext.v;
  if (Planner_U.caroutputsext.v < 0.0) {
    Planner_B.v_dy = 0.0;
  }

  if (1U > Planner_U.center_line.breakslen) {
    Planner_B.b_p = -1;
  } else {
    Planner_B.b_p = static_cast<int32_T>(Planner_U.center_line.breakslen) - 1;
  }

  map = binaryOccupancyMap_binaryOccupa(&Planner_B.lobj_5[1], Planner_U.grid,
    1.0 / Planner_U.resolution);
  validatorOccupancyMap_validator(&Planner_B.stateValidator, &Planner_B.lobj_5[0],
    &Planner_B.lobj_4);
  Planner_B.stateValidator.Map = map;
  if (1 > Planner_B.b_p) {
    Planner_B.loop_ub = -1;
  } else {
    Planner_B.loop_ub = Planner_B.b_p - 1;
  }

  Planner_B.tmp_size[0] = Planner_B.loop_ub + 1;
  Planner_B.tmp_size[1] = 2;
  for (Planner_B.nm1d2 = 0; Planner_B.nm1d2 <= Planner_B.loop_ub;
       Planner_B.nm1d2++) {
    Planner_B.tmp_data_k[Planner_B.nm1d2] = Planner_U.center_line.points[3 *
      Planner_B.nm1d2 + 1];
  }

  for (Planner_B.nm1d2 = 0; Planner_B.nm1d2 <= Planner_B.loop_ub;
       Planner_B.nm1d2++) {
    Planner_B.tmp_data_k[Planner_B.nm1d2 + Planner_B.tmp_size[0]] =
      Planner_U.center_line.points[3 * Planner_B.nm1d2 + 2];
  }

  planner = trajectoryOptimalFrenet_traject(&Planner_B.lobj_3[0],
    Planner_B.tmp_data_k, Planner_B.tmp_size, &Planner_B.stateValidator,
    &Planner_B.lobj_2[0], &Planner_B.lobj_1[0]);
  Planner_B.kappa = tan(Planner_DW.TmpRTBAtMATLABFunctionInport3_B) / P_p_l;
  Planner_B.dv[0] = Planner_U.caroutputsext.s1;
  Planner_B.dv[1] = Planner_U.caroutputsext.s2;
  Planner_B.dv[2] = Planner_U.caroutputsext.psi;
  Planner_B.dv[3] = Planner_B.kappa;
  Planner_B.dv[4] = Planner_B.v_dy;
  Planner_B.dv[5] = 0.0;
  trajectoryOptimalFrenet_cart2fr(planner, Planner_B.dv,
    Planner_B.initFrenetState);
  if (Planner_B.v_dy < 0.01) {
    Planner_B.initFrenetState[5] = 0.0;
  }

  if ((Planner_B.initFrenetState[0] > (Planner_U.center_line.points[3 *
        Planner_B.b_p] - P_planner_config.long_max) - 0.5) &&
      Planner_U.center_line.periodic) {
    Planner_B.initFrenetState_size[0] = 1;
    Planner_B.initFrenetState_size[1] = Planner_B.b_p + 1;
    for (Planner_B.nm1d2 = 0; Planner_B.nm1d2 <= Planner_B.b_p; Planner_B.nm1d2
         ++) {
      Planner_B.initFrenetState_data[Planner_B.nm1d2] =
        Planner_B.initFrenetState[0] - Planner_U.center_line.points[3 *
        Planner_B.nm1d2];
    }

    Planner_abs_l(Planner_B.initFrenetState_data, Planner_B.initFrenetState_size,
                  Planner_B.varargin_1_data, Planner_B.tmp_size);
    if (Planner_B.tmp_size[1] <= 2) {
      if (Planner_B.tmp_size[1] == 1) {
        Planner_B.nm1d2 = -1;
      } else if (Planner_B.varargin_1_data[0] > Planner_B.varargin_1_data[1]) {
        Planner_B.nm1d2 = 0;
      } else if (rtIsNaN(Planner_B.varargin_1_data[0])) {
        if (!rtIsNaN(Planner_B.varargin_1_data[1])) {
          Planner_B.nm1d2 = 0;
        } else {
          Planner_B.nm1d2 = -1;
        }
      } else {
        Planner_B.nm1d2 = -1;
      }
    } else {
      if (!rtIsNaN(Planner_B.varargin_1_data[0])) {
        Planner_B.nm1d2 = 1;
      } else {
        Planner_B.nm1d2 = 0;
        Planner_B.loop_ub = 2;
        exitg1 = false;
        while ((!exitg1) && (Planner_B.loop_ub <= Planner_B.tmp_size[1])) {
          if (!rtIsNaN(Planner_B.varargin_1_data[Planner_B.loop_ub - 1])) {
            Planner_B.nm1d2 = Planner_B.loop_ub;
            exitg1 = true;
          } else {
            Planner_B.loop_ub++;
          }
        }
      }

      if (Planner_B.nm1d2 == 0) {
        Planner_B.nm1d2 = -1;
      } else {
        Planner_B.apnd = Planner_B.varargin_1_data[Planner_B.nm1d2 - 1];
        Planner_B.loop_ub = Planner_B.nm1d2 - 2;
        while (Planner_B.nm1d2 + 1 <= Planner_B.tmp_size[1]) {
          if (Planner_B.apnd > Planner_B.varargin_1_data[Planner_B.nm1d2]) {
            Planner_B.apnd = Planner_B.varargin_1_data[Planner_B.nm1d2];
            Planner_B.loop_ub = Planner_B.nm1d2 - 1;
          }

          Planner_B.nm1d2++;
        }

        Planner_B.nm1d2 = Planner_B.loop_ub;
      }
    }

    if (Planner_B.nm1d2 + 1 > Planner_B.b_p) {
      Planner_B.e = 0;
      Planner_B.b_p = 0;
    } else {
      Planner_B.e = Planner_B.nm1d2;
    }

    if (1 > Planner_B.nm1d2) {
      Planner_B.loop_ub = -1;
    } else {
      Planner_B.loop_ub = Planner_B.nm1d2 - 1;
    }

    Planner_B.tmp_size_tmp = Planner_B.b_p - Planner_B.e;
    Planner_B.tmp_size_g[0] = (Planner_B.tmp_size_tmp + Planner_B.loop_ub) + 1;
    Planner_B.tmp_size_g[1] = 2;
    for (Planner_B.nm1d2 = 0; Planner_B.nm1d2 < Planner_B.tmp_size_tmp;
         Planner_B.nm1d2++) {
      Planner_B.tmp_data[Planner_B.nm1d2] = Planner_U.center_line.points
        [(Planner_B.e + Planner_B.nm1d2) * 3 + 1];
    }

    for (Planner_B.nm1d2 = 0; Planner_B.nm1d2 < Planner_B.tmp_size_tmp;
         Planner_B.nm1d2++) {
      Planner_B.tmp_data[Planner_B.nm1d2 + Planner_B.tmp_size_g[0]] =
        Planner_U.center_line.points[(Planner_B.e + Planner_B.nm1d2) * 3 + 2];
    }

    for (Planner_B.nm1d2 = 0; Planner_B.nm1d2 <= Planner_B.loop_ub;
         Planner_B.nm1d2++) {
      Planner_B.tmp_data[(Planner_B.nm1d2 + Planner_B.b_p) - Planner_B.e] =
        Planner_U.center_line.points[3 * Planner_B.nm1d2 + 1];
    }

    for (Planner_B.nm1d2 = 0; Planner_B.nm1d2 <= Planner_B.loop_ub;
         Planner_B.nm1d2++) {
      Planner_B.tmp_data[((Planner_B.nm1d2 + Planner_B.b_p) - Planner_B.e) +
        Planner_B.tmp_size_g[0]] = Planner_U.center_line.points[3 *
        Planner_B.nm1d2 + 2];
    }

    planner = trajectoryOptimalFrenet_traject(&Planner_B.lobj_3[1],
      Planner_B.tmp_data, Planner_B.tmp_size_g, &Planner_B.stateValidator,
      &Planner_B.lobj_2[1], &Planner_B.lobj_1[1]);
    Planner_B.dv[0] = Planner_U.caroutputsext.s1;
    Planner_B.dv[1] = Planner_U.caroutputsext.s2;
    Planner_B.dv[2] = Planner_U.caroutputsext.psi;
    Planner_B.dv[3] = Planner_B.kappa;
    Planner_B.dv[4] = Planner_B.v_dy;
    Planner_B.dv[5] = 0.0;
    trajectoryOptimalFrenet_cart2fr(planner, Planner_B.dv,
      Planner_B.initFrenetState);
  }

  // End of Outputs for SubSystem: '<Root>/Planner'
  emxInitStruct_s_5o3TTXhvGmcFoCq(&Planner_B.TerminalStates);

  // Outputs for Atomic SubSystem: '<Root>/Planner'
  // MATLAB Function: '<S1>/MATLAB Function'
  emxCopyStruct_s_5o3TTXhvGmcFoCq(&Planner_B.TerminalStates,
    &planner->InternalTerminalStates);
  if (rtIsNaN(P_planner_config.long_min)) {
    Planner_B.nm1d2 = Planner_B.TerminalStates.Longitudinal->size[0] *
      Planner_B.TerminalStates.Longitudinal->size[1];
    Planner_B.TerminalStates.Longitudinal->size[0] = 1;
    Planner_B.TerminalStates.Longitudinal->size[1] = 1;
    Planne_emxEnsureCapacity_real_T(Planner_B.TerminalStates.Longitudinal,
      Planner_B.nm1d2);
    Planner_B.TerminalStates.Longitudinal->data[0] = (rtNaN);
  } else if (rtIsNaN(P_planner_config.long_step)) {
    Planner_B.nm1d2 = Planner_B.TerminalStates.Longitudinal->size[0] *
      Planner_B.TerminalStates.Longitudinal->size[1];
    Planner_B.TerminalStates.Longitudinal->size[0] = 1;
    Planner_B.TerminalStates.Longitudinal->size[1] = 1;
    Planne_emxEnsureCapacity_real_T(Planner_B.TerminalStates.Longitudinal,
      Planner_B.nm1d2);
    Planner_B.TerminalStates.Longitudinal->data[0] = (rtNaN);
  } else if (rtIsNaN(P_planner_config.long_max)) {
    Planner_B.nm1d2 = Planner_B.TerminalStates.Longitudinal->size[0] *
      Planner_B.TerminalStates.Longitudinal->size[1];
    Planner_B.TerminalStates.Longitudinal->size[0] = 1;
    Planner_B.TerminalStates.Longitudinal->size[1] = 1;
    Planne_emxEnsureCapacity_real_T(Planner_B.TerminalStates.Longitudinal,
      Planner_B.nm1d2);
    Planner_B.TerminalStates.Longitudinal->data[0] = (rtNaN);
  } else if ((P_planner_config.long_step == 0.0) || ((P_planner_config.long_min <
    P_planner_config.long_max) && (P_planner_config.long_step < 0.0)) ||
             ((P_planner_config.long_max < P_planner_config.long_min) &&
              (P_planner_config.long_step > 0.0))) {
    Planner_B.TerminalStates.Longitudinal->size[0] = 1;
    Planner_B.TerminalStates.Longitudinal->size[1] = 0;
  } else {
    guard1 = false;
    if (rtIsInf(P_planner_config.long_min) || rtIsInf(P_planner_config.long_max))
    {
      if (rtIsInf(P_planner_config.long_step)) {
        Planner_B.nm1d2 = Planner_B.TerminalStates.Longitudinal->size[0] *
          Planner_B.TerminalStates.Longitudinal->size[1];
        Planner_B.TerminalStates.Longitudinal->size[0] = 1;
        Planner_B.TerminalStates.Longitudinal->size[1] = 1;
        Planne_emxEnsureCapacity_real_T(Planner_B.TerminalStates.Longitudinal,
          Planner_B.nm1d2);
        Planner_B.TerminalStates.Longitudinal->data[0] = (rtNaN);
      } else if (P_planner_config.long_min == P_planner_config.long_max) {
        Planner_B.nm1d2 = Planner_B.TerminalStates.Longitudinal->size[0] *
          Planner_B.TerminalStates.Longitudinal->size[1];
        Planner_B.TerminalStates.Longitudinal->size[0] = 1;
        Planner_B.TerminalStates.Longitudinal->size[1] = 1;
        Planne_emxEnsureCapacity_real_T(Planner_B.TerminalStates.Longitudinal,
          Planner_B.nm1d2);
        Planner_B.TerminalStates.Longitudinal->data[0] = (rtNaN);
      } else {
        guard1 = true;
      }
    } else {
      guard1 = true;
    }

    if (guard1) {
      if (rtIsInf(P_planner_config.long_step)) {
        Planner_B.nm1d2 = Planner_B.TerminalStates.Longitudinal->size[0] *
          Planner_B.TerminalStates.Longitudinal->size[1];
        Planner_B.TerminalStates.Longitudinal->size[0] = 1;
        Planner_B.TerminalStates.Longitudinal->size[1] = 1;
        Planne_emxEnsureCapacity_real_T(Planner_B.TerminalStates.Longitudinal,
          Planner_B.nm1d2);
        Planner_B.TerminalStates.Longitudinal->data[0] =
          P_planner_config.long_min;
      } else if ((floor(P_planner_config.long_min) == P_planner_config.long_min)
                 && (floor(P_planner_config.long_step) ==
                     P_planner_config.long_step)) {
        Planner_B.nm1d2 = Planner_B.TerminalStates.Longitudinal->size[0] *
          Planner_B.TerminalStates.Longitudinal->size[1];
        Planner_B.TerminalStates.Longitudinal->size[0] = 1;
        Planner_B.loop_ub = static_cast<int32_T>(floor
          ((P_planner_config.long_max - P_planner_config.long_min) /
           P_planner_config.long_step));
        Planner_B.TerminalStates.Longitudinal->size[1] = Planner_B.loop_ub + 1;
        Planne_emxEnsureCapacity_real_T(Planner_B.TerminalStates.Longitudinal,
          Planner_B.nm1d2);
        for (Planner_B.nm1d2 = 0; Planner_B.nm1d2 <= Planner_B.loop_ub;
             Planner_B.nm1d2++) {
          Planner_B.TerminalStates.Longitudinal->data[Planner_B.nm1d2] =
            P_planner_config.long_step * static_cast<real_T>(Planner_B.nm1d2) +
            P_planner_config.long_min;
        }
      } else {
        Planner_B.ndbl = floor((P_planner_config.long_max -
          P_planner_config.long_min) / P_planner_config.long_step + 0.5);
        Planner_B.apnd = Planner_B.ndbl * P_planner_config.long_step +
          P_planner_config.long_min;
        if (P_planner_config.long_step > 0.0) {
          Planner_B.cdiff = Planner_B.apnd - P_planner_config.long_max;
        } else {
          Planner_B.cdiff = P_planner_config.long_max - Planner_B.apnd;
        }

        Planner_B.v_dy = fabs(P_planner_config.long_min);
        Planner_B.kappa = fabs(P_planner_config.long_max);
        if ((Planner_B.v_dy > Planner_B.kappa) || rtIsNaN(Planner_B.kappa)) {
          Planner_B.kappa = Planner_B.v_dy;
        }

        if (fabs(Planner_B.cdiff) < 4.4408920985006262E-16 * Planner_B.kappa) {
          Planner_B.ndbl++;
          Planner_B.apnd = P_planner_config.long_max;
        } else if (Planner_B.cdiff > 0.0) {
          Planner_B.apnd = (Planner_B.ndbl - 1.0) * P_planner_config.long_step +
            P_planner_config.long_min;
        } else {
          Planner_B.ndbl++;
        }

        if (Planner_B.ndbl >= 0.0) {
          Planner_B.b_p = static_cast<int32_T>(Planner_B.ndbl) - 1;
        } else {
          Planner_B.b_p = -1;
        }

        Planner_B.nm1d2 = Planner_B.TerminalStates.Longitudinal->size[0] *
          Planner_B.TerminalStates.Longitudinal->size[1];
        Planner_B.TerminalStates.Longitudinal->size[0] = 1;
        Planner_B.TerminalStates.Longitudinal->size[1] = Planner_B.b_p + 1;
        Planne_emxEnsureCapacity_real_T(Planner_B.TerminalStates.Longitudinal,
          Planner_B.nm1d2);
        if (Planner_B.b_p + 1 > 0) {
          Planner_B.TerminalStates.Longitudinal->data[0] =
            P_planner_config.long_min;
          if (Planner_B.b_p + 1 > 1) {
            Planner_B.TerminalStates.Longitudinal->data[Planner_B.b_p] =
              Planner_B.apnd;
            Planner_B.nm1d2 = Planner_B.b_p / 2;
            Planner_B.loop_ub = 1;
            while (Planner_B.loop_ub - 1 <= Planner_B.nm1d2 - 2) {
              Planner_B.v_dy = static_cast<real_T>(Planner_B.loop_ub) *
                P_planner_config.long_step;
              Planner_B.TerminalStates.Longitudinal->data[Planner_B.loop_ub] =
                P_planner_config.long_min + Planner_B.v_dy;
              Planner_B.TerminalStates.Longitudinal->data[Planner_B.b_p -
                Planner_B.loop_ub] = Planner_B.apnd - Planner_B.v_dy;
              Planner_B.loop_ub++;
            }

            if (Planner_B.nm1d2 << 1 == Planner_B.b_p) {
              Planner_B.TerminalStates.Longitudinal->data[Planner_B.nm1d2] =
                (P_planner_config.long_min + Planner_B.apnd) / 2.0;
            } else {
              Planner_B.v_dy = static_cast<real_T>(Planner_B.nm1d2) *
                P_planner_config.long_step;
              Planner_B.TerminalStates.Longitudinal->data[Planner_B.nm1d2] =
                P_planner_config.long_min + Planner_B.v_dy;
              Planner_B.TerminalStates.Longitudinal->data[Planner_B.nm1d2 + 1] =
                Planner_B.apnd - Planner_B.v_dy;
            }
          }
        }
      }
    }
  }

  trajectoryOptimalFrenet_set_Ter(planner, Planner_B.TerminalStates);
  emxCopyStruct_s_5o3TTXhvGmcFoCq(&Planner_B.TerminalStates,
    &planner->InternalTerminalStates);
  if (rtIsNaN(P_planner_config.lat_min)) {
    Planner_B.nm1d2 = Planner_B.TerminalStates.Lateral->size[0] *
      Planner_B.TerminalStates.Lateral->size[1];
    Planner_B.TerminalStates.Lateral->size[0] = 1;
    Planner_B.TerminalStates.Lateral->size[1] = 1;
    Planne_emxEnsureCapacity_real_T(Planner_B.TerminalStates.Lateral,
      Planner_B.nm1d2);
    Planner_B.TerminalStates.Lateral->data[0] = (rtNaN);
  } else if (rtIsNaN(P_planner_config.lat_step)) {
    Planner_B.nm1d2 = Planner_B.TerminalStates.Lateral->size[0] *
      Planner_B.TerminalStates.Lateral->size[1];
    Planner_B.TerminalStates.Lateral->size[0] = 1;
    Planner_B.TerminalStates.Lateral->size[1] = 1;
    Planne_emxEnsureCapacity_real_T(Planner_B.TerminalStates.Lateral,
      Planner_B.nm1d2);
    Planner_B.TerminalStates.Lateral->data[0] = (rtNaN);
  } else if (rtIsNaN(P_planner_config.lat_max)) {
    Planner_B.nm1d2 = Planner_B.TerminalStates.Lateral->size[0] *
      Planner_B.TerminalStates.Lateral->size[1];
    Planner_B.TerminalStates.Lateral->size[0] = 1;
    Planner_B.TerminalStates.Lateral->size[1] = 1;
    Planne_emxEnsureCapacity_real_T(Planner_B.TerminalStates.Lateral,
      Planner_B.nm1d2);
    Planner_B.TerminalStates.Lateral->data[0] = (rtNaN);
  } else if ((P_planner_config.lat_step == 0.0) || ((P_planner_config.lat_min <
               P_planner_config.lat_max) && (P_planner_config.lat_step < 0.0)) ||
             ((P_planner_config.lat_max < P_planner_config.lat_min) &&
              (P_planner_config.lat_step > 0.0))) {
    Planner_B.TerminalStates.Lateral->size[0] = 1;
    Planner_B.TerminalStates.Lateral->size[1] = 0;
  } else {
    guard1 = false;
    if (rtIsInf(P_planner_config.lat_min) || rtIsInf(P_planner_config.lat_max))
    {
      if (rtIsInf(P_planner_config.lat_step)) {
        Planner_B.nm1d2 = Planner_B.TerminalStates.Lateral->size[0] *
          Planner_B.TerminalStates.Lateral->size[1];
        Planner_B.TerminalStates.Lateral->size[0] = 1;
        Planner_B.TerminalStates.Lateral->size[1] = 1;
        Planne_emxEnsureCapacity_real_T(Planner_B.TerminalStates.Lateral,
          Planner_B.nm1d2);
        Planner_B.TerminalStates.Lateral->data[0] = (rtNaN);
      } else if (P_planner_config.lat_min == P_planner_config.lat_max) {
        Planner_B.nm1d2 = Planner_B.TerminalStates.Lateral->size[0] *
          Planner_B.TerminalStates.Lateral->size[1];
        Planner_B.TerminalStates.Lateral->size[0] = 1;
        Planner_B.TerminalStates.Lateral->size[1] = 1;
        Planne_emxEnsureCapacity_real_T(Planner_B.TerminalStates.Lateral,
          Planner_B.nm1d2);
        Planner_B.TerminalStates.Lateral->data[0] = (rtNaN);
      } else {
        guard1 = true;
      }
    } else {
      guard1 = true;
    }

    if (guard1) {
      if (rtIsInf(P_planner_config.lat_step)) {
        Planner_B.nm1d2 = Planner_B.TerminalStates.Lateral->size[0] *
          Planner_B.TerminalStates.Lateral->size[1];
        Planner_B.TerminalStates.Lateral->size[0] = 1;
        Planner_B.TerminalStates.Lateral->size[1] = 1;
        Planne_emxEnsureCapacity_real_T(Planner_B.TerminalStates.Lateral,
          Planner_B.nm1d2);
        Planner_B.TerminalStates.Lateral->data[0] = P_planner_config.lat_min;
      } else if ((floor(P_planner_config.lat_min) == P_planner_config.lat_min) &&
                 (floor(P_planner_config.lat_step) == P_planner_config.lat_step))
      {
        Planner_B.nm1d2 = Planner_B.TerminalStates.Lateral->size[0] *
          Planner_B.TerminalStates.Lateral->size[1];
        Planner_B.TerminalStates.Lateral->size[0] = 1;
        Planner_B.loop_ub = static_cast<int32_T>(floor((P_planner_config.lat_max
          - P_planner_config.lat_min) / P_planner_config.lat_step));
        Planner_B.TerminalStates.Lateral->size[1] = Planner_B.loop_ub + 1;
        Planne_emxEnsureCapacity_real_T(Planner_B.TerminalStates.Lateral,
          Planner_B.nm1d2);
        for (Planner_B.nm1d2 = 0; Planner_B.nm1d2 <= Planner_B.loop_ub;
             Planner_B.nm1d2++) {
          Planner_B.TerminalStates.Lateral->data[Planner_B.nm1d2] =
            P_planner_config.lat_step * static_cast<real_T>(Planner_B.nm1d2) +
            P_planner_config.lat_min;
        }
      } else {
        Planner_B.ndbl = floor((P_planner_config.lat_max -
          P_planner_config.lat_min) / P_planner_config.lat_step + 0.5);
        Planner_B.apnd = Planner_B.ndbl * P_planner_config.lat_step +
          P_planner_config.lat_min;
        if (P_planner_config.lat_step > 0.0) {
          Planner_B.cdiff = Planner_B.apnd - P_planner_config.lat_max;
        } else {
          Planner_B.cdiff = P_planner_config.lat_max - Planner_B.apnd;
        }

        Planner_B.v_dy = fabs(P_planner_config.lat_min);
        Planner_B.kappa = fabs(P_planner_config.lat_max);
        if ((Planner_B.v_dy > Planner_B.kappa) || rtIsNaN(Planner_B.kappa)) {
          Planner_B.kappa = Planner_B.v_dy;
        }

        if (fabs(Planner_B.cdiff) < 4.4408920985006262E-16 * Planner_B.kappa) {
          Planner_B.ndbl++;
          Planner_B.apnd = P_planner_config.lat_max;
        } else if (Planner_B.cdiff > 0.0) {
          Planner_B.apnd = (Planner_B.ndbl - 1.0) * P_planner_config.lat_step +
            P_planner_config.lat_min;
        } else {
          Planner_B.ndbl++;
        }

        if (Planner_B.ndbl >= 0.0) {
          Planner_B.b_p = static_cast<int32_T>(Planner_B.ndbl) - 1;
        } else {
          Planner_B.b_p = -1;
        }

        Planner_B.nm1d2 = Planner_B.TerminalStates.Lateral->size[0] *
          Planner_B.TerminalStates.Lateral->size[1];
        Planner_B.TerminalStates.Lateral->size[0] = 1;
        Planner_B.TerminalStates.Lateral->size[1] = Planner_B.b_p + 1;
        Planne_emxEnsureCapacity_real_T(Planner_B.TerminalStates.Lateral,
          Planner_B.nm1d2);
        if (Planner_B.b_p + 1 > 0) {
          Planner_B.TerminalStates.Lateral->data[0] = P_planner_config.lat_min;
          if (Planner_B.b_p + 1 > 1) {
            Planner_B.TerminalStates.Lateral->data[Planner_B.b_p] =
              Planner_B.apnd;
            Planner_B.nm1d2 = Planner_B.b_p / 2;
            Planner_B.loop_ub = 1;
            while (Planner_B.loop_ub - 1 <= Planner_B.nm1d2 - 2) {
              Planner_B.v_dy = static_cast<real_T>(Planner_B.loop_ub) *
                P_planner_config.lat_step;
              Planner_B.TerminalStates.Lateral->data[Planner_B.loop_ub] =
                P_planner_config.lat_min + Planner_B.v_dy;
              Planner_B.TerminalStates.Lateral->data[Planner_B.b_p -
                Planner_B.loop_ub] = Planner_B.apnd - Planner_B.v_dy;
              Planner_B.loop_ub++;
            }

            if (Planner_B.nm1d2 << 1 == Planner_B.b_p) {
              Planner_B.TerminalStates.Lateral->data[Planner_B.nm1d2] =
                (P_planner_config.lat_min + Planner_B.apnd) / 2.0;
            } else {
              Planner_B.v_dy = static_cast<real_T>(Planner_B.nm1d2) *
                P_planner_config.lat_step;
              Planner_B.TerminalStates.Lateral->data[Planner_B.nm1d2] =
                P_planner_config.lat_min + Planner_B.v_dy;
              Planner_B.TerminalStates.Lateral->data[Planner_B.nm1d2 + 1] =
                Planner_B.apnd - Planner_B.v_dy;
            }
          }
        }
      }
    }
  }

  // End of Outputs for SubSystem: '<Root>/Planner'
  Planner_emxInit_real_T(&y, 2);

  // Outputs for Atomic SubSystem: '<Root>/Planner'
  // MATLAB Function: '<S1>/MATLAB Function'
  trajectoryOptimalFrenet_set_Ter(planner, Planner_B.TerminalStates);
  emxCopyStruct_s_5o3TTXhvGmcFoCq(&Planner_B.TerminalStates,
    &planner->InternalTerminalStates);
  if (rtIsNaN(P_planner_config.time_min)) {
    Planner_B.nm1d2 = y->size[0] * y->size[1];
    y->size[0] = 1;
    y->size[1] = 1;
    Planne_emxEnsureCapacity_real_T(y, Planner_B.nm1d2);
    y->data[0] = (rtNaN);
  } else if (rtIsNaN(P_planner_config.time_step)) {
    Planner_B.nm1d2 = y->size[0] * y->size[1];
    y->size[0] = 1;
    y->size[1] = 1;
    Planne_emxEnsureCapacity_real_T(y, Planner_B.nm1d2);
    y->data[0] = (rtNaN);
  } else if (rtIsNaN(P_planner_config.time_max)) {
    Planner_B.nm1d2 = y->size[0] * y->size[1];
    y->size[0] = 1;
    y->size[1] = 1;
    Planne_emxEnsureCapacity_real_T(y, Planner_B.nm1d2);
    y->data[0] = (rtNaN);
  } else if ((P_planner_config.time_step == 0.0) || ((P_planner_config.time_min <
    P_planner_config.time_max) && (P_planner_config.time_step < 0.0)) ||
             ((P_planner_config.time_max < P_planner_config.time_min) &&
              (P_planner_config.time_step > 0.0))) {
    y->size[0] = 1;
    y->size[1] = 0;
  } else {
    guard1 = false;
    if (rtIsInf(P_planner_config.time_min) || rtIsInf(P_planner_config.time_max))
    {
      if (rtIsInf(P_planner_config.time_step)) {
        Planner_B.nm1d2 = y->size[0] * y->size[1];
        y->size[0] = 1;
        y->size[1] = 1;
        Planne_emxEnsureCapacity_real_T(y, Planner_B.nm1d2);
        y->data[0] = (rtNaN);
      } else if (P_planner_config.time_min == P_planner_config.time_max) {
        Planner_B.nm1d2 = y->size[0] * y->size[1];
        y->size[0] = 1;
        y->size[1] = 1;
        Planne_emxEnsureCapacity_real_T(y, Planner_B.nm1d2);
        y->data[0] = (rtNaN);
      } else {
        guard1 = true;
      }
    } else {
      guard1 = true;
    }

    if (guard1) {
      if (rtIsInf(P_planner_config.time_step)) {
        Planner_B.nm1d2 = y->size[0] * y->size[1];
        y->size[0] = 1;
        y->size[1] = 1;
        Planne_emxEnsureCapacity_real_T(y, Planner_B.nm1d2);
        y->data[0] = P_planner_config.time_min;
      } else if ((floor(P_planner_config.time_min) == P_planner_config.time_min)
                 && (floor(P_planner_config.time_step) ==
                     P_planner_config.time_step)) {
        Planner_B.nm1d2 = y->size[0] * y->size[1];
        y->size[0] = 1;
        Planner_B.loop_ub = static_cast<int32_T>(floor
          ((P_planner_config.time_max - P_planner_config.time_min) /
           P_planner_config.time_step));
        y->size[1] = Planner_B.loop_ub + 1;
        Planne_emxEnsureCapacity_real_T(y, Planner_B.nm1d2);
        for (Planner_B.nm1d2 = 0; Planner_B.nm1d2 <= Planner_B.loop_ub;
             Planner_B.nm1d2++) {
          y->data[Planner_B.nm1d2] = P_planner_config.time_step *
            static_cast<real_T>(Planner_B.nm1d2) + P_planner_config.time_min;
        }
      } else {
        Planner_B.ndbl = floor((P_planner_config.time_max -
          P_planner_config.time_min) / P_planner_config.time_step + 0.5);
        Planner_B.apnd = Planner_B.ndbl * P_planner_config.time_step +
          P_planner_config.time_min;
        if (P_planner_config.time_step > 0.0) {
          Planner_B.cdiff = Planner_B.apnd - P_planner_config.time_max;
        } else {
          Planner_B.cdiff = P_planner_config.time_max - Planner_B.apnd;
        }

        Planner_B.v_dy = fabs(P_planner_config.time_min);
        Planner_B.kappa = fabs(P_planner_config.time_max);
        if ((Planner_B.v_dy > Planner_B.kappa) || rtIsNaN(Planner_B.kappa)) {
          Planner_B.kappa = Planner_B.v_dy;
        }

        if (fabs(Planner_B.cdiff) < 4.4408920985006262E-16 * Planner_B.kappa) {
          Planner_B.ndbl++;
          Planner_B.apnd = P_planner_config.time_max;
        } else if (Planner_B.cdiff > 0.0) {
          Planner_B.apnd = (Planner_B.ndbl - 1.0) * P_planner_config.time_step +
            P_planner_config.time_min;
        } else {
          Planner_B.ndbl++;
        }

        if (Planner_B.ndbl >= 0.0) {
          Planner_B.b_p = static_cast<int32_T>(Planner_B.ndbl) - 1;
        } else {
          Planner_B.b_p = -1;
        }

        Planner_B.nm1d2 = y->size[0] * y->size[1];
        y->size[0] = 1;
        y->size[1] = Planner_B.b_p + 1;
        Planne_emxEnsureCapacity_real_T(y, Planner_B.nm1d2);
        if (Planner_B.b_p + 1 > 0) {
          y->data[0] = P_planner_config.time_min;
          if (Planner_B.b_p + 1 > 1) {
            y->data[Planner_B.b_p] = Planner_B.apnd;
            Planner_B.nm1d2 = Planner_B.b_p / 2;
            Planner_B.loop_ub = 1;
            while (Planner_B.loop_ub - 1 <= Planner_B.nm1d2 - 2) {
              Planner_B.v_dy = static_cast<real_T>(Planner_B.loop_ub) *
                P_planner_config.time_step;
              y->data[Planner_B.loop_ub] = P_planner_config.time_min +
                Planner_B.v_dy;
              y->data[Planner_B.b_p - Planner_B.loop_ub] = Planner_B.apnd -
                Planner_B.v_dy;
              Planner_B.loop_ub++;
            }

            if (Planner_B.nm1d2 << 1 == Planner_B.b_p) {
              y->data[Planner_B.nm1d2] = (P_planner_config.time_min +
                Planner_B.apnd) / 2.0;
            } else {
              Planner_B.v_dy = static_cast<real_T>(Planner_B.nm1d2) *
                P_planner_config.time_step;
              y->data[Planner_B.nm1d2] = P_planner_config.time_min +
                Planner_B.v_dy;
              y->data[Planner_B.nm1d2 + 1] = Planner_B.apnd - Planner_B.v_dy;
            }
          }
        }
      }
    }
  }

  Planner_B.nm1d2 = Planner_B.TerminalStates.Time->size[0] *
    Planner_B.TerminalStates.Time->size[1];
  Planner_B.TerminalStates.Time->size[0] = 1;
  Planner_B.TerminalStates.Time->size[1] = y->size[1];
  Planne_emxEnsureCapacity_real_T(Planner_B.TerminalStates.Time, Planner_B.nm1d2);
  Planner_B.loop_ub = y->size[0] * y->size[1] - 1;
  for (Planner_B.nm1d2 = 0; Planner_B.nm1d2 <= Planner_B.loop_ub;
       Planner_B.nm1d2++) {
    Planner_B.TerminalStates.Time->data[Planner_B.nm1d2] = y->
      data[Planner_B.nm1d2];
  }

  // End of Outputs for SubSystem: '<Root>/Planner'
  Planner_emxInit_real_T(&traj, 2);

  // Outputs for Atomic SubSystem: '<Root>/Planner'
  // MATLAB Function: '<S1>/MATLAB Function' incorporates:
  //   Inport: '<Root>/route'

  emxCopyStruct_s_5o3TTXhvGmcFoCq(&planner->InternalTerminalStates,
    &Planner_B.TerminalStates);
  FrenetSampler_set_TerminalState(planner->SamplerObject,
    Planner_B.TerminalStates.Longitudinal, Planner_B.TerminalStates.Lateral, y,
    Planner_B.TerminalStates.Speed, Planner_B.TerminalStates.Acceleration);
  emxCopyStruct_s_5o3TTXhvGmcFoCq(&Planner_B.TerminalStates,
    &planner->InternalTerminalStates);
  Planner_B.TerminalStates.Speed = Planner_U.route.vmax;
  emxCopyStruct_s_5o3TTXhvGmcFoCq(&planner->InternalTerminalStates,
    &Planner_B.TerminalStates);
  FrenetSampler_set_TerminalState(planner->SamplerObject,
    Planner_B.TerminalStates.Longitudinal, Planner_B.TerminalStates.Lateral,
    Planner_B.TerminalStates.Time, Planner_U.route.vmax,
    Planner_B.TerminalStates.Acceleration);
  emxCopyStruct_s_5o3TTXhvGmcFoCq(&Planner_B.TerminalStates,
    &planner->InternalTerminalStates);
  Planner_B.TerminalStates.Acceleration = 0.0;
  emxCopyStruct_s_5o3TTXhvGmcFoCq(&planner->InternalTerminalStates,
    &Planner_B.TerminalStates);
  FrenetSampler_set_TerminalState(planner->SamplerObject,
    Planner_B.TerminalStates.Longitudinal, Planner_B.TerminalStates.Lateral,
    Planner_B.TerminalStates.Time, Planner_B.TerminalStates.Speed, 0.0);
  Planner_B.FeasibilityParameters = planner->FeasibilityParameters;
  Planner_B.FeasibilityParameters.MaxAcceleration =
    P_planner_config.MaxAcceleration;
  planner->FeasibilityParameters = Planner_B.FeasibilityParameters;
  Planner_B.FeasibilityParameters = planner->FeasibilityParameters;
  Planner_B.FeasibilityParameters.MaxCurvature = P_planner_config.MaxCurvature;
  planner->FeasibilityParameters = Planner_B.FeasibilityParameters;
  obj = planner->SamplerObject;
  obj->TimeResolution = P_planner_config.TimeResolution;
  planner->NumSegments = P_planner_config.NumSegments;
  planner->SamplerObject->NumSegments = P_planner_config.NumSegments;
  planner->SamplerObject->DeviationOffset = P_planner_config.DeviationOffset;
  Pl_trajectoryOptimalFrenet_plan(planner, Planner_B.initFrenetState, traj,
    &Planner_B.v_dy, &Planner_B.kappa, &Planner_B.apnd);

  // End of Outputs for SubSystem: '<Root>/Planner'
  emxFreeStruct_s_5o3TTXhvGmcFoCq(&Planner_B.TerminalStates);

  // Outputs for Atomic SubSystem: '<Root>/Planner'
  // MATLAB Function: '<S1>/MATLAB Function'
  memset(&Planner_B.coefs[0], 0, 7744U * sizeof(real_T));
  memset(&Planner_B.points[0], 0, 2904U * sizeof(real_T));

  // Outport: '<Root>/local_maneuver' incorporates:
  //   MATLAB Function: '<S1>/MATLAB Function'

  memset(&Planner_Y.local_maneuver.segments[0], 0, 968U * sizeof(uint32_T));

  // MATLAB Function: '<S1>/MATLAB Function'
  if ((traj->size[0] != 0) && (traj->size[1] != 0)) {
    Planner_emxInit_real_T(&traj_0, 1);
    Planner_B.loop_ub = traj->size[0];
    Planner_B.nm1d2 = traj_0->size[0];
    traj_0->size[0] = Planner_B.loop_ub;
    Planne_emxEnsureCapacity_real_T(traj_0, Planner_B.nm1d2);
    for (Planner_B.nm1d2 = 0; Planner_B.nm1d2 < Planner_B.loop_ub;
         Planner_B.nm1d2++) {
      traj_0->data[Planner_B.nm1d2] = traj->data[traj->size[0] * 6 +
        Planner_B.nm1d2];
    }

    Planner_emxInit_real_T(&traj_1, 1);
    Planner_B.loop_ub = traj->size[0];
    Planner_B.nm1d2 = traj_1->size[0];
    traj_1->size[0] = Planner_B.loop_ub;
    Planne_emxEnsureCapacity_real_T(traj_1, Planner_B.nm1d2);
    for (Planner_B.nm1d2 = 0; Planner_B.nm1d2 < Planner_B.loop_ub;
         Planner_B.nm1d2++) {
      traj_1->data[Planner_B.nm1d2] = traj->data[(traj->size[0] << 2) +
        Planner_B.nm1d2];
    }

    Planner_emxInit_real_T(&path_vector, 1);
    Planner_emxInit_real_T(&traj_cartesian_coords, 2);
    Planner_cumtrapz(traj_0, traj_1, path_vector);
    Planner_B.loop_ub = traj->size[0];
    Planner_B.nm1d2 = traj_cartesian_coords->size[0] *
      traj_cartesian_coords->size[1];
    traj_cartesian_coords->size[0] = 2;
    traj_cartesian_coords->size[1] = Planner_B.loop_ub;
    Planne_emxEnsureCapacity_real_T(traj_cartesian_coords, Planner_B.nm1d2);
    Planner_emxFree_real_T(&traj_1);
    Planner_emxFree_real_T(&traj_0);
    for (Planner_B.nm1d2 = 0; Planner_B.nm1d2 < Planner_B.loop_ub;
         Planner_B.nm1d2++) {
      Planner_B.b_p = Planner_B.nm1d2 << 1;
      traj_cartesian_coords->data[Planner_B.b_p] = traj->data[Planner_B.nm1d2];
      traj_cartesian_coords->data[Planner_B.b_p + 1] = traj->
        data[Planner_B.nm1d2 + traj->size[0]];
    }

    Planner_emxInit_real_T(&path_vector_0, 1);
    Planner_B.loop_ub = path_vector->size[0];
    Planner_B.nm1d2 = path_vector_0->size[0];
    path_vector_0->size[0] = Planner_B.loop_ub;
    Planne_emxEnsureCapacity_real_T(path_vector_0, Planner_B.nm1d2);
    for (Planner_B.nm1d2 = 0; Planner_B.nm1d2 < Planner_B.loop_ub;
         Planner_B.nm1d2++) {
      path_vector_0->data[Planner_B.nm1d2] = path_vector->data[Planner_B.nm1d2];
    }

    Planner_emxInit_real_T(&pp_coefs, 3);
    Planner_emxInit_real_T(&pts, 2);
    Planner_spline(path_vector_0, traj_cartesian_coords, y, pp_coefs);
    Planner_B.nm1d2 = pts->size[0] * pts->size[1];
    pts->size[0] = 3;
    pts->size[1] = traj->size[0];
    Planne_emxEnsureCapacity_real_T(pts, Planner_B.nm1d2);
    Planner_B.loop_ub = 3 * traj->size[0] - 1;
    Planner_emxFree_real_T(&path_vector_0);
    for (Planner_B.nm1d2 = 0; Planner_B.nm1d2 <= Planner_B.loop_ub;
         Planner_B.nm1d2++) {
      pts->data[Planner_B.nm1d2] = 0.0;
    }

    Planner_B.b_p = traj->size[0];
    for (Planner_B.nm1d2 = 0; Planner_B.nm1d2 < Planner_B.b_p; Planner_B.nm1d2++)
    {
      pts->data[3 * Planner_B.nm1d2] = path_vector->data[Planner_B.nm1d2];
    }

    Planner_emxFree_real_T(&path_vector);
    Planner_B.loop_ub = traj_cartesian_coords->size[1];
    for (Planner_B.nm1d2 = 0; Planner_B.nm1d2 < Planner_B.loop_ub;
         Planner_B.nm1d2++) {
      Planner_B.b_p = Planner_B.nm1d2 << 1;
      pts->data[3 * Planner_B.nm1d2 + 1] = traj_cartesian_coords->
        data[Planner_B.b_p];
      pts->data[3 * Planner_B.nm1d2 + 2] = traj_cartesian_coords->
        data[Planner_B.b_p + 1];
    }

    Planner_emxFree_real_T(&traj_cartesian_coords);

    // Outport: '<Root>/local_maneuver'
    Planner_Y.local_maneuver.breakslen = static_cast<uint32_T>(traj->size[0]);
    Planner_B.g_g = static_cast<uint32_T>(pp_coefs->size[1]) << 1;
    if (1U > Planner_B.g_g) {
      Planner_B.tmp_size_tmp = 1;
      Planner_B.h = 0;
    } else {
      Planner_B.tmp_size_tmp = 2;
      Planner_B.h = static_cast<int32_T>(Planner_B.g_g);
    }

    Planner_emxInit_real_T(&pp_coefs_0, 3);
    Planner_B.loop_ub = pp_coefs->size[1];
    Planner_B.e = pp_coefs->size[2];
    Planner_B.nm1d2 = pp_coefs_0->size[0] * pp_coefs_0->size[1] *
      pp_coefs_0->size[2];
    pp_coefs_0->size[0] = 1;
    pp_coefs_0->size[1] = Planner_B.loop_ub;
    pp_coefs_0->size[2] = Planner_B.e;
    Planne_emxEnsureCapacity_real_T(pp_coefs_0, Planner_B.nm1d2);
    for (Planner_B.nm1d2 = 0; Planner_B.nm1d2 < Planner_B.e; Planner_B.nm1d2++)
    {
      for (Planner_B.b_p = 0; Planner_B.b_p < Planner_B.loop_ub; Planner_B.b_p++)
      {
        pp_coefs_0->data[Planner_B.b_p + pp_coefs_0->size[1] * Planner_B.nm1d2] =
          pp_coefs->data[(pp_coefs->size[1] << 1) * Planner_B.nm1d2 +
          (Planner_B.b_p << 1)];
      }
    }

    Planner_B.b_p = div_s32_floor(Planner_B.h - 1, Planner_B.tmp_size_tmp) + 1;
    for (Planner_B.nm1d2 = 0; Planner_B.nm1d2 < Planner_B.b_p; Planner_B.nm1d2++)
    {
      Planner_B.coefs[Planner_B.tmp_size_tmp * Planner_B.nm1d2] =
        pp_coefs_0->data[Planner_B.nm1d2];
    }

    for (Planner_B.nm1d2 = 0; Planner_B.nm1d2 < Planner_B.b_p; Planner_B.nm1d2++)
    {
      Planner_B.coefs[Planner_B.tmp_size_tmp * Planner_B.nm1d2 + 1936] =
        pp_coefs_0->data[Planner_B.nm1d2 + Planner_B.b_p];
    }

    for (Planner_B.nm1d2 = 0; Planner_B.nm1d2 < Planner_B.b_p; Planner_B.nm1d2++)
    {
      Planner_B.coefs[Planner_B.tmp_size_tmp * Planner_B.nm1d2 + 3872] =
        pp_coefs_0->data[(Planner_B.b_p << 1) + Planner_B.nm1d2];
    }

    for (Planner_B.nm1d2 = 0; Planner_B.nm1d2 < Planner_B.b_p; Planner_B.nm1d2++)
    {
      Planner_B.coefs[Planner_B.tmp_size_tmp * Planner_B.nm1d2 + 5808] =
        pp_coefs_0->data[Planner_B.b_p * 3 + Planner_B.nm1d2];
    }

    Planner_emxFree_real_T(&pp_coefs_0);
    Planner_B.g_g = static_cast<uint32_T>(pp_coefs->size[1]) << 1;
    if (2U > Planner_B.g_g) {
      Planner_B.tmp_size_tmp = 0;
      Planner_B.h = 1;
      Planner_B.k = 0;
    } else {
      Planner_B.tmp_size_tmp = 1;
      Planner_B.h = 2;
      Planner_B.k = static_cast<int32_T>(Planner_B.g_g);
    }

    Planner_emxInit_real_T(&pp_coefs_1, 3);
    Planner_B.loop_ub = pp_coefs->size[1];
    Planner_B.e = pp_coefs->size[2];
    Planner_B.nm1d2 = pp_coefs_1->size[0] * pp_coefs_1->size[1] *
      pp_coefs_1->size[2];
    pp_coefs_1->size[0] = 1;
    pp_coefs_1->size[1] = Planner_B.loop_ub;
    pp_coefs_1->size[2] = Planner_B.e;
    Planne_emxEnsureCapacity_real_T(pp_coefs_1, Planner_B.nm1d2);
    for (Planner_B.nm1d2 = 0; Planner_B.nm1d2 < Planner_B.e; Planner_B.nm1d2++)
    {
      for (Planner_B.b_p = 0; Planner_B.b_p < Planner_B.loop_ub; Planner_B.b_p++)
      {
        pp_coefs_1->data[Planner_B.b_p + pp_coefs_1->size[1] * Planner_B.nm1d2] =
          pp_coefs->data[((pp_coefs->size[1] << 1) * Planner_B.nm1d2 +
                          (Planner_B.b_p << 1)) + 1];
      }
    }

    Planner_emxFree_real_T(&pp_coefs);
    Planner_B.b_p = div_s32_floor((Planner_B.k - Planner_B.tmp_size_tmp) - 1,
      Planner_B.h) + 1;
    for (Planner_B.nm1d2 = 0; Planner_B.nm1d2 < Planner_B.b_p; Planner_B.nm1d2++)
    {
      Planner_B.coefs[Planner_B.tmp_size_tmp + Planner_B.h * Planner_B.nm1d2] =
        pp_coefs_1->data[Planner_B.nm1d2];
    }

    for (Planner_B.nm1d2 = 0; Planner_B.nm1d2 < Planner_B.b_p; Planner_B.nm1d2++)
    {
      Planner_B.coefs[(Planner_B.tmp_size_tmp + Planner_B.h * Planner_B.nm1d2) +
        1936] = pp_coefs_1->data[Planner_B.nm1d2 + Planner_B.b_p];
    }

    for (Planner_B.nm1d2 = 0; Planner_B.nm1d2 < Planner_B.b_p; Planner_B.nm1d2++)
    {
      Planner_B.coefs[(Planner_B.tmp_size_tmp + Planner_B.h * Planner_B.nm1d2) +
        3872] = pp_coefs_1->data[(Planner_B.b_p << 1) + Planner_B.nm1d2];
    }

    for (Planner_B.nm1d2 = 0; Planner_B.nm1d2 < Planner_B.b_p; Planner_B.nm1d2++)
    {
      Planner_B.coefs[(Planner_B.tmp_size_tmp + Planner_B.h * Planner_B.nm1d2) +
        5808] = pp_coefs_1->data[Planner_B.b_p * 3 + Planner_B.nm1d2];
    }

    Planner_emxFree_real_T(&pp_coefs_1);
    Planner_B.loop_ub = pts->size[1];
    for (Planner_B.nm1d2 = 0; Planner_B.nm1d2 < Planner_B.loop_ub;
         Planner_B.nm1d2++) {
      Planner_B.points[3 * Planner_B.nm1d2] = pts->data[3 * Planner_B.nm1d2];
      Planner_B.b_p = 3 * Planner_B.nm1d2 + 1;
      Planner_B.points[Planner_B.b_p] = pts->data[Planner_B.b_p];
      Planner_B.b_p = 3 * Planner_B.nm1d2 + 2;
      Planner_B.points[Planner_B.b_p] = pts->data[Planner_B.b_p];
    }

    Planner_emxFree_real_T(&pts);

    // Outport: '<Root>/local_maneuver' incorporates:
    //   Inport: '<Root>/route'

    Planner_Y.local_maneuver.type = Planner_U.route.type;
    Planner_Y.local_maneuver.xManeuverEnd = Planner_U.route.xManeuverEnd;
    Planner_DW.prev_breakslen = static_cast<uint32_T>(traj->size[0]);
    Planner_DW.prev_breakslen_not_empty = true;
    memcpy(&Planner_DW.prev_coefs[0], &Planner_B.coefs[0], 7744U * sizeof(real_T));
    memcpy(&Planner_DW.prev_points[0], &Planner_B.points[0], 2904U * sizeof
           (real_T));
    memset(&Planner_DW.prev_segments[0], 0, 968U * sizeof(uint32_T));
  } else {
    if (!Planner_DW.prev_breakslen_not_empty) {
      Planner_DW.prev_breakslen = 10U;
      Planner_DW.prev_breakslen_not_empty = true;
      memset(&Planner_DW.prev_coefs[0], 0, 7744U * sizeof(real_T));
      memset(&Planner_DW.prev_points[0], 0, 2904U * sizeof(real_T));
      memset(&Planner_DW.prev_segments[0], 0, 968U * sizeof(uint32_T));
    }

    // Outport: '<Root>/local_maneuver'
    Planner_Y.local_maneuver.breakslen = Planner_DW.prev_breakslen;
    memcpy(&Planner_B.coefs[0], &Planner_DW.prev_coefs[0], 7744U * sizeof(real_T));
    memcpy(&Planner_B.points[0], &Planner_DW.prev_points[0], 2904U * sizeof
           (real_T));

    // Outport: '<Root>/local_maneuver'
    memcpy(&Planner_Y.local_maneuver.segments[0], &Planner_DW.prev_segments[0],
           968U * sizeof(uint32_T));
    Planner_Y.local_maneuver.type = 0U;
    Planner_Y.local_maneuver.xManeuverEnd = Planner_DW.prev_points[2901];
  }

  // End of Outputs for SubSystem: '<Root>/Planner'
  Planner_emxFree_real_T(&y);
  Planner_emxFree_real_T(&traj);

  // Outputs for Atomic SubSystem: '<Root>/Planner'
  // Outport: '<Root>/local_maneuver' incorporates:
  //   BusCreator: '<S1>/Bus Creator'
  //   Constant: '<S1>/Constant'
  //   Inport: '<Root>/route'

  Planner_Y.local_maneuver.vmax = Planner_U.route.vmax;
  Planner_Y.local_maneuver.lapCount = Planner_U.route.lapCount;
  Planner_Y.local_maneuver.disableLaneMonitor =
    Planner_U.route.disableLaneMonitor;
  Planner_Y.local_maneuver.isnew = Planner_U.route.isnew;
  memcpy(&Planner_Y.local_maneuver.points[0], &Planner_B.points[0], 2904U *
         sizeof(real_T));
  memcpy(&Planner_Y.local_maneuver.coefs[0], &Planner_B.coefs[0], 7744U * sizeof
         (real_T));

  // End of Outputs for SubSystem: '<Root>/Planner'
  Planner_Y.local_maneuver.periodic = Planner_P.Constant_Value;
  emxFreeStruct_validatorOccupanc(&Planner_B.stateValidator);
  emxFreeMatrix_c_nav_algs_intern(Planner_B.lobj_1);
  emxFreeMatrix_nav_algs_internal(Planner_B.lobj_2);
  emxFreeMatrix_trajectoryOptimal(Planner_B.lobj_3);
  emxFreeMatrix_binaryOccupancyMa(Planner_B.lobj_5);
}

// Model initialize function
void PlannerModelClass::initialize()
{
  // Registration code

  // initialize non-finites
  rt_InitInfAndNaN(sizeof(real_T));
}

// Model terminate function
void PlannerModelClass::terminate()
{
  // (no terminate code required)
}

// Constructor
PlannerModelClass::PlannerModelClass():
  Planner_B()
  ,Planner_DW()
  ,Planner_U()
  ,Planner_Y()
  ,Planner_M()
{
  // Currently there is no constructor body generated.
}

// Destructor
PlannerModelClass::~PlannerModelClass()
{
  // Currently there is no destructor body generated.
}

// Real-Time Model get method
PlannerModelClass::RT_MODEL_Planner_T * PlannerModelClass::getRTM()
{
  return (&Planner_M);
}

//
// File trailer for generated code.
//
// [EOF]
//
