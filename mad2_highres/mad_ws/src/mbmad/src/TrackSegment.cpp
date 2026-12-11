/**
  * Mini-Auto-Drive MAD
  *
  * Copyright (C) 2017, Frank Traenkle, http://www.modbas.de
  *
  */

#include "mbmad/Track.hpp"
#include "mbmad/TrackSegment.hpp"

namespace mbmad {

TrackSegment::TrackSegment(std::shared_ptr<TrackPose>& pose, const float w0, const float w1, const RoadType type) noexcept
    : type { type }, rearPose { pose }, w0 { w0 }, w1 { w1 }
{
}

void TrackSegment::init()
{
  const int piecesCnt = static_cast<int>(std::floor(xe / Track::singleton->graphicsDx + 0.5F));
  graphicsDx = xe / static_cast<float>(piecesCnt);

  rightSpline.reserve(piecesCnt);
  centerSpline.reserve(piecesCnt);
  leftSpline.reserve(piecesCnt);
  sample(0.0F, graphicsDx, 0.0F, rightSpline);
  sample(0.0F, graphicsDx, 0.5F, centerSpline);
  // compute center spline coefficients for get_nearest service
  centerSpline.computeCoefficients(Spline::BoundaryCondition::natural);
  sample(0.0F, graphicsDx, 1.0F, leftSpline);
}


}
