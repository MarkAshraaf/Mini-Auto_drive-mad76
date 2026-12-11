/**
  * Mini-Auto-Drive MAD
  *
  * Copyright (C) 2017, Frank Traenkle, http://www.modbas.de
  *
  */

#ifndef MB_MAD_VISION_CAR_HPP_
#define MB_MAD_VISION_CAR_HPP_

#include <opencv2/core/core.hpp>
#include <boost/log/trivial.hpp>
#include <cmath>
#include "mbmad/Vector.hpp"
#include "BoundingBox.hpp"
#include "Frame.hpp"
#include "mbmad/Utils.hpp"
#include "mbmad/CarParameters24.hpp"

namespace mbmad {

class Car
{
public:
  enum { invalidCarid = 255U }; // car not detected

  static constexpr float orientationAbstol = Utils::deg2rad(20);
  static constexpr uint8_t carCnt = 4U; // number of total cars
  static constexpr int16_t caridDeltaCoords = 1; // area of car code
  static constexpr uint8_t caridDiffPixelThreshold = 20; // threshold of contrast in area of car code
  static constexpr float distPsiMax = 0.64F; // maximum psi delta: 2^2 * tan(P_p_delta_max) / P_p_l * 40e-3
  static constexpr float distXMax = 0.08F; // maximum longitudinal distance: 2 * 40e-3
  static constexpr float distYMax = 0.08F; // car width
  static constexpr uint32_t validFrameCntThreshold = 50UL; // car must be valid for at least 50 frames to become certain
  static constexpr float distCarsValid = 0.03F; // = 2 m/s * 20ms valid distance between old car and new car from frame to frame


  inline static bool createCar(BoundingBox& bb1, BoundingBox& bb2,
                               Frame& frame,
                               const uint64_t frameid,
                               Car& car)
  {
    bool success = false;
    const float distMin = VisionParameters::p()->scaleM2P(50e-3F);
    const float distMax = VisionParameters::p()->scaleM2P(87e-3F);
    const float dist = bb1.getCenter().dist(bb2.getCenter());

    if (dist >= distMin && dist <= distMax) {
      BoundingBox* bbrear = nullptr;
      BoundingBox* bbfront = nullptr;
      if (bb1.getWhitePixelSum() > bb2.whitepixelsumCarFrontMin
          && bb1.getWhitePixelSum() > bb2.getWhitePixelSum()
          && bb1.getPixelEigDiv() < bb2.getPixelEigDiv()) {
        bbfront = &bb1;
        bbrear = &bb2;
      } else if (bb2.getWhitePixelSum() > bb1.whitepixelsumCarFrontMin
                  && bb2.getWhitePixelSum() > bb1.getWhitePixelSum()
                  && bb2.getPixelEigDiv() < bb1.getPixelEigDiv()) {
                bbfront = &bb2;
                bbrear = &bb1;
      }
      if (bbfront != nullptr) {
        Vector<float> centerrear { bbrear->getCenter() };
        Vector<float> centerfront { bbfront->getCenter() };
        const float psi = std::atan2(centerrear.s[1]-centerfront.s[1], centerfront.s[0]-centerrear.s[0]);
        if (Utils::compareRads(psi, bbrear->getPixelAngle() + Utils::pi * 0.5F, orientationAbstol) ||
            Utils::compareRads(psi, bbrear->getPixelAngle() - Utils::pi * 0.5F, orientationAbstol)) {
            car = Car(centerrear, centerfront, frame, frameid, bbrear, bbfront);
            ++bbfront->numberOfCars;
            ++bbrear->numberOfCars;
            success = true;
        }
      }
    }
    return success;
  }

  Car() noexcept
  {
  }

  Car(const Vector<float>& rearPixel,
      const Vector<float>& frontPixel,
      Frame& frame,
      const uint64_t frameid,
      BoundingBox* bbrear,
      BoundingBox* bbfront) noexcept
    : rearPixel(rearPixel), frontPixel(frontPixel), frameid(frameid),
      bbrear(bbrear), bbfront(bbfront)
  {
    frame.convertPixelsToMeter(frontPixel, front);
    Vector<float> rear { 0.0F, 0.0F };
    frame.convertPixelsToMeter(rearPixel, rear);
    psi = std::atan2(front.s[1] - rear.s[1], front.s[0] - rear.s[0]);
    front.s[0] -= CarParameters::p()->center / distFrontRear * (front.s[0] - rear.s[0]);
    front.s[1] -= CarParameters::p()->center / distFrontRear * (front.s[1] - rear.s[1]);
  }

  uint8_t computeCarId(const cv::Mat* cvmat)
  {
    const float cpsi = std::cos(psi);
    const float spsi = std::sin(psi);

    uint8_t diffPixelMax = 0U;
    carid = invalidCarid;
    for (uint8_t id = 0U; id < carCnt; ++id) {
      // loop thru possible code markers
      uint8_t minPixel = 255U;
      uint8_t maxPixel = 0U;
      for (int16_t row = codePixelCoords[id][1] - caridDeltaCoords; row <= codePixelCoords[id][1] + caridDeltaCoords; ++row) {
        for (int16_t col = codePixelCoords[id][0] - caridDeltaCoords; col <= codePixelCoords[id][0] + caridDeltaCoords; ++col) {
          Vector<float> codeOffset { static_cast<float>(col) * cpsi + static_cast<float>(row) * spsi,
                                     -static_cast<float>(col) * spsi + static_cast<float>(row) * cpsi };
          Vector<float> codePos = frontPixel + codeOffset;
          const uint8_t pixel = cvmat->at<uchar>(codePos.s[1], codePos.s[0]);
          if (pixel < minPixel) {
            minPixel = pixel;
          }
          if (pixel > maxPixel) {
            maxPixel = pixel;
          }
        }
      }
      uint8_t diffPixel = maxPixel - minPixel;
      if (diffPixel >= caridDiffPixelThreshold && diffPixel > diffPixelMax) {
        // find code marker with maximum diffPixel
        diffPixelMax = diffPixel;
        carid = id;     
      }
    }

    return carid;
  }

  float distCars(const Car& other) {
    float dist = -1.0F;
    // there must be no frame loss
    const float distPsi = Utils::normalizeRad(psi - other.psi);
    BOOST_LOG_TRIVIAL(debug) << "distPsi=" << distPsi << " distPsiMax=" << distPsiMax;
    if (std::fabs(distPsi) <= distPsiMax) {
      const float cpsi = std::cos(other.psi);
      const float spsi = std::sin(other.psi);
      Vector<float> ds = front - other.front;
      const float dx = ds.s[0] * cpsi + ds.s[1] * spsi; // longitudinal distance
      const float dy = -ds.s[0] * spsi + ds.s[1] * cpsi; // lateral distance
      BOOST_LOG_TRIVIAL(debug) << "dx=" << dx << " distXMax=" << distXMax;
      BOOST_LOG_TRIVIAL(debug) << "dy=" << dx << " distYMax=" << distYMax;
      if (std::fabs(dx) <= distXMax && std::fabs(dy) <= distYMax) {
        // valid pair of old car and current car
        dist = std::sqrt(dx*dx + dy*dy);
      }
    }

    return dist;
  }

  Vector<float> rearPixel { 0.0F, 0.0F };
  Vector<float> frontPixel { 0.0F, 0.0F };
  Vector<float> front { 0.0F, 0.0F };
  float psi = 0.0F; // rad
  uint8_t carid = invalidCarid; // car id
  uint32_t validFrameCnt = 0UL; // number of frames for which the car has been detected
  uint64_t frameid = 0ULL; // camera frame id
  BoundingBox* bbrear = nullptr;
  BoundingBox* bbfront = nullptr;

 private:  
  float distFrontRear = 70e-3F; // m
  static constexpr int16_t codeOffset = 6; // pixels
  int16_t codePixelCoords[carCnt][2] = { // row number decreasing
    { 0, 0 },
    { codeOffset, codeOffset },
    { codeOffset, -codeOffset },
    { -codeOffset, -codeOffset }
  };
};

}

#endif
