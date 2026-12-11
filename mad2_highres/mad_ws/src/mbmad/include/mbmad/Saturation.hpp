/**
  * @brief C++ template struct Saturation for limiting signals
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

namespace mbmad
{
/**
 * @brief Saturation model
 */
template <typename T>
struct Saturation
{
    explicit Saturation(const T min, const T max) noexcept : lowerBound{min},
                                                             upperBound{max}
    {
    }

    //! defines the lower limit
    T lowerBound;

    //! defines upper limit
    T upperBound;

    /**
     * @brief in_saturation determines if the value is in its allowed range. If
     * the value exceeds either the upper or lower limit, this function will
     * limit the value.
     * @param[in/out] value to check if it's in its range and to limit if it's
     * out of its specified bounds.
     * @return true if the value was out of range, false if it is in range.
     */
    bool step(T& val) noexcept
    {
        // Determines if the control output is in saturation
        bool sat{false};

        // limit the control output to the minimum value.
        if (val < lowerBound)
        {
            val = lowerBound;
            sat = true;
        }
        // limit the control output to the maximum value.
        else if (val > upperBound)
        {
            val = upperBound;
            sat = true;
        }
        else
        {
            sat = false;
        }

        return sat;
    }
};
}

