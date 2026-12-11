//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: model0_c11_car00.cu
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
#include "model0_c11_car00.h"
#include "c11_car0.h"

void model0_c11_car00::allocate()
{
  targetImpl->allocate(225, 2);
  for (int32_T idx{0}; idx < 11; idx++) {
    layers[idx]->allocate();
  }

  (static_cast<MWTensor<real32_T> *>(inputTensors))->setData(layers[0]
    ->getLayerOutput(0));
}

void model0_c11_car00::postsetup()
{
  targetImpl->postSetup(layers, numLayers);
}

void model0_c11_car00::setSize()
{
  for (int32_T idx{0}; idx < 11; idx++) {
    layers[idx]->propagateSize();
  }

  allocate();
  postsetup();
}

void model0_c11_car00::resetState()
{
}

void model0_c11_car00::setup()
{
  if (isInitialized) {
    resetState();
  } else {
    targetImpl->preSetup();
    targetImpl->setAutoTune(true);
    (static_cast<MWInputLayer *>(layers[0]))->createInputLayer(targetImpl,
      inputTensors, "SSCB", 0);
    (static_cast<MWConvLayer *>(layers[1]))->createConvLayer(targetImpl, layers
      [0]->getOutputTensor(0), 10, 10, 1, 8, 5, 5, 5, 5, 5, 5, 1, 1, 1,
      "./c11_car0_ert_rtw/cnn_model0_c11_car00_conv_w.bin",
      "./c11_car0_ert_rtw/cnn_model0_c11_car00_conv_b.bin", "SSCB", 1);
    (static_cast<MWTanhLayer *>(layers[2]))->createTanhLayer(targetImpl, layers
      [1]->getOutputTensor(0), "SSCB", 1);
    (static_cast<MWFCLayer *>(layers[3]))->createFCLayer(targetImpl, layers[2]
      ->getOutputTensor(0), 128, 8,
      "./c11_car0_ert_rtw/cnn_model0_c11_car00_fc_1_w.bin",
      "./c11_car0_ert_rtw/cnn_model0_c11_car00_fc_1_b.bin", "CB", 0);
    (static_cast<MWTanhLayer *>(layers[4]))->createTanhLayer(targetImpl, layers
      [3]->getOutputTensor(0), "CB", 0);
    (static_cast<MWFCLayer *>(layers[5]))->createFCLayer(targetImpl, layers[4]
      ->getOutputTensor(0), 8, 64,
      "./c11_car0_ert_rtw/cnn_model0_c11_car00_fc_2_w.bin",
      "./c11_car0_ert_rtw/cnn_model0_c11_car00_fc_2_b.bin", "CB", 1);
    (static_cast<MWTanhLayer *>(layers[6]))->createTanhLayer(targetImpl, layers
      [5]->getOutputTensor(0), "CB", 1);
    (static_cast<MWFCLayer *>(layers[7]))->createFCLayer(targetImpl, layers[6]
      ->getOutputTensor(0), 64, 1,
      "./c11_car0_ert_rtw/cnn_model0_c11_car00_fc_3_w.bin",
      "./c11_car0_ert_rtw/cnn_model0_c11_car00_fc_3_b.bin", "CB", 0);
    (static_cast<MWClippedReLULayer *>(layers[8]))->createClippedReLULayer
      (targetImpl, layers[7]->getOutputTensor(0), 1.0F, "CB", 0);
    (static_cast<MWElementwiseAffineLayer *>(layers[9]))
      ->createElementwiseAffineLayer(targetImpl, layers[8]->getOutputTensor(0),
      1, 1, 1, 1, 1, 1, false, -1, -1,
      "./c11_car0_ert_rtw/cnn_model0_c11_car00_scaling_scale.bin",
      "./c11_car0_ert_rtw/cnn_model0_c11_car00_scaling_offset.bin", "CB", 0);
    (static_cast<MWOutputLayer *>(layers[10]))->createOutputLayer(targetImpl,
      layers[9]->getOutputTensor(0), "CB", 0);
    outputTensors = layers[10]->getOutputTensor(0);
    setSize();
  }

  isInitialized = true;
}

void model0_c11_car00::activations(int32_T layerIdx)
{
  for (int32_T idx{0}; idx <= layerIdx; idx++) {
    layers[idx]->predict();
  }
}

real32_T *model0_c11_car00::getInputDataPointer(int32_T)
{
  return (static_cast<MWTensor<real32_T> *>(inputTensors))->getData();
}

int32_T model0_c11_car00::getLayerOutputSize(int32_T layerIndex, int32_T
  portIndex)
{
  return static_cast<uint32_T>(layers[layerIndex]->getOutputTensor(portIndex)
    ->getNumElements()) * sizeof(real32_T);
}

real32_T *model0_c11_car00::getLayerOutput(int32_T layerIndex, int32_T portIndex)
{
  return layers[layerIndex]->getLayerOutput(portIndex);
}

void model0_c11_car00::deallocate()
{
  targetImpl->deallocate();
  for (int32_T idx{0}; idx < 11; idx++) {
    layers[idx]->deallocate();
  }
}

void model0_c11_car00::cleanup()
{
  isInitialized = false;
  deallocate();
  for (int32_T idx{0}; idx < 11; idx++) {
    layers[idx]->cleanup();
  }

  if (targetImpl) {
    targetImpl->cleanup();
  }
}

model0_c11_car00::model0_c11_car00()
{
  numLayers = 11;
  isInitialized = false;
  targetImpl = 0;
  layers[0] = new MWInputLayer;
  layers[0]->setName("obs");
  layers[1] = new MWConvLayer;
  layers[1]->setName("conv");
  layers[2] = new MWTanhLayer;
  layers[2]->setName("layer_1");
  layers[2]->setInPlaceIndex(0, 0);
  layers[3] = new MWFCLayer;
  layers[3]->setName("fc_1");
  layers[4] = new MWTanhLayer;
  layers[4]->setName("layer_2");
  layers[4]->setInPlaceIndex(0, 0);
  layers[5] = new MWFCLayer;
  layers[5]->setName("fc_2");
  layers[6] = new MWTanhLayer;
  layers[6]->setName("layer_3");
  layers[6]->setInPlaceIndex(0, 0);
  layers[7] = new MWFCLayer;
  layers[7]->setName("fc_3");
  layers[8] = new MWClippedReLULayer;
  layers[8]->setName("clippedrelu");
  layers[8]->setInPlaceIndex(0, 0);
  layers[9] = new MWElementwiseAffineLayer;
  layers[9]->setName("scaling");
  layers[9]->setInPlaceIndex(0, 0);
  layers[10] = new MWOutputLayer;
  layers[10]->setName("output_scaling");
  layers[10]->setInPlaceIndex(0, 0);
  targetImpl = new MWCudnnTarget::MWTargetNetworkImpl;
  inputTensors = new MWTensor<real32_T>;
  inputTensors->setHeight(15);
  inputTensors->setWidth(15);
  inputTensors->setChannels(1);
  inputTensors->setBatchSize(1);
  inputTensors->setSequenceLength(1);
}

real32_T *model0_c11_car00::getInputDataPointer()
{
  return (static_cast<MWTensor<real32_T> *>(inputTensors))->getData();
}

real32_T *model0_c11_car00::getOutputDataPointer(int32_T)
{
  return (static_cast<MWTensor<real32_T> *>(outputTensors))->getData();
}

real32_T *model0_c11_car00::getOutputDataPointer()
{
  return (static_cast<MWTensor<real32_T> *>(outputTensors))->getData();
}

int32_T model0_c11_car00::getBatchSize()
{
  return inputTensors->getBatchSize();
}

int32_T model0_c11_car00::getOutputSequenceLength(int32_T layerIndex, int32_T
  portIndex)
{
  return layers[layerIndex]->getOutputTensor(portIndex)->getSequenceLength();
}

model0_c11_car00::~model0_c11_car00()
{
  if (isInitialized) {
    cleanup();
  }

  for (int32_T idx{0}; idx < 11; idx++) {
    delete layers[idx];
  }

  if (targetImpl) {
    delete targetImpl;
  }

  delete inputTensors;
}

//
// File trailer for generated code.
//
// [EOF]
//
