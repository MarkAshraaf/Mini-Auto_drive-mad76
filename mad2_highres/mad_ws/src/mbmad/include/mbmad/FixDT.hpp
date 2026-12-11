/**
  * @brief C++ template class FixDT for fixed-point data types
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

#include <cstdint>
#include <cmath>

namespace mbmad {

template <typename RawType, RawType qminArg, RawType qmaxArg, typename VBounds>
struct FixDT {
  explicit FixDT(const float v) noexcept
    : q(v2q(v))
  {
  }

  explicit FixDT(const RawType q) noexcept
    : q(q)
  {
  }

  explicit FixDT(const FixDT& other) noexcept
    : q(other.q)
  {
  }

  FixDT& operator=(const float v) noexcept
  {
    q = v2q(v);
    return *this;
  }

  FixDT& operator=(const RawType qarg) noexcept
  {
    q = qarg;
    return *this;
  }

  FixDT& operator=(const FixDT& other) noexcept
  {
    q = other.q;
    return *this;
  }

  bool operator==(const FixDT& other) const
  {
    return (other.q == q);
  }

  float v() const noexcept
  {
    return q2v(q);
  }

  static constexpr RawType qmin { qminArg };
  static constexpr RawType qmax { qmaxArg };
  static constexpr RawType n { qmaxArg - qminArg };
  static constexpr float vmin { VBounds::vmin };
  static constexpr float vmax { VBounds::vmax };
  static constexpr float scale { (vmax - vmin) /
                                 static_cast<float>(n) };
  static constexpr float base { -static_cast<float>(qminArg) * scale +
                                vmin };

  static constexpr RawType v2q(const float v)
  {
    return std::floor(((std::min(std::max(v, vmin), vmax)) - base) / scale + 0.5F);
  }

  static constexpr float q2v(const RawType q)
  {
    return static_cast<float>(std::min(std::max(q, qminArg), qmaxArg)) * scale + base;
  }

  RawType q {qminArg};
};

}
