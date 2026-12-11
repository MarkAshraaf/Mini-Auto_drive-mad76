/**
  * @brief C++ class StraightSegment for straight track segments
  *    
  * Copyright (C) 2024, Frank Traenkle, Hochschule Heilbronn
  * 
  * This file is part of MAD.
  * MAD is free software: you can redistribute it and/or modify it under the terms 
  * of the GNU General Public License as published by the Free Software Foundation,
  * either version 3 of the License, or (at your option) any later version.
  * MAD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY 
  * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
  * See the GNU General Public License for more details.
  * You should have received a copy of the GNU General Public License along with MAD.
  * If not, see <https://www.gnu.org/licenses/>.
  */

#pragma once

#include "mbmad/TrackSegment.hpp"

namespace mbmad {

/**
 * @brief The StraightSegment class to build tracks
 */
class StraightSegment : public TrackSegment
{
public:
  /**
   * @brief StraightSegment constructor
   * @param pose The pose at which the new segment is attached
   * @param[in] w0 orthogonal coordinate of right roadside [ m ]
   * @param[in] w1 orthogonal coordinate of left roadside [ m ]
   * @param[in] xe Arc length of track segment [ m ]
   */
  explicit StraightSegment(std::shared_ptr<TrackPose>& pose, const float w0, const float w1, const float xe, const RoadType type = RoadType::ONELANE) noexcept;

  /**
   * @brief StraightSegment copy constructor
   * @param[in] other The segment instance to be copied
   */
  StraightSegment(const StraightSegment& other) = delete;

  // lvalue assignment
  StraightSegment& operator=(const StraightSegment& other) = delete;

  /**
   * @brief samples segment by waypoints
   * @param[in] dxstart Delta to rear pose [ m ]
   * @param[in] dx Step size [ m ]
   * @param[in] alpha Position of line on track [0;1]
   * @param[out] spline Spline to be extended by waypoints
   * @return new dxstart for next segment
   */
  virtual float sample(const float dxstart, const float dx, const float alpha, Spline& spline);
};

}
