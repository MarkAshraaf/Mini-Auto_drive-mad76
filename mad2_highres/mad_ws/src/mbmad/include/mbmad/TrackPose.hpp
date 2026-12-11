/**
  * @brief C++ struct TrackPose for poses between track segments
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

#include "mbmad/Track.hpp"
#include "mbmad/Utils.hpp"
#include <cstddef>
#include <cmath>

namespace mbmad {

class TrackSegment; /**< forward reference to TrackSegment */

/**
 * @brief The TrackPose struct
 */
struct TrackPose {
  /**
   * @brief TrackPose default constructor
   */
  TrackPose() {}

  /**
   * @brief TrackPose constructor
   * @param[in] x Arc length [ m ]
   * @param[in] s1 x-coordinate [ m ]
   * @param[in] s2 y-coordinate [ m ]
   * @param[in] psi orientation (yaw angle) [ rad ]
   * @param[in] w0 orthogonal coordinate of right roadside [ m ]
   * @param[in] w1 orthogonal coordinate of left roadside [ m ]
   */
  TrackPose(const float x, const float s1, const float s2, const float psi, const float w0, const float w1)
    : x(x), s1(s1), s2(s2), psi(psi), w0(w0), w1(w1) {}

  /**
   * @brief Move contructor
   * @param other Object to be moved
   */
  TrackPose(TrackPose&& other)
    : id(other.id), x(other.x), s1(other.s1), s2(other.s2), psi(other.psi), w0(other.w0), w1(other.w1) {}

  // lvalue assignment
  TrackPose& operator=(const TrackPose& other) = default;


  /**
    @brief Compare on equal
    */
  bool operator==(const TrackPose& other)
  {
    const float tol = 1e-3F;
    return std::fabs(s1 - other.s1) <= tol
           && std::fabs(s2 - other.s2) <= tol
           && Utils::compareRads(psi, other.psi, tol)
           && std::fabs(w0 - other.w0) <= tol
           && std::fabs(w1 - other.w1) <= tol ;
  }

  /**
    @brief Compare on unequal
    */
  bool operator!=(const TrackPose& other)
  {
    return (*this == other) == false;
  }


  std::size_t id; /** < idx in pose list of Track **/
  float x; /**< arc length [ m ] */
  float s1; /**< x-coordinate [ m ] */
  float s2; /**< y-coordinate [ m ] */
  float psi; /**< orientation (yaw angle) [ rad ] */
  float w0; /**< w0 orthogonal coordinate of right roadside [ m ] */
  float w1; /**< w1 orthogonal coordinate of left roadside [ m ] */
  std::vector<std::shared_ptr<TrackSegment>> rearSegments;
  std::vector<std::shared_ptr<TrackSegment>> frontSegments;
};

}
