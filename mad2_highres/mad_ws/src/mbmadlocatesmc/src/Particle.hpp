/**
  * Mini-Auto-Drive MAD
  *
  * Copyright (C) 2019, Frank Traenkle, http://www.modbas.de
  *
  * SMC Particle
  */

#include <rclcpp/rclcpp.hpp>
#include <array>
#include "mbmad/Utils.hpp"
#include "mbmad/Random.hpp"
#include <iostream>
#include <chrono>

#pragma once
namespace mbmad {

/**
 * @brief SMC Particle class with kinematics model
 */
class Particle
{
public:
  using DataType = float;
  using StatesType = std::array<DataType, 6>;
  using OutputsType = std::array<DataType, 3>;

  /**
   * @brief Constructor
   */
  Particle() noexcept
  {
  }

  static void init(StatesType& x)
  {    
    static std::uniform_real_distribution<DataType> s0Dis(0.0F, 2.7F);
    static std::uniform_real_distribution<DataType> s1Dis(0.0F, 1.8F);
    static std::uniform_real_distribution<DataType> psiDis(-Utils::pi, Utils::pi);
    x.fill(0.0F);
    x.at(0)= s0Dis(Random::generator());
    x.at(1)= s1Dis(Random::generator());
    x.at(2) = psiDis(Random::generator());
  }

  static void sample(StatesType& x, const DataType h)
  {
     const StatesType xm = x;
     std::normal_distribution<DataType> dvDis(0.0F, vsigma);
     std::normal_distribution<DataType> dwDis(0.0F, wsigma);
     std::normal_distribution<DataType> sDis(0.0F, ssigma);
     x.at(4) = xm.at(4) + h * dvDis(Random::generator());  // acceleration
     x.at(5) = xm.at(5) + h * dwDis(Random::generator());  // curvature
     x.at(3) = xm.at(3) + h * x.at(4); // speed
     x.at(2) = xm.at(2) + h * x.at(3) * x.at(5);   // yaw angle
     if (std::fabs(x.at(5)) >= wstraight) {
       x.at(0) = xm.at(0) + (-std::sin(xm.at(2)) + std::sin(x.at(2))) / x.at(5); // Position s1
       x.at(1) = xm.at(1) + (std::cos(xm.at(2)) - std::cos(x.at(2))) / x.at(5);  // Position s2
     } else {
       x.at(0) = xm.at(0) + h * x.at(3) * std::cos(x.at(2));
       x.at(1) = xm.at(1) + h * x.at(3) * std::sin(x.at(2));
     }
     x.at(0) += sDis(Random::generator());
     x.at(1) += sDis(Random::generator());

//    const StatesType xm = x;
//    std::normal_distribution<DataType> dvDis(0.0F, vsigma);
//    std::normal_distribution<DataType> dwDis(0.0F, wsigma);
//    x.at(3) = xm.at(3) + h * dvDis(Random::generator());
//    x.at(4) = xm.at(4) + h * dwDis(Random::generator());
//    x.at(2) = xm.at(2) + h * x.at(4);   // Winkel
//    if (std::fabs(x.at(3)) >= wstraight) {
//      x.at(0) = xm.at(0) + x.at(3) / x.at(4) * (-std::sin(xm.at(2)) + std::sin(x.at(2))); // Position s1
//      x.at(1) = xm.at(1) + x.at(3) / x.at(4) * (std::cos(xm.at(2)) - std::cos(x.at(2)));  // Position s2
//    } else {
//      x.at(0) = xm.at(0) + h * x.at(3) * std::cos(x.at(2));
//      x.at(1) = xm.at(1) + h * x.at(3) * std::sin(x.at(2));
//    }
  }

  static void weight(DataType& w, const StatesType& x, const OutputsType& z)
  {
    const DataType distErr = std::sqrt((x.at(0) - z.at(0)) * (x.at(0) - z.at(0)) +
                                    (x.at(1) - z.at(1)) * (x.at(1) - z.at(1)));
    float wnew = normalPdf(distErr, 0.05F);
    if (std::fabs(x.at(3)) < 0.3F) { // for observability at low speeds
      const DataType psiErr = Utils::normalizeRad(x.at(2) - z.at(2));
      wnew *= normalPdf(psiErr, 0.2F);
    }
    w = std::max(w, wnew);
  }

private:
  static constexpr DataType wstraight { 0.1F }; // 0.1 boundary between straight and circular drives [ rad/s ]
  static constexpr DataType vsigma { 50.0F }; // 50 in Simulink, standard deviation da/dt [ m/s^3 ]
  static constexpr DataType wsigma { 50.0F }; // 50 in Simulink, standard deviation dkappa/dt [ 1/(ms) ]
  static constexpr DataType ssigma { 1e-3F }; // standard deviation s1, s2 [ m ]

  static DataType normalPdf(const DataType x, const DataType sigma)
  {
    return std::exp(-0.5F * x*x / (sigma*sigma)) / (sigma * std::sqrt(2.0F * Utils::pi));
  }
};

}
