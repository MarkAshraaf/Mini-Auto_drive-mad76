//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: model0_c11_car00.h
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
#ifndef model0_c11_car00_h_
#define model0_c11_car00_h_
#include "MWCudnnTargetNetworkImpl.hpp"
#include "MWTensorBase.hpp"
#include "MWTensor.hpp"
#include "MWCNNLayer.hpp"
#include "MWInputLayer.hpp"
#include "MWConvLayer.hpp"
#include "MWTanhLayer.hpp"
#include "MWFCLayer.hpp"
#include "MWClippedReLULayer.hpp"
#include "MWElementwiseAffineLayer.hpp"
#include "MWOutputLayer.hpp"
#include "MWActivationFunctionType.hpp"
#include "MWRNNParameterTypes.hpp"
#include "MWTargetTypes.hpp"
#include "shared_layers_export_macros.hpp"
#include "MWKernelHeaders.hpp"
#include "MWCudnnCustomLayerBase.hpp"
#include "MWCudnnCommonHeaders.hpp"
#include "rtwtypes.h"

class model0_c11_car00
{
 public:
  boolean_T isInitialized;
  boolean_T matlabCodegenIsDeleted;
  model0_c11_car00();
  void setSize();
  void resetState();
  void setup();
  void activations(int32_T layerIdx);
  void cleanup();
  real32_T *getLayerOutput(int32_T layerIndex, int32_T portIndex);
  int32_T getLayerOutputSize(int32_T layerIndex, int32_T portIndex);
  real32_T *getInputDataPointer(int32_T index);
  real32_T *getInputDataPointer();
  real32_T *getOutputDataPointer(int32_T index);
  real32_T *getOutputDataPointer();
  int32_T getBatchSize();
  int32_T getOutputSequenceLength(int32_T layerIndex, int32_T portIndex);
  ~model0_c11_car00();
 private:
  int32_T numLayers;
  MWTensorBase *inputTensors;
  MWTensorBase *outputTensors;
  MWCNNLayer *layers[11];
  MWCudnnTarget::MWTargetNetworkImpl *targetImpl;
  void allocate();
  void postsetup();
  void deallocate();
};

#endif                                 // model0_c11_car00_h_

//
// File trailer for generated code.
//
// [EOF]
//
