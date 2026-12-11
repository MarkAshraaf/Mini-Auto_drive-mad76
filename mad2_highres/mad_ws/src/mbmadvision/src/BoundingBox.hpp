/**
  * Mini-Auto-Drive MAD
  *
  * Copyright (C) 2017, Frank Traenkle, http://www.modbas.de
  *
  */

#ifndef MB_BOUNDINGBOX_HPP_
#define MB_BOUNDINGBOX_HPP_

#include <cstdint>
#include <memory>
#include <cmath>
#include <array>
#include <opencv2/core/core.hpp>
#include "mbmad/Vector.hpp"
#include "mbmad/Utils.hpp"
#include "VisionParameters.hpp"

namespace mbmad {

class BoundingBox
{
public:
  const uint32_t whitepixelsumCarFrontMin = 260U;
  const uint32_t whitepixelsumCarRearMin = 70U;

  enum class Type { INVALID, MARKER, CAR };

  Vector<int16_t> v[2]; // vertices
  uint32_t numberOfCars = 0U; // number of identified cars this bounding box belongs to
                              // one car must have one bounding box whose numberOfCars
                              // equals to 1

  BoundingBox(const int16_t left, const int16_t right, const int16_t top, const int16_t bottom) noexcept
    : v { { left, top }, { right, bottom } }
  {
  }

  inline void join(const BoundingBox& other) noexcept
  {
    if (other.v[0].s[0] < v[0].s[0]) {
       v[0].s[0] = other.v[0].s[0];
    }
    if (other.v[0].s[1] < v[0].s[1] ) {
      v[0].s[1] = other.v[0].s[1];
    }
    if (other.v[1].s[0] > v[1].s[0]) {
      v[1].s[0] = other.v[1].s[0];
    }
    if (other.v[1].s[1] > v[1].s[1]) {
      v[1].s[1] = other.v[1].s[1];
    }
  }

  inline float getDiag() const
  {
    return bbdiag;
  }

  inline Vector<float>& getCenter()
  {
    return bbcenter;
  }

  inline Type filter(const cv::Mat* cvmat, uint32_t& markerIdx, const uint8_t pixelThreshold)
  {
    type = Type::INVALID;

    bbdiag = v[0].dist(v[1]);
    v[0].center(v[1], bbcenter);

    // TODO: compare actual fixed marker positions to defined positions, do not compare car positions
    if (bbdiag >= diagCarMin && bbdiag <= diagCarMax
        && bbcenter.s[1] > VisionParameters::p()->fixedMarkers.at(0).s[1] + distMarkerMax
        && bbcenter.s[1] < VisionParameters::p()->fixedMarkers.at(3).s[1] - distMarkerMax) {
      computeProperties(cvmat, pixelThreshold);
      if (whitepixelsum >= whitepixelsumCarRearMin) {
        type = Type::CAR;
      }
    } else if (bbdiag >= diagMarkerMin && bbdiag <= diagMarkerMax) {
      for (markerIdx = 0U; markerIdx < VisionParameters::markersCnt; ++markerIdx) {
        if (bbcenter.dist(VisionParameters::p()->fixedMarkers.at(markerIdx)) <= distMarkerMax) {
          computeProperties(cvmat, pixelThreshold);
          type = Type::MARKER;
          break;
        }
      }
    }

    return type;
  }

  inline void computeProperties(const cv::Mat* cvmat, const uint8_t pixelThreshold)
  {
    pixelsum = 0UL;
    whitepixelsum = 0UL;
    double M00 = 0.0; // non-central moments
    double M10 = 0.0;
    double M01 = 0.0;
    double M11 = 0.0;
    double M20 = 0.0;
    double M02 = 0.0;
    for (int row = v[0].s[1]; row <= v[1].s[1]; ++row) {
      for (int col = v[0].s[0]; col < v[1].s[0]; ++col) {
        pixelsum += cvmat->at<uchar>(row, col);
        if (cvmat->at<uchar>(row,col) >= pixelThreshold) {
          ++whitepixelsum;
        }
        M10 += static_cast<double>(col * cvmat->at<uchar>(row, col));
        M01 += static_cast<double>(row * cvmat->at<uchar>(row, col));
        M11 += static_cast<double>(row * col * cvmat->at<uchar>(row, col));
        M20 += static_cast<double>(col * col * cvmat->at<uchar>(row, col));
        M02 += static_cast<double>(row * row * cvmat->at<uchar>(row, col));
      }
    }
    // pixel sum
    M00 = static_cast<double>(pixelsum);
    // pixel center
    pixelcenter.s[0] = M10 / M00;
    pixelcenter.s[1] = M01 / M00;
    // pixel covariances
    double cov[2][2] = { {
                                M20 / M00 - mbmad::Utils::sqr(pixelcenter.s[0]),
                                M11 / M00 - pixelcenter.s[0] * pixelcenter.s[1]
                              },
                              {
                                0.0,
                                M02 / M00 - mbmad::Utils::sqr(pixelcenter.s[1])
                              }
                            };
    cov[1][0] = cov[0][1];
    // orientation angle
    pixelangle = -0.5 * std::atan2(2.0 * cov[0][1], cov[0][0] - cov[1][1]);
    // covariances eigenvalues
    float pixeleigs[2] { 0.0F, 0.0F };
    double root = std::sqrt(4.0 * mbmad::Utils::sqr(cov[0][1]) + mbmad::Utils::sqr(cov[0][0] - cov[1][1]));
    pixeleigs[0] = 0.5 * (cov[0][0] + cov[1][1] + root);
    pixeleigs[1] = 0.5 * (cov[0][0] + cov[1][1] - root);
    pixelEigDiv = std::fabs(pixeleigs[0] / pixeleigs[1]);
  }

  inline uint32_t getPixelSum()
  {
    return pixelsum;
  }

  inline float getPixelAngle()
  {
    return pixelangle;
  }

  inline float getPixelEigDiv()
  {
    return pixelEigDiv;
  }

  inline uint32_t getWhitePixelSum()
  {
    return whitepixelsum;
  }

  inline float getAveragePixel()
  {
    return static_cast<float>(pixelsum)
        / static_cast<float>((v[1].s[0] - v[0].s[0] + 1.0F) * (v[1].s[1] - v[0].s[1] + 1.0F));
  }

  inline Type getType()
  {
    return type;
  }

  inline const std::string getTypeString()
  {
    if (type == Type::MARKER) {
      return "marker";
    } else if (type == Type::CAR) {
      return "car";
    } else {
      return "invalid";
    }
  }

private:  
  const float distMarkerMax = VisionParameters::scaleM2P(50e-3F);
  const float diagCarMin = VisionParameters::scaleM2P(50e-3F);
  const float diagCarMax = VisionParameters::scaleM2P(114e-3F);
  const float diagMarkerMin = VisionParameters::scaleM2P(88e-3F);
  const float diagMarkerMax = VisionParameters::scaleM2P(114e-3F);

  float bbdiag = 0.0F;
  Vector<float> bbcenter { 0.0F, 0.0F };

  uint32_t pixelsum = 0UL;
  Vector<float> pixelcenter { 0.0F, 0.0F };
  float pixelangle = 0.0F;
  float pixelEigDiv = 0.0F;

  uint32_t whitepixelsum = 0UL;

  Type type { Type::INVALID };
};

using BoundingBoxPtr = std::shared_ptr<BoundingBox>;
using Markers = std::array<BoundingBoxPtr, VisionParameters::markersCnt>;

}

#endif
