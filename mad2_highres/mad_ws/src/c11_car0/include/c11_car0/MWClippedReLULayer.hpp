/* Copyright 2017-2022 The MathWorks, Inc. */

#ifndef MW_CLIPPED_RELU
#define MW_CLIPPED_RELU

#include "MWCNNLayer.hpp"

#include "shared_layers_export_macros.hpp"

class MWTargetNetworkImplBase;
class MWTensorBase;

/**
 *  Codegen class for Clipped ReLU Layer
 *  Clipped rectified linear unit (ReLU) layer

 *  ClippedReLU(x, ceiling) = min(max(0, x), ceiling)
 **/
class DLCODER_EXPORT_CLASS MWClippedReLULayer : public MWCNNLayer {
  public:
    MWClippedReLULayer();
    ~MWClippedReLULayer();

    // args: [previousLayer, ceiling]
    void createClippedReLULayer(MWTargetNetworkImplBase*, MWTensorBase*, float, const char*, int);
    void propagateSize();
};

#endif
