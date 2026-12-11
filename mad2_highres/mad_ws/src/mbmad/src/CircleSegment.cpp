/**
  * Mini-Auto-Drive MAD
  *
  * Copyright (C) 2017, Frank Traenkle, http://www.modbas.de
  *
  */

#include "mbmad/CircleSegment.hpp"
#include "mbmad/Track.hpp"
#include "mbmad/Utils.hpp"
#include <cmath>

namespace mbmad {

CircleSegment::CircleSegment(std::shared_ptr<TrackPose>& pose, const float w0, const float w1, const float r,
                             const float rad, const RoadType type) noexcept
  : TrackSegment { pose, w0, w1, type }, r { r }, rad { rad }
{
  xe = std::fabs(rad) * r; // path length
  const float sign = (rad < 0.0F) ? -1.0F : 1.0F;
  const float center1 = pose->s1 + sign * r * std::cos(pose->psi + Utils::pi * 0.5F);
  const float center2 = pose->s2 + sign * r * std::sin(pose->psi + Utils::pi * 0.5F);
  frontPose = std::shared_ptr<TrackPose>(
        new TrackPose(pose->x + xe,
                      center1 - sign * r * std::cos(pose->psi + Utils::pi * 0.5F + rad),
                      center2 - sign * r * std::sin(pose->psi + Utils::pi * 0.5F + rad),
                      pose->psi + rad,
                      pose->w0,
                      pose->w1));
  Track::singleton->addPose(frontPose);
  pose = frontPose;
  init();
}

float CircleSegment::sample(const float dxstart, const float dx, const float alpha, Spline& spline)
{
  std::shared_ptr<TrackPose> p = rearPose;
  const float sign = (rad < 0.0F) ? -1.0F : 1.0F;
  const float center1 = p->s1 - sign * r * std::cos(p->psi - Utils::pi * 0.5F);
  const float center2 = p->s2 - sign * r * std::sin(p->psi - Utils::pi * 0.5F);
  // Offset rein mit w0 und w1
  const float radius = r - sign * (w0 + (w1 - w0) * alpha);
  float x { 0.0F };
  for (x = dxstart; x <= xe + Track::singleton->float_atol; x += dx) {
    spline.pushPoint(p->x + x,
                     std::array<float, Spline::dim>
                        { center1 + sign * radius * std::cos(p->psi - Utils::pi * 0.5F + sign * x / r),
                          center2 + sign * radius * std::sin(p->psi - Utils::pi * 0.5F + sign * x / r) },
                     id);
  }
  return x - xe;
}


}
