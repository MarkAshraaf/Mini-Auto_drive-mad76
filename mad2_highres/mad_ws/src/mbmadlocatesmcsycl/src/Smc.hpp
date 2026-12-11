/**
  * Mini-Auto-Drive MAD
  *
  * Copyright (C) 2019, Frank Traenkle, http://www.modbas.de
  *
  * Sequential Monte Carlo
  */

#pragma once

#include <memory>
#include <array>
#include "mbmad/Random.hpp"

namespace mbmad {

/**
 * @brief SMC template class
 */
template <const std::size_t M, typename Particle> class Smc
{
public:
  /**
   * @brief Constructor
   */
  Smc() noexcept
  {
    initParticles();
  }

  void stepSample(const typename Particle::DataType h)
  {
    for (std::size_t i = 0U; i < M; ++i) {
      Particle::sample(xvec.at(i), h);
      wvec.at(i) = 0.0F;
    }
  }

  void stepWeight(const typename Particle::OutputsType& z)
  {
    for (std::size_t i = 0U; i < M; ++i) {
      Particle::weight(wvec.at(i), xvec.at(i), z);
    }
  }

  // multinomial
//  void stepResample()
//  {
//    std::array<float, M> wcum = { { 0.0F } };
//    wcum.at(0) = wvec.at(0);
//    for (std::size_t i = 1U; i < M; ++i) {
//      wcum.at(i) = wcum.at(i-1U) + wvec.at(i);
//    }
//    float wtot = wcum.at(M-1U);
//    std::array<typename Particle::StatesType, M> xvecnew;
//    std::uniform_real_distribution<float> resampleDis(0.0F, 1.0F);
//    for (std::size_t n = 0U; n < M; ++n) {
//      const float u = resampleDis(Random::generator());
//      std::size_t m = 0U;
//      while (wcum.at(m) / wtot < u && m < M - 1U) {
//        ++m;
//      }
//      xvecnew.at(n) = xvec.at(m);
//    }
//    xvec = xvecnew;
//  }

  // stratisfied
//  void stepResample()
//  {
//    std::array<float, M> wcum = { { 0.0F } };
//    wcum.at(0) = wvec.at(0);
//    for (std::size_t i = 1U; i < M; ++i) {
//      wcum.at(i) = wcum.at(i-1U) + wvec.at(i);
//    }
//    float wtot = wcum.at(M-1U);
//    std::array<typename Particle::StatesType, M> xvecnew;
//    std::uniform_real_distribution<float> resampleDis(0.0F, 1.0F / static_cast<float>(M));
//    std::size_t m = 0U;
//    for (std::size_t n = 0U; n < M; ++n) {
//      const float u0 = resampleDis(Random::generator());
//      const float u = u0 + static_cast<float>(n) / static_cast<float>(M);
//      while (wcum.at(m) / wtot < u && m < M - 1U) {
//        ++m;
//      }
//      xvecnew.at(n) = xvec.at(m);
//    }
//    xvec = xvecnew;
//  }

//  // low variance resampler
  void stepResample()
  {
    float wtot = 0.0F;
    for (std::size_t i = 0U; i < M; ++i) {
      wtot += wvec.at(i);
    }
    // Thrun / Burgard / Fox: Probabilistic Robotics: Low Variance Sampler, p. 110
    std::array<typename Particle::StatesType, M> xvecnew;
    std::uniform_real_distribution<typename Particle::DataType> resampleDis(0.0F, 1.0F / static_cast<float>(M));
    const auto r = resampleDis(Random::generator());
    auto c = wvec.at(0) / wtot;
    std::size_t i = 0U;
    for (std::size_t m = 0U; m < M; ++m) {
      auto u = r + static_cast<typename Particle::DataType>(m)
          / static_cast<typename Particle::DataType>(M);
      while (u > c && i + 1U < M) {
        ++i;
        c += wvec.at(i) / wtot;
      }
      xvecnew.at(m) = xvec.at(i);
    }
    xvec = xvecnew;
  }

  /*
  void average(typename Particle::StatesType& xavg)
  {
    for (std::size_t i = 0U; i < xavg.size(); ++i) {
      xavg.at(i) = 0.0F;
    }
    for (std::size_t pIdx = 0U; pIdx < xvec.size(); ++pIdx)
    {
      for (std::size_t i = 0U; i < xavg.size(); ++i) {
        xavg.at(i) += xvec.at(pIdx).at(i) * wvec.at(pIdx);
      }
    }
    for (std::size_t i = 0U; i < xavg.size(); ++i) {
      xavg.at(i) /= wtot;
    }
  }
  */

  std::array<typename Particle::StatesType, M> xvec;
  std::array<typename Particle::DataType, M> wvec;

private:
  void initParticles()
  {
    for (typename Particle::StatesType& x : xvec) {
      Particle::init(x);
    }
  }
};

}
