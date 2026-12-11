/**
  * Mini-Auto-Drive MAD
  *
  * Copyright (C) 2019, Frank Traenkle, http://www.modbas.de
  *
  * Sequential Monte Carlo
  */

#pragma once

#include <vitis_common/common/ros_opencl_120.hpp>
#include <vitis_common/common/utilities.hpp>
#include <memory>
#include <array>
#include <fstream>
#include "ErrorStrings.hpp"
#include "mbmad/Random.hpp"
#include "mbmad/Utils.hpp"
#include "mbmad/CheckpointGraph.hpp"
#include "mbsafe/Platform.hpp"
#include "mbsafe/CheckpointSequence.hpp"
#include "mbsafe/CheckpointDeadlineMonitor.hpp"
#include "mbsafe/CheckpointJitterMonitor.hpp"
#include "mbsafe/Task.hpp"

#include "Particle.hpp"

namespace mbmad {

/**
 * @brief SMC template class
 */
template <const std::size_t M> class Smc  //, typename Particle> class Smc
{
public:
  /**
   * @brief Constructor
   */
  Smc() noexcept
  {
    initParticles();
    //initRandomNumbers();
  }

  bool init(int argc, char** argv){
    initDevice(argc, argv);
    initMemoryObjects();
  }

  void initDevice(int argc, char** argv) 
  {
    cl_int buildErr;
    std::string binaryFile = (argc != 2) ? "smc_accelerated.xclbin" : argv[1];
    unsigned fileBufSize;
    std::vector<cl::Device> devices = get_xilinx_devices();
    devices.resize(1);
    cl::Device device = devices[0];
    cl::Context context(device, NULL, NULL, NULL, &err[0]);
    char* fileBuf = read_binary_file(binaryFile, fileBufSize);
    cl::Program::Binaries bins{{fileBuf, fileBufSize}};
    cl::Program program(context, devices, bins, NULL, &buildErr);

    if (buildErr != CL_SUCCESS) {
        std::cerr << "Build failed!\nError code: " << buildErr << std::endl;
        std::string buildLog = program.getBuildInfo<CL_PROGRAM_BUILD_LOG>(devices[0]);

        std::cerr << buildLog << std::endl;
    } else {
        std::cerr << "Build succeeded." << std::endl;
    }

    queue = cl::CommandQueue(context, devices[0], CL_QUEUE_PROFILING_ENABLE | CL_QUEUE_OUT_OF_ORDER_EXEC_MODE_ENABLE);

    kernelSample = cl::Kernel(program, "sampleParticles", &err[0]);

    xvecBuf = cl::Buffer(context, CL_MEM_ALLOC_HOST_PTR | CL_MEM_READ_ONLY, sizeof(float) * 6 * M);
    wvecBuf = cl::Buffer(context, CL_MEM_ALLOC_HOST_PTR | CL_MEM_READ_WRITE, sizeof(float) * M);
    wtotBuf = cl::Buffer(context, CL_MEM_ALLOC_HOST_PTR | CL_MEM_READ_WRITE, sizeof(float));
    ovecBuf = cl::Buffer(context, CL_MEM_ALLOC_HOST_PTR | CL_MEM_READ_ONLY, sizeof(float) * 3);
    randBuf = cl::Buffer(context, CL_MEM_ALLOC_HOST_PTR | CL_MEM_READ_WRITE, sizeof(float) * (M * 4));
  }

  void initMemoryObjects() 
  {
    err[3] = kernelSample.setArg(0, xvecBuf);
    err[4] = kernelSample.setArg(1, wvecBuf);
    err[6] = kernelSample.setArg(2, randBuf);

    queue.finish();
  }

  void initRandomNumbers() 
  {
    std::random_device rd;
    MT.at(0) = rd();

    for (std::size_t i = 1; i < 623; ++i) 
    {
      MT.at(i) = 1812433253 * (MT.at(i-1) ^ (MT.at(i-1) >> 30)) + i;
    }
  }

  void step(const std::array<float, 3>& z, mbsafe::CheckpointSequence& cpSeq)  //(const typename Particle::OutputsType& z)
  {
    wtot = 0.0F;

    std::array<float, numWorkGroupsRed> wtotReduce {};

    cl::Event waitRandomNumbers, waitSampling, waitWeighting, waitReduction, waitParticlesWrite, waitWeightsWrite, waitOutVecWrite, 
              waitTotalWeightWrite, waitParticlesRead, waitWeightsRead, waitTotalWeightRead;

    cpSeq.update(CheckpointGraph::Checkpoint::SmcStart);

    for (std::size_t i = 0; i < M; ++i)
    {
      std::normal_distribution<float> dvDis(0.0F, vsigma);
      std::normal_distribution<float> dwDis(0.0F, wsigma);
      std::normal_distribution<float> s1Dis(0.0F, ssigma);
      std::normal_distribution<float> s2Dis(0.0F, ssigma);

      randomNumbers.at(i).at(0) = dwDis(Random::generator());
      randomNumbers.at(i).at(1) = dvDis(Random::generator());
      randomNumbers.at(i).at(2) = s1Dis(Random::generator());
      randomNumbers.at(i).at(3) = s2Dis(Random::generator());
    }

    err[15] = queue.enqueueWriteBuffer(xvecBuf, CL_TRUE, 0, sizeof(float) * 6 * M, &xvec, NULL, &waitParticlesWrite);
    err[17] = queue.enqueueWriteBuffer(wvecBuf, CL_TRUE, 0, sizeof(float) * M, &wvec, NULL, &waitWeightsWrite);
    err[53] = queue.enqueueWriteBuffer(randBuf, CL_TRUE, 0, sizeof(float) * (M * 4), &randomNumbers, NULL, &waitRandomNumbers);

    std::vector<cl::Event> writeEvents = { waitParticlesWrite, waitWeightsWrite, waitRandomNumbers}; 
    cl::Event::waitForEvents(writeEvents);
    cpSeq.update(CheckpointGraph::Checkpoint::SmcWrite);

    err[19] = queue.enqueueTask(kernelSample, &writeEvents, &waitSampling);

    waitSampling.wait();
    err[22] = queue.enqueueReadBuffer(xvecBuf, CL_TRUE, 0, sizeof(float) * 6 * M, &xvec, NULL, &waitParticlesRead);
    err[23] = queue.enqueueReadBuffer(wvecBuf, CL_TRUE, 0, sizeof(float) * M, &wvec, NULL, &waitWeightsRead);
    std::vector<cl::Event> readEvents = { waitParticlesRead, waitWeightsRead };
    cl::Event::waitForEvents(readEvents);
    cpSeq.update(CheckpointGraph::Checkpoint::SmcRead);

    cpSeq.update(CheckpointGraph::Checkpoint::SmcSample);

    for (std::size_t i = 0U; i < M; ++i) {
      Particle::weight(wvec.at(i), xvec.at(i), z);
      wtot += wvec.at(i);
    }

    cpSeq.update(CheckpointGraph::Checkpoint::SmcWeight);
    cpSeq.update(CheckpointGraph::Checkpoint::SmcReduction);

    stepResample();
    cpSeq.update(CheckpointGraph::Checkpoint::SmcPublish);

    if (initStep) {
      for (std::size_t i = 0U; i < err.size(); ++i) {
          if (err.at(i) != CL_SUCCESS) {
              std::cerr << "Fehler in Index " << i << ": Code: " << getErrorString(err.at(i)) << std::endl;
          }
      }
      initStep = false;
    }

  }

  void stepResample()
  {
    // Thrun / Burgard / Fox: Probabilistic Robotics: Low Variance Sampler, p. 110
    //std::array<typename Particle::StatesType, M> xvecnew;
    std::array<std::array<float, 6>, M> xvecnew;
    std::uniform_real_distribution<float> resampleDis(0.0F, 1.0F / static_cast<float>(M));
    const float r = resampleDis(Random::generator());
    float c = wvec.at(0) / wtot;
    std::size_t i = 0U;
    for (std::size_t m = 0U; m < M; ++m) {
      float u = r + static_cast<float>(m) / static_cast<float>(M);
      while (u > c && i + 1U < M) {
        ++i;
        c += wvec.at(i) / wtot;
      }
      xvecnew.at(m) = xvec.at(i);
    }
    xvec = xvecnew;
  }

  // std::array<typename Particle::StatesType, M> xvec;
  // std::array<typename Particle::DataType, M> wvec;

  std::array<std::array<float, 6>, M> xvec;
  std::array<std::array<float, 6>, M> xvecOut;
  std::array<float, M> wvec;

private:
  void initParticles()
  {
    for (std::array<float, 6>& x : xvec) {  // (typename Particle::StatesType& x : xvec) {
      init(x);
    }
  }

  void init(std::array<float, 6>& x)
  {    
    static std::uniform_real_distribution<float> s0Dis(0.0F, 2.7F);
    static std::uniform_real_distribution<float> s1Dis(0.0F, 1.8F);
    static std::uniform_real_distribution<float> psiDis(-Utils::pi, Utils::pi);
    x.fill(0.0F);
    x.at(0)= s0Dis(Random::generator());
    x.at(1)= s1Dis(Random::generator());
    x.at(2) = psiDis(Random::generator());
  }

  static constexpr float vsigma { 50.0F }; // 50 in Simulink, standard deviation da/dt [ m/s^3 ]
  static constexpr float wsigma { 50.0F }; // 50 in Simulink, standard deviation dkappa/dt [ 1/(ms) ]
  static constexpr float ssigma { 1e-3F }; // standard deviation s1, s2 [ m ]
  static constexpr int localSizeRed { 128 };
  static constexpr int numWorkGroupsRed { M / localSizeRed };

  float wtot { 0.0F };
  int index;

  std::array<uint32_t, 624> MT;
  std::array<std::array<float, 4>, M> randomNumbers;

  cl::CommandQueue queue;

  cl::Buffer xvecBuf;
  cl::Buffer wvecBuf;
  cl::Buffer wtotBuf;
  cl::Buffer ovecBuf;
  cl::Buffer MTStateBuf;
  cl::Buffer randBuf;

  cl::Kernel kernelRandomNumbers;
  cl::Kernel kernelSample;
  cl::Kernel kernelWeight;
  cl::Kernel kernelWtotReduction;
  
  std::array<cl_int, 100> err {};
  
  bool initStep = true;
};

}
