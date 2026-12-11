/**
  * Mini-Auto-Drive MAD
  *
  * Copyright (C) 2017, Frank Traenkle, http://www.modbas.de
  *
  */

#ifndef MB_FRAME_HPP_
#define MB_FRAME_HPP_

#include <cmath>
#include "BoundingBoxList.hpp"
#include "mbmad/Vector.hpp"

namespace mbmad {

class Frame
{
public:
  Frame() noexcept
  {
  }

  bool calibrate(BoundingBoxList& bblist) noexcept
  {
    bool success = false;

    if (bblist.getMarkersCnt() == VisionParameters::markersCnt) {
      Markers markers { bblist.getMarkers() };
      if (std::fabs(markers.at(0)->getCenter().s[1] - markers.at(1)->getCenter().s[1]) <= pixelMarkerTol
          && std::fabs(markers.at(2)->getCenter().s[1] - markers.at(3)->getCenter().s[1]) <= pixelMarkerTol) {
        // undistort marker center coords
        for (std::size_t i = 0; i < VisionParameters::markersCnt; ++i) {
          VisionParameters::p()->fixedMarkersUndistorted.at(i) = markers.at(i)->getCenter();
          VisionParameters::p()->undistortPixels(VisionParameters::p()->fixedMarkersUndistorted.at(i));
        }
        VisionParameters::p()->initScaling();
        success = true;
      }
    }
    return success;
  }

  void convertPixelsToMeter(const Vector<float>& pixels, Vector<float>& meters)
  {
    Vector<float> undistortedPixels { pixels.s[0], pixels.s[1] };
    VisionParameters::p()->undistortPixels(undistortedPixels);
    VisionParameters::scaleP2M(undistortedPixels, meters);
  }

private:
  const float pixelMarkerTol = 10.0F; // tolerance of neighboring markers in y direction
};

}

#endif
