/**
  * Mini-Auto-Drive MAD
  *
  * Copyright (C) 2017, Frank Traenkle, http://www.modbas.de
  *
  */

#include "mbmad/ClothoidSegment.hpp"
#include "mbmad/Track.hpp"
#include "mbmad/Utils.hpp"
#include <cmath>
#include <boost/bind.hpp>

namespace mbmad {

ClothoidSegment::ClothoidSegment(std::shared_ptr<TrackPose>& pose,const float w0, const float w1, const float a,
                             const float rad, const ClothoidType clothoidType, const RoadType type) noexcept
  : TrackSegment { pose, w0 , w1, type }, clothoidType { clothoidType }, a { a }, rad { rad }
{
  xe = std::sqrt(2.0F / a * std::fabs(rad)); // path length
  float dx { 1e-3F }; // step size approx 1mm
  const int n = static_cast<int>(std::floor(xe / dx + 0.5));
  dx = xe / static_cast<float>(n);
  StatesType s { { rearPose->s1, rearPose->s2, rearPose->psi } };
  boost::numeric::odeint::integrate_const(solver, boost::ref(*this), s, 0.0F, xe, dx);
  frontPose = std::shared_ptr<TrackPose>(
        new TrackPose(pose->x + xe,
                      s.at(0),
                      s.at(1),
                      pose->psi + rad,
                      pose->w0,
                      pose->w1));
  Track::singleton->addPose(frontPose);
  pose = frontPose;
  init();
}

float ClothoidSegment::sample(const float dxstart, const float dx, const float alpha, Spline& spline)
{
  float dxstep { 1e-3F }; // step size approx 1mm
  const int n = static_cast<int>(std::floor(dxstart / dxstep + 0.5));
  dxstep = dxstart / static_cast<float>(n);
  StatesType s { { rearPose->s1, rearPose->s2, rearPose->psi } };
  boost::numeric::odeint::integrate_const(solver, boost::ref(*this), s, 0.0F, dxstart, dxstep);
  const int32_t oversampling { 10 };
  boost::numeric::odeint::integrate_const(solver, boost::ref(*this), s, dxstart,
                                          xe + Track::singleton->float_atol,
                                          dx / static_cast<float>(oversampling),
                                          IntegrateObserver(rearPose, id, w0 , w1, alpha, spline, oversampling));
  return spline.breaks.back() + dx - frontPose->x;
}

void ClothoidSegment::operator()(const StatesType& x, StatesType& xd, const float t) noexcept
{
  const float b { (rad > 0.0F ) ? a : (-a) };
  if (clothoidType == ClothoidType::OPENING) {
    xd.at(0) = std::cos(x.at(2));
    xd.at(1) = std::sin(x.at(2));
    xd.at(2) = -b * (t - xe);
  } else {
    xd.at(0) = std::cos(x.at(2));
    xd.at(1) = std::sin(x.at(2));
    xd.at(2) = b * t;
  }
}

}
