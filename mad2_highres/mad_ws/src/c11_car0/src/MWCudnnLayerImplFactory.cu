#ifdef PRECOMPILE_LAYERFILES
#include "layer/MWLayerImplFactory.hpp"
#include "layer/MWCNNLayerImplBase.hpp"
#else
#include "MWLayerImplFactory.hpp"
#include "MWCNNLayerImplBase.hpp"
#endif
#include "MWCudnnLayerImplFactory.hpp"
#include "MWCudnnCNNLayerImpl.hpp"
#include "MWCudnnTargetNetworkImpl.hpp"
 class MWCNNLayer;
#ifndef CREATE_INPUT_LAYER_IMPL_DEFINITION
#define CREATE_INPUT_LAYER_IMPL_DEFINITION

#include "MWCudnnInputLayerImpl.hpp"
MWCNNLayerImplBase* MWCudnnLayerImplFactory::createInputLayerImpl(MWCNNLayer* arg1,
MWTargetNetworkImplBase* arg2) {
return new MWCudnnTarget::MWInputLayerImpl(arg1,
static_cast<MWCudnnTarget::MWTargetNetworkImpl*>(arg2));
}

#endif

#ifndef CREATE_CONV_LAYER_IMPL_DEFINITION
#define CREATE_CONV_LAYER_IMPL_DEFINITION

#include "MWCudnnConvLayerImpl.hpp"
MWCNNLayerImplBase* MWCudnnLayerImplFactory::createConvLayerImpl(MWCNNLayer* arg1,
MWTargetNetworkImplBase* arg2,
int arg3,
int arg4,
int arg5,
int arg6,
int arg7,
int arg8,
int arg9,
int arg10,
int arg11,
int arg12,
int arg13,
int arg14,
int arg15,
const char* arg16,
const char* arg17) {
return new MWCudnnTarget::MWConvLayerImpl(arg1,
static_cast<MWCudnnTarget::MWTargetNetworkImpl*>(arg2),
arg3,
arg4,
arg5,
arg6,
arg7,
arg8,
arg9,
arg10,
arg11,
arg12,
arg13,
arg14,
arg15,
arg16,
arg17);
}

#endif

#ifndef CREATE_TANH_LAYER_IMPL_DEFINITION
#define CREATE_TANH_LAYER_IMPL_DEFINITION

#include "MWCudnnTanhLayerImpl.hpp"
MWCNNLayerImplBase* MWCudnnLayerImplFactory::createTanhLayerImpl(MWCNNLayer* arg1,
MWTargetNetworkImplBase* arg2) {
return new MWCudnnTarget::MWTanhLayerImpl(arg1,
static_cast<MWCudnnTarget::MWTargetNetworkImpl*>(arg2));
}

#endif

#ifndef CREATE_FC_LAYER_IMPL_DEFINITION
#define CREATE_FC_LAYER_IMPL_DEFINITION

#include "MWCudnnFCLayerImpl.hpp"
MWCNNLayerImplBase* MWCudnnLayerImplFactory::createFCLayerImpl(MWCNNLayer* arg1,
MWTargetNetworkImplBase* arg2,
int arg3,
int arg4,
const char* arg5,
const char* arg6) {
return new MWCudnnTarget::MWFCLayerImpl(arg1,
static_cast<MWCudnnTarget::MWTargetNetworkImpl*>(arg2),
arg3,
arg4,
arg5,
arg6);
}

#endif

#ifndef CREATE_CLIPPEDRELU_LAYER_IMPL_DEFINITION
#define CREATE_CLIPPEDRELU_LAYER_IMPL_DEFINITION

#include "MWCudnnClippedReLULayerImpl.hpp"
MWCNNLayerImplBase* MWCudnnLayerImplFactory::createClippedReLULayerImpl(MWCNNLayer* arg1,
MWTargetNetworkImplBase* arg2,
float arg3) {
return new MWCudnnTarget::MWClippedReLULayerImpl(arg1,
static_cast<MWCudnnTarget::MWTargetNetworkImpl*>(arg2),
arg3);
}

#endif

#ifndef CREATE_ELEMENTWISEAFFINE_LAYER_IMPL_DEFINITION
#define CREATE_ELEMENTWISEAFFINE_LAYER_IMPL_DEFINITION

#include "MWCudnnElementwiseAffineLayerImpl.hpp"
MWCNNLayerImplBase* MWCudnnLayerImplFactory::createElementwiseAffineLayerImpl(MWCNNLayer* arg1,
MWTargetNetworkImplBase* arg2,
int arg3,
int arg4,
int arg5,
int arg6,
int arg7,
int arg8,
bool arg9,
int arg10,
int arg11,
const char* arg12,
const char* arg13) {
return new MWCudnnTarget::MWElementwiseAffineLayerImpl(arg1,
static_cast<MWCudnnTarget::MWTargetNetworkImpl*>(arg2),
arg3,
arg4,
arg5,
arg6,
arg7,
arg8,
arg9,
arg10,
arg11,
arg12,
arg13);
}

#endif

#ifndef CREATE_OUTPUT_LAYER_IMPL_DEFINITION
#define CREATE_OUTPUT_LAYER_IMPL_DEFINITION

#include "MWCudnnOutputLayerImpl.hpp"
MWCNNLayerImplBase* MWCudnnLayerImplFactory::createOutputLayerImpl(MWCNNLayer* arg1,
MWTargetNetworkImplBase* arg2) {
return new MWCudnnTarget::MWOutputLayerImpl(arg1,
static_cast<MWCudnnTarget::MWTargetNetworkImpl*>(arg2));
}

#endif
