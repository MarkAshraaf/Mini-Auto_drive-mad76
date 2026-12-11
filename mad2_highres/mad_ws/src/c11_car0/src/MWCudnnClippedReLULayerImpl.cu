#include "MWKernelHeaders.hpp"
#include "MWCudnnCommonHeaders.hpp"
#include "MWCudnnClippedReLULayerImpl.hpp"
#include <cmath>
 namespace MWCudnnTarget { 
MWClippedReLULayerImpl::MWClippedReLULayerImpl(MWCNNLayer* layer, 
MWTargetNetworkImpl* ntwk_impl, float FshVHIJMRAhtQirYPlZd) : 
MWCNNLayerImpl(layer, ntwk_impl) , MRnAxrRZGjgErnCjJcbo(FshVHIJMRAhtQirYPlZd) { } 
void MWClippedReLULayerImpl::clippedReLUForwardImpl(int dJcdBfQQLhIAYHPxwQeg, 
float MRnAxrRZGjgErnCjJcbo, float* input, float* output) { const int 
threadsPerWarp = 32; int shEncNmxJsMuJKwbrwok = ((dJcdBfQQLhIAYHPxwQeg + 
threadsPerWarp - 1)/threadsPerWarp) * threadsPerWarp; 
shEncNmxJsMuJKwbrwok = (shEncNmxJsMuJKwbrwok < 1024) ? 
shEncNmxJsMuJKwbrwok : 1024; int KCudOrFMfgCzUPMcdePX = 
(dJcdBfQQLhIAYHPxwQeg + shEncNmxJsMuJKwbrwok - 1) / 
shEncNmxJsMuJKwbrwok; ClippedReLUImpl_kernel<<<KCudOrFMfgCzUPMcdePX, 
shEncNmxJsMuJKwbrwok>>>( input, output, MRnAxrRZGjgErnCjJcbo, 
dJcdBfQQLhIAYHPxwQeg); } void MWClippedReLULayerImpl::propagateSize() { } void 
MWClippedReLULayerImpl::predict() { MWTensorBase* ipTensorBase = 
getLayer()->getInputTensor(0); MWTensorBase* opTensorBase = 
getLayer()->getOutputTensor(0); MWTensor<float>* ipTensor = 
static_cast<MWTensor<float>*>(ipTensorBase); MWTensor<float>* opTensor = 
static_cast<MWTensor<float>*>(opTensorBase); 
clippedReLUForwardImpl(opTensor->getNumElements(), MRnAxrRZGjgErnCjJcbo, 
ipTensor->getData(), opTensor->getData()); } void 
MWClippedReLULayerImpl::cleanup() { } } 