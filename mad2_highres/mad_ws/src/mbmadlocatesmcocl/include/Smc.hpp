/**
  * Mini-Auto-Drive MAD
  *
  * Copyright (C) 2019, Frank Traenkle, http://www.modbas.de
  *
  * Sequential Monte Carlo
  */

#pragma once

#include "Dependencies.hpp"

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
  }

  void initEnvironment(int argc, char** argv)
  {
    initParticles();
    initRandomNumbers();
    initDevice(argc, argv);
    initMemoryObjects();
  }

  void initDevice(int argc, char** argv) 
  {
    cl::Program program;
    std::vector<cl::Platform> platforms;
    std::vector<cl::Device> devices;
    cl::Context context;
    cl::Platform platform;
    uint8_t platformCnt = 0U;
    uint8_t deviceCnt = 0U;
    std::array<cl_int, 3> err;

    cl::Platform::get(&platforms);


    for(std::vector<cl::Platform>::iterator it = platforms.begin(); it != platforms.end(); ++it) {
      cl::Platform tmpPlatform(*it);

      if (tmpPlatform.getInfo<CL_PLATFORM_NAME>() == argv[2])
      {
        platform = platforms[platformCnt];
        platform.getDevices(CL_DEVICE_TYPE_ALL, &devices);

        std::cout << "Using OpenCL platform called: " << tmpPlatform.getInfo<CL_PLATFORM_NAME>() << std::endl;

        for(std::vector<cl::Device>::iterator it2 = devices.begin(); it2 != devices.end(); ++it2) {
          cl::Device device(*it2);

          if (device.getInfo<CL_DEVICE_NAME>() == (argv[3])) {
            context = cl::Context(devices[deviceCnt]);

            std::cout << "Using OpenCL device called: " << device.getInfo<CL_DEVICE_NAME>() << std::endl;

            break;
          }

          ++deviceCnt;
        }

        break;
      }

      ++platformCnt;
    }

    std::ifstream kernelCode(argv[1]);

    std::string src(std::istreambuf_iterator<char>(kernelCode), (std::istreambuf_iterator<char>()));
    cl::Program::Sources sources (1, std::make_pair(src.c_str(), src.length() + 1));

    program = cl::Program(context, sources);
    auto buildErr = program.build("-I ~/mad2/mad_ws/src/mbmadlocatesmcocl/include");

    if (buildErr != CL_SUCCESS) {
        std::cout << "Build failed!\nError code: " << buildErr << std::endl;
        std::string buildLog = program.getBuildInfo<CL_PROGRAM_BUILD_LOG>(devices[deviceCnt]);

        std::cout << buildLog << std::endl;
    } else {
        std::cout << "Build succeeded." << std::endl;
    }

    queue = cl::CommandQueue(context, devices[deviceCnt], CL_QUEUE_PROFILING_ENABLE);

    kernelSample = cl::Kernel(program, "sampleParticles", &err[0]);
    kernelWeight = cl::Kernel(program, "weightParticles", &err[1]);
    kernelWtotReduction = cl::Kernel(program, "wtotReduction", &err[2]);

    for (auto e : err) {
      if(e != CL_SUCCESS)
      {
        std::cout << "Kernel error: " << getErrorString(e) << std::endl;
      }
    }

    xvecBuf = cl::Buffer(context, CL_MEM_ALLOC_HOST_PTR | CL_MEM_READ_WRITE, sizeof(float) * 6 * M);
    wvecBuf = cl::Buffer(context, CL_MEM_ALLOC_HOST_PTR | CL_MEM_READ_WRITE, sizeof(float) * M);
    wtotBuf = cl::Buffer(context, CL_MEM_ALLOC_HOST_PTR | CL_MEM_WRITE_ONLY, sizeof(float) * numWorkGroupsRed);
    ovecBuf = cl::Buffer(context, CL_MEM_ALLOC_HOST_PTR | CL_MEM_READ_ONLY, sizeof(float) * 3);
    randBuf = cl::Buffer(context, CL_MEM_ALLOC_HOST_PTR | CL_MEM_READ_ONLY, sizeof(uint32_t) * 624);
  }

  void initMemoryObjects() 
  {
    OCL_CHECK(kernelSample.setArg(0, xvecBuf));
    OCL_CHECK(kernelSample.setArg(1, wvecBuf));
    OCL_CHECK(kernelSample.setArg(2, randBuf));

    OCL_CHECK(kernelWeight.setArg(0, xvecBuf));
    OCL_CHECK(kernelWeight.setArg(1, ovecBuf));
    OCL_CHECK(kernelWeight.setArg(2, wvecBuf));

    OCL_CHECK(kernelWtotReduction.setArg(0, wvecBuf));
    OCL_CHECK(kernelWtotReduction.setArg(1, wtotBuf));
    OCL_CHECK(kernelWtotReduction.setArg(2, localSizeRed * sizeof(float), NULL));

    OCL_CHECK(queue.enqueueWriteBuffer(randBuf, CL_TRUE, 0, sizeof(uint32_t) * 624, &MT, NULL, NULL));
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

  void step(const std::array<float, 3>& z, mbsafe::CheckpointSequence& cpSeq) 
  { 
    wtot = 0.0F;

    std::array<float, numWorkGroupsRed> wtotReduce {};

    cpSeq.update(CheckpointGraph::Checkpoint::SmcStart);

    OCL_CHECK(queue.enqueueWriteBuffer(xvecBuf, CL_FALSE, 0, sizeof(float) * 6 * M, &xvec, NULL, &waitParticlesWrite));
    OCL_CHECK(queue.enqueueWriteBuffer(ovecBuf, CL_FALSE, 0, sizeof(float) * 3, &z, NULL, &waitOutVecWrite));
    OCL_CHECK(queue.enqueueWriteBuffer(wvecBuf, CL_FALSE, 0, sizeof(float) * M, &wvec, NULL, &waitWeightsWrite));
    OCL_CHECK(queue.enqueueWriteBuffer(wtotBuf, CL_FALSE, 0, sizeof(float) * numWorkGroupsRed, &wtotReduce, NULL, &waitTotalWeightWrite));

    cl::Event::waitForEvents(writeEvents);
    cpSeq.update(CheckpointGraph::Checkpoint::SmcWrite);

    OCL_CHECK(queue.enqueueNDRangeKernel(kernelSample, cl::NullRange, cl::NDRange(M), cl::NDRange(1), NULL, &waitSampling));
    cl::Event::waitForEvents(dependenciesWeightingKernel);
    cpSeq.update(CheckpointGraph::Checkpoint::SmcSample);
            
    OCL_CHECK(queue.enqueueNDRangeKernel(kernelWeight, cl::NullRange, cl::NDRange(M), cl::NDRange(1), NULL, &waitWeighting));
    cl::Event::waitForEvents(dependenciesReductionKernel);
    cpSeq.update(CheckpointGraph::Checkpoint::SmcWeight);

    OCL_CHECK(queue.enqueueNDRangeKernel(kernelWtotReduction, cl::NullRange, cl::NDRange(M), cl::NDRange(localSizeRed), NULL, &waitReduction));
    cl::Event::waitForEvents(kernelEvents);
    cpSeq.update(CheckpointGraph::Checkpoint::SmcReduction);

    OCL_CHECK(queue.enqueueReadBuffer(xvecBuf, CL_FALSE, 0, sizeof(float) * 6 * M, &xvec, NULL, &waitParticlesRead));
    OCL_CHECK(queue.enqueueReadBuffer(wvecBuf, CL_FALSE, 0, sizeof(float) * M, &wvec, NULL, &waitWeightsRead));
    OCL_CHECK(queue.enqueueReadBuffer(wtotBuf, CL_TRUE, 0, sizeof(float) * numWorkGroupsRed, &wtotReduce, NULL, &waitTotalWeightRead));
    cl::Event::waitForEvents(readEvents);

    cpSeq.update(CheckpointGraph::Checkpoint::SmcRead);

    for (int i = 0; i < numWorkGroupsRed; ++i)
    {
      wtot += wtotReduce.at(i);
    }

    stepResample();
    cpSeq.update(CheckpointGraph::Checkpoint::SmcPublish);

    queue.finish();
  }

  void stepResample()
  {
    // Thrun / Burgard / Fox: Probabilistic Robotics: Low Variance Sampler, p. 110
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

  std::array<std::array<float, 6>, M> xvec;
  std::array<float, M> wvec;

private:
  void initParticles()
  {
    for (std::array<float, 6>& x : xvec) {  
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
  static constexpr int localSizeRed { 512 }; 
  static constexpr int numWorkGroupsRed { M / localSizeRed };

  float wtot { 0.0F };

  std::array<uint32_t, 624> MT;

  cl::CommandQueue queue;

  cl::Buffer xvecBuf;
  cl::Buffer wvecBuf;
  cl::Buffer wtotBuf;
  cl::Buffer ovecBuf;
  cl::Buffer randBuf;

  cl::Kernel kernelSample;
  cl::Kernel kernelWeight;
  cl::Kernel kernelWtotReduction;

  cl::Event waitSampling;
  cl::Event waitWeighting;
  cl::Event waitReduction;
  cl::Event waitParticlesWrite;
  cl::Event waitWeightsWrite;
  cl::Event waitOutVecWrite;
  cl::Event waitTotalWeightWrite;
  cl::Event waitParticlesRead;
  cl::Event waitWeightsRead;
  cl::Event waitTotalWeightRead;

  std::vector<cl::Event> writeEvents = { waitParticlesWrite, waitWeightsWrite, waitOutVecWrite, waitTotalWeightWrite };
  std::vector<cl::Event> kernelEvents = { waitSampling, waitWeighting, waitReduction };
  std::vector<cl::Event> readEvents = { waitParticlesRead, waitWeightsRead, waitTotalWeightRead};
  std::vector<cl::Event> dependenciesWeightingKernel = { waitSampling };
  std::vector<cl::Event> dependenciesReductionKernel = { waitWeighting };
};

}
