/* Copyright 2017-2022 The MathWorks, Inc. */

#ifndef MW_CUDNN_CLIPPED_RELU_IMPL
#define MW_CUDNN_CLIPPED_RELU_IMPL

#include "MWCudnnCNNLayerImpl.hpp"

class MWCNNLayer;

namespace MWCudnnTarget {

class MWTargetNetworkImpl;

class MWClippedReLULayerImpl : public MWCNNLayerImpl {
  public:
    MWClippedReLULayerImpl(MWCNNLayer* layer,
                           MWTargetNetworkImpl* ntwk_impl,
                           float FshVHIJMRAhtQirYPlZd);
    ~MWClippedReLULayerImpl() {
    }

    void predict();
    void cleanup();
    void propagateSize();

  private:
    float MRnAxrRZGjgErnCjJcbo;

  private:
    void clippedReLUForwardImpl(int dJcdBfQQLhIAYHPxwQeg,
                                float MRnAxrRZGjgErnCjJcbo,
                                float* input,
                                float* output);
};

} // namespace MWCudnnTarget

#endif
