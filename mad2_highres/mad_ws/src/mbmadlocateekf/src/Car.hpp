/**
  * MODBAS
  * madcar
  * LocateNode Car
  *
  * Copyright (C) 2019, Frank Traenkle, http://www.modbas.de
  */

#ifndef MB_MAD_LOCATE_CAR_HPP_
#define MB_MAD_LOCATE_CAR_HPP_

#include <array>
#include <cstdint>
#include <iostream>
#include "mbmad/CarParameters24.hpp"
#include "mbmad/Vector.hpp"
#include "mbmadmsgs/msg/car_outputs.hpp"
#include "mbmadmsgs/msg/car_outputs_ext.hpp"
#include "mbmadmsgs/msg/car_inputs.hpp"
#include "ExtendedKalmanFilter.hpp"
#include "eigen3/Eigen/Eigen"
#include "eigen3/Eigen/Dense"

namespace mbmad {

class Car
{
public:
  Car(mbmadmsgs::msg::CarOutputs& msg)
  {
    msgExt.carid = msg.carid;
  }

  void update(const uint64_t newSeqctr, mbmadmsgs::msg::CarOutputs& msg, VecInputs u)
  {
    y << msg.s.at(0),
         msg.s.at(1);
    ekf.prediction(u);
    ekf.correction(y, msg.psi);
    msgExt = ekf.nonlinsys_output(msgExt, msg.psi);
  }

  mbmadmsgs::msg::CarOutputsExt& message()
  {
    return msgExt;
  }

private:
  VecInputs u = VecInputs::Zero();
  EKF<E7_EKF> ekf{u};
  VecOutputs y;

  const float vValidMax { 3.0F }; // maximum valid speed [ m/s ]
  const float aValidMax { 10.0F }; // maximum valid acceleration [ m/s^2 ]
  uint64_t seqctr { 0ULL };
  mbmadmsgs::msg::CarOutputsExt msgExt;
};

}

#endif
