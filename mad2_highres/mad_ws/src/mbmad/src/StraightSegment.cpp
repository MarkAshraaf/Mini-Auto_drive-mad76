/**
  * Mini-Auto-Drive MAD
  *
  * Copyright (C) 2017, Frank Traenkle, http://www.modbas.de
  *
  */

#include "mbmad/StraightSegment.hpp"
#include "mbmad/Track.hpp"
#include "mbmad/Utils.hpp"
#include <cmath>

namespace mbmad {

StraightSegment::StraightSegment(std::shared_ptr<TrackPose>& pose,
                                 const float w0, const float w1,
                                 const float xe,
                                 const RoadType type) noexcept
    : TrackSegment { pose, w0, w1, type }
{
  this->xe = xe;
  frontPose = std::shared_ptr<TrackPose>(
        new TrackPose(pose->x + xe,
                      pose->s1 + xe * std::cos(pose->psi),
                      pose->s2 + xe * std::sin(pose->psi),
                      pose->psi,
                      pose->w0,
                      pose->w1));
  Track::singleton->addPose(frontPose);
  pose = frontPose;
  init();
}

float StraightSegment::sample(const float dxstart, const float dx, const float alpha, Spline& spline)
{
  std::shared_ptr<TrackPose> p = rearPose;
  const float cpsi { std::cos(p->psi) };
  const float spsi { std::sin(p->psi) };
  const float cpsi90 { std::cos(p->psi + Utils::pi * 0.5F) };
  const float spsi90 { std::sin(p->psi + Utils::pi * 0.5F) };
  float x { 0.0F };
  for (x = dxstart; x <= xe + Track::singleton->float_atol; x += dx) {
    spline.pushPoint(p->x + x,
                     std::array<float, Spline::dim>
                        { p->s1 + cpsi * x + (w0 + (w1 - w0) * alpha) * cpsi90,
                          p->s2 + spsi * x + (w0 + (w1 - w0) * alpha) * spsi90 },
                     id);
  }
  return x - xe;
}


}
