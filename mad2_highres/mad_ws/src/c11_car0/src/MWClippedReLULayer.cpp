/* Copyright 2017-2022 The MathWorks, Inc. */

#include "MWClippedReLULayer.hpp"
#include "MWCNNLayerImplBase.hpp"
#include "MWTensorBase.hpp"
#include "MWCNNLayer.hpp"
#include "MWTargetNetworkImplBase.hpp"
#include "MWLayerImplFactory.hpp"

MWClippedReLULayer::MWClippedReLULayer() {
}

MWClippedReLULayer::~MWClippedReLULayer() {
}

// Create ClippedReLULayer
void MWClippedReLULayer::createClippedReLULayer(MWTargetNetworkImplBase* ntwk_impl,
                                                MWTensorBase* MW_mangled_in,
                                                float MW_mangled_aCeiling,
                                                const char* outFormat,
                                                int outbufIdx) {
    setInputTensor(MW_mangled_in);
    allocateOutputTensor<float>(-1, -1, -1, -1, -1, NULL, outFormat);

    getOutputTensor(0)->setopBufIndex(outbufIdx);

    MWLayerImplFactory* factory = ntwk_impl->getLayerImplFactory();
    m_impl = factory->createClippedReLULayerImpl(this, ntwk_impl, MW_mangled_aCeiling);
}

void MWClippedReLULayer::propagateSize() {
    resizeOutputTensor(getInputTensor()->getHeight(), getInputTensor()->getWidth(),
                       getInputTensor()->getChannels(), getInputTensor()->getBatchSize(),
                       getInputTensor()->getSequenceLength());

    m_impl->propagateSize();
}
