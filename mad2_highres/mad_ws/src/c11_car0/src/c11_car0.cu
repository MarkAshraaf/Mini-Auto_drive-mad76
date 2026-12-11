//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: c11_car0.cu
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
#include "c11_car0.h"
#include "math_constants.h"
#include "MWCudaDimUtility.hpp"
#include "stdio.h"
#include "stdlib.h"
#include "string.h"
#include "MWLaunchParametersUtilities.hpp"
#include "rtwtypes.h"
#include "model0_c11_car00.h"
#include "c11_car0_types.h"
#include <cmath>
#include <cstring>
#include <cstdlib>
#include <stddef.h>
#include "rmw/qos_profiles.h"
#include "c11_car0_private.h"
#include "cmath"

// Forward declaration for local functions
static __global__ __launch_bounds__(128, 1) void c11_c_dlnetwork_predict_kernel1
  (const real32_T varargin_1_Data[225], real32_T inputsT_0_f1[225]);

// Forward declaration for local functions
static __global__ __launch_bounds__(32, 1) void c11_car0_c5_c11_car0_kernel24(
  const real32_T b_P_track_left_points[600], emxArray_real32_T_c11_car0_T x);
static __global__ __launch_bounds__(32, 1) void c11_car0_c5_c11_car0_kernel25(
  const real32_T ds1, const int32_T ia, emxArray_real32_T_c11_car0_T x);
static __global__ __launch_bounds__(32, 1) void c11_car0_c5_c11_car0_kernel28(
  const real32_T ds1, const real32_T kd, const real32_T b_P_track_left_points
  [600], const int32_T nm1d2, emxArray_real32_T_c11_car0_T x);
static __global__ __launch_bounds__(32, 1) void c11_car0_c5_c11_car0_kernel27(
  const real32_T ds1, const real32_T b_P_track_left_points[600], const int32_T
  nm1d2, emxArray_real32_T_c11_car0_T x);
static __global__ __launch_bounds__(32, 1) void c11_car0_c5_c11_car0_kernel19
  (emxArray_real32_T_c11_car0_T x);
static __global__ __launch_bounds__(32, 1) void c11_car0_c5_c11_car0_kernel18
  (emxArray_real32_T_c11_car0_T x);
static __global__ __launch_bounds__(32, 1) void c11_car0_c5_c11_car0_kernel17
  (emxArray_real32_T_c11_car0_T x);
static __global__ __launch_bounds__(32, 1) void c11_car0_c5_c11_car0_kernel16
  (emxArray_real32_T_c11_car0_T x);
static __global__ __launch_bounds__(32, 1) void c11_car0_c5_c11_car0_kernel1
  (emxArray_real32_T_c11_car0_T x);
static __global__ __launch_bounds__(32, 1) void c11_car0_c5_c11_car0_kernel3(
  const real32_T b_P_track_left_coefs[1600], const int32_T s, real32_T c[8]);
static __global__ __launch_bounds__(32, 1) void c11_car0_c5_c11_car0_kernel4(
  const real32_T x, const real32_T c_x, const int32_T n,
  emxArray_real32_T_c11_car0_T s);
static __global__ __launch_bounds__(32, 1) void c11_car0_c5_c11_car0_kernel12(
  const real32_T ds1, const int32_T ia, emxArray_real32_T_c11_car0_T x);
static __global__ __launch_bounds__(32, 1) void c11_car0_c5_c11_car0_kernel15(
  const real32_T ds1, const real32_T kd, const real32_T b_P_track_right_points
  [600], const int32_T nm1d2, emxArray_real32_T_c11_car0_T x);
static __global__ __launch_bounds__(32, 1) void c11_car0_c5_c11_car0_kernel14(
  const real32_T ds1, const real32_T b_P_track_right_points[600], const int32_T
  nm1d2, emxArray_real32_T_c11_car0_T x);
static __global__ __launch_bounds__(32, 1) void c11_car0_c5_c11_car0_kernel6(
  const real32_T b_P_track_right_coefs[1600], const int32_T s, real32_T c[8]);
static __global__ __launch_bounds__(32, 1) void c11_car0_c5_c11_car0_kernel7(
  const real32_T x, const real32_T c_x, const int32_T n,
  emxArray_real32_T_c11_car0_T s);
static __global__ __launch_bounds__(1024, 1) void c11_car0_c5_c11_car0_kernel2(
  const int32_T tmp, emxArray_real32_T_c11_car0_T s);
static __global__ __launch_bounds__(1024, 1) void c11_car0_c5_c11_car0_kernel5(
  const int32_T tmp, emxArray_real32_T_c11_car0_T s);
static __global__ __launch_bounds__(1024, 1) void c11_car0_c5_c11_car0_kernel8(
  const real_T ndbl, const real32_T b_lap, const int32_T n,
  emxArray_real32_T_c11_car0_T x);
static __global__ __launch_bounds__(1024, 1) void c11_car0_c5_c11_car0_kernel9(
  const real_T ndbl, const real32_T b_lap, const int32_T n,
  emxArray_real32_T_c11_car0_T x);
static __global__ __launch_bounds__(1024, 1) void c11_car0_c5_c11_car0_kernel10(
  const real_T ndbl, const real32_T b_lap, const int32_T n,
  emxArray_real32_T_c11_car0_T x);
static __global__ __launch_bounds__(1024, 1) void c11_car0_c5_c11_car0_kernel11(
  const int32_T ia, const int32_T nm1d2, const int32_T n,
  emxArray_real32_T_c11_car0_T x);
static __global__ __launch_bounds__(1024, 1) void c11_car0_c5_c11_car0_kernel13(
  const real32_T ds1, const int32_T ia, const real32_T b_P_track_right_points
  [600], const real32_T b_lap, const int32_T tmp, emxArray_real32_T_c11_car0_T x);
static __global__ __launch_bounds__(1024, 1) void c11_car0_c5_c11_car0_kernel20(
  const real_T ndbl, const real32_T b_lap, const int32_T n,
  emxArray_real32_T_c11_car0_T x);
static __global__ __launch_bounds__(1024, 1) void c11_car0_c5_c11_car0_kernel21(
  const real_T ndbl, const real32_T b_lap, const int32_T n,
  emxArray_real32_T_c11_car0_T x);
static __global__ __launch_bounds__(1024, 1) void c11_car0_c5_c11_car0_kernel22(
  const real_T ndbl, const real32_T b_lap, const int32_T n,
  emxArray_real32_T_c11_car0_T x);
static __global__ __launch_bounds__(1024, 1) void c11_car0_c5_c11_car0_kernel23(
  const int32_T ia, const int32_T nm1d2, const int32_T n,
  emxArray_real32_T_c11_car0_T x);
static __global__ __launch_bounds__(1024, 1) void c11_car0_c5_c11_car0_kernel26(
  const real32_T ds1, const int32_T ia, const real32_T b_P_track_left_points[600],
  const real32_T b_lap, const int32_T tmp, emxArray_real32_T_c11_car0_T x);
int32_T div_s32(int32_T numerator, int32_T denominator)
{
  int32_T quotient;
  if (denominator == 0) {
    quotient = numerator >= 0 ? MAX_int32_T : MIN_int32_T;

    // Divide by zero handler
  } else {
    uint32_T tempAbsQuotient;
    tempAbsQuotient = (numerator < 0 ? ~static_cast<uint32_T>(numerator) + 1U :
                       static_cast<uint32_T>(numerator)) / (denominator < 0 ? ~
      static_cast<uint32_T>(denominator) + 1U : static_cast<uint32_T>
      (denominator));
    quotient = (numerator < 0) != (denominator < 0) ? -static_cast<int32_T>
      (tempAbsQuotient) : static_cast<int32_T>(tempAbsQuotient);
  }

  return quotient;
}

void c11_car0::c11_car0_emxInit_uint8_T(emxArray_uint8_T_c11_car0_T **pEmxArray,
  int32_T numDimensions)
{
  emxArray_uint8_T_c11_car0_T *emxArray;
  *pEmxArray = static_cast<emxArray_uint8_T_c11_car0_T *>(std::malloc(sizeof
    (emxArray_uint8_T_c11_car0_T)));
  emxArray = *pEmxArray;
  emxArray->data = static_cast<uint8_T *>(nullptr);
  emxArray->numDimensions = numDimensions;
  emxArray->size = static_cast<int32_T *>(std::malloc(sizeof(int32_T) *
    static_cast<uint32_T>(numDimensions)));
  emxArray->allocatedSize = 0;
  emxArray->canFreeData = true;
  for (int32_T i{0}; i < numDimensions; i++) {
    emxArray->size[i] = 0;
  }
}

void c11_car0::c11_car0_emxInitStruct_Mbc_Grid(Mbc_Grid_c11_car0_T *pStruct)
{
  c11_car0_emxInit_uint8_T(&pStruct->grid, 2);
}

void c11_car0::c11_c_emxInitStruct_Mbc_ObsGrid(Mbc_ObsGrid_c11_car0_T *pStruct)
{
  c11_car0_emxInitStruct_Mbc_Grid(&pStruct->worldgrid);
  c11_car0_emxInit_uint8_T(&pStruct->grid, 2);
}

void c11_car0::c11_car0_gpuEmxReset_real32_T(emxArray_real32_T_c11_car0_T *gpu)
{
  std::memset(gpu, 0, sizeof(emxArray_real32_T_c11_car0_T));
}

void c11_car0::c11_c_emxEnsureCapacity_uint8_T(emxArray_uint8_T_c11_car0_T
  *emxArray, int32_T oldNumel)
{
  int32_T i;
  int32_T newNumel;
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

    newData = std::malloc(static_cast<uint32_T>(i) * sizeof(uint8_T));
    if (emxArray->data != nullptr) {
      std::memcpy(newData, emxArray->data, sizeof(uint8_T)
                  * static_cast<uint32_T>(oldNumel));
      if (emxArray->canFreeData) {
        std::free(emxArray->data);
      }
    }

    emxArray->data = static_cast<uint8_T *>(newData);
    emxArray->allocatedSize = i;
    emxArray->canFreeData = true;
  }
}

void c11_car0::c11_car0_emxInit_real32_T(emxArray_real32_T_c11_car0_T
  **pEmxArray, int32_T numDimensions)
{
  emxArray_real32_T_c11_car0_T *emxArray;
  *pEmxArray = static_cast<emxArray_real32_T_c11_car0_T *>(std::malloc(sizeof
    (emxArray_real32_T_c11_car0_T)));
  emxArray = *pEmxArray;
  emxArray->data = static_cast<real32_T *>(nullptr);
  emxArray->numDimensions = numDimensions;
  emxArray->size = static_cast<int32_T *>(std::malloc(sizeof(int32_T) *
    static_cast<uint32_T>(numDimensions)));
  emxArray->allocatedSize = 0;
  emxArray->canFreeData = true;
  for (int32_T i{0}; i < numDimensions; i++) {
    emxArray->size[i] = 0;
  }
}

void c11_car0::c11__emxEnsureCapacity_real32_T(emxArray_real32_T_c11_car0_T
  *emxArray, int32_T oldNumel)
{
  int32_T i;
  int32_T newNumel;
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

    newData = std::malloc(static_cast<uint32_T>(i) * sizeof(real32_T));
    if (emxArray->data != nullptr) {
      std::memcpy(newData, emxArray->data, sizeof(real32_T)
                  * static_cast<uint32_T>(oldNumel));
      if (emxArray->canFreeData) {
        std::free(emxArray->data);
      }
    }

    emxArray->data = static_cast<real32_T *>(newData);
    emxArray->allocatedSize = i;
    emxArray->canFreeData = true;
  }
}

void c11_car0::c11_car0_raiseCudaError_e(int32_T errCode, const char_T *file,
  uint32_T line, const char_T *errorName, const char_T *errorString)
{
  printf("ERR[%d] %s:%s in file %s at line %d\nExiting program execution ...\n",
         errCode, errorName, errorString, file, line);
  exit(errCode);
}

void c11_car0::c11_car0_checkCudaError_d(cudaError_t errCode, const char_T *file,
  uint32_T line)
{
  if (errCode != cudaSuccess) {
    c11_car0_raiseCudaError_e(errCode, file, line, cudaGetErrorName(errCode),
      cudaGetErrorString(errCode));
  }
}

void c11_car0::c_gpuEmxEnsureCapacity_real32_T(const
  emxArray_real32_T_c11_car0_T *cpu, emxArray_real32_T_c11_car0_T *gpu,
  boolean_T needsCopy)
{
  int32_T i;
  int32_T totalSizeCpu;
  int32_T totalSizeGpu;
  real32_T *newData;
  if (gpu->numDimensions == 0) {
    gpu->numDimensions = cpu->numDimensions;
    gpu->size = static_cast<int32_T *>(calloc(gpu->numDimensions, sizeof(int32_T)));
  }

  totalSizeCpu = 1;
  totalSizeGpu = 1;
  for (i = 0; i < cpu->numDimensions; i++) {
    totalSizeGpu *= gpu->size[i];
    totalSizeCpu *= cpu->size[i];
    gpu->size[i] = cpu->size[i];
  }

  if (gpu->allocatedSize < totalSizeCpu) {
    i = cpu->allocatedSize;
    if (cpu->allocatedSize < totalSizeCpu) {
      i = totalSizeCpu;
    }

    c11_car0_checkCudaError_d(cudaMalloc(&newData, static_cast<uint32_T>(i) *
      sizeof(real32_T)), __FILE__, __LINE__);
    needsCopy = (needsCopy && gpu->canFreeData);
    if (needsCopy) {
      c11_car0_checkCudaError_d(cudaMemcpy(newData, gpu->data,
        static_cast<uint32_T>(totalSizeGpu) * sizeof(real32_T),
        cudaMemcpyDeviceToDevice), __FILE__, __LINE__);
    }

    if (gpu->canFreeData) {
      c11_car0_checkCudaError_d(cudaFree(gpu->data), __FILE__, __LINE__);
    }

    gpu->data = newData;
    gpu->allocatedSize = i;
    gpu->canFreeData = true;
  }
}

static __global__ __launch_bounds__(32, 1) void c11_car0_c5_c11_car0_kernel24(
  const real32_T b_P_track_left_points[600], emxArray_real32_T_c11_car0_T x)
{
  if (static_cast<int32_T>(mwGetGlobalThreadIndex()) < 1) {
    x.data[0] = b_P_track_left_points[0];
  }
}

static __global__ __launch_bounds__(32, 1) void c11_car0_c5_c11_car0_kernel25(
  const real32_T ds1, const int32_T ia, emxArray_real32_T_c11_car0_T x)
{
  if (static_cast<int32_T>(mwGetGlobalThreadIndex()) < 1) {
    x.data[ia - 1] = ds1;
  }
}

uint64_T c11_car0::c11_car0_computeNumIters(int32_T ub)
{
  uint64_T numIters;
  numIters = 0UL;
  if (ub >= 0) {
    numIters = static_cast<uint64_T>(ub + 1);
  }

  return numIters;
}

static __global__ __launch_bounds__(32, 1) void c11_car0_c5_c11_car0_kernel28(
  const real32_T ds1, const real32_T kd, const real32_T b_P_track_left_points
  [600], const int32_T nm1d2, emxArray_real32_T_c11_car0_T x)
{
  if (static_cast<int32_T>(mwGetGlobalThreadIndex()) < 1) {
    x.data[nm1d2] = b_P_track_left_points[0] + kd;
    x.data[nm1d2 + 1] = ds1 - kd;
  }
}

static __global__ __launch_bounds__(32, 1) void c11_car0_c5_c11_car0_kernel27(
  const real32_T ds1, const real32_T b_P_track_left_points[600], const int32_T
  nm1d2, emxArray_real32_T_c11_car0_T x)
{
  if (static_cast<int32_T>(mwGetGlobalThreadIndex()) < 1) {
    x.data[nm1d2] = (b_P_track_left_points[0] + ds1) / 2.0F;
  }
}

static __global__ __launch_bounds__(32, 1) void c11_car0_c5_c11_car0_kernel19
  (emxArray_real32_T_c11_car0_T x)
{
  if (static_cast<int32_T>(mwGetGlobalThreadIndex()) < 1) {
    x.data[0] = CUDART_NAN_F;
  }
}

static __global__ __launch_bounds__(32, 1) void c11_car0_c5_c11_car0_kernel18
  (emxArray_real32_T_c11_car0_T x)
{
  if (static_cast<int32_T>(mwGetGlobalThreadIndex()) < 1) {
    x.data[0] = CUDART_NAN_F;
  }
}

static __global__ __launch_bounds__(32, 1) void c11_car0_c5_c11_car0_kernel17
  (emxArray_real32_T_c11_car0_T x)
{
  if (static_cast<int32_T>(mwGetGlobalThreadIndex()) < 1) {
    x.data[0] = CUDART_NAN_F;
  }
}

static __global__ __launch_bounds__(32, 1) void c11_car0_c5_c11_car0_kernel16
  (emxArray_real32_T_c11_car0_T x)
{
  if (static_cast<int32_T>(mwGetGlobalThreadIndex()) < 1) {
    x.data[0] = CUDART_NAN_F;
  }
}

static __global__ __launch_bounds__(32, 1) void c11_car0_c5_c11_car0_kernel1
  (emxArray_real32_T_c11_car0_T x)
{
  if (static_cast<int32_T>(mwGetGlobalThreadIndex()) < 1) {
    x.data[0] = CUDART_NAN_F;
  }
}

void c11_car0::c_gpuEmxMemcpyGpuToCpu_real32_T(emxArray_real32_T_c11_car0_T *cpu,
  const emxArray_real32_T_c11_car0_T *gpu)
{
  int32_T actualSize;
  int32_T i;
  actualSize = 1;
  for (i = 0; i < cpu->numDimensions; i++) {
    actualSize *= cpu->size[i];
  }

  c11_car0_checkCudaError_d(cudaMemcpy(cpu->data, gpu->data,
    static_cast<uint32_T>(actualSize) * sizeof(real32_T), cudaMemcpyDeviceToHost),
    __FILE__, __LINE__);
}

static __global__ __launch_bounds__(32, 1) void c11_car0_c5_c11_car0_kernel3(
  const real32_T b_P_track_left_coefs[1600], const int32_T s, real32_T c[8])
{
  int32_T f_k;
  f_k = static_cast<int32_T>(mwGetGlobalThreadIndex());
  if (f_k < 4) {
    int32_T c_tmp;
    c_tmp = 400 * f_k + s;
    f_k <<= 1;
    c[f_k] = b_P_track_left_coefs[c_tmp - 1];
    c[f_k + 1] = b_P_track_left_coefs[c_tmp];
  }
}

static __global__ __launch_bounds__(32, 1) void c11_car0_c5_c11_car0_kernel4(
  const real32_T x, const real32_T c_x, const int32_T n,
  emxArray_real32_T_c11_car0_T s)
{
  if (static_cast<int32_T>(mwGetGlobalThreadIndex()) < 1) {
    s.data[(n << 1) + 1] = c_x;
    s.data[n << 1] = x;
  }
}

void c11_car0::c_gpuEmxMemcpyCpuToGpu_real32_T(emxArray_real32_T_c11_car0_T *gpu,
  const emxArray_real32_T_c11_car0_T *cpu)
{
  int32_T actualSize;
  int32_T i;
  actualSize = 1;
  for (i = 0; i < cpu->numDimensions; i++) {
    actualSize *= cpu->size[i];
  }

  c11_car0_checkCudaError_d(cudaMemcpy(gpu->data, cpu->data,
    static_cast<uint32_T>(actualSize) * sizeof(real32_T), cudaMemcpyHostToDevice),
    __FILE__, __LINE__);
}

static __global__ __launch_bounds__(32, 1) void c11_car0_c5_c11_car0_kernel12(
  const real32_T ds1, const int32_T ia, emxArray_real32_T_c11_car0_T x)
{
  if (static_cast<int32_T>(mwGetGlobalThreadIndex()) < 1) {
    x.data[ia - 1] = ds1;
  }
}

static __global__ __launch_bounds__(32, 1) void c11_car0_c5_c11_car0_kernel15(
  const real32_T ds1, const real32_T kd, const real32_T b_P_track_right_points
  [600], const int32_T nm1d2, emxArray_real32_T_c11_car0_T x)
{
  if (static_cast<int32_T>(mwGetGlobalThreadIndex()) < 1) {
    x.data[nm1d2] = b_P_track_right_points[0] + kd;
    x.data[nm1d2 + 1] = ds1 - kd;
  }
}

static __global__ __launch_bounds__(32, 1) void c11_car0_c5_c11_car0_kernel14(
  const real32_T ds1, const real32_T b_P_track_right_points[600], const int32_T
  nm1d2, emxArray_real32_T_c11_car0_T x)
{
  if (static_cast<int32_T>(mwGetGlobalThreadIndex()) < 1) {
    x.data[nm1d2] = (b_P_track_right_points[0] + ds1) / 2.0F;
  }
}

static __global__ __launch_bounds__(32, 1) void c11_car0_c5_c11_car0_kernel6(
  const real32_T b_P_track_right_coefs[1600], const int32_T s, real32_T c[8])
{
  int32_T f_k;
  f_k = static_cast<int32_T>(mwGetGlobalThreadIndex());
  if (f_k < 4) {
    int32_T c_tmp;
    c_tmp = 400 * f_k + s;
    f_k <<= 1;
    c[f_k] = b_P_track_right_coefs[c_tmp - 1];
    c[f_k + 1] = b_P_track_right_coefs[c_tmp];
  }
}

static __global__ __launch_bounds__(32, 1) void c11_car0_c5_c11_car0_kernel7(
  const real32_T x, const real32_T c_x, const int32_T n,
  emxArray_real32_T_c11_car0_T s)
{
  if (static_cast<int32_T>(mwGetGlobalThreadIndex()) < 1) {
    s.data[(n << 1) + 1] = c_x;
    s.data[n << 1] = x;
  }
}

void c11_car0::c11_car0_emxFree_real32_T(emxArray_real32_T_c11_car0_T
  **pEmxArray)
{
  if (*pEmxArray != static_cast<emxArray_real32_T_c11_car0_T *>(nullptr)) {
    if (((*pEmxArray)->data != static_cast<real32_T *>(nullptr)) && (*pEmxArray
        )->canFreeData) {
      std::free((*pEmxArray)->data);
    }

    std::free((*pEmxArray)->size);
    std::free(*pEmxArray);
    *pEmxArray = static_cast<emxArray_real32_T_c11_car0_T *>(nullptr);
  }
}

// Function for MATLAB Function: '<S8>/ObsGrid'
int64_T c11_car0::c11_car0_computeEndIdx(int64_T start_0, int64_T end, int64_T
  stride)
{
  int64_T newEnd;
  newEnd = -1L;
  if ((stride > 0L) && (start_0 <= end)) {
    newEnd = (end - start_0) / stride;
  } else if ((stride < 0L) && (end <= start_0)) {
    newEnd = (start_0 - end) / -stride;
  }

  return newEnd;
}

void c11_car0::c11_car0_gpuEmxFree_real32_T(emxArray_real32_T_c11_car0_T *gpu)
{
  if (gpu->data != (void *)4207599121UL) {
    c11_car0_checkCudaError_d(cudaFree(gpu->data), __FILE__, __LINE__);
  }

  std::free(gpu->size);
}

static __global__ __launch_bounds__(1024, 1) void c11_car0_c5_c11_car0_kernel2(
  const int32_T tmp, emxArray_real32_T_c11_car0_T s)
{
  uint64_T gStride;
  uint64_T gThreadId;
  uint64_T loopEnd;
  gThreadId = mwGetGlobalThreadIndex();
  gStride = mwGetTotalThreadsLaunched();
  loopEnd = static_cast<uint64_T>(tmp);
  for (uint64_T idx{gThreadId}; idx <= loopEnd; idx += gStride) {
    s.data[static_cast<int32_T>(idx)] = 0.0F;
  }
}

static __global__ __launch_bounds__(1024, 1) void c11_car0_c5_c11_car0_kernel5(
  const int32_T tmp, emxArray_real32_T_c11_car0_T s)
{
  uint64_T gStride;
  uint64_T gThreadId;
  uint64_T loopEnd;
  gThreadId = mwGetGlobalThreadIndex();
  gStride = mwGetTotalThreadsLaunched();
  loopEnd = static_cast<uint64_T>(tmp);
  for (uint64_T idx{gThreadId}; idx <= loopEnd; idx += gStride) {
    s.data[static_cast<int32_T>(idx)] = 0.0F;
  }
}

static __global__ __launch_bounds__(1024, 1) void c11_car0_c5_c11_car0_kernel8(
  const real_T ndbl, const real32_T b_lap, const int32_T n,
  emxArray_real32_T_c11_car0_T x)
{
  uint64_T gStride;
  uint64_T gThreadId;
  uint64_T loopEnd;
  gThreadId = mwGetGlobalThreadIndex();
  gStride = mwGetTotalThreadsLaunched();
  loopEnd = static_cast<uint64_T>(n);
  for (uint64_T idx{gThreadId}; idx <= loopEnd; idx += gStride) {
    x.data[static_cast<int32_T>(idx)] = static_cast<real32_T>(static_cast<real_T>
      (b_lap) * static_cast<real_T>(static_cast<int32_T>(idx)) + ndbl);
  }
}

static __global__ __launch_bounds__(1024, 1) void c11_car0_c5_c11_car0_kernel9(
  const real_T ndbl, const real32_T b_lap, const int32_T n,
  emxArray_real32_T_c11_car0_T x)
{
  uint64_T gStride;
  uint64_T gThreadId;
  uint64_T loopEnd;
  gThreadId = mwGetGlobalThreadIndex();
  gStride = mwGetTotalThreadsLaunched();
  loopEnd = static_cast<uint64_T>(n);
  for (uint64_T idx{gThreadId}; idx <= loopEnd; idx += gStride) {
    x.data[static_cast<int32_T>(idx)] = static_cast<real32_T>(static_cast<real_T>
      (b_lap) * static_cast<real_T>(static_cast<int32_T>(idx)) + ndbl);
  }
}

static __global__ __launch_bounds__(1024, 1) void c11_car0_c5_c11_car0_kernel10(
  const real_T ndbl, const real32_T b_lap, const int32_T n,
  emxArray_real32_T_c11_car0_T x)
{
  uint64_T gStride;
  uint64_T gThreadId;
  uint64_T loopEnd;
  gThreadId = mwGetGlobalThreadIndex();
  gStride = mwGetTotalThreadsLaunched();
  loopEnd = static_cast<uint64_T>(n);
  for (uint64_T idx{gThreadId}; idx <= loopEnd; idx += gStride) {
    x.data[static_cast<int32_T>(idx)] = static_cast<real32_T>(static_cast<real_T>
      (b_lap) * static_cast<real_T>(static_cast<int32_T>(idx)) + ndbl);
  }
}

static __global__ __launch_bounds__(1024, 1) void c11_car0_c5_c11_car0_kernel11(
  const int32_T ia, const int32_T nm1d2, const int32_T n,
  emxArray_real32_T_c11_car0_T x)
{
  uint64_T gStride;
  uint64_T gThreadId;
  uint64_T loopEnd;
  gThreadId = mwGetGlobalThreadIndex();
  gStride = mwGetTotalThreadsLaunched();
  loopEnd = static_cast<uint64_T>(n);
  for (uint64_T idx{gThreadId}; idx <= loopEnd; idx += gStride) {
    x.data[static_cast<int32_T>(idx)] = static_cast<real32_T>
      (static_cast<int32_T>(idx) * nm1d2 + ia);
  }
}

static __global__ __launch_bounds__(1024, 1) void c11_car0_c5_c11_car0_kernel13(
  const real32_T ds1, const int32_T ia, const real32_T b_P_track_right_points
  [600], const real32_T b_lap, const int32_T tmp, emxArray_real32_T_c11_car0_T x)
{
  uint64_T gStride;
  uint64_T gThreadId;
  uint64_T loopEnd;
  gThreadId = mwGetGlobalThreadIndex();
  gStride = mwGetTotalThreadsLaunched();
  loopEnd = static_cast<uint64_T>(tmp);
  for (uint64_T idx{gThreadId}; idx <= loopEnd; idx += gStride) {
    real32_T kd;
    kd = static_cast<real32_T>(static_cast<int32_T>(idx) + 1) * b_lap;
    x.data[static_cast<int32_T>(idx) + 1] = b_P_track_right_points[0] + kd;
    x.data[(ia - static_cast<int32_T>(idx)) - 2] = ds1 - kd;
  }
}

static __global__ __launch_bounds__(1024, 1) void c11_car0_c5_c11_car0_kernel20(
  const real_T ndbl, const real32_T b_lap, const int32_T n,
  emxArray_real32_T_c11_car0_T x)
{
  uint64_T gStride;
  uint64_T gThreadId;
  uint64_T loopEnd;
  gThreadId = mwGetGlobalThreadIndex();
  gStride = mwGetTotalThreadsLaunched();
  loopEnd = static_cast<uint64_T>(n);
  for (uint64_T idx{gThreadId}; idx <= loopEnd; idx += gStride) {
    x.data[static_cast<int32_T>(idx)] = static_cast<real32_T>(static_cast<real_T>
      (b_lap) * static_cast<real_T>(static_cast<int32_T>(idx)) + ndbl);
  }
}

static __global__ __launch_bounds__(1024, 1) void c11_car0_c5_c11_car0_kernel21(
  const real_T ndbl, const real32_T b_lap, const int32_T n,
  emxArray_real32_T_c11_car0_T x)
{
  uint64_T gStride;
  uint64_T gThreadId;
  uint64_T loopEnd;
  gThreadId = mwGetGlobalThreadIndex();
  gStride = mwGetTotalThreadsLaunched();
  loopEnd = static_cast<uint64_T>(n);
  for (uint64_T idx{gThreadId}; idx <= loopEnd; idx += gStride) {
    x.data[static_cast<int32_T>(idx)] = static_cast<real32_T>(static_cast<real_T>
      (b_lap) * static_cast<real_T>(static_cast<int32_T>(idx)) + ndbl);
  }
}

static __global__ __launch_bounds__(1024, 1) void c11_car0_c5_c11_car0_kernel22(
  const real_T ndbl, const real32_T b_lap, const int32_T n,
  emxArray_real32_T_c11_car0_T x)
{
  uint64_T gStride;
  uint64_T gThreadId;
  uint64_T loopEnd;
  gThreadId = mwGetGlobalThreadIndex();
  gStride = mwGetTotalThreadsLaunched();
  loopEnd = static_cast<uint64_T>(n);
  for (uint64_T idx{gThreadId}; idx <= loopEnd; idx += gStride) {
    x.data[static_cast<int32_T>(idx)] = static_cast<real32_T>(static_cast<real_T>
      (b_lap) * static_cast<real_T>(static_cast<int32_T>(idx)) + ndbl);
  }
}

static __global__ __launch_bounds__(1024, 1) void c11_car0_c5_c11_car0_kernel23(
  const int32_T ia, const int32_T nm1d2, const int32_T n,
  emxArray_real32_T_c11_car0_T x)
{
  uint64_T gStride;
  uint64_T gThreadId;
  uint64_T loopEnd;
  gThreadId = mwGetGlobalThreadIndex();
  gStride = mwGetTotalThreadsLaunched();
  loopEnd = static_cast<uint64_T>(n);
  for (uint64_T idx{gThreadId}; idx <= loopEnd; idx += gStride) {
    x.data[static_cast<int32_T>(idx)] = static_cast<real32_T>
      (static_cast<int32_T>(idx) * nm1d2 + ia);
  }
}

static __global__ __launch_bounds__(1024, 1) void c11_car0_c5_c11_car0_kernel26(
  const real32_T ds1, const int32_T ia, const real32_T b_P_track_left_points[600],
  const real32_T b_lap, const int32_T tmp, emxArray_real32_T_c11_car0_T x)
{
  uint64_T gStride;
  uint64_T gThreadId;
  uint64_T loopEnd;
  gThreadId = mwGetGlobalThreadIndex();
  gStride = mwGetTotalThreadsLaunched();
  loopEnd = static_cast<uint64_T>(tmp);
  for (uint64_T idx{gThreadId}; idx <= loopEnd; idx += gStride) {
    real32_T kd;
    kd = static_cast<real32_T>(static_cast<int32_T>(idx) + 1) * b_lap;
    x.data[static_cast<int32_T>(idx) + 1] = b_P_track_left_points[0] + kd;
    x.data[(ia - static_cast<int32_T>(idx)) - 2] = ds1 - kd;
  }
}

// Function for MATLAB Function: '<S8>/ObsGrid'
void c11_car0::c11_car0_c5_c11_car0(uint8_T carid, const
  SL_Bus_mbmadmsgs_CarOutputsExt outputsext[2], const real32_T b_P_grid_window[4],
  const real32_T b_P_track_size[2], uint32_T b_P_track_right_breakslen, const
  real32_T cpu_b_P_track_right_points[600], const real32_T
  cpu_b_P_track_right_coefs[1600], uint32_T b_P_track_left_breakslen, const
  real32_T cpu_b_P_track_left_points[600], const real32_T
  cpu_b_P_track_left_coefs[1600], real32_T b_P_grid_ds, uint8_T grid[225],
  boolean_T *crash)
{
  dim3 block;
  dim3 grid_0;
  emxArray_real32_T_c11_car0_T *cpu_s;
  emxArray_real32_T_c11_car0_T *cpu_x;
  real32_T (*gpu_b_P_track_left_coefs)[1600];
  real32_T (*gpu_b_P_track_right_coefs)[1600];
  real32_T (*gpu_b_P_track_left_points)[600];
  real32_T (*gpu_b_P_track_right_points)[600];
  real32_T (*gpu_c)[8];
  boolean_T guard1;
  boolean_T validLaunchParams;
  c11_car0_checkCudaError_d(cudaMalloc(&gpu_c, 32UL), __FILE__, __LINE__);
  c11_car0_gpuEmxReset_real32_T(&c11_car0_B.gpu_s);
  c11_car0_gpuEmxReset_real32_T(&c11_car0_B.gpu_x);
  c11_car0_checkCudaError_d(cudaMalloc(&gpu_b_P_track_left_coefs, 6400UL),
    __FILE__, __LINE__);
  c11_car0_checkCudaError_d(cudaMalloc(&gpu_b_P_track_left_points, 2400UL),
    __FILE__, __LINE__);
  c11_car0_checkCudaError_d(cudaMalloc(&gpu_b_P_track_right_coefs, 6400UL),
    __FILE__, __LINE__);
  c11_car0_checkCudaError_d(cudaMalloc(&gpu_b_P_track_right_points, 2400UL),
    __FILE__, __LINE__);
  c11_car0_B.x_outdatedOnCpu = false;
  c11_car0_B.x_outdatedOnGpu = false;
  c11_car0_B.b_P_track_left_coefs_outdatedOn = true;
  c11_car0_B.b_P_track_right_coefs_outdatedO = true;
  if (!c11_car0_DW.obsgrid_not_empty) {
    c11_car0_DW.obsgrid.worldgrid.ds = b_P_grid_ds;
    c11_car0_B.ds1 = std::ceil(b_P_track_size[0] / b_P_grid_ds);
    c11_car0_B.b_lap = std::ceil(b_P_track_size[1] / b_P_grid_ds);
    if (c11_car0_B.ds1 < 4.2949673E+9F) {
      if (c11_car0_B.ds1 >= 0.0F) {
        c11_car0_DW.obsgrid.worldgrid.sizeQ[0] = static_cast<uint32_T>
          (c11_car0_B.ds1);
      } else {
        c11_car0_DW.obsgrid.worldgrid.sizeQ[0] = 0U;
      }
    } else {
      c11_car0_DW.obsgrid.worldgrid.sizeQ[0] = MAX_uint32_T;
    }

    if (c11_car0_B.b_lap < 4.2949673E+9F) {
      if (c11_car0_B.b_lap >= 0.0F) {
        c11_car0_DW.obsgrid.worldgrid.sizeQ[1] = static_cast<uint32_T>
          (c11_car0_B.b_lap);
      } else {
        c11_car0_DW.obsgrid.worldgrid.sizeQ[1] = 0U;
      }
    } else {
      c11_car0_DW.obsgrid.worldgrid.sizeQ[1] = MAX_uint32_T;
    }

    c11_car0_B.s = c11_car0_DW.obsgrid.worldgrid.grid->size[0] *
      c11_car0_DW.obsgrid.worldgrid.grid->size[1];
    c11_car0_DW.obsgrid.worldgrid.grid->size[0] = static_cast<int32_T>
      (c11_car0_DW.obsgrid.worldgrid.sizeQ[1]);
    c11_car0_DW.obsgrid.worldgrid.grid->size[1] = static_cast<int32_T>
      (c11_car0_DW.obsgrid.worldgrid.sizeQ[0]);
    c11_c_emxEnsureCapacity_uint8_T(c11_car0_DW.obsgrid.worldgrid.grid,
      c11_car0_B.s);
    c11_car0_B.n = static_cast<int32_T>(c11_car0_DW.obsgrid.worldgrid.sizeQ[1]) *
      static_cast<int32_T>(c11_car0_DW.obsgrid.worldgrid.sizeQ[0]);
    for (c11_car0_B.s = 0; c11_car0_B.s < c11_car0_B.n; c11_car0_B.s++) {
      c11_car0_DW.obsgrid.worldgrid.grid->data[c11_car0_B.s] = 0U;
    }

    c11_car0_B.breakslen_tmp = b_P_track_left_breakslen;
    c11_car0_B.b_lap = c11_car0_DW.obsgrid.worldgrid.ds * 0.5F;
    c11_car0_emxInit_real32_T(&cpu_x, 2);
    if (std::isnan(cpu_b_P_track_left_points[0])) {
      c11_car0_B.s = cpu_x->size[0] * cpu_x->size[1];
      cpu_x->size[0] = 1;
      cpu_x->size[1] = 1;
      c11__emxEnsureCapacity_real32_T(cpu_x, c11_car0_B.s);
      c_gpuEmxEnsureCapacity_real32_T(cpu_x, &c11_car0_B.gpu_x, true);
      c11_car0_c5_c11_car0_kernel1<<<dim3(1U, 1U, 1U), dim3(32U, 1U, 1U)>>>
        (c11_car0_B.gpu_x);
      c11_car0_B.x_outdatedOnCpu = true;
    } else if (std::isnan(c11_car0_B.b_lap)) {
      c11_car0_B.s = cpu_x->size[0] * cpu_x->size[1];
      cpu_x->size[0] = 1;
      cpu_x->size[1] = 1;
      c11__emxEnsureCapacity_real32_T(cpu_x, c11_car0_B.s);
      c_gpuEmxEnsureCapacity_real32_T(cpu_x, &c11_car0_B.gpu_x, true);
      c11_car0_c5_c11_car0_kernel16<<<dim3(1U, 1U, 1U), dim3(32U, 1U, 1U)>>>
        (c11_car0_B.gpu_x);
      c11_car0_B.x_outdatedOnCpu = true;
    } else {
      c11_car0_B.ia = (static_cast<int32_T>(b_P_track_left_breakslen) - 1) * 3;
      c11_car0_B.ds1 = cpu_b_P_track_left_points[c11_car0_B.ia];
      if (std::isnan(c11_car0_B.ds1)) {
        c11_car0_B.s = cpu_x->size[0] * cpu_x->size[1];
        cpu_x->size[0] = 1;
        cpu_x->size[1] = 1;
        c11__emxEnsureCapacity_real32_T(cpu_x, c11_car0_B.s);
        c_gpuEmxEnsureCapacity_real32_T(cpu_x, &c11_car0_B.gpu_x, true);
        c11_car0_c5_c11_car0_kernel17<<<dim3(1U, 1U, 1U), dim3(32U, 1U, 1U)>>>
          (c11_car0_B.gpu_x);
        c11_car0_B.x_outdatedOnCpu = true;
      } else if (c11_car0_B.b_lap == 0.0F) {
        cpu_x->size[0] = 1;
        cpu_x->size[1] = 0;
      } else if ((cpu_b_P_track_left_points[0] < c11_car0_B.ds1) &&
                 (c11_car0_B.b_lap < 0.0F)) {
        cpu_x->size[0] = 1;
        cpu_x->size[1] = 0;
      } else if ((c11_car0_B.ds1 < cpu_b_P_track_left_points[0]) &&
                 (c11_car0_B.b_lap > 0.0F)) {
        cpu_x->size[0] = 1;
        cpu_x->size[1] = 0;
      } else {
        guard1 = false;
        if (std::isinf(cpu_b_P_track_left_points[0]) || std::isinf
            (c11_car0_B.ds1)) {
          if (std::isinf(c11_car0_B.b_lap)) {
            c11_car0_B.s = cpu_x->size[0] * cpu_x->size[1];
            cpu_x->size[0] = 1;
            cpu_x->size[1] = 1;
            c11__emxEnsureCapacity_real32_T(cpu_x, c11_car0_B.s);
            c_gpuEmxEnsureCapacity_real32_T(cpu_x, &c11_car0_B.gpu_x, true);
            c11_car0_c5_c11_car0_kernel18<<<dim3(1U, 1U, 1U), dim3(32U, 1U, 1U)>>>
              (c11_car0_B.gpu_x);
            c11_car0_B.x_outdatedOnCpu = true;
          } else if (c11_car0_B.ds1 == cpu_b_P_track_left_points[0]) {
            c11_car0_B.s = cpu_x->size[0] * cpu_x->size[1];
            cpu_x->size[0] = 1;
            cpu_x->size[1] = 1;
            c11__emxEnsureCapacity_real32_T(cpu_x, c11_car0_B.s);
            c_gpuEmxEnsureCapacity_real32_T(cpu_x, &c11_car0_B.gpu_x, true);
            c11_car0_c5_c11_car0_kernel19<<<dim3(1U, 1U, 1U), dim3(32U, 1U, 1U)>>>
              (c11_car0_B.gpu_x);
            c11_car0_B.x_outdatedOnCpu = true;
          } else {
            guard1 = true;
          }
        } else {
          guard1 = true;
        }

        if (guard1) {
          if (std::isinf(c11_car0_B.b_lap)) {
            c11_car0_B.s = cpu_x->size[0] * cpu_x->size[1];
            cpu_x->size[0] = 1;
            cpu_x->size[1] = 1;
            c11__emxEnsureCapacity_real32_T(cpu_x, c11_car0_B.s);
            cpu_x->data[0] = cpu_b_P_track_left_points[0];
            c11_car0_B.x_outdatedOnGpu = true;
          } else {
            c11_car0_B.x = std::floor(cpu_b_P_track_left_points[0]);
            if ((c11_car0_B.x == cpu_b_P_track_left_points[0]) && (std::floor
                 (c11_car0_B.b_lap) == c11_car0_B.b_lap)) {
              if (std::abs(cpu_b_P_track_left_points[0]) >= 1.07374182E+9F) {
                c11_car0_B.s = cpu_x->size[0] * cpu_x->size[1];
                cpu_x->size[0] = 1;
                c11_car0_B.n = static_cast<int32_T>((static_cast<real_T>
                  (c11_car0_B.ds1) - cpu_b_P_track_left_points[0]) /
                  c11_car0_B.b_lap);
                cpu_x->size[1] = c11_car0_B.n + 1;
                c11__emxEnsureCapacity_real32_T(cpu_x, c11_car0_B.s);
                mwGetLaunchParameters1D(c11_car0_computeNumIters(c11_car0_B.n),
                  &c11_car0_B.grid_m, &c11_car0_B.block, 65535U);
                c_gpuEmxEnsureCapacity_real32_T(cpu_x, &c11_car0_B.gpu_x, true);
                grid_0 = c11_car0_B.grid_m;
                block = c11_car0_B.block;
                validLaunchParams = mwValidateLaunchParameters(grid_0, block);
                if (validLaunchParams) {
                  c11_car0_c5_c11_car0_kernel20<<<grid_0, block>>>(static_cast<
                    real_T>(cpu_b_P_track_left_points[0]), c11_car0_B.b_lap,
                    c11_car0_B.n, c11_car0_B.gpu_x);
                }

                c11_car0_B.x_outdatedOnCpu = true;
              } else if (std::abs(c11_car0_B.b_lap) >= 1.07374182E+9F) {
                c11_car0_B.s = cpu_x->size[0] * cpu_x->size[1];
                cpu_x->size[0] = 1;
                c11_car0_B.n = static_cast<int32_T>((static_cast<real_T>
                  (c11_car0_B.ds1) - cpu_b_P_track_left_points[0]) /
                  c11_car0_B.b_lap);
                cpu_x->size[1] = c11_car0_B.n + 1;
                c11__emxEnsureCapacity_real32_T(cpu_x, c11_car0_B.s);
                mwGetLaunchParameters1D(c11_car0_computeNumIters(c11_car0_B.n),
                  &c11_car0_B.grid_m, &c11_car0_B.block, 65535U);
                c_gpuEmxEnsureCapacity_real32_T(cpu_x, &c11_car0_B.gpu_x, true);
                grid_0 = c11_car0_B.grid_m;
                block = c11_car0_B.block;
                validLaunchParams = mwValidateLaunchParameters(grid_0, block);
                if (validLaunchParams) {
                  c11_car0_c5_c11_car0_kernel21<<<grid_0, block>>>(static_cast<
                    real_T>(cpu_b_P_track_left_points[0]), c11_car0_B.b_lap,
                    c11_car0_B.n, c11_car0_B.gpu_x);
                }

                c11_car0_B.x_outdatedOnCpu = true;
              } else if (std::abs(c11_car0_B.ds1) >= 1.07374182E+9F) {
                c11_car0_B.s = cpu_x->size[0] * cpu_x->size[1];
                cpu_x->size[0] = 1;
                c11_car0_B.n = static_cast<int32_T>((static_cast<real_T>
                  (c11_car0_B.ds1) - cpu_b_P_track_left_points[0]) /
                  c11_car0_B.b_lap);
                cpu_x->size[1] = c11_car0_B.n + 1;
                c11__emxEnsureCapacity_real32_T(cpu_x, c11_car0_B.s);
                mwGetLaunchParameters1D(c11_car0_computeNumIters(c11_car0_B.n),
                  &c11_car0_B.grid_m, &c11_car0_B.block, 65535U);
                c_gpuEmxEnsureCapacity_real32_T(cpu_x, &c11_car0_B.gpu_x, true);
                grid_0 = c11_car0_B.grid_m;
                block = c11_car0_B.block;
                validLaunchParams = mwValidateLaunchParameters(grid_0, block);
                if (validLaunchParams) {
                  c11_car0_c5_c11_car0_kernel22<<<grid_0, block>>>(static_cast<
                    real_T>(cpu_b_P_track_left_points[0]), c11_car0_B.b_lap,
                    c11_car0_B.n, c11_car0_B.gpu_x);
                }

                c11_car0_B.x_outdatedOnCpu = true;
              } else {
                c11_car0_B.n = div_s32(static_cast<int32_T>(std::trunc
                  (c11_car0_B.ds1)) - static_cast<int32_T>(c11_car0_B.x),
                  static_cast<int32_T>(c11_car0_B.b_lap));
                c11_car0_B.s = cpu_x->size[0] * cpu_x->size[1];
                cpu_x->size[0] = 1;
                cpu_x->size[1] = c11_car0_B.n + 1;
                c11__emxEnsureCapacity_real32_T(cpu_x, c11_car0_B.s);
                mwGetLaunchParameters1D(c11_car0_computeNumIters(c11_car0_B.n),
                  &c11_car0_B.grid_m, &c11_car0_B.block, 65535U);
                c_gpuEmxEnsureCapacity_real32_T(cpu_x, &c11_car0_B.gpu_x, true);
                grid_0 = c11_car0_B.grid_m;
                block = c11_car0_B.block;
                validLaunchParams = mwValidateLaunchParameters(grid_0, block);
                if (validLaunchParams) {
                  c11_car0_c5_c11_car0_kernel23<<<grid_0, block>>>(static_cast<
                    int32_T>(c11_car0_B.x), static_cast<int32_T>
                    (c11_car0_B.b_lap), c11_car0_B.n, c11_car0_B.gpu_x);
                }

                c11_car0_B.x_outdatedOnCpu = true;
              }
            } else {
              c11_car0_B.ndbl = std::floor((static_cast<real_T>(c11_car0_B.ds1)
                - cpu_b_P_track_left_points[0]) / c11_car0_B.b_lap + 0.5);
              c11_car0_B.apnd = c11_car0_B.ndbl * c11_car0_B.b_lap +
                cpu_b_P_track_left_points[0];
              if (c11_car0_B.b_lap > 0.0F) {
                c11_car0_B.cdiff = c11_car0_B.apnd - c11_car0_B.ds1;
              } else {
                c11_car0_B.cdiff = c11_car0_B.ds1 - c11_car0_B.apnd;
              }

              if (std::abs(c11_car0_B.cdiff) < std::fmax(std::abs
                   (static_cast<real_T>(cpu_b_P_track_left_points[0])), std::abs
                   (static_cast<real_T>(c11_car0_B.ds1))) * 2.384185791015625E-7)
              {
                c11_car0_B.ndbl++;
                c11_car0_B.ds1 = cpu_b_P_track_left_points[c11_car0_B.ia];
              } else if (c11_car0_B.cdiff > 0.0) {
                c11_car0_B.ds1 = static_cast<real32_T>((c11_car0_B.ndbl - 1.0) *
                  c11_car0_B.b_lap + cpu_b_P_track_left_points[0]);
              } else {
                c11_car0_B.ndbl++;
                c11_car0_B.ds1 = static_cast<real32_T>(c11_car0_B.apnd);
              }

              if (c11_car0_B.ndbl >= 0.0) {
                c11_car0_B.ia = static_cast<int32_T>(c11_car0_B.ndbl);
              } else {
                c11_car0_B.ia = 0;
              }

              c11_car0_B.s = cpu_x->size[0] * cpu_x->size[1];
              cpu_x->size[0] = 1;
              cpu_x->size[1] = c11_car0_B.ia;
              c11__emxEnsureCapacity_real32_T(cpu_x, c11_car0_B.s);
              if (c11_car0_B.ia > 0) {
                c_gpuEmxEnsureCapacity_real32_T(cpu_x, &c11_car0_B.gpu_x, true);
                c11_car0_checkCudaError_d(cudaMemcpy(*gpu_b_P_track_left_points,
                  cpu_b_P_track_left_points, 2400UL, cudaMemcpyHostToDevice),
                  __FILE__, __LINE__);
                c11_car0_c5_c11_car0_kernel24<<<dim3(1U, 1U, 1U), dim3(32U, 1U,
                  1U)>>>(*gpu_b_P_track_left_points, c11_car0_B.gpu_x);
                c11_car0_B.x_outdatedOnCpu = true;
                if (c11_car0_B.ia > 1) {
                  c11_car0_c5_c11_car0_kernel25<<<dim3(1U, 1U, 1U), dim3(32U, 1U,
                    1U)>>>(c11_car0_B.ds1, c11_car0_B.ia, c11_car0_B.gpu_x);
                  c11_car0_B.nm1d2 = (c11_car0_B.ia - 1) / 2;
                  mwGetLaunchParameters1D(c11_car0_computeNumIters
                    (c11_car0_B.nm1d2 - 2), &c11_car0_B.grid_m,
                    &c11_car0_B.block, 65535U);
                  grid_0 = c11_car0_B.grid_m;
                  block = c11_car0_B.block;
                  validLaunchParams = mwValidateLaunchParameters(grid_0, block);
                  if (validLaunchParams) {
                    c11_car0_c5_c11_car0_kernel26<<<grid_0, block>>>
                      (c11_car0_B.ds1, c11_car0_B.ia, *gpu_b_P_track_left_points,
                       c11_car0_B.b_lap, c11_car0_B.nm1d2 - 2, c11_car0_B.gpu_x);
                  }

                  if (c11_car0_B.nm1d2 << 1 == c11_car0_B.ia - 1) {
                    c11_car0_c5_c11_car0_kernel27<<<dim3(1U, 1U, 1U), dim3(32U,
                      1U, 1U)>>>(c11_car0_B.ds1, *gpu_b_P_track_left_points,
                                 c11_car0_B.nm1d2, c11_car0_B.gpu_x);
                  } else {
                    c11_car0_c5_c11_car0_kernel28<<<dim3(1U, 1U, 1U), dim3(32U,
                      1U, 1U)>>>(c11_car0_B.ds1, static_cast<real32_T>
                                 (c11_car0_B.nm1d2) * c11_car0_B.b_lap,
                                 *gpu_b_P_track_left_points, c11_car0_B.nm1d2,
                                 c11_car0_B.gpu_x);
                  }
                }
              }
            }
          }
        }
      }
    }

    c11_car0_B.lap = 0.0F;
    c11_car0_B.ds1 = cpu_b_P_track_left_points[(static_cast<int32_T>
      (b_P_track_left_breakslen) - 1) * 3];
    if (c11_car0_B.x_outdatedOnCpu) {
      c_gpuEmxMemcpyGpuToCpu_real32_T(cpu_x, &c11_car0_B.gpu_x);
    }

    if (cpu_x->data[0] > c11_car0_B.ds1) {
      c11_car0_B.lap = 1.0F;
    }

    c11_car0_B.x_outdatedOnCpu = false;
    c11_car0_B.c_x = cpu_x->data[0] - c11_car0_B.ds1 * c11_car0_B.lap;
    c11_car0_B.nm1d2 = 1;
    if (b_P_track_left_breakslen > 2147483647U) {
      c11_car0_B.breakslen_tmp = 2147483647U;
    }

    c11_car0_B.n = static_cast<int32_T>(c11_car0_B.breakslen_tmp);
    while (c11_car0_B.nm1d2 < c11_car0_B.n - 1) {
      if ((c11_car0_B.nm1d2 < 0) && (c11_car0_B.n < MIN_int32_T
           - c11_car0_B.nm1d2)) {
        c11_car0_B.ia = MIN_int32_T;
      } else if ((c11_car0_B.nm1d2 > 0) && (c11_car0_B.n > MAX_int32_T
                  - c11_car0_B.nm1d2)) {
        c11_car0_B.ia = MAX_int32_T;
      } else {
        c11_car0_B.ia = c11_car0_B.nm1d2 + c11_car0_B.n;
      }

      c11_car0_B.ia = static_cast<int32_T>(std::floor(static_cast<real32_T>
        (c11_car0_B.ia) / 2.0F));
      c11_car0_B.x = cpu_b_P_track_left_points[(c11_car0_B.ia - 1) * 3];
      if (c11_car0_B.c_x >= c11_car0_B.x) {
        c11_car0_B.nm1d2 = c11_car0_B.ia;
      } else if (c11_car0_B.c_x < c11_car0_B.x) {
        c11_car0_B.n = c11_car0_B.ia;
      }
    }

    c11_car0_B.ia = c11_car0_B.nm1d2;
    c11_car0_emxInit_real32_T(&cpu_s, 2);
    c11_car0_B.s = cpu_s->size[0] * cpu_s->size[1];
    cpu_s->size[0] = 2;
    c11_car0_B.nm1d2 = cpu_x->size[1];
    cpu_s->size[1] = cpu_x->size[1];
    c11__emxEnsureCapacity_real32_T(cpu_s, c11_car0_B.s);
    c11_car0_B.n = cpu_x->size[1] << 1;
    mwGetLaunchParameters1D(c11_car0_computeNumIters(c11_car0_B.n - 1),
      &c11_car0_B.grid_m, &c11_car0_B.block, 65535U);
    c_gpuEmxEnsureCapacity_real32_T(cpu_s, &c11_car0_B.gpu_s, true);
    grid_0 = c11_car0_B.grid_m;
    block = c11_car0_B.block;
    validLaunchParams = mwValidateLaunchParameters(grid_0, block);
    if (validLaunchParams) {
      c11_car0_c5_c11_car0_kernel2<<<grid_0, block>>>(c11_car0_B.n - 1,
        c11_car0_B.gpu_s);
    }

    c11_car0_B.s_outdatedOnCpu = true;
    for (c11_car0_B.n = 0; c11_car0_B.n < c11_car0_B.nm1d2; c11_car0_B.n++) {
      c11_car0_B.x = cpu_x->data[c11_car0_B.n];
      c11_car0_B.c_x = c11_car0_B.x - c11_car0_B.ds1 * c11_car0_B.lap;
      if (c11_car0_B.n + 1 > 1) {
        if (c11_car0_B.c_x >= cpu_b_P_track_left_points[3 * c11_car0_B.ia]) {
          c11_car0_B.ia++;
        }

        c11_car0_B.breakslen_tmp = b_P_track_left_breakslen;
        if (b_P_track_left_breakslen > 2147483647U) {
          c11_car0_B.breakslen_tmp = 2147483647U;
        }

        if (c11_car0_B.ia >= static_cast<int32_T>(c11_car0_B.breakslen_tmp)) {
          c11_car0_B.lap++;
          c11_car0_B.c_x = c11_car0_B.x - c11_car0_B.ds1 * c11_car0_B.lap;
          c11_car0_B.ia = 1;
        }
      }

      if (c11_car0_B.ia > 1073741823) {
        c11_car0_B.s = MAX_int32_T;
        c11_car0_B.s--;
      } else if (c11_car0_B.ia <= -1073741824) {
        c11_car0_B.s = MIN_int32_T;
      } else {
        c11_car0_B.s = c11_car0_B.ia << 1;
        c11_car0_B.s--;
      }

      if (c11_car0_B.b_P_track_left_coefs_outdatedOn) {
        c11_car0_checkCudaError_d(cudaMemcpy(*gpu_b_P_track_left_coefs,
          cpu_b_P_track_left_coefs, 6400UL, cudaMemcpyHostToDevice), __FILE__,
          __LINE__);
      }

      c11_car0_B.b_P_track_left_coefs_outdatedOn = false;
      c11_car0_c5_c11_car0_kernel3<<<dim3(1U, 1U, 1U), dim3(32U, 1U, 1U)>>>
        (*gpu_b_P_track_left_coefs, c11_car0_B.s, *gpu_c);
      c11_car0_B.dx = c11_car0_B.c_x - cpu_b_P_track_left_points[(c11_car0_B.ia
        - 1) * 3];
      c11_car0_checkCudaError_d(cudaMemcpy(c11_car0_B.cpu_c, *gpu_c, 32UL,
        cudaMemcpyDeviceToHost), __FILE__, __LINE__);
      c11_car0_B.x = c11_car0_B.cpu_c[0];
      c11_car0_B.c_x = c11_car0_B.cpu_c[1];
      for (c11_car0_B.cidx = 0; c11_car0_B.cidx < 3; c11_car0_B.cidx++) {
        c11_car0_B.s = (c11_car0_B.cidx + 1) << 1;
        c11_car0_B.x = c11_car0_B.x * c11_car0_B.dx +
          c11_car0_B.cpu_c[c11_car0_B.s];
        c11_car0_B.c_x = c11_car0_B.cpu_c[c11_car0_B.s + 1] + c11_car0_B.c_x *
          c11_car0_B.dx;
      }

      c11_car0_c5_c11_car0_kernel4<<<dim3(1U, 1U, 1U), dim3(32U, 1U, 1U)>>>
        (c11_car0_B.x, c11_car0_B.c_x, c11_car0_B.n, c11_car0_B.gpu_s);
    }

    if (cpu_s->size[1] == 0) {
      c11_car0_B.n = -1;
    } else if (cpu_s->size[1] < 2) {
      c11_car0_B.n = 1;
    } else {
      c11_car0_B.n = cpu_s->size[1] - 1;
    }

    for (c11_car0_B.s = 0; c11_car0_B.s <= c11_car0_B.n; c11_car0_B.s++) {
      if (c11_car0_B.s_outdatedOnCpu) {
        c_gpuEmxMemcpyGpuToCpu_real32_T(cpu_s, &c11_car0_B.gpu_s);
      }

      c11_car0_B.ds1 = std::round(cpu_s->data[c11_car0_B.s << 1] /
        c11_car0_DW.obsgrid.worldgrid.ds + 0.5F);
      if (c11_car0_B.ds1 < 2.14748365E+9F) {
        if (c11_car0_B.ds1 >= -2.14748365E+9F) {
          c11_car0_B.ia = static_cast<int32_T>(c11_car0_B.ds1);
        } else {
          c11_car0_B.ia = MIN_int32_T;
        }
      } else {
        c11_car0_B.ia = MAX_int32_T;
      }

      c11_car0_B.s_outdatedOnCpu = false;
      c11_car0_B.ds1 = std::round(cpu_s->data[(c11_car0_B.s << 1) + 1] /
        c11_car0_DW.obsgrid.worldgrid.ds + 0.5F);
      if (c11_car0_B.ds1 < 2.14748365E+9F) {
        if (c11_car0_B.ds1 >= -2.14748365E+9F) {
          c11_car0_B.nm1d2 = static_cast<int32_T>(c11_car0_B.ds1);
        } else {
          c11_car0_B.nm1d2 = MIN_int32_T;
        }
      } else {
        c11_car0_B.nm1d2 = MAX_int32_T;
      }

      if ((c11_car0_B.ia >= 1) && (static_cast<uint32_T>(c11_car0_B.ia) <=
           c11_car0_DW.obsgrid.worldgrid.sizeQ[0]) && (c11_car0_B.nm1d2 >= 1) &&
          (static_cast<uint32_T>(c11_car0_B.nm1d2) <=
           c11_car0_DW.obsgrid.worldgrid.sizeQ[1])) {
        c11_car0_DW.obsgrid.worldgrid.grid->data[(c11_car0_B.nm1d2 +
          c11_car0_DW.obsgrid.worldgrid.grid->size[0] * (c11_car0_B.ia - 1)) - 1]
          = 1U;
      }
    }

    c11_car0_B.breakslen_tmp = b_P_track_right_breakslen;
    if (std::isnan(cpu_b_P_track_right_points[0])) {
      c11_car0_B.s = cpu_x->size[0] * cpu_x->size[1];
      cpu_x->size[0] = 1;
      cpu_x->size[1] = 1;
      c11__emxEnsureCapacity_real32_T(cpu_x, c11_car0_B.s);
      cpu_x->data[0] = (rtNaNF);
    } else if (std::isnan(c11_car0_B.b_lap)) {
      c11_car0_B.s = cpu_x->size[0] * cpu_x->size[1];
      cpu_x->size[0] = 1;
      cpu_x->size[1] = 1;
      c11__emxEnsureCapacity_real32_T(cpu_x, c11_car0_B.s);
      cpu_x->data[0] = (rtNaNF);
    } else {
      c11_car0_B.ia = (static_cast<int32_T>(b_P_track_right_breakslen) - 1) * 3;
      c11_car0_B.ds1 = cpu_b_P_track_right_points[c11_car0_B.ia];
      if (std::isnan(c11_car0_B.ds1)) {
        c11_car0_B.s = cpu_x->size[0] * cpu_x->size[1];
        cpu_x->size[0] = 1;
        cpu_x->size[1] = 1;
        c11__emxEnsureCapacity_real32_T(cpu_x, c11_car0_B.s);
        cpu_x->data[0] = (rtNaNF);
      } else if (c11_car0_B.b_lap == 0.0F) {
        cpu_x->size[0] = 1;
        cpu_x->size[1] = 0;
      } else if ((cpu_b_P_track_right_points[0] < c11_car0_B.ds1) &&
                 (c11_car0_B.b_lap < 0.0F)) {
        cpu_x->size[0] = 1;
        cpu_x->size[1] = 0;
      } else if ((c11_car0_B.ds1 < cpu_b_P_track_right_points[0]) &&
                 (c11_car0_B.b_lap > 0.0F)) {
        cpu_x->size[0] = 1;
        cpu_x->size[1] = 0;
      } else {
        guard1 = false;
        if (std::isinf(cpu_b_P_track_right_points[0]) || std::isinf
            (c11_car0_B.ds1)) {
          if (std::isinf(c11_car0_B.b_lap)) {
            c11_car0_B.s = cpu_x->size[0] * cpu_x->size[1];
            cpu_x->size[0] = 1;
            cpu_x->size[1] = 1;
            c11__emxEnsureCapacity_real32_T(cpu_x, c11_car0_B.s);
            cpu_x->data[0] = (rtNaNF);
          } else if (c11_car0_B.ds1 == cpu_b_P_track_right_points[0]) {
            c11_car0_B.s = cpu_x->size[0] * cpu_x->size[1];
            cpu_x->size[0] = 1;
            cpu_x->size[1] = 1;
            c11__emxEnsureCapacity_real32_T(cpu_x, c11_car0_B.s);
            cpu_x->data[0] = (rtNaNF);
          } else {
            guard1 = true;
          }
        } else {
          guard1 = true;
        }

        if (guard1) {
          if (std::isinf(c11_car0_B.b_lap)) {
            c11_car0_B.s = cpu_x->size[0] * cpu_x->size[1];
            cpu_x->size[0] = 1;
            cpu_x->size[1] = 1;
            c11__emxEnsureCapacity_real32_T(cpu_x, c11_car0_B.s);
            cpu_x->data[0] = cpu_b_P_track_right_points[0];
          } else {
            c11_car0_B.x = std::floor(cpu_b_P_track_right_points[0]);
            if ((c11_car0_B.x == cpu_b_P_track_right_points[0]) && (std::floor
                 (c11_car0_B.b_lap) == c11_car0_B.b_lap)) {
              if (std::abs(cpu_b_P_track_right_points[0]) >= 1.07374182E+9F) {
                c11_car0_B.s = cpu_x->size[0] * cpu_x->size[1];
                cpu_x->size[0] = 1;
                c11_car0_B.n = static_cast<int32_T>((static_cast<real_T>
                  (c11_car0_B.ds1) - cpu_b_P_track_right_points[0]) /
                  c11_car0_B.b_lap);
                cpu_x->size[1] = c11_car0_B.n + 1;
                c11__emxEnsureCapacity_real32_T(cpu_x, c11_car0_B.s);
                mwGetLaunchParameters1D(c11_car0_computeNumIters(c11_car0_B.n),
                  &c11_car0_B.grid_m, &c11_car0_B.block, 65535U);
                c_gpuEmxEnsureCapacity_real32_T(cpu_x, &c11_car0_B.gpu_x,
                  !c11_car0_B.x_outdatedOnGpu);
                if (c11_car0_B.x_outdatedOnGpu) {
                  c_gpuEmxMemcpyCpuToGpu_real32_T(&c11_car0_B.gpu_x, cpu_x);
                }

                grid_0 = c11_car0_B.grid_m;
                block = c11_car0_B.block;
                validLaunchParams = mwValidateLaunchParameters(grid_0, block);
                if (validLaunchParams) {
                  c11_car0_c5_c11_car0_kernel8<<<grid_0, block>>>
                    (static_cast<real_T>(cpu_b_P_track_right_points[0]),
                     c11_car0_B.b_lap, c11_car0_B.n, c11_car0_B.gpu_x);
                }

                c11_car0_B.x_outdatedOnCpu = true;
              } else if (std::abs(c11_car0_B.b_lap) >= 1.07374182E+9F) {
                c11_car0_B.s = cpu_x->size[0] * cpu_x->size[1];
                cpu_x->size[0] = 1;
                c11_car0_B.n = static_cast<int32_T>((static_cast<real_T>
                  (c11_car0_B.ds1) - cpu_b_P_track_right_points[0]) /
                  c11_car0_B.b_lap);
                cpu_x->size[1] = c11_car0_B.n + 1;
                c11__emxEnsureCapacity_real32_T(cpu_x, c11_car0_B.s);
                mwGetLaunchParameters1D(c11_car0_computeNumIters(c11_car0_B.n),
                  &c11_car0_B.grid_m, &c11_car0_B.block, 65535U);
                c_gpuEmxEnsureCapacity_real32_T(cpu_x, &c11_car0_B.gpu_x,
                  !c11_car0_B.x_outdatedOnGpu);
                if (c11_car0_B.x_outdatedOnGpu) {
                  c_gpuEmxMemcpyCpuToGpu_real32_T(&c11_car0_B.gpu_x, cpu_x);
                }

                grid_0 = c11_car0_B.grid_m;
                block = c11_car0_B.block;
                validLaunchParams = mwValidateLaunchParameters(grid_0, block);
                if (validLaunchParams) {
                  c11_car0_c5_c11_car0_kernel9<<<grid_0, block>>>
                    (static_cast<real_T>(cpu_b_P_track_right_points[0]),
                     c11_car0_B.b_lap, c11_car0_B.n, c11_car0_B.gpu_x);
                }

                c11_car0_B.x_outdatedOnCpu = true;
              } else if (std::abs(c11_car0_B.ds1) >= 1.07374182E+9F) {
                c11_car0_B.s = cpu_x->size[0] * cpu_x->size[1];
                cpu_x->size[0] = 1;
                c11_car0_B.n = static_cast<int32_T>((static_cast<real_T>
                  (c11_car0_B.ds1) - cpu_b_P_track_right_points[0]) /
                  c11_car0_B.b_lap);
                cpu_x->size[1] = c11_car0_B.n + 1;
                c11__emxEnsureCapacity_real32_T(cpu_x, c11_car0_B.s);
                mwGetLaunchParameters1D(c11_car0_computeNumIters(c11_car0_B.n),
                  &c11_car0_B.grid_m, &c11_car0_B.block, 65535U);
                c_gpuEmxEnsureCapacity_real32_T(cpu_x, &c11_car0_B.gpu_x,
                  !c11_car0_B.x_outdatedOnGpu);
                if (c11_car0_B.x_outdatedOnGpu) {
                  c_gpuEmxMemcpyCpuToGpu_real32_T(&c11_car0_B.gpu_x, cpu_x);
                }

                grid_0 = c11_car0_B.grid_m;
                block = c11_car0_B.block;
                validLaunchParams = mwValidateLaunchParameters(grid_0, block);
                if (validLaunchParams) {
                  c11_car0_c5_c11_car0_kernel10<<<grid_0, block>>>(static_cast<
                    real_T>(cpu_b_P_track_right_points[0]), c11_car0_B.b_lap,
                    c11_car0_B.n, c11_car0_B.gpu_x);
                }

                c11_car0_B.x_outdatedOnCpu = true;
              } else {
                c11_car0_B.n = div_s32(static_cast<int32_T>(std::trunc
                  (c11_car0_B.ds1)) - static_cast<int32_T>(c11_car0_B.x),
                  static_cast<int32_T>(c11_car0_B.b_lap));
                c11_car0_B.s = cpu_x->size[0] * cpu_x->size[1];
                cpu_x->size[0] = 1;
                cpu_x->size[1] = c11_car0_B.n + 1;
                c11__emxEnsureCapacity_real32_T(cpu_x, c11_car0_B.s);
                mwGetLaunchParameters1D(c11_car0_computeNumIters(c11_car0_B.n),
                  &c11_car0_B.grid_m, &c11_car0_B.block, 65535U);
                c_gpuEmxEnsureCapacity_real32_T(cpu_x, &c11_car0_B.gpu_x,
                  !c11_car0_B.x_outdatedOnGpu);
                if (c11_car0_B.x_outdatedOnGpu) {
                  c_gpuEmxMemcpyCpuToGpu_real32_T(&c11_car0_B.gpu_x, cpu_x);
                }

                grid_0 = c11_car0_B.grid_m;
                block = c11_car0_B.block;
                validLaunchParams = mwValidateLaunchParameters(grid_0, block);
                if (validLaunchParams) {
                  c11_car0_c5_c11_car0_kernel11<<<grid_0, block>>>(static_cast<
                    int32_T>(c11_car0_B.x), static_cast<int32_T>
                    (c11_car0_B.b_lap), c11_car0_B.n, c11_car0_B.gpu_x);
                }

                c11_car0_B.x_outdatedOnCpu = true;
              }
            } else {
              c11_car0_B.ndbl = std::floor((static_cast<real_T>(c11_car0_B.ds1)
                - cpu_b_P_track_right_points[0]) / c11_car0_B.b_lap + 0.5);
              c11_car0_B.apnd = c11_car0_B.ndbl * c11_car0_B.b_lap +
                cpu_b_P_track_right_points[0];
              if (c11_car0_B.b_lap > 0.0F) {
                c11_car0_B.cdiff = c11_car0_B.apnd - c11_car0_B.ds1;
              } else {
                c11_car0_B.cdiff = c11_car0_B.ds1 - c11_car0_B.apnd;
              }

              if (std::abs(c11_car0_B.cdiff) < std::fmax(std::abs
                   (static_cast<real_T>(cpu_b_P_track_right_points[0])), std::
                   abs(static_cast<real_T>(c11_car0_B.ds1))) *
                  2.384185791015625E-7) {
                c11_car0_B.ndbl++;
                c11_car0_B.ds1 = cpu_b_P_track_right_points[c11_car0_B.ia];
              } else if (c11_car0_B.cdiff > 0.0) {
                c11_car0_B.ds1 = static_cast<real32_T>((c11_car0_B.ndbl - 1.0) *
                  c11_car0_B.b_lap + cpu_b_P_track_right_points[0]);
              } else {
                c11_car0_B.ndbl++;
                c11_car0_B.ds1 = static_cast<real32_T>(c11_car0_B.apnd);
              }

              if (c11_car0_B.ndbl >= 0.0) {
                c11_car0_B.ia = static_cast<int32_T>(c11_car0_B.ndbl);
              } else {
                c11_car0_B.ia = 0;
              }

              c11_car0_B.s = cpu_x->size[0] * cpu_x->size[1];
              cpu_x->size[0] = 1;
              cpu_x->size[1] = c11_car0_B.ia;
              c11__emxEnsureCapacity_real32_T(cpu_x, c11_car0_B.s);
              if (c11_car0_B.ia > 0) {
                cpu_x->data[0] = cpu_b_P_track_right_points[0];
                if (c11_car0_B.ia > 1) {
                  c_gpuEmxEnsureCapacity_real32_T(cpu_x, &c11_car0_B.gpu_x,
                    false);
                  c_gpuEmxMemcpyCpuToGpu_real32_T(&c11_car0_B.gpu_x, cpu_x);
                  c11_car0_c5_c11_car0_kernel12<<<dim3(1U, 1U, 1U), dim3(32U, 1U,
                    1U)>>>(c11_car0_B.ds1, c11_car0_B.ia, c11_car0_B.gpu_x);
                  c11_car0_B.nm1d2 = (c11_car0_B.ia - 1) / 2;
                  mwGetLaunchParameters1D(c11_car0_computeNumIters
                    (c11_car0_B.nm1d2 - 2), &c11_car0_B.grid_m,
                    &c11_car0_B.block, 65535U);
                  c11_car0_checkCudaError_d(cudaMemcpy
                    (*gpu_b_P_track_right_points, cpu_b_P_track_right_points,
                     2400UL, cudaMemcpyHostToDevice), __FILE__, __LINE__);
                  grid_0 = c11_car0_B.grid_m;
                  block = c11_car0_B.block;
                  validLaunchParams = mwValidateLaunchParameters(grid_0, block);
                  if (validLaunchParams) {
                    c11_car0_c5_c11_car0_kernel13<<<grid_0, block>>>
                      (c11_car0_B.ds1, c11_car0_B.ia,
                       *gpu_b_P_track_right_points, c11_car0_B.b_lap,
                       c11_car0_B.nm1d2 - 2, c11_car0_B.gpu_x);
                  }

                  if (c11_car0_B.nm1d2 << 1 == c11_car0_B.ia - 1) {
                    c11_car0_c5_c11_car0_kernel14<<<dim3(1U, 1U, 1U), dim3(32U,
                      1U, 1U)>>>(c11_car0_B.ds1, *gpu_b_P_track_right_points,
                                 c11_car0_B.nm1d2, c11_car0_B.gpu_x);
                    c11_car0_B.x_outdatedOnCpu = true;
                  } else {
                    c11_car0_c5_c11_car0_kernel15<<<dim3(1U, 1U, 1U), dim3(32U,
                      1U, 1U)>>>(c11_car0_B.ds1, static_cast<real32_T>
                                 (c11_car0_B.nm1d2) * c11_car0_B.b_lap,
                                 *gpu_b_P_track_right_points, c11_car0_B.nm1d2,
                                 c11_car0_B.gpu_x);
                    c11_car0_B.x_outdatedOnCpu = true;
                  }
                }
              }
            }
          }
        }
      }
    }

    c11_car0_B.b_lap = 0.0F;
    c11_car0_B.ds1 = cpu_b_P_track_right_points[(static_cast<int32_T>
      (b_P_track_right_breakslen) - 1) * 3];
    if (c11_car0_B.x_outdatedOnCpu) {
      c_gpuEmxMemcpyGpuToCpu_real32_T(cpu_x, &c11_car0_B.gpu_x);
    }

    if (cpu_x->data[0] > c11_car0_B.ds1) {
      c11_car0_B.b_lap = 1.0F;
    }

    c11_car0_B.lap = cpu_x->data[0] - c11_car0_B.ds1 * c11_car0_B.b_lap;
    c11_car0_B.nm1d2 = 1;
    if (b_P_track_right_breakslen > 2147483647U) {
      c11_car0_B.breakslen_tmp = 2147483647U;
    }

    c11_car0_B.n = static_cast<int32_T>(c11_car0_B.breakslen_tmp);
    while (c11_car0_B.nm1d2 < c11_car0_B.n - 1) {
      if ((c11_car0_B.nm1d2 < 0) && (c11_car0_B.n < MIN_int32_T
           - c11_car0_B.nm1d2)) {
        c11_car0_B.ia = MIN_int32_T;
      } else if ((c11_car0_B.nm1d2 > 0) && (c11_car0_B.n > MAX_int32_T
                  - c11_car0_B.nm1d2)) {
        c11_car0_B.ia = MAX_int32_T;
      } else {
        c11_car0_B.ia = c11_car0_B.nm1d2 + c11_car0_B.n;
      }

      c11_car0_B.ia = static_cast<int32_T>(std::floor(static_cast<real32_T>
        (c11_car0_B.ia) / 2.0F));
      c11_car0_B.x = cpu_b_P_track_right_points[(c11_car0_B.ia - 1) * 3];
      if (c11_car0_B.lap >= c11_car0_B.x) {
        c11_car0_B.nm1d2 = c11_car0_B.ia;
      } else if (c11_car0_B.lap < c11_car0_B.x) {
        c11_car0_B.n = c11_car0_B.ia;
      }
    }

    c11_car0_B.ia = c11_car0_B.nm1d2;
    c11_car0_B.s = cpu_s->size[0] * cpu_s->size[1];
    cpu_s->size[0] = 2;
    c11_car0_B.nm1d2 = cpu_x->size[1];
    cpu_s->size[1] = cpu_x->size[1];
    c11__emxEnsureCapacity_real32_T(cpu_s, c11_car0_B.s);
    c11_car0_B.n = cpu_x->size[1] << 1;
    mwGetLaunchParameters1D(c11_car0_computeNumIters(c11_car0_B.n - 1),
      &c11_car0_B.grid_m, &c11_car0_B.block, 65535U);
    c_gpuEmxEnsureCapacity_real32_T(cpu_s, &c11_car0_B.gpu_s, true);
    grid_0 = c11_car0_B.grid_m;
    block = c11_car0_B.block;
    validLaunchParams = mwValidateLaunchParameters(grid_0, block);
    if (validLaunchParams) {
      c11_car0_c5_c11_car0_kernel5<<<grid_0, block>>>(c11_car0_B.n - 1,
        c11_car0_B.gpu_s);
    }

    c11_car0_B.s_outdatedOnCpu = true;
    for (c11_car0_B.n = 0; c11_car0_B.n < c11_car0_B.nm1d2; c11_car0_B.n++) {
      c11_car0_B.x = cpu_x->data[c11_car0_B.n];
      c11_car0_B.lap = c11_car0_B.x - c11_car0_B.ds1 * c11_car0_B.b_lap;
      if (c11_car0_B.n + 1 > 1) {
        if (c11_car0_B.lap >= cpu_b_P_track_right_points[3 * c11_car0_B.ia]) {
          c11_car0_B.ia++;
        }

        c11_car0_B.breakslen_tmp = b_P_track_right_breakslen;
        if (b_P_track_right_breakslen > 2147483647U) {
          c11_car0_B.breakslen_tmp = 2147483647U;
        }

        if (c11_car0_B.ia >= static_cast<int32_T>(c11_car0_B.breakslen_tmp)) {
          c11_car0_B.b_lap++;
          c11_car0_B.lap = c11_car0_B.x - c11_car0_B.ds1 * c11_car0_B.b_lap;
          c11_car0_B.ia = 1;
        }
      }

      if (c11_car0_B.ia > 1073741823) {
        c11_car0_B.s = MAX_int32_T;
        c11_car0_B.s--;
      } else if (c11_car0_B.ia <= -1073741824) {
        c11_car0_B.s = MIN_int32_T;
      } else {
        c11_car0_B.s = c11_car0_B.ia << 1;
        c11_car0_B.s--;
      }

      if (c11_car0_B.b_P_track_right_coefs_outdatedO) {
        c11_car0_checkCudaError_d(cudaMemcpy(*gpu_b_P_track_right_coefs,
          cpu_b_P_track_right_coefs, 6400UL, cudaMemcpyHostToDevice), __FILE__,
          __LINE__);
      }

      c11_car0_B.b_P_track_right_coefs_outdatedO = false;
      c11_car0_c5_c11_car0_kernel6<<<dim3(1U, 1U, 1U), dim3(32U, 1U, 1U)>>>
        (*gpu_b_P_track_right_coefs, c11_car0_B.s, *gpu_c);
      c11_car0_B.lap -= cpu_b_P_track_right_points[(c11_car0_B.ia - 1) * 3];
      c11_car0_checkCudaError_d(cudaMemcpy(c11_car0_B.cpu_c, *gpu_c, 32UL,
        cudaMemcpyDeviceToHost), __FILE__, __LINE__);
      c11_car0_B.x = c11_car0_B.cpu_c[0];
      c11_car0_B.c_x = c11_car0_B.cpu_c[1];
      for (c11_car0_B.cidx = 0; c11_car0_B.cidx < 3; c11_car0_B.cidx++) {
        c11_car0_B.s = (c11_car0_B.cidx + 1) << 1;
        c11_car0_B.x = c11_car0_B.x * c11_car0_B.lap +
          c11_car0_B.cpu_c[c11_car0_B.s];
        c11_car0_B.c_x = c11_car0_B.cpu_c[c11_car0_B.s + 1] + c11_car0_B.c_x *
          c11_car0_B.lap;
      }

      c11_car0_c5_c11_car0_kernel7<<<dim3(1U, 1U, 1U), dim3(32U, 1U, 1U)>>>
        (c11_car0_B.x, c11_car0_B.c_x, c11_car0_B.n, c11_car0_B.gpu_s);
    }

    c11_car0_emxFree_real32_T(&cpu_x);
    if (cpu_s->size[1] == 0) {
      c11_car0_B.n = -1;
    } else if (cpu_s->size[1] < 2) {
      c11_car0_B.n = 1;
    } else {
      c11_car0_B.n = cpu_s->size[1] - 1;
    }

    for (c11_car0_B.s = 0; c11_car0_B.s <= c11_car0_B.n; c11_car0_B.s++) {
      if (c11_car0_B.s_outdatedOnCpu) {
        c_gpuEmxMemcpyGpuToCpu_real32_T(cpu_s, &c11_car0_B.gpu_s);
      }

      c11_car0_B.ds1 = std::round(cpu_s->data[c11_car0_B.s << 1] /
        c11_car0_DW.obsgrid.worldgrid.ds + 0.5F);
      if (c11_car0_B.ds1 < 2.14748365E+9F) {
        if (c11_car0_B.ds1 >= -2.14748365E+9F) {
          c11_car0_B.ia = static_cast<int32_T>(c11_car0_B.ds1);
        } else {
          c11_car0_B.ia = MIN_int32_T;
        }
      } else {
        c11_car0_B.ia = MAX_int32_T;
      }

      c11_car0_B.s_outdatedOnCpu = false;
      c11_car0_B.ds1 = std::round(cpu_s->data[(c11_car0_B.s << 1) + 1] /
        c11_car0_DW.obsgrid.worldgrid.ds + 0.5F);
      if (c11_car0_B.ds1 < 2.14748365E+9F) {
        if (c11_car0_B.ds1 >= -2.14748365E+9F) {
          c11_car0_B.nm1d2 = static_cast<int32_T>(c11_car0_B.ds1);
        } else {
          c11_car0_B.nm1d2 = MIN_int32_T;
        }
      } else {
        c11_car0_B.nm1d2 = MAX_int32_T;
      }

      if ((c11_car0_B.ia >= 1) && (static_cast<uint32_T>(c11_car0_B.ia) <=
           c11_car0_DW.obsgrid.worldgrid.sizeQ[0]) && (c11_car0_B.nm1d2 >= 1) &&
          (static_cast<uint32_T>(c11_car0_B.nm1d2) <=
           c11_car0_DW.obsgrid.worldgrid.sizeQ[1])) {
        c11_car0_DW.obsgrid.worldgrid.grid->data[(c11_car0_B.nm1d2 +
          c11_car0_DW.obsgrid.worldgrid.grid->size[0] * (c11_car0_B.ia - 1)) - 1]
          = 1U;
      }
    }

    c11_car0_emxFree_real32_T(&cpu_s);
    c11_car0_DW.obsgrid.window[0] = b_P_grid_window[0];
    c11_car0_DW.obsgrid.window[1] = b_P_grid_window[1];
    c11_car0_DW.obsgrid.window[2] = b_P_grid_window[2];
    c11_car0_DW.obsgrid.window[3] = b_P_grid_window[3];
    c11_car0_B.b_lap = std::ceil((b_P_grid_window[2] - b_P_grid_window[0]) /
      c11_car0_DW.obsgrid.worldgrid.ds);
    c11_car0_B.lap = std::ceil((b_P_grid_window[3] - b_P_grid_window[1]) /
      c11_car0_DW.obsgrid.worldgrid.ds);
    if (c11_car0_B.b_lap < 4.2949673E+9F) {
      if (c11_car0_B.b_lap >= 0.0F) {
        c11_car0_DW.obsgrid.sizeQ[0] = static_cast<uint32_T>(c11_car0_B.b_lap);
      } else {
        c11_car0_DW.obsgrid.sizeQ[0] = 0U;
      }
    } else {
      c11_car0_DW.obsgrid.sizeQ[0] = MAX_uint32_T;
    }

    if (c11_car0_B.lap < 4.2949673E+9F) {
      if (c11_car0_B.lap >= 0.0F) {
        c11_car0_DW.obsgrid.sizeQ[1] = static_cast<uint32_T>(c11_car0_B.lap);
      } else {
        c11_car0_DW.obsgrid.sizeQ[1] = 0U;
      }
    } else {
      c11_car0_DW.obsgrid.sizeQ[1] = MAX_uint32_T;
    }

    c11_car0_B.s = c11_car0_DW.obsgrid.grid->size[0] *
      c11_car0_DW.obsgrid.grid->size[1];
    c11_car0_DW.obsgrid.grid->size[0] = static_cast<int32_T>
      (c11_car0_DW.obsgrid.sizeQ[1]);
    c11_car0_DW.obsgrid.grid->size[1] = static_cast<int32_T>
      (c11_car0_DW.obsgrid.sizeQ[0]);
    c11_c_emxEnsureCapacity_uint8_T(c11_car0_DW.obsgrid.grid, c11_car0_B.s);
    c11_car0_B.n = static_cast<int32_T>(c11_car0_DW.obsgrid.sizeQ[1]) *
      static_cast<int32_T>(c11_car0_DW.obsgrid.sizeQ[0]);
    for (c11_car0_B.s = 0; c11_car0_B.s < c11_car0_B.n; c11_car0_B.s++) {
      c11_car0_DW.obsgrid.grid->data[c11_car0_B.s] = 0U;
    }

    c11_car0_DW.obsgrid_not_empty = true;
  }

  c11_car0_B.ia = static_cast<int32_T>(carid + 1U);
  if (carid + 1U > 255U) {
    c11_car0_B.ia = 255;
  }

  c11_car0_B.expl_temp = outputsext[c11_car0_B.ia - 1];
  c11_car0_B.b_lap = std::cos(c11_car0_B.expl_temp.psi);
  c11_car0_B.lap = std::sin(c11_car0_B.expl_temp.psi);
  c11_car0_B.a_tmp_idx_0 = c11_car0_B.b_lap;
  c11_car0_B.c_x = c11_car0_B.lap;
  c11_car0_B.dx = -c11_car0_B.lap;
  c11_car0_B.ds1 = c11_car0_B.b_lap;
  c11_car0_B.b_lap = (c11_car0_B.b_lap * c11_car0_DW.obsgrid.window[0] +
                      -c11_car0_B.lap * c11_car0_DW.obsgrid.window[1]) +
    c11_car0_B.expl_temp.s[0];
  c11_car0_B.lap = (c11_car0_B.lap * c11_car0_DW.obsgrid.window[0] +
                    c11_car0_B.ds1 * c11_car0_DW.obsgrid.window[1]) +
    c11_car0_B.expl_temp.s[1];
  c11_car0_B.i = c11_car0_computeEndIdx(1L, static_cast<int64_T>
    (c11_car0_DW.obsgrid.sizeQ[0]), 1L);
  for (c11_car0_B.q1 = 0L; c11_car0_B.q1 <= c11_car0_B.i; c11_car0_B.q1++) {
    c11_car0_B.i1 = c11_car0_computeEndIdx(1L, static_cast<int64_T>
      (c11_car0_DW.obsgrid.sizeQ[1]), 1L);
    for (c11_car0_B.q2 = 0L; c11_car0_B.q2 <= c11_car0_B.i1; c11_car0_B.q2++) {
      c11_car0_B.ds1 = c11_car0_DW.obsgrid.worldgrid.ds * c11_car0_B.a_tmp_idx_0;
      c11_car0_B.x = std::round((((static_cast<real32_T>(static_cast<uint32_T>
        (c11_car0_B.q1 + 1L)) - 0.5F) * c11_car0_B.ds1 + (static_cast<real32_T>(
        static_cast<uint32_T>(c11_car0_B.q2 + 1L)) - 0.5F) *
        (c11_car0_DW.obsgrid.worldgrid.ds * c11_car0_B.dx)) + c11_car0_B.b_lap) /
        c11_car0_DW.obsgrid.worldgrid.ds + 0.5F);
      if (c11_car0_B.x < 2.14748365E+9F) {
        if (c11_car0_B.x >= -2.14748365E+9F) {
          c11_car0_B.ia = static_cast<int32_T>(c11_car0_B.x);
        } else {
          c11_car0_B.ia = MIN_int32_T;
        }
      } else {
        c11_car0_B.ia = MAX_int32_T;
      }

      c11_car0_B.ds1 = std::round((((static_cast<real32_T>(static_cast<uint32_T>
        (c11_car0_B.q1 + 1L)) - 0.5F) * (c11_car0_DW.obsgrid.worldgrid.ds *
        c11_car0_B.c_x) + (static_cast<real32_T>(static_cast<uint32_T>
        (c11_car0_B.q2 + 1L)) - 0.5F) * c11_car0_B.ds1) + c11_car0_B.lap) /
        c11_car0_DW.obsgrid.worldgrid.ds + 0.5F);
      if (c11_car0_B.ds1 < 2.14748365E+9F) {
        if (c11_car0_B.ds1 >= -2.14748365E+9F) {
          c11_car0_B.nm1d2 = static_cast<int32_T>(c11_car0_B.ds1);
        } else {
          c11_car0_B.nm1d2 = MIN_int32_T;
        }
      } else {
        c11_car0_B.nm1d2 = MAX_int32_T;
      }

      c11_car0_B.x_outdatedOnCpu = false;
      c11_car0_B.x_outdatedOnGpu = true;
      if ((c11_car0_B.ia >= 1) && (static_cast<uint32_T>(c11_car0_B.ia) <=
           c11_car0_DW.obsgrid.worldgrid.sizeQ[0]) && (c11_car0_B.nm1d2 >= 1) &&
          (static_cast<uint32_T>(c11_car0_B.nm1d2) <=
           c11_car0_DW.obsgrid.worldgrid.sizeQ[1])) {
        c11_car0_B.x_outdatedOnGpu = false;
        c11_car0_B.x_outdatedOnCpu = (c11_car0_DW.obsgrid.worldgrid.grid->data
          [((c11_car0_B.ia - 1) * c11_car0_DW.obsgrid.worldgrid.grid->size[0] +
            c11_car0_B.nm1d2) - 1] == 0);
      }

      c11_car0_DW.obsgrid.grid->data[(static_cast<int32_T>(c11_car0_B.q2 + 1L) +
        c11_car0_DW.obsgrid.grid->size[0] * (static_cast<int32_T>(c11_car0_B.q1
        + 1L) - 1)) - 1] = ((!c11_car0_B.x_outdatedOnCpu) &&
                            (!c11_car0_B.x_outdatedOnGpu));
    }
  }

  for (c11_car0_B.ia = 0; c11_car0_B.ia < 225; c11_car0_B.ia++) {
    grid[c11_car0_B.ia] = c11_car0_DW.obsgrid.grid->data[c11_car0_B.ia];
  }

  c11_car0_B.ds1 = std::round(c11_car0_B.expl_temp.s[0] /
    c11_car0_DW.obsgrid.worldgrid.ds + 0.5F);
  if (c11_car0_B.ds1 < 2.14748365E+9F) {
    if (c11_car0_B.ds1 >= -2.14748365E+9F) {
      c11_car0_B.ia = static_cast<int32_T>(c11_car0_B.ds1);
    } else {
      c11_car0_B.ia = MIN_int32_T;
    }
  } else {
    c11_car0_B.ia = MAX_int32_T;
  }

  c11_car0_B.ds1 = std::round(c11_car0_B.expl_temp.s[1] /
    c11_car0_DW.obsgrid.worldgrid.ds + 0.5F);
  if (c11_car0_B.ds1 < 2.14748365E+9F) {
    if (c11_car0_B.ds1 >= -2.14748365E+9F) {
      c11_car0_B.nm1d2 = static_cast<int32_T>(c11_car0_B.ds1);
    } else {
      c11_car0_B.nm1d2 = MIN_int32_T;
    }
  } else {
    c11_car0_B.nm1d2 = MAX_int32_T;
  }

  c11_car0_B.x_outdatedOnCpu = false;
  if ((c11_car0_B.ia >= 1) && (static_cast<uint32_T>(c11_car0_B.ia) <=
       c11_car0_DW.obsgrid.worldgrid.sizeQ[0]) && (c11_car0_B.nm1d2 >= 1) && (
       static_cast<uint32_T>(c11_car0_B.nm1d2) <=
       c11_car0_DW.obsgrid.worldgrid.sizeQ[1])) {
    c11_car0_B.x_outdatedOnCpu = (c11_car0_DW.obsgrid.worldgrid.grid->data
      [((c11_car0_B.ia - 1) * c11_car0_DW.obsgrid.worldgrid.grid->size[0] +
        c11_car0_B.nm1d2) - 1] == 0);
  }

  *crash = !c11_car0_B.x_outdatedOnCpu;
  c11_car0_checkCudaError_d(cudaFree(*gpu_b_P_track_right_points), __FILE__,
    __LINE__);
  c11_car0_checkCudaError_d(cudaFree(*gpu_b_P_track_right_coefs), __FILE__,
    __LINE__);
  c11_car0_checkCudaError_d(cudaFree(*gpu_b_P_track_left_points), __FILE__,
    __LINE__);
  c11_car0_checkCudaError_d(cudaFree(*gpu_b_P_track_left_coefs), __FILE__,
    __LINE__);
  c11_car0_gpuEmxFree_real32_T(&c11_car0_B.gpu_x);
  c11_car0_gpuEmxFree_real32_T(&c11_car0_B.gpu_s);
  c11_car0_checkCudaError_d(cudaFree(*gpu_c), __FILE__, __LINE__);
}

void c11_car0::c11_car0_emxFree_uint8_T(emxArray_uint8_T_c11_car0_T **pEmxArray)
{
  if (*pEmxArray != static_cast<emxArray_uint8_T_c11_car0_T *>(nullptr)) {
    if (((*pEmxArray)->data != static_cast<uint8_T *>(nullptr)) && (*pEmxArray
        )->canFreeData) {
      std::free((*pEmxArray)->data);
    }

    std::free((*pEmxArray)->size);
    std::free(*pEmxArray);
    *pEmxArray = static_cast<emxArray_uint8_T_c11_car0_T *>(nullptr);
  }
}

void c11_car0::c11_car0_emxFreeStruct_Mbc_Grid(Mbc_Grid_c11_car0_T *pStruct)
{
  c11_car0_emxFree_uint8_T(&pStruct->grid);
}

void c11_car0::c11_c_emxFreeStruct_Mbc_ObsGrid(Mbc_ObsGrid_c11_car0_T *pStruct)
{
  c11_car0_emxFreeStruct_Mbc_Grid(&pStruct->worldgrid);
  c11_car0_emxFree_uint8_T(&pStruct->grid);
}

// System initialize for atomic system: '<S8>/ObsGrid'
void c11_car0::c11_car0_ObsGrid_Init()
{
  c11_c_emxInitStruct_Mbc_ObsGrid(&c11_car0_DW.obsgrid);
}

// Output and update for atomic system: '<S8>/ObsGrid'
void c11_car0::c11_car0_ObsGrid()
{
  std::memcpy(&c11_car0_B.rv[0], &c11_car0_B.In1_b.list[0], sizeof
              (SL_Bus_mbmadmsgs_CarOutputsExt) << 1);

  // Constant: '<Root>/carid'
  c11_car0_c5_c11_car0(c11_car0_P.carid_Value, c11_car0_B.rv,
                       c11_car0_P.P_grid_window, c11_car0_P.P_track.size,
                       c11_car0_P.P_track.right.breakslen,
                       c11_car0_P.P_track.right.points,
                       c11_car0_P.P_track.right.coefs,
                       c11_car0_P.P_track.left.breakslen,
                       c11_car0_P.P_track.left.points,
                       c11_car0_P.P_track.left.coefs, c11_car0_P.P_grid_ds,
                       c11_car0_B.uv, &c11_car0_B.crash);
  std::memcpy(&c11_car0_B.grid[0], &c11_car0_B.uv[0], 225U * sizeof(uint8_T));
}

// Termination for atomic system: '<S8>/ObsGrid'
void c11_car0::c11_car0_ObsGrid_Term()
{
  c11_c_emxFreeStruct_Mbc_ObsGrid(&c11_car0_DW.obsgrid);
}

// Function for MATLAB Function: '<S12>/MATLAB Function'
void c11_car0::c11_car0_dlnetwork_setup(model0_c11_car00 *obj)
{
  obj->setup();
}

static __global__ __launch_bounds__(128, 1) void c11_c_dlnetwork_predict_kernel1
  (const real32_T varargin_1_Data[225], real32_T inputsT_0_f1[225])
{
  uint64_T gThreadId;
  int32_T tmp;
  int32_T tmp_0;
  gThreadId = mwGetGlobalThreadIndex();
  tmp_0 = static_cast<int32_T>(gThreadId % 15UL);
  tmp = static_cast<int32_T>((gThreadId - static_cast<uint64_T>(tmp_0)) / 15UL);
  if ((static_cast<int32_T>(tmp < 15)) && (static_cast<int32_T>(tmp_0 < 15))) {
    inputsT_0_f1[tmp_0 + 15 * tmp] = varargin_1_Data[15 * tmp_0 + tmp];
  }
}

void c11_car0::c11_car0_raiseCudaError(int32_T errCode, const char_T *file,
  uint32_T line, const char_T *errorName, const char_T *errorString)
{
  printf("ERR[%d] %s:%s in file %s at line %d\nExiting program execution ...\n",
         errCode, errorName, errorString, file, line);
  exit(errCode);
}

void c11_car0::c11_car0_checkCudaError(cudaError_t errCode, const char_T *file,
  uint32_T line)
{
  if (errCode != cudaSuccess) {
    c11_car0_raiseCudaError(errCode, file, line, cudaGetErrorName(errCode),
      cudaGetErrorString(errCode));
  }
}

// Function for MATLAB Function: '<S12>/MATLAB Function'
real32_T c11_car0::c11_car0_dlnetwork_predict(model0_c11_car00 *obj, const
  real32_T cpu_varargin_1_Data[225])
{
  real32_T (*gpu_inputsT_0_f1)[225];
  real32_T (*gpu_varargin_1_Data)[225];
  real32_T cpu_varargout_1_Data;
  real32_T *gpu_varargout_1_Data;
  c11_car0_checkCudaError(cudaMalloc(&gpu_inputsT_0_f1, 900UL), __FILE__,
    __LINE__);
  c11_car0_checkCudaError(cudaMalloc(&gpu_varargout_1_Data, 4UL), __FILE__,
    __LINE__);
  c11_car0_checkCudaError(cudaMalloc(&gpu_varargin_1_Data, 900UL), __FILE__,
    __LINE__);
  c11_car0_checkCudaError(cudaMemcpy(*gpu_varargin_1_Data, cpu_varargin_1_Data,
    900UL, cudaMemcpyHostToDevice), __FILE__, __LINE__);
  c11_c_dlnetwork_predict_kernel1<<<dim3(2U, 1U, 1U), dim3(128U, 1U, 1U)>>>
    (*gpu_varargin_1_Data, *gpu_inputsT_0_f1);
  c11_car0_checkCudaError(cudaMemcpy(obj->getInputDataPointer(0),
    *gpu_inputsT_0_f1, obj->getLayerOutputSize(0, 0), cudaMemcpyDeviceToDevice),
    __FILE__, __LINE__);
  obj->activations(10);
  c11_car0_checkCudaError(cudaMemcpy(gpu_varargout_1_Data, obj->getLayerOutput
    (10, 0), obj->getLayerOutputSize(10, 0), cudaMemcpyDeviceToDevice), __FILE__,
    __LINE__);
  c11_car0_checkCudaError(cudaMemcpy(&cpu_varargout_1_Data, gpu_varargout_1_Data,
    4UL, cudaMemcpyDeviceToHost), __FILE__, __LINE__);
  c11_car0_checkCudaError(cudaFree(*gpu_varargin_1_Data), __FILE__, __LINE__);
  c11_car0_checkCudaError(cudaFree(gpu_varargout_1_Data), __FILE__, __LINE__);
  c11_car0_checkCudaError(cudaFree(*gpu_inputsT_0_f1), __FILE__, __LINE__);
  return cpu_varargout_1_Data;
}

// Function for MATLAB Function: '<S12>/MATLAB Function'
real32_T c11_car0::c11_car0_c9_c11_car0(const uint8_T observation1[225],
  B_MATLABFunction_c11_car0_T *localB, DW_MATLABFunction_c11_car0_T *localDW,
  DeepLearning_MATLABFunction_c_T *c11_car0_DL_arg)
{
  model0_c11_car00 *net;
  dlarray_1_c11_car0_T dlArrayOutputs;
  int32_T i;
  real32_T action1;
  if (!localDW->policy_not_empty) {
    c11_car0_dlnetwork_setup(&c11_car0_DL_arg->gobj_1);
    c11_car0_DL_arg->gobj_1.matlabCodegenIsDeleted = false;
    localDW->gobj_2.Network_ = &c11_car0_DL_arg->gobj_1;
    localDW->gobj_2.matlabCodegenIsDeleted = false;
    localDW->gobj_2.isInitialized = 1;
    localDW->gobj_2.isSetupComplete = true;
    localDW->policy.ActionBounder_.UpperLimits_ = 1.0F;
    localDW->policy.ActionBounder_.LowerLimits_ = -1.0F;
    localDW->policy.Model_ = &localDW->gobj_2;
    localDW->policy.matlabCodegenIsDeleted = false;
    localDW->policy.isInitialized = 1;
    localDW->policy.isSetupComplete = true;
    localDW->policy_not_empty = true;
  }

  net = localDW->policy.Model_->Network_;
  for (i = 0; i < 225; i++) {
    localB->observation1[i] = observation1[i];
  }

  dlArrayOutputs.Data = c11_car0_dlnetwork_predict(net, localB->observation1);
  action1 = std::fmax(std::fmin(dlArrayOutputs.Data,
    localDW->policy.ActionBounder_.UpperLimits_),
                      localDW->policy.ActionBounder_.LowerLimits_);
  return action1;
}

// Function for MATLAB Function: '<S12>/MATLAB Function'
void c11_car0::c11_car0_dlnetwork_delete(model0_c11_car00 *obj)
{
  if (obj->isInitialized) {
    obj->cleanup();
  }
}

// System initialize for atomic system: '<S12>/MATLAB Function'
void c11_car0::c11_car0_MATLABFunction_Init(self_MATLABFunction_c11_car0_T
  *c11_car0_self_arg)
{
  c11_car0_self_arg->dwork.gobj_2.matlabCodegenIsDeleted = true;
  c11_car0_self_arg->dwork.policy.matlabCodegenIsDeleted = true;
}

// Output and update for atomic system: '<S12>/MATLAB Function'
void c11_car0::c11_car0_MATLABFunction(self_MATLABFunction_c11_car0_T
  *c11_car0_self_arg, const uint8_T rtu_observation1[225], real32_T *rty_action1)
{
  DeepLearning_MATLABFunction_c_T *c11_car0_DL_arg;
  c11_car0_DL_arg = c11_car0_self_arg->MATLABFunction_DL_ref;
  *rty_action1 = c11_car0_c9_c11_car0(rtu_observation1,
    &c11_car0_self_arg->blockIO, &c11_car0_self_arg->dwork, c11_car0_DL_arg);
}

// Termination for atomic system: '<S12>/MATLAB Function'
void c11_car0::c11_car0_MATLABFunction_Term(self_MATLABFunction_c11_car0_T
  *c11_car0_self_arg)
{
  DeepLearning_MATLABFunction_c_T *c11_car0_DL_arg;
  c11_car0_DL_arg = c11_car0_self_arg->MATLABFunction_DL_ref;
  if (!c11_car0_self_arg->dwork.policy.matlabCodegenIsDeleted) {
    c11_car0_self_arg->dwork.policy.matlabCodegenIsDeleted = true;
    if (c11_car0_self_arg->dwork.policy.isInitialized == 1) {
      c11_car0_self_arg->dwork.policy.isInitialized = 2;
    }
  }

  if (!c11_car0_self_arg->dwork.gobj_2.matlabCodegenIsDeleted) {
    c11_car0_self_arg->dwork.gobj_2.matlabCodegenIsDeleted = true;
    if (c11_car0_self_arg->dwork.gobj_2.isInitialized == 1) {
      c11_car0_self_arg->dwork.gobj_2.isInitialized = 2;
    }
  }

  if (!c11_car0_DL_arg->gobj_1.matlabCodegenIsDeleted) {
    c11_car0_DL_arg->gobj_1.matlabCodegenIsDeleted = true;
    c11_car0_dlnetwork_delete(&c11_car0_DL_arg->gobj_1);
  }
}

// Function for MATLAB Function: '<S25>/MATLAB Function'
void c11_car0::c11_car0_c3_mbrt_lib_level1(uint8_T elem1, uint8_T elem2,
  uint32_T elem3, uint32_T elem4, uint32_T elem5, uint32_T elem6, uint32_T elem7,
  uint32_T elem8, uint8_T uint32Array[8])
{
  uint32_T tmp;
  uint32Array[0] = elem1;
  uint32Array[1] = elem2;
  tmp = elem3;
  if (elem3 > 255U) {
    tmp = 255U;
  }

  uint32Array[2] = static_cast<uint8_T>(tmp);
  tmp = elem4;
  if (elem4 > 255U) {
    tmp = 255U;
  }

  uint32Array[3] = static_cast<uint8_T>(tmp);
  tmp = elem5;
  if (elem5 > 255U) {
    tmp = 255U;
  }

  uint32Array[4] = static_cast<uint8_T>(tmp);
  tmp = elem6;
  if (elem6 > 255U) {
    tmp = 255U;
  }

  uint32Array[5] = static_cast<uint8_T>(tmp);
  tmp = elem7;
  if (elem7 > 255U) {
    tmp = 255U;
  }

  uint32Array[6] = static_cast<uint8_T>(tmp);
  tmp = elem8;
  if (elem8 > 255U) {
    tmp = 255U;
  }

  uint32Array[7] = static_cast<uint8_T>(tmp);
}

//
// Output and update for atomic system:
//    '<S25>/MATLAB Function'
//    '<S33>/MATLAB Function'
//
void c11_car0::c11_car0_MATLABFunction_i(uint8_T rtu_elem1, uint8_T rtu_elem2,
  uint32_T rtu_elem3, uint8_T rty_uint32Array[8])
{
  c11_car0_c3_mbrt_lib_level1(rtu_elem1, rtu_elem2, rtu_elem3, rtu_elem3,
    rtu_elem3, rtu_elem3, rtu_elem3, rtu_elem3, rty_uint32Array);
}

// Function for MATLAB Function: '<S5>/Drive Command'
uint8_T c11_car0::c11_car0_c2_c11_car0(uint8_T maneuverType, real32_T b_vmax,
  uint8_T b_CarInputsCmdForward, uint8_T b_CarInputsCmdReverse, uint8_T
  b_CarInputsCmdSlow, uint8_T b_ManeuverTypePark, uint8_T
  b_ManeuverTypePathFollow, uint8_T b_CarInputsCmdHalt, uint8_T
  b_ManeuverTypeLaneChange, uint8_T b_ManeuverTypeBreakupLaneChange)
{
  uint8_T cmd;
  cmd = b_CarInputsCmdHalt;
  if (maneuverType == b_ManeuverTypePark) {
    cmd = b_CarInputsCmdSlow;
  } else if ((maneuverType == b_ManeuverTypePathFollow) || (maneuverType ==
              b_ManeuverTypeLaneChange) || (maneuverType ==
              b_ManeuverTypeBreakupLaneChange)) {
    if (b_vmax >= 0.0F) {
      cmd = b_CarInputsCmdForward;
    } else {
      cmd = b_CarInputsCmdReverse;
    }
  }

  return cmd;
}

void c11_car0::c11_car0_cleanupGpuResources(void)
{
  cudaError_t errCode;
  errCode = cudaGetLastError();
  if (errCode != cudaSuccess) {
    fprintf(stderr, "ERR[%d] %s:%s\n", errCode, cudaGetErrorName(errCode),
            cudaGetErrorString(errCode));
    exit(errCode);
  }

  errCode = cudaGetLastError();
  if (errCode != cudaSuccess) {
    fprintf(stderr, "ERR[%d] %s:%s\n", errCode, cudaGetErrorName(errCode),
            cudaGetErrorString(errCode));
    exit(static_cast<int32_T>(errCode));
  }

  errCode = cudaGetLastError();
  if (errCode != cudaSuccess) {
    fprintf(stderr, "ERR[%d] %s:%s\n", errCode, cudaGetErrorName(errCode),
            cudaGetErrorString(errCode));
    exit(static_cast<int32_T>(errCode));
  }

  errCode = cudaGetLastError();
  if (errCode != cudaSuccess) {
    fprintf(stderr, "ERR[%d] %s:%s\n", errCode, cudaGetErrorName(errCode),
            cudaGetErrorString(errCode));
    exit(static_cast<int32_T>(errCode));
  }
}

void c11_car0::c11_car0_setupGpuResources(void)
{
  cudaGetLastError();
  cudaGetLastError();
  cudaGetLastError();
  cudaGetLastError();
}

void c11_car0::c11_car0_Publisher_setupImpl(const
  ros_slros2_internal_block_Pub_T *obj)
{
  static const char_T b_zeroDelimTopic_0[20]{ "/mad/car0/carinputs" };

  rmw_qos_profile_t qos_profile;
  sJ4ih70VmKcvCeguWN0mNVF deadline;
  sJ4ih70VmKcvCeguWN0mNVF lifespan;
  sJ4ih70VmKcvCeguWN0mNVF liveliness_lease_duration;
  char_T b_zeroDelimTopic[20];
  qos_profile = rmw_qos_profile_default;

  // Start for MATLABSystem: '<S22>/SinkBlock'
  deadline.sec = 0.0;
  deadline.nsec = 0.0;
  lifespan.sec = 0.0;
  lifespan.nsec = 0.0;
  liveliness_lease_duration.sec = 0.0;
  liveliness_lease_duration.nsec = 0.0;
  SET_QOS_VALUES(qos_profile, RMW_QOS_POLICY_HISTORY_KEEP_LAST, (size_t)1.0,
                 RMW_QOS_POLICY_DURABILITY_VOLATILE,
                 RMW_QOS_POLICY_RELIABILITY_RELIABLE, deadline, lifespan,
                 RMW_QOS_POLICY_LIVELINESS_AUTOMATIC, liveliness_lease_duration,
                 (bool)obj->QOSAvoidROSNamespaceConventions);
  for (int32_T i{0}; i < 20; i++) {
    // Start for MATLABSystem: '<S22>/SinkBlock'
    b_zeroDelimTopic[i] = b_zeroDelimTopic_0[i];
  }

  Pub_c11_car0_2096.createPublisher(&b_zeroDelimTopic[0], qos_profile);
}

void c11_car0::c11_car0_Subscriber_setupImpl(const
  ros_slros2_internal_block_Sub_T *obj)
{
  static const char_T b_zeroDelimTopic[26]{ "/mad/locate/caroutputsext" };

  rmw_qos_profile_t qos_profile;
  sJ4ih70VmKcvCeguWN0mNVF lifespan;
  sJ4ih70VmKcvCeguWN0mNVF liveliness_lease_duration;
  qos_profile = rmw_qos_profile_default;

  // Start for MATLABSystem: '<S28>/SourceBlock'
  c11_car0_B.deadline.sec = 0.0;
  c11_car0_B.deadline.nsec = 0.0;
  lifespan.sec = 0.0;
  lifespan.nsec = 0.0;
  liveliness_lease_duration.sec = 0.0;
  liveliness_lease_duration.nsec = 0.0;
  SET_QOS_VALUES(qos_profile, RMW_QOS_POLICY_HISTORY_KEEP_LAST, (size_t)1.0,
                 RMW_QOS_POLICY_DURABILITY_VOLATILE,
                 RMW_QOS_POLICY_RELIABILITY_RELIABLE, c11_car0_B.deadline,
                 lifespan, RMW_QOS_POLICY_LIVELINESS_AUTOMATIC,
                 liveliness_lease_duration, (bool)
                 obj->QOSAvoidROSNamespaceConventions);
  for (int32_T i{0}; i < 26; i++) {
    // Start for MATLABSystem: '<S28>/SourceBlock'
    c11_car0_B.b_zeroDelimTopic[i] = b_zeroDelimTopic[i];
  }

  Sub_c11_car0_2038.createSubscriber(&c11_car0_B.b_zeroDelimTopic[0],
    qos_profile);
}

void c11_car0::c11_car0_Subscriber_setupImpl_b(const
  ros_slros2_internal_block_Sub_T *obj)
{
  static const char_T b_zeroDelimTopic_0[19]{ "/mad/car0/maneuver" };

  rmw_qos_profile_t qos_profile;
  sJ4ih70VmKcvCeguWN0mNVF deadline;
  sJ4ih70VmKcvCeguWN0mNVF lifespan;
  sJ4ih70VmKcvCeguWN0mNVF liveliness_lease_duration;
  char_T b_zeroDelimTopic[19];
  qos_profile = rmw_qos_profile_default;

  // Start for MATLABSystem: '<S36>/SourceBlock'
  deadline.sec = 0.0;
  deadline.nsec = 0.0;
  lifespan.sec = 0.0;
  lifespan.nsec = 0.0;
  liveliness_lease_duration.sec = 0.0;
  liveliness_lease_duration.nsec = 0.0;
  SET_QOS_VALUES(qos_profile, RMW_QOS_POLICY_HISTORY_KEEP_LAST, (size_t)1.0,
                 RMW_QOS_POLICY_DURABILITY_VOLATILE,
                 RMW_QOS_POLICY_RELIABILITY_RELIABLE, deadline, lifespan,
                 RMW_QOS_POLICY_LIVELINESS_AUTOMATIC, liveliness_lease_duration,
                 (bool)obj->QOSAvoidROSNamespaceConventions);
  for (int32_T i{0}; i < 19; i++) {
    // Start for MATLABSystem: '<S36>/SourceBlock'
    b_zeroDelimTopic[i] = b_zeroDelimTopic_0[i];
  }

  Sub_c11_car0_1993.createSubscriber(&b_zeroDelimTopic[0], qos_profile);
}

// Model step function
void c11_car0::step()
{
  // MATLABSystem: '<S28>/SourceBlock'
  c11_car0_B.b_varargout_1 = Sub_c11_car0_2038.getLatestMessage
    (&c11_car0_B.rtb_SourceBlock_o2_f_c);

  // Outputs for Enabled SubSystem: '<S28>/Enabled Subsystem' incorporates:
  //   EnablePort: '<S30>/Enable'

  // Start for MATLABSystem: '<S28>/SourceBlock'
  if (c11_car0_B.b_varargout_1) {
    // SignalConversion generated from: '<S30>/In1'
    c11_car0_B.In1_b = c11_car0_B.rtb_SourceBlock_o2_f_c;
  }

  // End of Outputs for SubSystem: '<S28>/Enabled Subsystem'

  // DataTypeConversion: '<S31>/Data Type Conversion' incorporates:
  //   Selector: '<S31>/Selector'

  c11_car0_B.d = std::floor(c11_car0_B.In1_b.cpseq.cpseq[static_cast<int32_T>
    (c11_car0_B.In1_b.cpseq.cur_cpid)].seqctr);
  if (std::isnan(c11_car0_B.d) || std::isinf(c11_car0_B.d)) {
    c11_car0_B.d = 0.0;
  } else {
    c11_car0_B.d = std::fmod(c11_car0_B.d, 1.8446744073709552E+19);
  }

  // DataTypeConversion: '<S31>/Data Type Conversion'
  c11_car0_B.seqctr = c11_car0_B.d < 0.0 ? static_cast<uint64_T>(-static_cast<
    int64_T>(static_cast<uint64_T>(-c11_car0_B.d))) : static_cast<uint64_T>
    (c11_car0_B.d);

  // MATLAB Function: '<S33>/MATLAB Function' incorporates:
  //   Constant: '<Root>/carid'
  //   Constant: '<S27>/channel'
  //   Constant: '<S33>/default'

  c11_car0_MATLABFunction_i(c11_car0_P.channel_Value_b, c11_car0_P.carid_Value,
    c11_car0_P.default_Value_g, c11_car0_B.uint32Array);

  // Outputs for Enabled SubSystem: '<Root>/Motion Control and carinputs msg' incorporates:
  //   EnablePort: '<S1>/Enable'

  for (c11_car0_B.i_k = 0; c11_car0_B.i_k < 8; c11_car0_B.i_k++) {
    // DataTypeConversion: '<S31>/Data Type Conversion2'
    c11_car0_B.DataTypeConversion2[c11_car0_B.i_k] =
      c11_car0_B.uint32Array[c11_car0_B.i_k];
  }

  // End of Outputs for SubSystem: '<Root>/Motion Control and carinputs msg'

  // S-Function (mbrt_gettime_ext): '<S31>/mbrt_gettime_ext' incorporates:
  //   Constant: '<S31>/Constant'

  // S-Function Block: <S31>/mbrt_gettime_ext
  {
    uint64_T seqctr = c11_car0_B.seqctr;
    uint64_T cpId = c11_car0_P.Constant_Value_k;
    uint32_T uint32ArrayElem0 = c11_car0_B.DataTypeConversion2[0];
    uint32_T uint32ArrayElem1 = c11_car0_B.DataTypeConversion2[1];
    uint32_T uint32ArrayElem2 = c11_car0_B.DataTypeConversion2[2];
    uint32_T uint32ArrayElem3 = c11_car0_B.DataTypeConversion2[3];
    uint32_T uint32ArrayElem4 = c11_car0_B.DataTypeConversion2[4];
    uint32_T uint32ArrayElem5 = c11_car0_B.DataTypeConversion2[5];
    uint32_T uint32ArrayElem6 = c11_car0_B.DataTypeConversion2[6];
    uint32_T uint32ArrayElem7 = c11_car0_B.DataTypeConversion2[7];
    uint32_T uint32Array [UINT32_ARRAY_LEN] = { uint32ArrayElem0,
      uint32ArrayElem1, uint32ArrayElem2, uint32ArrayElem3, uint32ArrayElem4,
      uint32ArrayElem5, uint32ArrayElem6, uint32ArrayElem7 };

    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    c11_car0_B.mbrt_gettime_ext[0] = (int32_T)ts.tv_sec;
    c11_car0_B.mbrt_gettime_ext[1] = (int32_T)ts.tv_nsec;
    tracepoint(mbsafe, cp, seqctr, cpId, uint32Array);
  }

  // BusAssignment: '<S31>/Bus Assignment' incorporates:
  //   Constant: '<S32>/Constant'
  //   DataTypeConversion: '<S31>/Data Type Conversion5'
  //   Selector: '<S31>/Selector'

  c11_car0_B.Selector = c11_car0_P.Constant_Value_o;
  c11_car0_B.Selector.seqctr = c11_car0_B.In1_b.cpseq.cpseq[static_cast<int32_T>
    (c11_car0_B.In1_b.cpseq.cur_cpid)].seqctr;
  c11_car0_B.Selector.time.sec = c11_car0_B.mbrt_gettime_ext[0];
  c11_car0_B.Selector.time.nanosec = static_cast<uint32_T>
    (c11_car0_B.mbrt_gettime_ext[1]);

  // Outputs for Enabled SubSystem: '<Root>/Motion Control and carinputs msg' incorporates:
  //   EnablePort: '<S1>/Enable'

  // Assignment: '<S31>/Assignment' incorporates:
  //   Assignment: '<S23>/Assignment'
  //   BusAssignment: '<S20>/Bus Assignment'
  //   BusAssignment: '<S29>/Bus Assignment'
  //   Constant: '<S31>/Constant1'
  //   DataTypeConversion: '<S23>/Data Type Conversion2'
  //   DataTypeConversion: '<S31>/Data Type Conversion2'
  //   SignalConversion generated from: '<S31>/Assignment'

  for (c11_car0_B.i_k = 0; c11_car0_B.i_k < 23; c11_car0_B.i_k++) {
    c11_car0_B.Assignment[c11_car0_B.i_k] =
      c11_car0_B.In1_b.cpseq.cpseq[c11_car0_B.i_k];
  }

  // End of Outputs for SubSystem: '<Root>/Motion Control and carinputs msg'
  c11_car0_B.Assignment[static_cast<int32_T>(c11_car0_P.Constant1_Value_k)] =
    c11_car0_B.Selector;

  // MATLABSystem: '<S36>/SourceBlock'
  c11_car0_B.b_varargout_1_b = Sub_c11_car0_1993.getLatestMessage
    (&c11_car0_B.rtb_SourceBlock_o2_m);

  // Outputs for Enabled SubSystem: '<S36>/Enabled Subsystem' incorporates:
  //   EnablePort: '<S37>/Enable'

  // Start for MATLABSystem: '<S36>/SourceBlock'
  if (c11_car0_B.b_varargout_1_b) {
    // SignalConversion generated from: '<S37>/In1'
    c11_car0_B.In1 = c11_car0_B.rtb_SourceBlock_o2_m;
  }

  // End of Start for MATLABSystem: '<S36>/SourceBlock'
  // End of Outputs for SubSystem: '<S36>/Enabled Subsystem'

  // BusAssignment: '<S29>/Bus Assignment' incorporates:
  //   Assignment: '<S23>/Assignment'
  //   Assignment: '<S31>/Assignment'
  //   BusAssignment: '<S20>/Bus Assignment'
  //   DataTypeConversion: '<S23>/Data Type Conversion2'
  //   DataTypeConversion: '<S31>/Data Type Conversion2'
  //   SignalConversion generated from: '<S29>/Bus Assignment'

  c11_car0_B.BusAssignment_c = c11_car0_B.In1_b.cpseq;

  // Outputs for Enabled SubSystem: '<Root>/Motion Control and carinputs msg' incorporates:
  //   EnablePort: '<S1>/Enable'

  for (c11_car0_B.i_k = 0; c11_car0_B.i_k < 23; c11_car0_B.i_k++) {
    c11_car0_B.BusAssignment_c.cpseq[c11_car0_B.i_k] =
      c11_car0_B.Assignment[c11_car0_B.i_k];
  }

  // End of Outputs for SubSystem: '<Root>/Motion Control and carinputs msg'

  // Logic: '<S4>/OR' incorporates:
  //   Constant: '<S38>/Constant'
  //   Gain: '<S35>/Gain'
  //   RelationalOperator: '<S38>/Compare'
  //   UnitDelay: '<S4>/Unit Delay'

  c11_car0_DW.UnitDelay_DSTATE = ((static_cast<uint64_T>(c11_car0_P.Gain_Gain) *
    c11_car0_B.In1.breaks_SL_Info.CurrentLength > c11_car0_P.Constant_Value_my) ||
    c11_car0_DW.UnitDelay_DSTATE);

  // Logic: '<S27>/OR' incorporates:
  //   MATLABSystem: '<S28>/SourceBlock'
  //   UnitDelay: '<S27>/Unit Delay'
  //
  c11_car0_DW.UnitDelay_DSTATE_o = (c11_car0_DW.UnitDelay_DSTATE_o ||
    c11_car0_B.b_varargout_1);

  // Outputs for Enabled SubSystem: '<Root>/Motion Control and carinputs msg' incorporates:
  //   EnablePort: '<S1>/Enable'

  // Logic: '<Root>/AND' incorporates:
  //   Constant: '<S18>/Constant'
  //   Constant: '<S18>/Constant1'
  //   Constant: '<S18>/Constant2'
  //   Constant: '<S18>/Constant3'
  //   Logic: '<S16>/no windup'
  //   UnitDelay: '<S27>/Unit Delay'
  //   UnitDelay: '<S4>/Unit Delay'
  //   UnitDelay: '<S9>/Loop Break'

  if (c11_car0_DW.UnitDelay_DSTATE && c11_car0_DW.UnitDelay_DSTATE_o) {
    // DataTypeConversion: '<S23>/Data Type Conversion' incorporates:
    //   BusAssignment: '<S29>/Bus Assignment'
    //   Constant: '<S29>/Constant1'
    //   DataTypeConversion: '<S29>/Data Type Conversion'
    //   Selector: '<S23>/Selector'

    c11_car0_B.d = std::floor(c11_car0_B.Assignment[static_cast<int32_T>(
      static_cast<real_T>(c11_car0_P.Constant1_Value_b))].seqctr);
    if (std::isnan(c11_car0_B.d) || std::isinf(c11_car0_B.d)) {
      c11_car0_B.d = 0.0;
    } else {
      c11_car0_B.d = std::fmod(c11_car0_B.d, 1.8446744073709552E+19);
    }

    // DataTypeConversion: '<S23>/Data Type Conversion'
    c11_car0_B.seqctr_o = c11_car0_B.d < 0.0 ? static_cast<uint64_T>(-
      static_cast<int64_T>(static_cast<uint64_T>(-c11_car0_B.d))) : static_cast<
      uint64_T>(c11_car0_B.d);

    // MATLAB Function: '<S25>/MATLAB Function' incorporates:
    //   Constant: '<Root>/carid'
    //   Constant: '<S18>/channel'
    //   Constant: '<S25>/default'

    c11_car0_MATLABFunction_i(c11_car0_P.channel_Value, c11_car0_P.carid_Value,
      c11_car0_P.default_Value, c11_car0_B.uint32Array);
    for (c11_car0_B.i_k = 0; c11_car0_B.i_k < 8; c11_car0_B.i_k++) {
      // DataTypeConversion: '<S23>/Data Type Conversion2'
      c11_car0_B.DataTypeConversion2_h[c11_car0_B.i_k] =
        c11_car0_B.uint32Array[c11_car0_B.i_k];
    }

    // S-Function (mbrt_gettime_ext): '<S23>/mbrt_gettime_ext' incorporates:
    //   Constant: '<S23>/Constant'

    // S-Function Block: <S23>/mbrt_gettime_ext
    {
      uint64_T seqctr = c11_car0_B.seqctr_o;
      uint64_T cpId = c11_car0_P.Constant_Value_md;
      uint32_T uint32ArrayElem0 = c11_car0_B.DataTypeConversion2_h[0];
      uint32_T uint32ArrayElem1 = c11_car0_B.DataTypeConversion2_h[1];
      uint32_T uint32ArrayElem2 = c11_car0_B.DataTypeConversion2_h[2];
      uint32_T uint32ArrayElem3 = c11_car0_B.DataTypeConversion2_h[3];
      uint32_T uint32ArrayElem4 = c11_car0_B.DataTypeConversion2_h[4];
      uint32_T uint32ArrayElem5 = c11_car0_B.DataTypeConversion2_h[5];
      uint32_T uint32ArrayElem6 = c11_car0_B.DataTypeConversion2_h[6];
      uint32_T uint32ArrayElem7 = c11_car0_B.DataTypeConversion2_h[7];
      uint32_T uint32Array [UINT32_ARRAY_LEN] = { uint32ArrayElem0,
        uint32ArrayElem1, uint32ArrayElem2, uint32ArrayElem3, uint32ArrayElem4,
        uint32ArrayElem5, uint32ArrayElem6, uint32ArrayElem7 };

      struct timespec ts;
      clock_gettime(CLOCK_MONOTONIC, &ts);
      c11_car0_B.mbrt_gettime_ext_l[0] = (int32_T)ts.tv_sec;
      c11_car0_B.mbrt_gettime_ext_l[1] = (int32_T)ts.tv_nsec;
      tracepoint(mbsafe, cp, seqctr, cpId, uint32Array);
    }

    // BusAssignment: '<S23>/Bus Assignment' incorporates:
    //   BusAssignment: '<S29>/Bus Assignment'
    //   Constant: '<S24>/Constant'
    //   Constant: '<S29>/Constant1'
    //   DataTypeConversion: '<S23>/Data Type Conversion5'
    //   DataTypeConversion: '<S29>/Data Type Conversion'
    //   Selector: '<S23>/Selector'

    c11_car0_B.Selector = c11_car0_P.Constant_Value_e;
    c11_car0_B.Selector.seqctr = c11_car0_B.Assignment[static_cast<int32_T>(
      static_cast<real_T>(c11_car0_P.Constant1_Value_b))].seqctr;
    c11_car0_B.Selector.time.sec = c11_car0_B.mbrt_gettime_ext_l[0];
    c11_car0_B.Selector.time.nanosec = static_cast<uint32_T>
      (c11_car0_B.mbrt_gettime_ext_l[1]);
    for (c11_car0_B.i_k = 0; c11_car0_B.i_k < 23; c11_car0_B.i_k++) {
      // BusAssignment: '<S20>/Bus Assignment' incorporates:
      //   Assignment: '<S23>/Assignment'
      //   BusAssignment: '<S29>/Bus Assignment'

      c11_car0_B.BusAssignment_c.cpseq[c11_car0_B.i_k] =
        c11_car0_B.Assignment[c11_car0_B.i_k];
    }

    // Assignment: '<S23>/Assignment' incorporates:
    //   BusAssignment: '<S20>/Bus Assignment'
    //   Constant: '<S23>/Constant1'

    c11_car0_B.BusAssignment_c.cpseq[static_cast<int32_T>
      (c11_car0_P.Constant1_Value)] = c11_car0_B.Selector;

    // BusAssignment: '<S20>/Bus Assignment' incorporates:
    //   Constant: '<S20>/Constant'
    //   Constant: '<S20>/Constant1'
    //   DataTypeConversion: '<S20>/Data Type Conversion'

    c11_car0_B.BusAssignment_c.cpseq_SL_Info.CurrentLength =
      c11_car0_ConstB.Width_l;
    c11_car0_B.BusAssignment_c.cur_cpid = static_cast<real_T>
      (c11_car0_P.Constant1_Value_c);
    c11_car0_B.BusAssignment_c.health = c11_car0_P.Constant_Value_c;

    // Outputs for Atomic SubSystem: '<S1>/Motion Control Lateral Agent'
    // MATLAB Function: '<S5>/Drive Command'
    c11_car0_B.cmd_c = c11_car0_c2_c11_car0(c11_car0_B.In1.type,
      c11_car0_B.In1.vmax, c11_car0_P.CarInputsCmdForward,
      c11_car0_P.CarInputsCmdReverse, c11_car0_P.CarInputsCmdSlow,
      c11_car0_P.ManeuverTypePark, c11_car0_P.ManeuverTypePathFollow,
      c11_car0_P.CarInputsCmdHalt, c11_car0_P.ManeuverTypeLaneChange,
      c11_car0_P.ManeuverTypeBreakupLaneChange);

    // Outputs for Atomic SubSystem: '<S5>/Speed Control'
    // Sum: '<S14>/e' incorporates:
    //   Constant: '<Root>/carid'
    //   Selector: '<S5>/Selector'

    c11_car0_B.e = c11_car0_B.In1.vmax -
      c11_car0_B.In1_b.list[c11_car0_P.carid_Value].v;

    // Outputs for Enabled SubSystem: '<S16>/I' incorporates:
    //   EnablePort: '<S17>/Enable'

    if (!c11_car0_DW.LoopBreak_DSTATE) {
      // Sum: '<S17>/ui' incorporates:
      //   Gain: '<S17>/dt Ti'
      //   UnitDelay: '<S17>/uiold'

      c11_car0_B.ui = c11_car0_P.dtTi_Gain * c11_car0_B.e +
        c11_car0_DW.uiold_DSTATE_c;

      // Update for UnitDelay: '<S17>/uiold'
      c11_car0_DW.uiold_DSTATE_c = c11_car0_B.ui;
    }

    // End of Outputs for SubSystem: '<S16>/I'

    // Gain: '<S14>/kp' incorporates:
    //   Gain: '<S15>/Td Ta'
    //   Logic: '<S16>/no windup'
    //   Sum: '<S14>/usum'
    //   Sum: '<S15>/Add'
    //   UnitDelay: '<S15>/uiold'
    //   UnitDelay: '<S9>/Loop Break'

    c11_car0_B.kp = ((c11_car0_B.e - c11_car0_DW.uiold_DSTATE) *
                     c11_car0_P.TdTa_Gain + (c11_car0_B.e + c11_car0_B.ui)) *
      c11_car0_P.P_cv_kr;

    // Saturate: '<S9>/Saturation'
    if (c11_car0_B.kp > c11_car0_P.P_p_un_max) {
      c11_car0_B.cv_u_saturated = c11_car0_P.P_p_un_max;
    } else if (c11_car0_B.kp < c11_car0_P.P_p_un_min) {
      c11_car0_B.cv_u_saturated = c11_car0_P.P_p_un_min;
    } else {
      c11_car0_B.cv_u_saturated = c11_car0_B.kp;
    }

    // End of Saturate: '<S9>/Saturation'

    // RelationalOperator: '<S9>/Relational Operator' incorporates:
    //   UnitDelay: '<S9>/Loop Break'

    c11_car0_DW.LoopBreak_DSTATE = (c11_car0_B.cv_u_saturated != c11_car0_B.kp);

    // Update for UnitDelay: '<S15>/uiold'
    c11_car0_DW.uiold_DSTATE = c11_car0_B.e;

    // End of Outputs for SubSystem: '<S5>/Speed Control'

    // Outputs for Atomic SubSystem: '<S5>/Lateral Control'
    // MATLAB Function: '<S8>/ObsGrid'
    c11_car0_ObsGrid();

    // MATLAB Function: '<S12>/MATLAB Function'
    c11_car0_MATLABFunction(&self_sf_MATLABFunction_j, c11_car0_B.grid,
      &c11_car0_B.e);

    // End of Outputs for SubSystem: '<S5>/Lateral Control'
    // End of Outputs for SubSystem: '<S1>/Motion Control Lateral Agent'

    // BusAssignment: '<S19>/Bus Assignment' incorporates:
    //   BusCreator: '<S5>/Bus Creator'
    //   Constant: '<Root>/carid'
    //   Constant: '<S21>/Constant'

    c11_car0_B.BusAssignment = c11_car0_P.Constant_Value_d;
    c11_car0_B.BusAssignment.carid = c11_car0_P.carid_Value;

    // Outputs for Atomic SubSystem: '<S1>/Motion Control Lateral Agent'
    c11_car0_B.BusAssignment.cmd = c11_car0_B.cmd_c;
    c11_car0_B.BusAssignment.pedals = c11_car0_B.cv_u_saturated;
    c11_car0_B.BusAssignment.steering = c11_car0_B.e;

    // End of Outputs for SubSystem: '<S1>/Motion Control Lateral Agent'
    c11_car0_B.BusAssignment.cpseq = c11_car0_B.BusAssignment_c;

    // MATLABSystem: '<S22>/SinkBlock'
    Pub_c11_car0_2096.publish(&c11_car0_B.BusAssignment);
    c11_car0_Y.carinputs1.cmd = c11_car0_P.CarInputsCmdHalt;
    c11_car0_Y.carinputs1.pedals = c11_car0_P.Constant1_Value_ks;
    c11_car0_Y.carinputs1.steering = c11_car0_P.Constant2_Value;
    c11_car0_Y.carinputs1.cpseq = c11_car0_P.P_cpseq;
  }

  // End of Logic: '<Root>/AND'
  // End of Outputs for SubSystem: '<Root>/Motion Control and carinputs msg'

  // Outport: '<Root>/default1' incorporates:
  //   Constant: '<Root>/Constant1'

  c11_car0_Y.default1 = c11_car0_P.Constant1_Value_a;
}

// Model initialize function
void c11_car0::initialize()
{
  c11_car0_setupGpuResources();

  // InitializeConditions for UnitDelay: '<S4>/Unit Delay'
  c11_car0_DW.UnitDelay_DSTATE = c11_car0_P.UnitDelay_InitialCondition;

  // InitializeConditions for UnitDelay: '<S27>/Unit Delay'
  c11_car0_DW.UnitDelay_DSTATE_o = c11_car0_P.UnitDelay_InitialCondition_h;

  // SystemInitialize for Enabled SubSystem: '<S28>/Enabled Subsystem'
  // SystemInitialize for Outport: '<S30>/Out1' incorporates:
  //   SignalConversion generated from: '<S30>/In1'

  c11_car0_B.In1_b = c11_car0_P.Out1_Y0_n;

  // End of SystemInitialize for SubSystem: '<S28>/Enabled Subsystem'

  // SystemInitialize for Enabled SubSystem: '<S36>/Enabled Subsystem'
  // SystemInitialize for SignalConversion generated from: '<S37>/In1' incorporates:
  //   Outport: '<S37>/Out1'

  c11_car0_B.In1 = c11_car0_P.Out1_Y0;

  // End of SystemInitialize for SubSystem: '<S36>/Enabled Subsystem'

  // SystemInitialize for Enabled SubSystem: '<Root>/Motion Control and carinputs msg' 
  // Start for Constant: '<S18>/Constant'
  c11_car0_Y.carinputs1.cmd = c11_car0_P.CarInputsCmdHalt;

  // Start for Constant: '<S18>/Constant1'
  c11_car0_Y.carinputs1.pedals = c11_car0_P.Constant1_Value_ks;

  // Start for Constant: '<S18>/Constant2'
  c11_car0_Y.carinputs1.steering = c11_car0_P.Constant2_Value;

  // Start for Constant: '<S18>/Constant3'
  c11_car0_Y.carinputs1.cpseq = c11_car0_P.P_cpseq;

  // SystemInitialize for Atomic SubSystem: '<S1>/Motion Control Lateral Agent'
  // SystemInitialize for Atomic SubSystem: '<S5>/Speed Control'
  // InitializeConditions for UnitDelay: '<S15>/uiold'
  c11_car0_DW.uiold_DSTATE = c11_car0_P.uiold_InitialCondition_j;

  // InitializeConditions for UnitDelay: '<S9>/Loop Break'
  c11_car0_DW.LoopBreak_DSTATE = c11_car0_P.LoopBreak_InitialCondition;

  // SystemInitialize for Enabled SubSystem: '<S16>/I'
  // InitializeConditions for UnitDelay: '<S17>/uiold'
  c11_car0_DW.uiold_DSTATE_c = c11_car0_P.uiold_InitialCondition;

  // SystemInitialize for Sum: '<S17>/ui' incorporates:
  //   Outport: '<S17>/u'

  c11_car0_B.ui = c11_car0_P.u_Y0;

  // End of SystemInitialize for SubSystem: '<S16>/I'
  // End of SystemInitialize for SubSystem: '<S5>/Speed Control'

  // SystemInitialize for Atomic SubSystem: '<S5>/Lateral Control'
  // SystemInitialize for MATLAB Function: '<S8>/ObsGrid'
  c11_car0_ObsGrid_Init();

  // SystemInitialize for MATLAB Function: '<S12>/MATLAB Function'
  c11_car0_MATLABFunction_Init(&self_sf_MATLABFunction_j);

  // End of SystemInitialize for SubSystem: '<S5>/Lateral Control'
  // End of SystemInitialize for SubSystem: '<S1>/Motion Control Lateral Agent'

  // Start for MATLABSystem: '<S22>/SinkBlock'
  c11_car0_DW.obj.QOSAvoidROSNamespaceConventions = false;
  c11_car0_DW.obj.matlabCodegenIsDeleted = false;
  c11_car0_DW.obj.isSetupComplete = false;
  c11_car0_DW.obj.isInitialized = 1;
  c11_car0_Publisher_setupImpl(&c11_car0_DW.obj);
  c11_car0_DW.obj.isSetupComplete = true;

  // End of SystemInitialize for SubSystem: '<Root>/Motion Control and carinputs msg' 

  // Start for MATLABSystem: '<S28>/SourceBlock'
  c11_car0_DW.obj_o.QOSAvoidROSNamespaceConventions = false;
  c11_car0_DW.obj_o.matlabCodegenIsDeleted = false;
  c11_car0_DW.obj_o.isSetupComplete = false;
  c11_car0_DW.obj_o.isInitialized = 1;
  c11_car0_Subscriber_setupImpl(&c11_car0_DW.obj_o);
  c11_car0_DW.obj_o.isSetupComplete = true;

  // Start for MATLABSystem: '<S36>/SourceBlock'
  c11_car0_DW.obj_d.QOSAvoidROSNamespaceConventions = false;
  c11_car0_DW.obj_d.matlabCodegenIsDeleted = false;
  c11_car0_DW.obj_d.isSetupComplete = false;
  c11_car0_DW.obj_d.isInitialized = 1;
  c11_car0_Subscriber_setupImpl_b(&c11_car0_DW.obj_d);
  c11_car0_DW.obj_d.isSetupComplete = true;
}

// Model terminate function
void c11_car0::terminate()
{
  // Terminate for MATLABSystem: '<S28>/SourceBlock'
  if (!c11_car0_DW.obj_o.matlabCodegenIsDeleted) {
    c11_car0_DW.obj_o.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S28>/SourceBlock'

  // Terminate for MATLABSystem: '<S36>/SourceBlock'
  if (!c11_car0_DW.obj_d.matlabCodegenIsDeleted) {
    c11_car0_DW.obj_d.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S36>/SourceBlock'

  // Terminate for Enabled SubSystem: '<Root>/Motion Control and carinputs msg'
  // Terminate for Atomic SubSystem: '<S1>/Motion Control Lateral Agent'
  // Terminate for Atomic SubSystem: '<S5>/Lateral Control'
  // Terminate for MATLAB Function: '<S8>/ObsGrid'
  c11_car0_ObsGrid_Term();

  // Terminate for MATLAB Function: '<S12>/MATLAB Function'
  c11_car0_MATLABFunction_Term(&self_sf_MATLABFunction_j);

  // End of Terminate for SubSystem: '<S5>/Lateral Control'
  // End of Terminate for SubSystem: '<S1>/Motion Control Lateral Agent'

  // Terminate for MATLABSystem: '<S22>/SinkBlock'
  if (!c11_car0_DW.obj.matlabCodegenIsDeleted) {
    c11_car0_DW.obj.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S22>/SinkBlock'
  // End of Terminate for SubSystem: '<Root>/Motion Control and carinputs msg'
  c11_car0_cleanupGpuResources();
}

// Constructor
c11_car0::c11_car0(DeepLearning_c11_car0_T *c11_car0_DeepLearning) :
  c11_car0_U(),
  c11_car0_Y(),
  c11_car0_B(),
  c11_car0_DW(),
  self_sf_MATLABFunction_j(),
  c11_car0_DL_ref(),
  c11_car0_M()
{
  self_sf_MATLABFunction_j.MATLABFunction_DL_ref =
    &c11_car0_DeepLearning->c11_car0_DL_data;
  c11_car0_DL_ref = c11_car0_DeepLearning;
}

// Destructor
// Currently there is no destructor body generated.
c11_car0::~c11_car0() = default;

// Real-Time Model get method
RT_MODEL_c11_car0_T * c11_car0::getRTM()
{
  return (&c11_car0_M);
}

//
// File trailer for generated code.
//
// [EOF]
//
