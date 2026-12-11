/**
  * @brief C++ class DisturbanceGenerator for generating pedals and steering disturbances
  * for system identication
  *    
  * Copyright (C) 2026, Frank Traenkle, Hochschule Heilbronn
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

#include "mbmad/Random.hpp"
#include <cstdint>

namespace mbmad {

class DisturbanceGenerator
{
  public:
    DisturbanceGenerator(const float valMin, const float valMax, const float timeMin, const float timeMax, const float timePause,
      const float dt, const bool signedVal) noexcept
    : valMin(valMin), valMax(valMax), timeMin(timeMin), timeMax(timeMax), timePause(timePause), dt(dt), signedVal(signedVal)
    {
    }

    DisturbanceGenerator(const DisturbanceGenerator& that) = delete;
    DisturbanceGenerator& operator=(const DisturbanceGenerator& that) = delete;

    float step()
    {
      float curval { 0.0F };
      if (time == 0) {
        timeEnd = static_cast<int64_t>((timeMin + distribution(rng) * (timeMax - timeMin)) / dt);
        timePauseEnd = timeEnd + static_cast<int64_t>(timePause / dt);
        val = valMin + (valMax - valMin) * distribution(rng);
        if (signedVal) {
          const float sign = (distribution(rng) < 0.5F) ? -1.0F : 1.0F;
          val *= sign;
        }      
      }
      if (time < timeEnd / 2) {
        curval = val;
      } else if (time < timeEnd) {
        if (signedVal) {
          curval = -val;
        } else {
          curval = val;
        }
      }
      ++time;
      if (time >= timePauseEnd) {
        reset();
      }
      return curval;
    }

    void reset()
    {
      time = 0;
      timeEnd = 0;
      timePauseEnd = 0;
    }

  private:
    const float valMin { 0.0F }; /**< The minimum disturbance value */
    const float valMax { 0.0F }; /**< The maximum disturbance value */
    const float timeMin { 0.0F }; /**< The minimum disturbance time interval [s] */
    const float timeMax { 0.0F }; /**< The maximum disturbance time interval [s] */
    const float timePause { 0.0F }; /**< The disturbance pause time interval [s] */
    const float dt { 0.0F }; /**< The sampling time step [s] */
    const bool signedVal { false }; /**< If true, the disturbance signal is randomly signed, else it is unsigned */
    std::uniform_real_distribution<float> distribution { 0.0F, 1.0F }; /**< Disturbance random distribution */
    std::mt19937& rng = Random::generator(); /**< must be a reference, else the singleton's state never advances */
    int64_t time = 0; /**< The current time step */
    int64_t timeEnd = 0; /**< The current disturbance end time step */
    int64_t timePauseEnd = 0; /**< The current disturbance pause end time step */
    float val = 0.0F; /**< The current disturbance value */
};
}
