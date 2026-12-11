//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: p01_car0.cpp
//
// Code generated for Simulink model 'p01_car0'.
//
// Model version                  : 5.26
// Simulink Coder version         : 23.2 (R2023b) 01-Aug-2023
// C/C++ source code generated on : Sun Feb 11 10:59:27 2024
//
// Target selection: ert.tlc
// Embedded hardware selection: Intel->x86-64 (Linux 64)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#include "p01_car0.h"
#include "rtwtypes.h"
#include "p01_car0_types.h"
#include "coder_array.h"
#include <cmath>
#include <cstring>
#include <xmmintrin.h>
#include "p01_car0_private.h"
#include "rmw/qos_profiles.h"
#include <stddef.h>
#include "rt_defines.h"

extern "C"
{

#include "rt_nonfinite.h"

}

#include <cfloat>

// Named constants for Chart: '<S5>/Maneuver FSM'
const uint8_T p01_car0_IN_BreakupLaneChange{ 1U };

const uint8_T p01_car0_IN_LaneChange{ 2U };

const uint8_T p01_car0_IN_Parking{ 3U };

const uint8_T p01_car0_IN_PathFollow{ 4U };

// Named constants for Chart: '<S8>/velocity observation and lane localization'
const uint8_T p01_car0_IN_Breakup{ 1U };

const uint8_T p01_car0_IN_Detected{ 2U };

const uint8_T p01_car0_IN_NoDetection{ 3U };

int32_T div_s32(int32_T numerator, int32_T denominator)
{
  int32_T quotient;
  if (denominator == 0) {
    quotient = numerator >= 0 ? MAX_int32_T : MIN_int32_T;

    // Divide by zero handler
  } else {
    uint32_T tempAbsQuotient;
    tempAbsQuotient = (numerator < 0 ? ~static_cast<uint32_T>(numerator) + 1U :
                       static_cast<uint32_T>(numerator)) / (denominator < 0 ? ~
      static_cast<uint32_T>(denominator) + 1U : static_cast<uint32_T>
      (denominator));
    quotient = (numerator < 0) != (denominator < 0) ? -static_cast<int32_T>
      (tempAbsQuotient) : static_cast<int32_T>(tempAbsQuotient);
  }

  return quotient;
}

//
// Output and update for atomic system:
//    '<S18>/MATLAB Function'
//    '<S32>/MATLAB Function'
//
void p01_car0::p01_car0_MATLABFunction(uint8_T rtu_elem1, uint8_T rtu_elem2,
  uint32_T rtu_elem3, uint8_T rty_uint32Array[8])
{
  uint32_T tmp;
  rty_uint32Array[0] = rtu_elem1;
  rty_uint32Array[1] = rtu_elem2;
  tmp = rtu_elem3;
  if (rtu_elem3 > 255U) {
    tmp = 255U;
  }

  rty_uint32Array[2] = static_cast<uint8_T>(tmp);
  tmp = rtu_elem3;
  if (rtu_elem3 > 255U) {
    tmp = 255U;
  }

  rty_uint32Array[3] = static_cast<uint8_T>(tmp);
  tmp = rtu_elem3;
  if (rtu_elem3 > 255U) {
    tmp = 255U;
  }

  rty_uint32Array[4] = static_cast<uint8_T>(tmp);
  tmp = rtu_elem3;
  if (rtu_elem3 > 255U) {
    tmp = 255U;
  }

  rty_uint32Array[5] = static_cast<uint8_T>(tmp);
  tmp = rtu_elem3;
  if (rtu_elem3 > 255U) {
    tmp = 255U;
  }

  rty_uint32Array[6] = static_cast<uint8_T>(tmp);
  tmp = rtu_elem3;
  if (rtu_elem3 > 255U) {
    tmp = 255U;
  }

  rty_uint32Array[7] = static_cast<uint8_T>(tmp);
}

// Function for MATLAB Function: '<S8>/getLeadID'
void p01_car0::p01_car0_mbc_ppval_h(uint32_T varargin_1, const real32_T
  varargin_2[200], const real32_T varargin_3[1600], real32_T varargin_4, int32_T
  varargin_5, real32_T y[2], real32_T yd[2], real32_T ydd[2], int32_T *pidx)
{
  *pidx = varargin_5;
  if (varargin_5 > 1073741823) {
    p01_car0_B.b = MAX_int32_T;
    p01_car0_B.b--;
  } else if (varargin_5 <= -1073741824) {
    p01_car0_B.b = MIN_int32_T;
  } else {
    p01_car0_B.b = varargin_5 << 1;
    p01_car0_B.b--;
  }

  for (p01_car0_B.y_tmp = 0; p01_car0_B.y_tmp < 4; p01_car0_B.y_tmp++) {
    p01_car0_B.c_tmp_l = 400 * p01_car0_B.y_tmp + p01_car0_B.b;
    p01_car0_B.c_tmp_f1 = p01_car0_B.y_tmp << 1;
    p01_car0_B.c_j[p01_car0_B.c_tmp_f1] = varargin_3[p01_car0_B.c_tmp_l - 1];
    p01_car0_B.c_j[p01_car0_B.c_tmp_f1 + 1] = varargin_3[p01_car0_B.c_tmp_l];
  }

  p01_car0_B.dx_c = (varargin_4 - varargin_2[static_cast<int32_T>(varargin_1) -
                     1] * 0.0F) - varargin_2[varargin_5 - 1];
  p01_car0_B.y_a = p01_car0_B.c_j[0];
  p01_car0_B.y_d = p01_car0_B.c_j[1];
  for (p01_car0_B.b = 0; p01_car0_B.b < 3; p01_car0_B.b++) {
    p01_car0_B.y_tmp = (p01_car0_B.b + 1) << 1;
    p01_car0_B.y_a = p01_car0_B.y_a * p01_car0_B.dx_c +
      p01_car0_B.c_j[p01_car0_B.y_tmp];
    p01_car0_B.y_d = p01_car0_B.c_j[p01_car0_B.y_tmp + 1] + p01_car0_B.y_d *
      p01_car0_B.dx_c;
  }

  y[1] = p01_car0_B.y_d;
  y[0] = p01_car0_B.y_a;
  p01_car0_B.y_a = 2.0F * p01_car0_B.c_j[2];
  yd[0] = (3.0F * p01_car0_B.c_j[0] * p01_car0_B.dx_c + p01_car0_B.y_a) *
    p01_car0_B.dx_c + p01_car0_B.c_j[4];
  ydd[0] = 6.0F * p01_car0_B.c_j[0] * p01_car0_B.dx_c + p01_car0_B.y_a;
  p01_car0_B.y_a = 2.0F * p01_car0_B.c_j[3];
  yd[1] = (3.0F * p01_car0_B.c_j[1] * p01_car0_B.dx_c + p01_car0_B.y_a) *
    p01_car0_B.dx_c + p01_car0_B.c_j[5];
  ydd[1] = 6.0F * p01_car0_B.c_j[1] * p01_car0_B.dx_c + p01_car0_B.y_a;
}

real32_T p01_car0::p01_car0_rt_atan2f_snf(real32_T u0, real32_T u1)
{
  real32_T y;
  if (std::isnan(u0) || std::isnan(u1)) {
    y = (rtNaNF);
  } else if (std::isinf(u0) && std::isinf(u1)) {
    if (u0 > 0.0F) {
      p01_car0_B.i6 = 1;
    } else {
      p01_car0_B.i6 = -1;
    }

    if (u1 > 0.0F) {
      p01_car0_B.i7 = 1;
    } else {
      p01_car0_B.i7 = -1;
    }

    y = std::atan2(static_cast<real32_T>(p01_car0_B.i6), static_cast<real32_T>
                   (p01_car0_B.i7));
  } else if (u1 == 0.0F) {
    if (u0 > 0.0F) {
      y = RT_PIF / 2.0F;
    } else if (u0 < 0.0F) {
      y = -(RT_PIF / 2.0F);
    } else {
      y = 0.0F;
    }
  } else {
    y = std::atan2(u0, u1);
  }

  return y;
}

real32_T p01_car0::p01_car0_rt_powf_snf(real32_T u0, real32_T u1)
{
  real32_T y;
  if (std::isnan(u0) || std::isnan(u1)) {
    y = (rtNaNF);
  } else {
    p01_car0_B.f7 = std::abs(u0);
    p01_car0_B.f8 = std::abs(u1);
    if (std::isinf(u1)) {
      if (p01_car0_B.f7 == 1.0F) {
        y = 1.0F;
      } else if (p01_car0_B.f7 > 1.0F) {
        if (u1 > 0.0F) {
          y = (rtInfF);
        } else {
          y = 0.0F;
        }
      } else if (u1 > 0.0F) {
        y = 0.0F;
      } else {
        y = (rtInfF);
      }
    } else if (p01_car0_B.f8 == 0.0F) {
      y = 1.0F;
    } else if (p01_car0_B.f8 == 1.0F) {
      if (u1 > 0.0F) {
        y = u0;
      } else {
        y = 1.0F / u0;
      }
    } else if (u1 == 2.0F) {
      y = u0 * u0;
    } else if ((u1 == 0.5F) && (u0 >= 0.0F)) {
      y = std::sqrt(u0);
    } else if ((u0 < 0.0F) && (u1 > std::floor(u1))) {
      y = (rtNaNF);
    } else {
      y = std::pow(u0, u1);
    }
  }

  return y;
}

// Function for MATLAB Function: '<S8>/getLeadID'
void p01_car0::p01_ca_mbc_spline_get_reference(const real32_T s[2], uint32_T
  breakslen, const real32_T points[600], const real32_T ppcoefs[1600], boolean_T
  periodic, real_T vref, real_T Tt, real32_T w[5], int32_T *widx)
{
  boolean_T exitg1;
  if (breakslen > 0U) {
    p01_car0_B.u3 = breakslen;
    if (breakslen > 2147483647U) {
      p01_car0_B.u3 = 2147483647U;
    }

    p01_car0_B.n_c = static_cast<int32_T>(p01_car0_B.u3);
    p01_car0_B.dmin_e = (rtInfF);
    p01_car0_B.lap_i = -1;
    std::memset(&p01_car0_B.d_d[0], 0, 200U * sizeof(real32_T));
    for (p01_car0_B.i_d = 0; p01_car0_B.i_d < p01_car0_B.n_c; p01_car0_B.i_d++)
    {
      p01_car0_B.wxlookahead = points[3 * p01_car0_B.i_d + 1] - s[0];
      p01_car0_B.x12_f = points[3 * p01_car0_B.i_d + 2] - s[1];
      p01_car0_B.wxlookahead = p01_car0_B.wxlookahead * p01_car0_B.wxlookahead +
        p01_car0_B.x12_f * p01_car0_B.x12_f;
      p01_car0_B.d_d[p01_car0_B.i_d] = p01_car0_B.wxlookahead;
      if (p01_car0_B.wxlookahead < p01_car0_B.dmin_e) {
        p01_car0_B.dmin_e = p01_car0_B.wxlookahead;
        p01_car0_B.lap_i = p01_car0_B.i_d;
      }
    }

    p01_car0_B.i_d = p01_car0_B.lap_i;
    if (p01_car0_B.lap_i + 1 > 2147483646) {
      p01_car0_B.n_c = MAX_int32_T;
    } else {
      p01_car0_B.n_c = p01_car0_B.lap_i + 2;
    }

    if (periodic) {
      if (p01_car0_B.lap_i < 1) {
        p01_car0_B.i_d = static_cast<int32_T>(p01_car0_B.u3) - 1;
      }

      if (p01_car0_B.n_c > static_cast<int32_T>(p01_car0_B.u3)) {
        p01_car0_B.n_c = 2;
      }
    }

    if ((p01_car0_B.i_d >= 1) && (p01_car0_B.i_d <= static_cast<int32_T>
         (p01_car0_B.u3))) {
      if (p01_car0_B.n_c > static_cast<int32_T>(p01_car0_B.u3)) {
        p01_car0_B.n_c = p01_car0_B.lap_i + 1;
        p01_car0_B.lap_i = p01_car0_B.i_d - 1;
      } else if (p01_car0_B.d_d[p01_car0_B.i_d - 1] <
                 p01_car0_B.d_d[p01_car0_B.n_c - 1]) {
        p01_car0_B.n_c = p01_car0_B.lap_i + 1;
        p01_car0_B.lap_i = p01_car0_B.i_d - 1;
      }
    }

    p01_car0_B.i_d = (p01_car0_B.n_c - 1) * 3;
    p01_car0_B.dmin_e = points[3 * p01_car0_B.lap_i + 1];
    p01_car0_B.d12[0] = points[p01_car0_B.i_d + 1] - p01_car0_B.dmin_e;
    p01_car0_B.deltax = points[3 * p01_car0_B.lap_i + 2];
    p01_car0_B.d12[1] = points[p01_car0_B.i_d + 2] - p01_car0_B.deltax;
    p01_car0_B.wxlookahead = points[3 * p01_car0_B.lap_i];
    p01_car0_B.x12_f = points[p01_car0_B.i_d] - p01_car0_B.wxlookahead;
    if (periodic) {
      p01_car0_B.xinit_h = points[(static_cast<int32_T>(breakslen) - 1) * 3];
      if (p01_car0_B.x12_f > p01_car0_B.xinit_h) {
        p01_car0_B.x12_f -= p01_car0_B.xinit_h;
      } else if (p01_car0_B.x12_f < 0.0F) {
        p01_car0_B.x12_f += p01_car0_B.xinit_h;
      }
    }

    p01_car0_B.dmin_e = ((s[0] - p01_car0_B.dmin_e) * p01_car0_B.d12[0] + (s[1]
      - p01_car0_B.deltax) * p01_car0_B.d12[1]) * p01_car0_B.x12_f /
      (p01_car0_B.d12[0] * p01_car0_B.d12[0] + p01_car0_B.d12[1] *
       p01_car0_B.d12[1]);
    if (p01_car0_B.dmin_e < 0.0F) {
      p01_car0_B.dmin_e -= p01_car0_B.dmin_e;
    } else if (p01_car0_B.dmin_e > p01_car0_B.x12_f) {
      p01_car0_B.dmin_e = p01_car0_B.x12_f;
    }

    p01_car0_B.xinit_h = p01_car0_B.wxlookahead + p01_car0_B.dmin_e;
    p01_car0_B.dmin_e = p01_car0_B.xinit_h;
    p01_car0_B.n_c = 0;
    exitg1 = false;
    while ((!exitg1) && (p01_car0_B.n_c < 3)) {
      for (p01_car0_B.i_d = 0; p01_car0_B.i_d < 200; p01_car0_B.i_d++) {
        p01_car0_B.d_d[p01_car0_B.i_d] = points[3 * p01_car0_B.i_d];
      }

      p01_car0_mbc_ppval_h(breakslen, p01_car0_B.d_d, ppcoefs, p01_car0_B.dmin_e,
                           p01_car0_B.lap_i + 1, p01_car0_B.d12, p01_car0_B.sdv,
                           p01_car0_B.sddv, &p01_car0_B.i_d);
      p01_car0_B.deltax = s[0] - p01_car0_B.d12[0];
      p01_car0_B.ddd_tmp = s[1] - p01_car0_B.d12[1];
      p01_car0_B.ddd_e = ((1.0F - p01_car0_B.deltax * p01_car0_B.sddv[0]) -
                          p01_car0_B.ddd_tmp * p01_car0_B.sddv[1]) * 2.0F;
      if (std::abs(p01_car0_B.ddd_e) < 0.001) {
        exitg1 = true;
      } else {
        p01_car0_B.deltax = -((p01_car0_B.deltax * p01_car0_B.sdv[0] +
          p01_car0_B.ddd_tmp * p01_car0_B.sdv[1]) * -2.0F) / p01_car0_B.ddd_e;
        p01_car0_B.dmin_e += p01_car0_B.deltax;
        if (std::abs(p01_car0_B.deltax) < 0.001) {
          exitg1 = true;
        } else {
          p01_car0_B.n_c++;
        }
      }
    }

    if (p01_car0_B.dmin_e < p01_car0_B.wxlookahead) {
      p01_car0_B.dmin_e = p01_car0_B.xinit_h;
    } else if (p01_car0_B.dmin_e > p01_car0_B.wxlookahead + p01_car0_B.x12_f) {
      p01_car0_B.dmin_e = p01_car0_B.xinit_h;
    }

    for (p01_car0_B.i_d = 0; p01_car0_B.i_d < 200; p01_car0_B.i_d++) {
      p01_car0_B.d_d[p01_car0_B.i_d] = points[3 * p01_car0_B.i_d];
    }

    p01_car0_mbc_ppval_h(breakslen, p01_car0_B.d_d, ppcoefs, p01_car0_B.dmin_e,
                         p01_car0_B.lap_i + 1, p01_car0_B.d12, p01_car0_B.sdv,
                         p01_car0_B.sddv, &p01_car0_B.i_d);
    p01_car0_B.wxlookahead = static_cast<real32_T>(vref * Tt) +
      p01_car0_B.dmin_e;
    if (periodic) {
      p01_car0_B.xinit_h = points[(static_cast<int32_T>(breakslen) - 1) * 3];
      if (p01_car0_B.wxlookahead > p01_car0_B.xinit_h) {
        p01_car0_B.wxlookahead -= p01_car0_B.xinit_h;
      } else if (p01_car0_B.dmin_e < 0.0F) {
        p01_car0_B.wxlookahead += p01_car0_B.xinit_h;
      }
    }

    p01_car0_B.lap_i = 0;
    p01_car0_B.xinit_h = points[(static_cast<int32_T>(breakslen) - 1) * 3];
    if (p01_car0_B.wxlookahead > p01_car0_B.xinit_h) {
      p01_car0_B.lap_i = 1;
    }

    p01_car0_B.wxlookahead -= p01_car0_B.xinit_h * static_cast<real32_T>
      (p01_car0_B.lap_i);
    *widx = 1;
    p01_car0_B.u3 = breakslen;
    if (breakslen > 2147483647U) {
      p01_car0_B.u3 = 2147483647U;
    }

    p01_car0_B.lap_i = static_cast<int32_T>(p01_car0_B.u3);
    while (*widx < p01_car0_B.lap_i - 1) {
      if ((*widx < 0) && (p01_car0_B.lap_i < MIN_int32_T - *widx)) {
        p01_car0_B.i_d = MIN_int32_T;
      } else if ((*widx > 0) && (p01_car0_B.lap_i > MAX_int32_T - *widx)) {
        p01_car0_B.i_d = MAX_int32_T;
      } else {
        p01_car0_B.i_d = *widx + p01_car0_B.lap_i;
      }

      p01_car0_B.i_d = static_cast<int32_T>(std::floor(static_cast<real32_T>
        (p01_car0_B.i_d) / 2.0F));
      p01_car0_B.xinit_h = points[(p01_car0_B.i_d - 1) * 3];
      if (p01_car0_B.wxlookahead >= p01_car0_B.xinit_h) {
        *widx = p01_car0_B.i_d;
      } else if (p01_car0_B.wxlookahead < p01_car0_B.xinit_h) {
        p01_car0_B.lap_i = p01_car0_B.i_d;
      }
    }

    if (*widx > 1073741823) {
      p01_car0_B.lap_i = MAX_int32_T;
    } else if (*widx <= -1073741824) {
      p01_car0_B.lap_i = MIN_int32_T;
    } else {
      p01_car0_B.lap_i = *widx << 1;
    }

    for (p01_car0_B.i_d = 0; p01_car0_B.i_d < 4; p01_car0_B.i_d++) {
      p01_car0_B.n_c = 400 * p01_car0_B.i_d + p01_car0_B.lap_i;
      p01_car0_B.c_tmp_g4 = p01_car0_B.i_d << 1;
      p01_car0_B.c_m3[p01_car0_B.c_tmp_g4] = ppcoefs[p01_car0_B.n_c - 2];
      p01_car0_B.c_m3[p01_car0_B.c_tmp_g4 + 1] = ppcoefs[p01_car0_B.n_c - 1];
    }

    p01_car0_B.wxlookahead -= points[(*widx - 1) * 3];
    p01_car0_B.x12_f = 2.0F * p01_car0_B.c_m3[2];
    p01_car0_B.xinit_h = (3.0F * p01_car0_B.c_m3[0] * p01_car0_B.wxlookahead +
                          p01_car0_B.x12_f) * p01_car0_B.wxlookahead +
      p01_car0_B.c_m3[4];
    p01_car0_B.deltax = 6.0F * p01_car0_B.c_m3[0] * p01_car0_B.wxlookahead +
      p01_car0_B.x12_f;
    p01_car0_B.x12_f = 2.0F * p01_car0_B.c_m3[3];
    p01_car0_B.ddd_tmp = (3.0F * p01_car0_B.c_m3[1] * p01_car0_B.wxlookahead +
                          p01_car0_B.x12_f) * p01_car0_B.wxlookahead +
      p01_car0_B.c_m3[5];
    w[0] = p01_car0_B.dmin_e;
    w[1] = p01_car0_rt_atan2f_snf(p01_car0_B.sdv[1], p01_car0_B.sdv[0]);
    w[2] = p01_car0_B.d12[0];
    w[3] = p01_car0_B.d12[1];
    w[4] = ((6.0F * p01_car0_B.c_m3[1] * p01_car0_B.wxlookahead +
             p01_car0_B.x12_f) * p01_car0_B.xinit_h - p01_car0_B.deltax *
            p01_car0_B.ddd_tmp) / p01_car0_rt_powf_snf(std::sqrt
      (p01_car0_B.xinit_h * p01_car0_B.xinit_h + p01_car0_B.ddd_tmp *
       p01_car0_B.ddd_tmp), 3.0F);
  } else {
    for (p01_car0_B.i_d = 0; p01_car0_B.i_d < 5; p01_car0_B.i_d++) {
      w[p01_car0_B.i_d] = 0.0F;
    }

    *widx = -1;
  }
}

// Function for MATLAB Function: '<S6>/Local Planner'
void p01_car0::p01_car0_mbc_ppval(uint32_T varargin_1, const real32_T
  varargin_2[200], const real32_T varargin_3[1600], const coder::array<real32_T,
  2U> &varargin_4, coder::array<real32_T, 2U> &y)
{
  p01_car0_B.lap_o = 0.0F;
  p01_car0_B.f = varargin_2[static_cast<int32_T>(varargin_1) - 1];
  if (varargin_4[0] > p01_car0_B.f) {
    p01_car0_B.lap_o = 1.0F;
  }

  p01_car0_B.dx_a = varargin_4[0] - p01_car0_B.f * p01_car0_B.lap_o;
  p01_car0_B.bidx1_k = 1;
  p01_car0_B.u2 = varargin_1;
  if (varargin_1 > 2147483647U) {
    p01_car0_B.u2 = 2147483647U;
  }

  p01_car0_B.bidx2_m = static_cast<int32_T>(p01_car0_B.u2);
  while (p01_car0_B.bidx1_k < p01_car0_B.bidx2_m - 1) {
    if ((p01_car0_B.bidx1_k < 0) && (p01_car0_B.bidx2_m < MIN_int32_T
         - p01_car0_B.bidx1_k)) {
      p01_car0_B.d_dz = MIN_int32_T;
    } else if ((p01_car0_B.bidx1_k > 0) && (p01_car0_B.bidx2_m > MAX_int32_T
                - p01_car0_B.bidx1_k)) {
      p01_car0_B.d_dz = MAX_int32_T;
    } else {
      p01_car0_B.d_dz = p01_car0_B.bidx1_k + p01_car0_B.bidx2_m;
    }

    p01_car0_B.pidx_j = static_cast<int32_T>(std::floor(static_cast<real32_T>
      (p01_car0_B.d_dz) / 2.0F));
    p01_car0_B.x_b = varargin_2[p01_car0_B.pidx_j - 1];
    if (p01_car0_B.dx_a >= p01_car0_B.x_b) {
      p01_car0_B.bidx1_k = p01_car0_B.pidx_j;
    } else if (p01_car0_B.dx_a < p01_car0_B.x_b) {
      p01_car0_B.bidx2_m = p01_car0_B.pidx_j;
    }
  }

  p01_car0_B.pidx_j = p01_car0_B.bidx1_k;
  y.set_size(2, varargin_4.size(1));
  p01_car0_B.bidx2_m = varargin_4.size(1) << 1;
  for (p01_car0_B.d_dz = 0; p01_car0_B.d_dz < p01_car0_B.bidx2_m;
       p01_car0_B.d_dz++) {
    y[p01_car0_B.d_dz] = 0.0F;
  }

  p01_car0_B.bidx1_k = varargin_4.size(1);
  for (p01_car0_B.bidx2_m = 0; p01_car0_B.bidx2_m < p01_car0_B.bidx1_k;
       p01_car0_B.bidx2_m++) {
    p01_car0_B.dx_a = varargin_4[p01_car0_B.bidx2_m];
    p01_car0_B.x_b = p01_car0_B.dx_a - p01_car0_B.f * p01_car0_B.lap_o;
    if (p01_car0_B.bidx2_m + 1 > 1) {
      if (p01_car0_B.x_b >= varargin_2[p01_car0_B.pidx_j]) {
        p01_car0_B.pidx_j++;
      }

      p01_car0_B.u2 = varargin_1;
      if (varargin_1 > 2147483647U) {
        p01_car0_B.u2 = 2147483647U;
      }

      if (p01_car0_B.pidx_j >= static_cast<int32_T>(p01_car0_B.u2)) {
        p01_car0_B.lap_o++;
        p01_car0_B.x_b = p01_car0_B.dx_a - p01_car0_B.f * p01_car0_B.lap_o;
        p01_car0_B.pidx_j = 1;
      }
    }

    if (p01_car0_B.pidx_j > 1073741823) {
      p01_car0_B.d_dz = MAX_int32_T;
      p01_car0_B.qY_p = p01_car0_B.d_dz - 1;
    } else if (p01_car0_B.pidx_j <= -1073741824) {
      p01_car0_B.qY_p = MIN_int32_T;
    } else {
      p01_car0_B.d_dz = p01_car0_B.pidx_j << 1;
      p01_car0_B.qY_p = p01_car0_B.d_dz - 1;
    }

    for (p01_car0_B.d_dz = 0; p01_car0_B.d_dz < 4; p01_car0_B.d_dz++) {
      p01_car0_B.c_tmp_g = 400 * p01_car0_B.d_dz + p01_car0_B.qY_p;
      p01_car0_B.c_tmp_c3 = p01_car0_B.d_dz << 1;
      p01_car0_B.c_md[p01_car0_B.c_tmp_c3] = varargin_3[p01_car0_B.c_tmp_g - 1];
      p01_car0_B.c_md[p01_car0_B.c_tmp_c3 + 1] = varargin_3[p01_car0_B.c_tmp_g];
    }

    p01_car0_B.dx_a = p01_car0_B.x_b - varargin_2[p01_car0_B.pidx_j - 1];
    p01_car0_B.x_b = p01_car0_B.c_md[0];
    p01_car0_B.y_g = p01_car0_B.c_md[1];
    for (p01_car0_B.d_dz = 0; p01_car0_B.d_dz < 3; p01_car0_B.d_dz++) {
      p01_car0_B.qY_p = (p01_car0_B.d_dz + 1) << 1;
      p01_car0_B.x_b = p01_car0_B.x_b * p01_car0_B.dx_a +
        p01_car0_B.c_md[p01_car0_B.qY_p];
      p01_car0_B.y_g = p01_car0_B.c_md[p01_car0_B.qY_p + 1] + p01_car0_B.y_g *
        p01_car0_B.dx_a;
    }

    y[1 + (p01_car0_B.bidx2_m << 1)] = p01_car0_B.y_g;
    y[p01_car0_B.bidx2_m << 1] = p01_car0_B.x_b;
  }
}

// Function for MATLAB Function: '<S6>/Local Planner'
void p01_car0::p01_car0_Grid_path(Mbc_Grid_p01_car0_T *self, uint32_T breakslen,
  const real32_T points[600], const real32_T coefs[1600])
{
  boolean_T guard1;
  p01_car0_B.d_e = self->ds * 0.5F;
  if (std::isnan(points[0])) {
    p01_car0_B.x.set_size(1, 1);
    p01_car0_B.x[0] = (rtNaNF);
  } else if (std::isnan(p01_car0_B.d_e)) {
    p01_car0_B.x.set_size(1, 1);
    p01_car0_B.x[0] = (rtNaNF);
  } else {
    p01_car0_B.b_k = (static_cast<int32_T>(breakslen) - 1) * 3;
    p01_car0_B.b1 = points[p01_car0_B.b_k];
    if (std::isnan(p01_car0_B.b1)) {
      p01_car0_B.x.set_size(1, 1);
      p01_car0_B.x[0] = (rtNaNF);
    } else if (p01_car0_B.d_e == 0.0F) {
      p01_car0_B.x.set_size(1, 0);
    } else if ((points[0] < p01_car0_B.b1) && (p01_car0_B.d_e < 0.0F)) {
      p01_car0_B.x.set_size(1, 0);
    } else if ((p01_car0_B.b1 < points[0]) && (p01_car0_B.d_e > 0.0F)) {
      p01_car0_B.x.set_size(1, 0);
    } else {
      guard1 = false;
      if (std::isinf(points[0]) || std::isinf(p01_car0_B.b1)) {
        if (std::isinf(p01_car0_B.d_e)) {
          p01_car0_B.x.set_size(1, 1);
          p01_car0_B.x[0] = (rtNaNF);
        } else if (p01_car0_B.b1 == points[0]) {
          p01_car0_B.x.set_size(1, 1);
          p01_car0_B.x[0] = (rtNaNF);
        } else {
          guard1 = true;
        }
      } else {
        guard1 = true;
      }

      if (guard1) {
        if (std::isinf(p01_car0_B.d_e)) {
          p01_car0_B.x.set_size(1, 1);
          p01_car0_B.x[0] = points[0];
        } else {
          p01_car0_B.kd = std::floor(points[0]);
          if ((p01_car0_B.kd == points[0]) && (std::floor(p01_car0_B.d_e) ==
               p01_car0_B.d_e)) {
            if (std::abs(points[0]) >= 1.07374182E+9F) {
              p01_car0_B.ndbl_p = points[0];
              p01_car0_B.c_n = static_cast<int32_T>((static_cast<real_T>
                (p01_car0_B.b1) - points[0]) / p01_car0_B.d_e);
              p01_car0_B.x.set_size(1, p01_car0_B.c_n + 1);
              for (p01_car0_B.b_k = 0; p01_car0_B.b_k <= p01_car0_B.c_n;
                   p01_car0_B.b_k++) {
                p01_car0_B.x[p01_car0_B.b_k] = static_cast<real32_T>
                  (p01_car0_B.d_e * static_cast<real_T>(p01_car0_B.b_k) +
                   p01_car0_B.ndbl_p);
              }
            } else if (std::abs(p01_car0_B.d_e) >= 1.07374182E+9F) {
              p01_car0_B.ndbl_p = points[0];
              p01_car0_B.c_n = static_cast<int32_T>((static_cast<real_T>
                (p01_car0_B.b1) - points[0]) / p01_car0_B.d_e);
              p01_car0_B.x.set_size(1, p01_car0_B.c_n + 1);
              for (p01_car0_B.b_k = 0; p01_car0_B.b_k <= p01_car0_B.c_n;
                   p01_car0_B.b_k++) {
                p01_car0_B.x[p01_car0_B.b_k] = static_cast<real32_T>
                  (p01_car0_B.d_e * static_cast<real_T>(p01_car0_B.b_k) +
                   p01_car0_B.ndbl_p);
              }
            } else if (std::abs(p01_car0_B.b1) >= 1.07374182E+9F) {
              p01_car0_B.ndbl_p = points[0];
              p01_car0_B.c_n = static_cast<int32_T>((static_cast<real_T>
                (p01_car0_B.b1) - points[0]) / p01_car0_B.d_e);
              p01_car0_B.x.set_size(1, p01_car0_B.c_n + 1);
              for (p01_car0_B.b_k = 0; p01_car0_B.b_k <= p01_car0_B.c_n;
                   p01_car0_B.b_k++) {
                p01_car0_B.x[p01_car0_B.b_k] = static_cast<real32_T>
                  (p01_car0_B.d_e * static_cast<real_T>(p01_car0_B.b_k) +
                   p01_car0_B.ndbl_p);
              }
            } else {
              p01_car0_B.c_n = div_s32(static_cast<int32_T>(std::trunc
                (p01_car0_B.b1)) - static_cast<int32_T>(p01_car0_B.kd),
                static_cast<int32_T>(p01_car0_B.d_e));
              p01_car0_B.x.set_size(1, p01_car0_B.c_n + 1);
              for (p01_car0_B.b_k = 0; p01_car0_B.b_k <= p01_car0_B.c_n;
                   p01_car0_B.b_k++) {
                p01_car0_B.x[p01_car0_B.b_k] = static_cast<real32_T>
                  (p01_car0_B.b_k * static_cast<int32_T>(p01_car0_B.d_e) +
                   static_cast<int32_T>(p01_car0_B.kd));
              }
            }
          } else {
            p01_car0_B.ndbl_p = std::floor((static_cast<real_T>(p01_car0_B.b1) -
              points[0]) / p01_car0_B.d_e + 0.5);
            p01_car0_B.apnd_a = p01_car0_B.ndbl_p * p01_car0_B.d_e + points[0];
            if (p01_car0_B.d_e > 0.0F) {
              p01_car0_B.cdiff_e = p01_car0_B.apnd_a - p01_car0_B.b1;
            } else {
              p01_car0_B.cdiff_e = p01_car0_B.b1 - p01_car0_B.apnd_a;
            }

            if (std::abs(p01_car0_B.cdiff_e) < std::fmax(std::abs
                 (static_cast<real_T>(points[0])), std::abs(static_cast<real_T>
                  (p01_car0_B.b1))) * 2.384185791015625E-7) {
              p01_car0_B.ndbl_p++;
              p01_car0_B.b1 = points[p01_car0_B.b_k];
            } else if (p01_car0_B.cdiff_e > 0.0) {
              p01_car0_B.b1 = static_cast<real32_T>((p01_car0_B.ndbl_p - 1.0) *
                p01_car0_B.d_e + points[0]);
            } else {
              p01_car0_B.ndbl_p++;
              p01_car0_B.b1 = static_cast<real32_T>(p01_car0_B.apnd_a);
            }

            if (p01_car0_B.ndbl_p >= 0.0) {
              p01_car0_B.c_n = static_cast<int32_T>(p01_car0_B.ndbl_p) - 1;
            } else {
              p01_car0_B.c_n = -1;
            }

            p01_car0_B.x.set_size(1, p01_car0_B.c_n + 1);
            if (p01_car0_B.c_n + 1 > 0) {
              p01_car0_B.x[0] = points[0];
              if (p01_car0_B.c_n + 1 > 1) {
                p01_car0_B.x[p01_car0_B.c_n] = p01_car0_B.b1;
                p01_car0_B.nm1d2_m = p01_car0_B.c_n / 2;
                for (p01_car0_B.b_k = 0; p01_car0_B.b_k <= p01_car0_B.nm1d2_m -
                     2; p01_car0_B.b_k++) {
                  p01_car0_B.kd = static_cast<real32_T>(p01_car0_B.b_k + 1) *
                    p01_car0_B.d_e;
                  p01_car0_B.x[p01_car0_B.b_k + 1] = points[0] + p01_car0_B.kd;
                  p01_car0_B.x[(p01_car0_B.c_n - p01_car0_B.b_k) - 1] =
                    p01_car0_B.b1 - p01_car0_B.kd;
                }

                if (p01_car0_B.nm1d2_m << 1 == p01_car0_B.c_n) {
                  p01_car0_B.x[p01_car0_B.nm1d2_m] = (points[0] + p01_car0_B.b1)
                    / 2.0F;
                } else {
                  p01_car0_B.kd = static_cast<real32_T>(p01_car0_B.nm1d2_m) *
                    p01_car0_B.d_e;
                  p01_car0_B.x[p01_car0_B.nm1d2_m] = points[0] + p01_car0_B.kd;
                  p01_car0_B.x[p01_car0_B.nm1d2_m + 1] = p01_car0_B.b1 -
                    p01_car0_B.kd;
                }
              }
            }
          }
        }
      }
    }
  }

  for (p01_car0_B.b_k = 0; p01_car0_B.b_k < 200; p01_car0_B.b_k++) {
    p01_car0_B.points_l[p01_car0_B.b_k] = points[3 * p01_car0_B.b_k];
  }

  p01_car0_mbc_ppval(breakslen, p01_car0_B.points_l, coefs, p01_car0_B.x,
                     p01_car0_B.s);
  if (p01_car0_B.s.size(1) == 0) {
    p01_car0_B.nm1d2_m = 0;
  } else if (p01_car0_B.s.size(1) < 2) {
    p01_car0_B.nm1d2_m = 2;
  } else {
    p01_car0_B.nm1d2_m = p01_car0_B.s.size(1);
  }

  for (p01_car0_B.c_n = 0; p01_car0_B.c_n < p01_car0_B.nm1d2_m; p01_car0_B.c_n++)
  {
    p01_car0_B.b1 = std::round(p01_car0_B.s[p01_car0_B.c_n << 1] / self->ds +
      0.5F);
    if (p01_car0_B.b1 < 2.14748365E+9F) {
      if (p01_car0_B.b1 >= -2.14748365E+9F) {
        p01_car0_B.b_k = static_cast<int32_T>(p01_car0_B.b1);
      } else {
        p01_car0_B.b_k = MIN_int32_T;
      }
    } else {
      p01_car0_B.b_k = MAX_int32_T;
    }

    p01_car0_B.b1 = std::round(p01_car0_B.s[(p01_car0_B.c_n << 1) + 1] /
      self->ds + 0.5F);
    if (p01_car0_B.b1 < 2.14748365E+9F) {
      if (p01_car0_B.b1 >= -2.14748365E+9F) {
        p01_car0_B.i1 = static_cast<int32_T>(p01_car0_B.b1);
      } else {
        p01_car0_B.i1 = MIN_int32_T;
      }
    } else {
      p01_car0_B.i1 = MAX_int32_T;
    }

    if ((p01_car0_B.b_k >= 1) && (static_cast<uint32_T>(p01_car0_B.b_k) <=
         self->sizeQ[0]) && (p01_car0_B.i1 >= 1) && (static_cast<uint32_T>
         (p01_car0_B.i1) <= self->sizeQ[1])) {
      self->grid[(p01_car0_B.i1 + self->grid.size(0) * (p01_car0_B.b_k - 1)) - 1]
        = 1U;
    }
  }
}

// Function for MATLAB Function: '<S6>/Local Planner'
real32_T p01_car0::p01_car0_norm(const real32_T x[2])
{
  real32_T y;
  p01_car0_B.scale = 1.29246971E-26F;
  p01_car0_B.absxk = std::abs(x[0]);
  if (p01_car0_B.absxk > 1.29246971E-26F) {
    y = 1.0F;
    p01_car0_B.scale = p01_car0_B.absxk;
  } else {
    p01_car0_B.t_m = p01_car0_B.absxk / 1.29246971E-26F;
    y = p01_car0_B.t_m * p01_car0_B.t_m;
  }

  p01_car0_B.absxk = std::abs(x[1]);
  if (p01_car0_B.absxk > p01_car0_B.scale) {
    p01_car0_B.t_m = p01_car0_B.scale / p01_car0_B.absxk;
    y = y * p01_car0_B.t_m * p01_car0_B.t_m + 1.0F;
    p01_car0_B.scale = p01_car0_B.absxk;
  } else {
    p01_car0_B.t_m = p01_car0_B.absxk / p01_car0_B.scale;
    y += p01_car0_B.t_m * p01_car0_B.t_m;
  }

  return p01_car0_B.scale * std::sqrt(y);
}

// Function for MATLAB Function: '<S6>/Local Planner'
void p01_car0::p01_car0_Grid_updateDynamic(Mbc_Grid_p01_car0_T *self, uint8_T
  carid, const SL_Bus_mbmadmsgs_CarOutputsExt poses[2])
{
  p01_car0_B.loop_ub_j = self->staticGrid.size(0) * self->staticGrid.size(1);
  self->grid.set_size(self->staticGrid.size(0), self->staticGrid.size(1));
  for (p01_car0_B.b_v1 = 0; p01_car0_B.b_v1 < p01_car0_B.loop_ub_j;
       p01_car0_B.b_v1++) {
    self->grid[p01_car0_B.b_v1] = self->staticGrid[p01_car0_B.b_v1];
  }

  for (p01_car0_B.loop_ub_j = 0; p01_car0_B.loop_ub_j < 2; p01_car0_B.loop_ub_j
       ++) {
    p01_car0_B.b_v1 = static_cast<int32_T>(carid + 1U);
    if (carid + 1U > 255U) {
      p01_car0_B.b_v1 = 255;
    }

    if (p01_car0_B.loop_ub_j + 1 != p01_car0_B.b_v1) {
      p01_car0_B.poses = poses[p01_car0_B.loop_ub_j].psi;
      p01_car0_B.ds2len_m = std::cos(p01_car0_B.poses);
      p01_car0_B.ds1_a = std::sin(p01_car0_B.poses);
      p01_car0_B.b_a_h = self->P_p_c_2 * 0.5F;
      p01_car0_B.poses = (self->P_p_rear_1 * p01_car0_B.ds2len_m +
                          poses[p01_car0_B.loop_ub_j].s[0]) - p01_car0_B.b_a_h *
        -p01_car0_B.ds1_a;
      p01_car0_B.ds1_tmp = self->P_p_c_1 * p01_car0_B.ds2len_m;
      p01_car0_B.ds1_l[0] = p01_car0_B.ds1_tmp;
      p01_car0_B.ds2_tmp = self->P_p_c_2 * -p01_car0_B.ds1_a;
      p01_car0_B.ds2_m[0] = p01_car0_B.ds2_tmp;
      p01_car0_B.b_a_h = (self->P_p_rear_1 * p01_car0_B.ds1_a +
                          poses[p01_car0_B.loop_ub_j].s[1]) - p01_car0_B.b_a_h *
        p01_car0_B.ds2len_m;
      p01_car0_B.ds1_a *= self->P_p_c_1;
      p01_car0_B.ds1_l[1] = p01_car0_B.ds1_a;
      p01_car0_B.ds2_tmp_k = self->P_p_c_2 * p01_car0_B.ds2len_m;
      p01_car0_B.ds2_m[1] = p01_car0_B.ds2_tmp_k;
      p01_car0_B.ds1len = p01_car0_norm(p01_car0_B.ds1_l);
      p01_car0_B.ds2len_m = p01_car0_norm(p01_car0_B.ds2_m);
      p01_car0_B.ds1_l[0] = p01_car0_B.ds1_tmp / p01_car0_B.ds1len;
      p01_car0_B.ds2_m[0] = p01_car0_B.ds2_tmp / p01_car0_B.ds2len_m;
      p01_car0_B.ds1_l[1] = p01_car0_B.ds1_a / p01_car0_B.ds1len;
      p01_car0_B.ds2_m[1] = p01_car0_B.ds2_tmp_k / p01_car0_B.ds2len_m;
      p01_car0_B.ds1_tmp = 0.5F * self->ds;
      p01_car0_B.self_h = static_cast<int32_T>((p01_car0_B.ds1len +
        p01_car0_B.ds1_tmp) / p01_car0_B.ds1_tmp);
      for (p01_car0_B.b_v1 = 0; p01_car0_B.b_v1 < p01_car0_B.self_h;
           p01_car0_B.b_v1++) {
        p01_car0_B.ds2_tmp = static_cast<real32_T>(p01_car0_B.b_v1) *
          p01_car0_B.ds1_tmp;
        p01_car0_B.e_o = static_cast<int32_T>((p01_car0_B.ds2len_m +
          p01_car0_B.ds1_tmp) / p01_car0_B.ds1_tmp);
        for (p01_car0_B.self_c = 0; p01_car0_B.self_c < p01_car0_B.e_o;
             p01_car0_B.self_c++) {
          p01_car0_B.ds1_a = static_cast<real32_T>(p01_car0_B.self_c) *
            p01_car0_B.ds1_tmp;
          p01_car0_B.ds1len = std::round(((p01_car0_B.ds2_tmp *
            p01_car0_B.ds1_l[0] + p01_car0_B.poses) + p01_car0_B.ds1_a *
            p01_car0_B.ds2_m[0]) / self->ds + 0.5F);
          if (p01_car0_B.ds1len < 2.14748365E+9F) {
            if (p01_car0_B.ds1len >= -2.14748365E+9F) {
              p01_car0_B.q_d = static_cast<int32_T>(p01_car0_B.ds1len);
            } else {
              p01_car0_B.q_d = MIN_int32_T;
            }
          } else {
            p01_car0_B.q_d = MAX_int32_T;
          }

          p01_car0_B.ds1len = std::round(((p01_car0_B.ds2_tmp *
            p01_car0_B.ds1_l[1] + p01_car0_B.b_a_h) + p01_car0_B.ds1_a *
            p01_car0_B.ds2_m[1]) / self->ds + 0.5F);
          if (p01_car0_B.ds1len < 2.14748365E+9F) {
            if (p01_car0_B.ds1len >= -2.14748365E+9F) {
              p01_car0_B.q = static_cast<int32_T>(p01_car0_B.ds1len);
            } else {
              p01_car0_B.q = MIN_int32_T;
            }
          } else {
            p01_car0_B.q = MAX_int32_T;
          }

          if ((p01_car0_B.q_d >= 1) && (static_cast<uint32_T>(p01_car0_B.q_d) <=
               self->sizeQ[0]) && (p01_car0_B.q >= 1) && (static_cast<uint32_T>
               (p01_car0_B.q) <= self->sizeQ[1])) {
            self->grid[(p01_car0_B.q + self->grid.size(0) * (p01_car0_B.q_d - 1))
              - 1] = 1U;
          }
        }
      }
    }
  }
}

// Function for MATLAB Function: '<S6>/Local Planner'
void p01_car0::p01_car0_ObsGrid_update(Mbc_ObsGrid_p01_car0_T *self, const
  real32_T pose_s[2], real32_T pose_psi)
{
  Mbc_Grid_p01_car0_T *b_self;
  p01_car0_B.ds1_idx_0 = std::cos(pose_psi);
  p01_car0_B.ds1_idx_1 = std::sin(pose_psi);
  p01_car0_B.a_tmp_idx_0 = p01_car0_B.ds1_idx_0;
  p01_car0_B.a_tmp_idx_1 = p01_car0_B.ds1_idx_1;
  p01_car0_B.a_tmp_idx_2 = -p01_car0_B.ds1_idx_1;
  p01_car0_B.b_b_idx_0 = self->window[0];
  p01_car0_B.b_b_idx_1 = self->window[1];
  p01_car0_B.ds1_idx_0 = (p01_car0_B.ds1_idx_0 * static_cast<real32_T>
    (p01_car0_B.b_b_idx_0) + -p01_car0_B.ds1_idx_1 * static_cast<real32_T>
    (p01_car0_B.b_b_idx_1)) + pose_s[0];
  p01_car0_B.ds1_idx_1 = (p01_car0_B.ds1_idx_1 * static_cast<real32_T>
    (p01_car0_B.b_b_idx_0) + p01_car0_B.a_tmp_idx_0 * static_cast<real32_T>
    (p01_car0_B.b_b_idx_1)) + pose_s[1];
  p01_car0_B.c_f = self->sizeQ[0];
  p01_car0_B.d_i = static_cast<int32_T>(p01_car0_B.c_f);
  for (p01_car0_B.q1 = 0; p01_car0_B.q1 < p01_car0_B.d_i; p01_car0_B.q1++) {
    p01_car0_B.c_f = self->sizeQ[1];
    p01_car0_B.f_g = static_cast<int32_T>(p01_car0_B.c_f);
    for (p01_car0_B.q2 = 0; p01_car0_B.q2 < p01_car0_B.f_g; p01_car0_B.q2++) {
      p01_car0_B.a_k = self->worldgrid->ds;
      b_self = self->worldgrid;
      p01_car0_B.y_i = b_self->ds;
      p01_car0_B.f5 = p01_car0_B.a_k * p01_car0_B.a_tmp_idx_0;
      p01_car0_B.f4 = std::round((((static_cast<real32_T>(static_cast<uint32_T>
        (p01_car0_B.q1) + 1U) - 0.5F) * p01_car0_B.f5 + (static_cast<real32_T>(
        static_cast<uint32_T>(p01_car0_B.q2) + 1U) - 0.5F) * (p01_car0_B.a_k *
        p01_car0_B.a_tmp_idx_2)) + p01_car0_B.ds1_idx_0) / p01_car0_B.y_i + 0.5F);
      if (p01_car0_B.f4 < 2.14748365E+9F) {
        if (p01_car0_B.f4 >= -2.14748365E+9F) {
          p01_car0_B.i5 = static_cast<int32_T>(p01_car0_B.f4);
        } else {
          p01_car0_B.i5 = MIN_int32_T;
        }
      } else {
        p01_car0_B.i5 = MAX_int32_T;
      }

      p01_car0_B.f5 = std::round((((static_cast<real32_T>(static_cast<uint32_T>
        (p01_car0_B.q1) + 1U) - 0.5F) * (p01_car0_B.a_k * p01_car0_B.a_tmp_idx_1)
        + (static_cast<real32_T>(static_cast<uint32_T>(p01_car0_B.q2) + 1U) -
           0.5F) * p01_car0_B.f5) + p01_car0_B.ds1_idx_1) / p01_car0_B.y_i +
        0.5F);
      if (p01_car0_B.f5 < 2.14748365E+9F) {
        if (p01_car0_B.f5 >= -2.14748365E+9F) {
          p01_car0_B.i4 = static_cast<int32_T>(p01_car0_B.f5);
        } else {
          p01_car0_B.i4 = MIN_int32_T;
        }
      } else {
        p01_car0_B.i4 = MAX_int32_T;
      }

      p01_car0_B.empty = false;
      p01_car0_B.outofbounds = true;
      if ((p01_car0_B.i5 >= 1) && (static_cast<uint32_T>(p01_car0_B.i5) <=
           b_self->sizeQ[0]) && (p01_car0_B.i4 >= 1) && (static_cast<uint32_T>
           (p01_car0_B.i4) <= b_self->sizeQ[1])) {
        p01_car0_B.outofbounds = false;
        p01_car0_B.empty = (b_self->grid[((p01_car0_B.i5 - 1) *
          b_self->grid.size(0) + p01_car0_B.i4) - 1] == 0);
      }

      self->grid[p01_car0_B.q2 + self->grid.size(0) * p01_car0_B.q1] =
        ((!p01_car0_B.empty) && (!p01_car0_B.outofbounds));
    }
  }
}

// Function for MATLAB Function: '<S6>/Local Planner'
void p01_car0::p01_car0_eml_float_colon(real32_T b, coder::array<real32_T, 2U>
  &y)
{
  p01_car0_B.ndbl_l = std::floor(b / 0.05 + 0.5);
  p01_car0_B.apnd_o = p01_car0_B.ndbl_l * 0.05;
  p01_car0_B.cdiff_o = p01_car0_B.apnd_o - b;
  if (std::abs(p01_car0_B.cdiff_o) < 2.384185791015625E-7 * std::fmax(0.0, std::
       abs(static_cast<real_T>(b)))) {
    p01_car0_B.ndbl_l++;
    p01_car0_B.b1_n = b;
  } else if (p01_car0_B.cdiff_o > 0.0) {
    p01_car0_B.b1_n = static_cast<real32_T>((p01_car0_B.ndbl_l - 1.0) * 0.05);
  } else {
    p01_car0_B.ndbl_l++;
    p01_car0_B.b1_n = static_cast<real32_T>(p01_car0_B.apnd_o);
  }

  if (p01_car0_B.ndbl_l >= 0.0) {
    p01_car0_B.n_k = static_cast<int32_T>(p01_car0_B.ndbl_l) - 1;
  } else {
    p01_car0_B.n_k = -1;
  }

  y.set_size(1, p01_car0_B.n_k + 1);
  if (p01_car0_B.n_k + 1 > 0) {
    y[0] = 0.0F;
    if (p01_car0_B.n_k + 1 > 1) {
      y[p01_car0_B.n_k] = p01_car0_B.b1_n;
      p01_car0_B.nm1d2_l = p01_car0_B.n_k / 2;
      for (p01_car0_B.k_j = 0; p01_car0_B.k_j <= p01_car0_B.nm1d2_l - 2;
           p01_car0_B.k_j++) {
        p01_car0_B.ndbl_l = (static_cast<real_T>(p01_car0_B.k_j) + 1.0) * 0.05;
        y[p01_car0_B.k_j + 1] = static_cast<real32_T>(p01_car0_B.ndbl_l);
        y[(p01_car0_B.n_k - p01_car0_B.k_j) - 1] = p01_car0_B.b1_n -
          static_cast<real32_T>(p01_car0_B.ndbl_l);
      }

      if (p01_car0_B.nm1d2_l << 1 == p01_car0_B.n_k) {
        y[p01_car0_B.nm1d2_l] = p01_car0_B.b1_n / 2.0F;
      } else {
        p01_car0_B.ndbl_l = static_cast<real_T>(p01_car0_B.nm1d2_l) * 0.05;
        y[p01_car0_B.nm1d2_l] = static_cast<real32_T>(p01_car0_B.ndbl_l);
        y[p01_car0_B.nm1d2_l + 1] = p01_car0_B.b1_n - static_cast<real32_T>
          (p01_car0_B.ndbl_l);
      }
    }
  }
}

// Function for MATLAB Function: '<S6>/Local Planner'
real32_T p01_car0::p01_car0_mbc_spline_get_nearest(uint32_T breakslen, const
  real32_T splinepoints[600], const real32_T ppcoefs[1600], boolean_T
  splineperiodic, const real32_T s[2])
{
  real32_T x;
  boolean_T exitg1;
  p01_car0_B.u1 = breakslen;
  if (breakslen > 2147483647U) {
    p01_car0_B.u1 = 2147483647U;
  }

  p01_car0_B.n_g = static_cast<int32_T>(p01_car0_B.u1);
  p01_car0_B.dmin = (rtInfF);
  p01_car0_B.imin1 = -1;
  std::memset(&p01_car0_B.d[0], 0, 200U * sizeof(real32_T));
  for (p01_car0_B.inext = 0; p01_car0_B.inext < p01_car0_B.n_g; p01_car0_B.inext
       ++) {
    p01_car0_B.x12 = splinepoints[3 * p01_car0_B.inext + 1] - s[0];
    p01_car0_B.d12_idx_0 = splinepoints[3 * p01_car0_B.inext + 2] - s[1];
    p01_car0_B.x12 = p01_car0_B.x12 * p01_car0_B.x12 + p01_car0_B.d12_idx_0 *
      p01_car0_B.d12_idx_0;
    p01_car0_B.d[p01_car0_B.inext] = p01_car0_B.x12;
    if (p01_car0_B.x12 < p01_car0_B.dmin) {
      p01_car0_B.dmin = p01_car0_B.x12;
      p01_car0_B.imin1 = p01_car0_B.inext;
    }
  }

  p01_car0_B.n_g = p01_car0_B.imin1 - 1;
  if (p01_car0_B.imin1 + 1 > 2147483646) {
    p01_car0_B.inext = MAX_int32_T;
  } else {
    p01_car0_B.inext = p01_car0_B.imin1 + 2;
  }

  if (splineperiodic) {
    if (p01_car0_B.imin1 < 1) {
      p01_car0_B.n_g = static_cast<int32_T>(p01_car0_B.u1) - 2;
    }

    if (p01_car0_B.inext > static_cast<int32_T>(p01_car0_B.u1)) {
      p01_car0_B.inext = 2;
    }
  }

  if ((p01_car0_B.n_g + 1 < 1) || (p01_car0_B.n_g + 1 > static_cast<int32_T>
       (p01_car0_B.u1))) {
    p01_car0_B.inext--;
  } else if (p01_car0_B.inext > static_cast<int32_T>(p01_car0_B.u1)) {
    p01_car0_B.inext = p01_car0_B.imin1;
    p01_car0_B.imin1 = p01_car0_B.n_g;
  } else if (p01_car0_B.d[p01_car0_B.n_g] < p01_car0_B.d[p01_car0_B.inext - 1])
  {
    p01_car0_B.inext = p01_car0_B.imin1;
    p01_car0_B.imin1 = p01_car0_B.n_g;
  } else {
    p01_car0_B.inext--;
  }

  p01_car0_B.xinit = splinepoints[3 * p01_car0_B.imin1 + 1];
  p01_car0_B.d12_idx_0 = splinepoints[3 * p01_car0_B.inext + 1] -
    p01_car0_B.xinit;
  p01_car0_B.b_dx = splinepoints[3 * p01_car0_B.imin1 + 2];
  p01_car0_B.d12_idx_1 = splinepoints[3 * p01_car0_B.inext + 2] -
    p01_car0_B.b_dx;
  p01_car0_B.dmin = splinepoints[3 * p01_car0_B.imin1];
  p01_car0_B.x12 = splinepoints[3 * p01_car0_B.inext] - p01_car0_B.dmin;
  if (splineperiodic) {
    p01_car0_B.sddv_j = splinepoints[(static_cast<int32_T>(breakslen) - 1) * 3];
    if (p01_car0_B.x12 > p01_car0_B.sddv_j) {
      p01_car0_B.x12 -= p01_car0_B.sddv_j;
    } else if (p01_car0_B.x12 < 0.0F) {
      p01_car0_B.x12 += p01_car0_B.sddv_j;
    }
  }

  p01_car0_B.d12_idx_0 = ((s[0] - p01_car0_B.xinit) * p01_car0_B.d12_idx_0 + (s
    [1] - p01_car0_B.b_dx) * p01_car0_B.d12_idx_1) * p01_car0_B.x12 /
    (p01_car0_B.d12_idx_0 * p01_car0_B.d12_idx_0 + p01_car0_B.d12_idx_1 *
     p01_car0_B.d12_idx_1);
  if (p01_car0_B.d12_idx_0 < 0.0F) {
    p01_car0_B.d12_idx_0 -= p01_car0_B.d12_idx_0;
  } else if (p01_car0_B.d12_idx_0 > p01_car0_B.x12) {
    p01_car0_B.d12_idx_0 = p01_car0_B.x12;
  }

  p01_car0_B.xinit = p01_car0_B.dmin + p01_car0_B.d12_idx_0;
  x = p01_car0_B.xinit;
  p01_car0_B.n_g = 0;
  exitg1 = false;
  while ((!exitg1) && (p01_car0_B.n_g < 3)) {
    if (p01_car0_B.imin1 + 1 > 1073741823) {
      p01_car0_B.e = MAX_int32_T;
    } else {
      p01_car0_B.e = (p01_car0_B.imin1 + 1) << 1;
    }

    for (p01_car0_B.inext = 0; p01_car0_B.inext < 4; p01_car0_B.inext++) {
      p01_car0_B.c_tmp_c = 400 * p01_car0_B.inext + p01_car0_B.e;
      p01_car0_B.c_tmp_cj = p01_car0_B.inext << 1;
      p01_car0_B.c_c[p01_car0_B.c_tmp_cj] = ppcoefs[p01_car0_B.c_tmp_c - 2];
      p01_car0_B.c_c[p01_car0_B.c_tmp_cj + 1] = ppcoefs[p01_car0_B.c_tmp_c - 1];
    }

    p01_car0_B.b_dx = (x - splinepoints[(static_cast<int32_T>(breakslen) - 1) *
                       3] * 0.0F) - p01_car0_B.dmin;
    p01_car0_B.d12_idx_0 = p01_car0_B.c_c[0];
    p01_car0_B.d12_idx_1 = p01_car0_B.c_c[1];
    for (p01_car0_B.inext = 0; p01_car0_B.inext < 3; p01_car0_B.inext++) {
      p01_car0_B.e = (p01_car0_B.inext + 1) << 1;
      p01_car0_B.d12_idx_0 = p01_car0_B.d12_idx_0 * p01_car0_B.b_dx +
        p01_car0_B.c_c[p01_car0_B.e];
      p01_car0_B.d12_idx_1 = p01_car0_B.c_c[p01_car0_B.e + 1] +
        p01_car0_B.d12_idx_1 * p01_car0_B.b_dx;
    }

    p01_car0_B.sddv_j = 2.0F * p01_car0_B.c_c[2];
    p01_car0_B.sdv_idx_0 = (3.0F * p01_car0_B.c_c[0] * p01_car0_B.b_dx +
      p01_car0_B.sddv_j) * p01_car0_B.b_dx + p01_car0_B.c_c[4];
    p01_car0_B.ddd = 6.0F * p01_car0_B.c_c[0] * p01_car0_B.b_dx +
      p01_car0_B.sddv_j;
    p01_car0_B.sddv_j = 2.0F * p01_car0_B.c_c[3];
    p01_car0_B.d12_idx_1 = s[1] - p01_car0_B.d12_idx_1;
    p01_car0_B.d12_idx_0 = s[0] - p01_car0_B.d12_idx_0;
    p01_car0_B.ddd = ((1.0F - p01_car0_B.d12_idx_0 * p01_car0_B.ddd) - (6.0F *
      p01_car0_B.c_c[1] * p01_car0_B.b_dx + p01_car0_B.sddv_j) *
                      p01_car0_B.d12_idx_1) * 2.0F;
    if (std::abs(p01_car0_B.ddd) < 0.001) {
      exitg1 = true;
    } else {
      p01_car0_B.d12_idx_0 = -((((3.0F * p01_car0_B.c_c[1] * p01_car0_B.b_dx +
        p01_car0_B.sddv_j) * p01_car0_B.b_dx + p01_car0_B.c_c[5]) *
        p01_car0_B.d12_idx_1 + p01_car0_B.d12_idx_0 * p01_car0_B.sdv_idx_0) *
        -2.0F) / p01_car0_B.ddd;
      x += p01_car0_B.d12_idx_0;
      if (std::abs(p01_car0_B.d12_idx_0) < 0.001) {
        exitg1 = true;
      } else {
        p01_car0_B.n_g++;
      }
    }
  }

  if (x < p01_car0_B.dmin) {
    x = p01_car0_B.xinit;
  } else if (x > p01_car0_B.dmin + p01_car0_B.x12) {
    x = p01_car0_B.xinit;
  }

  return x;
}

real32_T rt_remf_snf(real32_T u0, real32_T u1)
{
  real32_T y;
  if (std::isnan(u0) || std::isnan(u1) || std::isinf(u0)) {
    y = (rtNaNF);
  } else if (std::isinf(u1)) {
    y = u0;
  } else if ((u1 != 0.0F) && (u1 != std::trunc(u1))) {
    real32_T q;
    q = std::abs(u0 / u1);
    if (!(std::abs(q - std::floor(q + 0.5F)) > FLT_EPSILON * q)) {
      y = 0.0F * u0;
    } else {
      y = std::fmod(u0, u1);
    }
  } else {
    y = std::fmod(u0, u1);
  }

  return y;
}

// Function for MATLAB Function: '<S6>/Local Planner'
void p01_car0::p01_car0_eml_float_colon_h(real_T a, real32_T b, coder::array<
  real32_T, 2U> &y)
{
  p01_car0_B.ndbl_a = std::floor((b - a) / 0.05 + 0.5);
  p01_car0_B.apnd_as = p01_car0_B.ndbl_a * 0.05 + a;
  p01_car0_B.cdiff_i = p01_car0_B.apnd_as - b;
  if (std::abs(p01_car0_B.cdiff_i) < 2.384185791015625E-7 * std::fmax(std::abs(a),
       std::abs(static_cast<real_T>(b)))) {
    p01_car0_B.ndbl_a++;
    p01_car0_B.b1_c = b;
  } else if (p01_car0_B.cdiff_i > 0.0) {
    p01_car0_B.b1_c = static_cast<real32_T>((p01_car0_B.ndbl_a - 1.0) * 0.05 + a);
  } else {
    p01_car0_B.ndbl_a++;
    p01_car0_B.b1_c = static_cast<real32_T>(p01_car0_B.apnd_as);
  }

  if (p01_car0_B.ndbl_a >= 0.0) {
    p01_car0_B.n_p = static_cast<int32_T>(p01_car0_B.ndbl_a) - 1;
  } else {
    p01_car0_B.n_p = -1;
  }

  y.set_size(1, p01_car0_B.n_p + 1);
  if (p01_car0_B.n_p + 1 > 0) {
    y[0] = static_cast<real32_T>(a);
    if (p01_car0_B.n_p + 1 > 1) {
      y[p01_car0_B.n_p] = p01_car0_B.b1_c;
      p01_car0_B.nm1d2_j = p01_car0_B.n_p / 2;
      for (p01_car0_B.k_o = 0; p01_car0_B.k_o <= p01_car0_B.nm1d2_j - 2;
           p01_car0_B.k_o++) {
        p01_car0_B.ndbl_a = (static_cast<real_T>(p01_car0_B.k_o) + 1.0) * 0.05;
        y[p01_car0_B.k_o + 1] = static_cast<real32_T>(a + p01_car0_B.ndbl_a);
        y[(p01_car0_B.n_p - p01_car0_B.k_o) - 1] = p01_car0_B.b1_c -
          static_cast<real32_T>(p01_car0_B.ndbl_a);
      }

      if (p01_car0_B.nm1d2_j << 1 == p01_car0_B.n_p) {
        y[p01_car0_B.nm1d2_j] = (static_cast<real32_T>(a) + p01_car0_B.b1_c) /
          2.0F;
      } else {
        p01_car0_B.ndbl_a = static_cast<real_T>(p01_car0_B.nm1d2_j) * 0.05;
        y[p01_car0_B.nm1d2_j] = static_cast<real32_T>(a + p01_car0_B.ndbl_a);
        y[p01_car0_B.nm1d2_j + 1] = p01_car0_B.b1_c - static_cast<real32_T>
          (p01_car0_B.ndbl_a);
      }
    }
  }
}

// Function for MATLAB Function: '<S6>/Local Planner'
void p01_car0::Poly5LaneChangePlanner_predictF(const
  Mbc_Poly5LaneChangePlanner_p0_T *self, const real32_T startPose_s[2], real32_T
  startPose_psi, real32_T startPose_v, real32_T te, real_T startTime, coder::
  array<real32_T, 2U> &poses_t, coder::array<real32_T, 2U> &poses_s, coder::
  array<real32_T, 2U> &poses_psi)
{
  __m128 tmp;
  p01_car0_B.startX = p01_car0_mbc_spline_get_nearest(self->track.lanes[0].
    breakslen, self->track.lanes[0].points, self->track.lanes[0].coefs,
    self->track.lanes[0].periodic, startPose_s);
  startTime = std::floor(startTime * 20.0) * 0.05;
  if (startTime == 0.0) {
    p01_car0_B.t1.set_size(0, 0);
  } else {
    if (std::isnan(startTime - 0.05)) {
      p01_car0_B.y.set_size(1, 1);
      p01_car0_B.y[0] = (rtNaN);
    } else if (startTime - 0.05 < 0.0) {
      p01_car0_B.y.set_size(1, 0);
    } else {
      p01_car0_B.ndbl = std::floor((startTime - 0.05) / 0.05 + 0.5);
      p01_car0_B.apnd = p01_car0_B.ndbl * 0.05;
      p01_car0_B.cdiff = p01_car0_B.apnd - (startTime - 0.05);
      if (std::abs(p01_car0_B.cdiff) < std::fmax(0.0, std::abs(startTime - 0.05))
          * 4.4408920985006262E-16) {
        p01_car0_B.ndbl++;
        p01_car0_B.apnd = startTime - 0.05;
      } else if (p01_car0_B.cdiff > 0.0) {
        p01_car0_B.apnd = (p01_car0_B.ndbl - 1.0) * 0.05;
      } else {
        p01_car0_B.ndbl++;
      }

      if (p01_car0_B.ndbl >= 0.0) {
        p01_car0_B.n = static_cast<int32_T>(p01_car0_B.ndbl) - 1;
      } else {
        p01_car0_B.n = -1;
      }

      p01_car0_B.y.set_size(1, p01_car0_B.n + 1);
      if (p01_car0_B.n + 1 > 0) {
        p01_car0_B.y[0] = 0.0;
        if (p01_car0_B.n + 1 > 1) {
          p01_car0_B.y[p01_car0_B.n] = p01_car0_B.apnd;
          p01_car0_B.nm1d2 = p01_car0_B.n / 2;
          for (p01_car0_B.k = 0; p01_car0_B.k <= p01_car0_B.nm1d2 - 2;
               p01_car0_B.k++) {
            p01_car0_B.ndbl = (static_cast<real_T>(p01_car0_B.k) + 1.0) * 0.05;
            p01_car0_B.y[p01_car0_B.k + 1] = p01_car0_B.ndbl;
            p01_car0_B.y[(p01_car0_B.n - p01_car0_B.k) - 1] = p01_car0_B.apnd -
              p01_car0_B.ndbl;
          }

          if (p01_car0_B.nm1d2 << 1 == p01_car0_B.n) {
            p01_car0_B.y[p01_car0_B.nm1d2] = p01_car0_B.apnd / 2.0;
          } else {
            p01_car0_B.ndbl = static_cast<real_T>(p01_car0_B.nm1d2) * 0.05;
            p01_car0_B.y[p01_car0_B.nm1d2] = p01_car0_B.ndbl;
            p01_car0_B.y[p01_car0_B.nm1d2 + 1] = p01_car0_B.apnd -
              p01_car0_B.ndbl;
          }
        }
      }
    }

    p01_car0_B.t1.set_size(1, p01_car0_B.y.size(1));
    p01_car0_B.pidx_p = p01_car0_B.y.size(1);
    for (p01_car0_B.n = 0; p01_car0_B.n < p01_car0_B.pidx_p; p01_car0_B.n++) {
      p01_car0_B.t1[p01_car0_B.n] = p01_car0_B.y[p01_car0_B.n];
    }
  }

  if (rt_remf_snf(te, 0.05F) != 0.0F) {
    if (std::isnan(startTime)) {
      p01_car0_B.t2.set_size(1, 1);
      p01_car0_B.t2[0] = (rtNaNF);
    } else if (std::isnan(te + 0.05F)) {
      p01_car0_B.t2.set_size(1, 1);
      p01_car0_B.t2[0] = (rtNaNF);
    } else if (te + 0.05F < startTime) {
      p01_car0_B.t2.set_size(1, 0);
    } else if (std::isinf(startTime) || std::isinf(te + 0.05F)) {
      if (te + 0.05F == startTime) {
        p01_car0_B.t2.set_size(1, 1);
        p01_car0_B.t2[0] = (rtNaNF);
      } else {
        p01_car0_eml_float_colon_h(startTime, te + 0.05F, p01_car0_B.t2);
      }
    } else {
      p01_car0_eml_float_colon_h(startTime, te + 0.05F, p01_car0_B.t2);
    }
  } else if (std::isnan(startTime)) {
    p01_car0_B.t2.set_size(1, 1);
    p01_car0_B.t2[0] = (rtNaNF);
  } else if (std::isnan(te)) {
    p01_car0_B.t2.set_size(1, 1);
    p01_car0_B.t2[0] = (rtNaNF);
  } else if (te < startTime) {
    p01_car0_B.t2.set_size(1, 0);
  } else if (std::isinf(startTime) || std::isinf(te)) {
    if (startTime == te) {
      p01_car0_B.t2.set_size(1, 1);
      p01_car0_B.t2[0] = (rtNaNF);
    } else {
      p01_car0_eml_float_colon_h(startTime, te, p01_car0_B.t2);
    }
  } else {
    p01_car0_eml_float_colon_h(startTime, te, p01_car0_B.t2);
  }

  if (p01_car0_B.t1.size(0) == 0) {
    p01_car0_B.nm1d2 = 0;
  } else if (p01_car0_B.t1.size(1) == 0) {
    p01_car0_B.nm1d2 = 0;
  } else {
    p01_car0_B.nm1d2 = p01_car0_B.t1.size(1);
  }

  p01_car0_B.b_y1.set_size(2, p01_car0_B.nm1d2);
  p01_car0_B.k = p01_car0_B.nm1d2 << 1;
  for (p01_car0_B.n = 0; p01_car0_B.n < p01_car0_B.k; p01_car0_B.n++) {
    p01_car0_B.b_y1[p01_car0_B.n] = 0.0F;
  }

  for (p01_car0_B.n = 0; p01_car0_B.n < p01_car0_B.nm1d2; p01_car0_B.n++) {
    p01_car0_B.b_y1[p01_car0_B.n << 1] = startPose_s[0];
  }

  p01_car0_B.pidx_p = p01_car0_B.b_y1.size(1);
  for (p01_car0_B.n = 0; p01_car0_B.n < p01_car0_B.pidx_p; p01_car0_B.n++) {
    p01_car0_B.b_y1[1 + (p01_car0_B.n << 1)] = startPose_s[1];
  }

  if (p01_car0_B.t1.size(0) == 0) {
    p01_car0_B.nm1d2 = 0;
  } else if (p01_car0_B.t1.size(1) == 0) {
    p01_car0_B.nm1d2 = 0;
  } else {
    p01_car0_B.nm1d2 = p01_car0_B.t1.size(1);
  }

  p01_car0_B.varargin_4.set_size(1, p01_car0_B.t2.size(1));
  p01_car0_B.pidx_p = p01_car0_B.t2.size(1);
  p01_car0_B.bidx1_p = (p01_car0_B.pidx_p / 4) << 2;
  p01_car0_B.bidx2_n = p01_car0_B.bidx1_p - 4;
  for (p01_car0_B.n = 0; p01_car0_B.n <= p01_car0_B.bidx2_n; p01_car0_B.n += 4)
  {
    tmp = _mm_loadu_ps(&p01_car0_B.t2[p01_car0_B.n]);
    _mm_storeu_ps(&p01_car0_B.varargin_4[p01_car0_B.n], _mm_add_ps(_mm_mul_ps
      (_mm_set1_ps(startPose_v), tmp), _mm_set1_ps(p01_car0_B.startX)));
  }

  for (p01_car0_B.n = p01_car0_B.bidx1_p; p01_car0_B.n < p01_car0_B.pidx_p;
       p01_car0_B.n++) {
    p01_car0_B.varargin_4[p01_car0_B.n] = startPose_v *
      p01_car0_B.t2[p01_car0_B.n] + p01_car0_B.startX;
  }

  p01_car0_B.varargin_1 = self->track.lanes[0].breakslen;
  p01_car0_B.startX = 0.0F;
  p01_car0_B.dx_p = self->track.lanes[0].points[(static_cast<int32_T>
    (self->track.lanes[0].breakslen) - 1) * 3];
  if (p01_car0_B.varargin_4[0] > p01_car0_B.dx_p) {
    p01_car0_B.startX = 1.0F;
  }

  p01_car0_B.dx_p = p01_car0_B.varargin_4[0] - p01_car0_B.dx_p *
    p01_car0_B.startX;
  p01_car0_B.bidx1_p = 1;
  p01_car0_B.u = self->track.lanes[0].breakslen;
  if (self->track.lanes[0].breakslen > 2147483647U) {
    p01_car0_B.u = 2147483647U;
  }

  p01_car0_B.bidx2_n = static_cast<int32_T>(p01_car0_B.u);
  while (p01_car0_B.bidx1_p < p01_car0_B.bidx2_n - 1) {
    if ((p01_car0_B.bidx1_p < 0) && (p01_car0_B.bidx2_n < MIN_int32_T
         - p01_car0_B.bidx1_p)) {
      p01_car0_B.n = MIN_int32_T;
    } else if ((p01_car0_B.bidx1_p > 0) && (p01_car0_B.bidx2_n > MAX_int32_T
                - p01_car0_B.bidx1_p)) {
      p01_car0_B.n = MAX_int32_T;
    } else {
      p01_car0_B.n = p01_car0_B.bidx1_p + p01_car0_B.bidx2_n;
    }

    p01_car0_B.pidx_p = static_cast<int32_T>(std::floor(static_cast<real32_T>
      (p01_car0_B.n) / 2.0F));
    p01_car0_B.n = (p01_car0_B.pidx_p - 1) * 3;
    if (p01_car0_B.dx_p >= self->track.lanes[0].points[p01_car0_B.n]) {
      p01_car0_B.bidx1_p = p01_car0_B.pidx_p;
    } else if (p01_car0_B.dx_p < self->track.lanes[0].points[p01_car0_B.n]) {
      p01_car0_B.bidx2_n = p01_car0_B.pidx_p;
    }
  }

  p01_car0_B.pidx_p = p01_car0_B.bidx1_p;
  p01_car0_B.y2.set_size(2, p01_car0_B.varargin_4.size(1));
  p01_car0_B.bidx1_p = p01_car0_B.varargin_4.size(1) << 1;
  p01_car0_B.yd2.set_size(2, p01_car0_B.varargin_4.size(1));
  for (p01_car0_B.n = 0; p01_car0_B.n < p01_car0_B.bidx1_p; p01_car0_B.n++) {
    p01_car0_B.y2[p01_car0_B.n] = 0.0F;
    p01_car0_B.yd2[p01_car0_B.n] = 0.0F;
  }

  p01_car0_B.yd2_k = p01_car0_B.varargin_4.size(1);
  for (p01_car0_B.bidx2_n = 0; p01_car0_B.bidx2_n < p01_car0_B.yd2_k;
       p01_car0_B.bidx2_n++) {
    p01_car0_B.dx_p = p01_car0_B.varargin_4[p01_car0_B.bidx2_n];
    p01_car0_B.n = (static_cast<int32_T>(p01_car0_B.varargin_1) - 1) * 3;
    p01_car0_B.x_p = p01_car0_B.dx_p - self->track.lanes[0].points[p01_car0_B.n]
      * p01_car0_B.startX;
    if (p01_car0_B.bidx2_n + 1 > 1) {
      if (p01_car0_B.x_p >= self->track.lanes[0].points[3 * p01_car0_B.pidx_p])
      {
        p01_car0_B.pidx_p++;
      }

      p01_car0_B.u = p01_car0_B.varargin_1;
      if (p01_car0_B.varargin_1 > 2147483647U) {
        p01_car0_B.u = 2147483647U;
      }

      if (p01_car0_B.pidx_p >= static_cast<int32_T>(p01_car0_B.u)) {
        p01_car0_B.startX++;
        p01_car0_B.x_p = p01_car0_B.dx_p - self->track.lanes[0]
          .points[p01_car0_B.n] * p01_car0_B.startX;
        p01_car0_B.pidx_p = 1;
      }
    }

    if (p01_car0_B.pidx_p > 1073741823) {
      p01_car0_B.n = MAX_int32_T;
      p01_car0_B.qY = p01_car0_B.n - 1;
    } else if (p01_car0_B.pidx_p <= -1073741824) {
      p01_car0_B.qY = MIN_int32_T;
    } else {
      p01_car0_B.n = p01_car0_B.pidx_p << 1;
      p01_car0_B.qY = p01_car0_B.n - 1;
    }

    for (p01_car0_B.n = 0; p01_car0_B.n < 4; p01_car0_B.n++) {
      p01_car0_B.c_tmp_n = 400 * p01_car0_B.n + p01_car0_B.qY;
      p01_car0_B.c_tmp_o = p01_car0_B.n << 1;
      p01_car0_B.c_m[p01_car0_B.c_tmp_o] = self->track.lanes[0]
        .coefs[p01_car0_B.c_tmp_n - 1];
      p01_car0_B.c_m[p01_car0_B.c_tmp_o + 1] = self->track.lanes[0]
        .coefs[p01_car0_B.c_tmp_n];
    }

    p01_car0_B.dx_p = p01_car0_B.x_p - self->track.lanes[0].points
      [(p01_car0_B.pidx_p - 1) * 3];
    p01_car0_B.x_p = p01_car0_B.c_m[0];
    p01_car0_B.y2_a = p01_car0_B.c_m[1];
    for (p01_car0_B.n = 0; p01_car0_B.n < 3; p01_car0_B.n++) {
      p01_car0_B.qY = (p01_car0_B.n + 1) << 1;
      p01_car0_B.x_p = p01_car0_B.x_p * p01_car0_B.dx_p +
        p01_car0_B.c_m[p01_car0_B.qY];
      p01_car0_B.y2_a = p01_car0_B.c_m[p01_car0_B.qY + 1] + p01_car0_B.y2_a *
        p01_car0_B.dx_p;
    }

    p01_car0_B.y2[1 + (p01_car0_B.bidx2_n << 1)] = p01_car0_B.y2_a;
    p01_car0_B.y2[p01_car0_B.bidx2_n << 1] = p01_car0_B.x_p;
    p01_car0_B.yd2[p01_car0_B.bidx2_n << 1] = (3.0F * p01_car0_B.c_m[0] *
      p01_car0_B.dx_p + 2.0F * p01_car0_B.c_m[2]) * p01_car0_B.dx_p +
      p01_car0_B.c_m[4];
    p01_car0_B.yd2[1 + (p01_car0_B.bidx2_n << 1)] = (3.0F * p01_car0_B.c_m[1] *
      p01_car0_B.dx_p + 2.0F * p01_car0_B.c_m[3]) * p01_car0_B.dx_p +
      p01_car0_B.c_m[5];
  }

  p01_car0_B.pidx_p = p01_car0_B.yd2.size(1);
  p01_car0_B.psi2.set_size(1, p01_car0_B.yd2.size(1));
  for (p01_car0_B.n = 0; p01_car0_B.n < p01_car0_B.pidx_p; p01_car0_B.n++) {
    p01_car0_B.psi2[p01_car0_B.n] = p01_car0_rt_atan2f_snf(p01_car0_B.yd2
      [(p01_car0_B.n << 1) + 1], p01_car0_B.yd2[p01_car0_B.n << 1]);
  }

  poses_psi.set_size(1, p01_car0_B.nm1d2 + p01_car0_B.psi2.size(1));
  for (p01_car0_B.n = 0; p01_car0_B.n < p01_car0_B.nm1d2; p01_car0_B.n++) {
    poses_psi[p01_car0_B.n] = startPose_psi;
  }

  p01_car0_B.pidx_p = p01_car0_B.psi2.size(1);
  for (p01_car0_B.n = 0; p01_car0_B.n < p01_car0_B.pidx_p; p01_car0_B.n++) {
    poses_psi[p01_car0_B.n + p01_car0_B.nm1d2] = p01_car0_B.psi2[p01_car0_B.n];
  }

  if ((p01_car0_B.t1.size(0) != 0) && (p01_car0_B.t1.size(1) != 0)) {
    p01_car0_B.pidx_p = p01_car0_B.t1.size(1);
  } else {
    p01_car0_B.pidx_p = 0;
  }

  if (p01_car0_B.t2.size(1) != 0) {
    p01_car0_B.bidx2_n = p01_car0_B.t2.size(1);
  } else {
    p01_car0_B.bidx2_n = 0;
  }

  p01_car0_B.t1_g.set_size(1, p01_car0_B.pidx_p + p01_car0_B.bidx2_n);
  for (p01_car0_B.n = 0; p01_car0_B.n < p01_car0_B.pidx_p; p01_car0_B.n++) {
    p01_car0_B.t1_g[p01_car0_B.n] = static_cast<real32_T>
      (p01_car0_B.t1[p01_car0_B.n]);
  }

  for (p01_car0_B.n = 0; p01_car0_B.n < p01_car0_B.bidx2_n; p01_car0_B.n++) {
    p01_car0_B.t1_g[p01_car0_B.n + p01_car0_B.pidx_p] =
      p01_car0_B.t2[p01_car0_B.n];
  }

  if (p01_car0_B.t1.size(0) == 0) {
    p01_car0_B.n = 0;
  } else if (p01_car0_B.t1.size(1) == 0) {
    p01_car0_B.n = 0;
  } else {
    p01_car0_B.n = p01_car0_B.t1.size(1);
  }

  p01_car0_B.pidx_p = p01_car0_B.n + p01_car0_B.t2.size(1);
  poses_t.set_size(1, p01_car0_B.pidx_p);
  for (p01_car0_B.n = 0; p01_car0_B.n < p01_car0_B.pidx_p; p01_car0_B.n++) {
    poses_t[p01_car0_B.n] = p01_car0_B.t1_g[p01_car0_B.n];
  }

  poses_s.set_size(2, p01_car0_B.b_y1.size(1) + p01_car0_B.y2.size(1));
  for (p01_car0_B.n = 0; p01_car0_B.n < p01_car0_B.k; p01_car0_B.n++) {
    poses_s[p01_car0_B.n] = p01_car0_B.b_y1[p01_car0_B.n];
  }

  for (p01_car0_B.n = 0; p01_car0_B.n < p01_car0_B.bidx1_p; p01_car0_B.n++) {
    poses_s[p01_car0_B.n + p01_car0_B.k] = p01_car0_B.y2[p01_car0_B.n];
  }
}

// Function for MATLAB Function: '<S6>/Local Planner'
real32_T p01_car0::p01_car0_norm_a(const real32_T x_data[], const int32_T
  x_size[2])
{
  real32_T y;
  if (x_size[1] == 1) {
    p01_car0_B.scale_i = 1.29246971E-26F;
    p01_car0_B.absxk_m = std::abs(x_data[0]);
    if (p01_car0_B.absxk_m > 1.29246971E-26F) {
      y = 1.0F;
      p01_car0_B.scale_i = p01_car0_B.absxk_m;
    } else {
      p01_car0_B.t_j = p01_car0_B.absxk_m / 1.29246971E-26F;
      y = p01_car0_B.t_j * p01_car0_B.t_j;
    }

    p01_car0_B.absxk_m = std::abs(x_data[1]);
    if (p01_car0_B.absxk_m > p01_car0_B.scale_i) {
      p01_car0_B.t_j = p01_car0_B.scale_i / p01_car0_B.absxk_m;
      y = y * p01_car0_B.t_j * p01_car0_B.t_j + 1.0F;
      p01_car0_B.scale_i = p01_car0_B.absxk_m;
    } else {
      p01_car0_B.t_j = p01_car0_B.absxk_m / p01_car0_B.scale_i;
      y += p01_car0_B.t_j * p01_car0_B.t_j;
    }

    y = p01_car0_B.scale_i * std::sqrt(y);
  } else {
    y = 0.0F;
  }

  return y;
}

// Function for MATLAB Function: '<S6>/Local Planner'
void p01_car0::p01_c_Poly5PathPlanner_validate(Mbc_Poly5PathPlanner_p01_car0_T
  *self, real32_T selfV, const coder::array<real32_T, 2U> &foreignPoses_t, const
  coder::array<real32_T, 2U> &foreignPoses_s, const coder::array<real32_T, 2U>
  &foreignPoses_psi, real32_T *kappaMax, boolean_T *kappaValid, boolean_T
  *gridValid)
{
  static const real32_T u[121]{ 0.0F, 0.05F, 0.1F, 0.15F, 0.2F, 0.25F, 0.3F,
    0.35F, 0.4F, 0.45F, 0.5F, 0.55F, 0.6F, 0.65F, 0.7F, 0.75F, 0.8F, 0.85F, 0.9F,
    0.95F, 1.0F, 1.05F, 1.1F, 1.15F, 1.2F, 1.25F, 1.3F, 1.35F, 1.4F, 1.45F, 1.5F,
    1.55F, 1.6F, 1.65F, 1.7F, 1.75F, 1.8F, 1.85F, 1.9F, 1.95F, 2.0F, 2.05F, 2.1F,
    2.15F, 2.2F, 2.25F, 2.3F, 2.35F, 2.4F, 2.45F, 2.5F, 2.55F, 2.6F, 2.65F, 2.7F,
    2.75F, 2.8F, 2.85F, 2.9F, 2.95F, 3.0F, 3.05F, 3.1F, 3.15F, 3.2F, 3.25F, 3.3F,
    3.35F, 3.4F, 3.45F, 3.5F, 3.55F, 3.6F, 3.65F, 3.7F, 3.75F, 3.8F, 3.85F, 3.9F,
    3.95F, 4.0F, 4.05F, 4.1F, 4.15F, 4.2F, 4.25F, 4.3F, 4.35F, 4.4F, 4.45F, 4.5F,
    4.55F, 4.6F, 4.65F, 4.7F, 4.75F, 4.8F, 4.85F, 4.9F, 4.95F, 5.0F, 5.05F, 5.1F,
    5.15F, 5.2F, 5.25F, 5.3F, 5.35F, 5.4F, 5.45F, 5.5F, 5.55F, 5.6F, 5.65F, 5.7F,
    5.75F, 5.8F, 5.85F, 5.9F, 5.95F, 6.0F };

  __m128 tmp;
  Mbc_Grid_p01_car0_T *b_self;
  boolean_T exitg1;
  boolean_T exitg2;
  for (p01_car0_B.d_m = 0; p01_car0_B.d_m < 121; p01_car0_B.d_m++) {
    p01_car0_B.adivv[p01_car0_B.d_m] = self->points[3 * p01_car0_B.d_m];
  }

  for (p01_car0_B.d_m = 0; p01_car0_B.d_m < 960; p01_car0_B.d_m++) {
    p01_car0_B.varargin_3[p01_car0_B.d_m] = self->coefs[p01_car0_B.d_m];
  }

  p01_car0_B.lap = 0.0F;
  if (p01_car0_B.adivv[120] < 0.0F) {
    p01_car0_B.lap = 1.0F;
  }

  p01_car0_B.x_o = 0.0F - p01_car0_B.lap * p01_car0_B.adivv[120];
  p01_car0_B.bidx1 = 1;
  p01_car0_B.bidx2 = 121;
  while (p01_car0_B.bidx1 < p01_car0_B.bidx2 - 1) {
    if ((p01_car0_B.bidx1 < 0) && (p01_car0_B.bidx2 < MIN_int32_T
         - p01_car0_B.bidx1)) {
      p01_car0_B.d_m = MIN_int32_T;
    } else if ((p01_car0_B.bidx1 > 0) && (p01_car0_B.bidx2 > MAX_int32_T
                - p01_car0_B.bidx1)) {
      p01_car0_B.d_m = MAX_int32_T;
    } else {
      p01_car0_B.d_m = p01_car0_B.bidx1 + p01_car0_B.bidx2;
    }

    p01_car0_B.pidx = static_cast<int32_T>(std::floor(static_cast<real32_T>
      (p01_car0_B.d_m) / 2.0F));
    p01_car0_B.t_e = p01_car0_B.adivv[p01_car0_B.pidx - 1];
    if (p01_car0_B.x_o >= p01_car0_B.t_e) {
      p01_car0_B.bidx1 = p01_car0_B.pidx;
    } else if (p01_car0_B.x_o < p01_car0_B.t_e) {
      p01_car0_B.bidx2 = p01_car0_B.pidx;
    }
  }

  p01_car0_B.pidx = p01_car0_B.bidx1;
  std::memset(&p01_car0_B.r[0], 0, 242U * sizeof(real32_T));
  for (p01_car0_B.bidx1 = 0; p01_car0_B.bidx1 < 121; p01_car0_B.bidx1++) {
    p01_car0_B.t_e = u[p01_car0_B.bidx1];
    p01_car0_B.x_o = p01_car0_B.t_e - p01_car0_B.lap * p01_car0_B.adivv[120];
    if (p01_car0_B.bidx1 + 1 > 1) {
      if (p01_car0_B.x_o >= p01_car0_B.adivv[p01_car0_B.pidx]) {
        p01_car0_B.pidx++;
      }

      if (p01_car0_B.pidx >= 121) {
        p01_car0_B.lap++;
        p01_car0_B.x_o = p01_car0_B.t_e - p01_car0_B.lap * p01_car0_B.adivv[120];
        p01_car0_B.pidx = 1;
      }
    }

    if (p01_car0_B.pidx > 1073741823) {
      p01_car0_B.d_m = MAX_int32_T;
      p01_car0_B.bidx2 = p01_car0_B.d_m - 1;
    } else if (p01_car0_B.pidx <= -1073741824) {
      p01_car0_B.bidx2 = MIN_int32_T;
    } else {
      p01_car0_B.d_m = p01_car0_B.pidx << 1;
      p01_car0_B.bidx2 = p01_car0_B.d_m - 1;
    }

    for (p01_car0_B.d_m = 0; p01_car0_B.d_m < 4; p01_car0_B.d_m++) {
      p01_car0_B.c_tmp = 240 * p01_car0_B.d_m + p01_car0_B.bidx2;
      p01_car0_B.c_tmp_f = p01_car0_B.d_m << 1;
      p01_car0_B.c[p01_car0_B.c_tmp_f] = p01_car0_B.varargin_3[p01_car0_B.c_tmp
        - 1];
      p01_car0_B.c[p01_car0_B.c_tmp_f + 1] =
        p01_car0_B.varargin_3[p01_car0_B.c_tmp];
    }

    p01_car0_B.dx_h = p01_car0_B.x_o - p01_car0_B.adivv[p01_car0_B.pidx - 1];
    p01_car0_B.t_e = p01_car0_B.c[0];
    p01_car0_B.x_o = p01_car0_B.c[1];
    for (p01_car0_B.d_m = 0; p01_car0_B.d_m < 3; p01_car0_B.d_m++) {
      p01_car0_B.bidx2 = (p01_car0_B.d_m + 1) << 1;
      p01_car0_B.t_e = p01_car0_B.t_e * p01_car0_B.dx_h +
        p01_car0_B.c[p01_car0_B.bidx2];
      p01_car0_B.x_o = p01_car0_B.x_o * p01_car0_B.dx_h +
        p01_car0_B.c[p01_car0_B.bidx2 + 1];
    }

    p01_car0_B.bidx2 = p01_car0_B.bidx1 << 1;
    p01_car0_B.r[p01_car0_B.bidx2 + 1] = p01_car0_B.x_o;
    p01_car0_B.r[p01_car0_B.bidx2] = p01_car0_B.t_e;
    p01_car0_B.ds2_me = 2.0F * p01_car0_B.c[2];
    p01_car0_B.x_o = (3.0F * p01_car0_B.c[0] * p01_car0_B.dx_h +
                      p01_car0_B.ds2_me) * p01_car0_B.dx_h + p01_car0_B.c[4];
    p01_car0_B.rd[p01_car0_B.bidx2] = p01_car0_B.x_o;
    p01_car0_B.rdd[p01_car0_B.bidx2] = 6.0F * p01_car0_B.c[0] * p01_car0_B.dx_h
      + p01_car0_B.ds2_me;
    p01_car0_B.ds2_me = 2.0F * p01_car0_B.c[3];
    p01_car0_B.t_e = (3.0F * p01_car0_B.c[1] * p01_car0_B.dx_h +
                      p01_car0_B.ds2_me) * p01_car0_B.dx_h + p01_car0_B.c[5];
    p01_car0_B.rd[p01_car0_B.bidx2 + 1] = p01_car0_B.t_e;
    p01_car0_B.rdd[p01_car0_B.bidx2 + 1] = 6.0F * p01_car0_B.c[1] *
      p01_car0_B.dx_h + p01_car0_B.ds2_me;
    p01_car0_B.psi[p01_car0_B.bidx1] = p01_car0_rt_atan2f_snf(p01_car0_B.t_e,
      p01_car0_B.x_o);
    p01_car0_B.v[p01_car0_B.bidx1] = std::sqrt(p01_car0_B.x_o * p01_car0_B.x_o +
      p01_car0_B.t_e * p01_car0_B.t_e);
  }

  for (p01_car0_B.bidx1 = 0; p01_car0_B.bidx1 < 121; p01_car0_B.bidx1++) {
    p01_car0_B.pidx = p01_car0_B.bidx1 << 1;
    p01_car0_B.x_o = p01_car0_B.rd[p01_car0_B.pidx];
    p01_car0_B.t_e = p01_car0_B.rd[p01_car0_B.pidx + 1];
    p01_car0_B.ds2_me = p01_car0_B.rdd[p01_car0_B.pidx];
    p01_car0_B.dx_h = p01_car0_B.rdd[p01_car0_B.pidx + 1];
    p01_car0_B.ds2len = p01_car0_B.v[p01_car0_B.bidx1];
    p01_car0_B.lap = (p01_car0_B.x_o * p01_car0_B.ds2_me + p01_car0_B.t_e *
                      p01_car0_B.dx_h) / p01_car0_B.ds2len / p01_car0_B.ds2len;
    p01_car0_B.ds2len *= p01_car0_B.ds2len;
    p01_car0_B.x_o = (p01_car0_B.ds2_me - p01_car0_B.x_o * p01_car0_B.lap) /
      p01_car0_B.ds2len;
    p01_car0_B.t_e = (p01_car0_B.dx_h - p01_car0_B.t_e * p01_car0_B.lap) /
      p01_car0_B.ds2len;
    p01_car0_B.adivv[p01_car0_B.bidx1] = std::sqrt(p01_car0_B.x_o *
      p01_car0_B.x_o + p01_car0_B.t_e * p01_car0_B.t_e);
  }

  if (!std::isnan(p01_car0_B.adivv[0])) {
    p01_car0_B.pidx = 1;
  } else {
    p01_car0_B.pidx = 0;
    p01_car0_B.bidx1 = 2;
    exitg1 = false;
    while ((!exitg1) && (p01_car0_B.bidx1 < 122)) {
      if (!std::isnan(p01_car0_B.adivv[p01_car0_B.bidx1 - 1])) {
        p01_car0_B.pidx = p01_car0_B.bidx1;
        exitg1 = true;
      } else {
        p01_car0_B.bidx1++;
      }
    }
  }

  if (p01_car0_B.pidx == 0) {
    *kappaMax = p01_car0_B.adivv[0];
  } else {
    *kappaMax = p01_car0_B.adivv[p01_car0_B.pidx - 1];
    for (p01_car0_B.bidx1 = p01_car0_B.pidx + 1; p01_car0_B.bidx1 < 122;
         p01_car0_B.bidx1++) {
      p01_car0_B.lap = p01_car0_B.adivv[p01_car0_B.bidx1 - 1];
      if (*kappaMax < p01_car0_B.lap) {
        *kappaMax = p01_car0_B.lap;
      }
    }
  }

  *kappaValid = (*kappaMax <= 5.2217F);
  *gridValid = true;
  p01_car0_B.bidx1 = 0;
  exitg1 = false;
  while ((!exitg1) && (p01_car0_B.bidx1 < 61)) {
    p01_car0_B.pidx = p01_car0_B.bidx1 << 1;
    if (u[p01_car0_B.pidx] > self->xEndValidate) {
      exitg1 = true;
    } else {
      if (selfV == 0.0F) {
        p01_car0_B.t_e = 1.0F;
      } else {
        p01_car0_B.t_e = u[p01_car0_B.pidx] / selfV;
      }

      p01_car0_B.c_x.set_size(1, foreignPoses_t.size(1));
      p01_car0_B.bidx2 = foreignPoses_t.size(1);
      for (p01_car0_B.d_m = 0; p01_car0_B.d_m < p01_car0_B.bidx2; p01_car0_B.d_m
           ++) {
        p01_car0_B.c_x[p01_car0_B.d_m] = (foreignPoses_t[p01_car0_B.d_m] >=
          p01_car0_B.t_e);
      }

      p01_car0_B.d_m = (p01_car0_B.c_x.size(1) >= 1);
      p01_car0_B.bidx2 = 0;
      p01_car0_B.ii_size_idx_1 = p01_car0_B.d_m;
      p01_car0_B.c_tmp = 0;
      exitg2 = false;
      while ((!exitg2) && (p01_car0_B.c_tmp <= p01_car0_B.c_x.size(1) - 1)) {
        if (p01_car0_B.c_x[p01_car0_B.c_tmp]) {
          p01_car0_B.bidx2 = 1;
          p01_car0_B.ii_data = p01_car0_B.c_tmp + 1;
          exitg2 = true;
        } else {
          p01_car0_B.c_tmp++;
        }
      }

      if (p01_car0_B.d_m == 1) {
        if (p01_car0_B.bidx2 == 0) {
          p01_car0_B.ii_size_idx_1 = 0;
        }
      } else {
        p01_car0_B.ii_size_idx_1 = (p01_car0_B.bidx2 >= 1);
      }

      if (p01_car0_B.ii_size_idx_1 - 1 >= 0) {
        p01_car0_B.d_m = 0;
        p01_car0_B.foreignIdx_data = static_cast<uint32_T>(p01_car0_B.ii_data);
      }

      if (p01_car0_B.ii_size_idx_1 - 1 >= 0) {
        p01_car0_B.foreignPose_psi_data = foreignPoses_psi[static_cast<int32_T>
          (p01_car0_B.foreignIdx_data) - 1];
      }

      b_self = self->grid;
      p01_car0_B.bidx2 = b_self->staticGrid.size(0) * b_self->staticGrid.size(1);
      b_self->grid.set_size(b_self->staticGrid.size(0), b_self->staticGrid.size
                            (1));
      for (p01_car0_B.d_m = 0; p01_car0_B.d_m < p01_car0_B.bidx2; p01_car0_B.d_m
           ++) {
        b_self->grid[p01_car0_B.d_m] = b_self->staticGrid[p01_car0_B.d_m];
      }

      if (p01_car0_B.ii_size_idx_1 - 1 >= 0) {
        p01_car0_B.bidx2 = 0;
        p01_car0_B.d_x_data = p01_car0_B.foreignPose_psi_data;
      }

      if (p01_car0_B.ii_size_idx_1 - 1 >= 0) {
        p01_car0_B.bidx2 = 0;
      }

      for (p01_car0_B.d_m = 0; p01_car0_B.d_m < p01_car0_B.ii_size_idx_1;
           p01_car0_B.d_m++) {
        p01_car0_B.bidx2 = 0;
        p01_car0_B.d_x_data = std::cos(p01_car0_B.d_x_data);
      }

      if (p01_car0_B.ii_size_idx_1 - 1 >= 0) {
        p01_car0_B.result_data[0] = p01_car0_B.d_x_data;
      }

      for (p01_car0_B.d_m = 0; p01_car0_B.d_m < p01_car0_B.ii_size_idx_1;
           p01_car0_B.d_m++) {
        p01_car0_B.bidx2 = 0;
        p01_car0_B.foreignPose_psi_data = std::sin
          (p01_car0_B.foreignPose_psi_data);
      }

      if (p01_car0_B.ii_size_idx_1 - 1 >= 0) {
        p01_car0_B.result_data[1] = p01_car0_B.foreignPose_psi_data;
      }

      p01_car0_B.ds2[0] = -p01_car0_B.result_data[1];
      p01_car0_B.ds2[1] = p01_car0_B.result_data[0];
      p01_car0_B.t_e = b_self->P_p_rear_1;
      p01_car0_B.lap = b_self->P_p_c_2 * 0.5F;
      if (p01_car0_B.ii_size_idx_1 - 1 >= 0) {
        p01_car0_B.d_m = static_cast<int32_T>(p01_car0_B.foreignIdx_data) - 1;
        p01_car0_B.bidx2 = 0;
        p01_car0_B.ds1[p01_car0_B.bidx2] = (foreignPoses_s[p01_car0_B.d_m << 1]
          + p01_car0_B.t_e * p01_car0_B.result_data[p01_car0_B.bidx2]) -
          p01_car0_B.lap * p01_car0_B.ds2[0];
        p01_car0_B.bidx2 = 1;
        p01_car0_B.ds1[p01_car0_B.bidx2] = (foreignPoses_s[(p01_car0_B.d_m << 1)
          + 1] + p01_car0_B.t_e * p01_car0_B.result_data[p01_car0_B.bidx2]) -
          p01_car0_B.lap * p01_car0_B.ds2[1];
      }

      p01_car0_B.t_e = b_self->P_p_c_1;
      p01_car0_B.ds1norm_size[0] = 2;
      p01_car0_B.ds1norm_size[1] = p01_car0_B.ii_size_idx_1;
      p01_car0_B.bidx2 = p01_car0_B.ii_size_idx_1 << 1;
      p01_car0_B.c_tmp_f = (p01_car0_B.bidx2 / 4) << 2;
      p01_car0_B.vectorUB_j = p01_car0_B.c_tmp_f - 4;
      for (p01_car0_B.d_m = 0; p01_car0_B.d_m <= p01_car0_B.vectorUB_j;
           p01_car0_B.d_m += 4) {
        tmp = _mm_loadu_ps(&p01_car0_B.result_data[p01_car0_B.d_m]);
        _mm_storeu_ps(&p01_car0_B.ds1norm_data[p01_car0_B.d_m], _mm_mul_ps(tmp,
          _mm_set1_ps(p01_car0_B.t_e)));
      }

      for (p01_car0_B.d_m = p01_car0_B.c_tmp_f; p01_car0_B.d_m <
           p01_car0_B.bidx2; p01_car0_B.d_m++) {
        p01_car0_B.ds1norm_data[p01_car0_B.d_m] =
          p01_car0_B.result_data[p01_car0_B.d_m] * p01_car0_B.t_e;
      }

      p01_car0_B.t_e = b_self->P_p_c_2;
      p01_car0_B.ds2[0] *= p01_car0_B.t_e;
      p01_car0_B.ds2[1] *= p01_car0_B.t_e;
      p01_car0_B.t_e = p01_car0_norm_a(p01_car0_B.ds1norm_data,
        p01_car0_B.ds1norm_size);
      p01_car0_B.bidx2 = p01_car0_B.ii_size_idx_1 << 1;
      p01_car0_B.c_tmp_f = (p01_car0_B.bidx2 / 4) << 2;
      p01_car0_B.vectorUB_j = p01_car0_B.c_tmp_f - 4;
      for (p01_car0_B.d_m = 0; p01_car0_B.d_m <= p01_car0_B.vectorUB_j;
           p01_car0_B.d_m += 4) {
        tmp = _mm_loadu_ps(&p01_car0_B.ds1norm_data[p01_car0_B.d_m]);
        _mm_storeu_ps(&p01_car0_B.ds1norm_data[p01_car0_B.d_m], _mm_div_ps(tmp,
          _mm_set1_ps(p01_car0_B.t_e)));
      }

      for (p01_car0_B.d_m = p01_car0_B.c_tmp_f; p01_car0_B.d_m <
           p01_car0_B.bidx2; p01_car0_B.d_m++) {
        p01_car0_B.ds1norm_data[p01_car0_B.d_m] /= p01_car0_B.t_e;
      }

      p01_car0_B.lap = p01_car0_norm(p01_car0_B.ds2);
      p01_car0_B.ds2[0] /= p01_car0_B.lap;
      p01_car0_B.ds2[1] /= p01_car0_B.lap;
      p01_car0_B.x_o = 0.5F * b_self->ds;
      p01_car0_B.c_tmp = static_cast<int32_T>((p01_car0_B.t_e + p01_car0_B.x_o) /
        p01_car0_B.x_o);
      for (p01_car0_B.d_m = 0; p01_car0_B.d_m < p01_car0_B.c_tmp; p01_car0_B.d_m
           ++) {
        p01_car0_B.dx_h = static_cast<real32_T>(p01_car0_B.d_m) * p01_car0_B.x_o;
        p01_car0_B.ds2_me = 0.5F * b_self->ds;
        p01_car0_B.c_tmp_f = static_cast<int32_T>((p01_car0_B.lap +
          p01_car0_B.ds2_me) / p01_car0_B.ds2_me);
        for (p01_car0_B.bidx2 = 0; p01_car0_B.bidx2 < p01_car0_B.c_tmp_f;
             p01_car0_B.bidx2++) {
          p01_car0_B.ds2len = static_cast<real32_T>(p01_car0_B.bidx2) *
            p01_car0_B.ds2_me;
          p01_car0_B.b_y = b_self->ds;
          if (p01_car0_B.ii_size_idx_1 - 1 >= 0) {
            p01_car0_B.vectorUB_j = 0;
            p01_car0_B.t_e = std::round(((p01_car0_B.dx_h *
              p01_car0_B.ds1norm_data[p01_car0_B.vectorUB_j] +
              p01_car0_B.ds1[p01_car0_B.vectorUB_j]) + p01_car0_B.ds2len *
              p01_car0_B.ds2[0]) / p01_car0_B.b_y + 0.5F);
            if (p01_car0_B.t_e < 2.14748365E+9F) {
              if (p01_car0_B.t_e >= -2.14748365E+9F) {
                p01_car0_B.b_q_data[p01_car0_B.vectorUB_j] = static_cast<int32_T>
                  (p01_car0_B.t_e);
              } else {
                p01_car0_B.b_q_data[p01_car0_B.vectorUB_j] = MIN_int32_T;
              }
            } else {
              p01_car0_B.b_q_data[p01_car0_B.vectorUB_j] = MAX_int32_T;
            }

            p01_car0_B.vectorUB_j = 1;
            p01_car0_B.t_e = std::round(((p01_car0_B.dx_h *
              p01_car0_B.ds1norm_data[p01_car0_B.vectorUB_j] +
              p01_car0_B.ds1[p01_car0_B.vectorUB_j]) + p01_car0_B.ds2len *
              p01_car0_B.ds2[1]) / p01_car0_B.b_y + 0.5F);
            if (p01_car0_B.t_e < 2.14748365E+9F) {
              if (p01_car0_B.t_e >= -2.14748365E+9F) {
                p01_car0_B.b_q_data[p01_car0_B.vectorUB_j] = static_cast<int32_T>
                  (p01_car0_B.t_e);
              } else {
                p01_car0_B.b_q_data[p01_car0_B.vectorUB_j] = MIN_int32_T;
              }
            } else {
              p01_car0_B.b_q_data[p01_car0_B.vectorUB_j] = MAX_int32_T;
            }
          }

          if ((p01_car0_B.b_q_data[0] >= 1) && (static_cast<real_T>
               (p01_car0_B.b_q_data[0]) <= b_self->sizeQ[0]) &&
              (p01_car0_B.b_q_data[1] >= 1) && (static_cast<real_T>
               (p01_car0_B.b_q_data[1]) <= b_self->sizeQ[1])) {
            b_self->grid[(p01_car0_B.b_q_data[1] + b_self->grid.size(0) *
                          (p01_car0_B.b_q_data[0] - 1)) - 1] = 1U;
          }
        }
      }

      b_self = self->grid;
      p01_car0_B.t_e = std::cos(p01_car0_B.psi[p01_car0_B.pidx]);
      p01_car0_B.b_y = std::sin(p01_car0_B.psi[p01_car0_B.pidx]);
      p01_car0_B.x_o = b_self->P_p_rear_1;
      p01_car0_B.b_a_l = b_self->P_p_c_2 * 0.5F;
      p01_car0_B.c_a_h = b_self->P_p_c_1;
      p01_car0_B.ds2len = b_self->P_p_c_2;
      p01_car0_B.pidx <<= 1;
      p01_car0_B.lap = (p01_car0_B.x_o * p01_car0_B.t_e +
                        p01_car0_B.r[p01_car0_B.pidx]) - p01_car0_B.b_a_l *
        -p01_car0_B.b_y;
      p01_car0_B.dx_h = p01_car0_B.c_a_h * p01_car0_B.t_e;
      p01_car0_B.ds1[0] = p01_car0_B.dx_h;
      p01_car0_B.ds2_me = p01_car0_B.ds2len * -p01_car0_B.b_y;
      p01_car0_B.ds2[0] = p01_car0_B.ds2_me;
      p01_car0_B.x_o = (p01_car0_B.r[p01_car0_B.pidx + 1] + p01_car0_B.x_o *
                        p01_car0_B.b_y) - p01_car0_B.b_a_l * p01_car0_B.t_e;
      p01_car0_B.b_y *= p01_car0_B.c_a_h;
      p01_car0_B.ds1[1] = p01_car0_B.b_y;
      p01_car0_B.c_a_h = p01_car0_B.ds2len * p01_car0_B.t_e;
      p01_car0_B.ds2[1] = p01_car0_B.c_a_h;
      p01_car0_B.t_e = p01_car0_norm(p01_car0_B.ds1);
      p01_car0_B.ds2len = p01_car0_norm(p01_car0_B.ds2);
      p01_car0_B.ds1[0] = p01_car0_B.dx_h / p01_car0_B.t_e;
      p01_car0_B.ds2[0] = p01_car0_B.ds2_me / p01_car0_B.ds2len;
      p01_car0_B.ds1[1] = p01_car0_B.b_y / p01_car0_B.t_e;
      p01_car0_B.ds2[1] = p01_car0_B.c_a_h / p01_car0_B.ds2len;
      p01_car0_B.b_c = true;
      p01_car0_B.dx_h = 0.5F * b_self->ds;
      p01_car0_B.bidx2 = static_cast<int32_T>((p01_car0_B.t_e + p01_car0_B.dx_h)
        / p01_car0_B.dx_h);
      for (p01_car0_B.pidx = 0; p01_car0_B.pidx < p01_car0_B.bidx2;
           p01_car0_B.pidx++) {
        p01_car0_B.ds2_me = static_cast<real32_T>(p01_car0_B.pidx) *
          p01_car0_B.dx_h;
        p01_car0_B.b_y = 0.5F * b_self->ds;
        p01_car0_B.c_tmp = static_cast<int32_T>((p01_car0_B.ds2len +
          p01_car0_B.b_y) / p01_car0_B.b_y);
        for (p01_car0_B.d_m = 0; p01_car0_B.d_m < p01_car0_B.c_tmp;
             p01_car0_B.d_m++) {
          p01_car0_B.c_a_h = static_cast<real32_T>(p01_car0_B.d_m) *
            p01_car0_B.b_y;
          p01_car0_B.b_a_l = b_self->ds;
          p01_car0_B.t_e = std::round(((p01_car0_B.ds2_me * p01_car0_B.ds1[0] +
            p01_car0_B.lap) + p01_car0_B.c_a_h * p01_car0_B.ds2[0]) /
            p01_car0_B.b_a_l + 0.5F);
          if (p01_car0_B.t_e < 2.14748365E+9F) {
            if (p01_car0_B.t_e >= -2.14748365E+9F) {
              p01_car0_B.c_tmp_f = static_cast<int32_T>(p01_car0_B.t_e);
            } else {
              p01_car0_B.c_tmp_f = MIN_int32_T;
            }
          } else {
            p01_car0_B.c_tmp_f = MAX_int32_T;
          }

          p01_car0_B.t_e = std::round(((p01_car0_B.ds2_me * p01_car0_B.ds1[1] +
            p01_car0_B.x_o) + p01_car0_B.c_a_h * p01_car0_B.ds2[1]) /
            p01_car0_B.b_a_l + 0.5F);
          if (p01_car0_B.t_e < 2.14748365E+9F) {
            if (p01_car0_B.t_e >= -2.14748365E+9F) {
              p01_car0_B.vectorUB_j = static_cast<int32_T>(p01_car0_B.t_e);
            } else {
              p01_car0_B.vectorUB_j = MIN_int32_T;
            }
          } else {
            p01_car0_B.vectorUB_j = MAX_int32_T;
          }

          p01_car0_B.j = false;
          if ((p01_car0_B.c_tmp_f >= 1) && (static_cast<uint32_T>
               (p01_car0_B.c_tmp_f) <= b_self->sizeQ[0]) &&
              (p01_car0_B.vectorUB_j >= 1) && (static_cast<uint32_T>
               (p01_car0_B.vectorUB_j) <= b_self->sizeQ[1])) {
            p01_car0_B.j = (b_self->grid[((p01_car0_B.c_tmp_f - 1) *
              b_self->grid.size(0) + p01_car0_B.vectorUB_j) - 1] == 0);
          }

          p01_car0_B.b_c = (p01_car0_B.b_c && p01_car0_B.j);
        }
      }

      *gridValid = ((*gridValid) && p01_car0_B.b_c);
      p01_car0_B.bidx1++;
    }
  }
}

// Function for MATLAB Function: '<S6>/Local Planner'
real32_T p01_car0::p01_ca_mbc_spline_get_nearest_m(const real32_T splinepoints
  [363], const real32_T ppcoefs[960], const real32_T s[2])
{
  real32_T x;
  boolean_T exitg1;
  p01_car0_B.dmin_a = (rtInfF);
  p01_car0_B.imin1_d = -1;
  p01_car0_B.x12_p = s[0];
  p01_car0_B.dx_m = s[1];
  for (p01_car0_B.imin2 = 0; p01_car0_B.imin2 < 121; p01_car0_B.imin2++) {
    p01_car0_B.b_dx_l = splinepoints[3 * p01_car0_B.imin2 + 1] -
      p01_car0_B.x12_p;
    p01_car0_B.b_a_n = splinepoints[3 * p01_car0_B.imin2 + 2] - p01_car0_B.dx_m;
    p01_car0_B.b_dx_l = p01_car0_B.b_dx_l * p01_car0_B.b_dx_l + p01_car0_B.b_a_n
      * p01_car0_B.b_a_n;
    p01_car0_B.d_a[p01_car0_B.imin2] = p01_car0_B.b_dx_l;
    if (p01_car0_B.b_dx_l < p01_car0_B.dmin_a) {
      p01_car0_B.dmin_a = p01_car0_B.b_dx_l;
      p01_car0_B.imin1_d = p01_car0_B.imin2;
    }
  }

  if (p01_car0_B.imin1_d < 1) {
    p01_car0_B.imin2 = p01_car0_B.imin1_d + 1;
  } else if (p01_car0_B.imin1_d + 2 > 121) {
    p01_car0_B.imin2 = p01_car0_B.imin1_d;
    p01_car0_B.imin1_d--;
  } else if (p01_car0_B.d_a[p01_car0_B.imin1_d - 1] <
             p01_car0_B.d_a[p01_car0_B.imin1_d + 1]) {
    p01_car0_B.imin2 = p01_car0_B.imin1_d;
    p01_car0_B.imin1_d--;
  } else {
    p01_car0_B.imin2 = p01_car0_B.imin1_d + 1;
  }

  p01_car0_B.dmin_a = splinepoints[3 * p01_car0_B.imin1_d];
  p01_car0_B.x12_p = splinepoints[3 * p01_car0_B.imin2] - p01_car0_B.dmin_a;
  p01_car0_B.dx_m = splinepoints[3 * p01_car0_B.imin1_d + 1];
  p01_car0_B.b_dx_l = splinepoints[3 * p01_car0_B.imin2 + 1] - p01_car0_B.dx_m;
  p01_car0_B.b_a_n = (s[0] - p01_car0_B.dx_m) * p01_car0_B.b_dx_l;
  p01_car0_B.d12_p = p01_car0_B.b_dx_l * p01_car0_B.b_dx_l;
  p01_car0_B.dx_m = splinepoints[3 * p01_car0_B.imin1_d + 2];
  p01_car0_B.b_dx_l = splinepoints[3 * p01_car0_B.imin2 + 2] - p01_car0_B.dx_m;
  p01_car0_B.dx_m = ((s[1] - p01_car0_B.dx_m) * p01_car0_B.b_dx_l +
                     p01_car0_B.b_a_n) * p01_car0_B.x12_p / (p01_car0_B.b_dx_l *
    p01_car0_B.b_dx_l + p01_car0_B.d12_p);
  if (p01_car0_B.dx_m < 0.0F) {
    p01_car0_B.dx_m -= p01_car0_B.dx_m;
  } else if (p01_car0_B.dx_m > p01_car0_B.x12_p) {
    p01_car0_B.dx_m = p01_car0_B.x12_p;
  }

  p01_car0_B.dx_m += p01_car0_B.dmin_a;
  x = p01_car0_B.dx_m;
  p01_car0_B.imin2 = 0;
  exitg1 = false;
  while ((!exitg1) && (p01_car0_B.imin2 < 3)) {
    p01_car0_B.b_j = (p01_car0_B.imin1_d + 1) << 1;
    for (p01_car0_B.d12_idx_0_tmp = 0; p01_car0_B.d12_idx_0_tmp < 4;
         p01_car0_B.d12_idx_0_tmp++) {
      p01_car0_B.c_tmp_i = 240 * p01_car0_B.d12_idx_0_tmp + p01_car0_B.b_j;
      p01_car0_B.c_tmp_h = p01_car0_B.d12_idx_0_tmp << 1;
      p01_car0_B.c_h[p01_car0_B.c_tmp_h] = ppcoefs[p01_car0_B.c_tmp_i - 2];
      p01_car0_B.c_h[p01_car0_B.c_tmp_h + 1] = ppcoefs[p01_car0_B.c_tmp_i - 1];
    }

    p01_car0_B.b_dx_l = (x - 0.0F * splinepoints[360]) - p01_car0_B.dmin_a;
    p01_car0_B.d12_idx_0_p = p01_car0_B.c_h[0];
    p01_car0_B.d12_idx_1_f = p01_car0_B.c_h[1];
    for (p01_car0_B.b_j = 0; p01_car0_B.b_j < 3; p01_car0_B.b_j++) {
      p01_car0_B.d12_idx_0_tmp = (p01_car0_B.b_j + 1) << 1;
      p01_car0_B.d12_idx_0_p = p01_car0_B.d12_idx_0_p * p01_car0_B.b_dx_l +
        p01_car0_B.c_h[p01_car0_B.d12_idx_0_tmp];
      p01_car0_B.d12_idx_1_f = p01_car0_B.c_h[p01_car0_B.d12_idx_0_tmp + 1] +
        p01_car0_B.d12_idx_1_f * p01_car0_B.b_dx_l;
    }

    p01_car0_B.b_a_n = 2.0F * p01_car0_B.c_h[2];
    p01_car0_B.d12_p = (3.0F * p01_car0_B.c_h[0] * p01_car0_B.b_dx_l +
                        p01_car0_B.b_a_n) * p01_car0_B.b_dx_l + p01_car0_B.c_h[4];
    p01_car0_B.ddd_o = 6.0F * p01_car0_B.c_h[0] * p01_car0_B.b_dx_l +
      p01_car0_B.b_a_n;
    p01_car0_B.b_a_n = 2.0F * p01_car0_B.c_h[3];
    p01_car0_B.d12_idx_1_f = s[1] - p01_car0_B.d12_idx_1_f;
    p01_car0_B.d12_idx_0_p = s[0] - p01_car0_B.d12_idx_0_p;
    p01_car0_B.ddd_o = ((1.0F - p01_car0_B.d12_idx_0_p * p01_car0_B.ddd_o) -
                        (6.0F * p01_car0_B.c_h[1] * p01_car0_B.b_dx_l +
                         p01_car0_B.b_a_n) * p01_car0_B.d12_idx_1_f) * 2.0F;
    if (std::abs(p01_car0_B.ddd_o) < 0.001) {
      exitg1 = true;
    } else {
      p01_car0_B.b_dx_l = -((((3.0F * p01_car0_B.c_h[1] * p01_car0_B.b_dx_l +
        p01_car0_B.b_a_n) * p01_car0_B.b_dx_l + p01_car0_B.c_h[5]) *
        p01_car0_B.d12_idx_1_f + p01_car0_B.d12_idx_0_p * p01_car0_B.d12_p) *
                            -2.0F) / p01_car0_B.ddd_o;
      x += p01_car0_B.b_dx_l;
      if (std::abs(p01_car0_B.b_dx_l) < 0.001) {
        exitg1 = true;
      } else {
        p01_car0_B.imin2++;
      }
    }
  }

  if (x < p01_car0_B.dmin_a) {
    x = p01_car0_B.dx_m;
  } else if (x > p01_car0_B.dmin_a + p01_car0_B.x12_p) {
    x = p01_car0_B.dx_m;
  }

  return x;
}

// Function for MATLAB Function: '<S6>/Local Planner'
void p01_car0::p01_car0_mbc_ppval_f(uint32_T varargin_1, const real32_T
  varargin_2[200], const real32_T varargin_3[1600], const real32_T varargin_4
  [121], real32_T y[242])
{
  p01_car0_B.lap_oc = 0.0F;
  p01_car0_B.f6 = varargin_2[static_cast<int32_T>(varargin_1) - 1];
  if (varargin_4[0] > p01_car0_B.f6) {
    p01_car0_B.lap_oc = 1.0F;
  }

  p01_car0_B.dx_cu = varargin_4[0] - p01_car0_B.f6 * p01_car0_B.lap_oc;
  p01_car0_B.bidx1_l = 1;
  p01_car0_B.u4 = varargin_1;
  if (varargin_1 > 2147483647U) {
    p01_car0_B.u4 = 2147483647U;
  }

  p01_car0_B.bidx2_c = static_cast<int32_T>(p01_car0_B.u4);
  while (p01_car0_B.bidx1_l < p01_car0_B.bidx2_c - 1) {
    if ((p01_car0_B.bidx1_l < 0) && (p01_car0_B.bidx2_c < MIN_int32_T
         - p01_car0_B.bidx1_l)) {
      p01_car0_B.b_nc = MIN_int32_T;
    } else if ((p01_car0_B.bidx1_l > 0) && (p01_car0_B.bidx2_c > MAX_int32_T
                - p01_car0_B.bidx1_l)) {
      p01_car0_B.b_nc = MAX_int32_T;
    } else {
      p01_car0_B.b_nc = p01_car0_B.bidx1_l + p01_car0_B.bidx2_c;
    }

    p01_car0_B.pidx_n = static_cast<int32_T>(std::floor(static_cast<real32_T>
      (p01_car0_B.b_nc) / 2.0F));
    p01_car0_B.x_m = varargin_2[p01_car0_B.pidx_n - 1];
    if (p01_car0_B.dx_cu >= p01_car0_B.x_m) {
      p01_car0_B.bidx1_l = p01_car0_B.pidx_n;
    } else if (p01_car0_B.dx_cu < p01_car0_B.x_m) {
      p01_car0_B.bidx2_c = p01_car0_B.pidx_n;
    }
  }

  p01_car0_B.pidx_n = p01_car0_B.bidx1_l;
  std::memset(&y[0], 0, 242U * sizeof(real32_T));
  for (p01_car0_B.bidx1_l = 0; p01_car0_B.bidx1_l < 121; p01_car0_B.bidx1_l++) {
    p01_car0_B.dx_cu = varargin_4[p01_car0_B.bidx1_l];
    p01_car0_B.x_m = p01_car0_B.dx_cu - p01_car0_B.f6 * p01_car0_B.lap_oc;
    if (p01_car0_B.bidx1_l + 1 > 1) {
      if (p01_car0_B.x_m >= varargin_2[p01_car0_B.pidx_n]) {
        p01_car0_B.pidx_n++;
      }

      p01_car0_B.u4 = varargin_1;
      if (varargin_1 > 2147483647U) {
        p01_car0_B.u4 = 2147483647U;
      }

      if (p01_car0_B.pidx_n >= static_cast<int32_T>(p01_car0_B.u4)) {
        p01_car0_B.lap_oc++;
        p01_car0_B.x_m = p01_car0_B.dx_cu - p01_car0_B.f6 * p01_car0_B.lap_oc;
        p01_car0_B.pidx_n = 1;
      }
    }

    if (p01_car0_B.pidx_n > 1073741823) {
      p01_car0_B.b_nc = MAX_int32_T;
      p01_car0_B.bidx2_c = p01_car0_B.b_nc - 1;
    } else if (p01_car0_B.pidx_n <= -1073741824) {
      p01_car0_B.bidx2_c = MIN_int32_T;
    } else {
      p01_car0_B.b_nc = p01_car0_B.pidx_n << 1;
      p01_car0_B.bidx2_c = p01_car0_B.b_nc - 1;
    }

    for (p01_car0_B.b_nc = 0; p01_car0_B.b_nc < 4; p01_car0_B.b_nc++) {
      p01_car0_B.c_tmp_p = 400 * p01_car0_B.b_nc + p01_car0_B.bidx2_c;
      p01_car0_B.c_tmp_d = p01_car0_B.b_nc << 1;
      p01_car0_B.c_c0[p01_car0_B.c_tmp_d] = varargin_3[p01_car0_B.c_tmp_p - 1];
      p01_car0_B.c_c0[p01_car0_B.c_tmp_d + 1] = varargin_3[p01_car0_B.c_tmp_p];
    }

    p01_car0_B.dx_cu = p01_car0_B.x_m - varargin_2[p01_car0_B.pidx_n - 1];
    p01_car0_B.x_m = p01_car0_B.c_c0[0];
    p01_car0_B.y_f = p01_car0_B.c_c0[1];
    for (p01_car0_B.b_nc = 0; p01_car0_B.b_nc < 3; p01_car0_B.b_nc++) {
      p01_car0_B.bidx2_c = (p01_car0_B.b_nc + 1) << 1;
      p01_car0_B.x_m = p01_car0_B.x_m * p01_car0_B.dx_cu +
        p01_car0_B.c_c0[p01_car0_B.bidx2_c];
      p01_car0_B.y_f = p01_car0_B.y_f * p01_car0_B.dx_cu +
        p01_car0_B.c_c0[p01_car0_B.bidx2_c + 1];
    }

    p01_car0_B.bidx2_c = p01_car0_B.bidx1_l << 1;
    y[p01_car0_B.bidx2_c + 1] = p01_car0_B.y_f;
    y[p01_car0_B.bidx2_c] = p01_car0_B.x_m;
  }
}

// Function for MATLAB Function: '<S6>/Local Planner'
void p01_car0::p01_car0_spline(const real32_T y[242], real32_T output_breaks[121],
  real32_T output_coefs[960])
{
  static const real32_T b[121]{ 0.0F, 0.05F, 0.1F, 0.15F, 0.2F, 0.25F, 0.3F,
    0.35F, 0.4F, 0.45F, 0.5F, 0.55F, 0.6F, 0.65F, 0.7F, 0.75F, 0.8F, 0.85F, 0.9F,
    0.95F, 1.0F, 1.05F, 1.1F, 1.15F, 1.2F, 1.25F, 1.3F, 1.35F, 1.4F, 1.45F, 1.5F,
    1.55F, 1.6F, 1.65F, 1.7F, 1.75F, 1.8F, 1.85F, 1.9F, 1.95F, 2.0F, 2.05F, 2.1F,
    2.15F, 2.2F, 2.25F, 2.3F, 2.35F, 2.4F, 2.45F, 2.5F, 2.55F, 2.6F, 2.65F, 2.7F,
    2.75F, 2.8F, 2.85F, 2.9F, 2.95F, 3.0F, 3.05F, 3.1F, 3.15F, 3.2F, 3.25F, 3.3F,
    3.35F, 3.4F, 3.45F, 3.5F, 3.55F, 3.6F, 3.65F, 3.7F, 3.75F, 3.8F, 3.85F, 3.9F,
    3.95F, 4.0F, 4.05F, 4.1F, 4.15F, 4.2F, 4.25F, 4.3F, 4.35F, 4.4F, 4.45F, 4.5F,
    4.55F, 4.6F, 4.65F, 4.7F, 4.75F, 4.8F, 4.85F, 4.9F, 4.95F, 5.0F, 5.05F, 5.1F,
    5.15F, 5.2F, 5.25F, 5.3F, 5.35F, 5.4F, 5.45F, 5.5F, 5.55F, 5.6F, 5.65F, 5.7F,
    5.75F, 5.8F, 5.85F, 5.9F, 5.95F, 6.0F };

  for (p01_car0_B.pg = 0; p01_car0_B.pg < 120; p01_car0_B.pg++) {
    p01_car0_B.r_p = b[p01_car0_B.pg + 1] - b[p01_car0_B.pg];
    p01_car0_B.dx[p01_car0_B.pg] = p01_car0_B.r_p;
    p01_car0_B.dpg = p01_car0_B.pg << 1;
    p01_car0_B.pgp1 = (p01_car0_B.pg + 1) << 1;
    p01_car0_B.dvdf[p01_car0_B.dpg] = (y[p01_car0_B.pgp1] - y[p01_car0_B.dpg]) /
      p01_car0_B.r_p;
    p01_car0_B.dvdf[p01_car0_B.dpg + 1] = (y[p01_car0_B.pgp1 + 1] -
      y[p01_car0_B.dpg + 1]) / p01_car0_B.r_p;
  }

  p01_car0_B.r_p = (p01_car0_B.dx[0] + 0.2F) * p01_car0_B.dx[1];
  p01_car0_B.s_tmp = p01_car0_B.dx[0] * p01_car0_B.dx[0];
  p01_car0_B.s_d[0] = (p01_car0_B.r_p * p01_car0_B.dvdf[0] + p01_car0_B.s_tmp *
                       p01_car0_B.dvdf[2]) / 0.1F;
  p01_car0_B.s_d[1] = (p01_car0_B.r_p * p01_car0_B.dvdf[1] + p01_car0_B.s_tmp *
                       p01_car0_B.dvdf[3]) / 0.1F;
  p01_car0_B.r_p = (p01_car0_B.dx[119] + 0.199999809F) * p01_car0_B.dx[118];
  p01_car0_B.s_tmp = p01_car0_B.dx[119] * p01_car0_B.dx[119];
  p01_car0_B.s_d[240] = (p01_car0_B.r_p * p01_car0_B.dvdf[238] +
    p01_car0_B.s_tmp * p01_car0_B.dvdf[236]) / 0.0999999046F;
  p01_car0_B.s_d[241] = (p01_car0_B.r_p * p01_car0_B.dvdf[239] +
    p01_car0_B.s_tmp * p01_car0_B.dvdf[237]) / 0.0999999046F;
  p01_car0_B.md[0] = p01_car0_B.dx[1];
  p01_car0_B.md[120] = p01_car0_B.dx[118];
  for (p01_car0_B.dpg = 0; p01_car0_B.dpg < 119; p01_car0_B.dpg++) {
    p01_car0_B.pg = (p01_car0_B.dpg + 1) << 1;
    p01_car0_B.pgp1 = p01_car0_B.dpg << 1;
    p01_car0_B.r_p = p01_car0_B.dx[p01_car0_B.dpg + 1];
    p01_car0_B.s_tmp = p01_car0_B.dx[p01_car0_B.dpg];
    p01_car0_B.s_d[p01_car0_B.pg] = (p01_car0_B.r_p *
      p01_car0_B.dvdf[p01_car0_B.pgp1] + p01_car0_B.s_tmp *
      p01_car0_B.dvdf[p01_car0_B.pg]) * 3.0F;
    p01_car0_B.s_d[p01_car0_B.pg + 1] = (p01_car0_B.dvdf[p01_car0_B.pgp1 + 1] *
      p01_car0_B.r_p + p01_car0_B.dvdf[p01_car0_B.pg + 1] * p01_car0_B.s_tmp) *
      3.0F;
    p01_car0_B.md[p01_car0_B.dpg + 1] = (p01_car0_B.r_p + p01_car0_B.s_tmp) *
      2.0F;
  }

  p01_car0_B.r_p = p01_car0_B.dx[1] / p01_car0_B.md[0];
  p01_car0_B.md[1] -= p01_car0_B.r_p * 0.1F;
  p01_car0_B.s_d[2] -= p01_car0_B.r_p * p01_car0_B.s_d[0];
  p01_car0_B.s_d[3] -= p01_car0_B.r_p * p01_car0_B.s_d[1];
  for (p01_car0_B.dpg = 0; p01_car0_B.dpg < 118; p01_car0_B.dpg++) {
    p01_car0_B.r_p = p01_car0_B.dx[p01_car0_B.dpg + 2] /
      p01_car0_B.md[p01_car0_B.dpg + 1];
    p01_car0_B.md[p01_car0_B.dpg + 2] -= p01_car0_B.r_p *
      p01_car0_B.dx[p01_car0_B.dpg];
    p01_car0_B.pg = (p01_car0_B.dpg + 2) << 1;
    p01_car0_B.pgp1 = (p01_car0_B.dpg + 1) << 1;
    p01_car0_B.s_d[p01_car0_B.pg] -= p01_car0_B.r_p *
      p01_car0_B.s_d[p01_car0_B.pgp1];
    p01_car0_B.s_d[p01_car0_B.pg + 1] -= p01_car0_B.s_d[p01_car0_B.pgp1 + 1] *
      p01_car0_B.r_p;
  }

  p01_car0_B.r_p = 0.0999999046F / p01_car0_B.md[119];
  p01_car0_B.md[120] -= p01_car0_B.r_p * p01_car0_B.dx[118];
  p01_car0_B.s_d[240] = (p01_car0_B.s_d[240] - p01_car0_B.r_p * p01_car0_B.s_d
    [238]) / p01_car0_B.md[120];
  p01_car0_B.s_d[241] = (p01_car0_B.s_d[241] - p01_car0_B.r_p * p01_car0_B.s_d
    [239]) / p01_car0_B.md[120];
  for (p01_car0_B.dpg = 118; p01_car0_B.dpg >= 0; p01_car0_B.dpg--) {
    p01_car0_B.pg = (p01_car0_B.dpg + 1) << 1;
    p01_car0_B.pgp1 = (p01_car0_B.dpg + 2) << 1;
    p01_car0_B.r_p = p01_car0_B.dx[p01_car0_B.dpg];
    p01_car0_B.s_tmp = p01_car0_B.md[p01_car0_B.dpg + 1];
    p01_car0_B.s_d[p01_car0_B.pg] = (p01_car0_B.s_d[p01_car0_B.pg] -
      p01_car0_B.r_p * p01_car0_B.s_d[p01_car0_B.pgp1]) / p01_car0_B.s_tmp;
    p01_car0_B.s_d[p01_car0_B.pg + 1] = (p01_car0_B.s_d[p01_car0_B.pg + 1] -
      p01_car0_B.s_d[p01_car0_B.pgp1 + 1] * p01_car0_B.r_p) / p01_car0_B.s_tmp;
  }

  p01_car0_B.s_d[0] = (p01_car0_B.s_d[0] - 0.1F * p01_car0_B.s_d[2]) /
    p01_car0_B.md[0];
  p01_car0_B.s_d[1] = (p01_car0_B.s_d[1] - 0.1F * p01_car0_B.s_d[3]) /
    p01_car0_B.md[0];
  std::memcpy(&output_breaks[0], &b[0], 121U * sizeof(real32_T));
  for (p01_car0_B.pg = 0; p01_car0_B.pg < 120; p01_car0_B.pg++) {
    p01_car0_B.r_p = p01_car0_B.dx[p01_car0_B.pg];
    p01_car0_B.pgp1 = p01_car0_B.pg << 1;
    p01_car0_B.divdifij = p01_car0_B.dvdf[p01_car0_B.pgp1];
    p01_car0_B.s_tmp = p01_car0_B.s_d[p01_car0_B.pgp1];
    p01_car0_B.dzzdx = (p01_car0_B.divdifij - p01_car0_B.s_tmp) / p01_car0_B.r_p;
    p01_car0_B.divdifij = (p01_car0_B.s_d[p01_car0_B.pgp1 + 2] -
      p01_car0_B.divdifij) / p01_car0_B.r_p;
    output_coefs[p01_car0_B.pgp1] = (p01_car0_B.divdifij - p01_car0_B.dzzdx) /
      p01_car0_B.r_p;
    output_coefs[p01_car0_B.pgp1 + 240] = 2.0F * p01_car0_B.dzzdx -
      p01_car0_B.divdifij;
    output_coefs[p01_car0_B.pgp1 + 480] = p01_car0_B.s_tmp;
    output_coefs[p01_car0_B.pgp1 + 720] = y[p01_car0_B.pgp1];
    p01_car0_B.divdifij = p01_car0_B.dvdf[p01_car0_B.pgp1 + 1];
    p01_car0_B.s_tmp = p01_car0_B.s_d[p01_car0_B.pgp1 + 1];
    p01_car0_B.dzzdx = (p01_car0_B.divdifij - p01_car0_B.s_tmp) / p01_car0_B.r_p;
    p01_car0_B.divdifij = (p01_car0_B.s_d[p01_car0_B.pgp1 + 3] -
      p01_car0_B.divdifij) / p01_car0_B.r_p;
    output_coefs[p01_car0_B.pgp1 + 1] = (p01_car0_B.divdifij - p01_car0_B.dzzdx)
      / p01_car0_B.r_p;
    output_coefs[p01_car0_B.pgp1 + 241] = 2.0F * p01_car0_B.dzzdx -
      p01_car0_B.divdifij;
    output_coefs[p01_car0_B.pgp1 + 481] = p01_car0_B.s_tmp;
    output_coefs[p01_car0_B.pgp1 + 721] = y[p01_car0_B.pgp1 + 1];
  }
}

// Function for MATLAB Function: '<S6>/Local Planner'
void p01_car0::p01_car0_mbc_ppval_fz(uint32_T varargin_1, const real32_T
  varargin_2[200], const real32_T varargin_3[1600], real32_T varargin_4,
  real32_T y[2], real32_T yd[2], real32_T ydd[2])
{
  p01_car0_B.lap_c = 0;
  p01_car0_B.dx_pc = varargin_2[static_cast<int32_T>(varargin_1) - 1];
  if (varargin_4 > p01_car0_B.dx_pc) {
    p01_car0_B.lap_c = 1;
  }

  p01_car0_B.x_tmp = varargin_4 - p01_car0_B.dx_pc * static_cast<real32_T>
    (p01_car0_B.lap_c);
  p01_car0_B.lap_c = 1;
  p01_car0_B.u5 = varargin_1;
  if (varargin_1 > 2147483647U) {
    p01_car0_B.u5 = 2147483647U;
  }

  p01_car0_B.bidx2_p = static_cast<int32_T>(p01_car0_B.u5);
  while (p01_car0_B.lap_c < p01_car0_B.bidx2_p - 1) {
    if ((p01_car0_B.lap_c < 0) && (p01_car0_B.bidx2_p < MIN_int32_T
         - p01_car0_B.lap_c)) {
      p01_car0_B.pidx_pw = MIN_int32_T;
    } else if ((p01_car0_B.lap_c > 0) && (p01_car0_B.bidx2_p > MAX_int32_T
                - p01_car0_B.lap_c)) {
      p01_car0_B.pidx_pw = MAX_int32_T;
    } else {
      p01_car0_B.pidx_pw = p01_car0_B.lap_c + p01_car0_B.bidx2_p;
    }

    p01_car0_B.pidx_pw = static_cast<int32_T>(std::floor(static_cast<real32_T>
      (p01_car0_B.pidx_pw) / 2.0F));
    p01_car0_B.dx_pc = varargin_2[p01_car0_B.pidx_pw - 1];
    if (p01_car0_B.x_tmp >= p01_car0_B.dx_pc) {
      p01_car0_B.lap_c = p01_car0_B.pidx_pw;
    } else if (p01_car0_B.x_tmp < p01_car0_B.dx_pc) {
      p01_car0_B.bidx2_p = p01_car0_B.pidx_pw;
    }
  }

  if (p01_car0_B.lap_c > 1073741823) {
    p01_car0_B.pidx_pw = MAX_int32_T;
    p01_car0_B.bidx2_p = p01_car0_B.pidx_pw - 1;
  } else if (p01_car0_B.lap_c <= -1073741824) {
    p01_car0_B.bidx2_p = MIN_int32_T;
  } else {
    p01_car0_B.pidx_pw = p01_car0_B.lap_c << 1;
    p01_car0_B.bidx2_p = p01_car0_B.pidx_pw - 1;
  }

  for (p01_car0_B.pidx_pw = 0; p01_car0_B.pidx_pw < 4; p01_car0_B.pidx_pw++) {
    p01_car0_B.c_tmp_a = 400 * p01_car0_B.pidx_pw + p01_car0_B.bidx2_p;
    p01_car0_B.c_tmp_ow = p01_car0_B.pidx_pw << 1;
    p01_car0_B.c_ct[p01_car0_B.c_tmp_ow] = varargin_3[p01_car0_B.c_tmp_a - 1];
    p01_car0_B.c_ct[p01_car0_B.c_tmp_ow + 1] = varargin_3[p01_car0_B.c_tmp_a];
  }

  p01_car0_B.dx_pc = p01_car0_B.x_tmp - varargin_2[p01_car0_B.lap_c - 1];
  p01_car0_B.x_tmp = p01_car0_B.c_ct[0];
  p01_car0_B.y_b = p01_car0_B.c_ct[1];
  for (p01_car0_B.lap_c = 0; p01_car0_B.lap_c < 3; p01_car0_B.lap_c++) {
    p01_car0_B.pidx_pw = (p01_car0_B.lap_c + 1) << 1;
    p01_car0_B.x_tmp = p01_car0_B.x_tmp * p01_car0_B.dx_pc +
      p01_car0_B.c_ct[p01_car0_B.pidx_pw];
    p01_car0_B.y_b = p01_car0_B.c_ct[p01_car0_B.pidx_pw + 1] + p01_car0_B.y_b *
      p01_car0_B.dx_pc;
  }

  y[1] = p01_car0_B.y_b;
  y[0] = p01_car0_B.x_tmp;
  p01_car0_B.x_tmp = 2.0F * p01_car0_B.c_ct[2];
  yd[0] = (3.0F * p01_car0_B.c_ct[0] * p01_car0_B.dx_pc + p01_car0_B.x_tmp) *
    p01_car0_B.dx_pc + p01_car0_B.c_ct[4];
  ydd[0] = 6.0F * p01_car0_B.c_ct[0] * p01_car0_B.dx_pc + p01_car0_B.x_tmp;
  p01_car0_B.x_tmp = 2.0F * p01_car0_B.c_ct[3];
  yd[1] = (3.0F * p01_car0_B.c_ct[1] * p01_car0_B.dx_pc + p01_car0_B.x_tmp) *
    p01_car0_B.dx_pc + p01_car0_B.c_ct[5];
  ydd[1] = 6.0F * p01_car0_B.c_ct[1] * p01_car0_B.dx_pc + p01_car0_B.x_tmp;
}

// Function for MATLAB Function: '<S6>/Local Planner'
void p01_car0::p01_car0_linspace(real32_T d2, real32_T y[20])
{
  y[19] = d2;
  y[0] = 0.0F;
  if (-d2 == 0.0F) {
    p01_car0_B.delta1 = d2 / 19.0F;
    for (p01_car0_B.c_k = 0; p01_car0_B.c_k < 18; p01_car0_B.c_k++) {
      y[p01_car0_B.c_k + 1] = ((static_cast<real32_T>(p01_car0_B.c_k) + 2.0F) *
        2.0F - 21.0F) * p01_car0_B.delta1;
    }
  } else if ((d2 < 0.0F) && (std::abs(d2) > 1.70141173E+38F)) {
    p01_car0_B.delta1 = d2 / 19.0F;
    for (p01_car0_B.c_k = 0; p01_car0_B.c_k < 18; p01_car0_B.c_k++) {
      y[p01_car0_B.c_k + 1] = (static_cast<real32_T>(p01_car0_B.c_k) + 1.0F) *
        p01_car0_B.delta1;
    }
  } else {
    p01_car0_B.delta1 = d2 / 19.0F;
    for (p01_car0_B.c_k = 0; p01_car0_B.c_k < 18; p01_car0_B.c_k++) {
      y[p01_car0_B.c_k + 1] = (static_cast<real32_T>(p01_car0_B.c_k) + 1.0F) *
        p01_car0_B.delta1;
    }
  }
}

// Function for MATLAB Function: '<S6>/Local Planner'
real32_T p01_car0::p01_car0_Poly5TrajPlanner_plan
  (Mbc_Poly5TrajPlanner_p01_car0_T *self, const real32_T s0[2], const real32_T
   sd0[2], const real32_T sdd0[2], const real32_T se[2], const real32_T sde[2],
   const real32_T sdde[2])
{
  __m128 tmp;
  __m128 tmp_0;
  real32_T xe;
  self->vref = 1.0F;
  p01_car0_B.se_o[0] = se[0] - s0[0];
  p01_car0_B.se_o[1] = se[1] - s0[1];
  self->te = p01_car0_norm(p01_car0_B.se_o);
  p01_car0_B.b_tmp_tmp_tmp = self->te * self->te;
  p01_car0_B.b_y_tmp_tmp = 2.0F * p01_car0_rt_powf_snf(self->te, 5.0F);
  p01_car0_B.c_y_tmp_tmp = 2.0F * p01_car0_rt_powf_snf(self->te, 4.0F);
  p01_car0_B.d_y_tmp_tmp = 2.0F * p01_car0_rt_powf_snf(self->te, 3.0F);
  p01_car0_B.self_o = sdde[0] * p01_car0_B.b_tmp_tmp_tmp;
  p01_car0_B.b_z = 12.0F * s0[0] - 12.0F * se[0];
  self->c[0] = -((((6.0F * sd0[0] * self->te + p01_car0_B.b_z) + 6.0F * sde[0] *
                   self->te) + sdd0[0] * p01_car0_B.b_tmp_tmp_tmp) -
                 p01_car0_B.self_o) / p01_car0_B.b_y_tmp_tmp;
  p01_car0_B.f1 = 3.0F * sdd0[0] * p01_car0_B.b_tmp_tmp_tmp;
  p01_car0_B.f2 = 30.0F * s0[0] - 30.0F * se[0];
  self->c[2] = ((((16.0F * sd0[0] * self->te + p01_car0_B.f2) + 14.0F * sde[0] *
                  self->te) + p01_car0_B.f1) - 2.0F * sdde[0] *
                p01_car0_B.b_tmp_tmp_tmp) / p01_car0_B.c_y_tmp_tmp;
  p01_car0_B.f3 = 20.0F * s0[0] - 20.0F * se[0];
  self->c[4] = -((((12.0F * sd0[0] * self->te + p01_car0_B.f3) + 8.0F * sde[0] *
                   self->te) + p01_car0_B.f1) - p01_car0_B.self_o) /
    p01_car0_B.d_y_tmp_tmp;
  self->c[6] = sdd0[0] / 2.0F;
  self->c[8] = sd0[0];
  self->c[10] = s0[0];
  p01_car0_B.self_o = sdde[1] * p01_car0_B.b_tmp_tmp_tmp;
  p01_car0_B.f1 = 12.0F * s0[1] - 12.0F * se[1];
  self->c[1] = -((((6.0F * sd0[1] * self->te + p01_car0_B.f1) + 6.0F * sde[1] *
                   self->te) + sdd0[1] * p01_car0_B.b_tmp_tmp_tmp) -
                 p01_car0_B.self_o) / p01_car0_B.b_y_tmp_tmp;
  p01_car0_B.b_y_tmp_tmp = 3.0F * sdd0[1] * p01_car0_B.b_tmp_tmp_tmp;
  p01_car0_B.b_y_tmp = 30.0F * s0[1] - 30.0F * se[1];
  self->c[3] = ((((16.0F * sd0[1] * self->te + p01_car0_B.b_y_tmp) + 14.0F *
                  sde[1] * self->te) + p01_car0_B.b_y_tmp_tmp) - 2.0F * sdde[1] *
                p01_car0_B.b_tmp_tmp_tmp) / p01_car0_B.c_y_tmp_tmp;
  p01_car0_B.b_tmp_tmp_tmp = 20.0F * s0[1] - 20.0F * se[1];
  self->c[5] = -((((12.0F * sd0[1] * self->te + p01_car0_B.b_tmp_tmp_tmp) + 8.0F
                   * sde[1] * self->te) + p01_car0_B.b_y_tmp_tmp) -
                 p01_car0_B.self_o) / p01_car0_B.d_y_tmp_tmp;
  self->c[7] = sdd0[1] / 2.0F;
  self->c[9] = sd0[1];
  self->c[11] = s0[1];
  for (p01_car0_B.b_k_d = 0; p01_car0_B.b_k_d < 5; p01_car0_B.b_k_d++) {
    p01_car0_B.k_e = p01_car0_B.b_k_d << 1;
    self->cd[p01_car0_B.k_e] = (5.0F - static_cast<real32_T>(p01_car0_B.b_k_d)) *
      self->c[p01_car0_B.k_e];
    self->cd[p01_car0_B.k_e + 1] = self->c[p01_car0_B.k_e + 1] * (5.0F -
      static_cast<real32_T>(p01_car0_B.b_k_d));
  }

  p01_car0_linspace(self->te, p01_car0_B.t_tmp);
  for (p01_car0_B.b_k_d = 0; p01_car0_B.b_k_d < 20; p01_car0_B.b_k_d++) {
    p01_car0_B.h_y[p01_car0_B.b_k_d] = self->cd[0];
  }

  for (p01_car0_B.k_e = 0; p01_car0_B.k_e < 4; p01_car0_B.k_e++) {
    p01_car0_B.self_o = self->cd[(p01_car0_B.k_e + 1) << 1];
    for (p01_car0_B.b_k_d = 0; p01_car0_B.b_k_d <= 16; p01_car0_B.b_k_d += 4) {
      tmp = _mm_loadu_ps(&p01_car0_B.t_tmp[p01_car0_B.b_k_d]);
      tmp_0 = _mm_loadu_ps(&p01_car0_B.h_y[p01_car0_B.b_k_d]);
      _mm_storeu_ps(&p01_car0_B.h_y[p01_car0_B.b_k_d], _mm_add_ps(_mm_mul_ps(tmp,
        tmp_0), _mm_set1_ps(p01_car0_B.self_o)));
    }
  }

  for (p01_car0_B.b_k_d = 0; p01_car0_B.b_k_d <= 16; p01_car0_B.b_k_d += 4) {
    tmp = _mm_loadu_ps(&p01_car0_B.h_y[p01_car0_B.b_k_d]);
    _mm_storeu_ps(&p01_car0_B.v_n[p01_car0_B.b_k_d], _mm_mul_ps(tmp, tmp));
    _mm_storeu_ps(&p01_car0_B.h_y[p01_car0_B.b_k_d], _mm_set1_ps(self->cd[1]));
  }

  for (p01_car0_B.k_e = 0; p01_car0_B.k_e < 4; p01_car0_B.k_e++) {
    p01_car0_B.self_o = self->cd[((p01_car0_B.k_e + 1) << 1) + 1];
    for (p01_car0_B.b_k_d = 0; p01_car0_B.b_k_d <= 16; p01_car0_B.b_k_d += 4) {
      tmp = _mm_loadu_ps(&p01_car0_B.t_tmp[p01_car0_B.b_k_d]);
      tmp_0 = _mm_loadu_ps(&p01_car0_B.h_y[p01_car0_B.b_k_d]);
      _mm_storeu_ps(&p01_car0_B.h_y[p01_car0_B.b_k_d], _mm_add_ps(_mm_mul_ps(tmp,
        tmp_0), _mm_set1_ps(p01_car0_B.self_o)));
    }
  }

  for (p01_car0_B.b_k_d = 0; p01_car0_B.b_k_d <= 16; p01_car0_B.b_k_d += 4) {
    tmp = _mm_loadu_ps(&p01_car0_B.h_y[p01_car0_B.b_k_d]);
    tmp_0 = _mm_loadu_ps(&p01_car0_B.v_n[p01_car0_B.b_k_d]);
    _mm_storeu_ps(&p01_car0_B.v_n[p01_car0_B.b_k_d], _mm_sqrt_ps(_mm_add_ps
      (_mm_mul_ps(tmp, tmp), tmp_0)));
  }

  p01_car0_B.b_x[0] = (p01_car0_B.t_tmp[1] - p01_car0_B.t_tmp[0]) * 0.5F;
  for (p01_car0_B.b_k_d = 0; p01_car0_B.b_k_d <= 12; p01_car0_B.b_k_d += 4) {
    tmp = _mm_loadu_ps(&p01_car0_B.t_tmp[p01_car0_B.b_k_d + 2]);
    tmp_0 = _mm_loadu_ps(&p01_car0_B.t_tmp[p01_car0_B.b_k_d]);
    _mm_storeu_ps(&p01_car0_B.b_x[p01_car0_B.b_k_d + 1], _mm_mul_ps(_mm_sub_ps
      (tmp, tmp_0), _mm_set1_ps(0.5F)));
  }

  for (p01_car0_B.b_k_d = 16; p01_car0_B.b_k_d < 18; p01_car0_B.b_k_d++) {
    p01_car0_B.b_x[p01_car0_B.b_k_d + 1] = (p01_car0_B.t_tmp[p01_car0_B.b_k_d +
      2] - p01_car0_B.t_tmp[p01_car0_B.b_k_d]) * 0.5F;
  }

  p01_car0_B.b_x[19] = (p01_car0_B.t_tmp[19] - p01_car0_B.t_tmp[18]) * 0.5F;
  p01_car0_B.self_o = 0.0F;
  p01_car0_B.ix = 0;
  for (p01_car0_B.b_k_d = 0; p01_car0_B.b_k_d < 20; p01_car0_B.b_k_d++) {
    p01_car0_B.iac = p01_car0_B.b_k_d + 1;
    for (p01_car0_B.k_e = p01_car0_B.iac; p01_car0_B.k_e <= p01_car0_B.iac;
         p01_car0_B.k_e++) {
      p01_car0_B.self_o += p01_car0_B.v_n[p01_car0_B.k_e - 1] *
        p01_car0_B.b_x[p01_car0_B.ix];
    }

    p01_car0_B.ix++;
  }

  self->xe = p01_car0_B.self_o;
  self->te = self->xe / self->vref;
  p01_car0_B.d_y_tmp_tmp = self->te * self->te;
  p01_car0_B.c_y_tmp_tmp = 2.0F * p01_car0_rt_powf_snf(self->te, 5.0F);
  p01_car0_B.b_y_tmp_tmp = 2.0F * p01_car0_rt_powf_snf(self->te, 4.0F);
  p01_car0_B.g_y = 2.0F * p01_car0_rt_powf_snf(self->te, 3.0F);
  p01_car0_B.self_o = sdde[0] * p01_car0_B.d_y_tmp_tmp;
  self->c[0] = -((((6.0F * sd0[0] * self->te + p01_car0_B.b_z) + 6.0F * sde[0] *
                   self->te) + sdd0[0] * p01_car0_B.d_y_tmp_tmp) -
                 p01_car0_B.self_o) / p01_car0_B.c_y_tmp_tmp;
  p01_car0_B.b_z = 3.0F * sdd0[0] * p01_car0_B.d_y_tmp_tmp;
  self->c[2] = ((((16.0F * sd0[0] * self->te + p01_car0_B.f2) + 14.0F * sde[0] *
                  self->te) + p01_car0_B.b_z) - 2.0F * sdde[0] *
                p01_car0_B.d_y_tmp_tmp) / p01_car0_B.b_y_tmp_tmp;
  self->c[4] = -((((12.0F * sd0[0] * self->te + p01_car0_B.f3) + 8.0F * sde[0] *
                   self->te) + p01_car0_B.b_z) - p01_car0_B.self_o) /
    p01_car0_B.g_y;
  self->c[6] = sdd0[0] / 2.0F;
  self->c[8] = sd0[0];
  self->c[10] = s0[0];
  p01_car0_B.self_o = sdde[1] * p01_car0_B.d_y_tmp_tmp;
  self->c[1] = -((((6.0F * sd0[1] * self->te + p01_car0_B.f1) + 6.0F * sde[1] *
                   self->te) + sdd0[1] * p01_car0_B.d_y_tmp_tmp) -
                 p01_car0_B.self_o) / p01_car0_B.c_y_tmp_tmp;
  p01_car0_B.b_z = 3.0F * sdd0[1] * p01_car0_B.d_y_tmp_tmp;
  self->c[3] = ((((16.0F * sd0[1] * self->te + p01_car0_B.b_y_tmp) + 14.0F *
                  sde[1] * self->te) + p01_car0_B.b_z) - 2.0F * sdde[1] *
                p01_car0_B.d_y_tmp_tmp) / p01_car0_B.b_y_tmp_tmp;
  self->c[5] = -((((12.0F * sd0[1] * self->te + p01_car0_B.b_tmp_tmp_tmp) + 8.0F
                   * sde[1] * self->te) + p01_car0_B.b_z) - p01_car0_B.self_o) /
    p01_car0_B.g_y;
  self->c[7] = sdd0[1] / 2.0F;
  self->c[9] = sd0[1];
  self->c[11] = s0[1];
  for (p01_car0_B.b_k_d = 0; p01_car0_B.b_k_d < 5; p01_car0_B.b_k_d++) {
    p01_car0_B.k_e = p01_car0_B.b_k_d << 1;
    self->cd[p01_car0_B.k_e] = (5.0F - static_cast<real32_T>(p01_car0_B.b_k_d)) *
      self->c[p01_car0_B.k_e];
    self->cd[p01_car0_B.k_e + 1] = self->c[p01_car0_B.k_e + 1] * (5.0F -
      static_cast<real32_T>(p01_car0_B.b_k_d));
  }

  p01_car0_linspace(self->te, p01_car0_B.t_tmp);
  for (p01_car0_B.b_k_d = 0; p01_car0_B.b_k_d < 20; p01_car0_B.b_k_d++) {
    p01_car0_B.h_y[p01_car0_B.b_k_d] = self->cd[0];
  }

  for (p01_car0_B.k_e = 0; p01_car0_B.k_e < 4; p01_car0_B.k_e++) {
    p01_car0_B.self_o = self->cd[(p01_car0_B.k_e + 1) << 1];
    for (p01_car0_B.b_k_d = 0; p01_car0_B.b_k_d <= 16; p01_car0_B.b_k_d += 4) {
      tmp = _mm_loadu_ps(&p01_car0_B.t_tmp[p01_car0_B.b_k_d]);
      tmp_0 = _mm_loadu_ps(&p01_car0_B.h_y[p01_car0_B.b_k_d]);
      _mm_storeu_ps(&p01_car0_B.h_y[p01_car0_B.b_k_d], _mm_add_ps(_mm_mul_ps(tmp,
        tmp_0), _mm_set1_ps(p01_car0_B.self_o)));
    }
  }

  for (p01_car0_B.b_k_d = 0; p01_car0_B.b_k_d <= 16; p01_car0_B.b_k_d += 4) {
    tmp = _mm_loadu_ps(&p01_car0_B.h_y[p01_car0_B.b_k_d]);
    _mm_storeu_ps(&p01_car0_B.v_n[p01_car0_B.b_k_d], _mm_mul_ps(tmp, tmp));
    _mm_storeu_ps(&p01_car0_B.h_y[p01_car0_B.b_k_d], _mm_set1_ps(self->cd[1]));
  }

  for (p01_car0_B.k_e = 0; p01_car0_B.k_e < 4; p01_car0_B.k_e++) {
    p01_car0_B.self_o = self->cd[((p01_car0_B.k_e + 1) << 1) + 1];
    for (p01_car0_B.b_k_d = 0; p01_car0_B.b_k_d <= 16; p01_car0_B.b_k_d += 4) {
      tmp = _mm_loadu_ps(&p01_car0_B.t_tmp[p01_car0_B.b_k_d]);
      tmp_0 = _mm_loadu_ps(&p01_car0_B.h_y[p01_car0_B.b_k_d]);
      _mm_storeu_ps(&p01_car0_B.h_y[p01_car0_B.b_k_d], _mm_add_ps(_mm_mul_ps(tmp,
        tmp_0), _mm_set1_ps(p01_car0_B.self_o)));
    }
  }

  for (p01_car0_B.b_k_d = 0; p01_car0_B.b_k_d <= 16; p01_car0_B.b_k_d += 4) {
    tmp = _mm_loadu_ps(&p01_car0_B.h_y[p01_car0_B.b_k_d]);
    tmp_0 = _mm_loadu_ps(&p01_car0_B.v_n[p01_car0_B.b_k_d]);
    _mm_storeu_ps(&p01_car0_B.v_n[p01_car0_B.b_k_d], _mm_sqrt_ps(_mm_add_ps
      (_mm_mul_ps(tmp, tmp), tmp_0)));
  }

  p01_car0_B.c_x_i[0] = (p01_car0_B.t_tmp[1] - p01_car0_B.t_tmp[0]) * 0.5F;
  for (p01_car0_B.b_k_d = 0; p01_car0_B.b_k_d <= 12; p01_car0_B.b_k_d += 4) {
    tmp = _mm_loadu_ps(&p01_car0_B.t_tmp[p01_car0_B.b_k_d + 2]);
    tmp_0 = _mm_loadu_ps(&p01_car0_B.t_tmp[p01_car0_B.b_k_d]);
    _mm_storeu_ps(&p01_car0_B.c_x_i[p01_car0_B.b_k_d + 1], _mm_mul_ps(_mm_sub_ps
      (tmp, tmp_0), _mm_set1_ps(0.5F)));
  }

  for (p01_car0_B.b_k_d = 16; p01_car0_B.b_k_d < 18; p01_car0_B.b_k_d++) {
    p01_car0_B.c_x_i[p01_car0_B.b_k_d + 1] = (p01_car0_B.t_tmp[p01_car0_B.b_k_d
      + 2] - p01_car0_B.t_tmp[p01_car0_B.b_k_d]) * 0.5F;
  }

  p01_car0_B.c_x_i[19] = (p01_car0_B.t_tmp[19] - p01_car0_B.t_tmp[18]) * 0.5F;
  p01_car0_B.b_z = 0.0F;
  p01_car0_B.ix = 0;
  for (p01_car0_B.b_k_d = 0; p01_car0_B.b_k_d < 20; p01_car0_B.b_k_d++) {
    p01_car0_B.iac = p01_car0_B.b_k_d + 1;
    for (p01_car0_B.k_e = p01_car0_B.iac; p01_car0_B.k_e <= p01_car0_B.iac;
         p01_car0_B.k_e++) {
      p01_car0_B.b_z += p01_car0_B.v_n[p01_car0_B.k_e - 1] *
        p01_car0_B.c_x_i[p01_car0_B.ix];
    }

    p01_car0_B.ix++;
  }

  self->xe = p01_car0_B.b_z;
  xe = self->xe;
  return xe;
}

void p01_car0::p01_car0_binary_expand_op(real32_T in1_data[], int32_T in1_size[2],
  const real32_T in2_data[], const int32_T in2_size[2], const
  Mbc_Poly5TrajPlanner_p01_car0_T *in3, int32_T in4)
{
  p01_car0_B.in3_i = in3->c[(in4 + 1) << 1];
  if (in1_size[1] == 1) {
    p01_car0_B.in2_size_idx_1_b = in2_size[1];
  } else {
    p01_car0_B.in2_size_idx_1_b = in1_size[1];
  }

  p01_car0_B.stride_0_1_n = (in2_size[1] != 1);
  p01_car0_B.stride_1_1_o = (in1_size[1] != 1);
  if (in1_size[1] == 1) {
    p01_car0_B.loop_ub_c = in2_size[1];
  } else {
    p01_car0_B.loop_ub_c = in1_size[1];
  }

  for (p01_car0_B.i3 = 0; p01_car0_B.i3 < p01_car0_B.loop_ub_c; p01_car0_B.i3++)
  {
    p01_car0_B.in2_data_j[p01_car0_B.i3] = in2_data[p01_car0_B.i3 *
      p01_car0_B.stride_0_1_n] * in1_data[p01_car0_B.i3 *
      p01_car0_B.stride_1_1_o] + p01_car0_B.in3_i;
  }

  in1_size[0] = 1;
  in1_size[1] = p01_car0_B.in2_size_idx_1_b;
  if (p01_car0_B.in2_size_idx_1_b - 1 >= 0) {
    std::memcpy(&in1_data[0], &p01_car0_B.in2_data_j[0], static_cast<uint32_T>
                (p01_car0_B.in2_size_idx_1_b) * sizeof(real32_T));
  }
}

void p01_car0::p01_car0_binary_expand_op_1(real32_T in1_data[], int32_T
  in1_size[2], const real32_T in2_data[], const int32_T in2_size[2], const
  Mbc_Poly5TrajPlanner_p01_car0_T *in3, int32_T in4)
{
  p01_car0_B.in3 = in3->c[((in4 + 1) << 1) + 1];
  if (in1_size[1] == 1) {
    p01_car0_B.in2_size_idx_1 = in2_size[1];
  } else {
    p01_car0_B.in2_size_idx_1 = in1_size[1];
  }

  p01_car0_B.stride_0_1 = (in2_size[1] != 1);
  p01_car0_B.stride_1_1 = (in1_size[1] != 1);
  if (in1_size[1] == 1) {
    p01_car0_B.loop_ub = in2_size[1];
  } else {
    p01_car0_B.loop_ub = in1_size[1];
  }

  for (p01_car0_B.i2 = 0; p01_car0_B.i2 < p01_car0_B.loop_ub; p01_car0_B.i2++) {
    p01_car0_B.in2_data[p01_car0_B.i2] = in2_data[p01_car0_B.i2 *
      p01_car0_B.stride_0_1] * in1_data[p01_car0_B.i2 * p01_car0_B.stride_1_1] +
      p01_car0_B.in3;
  }

  in1_size[0] = 1;
  in1_size[1] = p01_car0_B.in2_size_idx_1;
  if (p01_car0_B.in2_size_idx_1 - 1 >= 0) {
    std::memcpy(&in1_data[0], &p01_car0_B.in2_data[0], static_cast<uint32_T>
                (p01_car0_B.in2_size_idx_1) * sizeof(real32_T));
  }
}

// Function for MATLAB Function: '<S6>/Local Planner'
void p01_car0::p_Poly5LaneChangePlanner_plan_p(Mbc_Poly5LaneChangePlanner_p0_T
  *self, uint8_T carid, const SL_Bus_mbmadmsgs_CarOutputsExt poses[2], real32_T
  lookbackLength, real_T maneuvertime, real32_T points[363], real32_T coefs[960],
  boolean_T *valid, coder::array<real32_T, 2U> &foreignPoses_t, coder::array<
  real32_T, 2U> &foreignPoses_s, coder::array<real32_T, 2U> &foreignPoses_psi,
  boolean_T *newPath)
{
  static const real32_T l[121]{ 0.0F, 0.05F, 0.1F, 0.15F, 0.2F, 0.25F, 0.3F,
    0.35F, 0.4F, 0.45F, 0.5F, 0.55F, 0.6F, 0.65F, 0.7F, 0.75F, 0.8F, 0.85F, 0.9F,
    0.95F, 1.0F, 1.05F, 1.1F, 1.15F, 1.2F, 1.25F, 1.3F, 1.35F, 1.4F, 1.45F, 1.5F,
    1.55F, 1.6F, 1.65F, 1.7F, 1.75F, 1.8F, 1.85F, 1.9F, 1.95F, 2.0F, 2.05F, 2.1F,
    2.15F, 2.2F, 2.25F, 2.3F, 2.35F, 2.4F, 2.45F, 2.5F, 2.55F, 2.6F, 2.65F, 2.7F,
    2.75F, 2.8F, 2.85F, 2.9F, 2.95F, 3.0F, 3.05F, 3.1F, 3.15F, 3.2F, 3.25F, 3.3F,
    3.35F, 3.4F, 3.45F, 3.5F, 3.55F, 3.6F, 3.65F, 3.7F, 3.75F, 3.8F, 3.85F, 3.9F,
    3.95F, 4.0F, 4.05F, 4.1F, 4.15F, 4.2F, 4.25F, 4.3F, 4.35F, 4.4F, 4.45F, 4.5F,
    4.55F, 4.6F, 4.65F, 4.7F, 4.75F, 4.8F, 4.85F, 4.9F, 4.95F, 5.0F, 5.05F, 5.1F,
    5.15F, 5.2F, 5.25F, 5.3F, 5.35F, 5.4F, 5.45F, 5.5F, 5.55F, 5.6F, 5.65F, 5.7F,
    5.75F, 5.8F, 5.85F, 5.9F, 5.95F, 6.0F };

  static const real32_T m[121]{ 0.0F, 0.05F, 0.1F, 0.15F, 0.2F, 0.25F, 0.3F,
    0.35F, 0.4F, 0.45F, 0.5F, 0.55F, 0.6F, 0.65F, 0.7F, 0.75F, 0.8F, 0.85F, 0.9F,
    0.95F, 1.0F, 1.05F, 1.1F, 1.15F, 1.2F, 1.25F, 1.3F, 1.35F, 1.4F, 1.45F, 1.5F,
    1.55F, 1.6F, 1.65F, 1.7F, 1.75F, 1.8F, 1.85F, 1.9F, 1.95F, 2.0F, 2.05F, 2.1F,
    2.15F, 2.2F, 2.25F, 2.3F, 2.35F, 2.4F, 2.45F, 2.5F, 2.55F, 2.6F, 2.65F, 2.7F,
    2.75F, 2.8F, 2.85F, 2.9F, 2.95F, 3.0F, 3.05F, 3.1F, 3.15F, 3.2F, 3.25F, 3.3F,
    3.35F, 3.4F, 3.45F, 3.5F, 3.55F, 3.6F, 3.65F, 3.7F, 3.75F, 3.8F, 3.85F, 3.9F,
    3.95F, 4.0F, 4.05F, 4.1F, 4.15F, 4.2F, 4.25F, 4.3F, 4.35F, 4.4F, 4.45F, 4.5F,
    4.55F, 4.6F, 4.65F, 4.7F, 4.75F, 4.8F, 4.85F, 4.9F, 4.95F, 5.0F, 5.05F, 5.1F,
    5.15F, 5.2F, 5.25F, 5.3F, 5.35F, 5.4F, 5.45F, 5.5F, 5.55F, 5.6F, 5.65F, 5.7F,
    5.75F, 5.8F, 5.85F, 5.9F, 5.95F, 6.0F };

  static const real32_T p[8]{ 2.0F, 1.71428573F, 1.42857146F, 1.14285707F,
    0.857142806F, 0.571428537F, 0.285714269F, 0.0F };

  __m128 tmp;
  __m128 tmp_0;
  Mbc_Poly5PathPlanner_p01_car0_T *b_self;
  boolean_T exitg1;
  boolean_T guard1;
  p01_car0_B.q0 = static_cast<int32_T>(carid + 1U);
  if (carid + 1U > 255U) {
    p01_car0_B.q0 = 255;
  }

  if (poses[p01_car0_B.q0 - 1].v == 0.0F) {
    p01_car0_B.te = 1.0F;
  } else {
    p01_car0_B.q0 = static_cast<int32_T>(carid + 1U);
    if (carid + 1U > 255U) {
      p01_car0_B.q0 = 255;
    }

    p01_car0_B.te = 6.0F / poses[p01_car0_B.q0 - 1].v;
  }

  *valid = false;
  p01_car0_Grid_updateDynamic(&self->grid, carid, poses);
  p01_car0_B.q0 = static_cast<int32_T>(carid + 1U);
  if (carid + 1U > 255U) {
    p01_car0_B.q0 = 255;
  }

  p01_car0_B.yk = static_cast<int32_T>(carid + 1U);
  if (carid + 1U > 255U) {
    p01_car0_B.yk = 255;
  }

  p01_car0_ObsGrid_update(&self->obsgrid, poses[p01_car0_B.q0 - 1].s,
    poses[p01_car0_B.yk - 1].psi);
  p01_car0_B.q0 = static_cast<int32_T>(carid + 1U);
  if (carid + 1U > 255U) {
    p01_car0_B.q0 = 255;
  }

  p01_car0_B.expl_temp_o = poses[p01_car0_B.q0 - 1];
  if (std::isnan(p01_car0_B.te)) {
    p01_car0_B.t.set_size(1, 1);
    p01_car0_B.t[0] = (rtNaNF);
  } else if (p01_car0_B.te < 0.0F) {
    p01_car0_B.t.set_size(1, 0);
  } else {
    p01_car0_eml_float_colon(p01_car0_B.te, p01_car0_B.t);
  }

  foreignPoses_s.set_size(2, p01_car0_B.t.size(1));
  p01_car0_B.yk = p01_car0_B.t.size(1) << 1;
  p01_car0_B.fPpsi.set_size(2, p01_car0_B.t.size(1));
  for (p01_car0_B.q0 = 0; p01_car0_B.q0 < p01_car0_B.yk; p01_car0_B.q0++) {
    foreignPoses_s[p01_car0_B.q0] = 0.0F;
    p01_car0_B.fPpsi[p01_car0_B.q0] = 0.0F;
  }

  if (p01_car0_B.t.size(1) == 0) {
    p01_car0_B.fPpsi_m = 0;
  } else if (p01_car0_B.t.size(1) < 2) {
    p01_car0_B.fPpsi_m = 2;
  } else {
    p01_car0_B.fPpsi_m = p01_car0_B.t.size(1);
  }

  for (p01_car0_B.b_n = 0; p01_car0_B.b_n < p01_car0_B.fPpsi_m; p01_car0_B.b_n++)
  {
    p01_car0_B.q0 = static_cast<int32_T>(carid + 1U);
    if (carid + 1U > 255U) {
      p01_car0_B.q0 = 255;
    }

    foreignPoses_s[p01_car0_B.b_n << 1] = poses[p01_car0_B.q0 - 1].s[0];
    p01_car0_B.q0 = static_cast<int32_T>(carid + 1U);
    if (carid + 1U > 255U) {
      p01_car0_B.q0 = 255;
    }

    foreignPoses_s[1 + (p01_car0_B.b_n << 1)] = poses[p01_car0_B.q0 - 1].s[1];
    p01_car0_B.q0 = static_cast<int32_T>(carid + 1U);
    if (carid + 1U > 255U) {
      p01_car0_B.q0 = 255;
    }

    p01_car0_B.fPpsi[p01_car0_B.b_n] = poses[p01_car0_B.q0 - 1].psi;
  }

  foreignPoses_t.set_size(1, p01_car0_B.t.size(1));
  p01_car0_B.fPpsi_m = p01_car0_B.t.size(1);
  for (p01_car0_B.q0 = 0; p01_car0_B.q0 < p01_car0_B.fPpsi_m; p01_car0_B.q0++) {
    foreignPoses_t[p01_car0_B.q0] = p01_car0_B.t[p01_car0_B.q0];
  }

  foreignPoses_psi.set_size(2, p01_car0_B.fPpsi.size(1));
  for (p01_car0_B.q0 = 0; p01_car0_B.q0 < p01_car0_B.yk; p01_car0_B.q0++) {
    foreignPoses_psi[p01_car0_B.q0] = p01_car0_B.fPpsi[p01_car0_B.q0];
  }

  for (p01_car0_B.b_n = 0; p01_car0_B.b_n < 2; p01_car0_B.b_n++) {
    p01_car0_B.q0 = static_cast<int32_T>(carid + 1U);
    if (carid + 1U > 255U) {
      p01_car0_B.q0 = 255;
    }

    if (p01_car0_B.b_n + 1 != p01_car0_B.q0) {
      Poly5LaneChangePlanner_predictF(self, poses[p01_car0_B.b_n].s,
        poses[p01_car0_B.b_n].psi, poses[p01_car0_B.b_n].v, p01_car0_B.te,
        maneuvertime, foreignPoses_t, foreignPoses_s, p01_car0_B.t);
      p01_car0_B.yk = p01_car0_B.t.size(1);
      foreignPoses_psi.set_size(1, p01_car0_B.t.size(1));
      for (p01_car0_B.q0 = 0; p01_car0_B.q0 < p01_car0_B.yk; p01_car0_B.q0++) {
        foreignPoses_psi[p01_car0_B.q0] = p01_car0_B.t[p01_car0_B.q0];
      }
    }
  }

  guard1 = false;
  if (self->currentPath >= 2) {
    p01_car0_B.q0 = static_cast<int32_T>(carid + 1U);
    if (carid + 1U > 255U) {
      p01_car0_B.q0 = 255;
    }

    p01_c_Poly5PathPlanner_validate(self->paths[self->currentPath - 1],
      poses[p01_car0_B.q0 - 1].v, foreignPoses_t, foreignPoses_s,
      foreignPoses_psi, &p01_car0_B.te, &p01_car0_B.kappaValid,
      &p01_car0_B.gridValid);
    b_self = self->paths[self->currentPath - 1];
    for (p01_car0_B.q0 = 0; p01_car0_B.q0 < 363; p01_car0_B.q0++) {
      points[p01_car0_B.q0] = b_self->points[p01_car0_B.q0];
    }

    for (p01_car0_B.q0 = 0; p01_car0_B.q0 < 960; p01_car0_B.q0++) {
      coefs[p01_car0_B.q0] = b_self->coefs[p01_car0_B.q0];
    }

    p01_car0_B.te = p01_ca_mbc_spline_get_nearest_m(points, coefs,
      p01_car0_B.expl_temp_o.s) - lookbackLength;
    if (p01_car0_B.kappaValid && p01_car0_B.gridValid) {
      p01_car0_B.q0 = self->currentPath;
      if (p01_car0_B.q0 < -2147483647) {
        p01_car0_B.q0 = MIN_int32_T;
      } else {
        p01_car0_B.q0--;
      }

      if ((p01_car0_B.te + 0.4F >= p[p01_car0_B.q0 - 1]) && (p01_car0_B.te +
           0.8F <= points[360])) {
        *valid = true;
        *newPath = false;
      } else {
        guard1 = true;
      }
    } else {
      guard1 = true;
    }
  } else {
    guard1 = true;
  }

  if (guard1) {
    *newPath = true;
    p01_car0_B.te = p01_car0_mbc_spline_get_nearest(self->track.lanes[0].
      breakslen, self->track.lanes[0].points, self->track.lanes[0].coefs,
      self->track.lanes[0].periodic, p01_car0_B.expl_temp_o.s) - lookbackLength;
    b_self = self->paths[0];
    p01_car0_B.track_lanes_idx_0_m = self->track.lanes[0];
    b_self->xEndValidate = 6.0F;
    for (p01_car0_B.q0 = 0; p01_car0_B.q0 < 200; p01_car0_B.q0++) {
      p01_car0_B.track_lanes[p01_car0_B.q0] =
        p01_car0_B.track_lanes_idx_0_m.points[3 * p01_car0_B.q0];
    }

    for (p01_car0_B.q0 = 0; p01_car0_B.q0 <= 116; p01_car0_B.q0 += 4) {
      tmp_0 = _mm_loadu_ps(&m[p01_car0_B.q0]);
      _mm_storeu_ps(&p01_car0_B.xpose[p01_car0_B.q0], _mm_add_ps(_mm_set1_ps
        (p01_car0_B.te), tmp_0));
    }

    for (p01_car0_B.q0 = 120; p01_car0_B.q0 < 121; p01_car0_B.q0++) {
      p01_car0_B.xpose[p01_car0_B.q0] = p01_car0_B.te + m[p01_car0_B.q0];
    }

    p01_car0_mbc_ppval_f(p01_car0_B.track_lanes_idx_0_m.breakslen,
                         p01_car0_B.track_lanes,
                         p01_car0_B.track_lanes_idx_0_m.coefs, p01_car0_B.xpose,
                         p01_car0_B.pps);
    p01_car0_spline(p01_car0_B.pps, p01_car0_B.expl_temp_l, p01_car0_B.pp_coefs);
    for (p01_car0_B.q0 = 0; p01_car0_B.q0 < 121; p01_car0_B.q0++) {
      b_self->points[3 * p01_car0_B.q0] = m[p01_car0_B.q0];
    }

    for (p01_car0_B.q0 = 0; p01_car0_B.q0 < 121; p01_car0_B.q0++) {
      p01_car0_B.yk = p01_car0_B.q0 << 1;
      b_self->points[3 * p01_car0_B.q0 + 1] = p01_car0_B.pps[p01_car0_B.yk];
      b_self->points[3 * p01_car0_B.q0 + 2] = p01_car0_B.pps[p01_car0_B.yk + 1];
    }

    for (p01_car0_B.q0 = 0; p01_car0_B.q0 < 4; p01_car0_B.q0++) {
      for (p01_car0_B.yk = 0; p01_car0_B.yk < 120; p01_car0_B.yk++) {
        p01_car0_B.fPpsi_m = (p01_car0_B.yk << 1) + 240 * p01_car0_B.q0;
        b_self->coefs[p01_car0_B.fPpsi_m] =
          p01_car0_B.pp_coefs[p01_car0_B.fPpsi_m];
      }
    }

    for (p01_car0_B.q0 = 0; p01_car0_B.q0 < 4; p01_car0_B.q0++) {
      for (p01_car0_B.yk = 0; p01_car0_B.yk < 120; p01_car0_B.yk++) {
        p01_car0_B.fPpsi_m = ((p01_car0_B.yk << 1) + 240 * p01_car0_B.q0) + 1;
        b_self->coefs[p01_car0_B.fPpsi_m] =
          p01_car0_B.pp_coefs[p01_car0_B.fPpsi_m];
      }
    }

    b_self = self->paths[0];
    for (p01_car0_B.q0 = 0; p01_car0_B.q0 < 363; p01_car0_B.q0++) {
      points[p01_car0_B.q0] = b_self->points[p01_car0_B.q0];
    }

    for (p01_car0_B.q0 = 0; p01_car0_B.q0 < 960; p01_car0_B.q0++) {
      coefs[p01_car0_B.q0] = b_self->coefs[p01_car0_B.q0];
    }

    for (p01_car0_B.b_n = 0; p01_car0_B.b_n < 8; p01_car0_B.b_n++) {
      p01_car0_B.xe = 0.0F;
      p01_car0_B.dxm = 0.1F;
      p01_car0_B.q0 = static_cast<int32_T>(carid + 1U);
      if (carid + 1U > 255U) {
        p01_car0_B.q0 = 255;
      }

      if (p01_car0_B.q0 != 1) {
        if (poses[0].v >= 0.4F) {
          p01_car0_B.xe = 1.25F;
        } else if (poses[0].s[0] > 1.1F) {
          p01_car0_B.xe = 1.25F;
        } else {
          p01_car0_B.xe = 0.75F;
        }

        p01_car0_B.q0 = static_cast<int32_T>(carid + 1U);
        if (carid + 1U > 255U) {
          p01_car0_B.q0 = 255;
        }

        if ((poses[p01_car0_B.q0 - 1].v > poses[0].v) && (poses[0].v != 0.0F)) {
          p01_car0_B.x0 = self->P_p_c_1;
          p01_car0_B.q0 = static_cast<int32_T>(carid + 1U);
          if (carid + 1U > 255U) {
            p01_car0_B.q0 = 255;
          }

          p01_car0_B.yk = static_cast<int32_T>(carid + 1U);
          if (carid + 1U > 255U) {
            p01_car0_B.yk = 255;
          }

          p01_car0_B.dxm = 3.0F * p01_car0_B.x0 / (poses[p01_car0_B.q0 - 1].v -
            poses[0].v) * poses[p01_car0_B.yk - 1].v;
        }
      }

      p01_car0_B.q0 = static_cast<int32_T>(carid + 1U);
      if (carid + 1U > 255U) {
        p01_car0_B.q0 = 255;
      }

      if (p01_car0_B.q0 != 2) {
        if (poses[1].v >= 0.4F) {
          p01_car0_B.xe = 1.25F;
        } else if (poses[1].s[0] > 1.1F) {
          p01_car0_B.xe = 1.25F;
        } else {
          p01_car0_B.xe = 0.75F;
        }

        p01_car0_B.q0 = static_cast<int32_T>(carid + 1U);
        if (carid + 1U > 255U) {
          p01_car0_B.q0 = 255;
        }

        if ((poses[p01_car0_B.q0 - 1].v > poses[1].v) && (poses[1].v != 0.0F)) {
          p01_car0_B.x0 = self->P_p_c_1;
          p01_car0_B.q0 = static_cast<int32_T>(carid + 1U);
          if (carid + 1U > 255U) {
            p01_car0_B.q0 = 255;
          }

          p01_car0_B.yk = static_cast<int32_T>(carid + 1U);
          if (carid + 1U > 255U) {
            p01_car0_B.yk = 255;
          }

          p01_car0_B.dxm = 3.0F * p01_car0_B.x0 / (poses[p01_car0_B.q0 - 1].v -
            poses[1].v) * poses[p01_car0_B.yk - 1].v;
        }
      }

      b_self = self->paths[p01_car0_B.b_n + 1];
      p01_car0_B.xreal0 = p[p01_car0_B.b_n];
      p01_car0_B.track_lanes_idx_0_m = self->track.lanes[0];
      p01_car0_B.track_lanes_idx_1_n = self->track.lanes[1];
      b_self->xEndValidate = 6.0F;
      std::memset(&p01_car0_B.pps[0], 0, 242U * sizeof(real32_T));
      p01_car0_B.yk = 0;
      for (p01_car0_B.q0 = 0; p01_car0_B.q0 < 121; p01_car0_B.q0++) {
        if (p01_car0_B.xreal0 >= m[p01_car0_B.q0]) {
          p01_car0_B.yk++;
        }
      }

      p01_car0_B.tmp_size_idx_1 = p01_car0_B.yk;
      p01_car0_B.yk = 0;
      for (p01_car0_B.q0 = 0; p01_car0_B.q0 < 121; p01_car0_B.q0++) {
        if (p01_car0_B.xreal0 >= m[p01_car0_B.q0]) {
          p01_car0_B.tmp_data[p01_car0_B.yk] = p01_car0_B.q0;
          p01_car0_B.yk++;
        }
      }

      for (p01_car0_B.q0 = 0; p01_car0_B.q0 < p01_car0_B.tmp_size_idx_1;
           p01_car0_B.q0++) {
        p01_car0_B.e_data[p01_car0_B.q0] = static_cast<int8_T>
          (p01_car0_B.tmp_data[p01_car0_B.q0]);
      }

      for (p01_car0_B.q0 = 0; p01_car0_B.q0 < 200; p01_car0_B.q0++) {
        p01_car0_B.track_lanes[p01_car0_B.q0] =
          p01_car0_B.track_lanes_idx_0_m.points[3 * p01_car0_B.q0];
      }

      p01_car0_B.b_t_size[0] = 1;
      p01_car0_B.b_t_size[1] = p01_car0_B.tmp_size_idx_1;
      for (p01_car0_B.q0 = 0; p01_car0_B.q0 < p01_car0_B.tmp_size_idx_1;
           p01_car0_B.q0++) {
        p01_car0_B.b_t_data_d[p01_car0_B.q0] =
          l[p01_car0_B.tmp_data[p01_car0_B.q0]] + p01_car0_B.te;
      }

      p01_car0_B.b_t_data.set(&p01_car0_B.b_t_data_d[0], p01_car0_B.b_t_size[0],
        p01_car0_B.b_t_size[1]);
      p01_car0_mbc_ppval(p01_car0_B.track_lanes_idx_0_m.breakslen,
                         p01_car0_B.track_lanes,
                         p01_car0_B.track_lanes_idx_0_m.coefs,
                         p01_car0_B.b_t_data, p01_car0_B.fPpsi);
      for (p01_car0_B.q0 = 0; p01_car0_B.q0 < p01_car0_B.tmp_size_idx_1;
           p01_car0_B.q0++) {
        p01_car0_B.fPpsi_m = p01_car0_B.e_data[p01_car0_B.q0] << 1;
        p01_car0_B.pps[p01_car0_B.fPpsi_m] = p01_car0_B.fPpsi[p01_car0_B.q0 << 1];
        p01_car0_B.pps[p01_car0_B.fPpsi_m + 1] = p01_car0_B.fPpsi[(p01_car0_B.q0
          << 1) + 1];
      }

      p01_car0_B.x0 = p01_car0_B.te + p01_car0_B.xreal0;
      for (p01_car0_B.q0 = 0; p01_car0_B.q0 < 200; p01_car0_B.q0++) {
        p01_car0_B.track_lanes[p01_car0_B.q0] =
          p01_car0_B.track_lanes_idx_0_m.points[3 * p01_car0_B.q0];
      }

      p01_car0_mbc_ppval_fz(p01_car0_B.track_lanes_idx_0_m.breakslen,
                            p01_car0_B.track_lanes,
                            p01_car0_B.track_lanes_idx_0_m.coefs, p01_car0_B.x0,
                            p01_car0_B.s0, p01_car0_B.sd0, p01_car0_B.sdd0);
      for (p01_car0_B.q0 = 0; p01_car0_B.q0 < 200; p01_car0_B.q0++) {
        p01_car0_B.track_lanes[p01_car0_B.q0] =
          p01_car0_B.track_lanes_idx_1_n.points[3 * p01_car0_B.q0];
      }

      p01_car0_B.x0 += p01_car0_B.xe;
      p01_car0_mbc_ppval_fz(p01_car0_B.track_lanes_idx_1_n.breakslen,
                            p01_car0_B.track_lanes,
                            p01_car0_B.track_lanes_idx_1_n.coefs, p01_car0_B.x0,
                            p01_car0_B.se, p01_car0_B.sde, p01_car0_B.sdde);
      p01_car0_B.dxtraje = p01_car0_Poly5TrajPlanner_plan(&p01_car0_B.traj,
        p01_car0_B.s0, p01_car0_B.sd0, p01_car0_B.sdd0, p01_car0_B.se,
        p01_car0_B.sde, p01_car0_B.sdde);
      p01_car0_B.yk = 0;
      for (p01_car0_B.q0 = 0; p01_car0_B.q0 < 121; p01_car0_B.q0++) {
        p01_car0_B.m = m[p01_car0_B.q0];
        if ((p01_car0_B.xreal0 < p01_car0_B.m) && (p01_car0_B.xreal0 +
             p01_car0_B.dxtraje >= p01_car0_B.m)) {
          p01_car0_B.yk++;
        }
      }

      p01_car0_B.tmp_size_idx_1 = p01_car0_B.yk;
      p01_car0_B.yk = 0;
      for (p01_car0_B.q0 = 0; p01_car0_B.q0 < 121; p01_car0_B.q0++) {
        p01_car0_B.m = m[p01_car0_B.q0];
        if ((p01_car0_B.xreal0 < p01_car0_B.m) && (p01_car0_B.xreal0 +
             p01_car0_B.dxtraje >= p01_car0_B.m)) {
          p01_car0_B.tmp_data_o[p01_car0_B.yk] = p01_car0_B.q0;
          p01_car0_B.yk++;
        }
      }

      p01_car0_B.b_t_size[0] = 1;
      p01_car0_B.b_t_size[1] = p01_car0_B.tmp_size_idx_1;
      for (p01_car0_B.q0 = 0; p01_car0_B.q0 < p01_car0_B.tmp_size_idx_1;
           p01_car0_B.q0++) {
        p01_car0_B.b_t_data_d[p01_car0_B.q0] =
          (l[p01_car0_B.tmp_data_o[p01_car0_B.q0]] - p01_car0_B.xreal0) /
          p01_car0_B.traj.vref;
      }

      p01_car0_B.varargin_1_size[1] = p01_car0_B.tmp_size_idx_1;
      if (p01_car0_B.tmp_size_idx_1 != 0) {
        p01_car0_B.varargin_1_size[0] = 1;
        p01_car0_B.varargin_1_size[1] = p01_car0_B.tmp_size_idx_1;
        for (p01_car0_B.q0 = 0; p01_car0_B.q0 < p01_car0_B.tmp_size_idx_1;
             p01_car0_B.q0++) {
          p01_car0_B.varargin_1_data[p01_car0_B.q0] = p01_car0_B.traj.c[0];
        }

        for (p01_car0_B.yk = 0; p01_car0_B.yk < 5; p01_car0_B.yk++) {
          if (p01_car0_B.tmp_size_idx_1 == p01_car0_B.varargin_1_size[1]) {
            p01_car0_B.m = p01_car0_B.traj.c[(p01_car0_B.yk + 1) << 1];
            p01_car0_B.fPpsi_m = p01_car0_B.tmp_size_idx_1 - 1;
            p01_car0_B.varargin_1_size[0] = 1;
            p01_car0_B.varargin_1_size[1] = p01_car0_B.tmp_size_idx_1;
            p01_car0_B.scalarLB = (p01_car0_B.tmp_size_idx_1 / 4) << 2;
            p01_car0_B.vectorUB = p01_car0_B.scalarLB - 4;
            for (p01_car0_B.q0 = 0; p01_car0_B.q0 <= p01_car0_B.vectorUB;
                 p01_car0_B.q0 += 4) {
              tmp_0 = _mm_loadu_ps(&p01_car0_B.b_t_data_d[p01_car0_B.q0]);
              tmp = _mm_loadu_ps(&p01_car0_B.varargin_1_data[p01_car0_B.q0]);
              _mm_storeu_ps(&p01_car0_B.varargin_1_data[p01_car0_B.q0],
                            _mm_add_ps(_mm_mul_ps(tmp_0, tmp), _mm_set1_ps
                (p01_car0_B.m)));
            }

            for (p01_car0_B.q0 = p01_car0_B.scalarLB; p01_car0_B.q0 <=
                 p01_car0_B.fPpsi_m; p01_car0_B.q0++) {
              p01_car0_B.varargin_1_data[p01_car0_B.q0] =
                p01_car0_B.b_t_data_d[p01_car0_B.q0] *
                p01_car0_B.varargin_1_data[p01_car0_B.q0] + p01_car0_B.m;
            }
          } else {
            p01_car0_binary_expand_op(p01_car0_B.varargin_1_data,
              p01_car0_B.varargin_1_size, p01_car0_B.b_t_data_d,
              p01_car0_B.b_t_size, &p01_car0_B.traj, p01_car0_B.yk);
          }
        }
      }

      p01_car0_B.varargin_2_size[1] = p01_car0_B.tmp_size_idx_1;
      if (p01_car0_B.tmp_size_idx_1 != 0) {
        p01_car0_B.varargin_2_size[0] = 1;
        p01_car0_B.varargin_2_size[1] = p01_car0_B.tmp_size_idx_1;
        for (p01_car0_B.q0 = 0; p01_car0_B.q0 < p01_car0_B.tmp_size_idx_1;
             p01_car0_B.q0++) {
          p01_car0_B.varargin_2_data[p01_car0_B.q0] = p01_car0_B.traj.c[1];
        }

        for (p01_car0_B.yk = 0; p01_car0_B.yk < 5; p01_car0_B.yk++) {
          if (p01_car0_B.tmp_size_idx_1 == p01_car0_B.varargin_2_size[1]) {
            p01_car0_B.m = p01_car0_B.traj.c[((p01_car0_B.yk + 1) << 1) + 1];
            p01_car0_B.fPpsi_m = p01_car0_B.tmp_size_idx_1 - 1;
            p01_car0_B.varargin_2_size[0] = 1;
            p01_car0_B.varargin_2_size[1] = p01_car0_B.tmp_size_idx_1;
            p01_car0_B.scalarLB = (p01_car0_B.tmp_size_idx_1 / 4) << 2;
            p01_car0_B.vectorUB = p01_car0_B.scalarLB - 4;
            for (p01_car0_B.q0 = 0; p01_car0_B.q0 <= p01_car0_B.vectorUB;
                 p01_car0_B.q0 += 4) {
              tmp_0 = _mm_loadu_ps(&p01_car0_B.b_t_data_d[p01_car0_B.q0]);
              tmp = _mm_loadu_ps(&p01_car0_B.varargin_2_data[p01_car0_B.q0]);
              _mm_storeu_ps(&p01_car0_B.varargin_2_data[p01_car0_B.q0],
                            _mm_add_ps(_mm_mul_ps(tmp_0, tmp), _mm_set1_ps
                (p01_car0_B.m)));
            }

            for (p01_car0_B.q0 = p01_car0_B.scalarLB; p01_car0_B.q0 <=
                 p01_car0_B.fPpsi_m; p01_car0_B.q0++) {
              p01_car0_B.varargin_2_data[p01_car0_B.q0] =
                p01_car0_B.b_t_data_d[p01_car0_B.q0] *
                p01_car0_B.varargin_2_data[p01_car0_B.q0] + p01_car0_B.m;
            }
          } else {
            p01_car0_binary_expand_op_1(p01_car0_B.varargin_2_data,
              p01_car0_B.varargin_2_size, p01_car0_B.b_t_data_d,
              p01_car0_B.b_t_size, &p01_car0_B.traj, p01_car0_B.yk);
          }
        }
      }

      p01_car0_B.fPpsi_m = p01_car0_B.varargin_1_size[1];
      for (p01_car0_B.q0 = 0; p01_car0_B.q0 < p01_car0_B.fPpsi_m; p01_car0_B.q0
           ++) {
        p01_car0_B.pps[static_cast<int8_T>(p01_car0_B.tmp_data_o[p01_car0_B.q0])
          << 1] = p01_car0_B.varargin_1_data[p01_car0_B.q0];
      }

      p01_car0_B.fPpsi_m = p01_car0_B.varargin_2_size[1];
      for (p01_car0_B.q0 = 0; p01_car0_B.q0 < p01_car0_B.fPpsi_m; p01_car0_B.q0
           ++) {
        p01_car0_B.pps[(static_cast<int8_T>(p01_car0_B.tmp_data_o[p01_car0_B.q0])
                        << 1) + 1] = p01_car0_B.varargin_2_data[p01_car0_B.q0];
      }

      p01_car0_B.xreal0 += p01_car0_B.dxtraje;
      p01_car0_B.yk = 0;
      for (p01_car0_B.q0 = 0; p01_car0_B.q0 < 121; p01_car0_B.q0++) {
        p01_car0_B.m = m[p01_car0_B.q0];
        if ((p01_car0_B.xreal0 < p01_car0_B.m) && (p01_car0_B.xreal0 +
             p01_car0_B.dxm >= p01_car0_B.m)) {
          p01_car0_B.yk++;
        }
      }

      p01_car0_B.tmp_size_idx_1 = p01_car0_B.yk;
      p01_car0_B.yk = 0;
      for (p01_car0_B.q0 = 0; p01_car0_B.q0 < 121; p01_car0_B.q0++) {
        p01_car0_B.m = m[p01_car0_B.q0];
        if ((p01_car0_B.xreal0 < p01_car0_B.m) && (p01_car0_B.xreal0 +
             p01_car0_B.dxm >= p01_car0_B.m)) {
          p01_car0_B.tmp_data_b[p01_car0_B.yk] = p01_car0_B.q0;
          p01_car0_B.yk++;
        }
      }

      p01_car0_B.b_t_size[0] = 1;
      p01_car0_B.b_t_size[1] = p01_car0_B.tmp_size_idx_1;
      for (p01_car0_B.q0 = 0; p01_car0_B.q0 < p01_car0_B.tmp_size_idx_1;
           p01_car0_B.q0++) {
        p01_car0_B.b_t_data_d[p01_car0_B.q0] =
          (l[p01_car0_B.tmp_data_b[p01_car0_B.q0]] - p01_car0_B.xreal0) +
          p01_car0_B.x0;
      }

      if (p01_car0_B.tmp_size_idx_1 > 0) {
        for (p01_car0_B.q0 = 0; p01_car0_B.q0 < p01_car0_B.tmp_size_idx_1;
             p01_car0_B.q0++) {
          p01_car0_B.e_data[p01_car0_B.q0] = static_cast<int8_T>
            (p01_car0_B.tmp_data_b[p01_car0_B.q0]);
        }

        for (p01_car0_B.q0 = 0; p01_car0_B.q0 < 200; p01_car0_B.q0++) {
          p01_car0_B.track_lanes[p01_car0_B.q0] =
            p01_car0_B.track_lanes_idx_1_n.points[3 * p01_car0_B.q0];
        }

        p01_car0_B.b_t_data_k.set(&p01_car0_B.b_t_data_d[0],
          p01_car0_B.b_t_size[0], p01_car0_B.b_t_size[1]);
        p01_car0_mbc_ppval(p01_car0_B.track_lanes_idx_1_n.breakslen,
                           p01_car0_B.track_lanes,
                           p01_car0_B.track_lanes_idx_1_n.coefs,
                           p01_car0_B.b_t_data_k, p01_car0_B.fPpsi);
        for (p01_car0_B.q0 = 0; p01_car0_B.q0 < p01_car0_B.tmp_size_idx_1;
             p01_car0_B.q0++) {
          p01_car0_B.fPpsi_m = p01_car0_B.e_data[p01_car0_B.q0] << 1;
          p01_car0_B.pps[p01_car0_B.fPpsi_m] = p01_car0_B.fPpsi[p01_car0_B.q0 <<
            1];
          p01_car0_B.pps[p01_car0_B.fPpsi_m + 1] = p01_car0_B.fPpsi
            [(p01_car0_B.q0 << 1) + 1];
        }

        p01_car0_B.dxm = p01_car0_B.b_t_data_d[p01_car0_B.tmp_size_idx_1 - 1] -
          p01_car0_B.b_t_data_d[0];
        p01_car0_B.x0 += p01_car0_B.dxm;
        p01_car0_B.xreal0 += p01_car0_B.dxm;
        for (p01_car0_B.q0 = 0; p01_car0_B.q0 < 200; p01_car0_B.q0++) {
          p01_car0_B.track_lanes[p01_car0_B.q0] =
            p01_car0_B.track_lanes_idx_1_n.points[3 * p01_car0_B.q0];
        }

        p01_car0_mbc_ppval_fz(p01_car0_B.track_lanes_idx_1_n.breakslen,
                              p01_car0_B.track_lanes,
                              p01_car0_B.track_lanes_idx_1_n.coefs,
                              p01_car0_B.x0, p01_car0_B.s0, p01_car0_B.sd0,
                              p01_car0_B.sdd0);
        for (p01_car0_B.q0 = 0; p01_car0_B.q0 < 200; p01_car0_B.q0++) {
          p01_car0_B.track_lanes[p01_car0_B.q0] =
            p01_car0_B.track_lanes_idx_0_m.points[3 * p01_car0_B.q0];
        }

        p01_car0_B.x0 += p01_car0_B.xe;
        p01_car0_mbc_ppval_fz(p01_car0_B.track_lanes_idx_0_m.breakslen,
                              p01_car0_B.track_lanes,
                              p01_car0_B.track_lanes_idx_0_m.coefs,
                              p01_car0_B.x0, p01_car0_B.se, p01_car0_B.sde,
                              p01_car0_B.sdde);
        p01_car0_B.dxtraje = p01_car0_Poly5TrajPlanner_plan(&p01_car0_B.traj,
          p01_car0_B.s0, p01_car0_B.sd0, p01_car0_B.sdd0, p01_car0_B.se,
          p01_car0_B.sde, p01_car0_B.sdde);
        p01_car0_B.yk = 0;
        for (p01_car0_B.q0 = 0; p01_car0_B.q0 < 121; p01_car0_B.q0++) {
          p01_car0_B.m = m[p01_car0_B.q0];
          if ((p01_car0_B.xreal0 < p01_car0_B.m) && (p01_car0_B.xreal0 +
               p01_car0_B.dxtraje >= p01_car0_B.m)) {
            p01_car0_B.yk++;
          }
        }

        p01_car0_B.tmp_size_idx_1 = p01_car0_B.yk;
        p01_car0_B.yk = 0;
        for (p01_car0_B.q0 = 0; p01_car0_B.q0 < 121; p01_car0_B.q0++) {
          p01_car0_B.m = m[p01_car0_B.q0];
          if ((p01_car0_B.xreal0 < p01_car0_B.m) && (p01_car0_B.xreal0 +
               p01_car0_B.dxtraje >= p01_car0_B.m)) {
            p01_car0_B.tmp_data_bs[p01_car0_B.yk] = p01_car0_B.q0;
            p01_car0_B.yk++;
          }
        }

        p01_car0_B.b_t_size[0] = 1;
        p01_car0_B.b_t_size[1] = p01_car0_B.tmp_size_idx_1;
        for (p01_car0_B.q0 = 0; p01_car0_B.q0 < p01_car0_B.tmp_size_idx_1;
             p01_car0_B.q0++) {
          p01_car0_B.b_t_data_d[p01_car0_B.q0] =
            (l[p01_car0_B.tmp_data_bs[p01_car0_B.q0]] - p01_car0_B.xreal0) /
            p01_car0_B.traj.vref;
        }

        p01_car0_B.varargin_1_size[1] = p01_car0_B.tmp_size_idx_1;
        if (p01_car0_B.tmp_size_idx_1 != 0) {
          p01_car0_B.varargin_1_size[0] = 1;
          p01_car0_B.varargin_1_size[1] = p01_car0_B.tmp_size_idx_1;
          for (p01_car0_B.q0 = 0; p01_car0_B.q0 < p01_car0_B.tmp_size_idx_1;
               p01_car0_B.q0++) {
            p01_car0_B.varargin_1_data[p01_car0_B.q0] = p01_car0_B.traj.c[0];
          }

          for (p01_car0_B.yk = 0; p01_car0_B.yk < 5; p01_car0_B.yk++) {
            if (p01_car0_B.tmp_size_idx_1 == p01_car0_B.varargin_1_size[1]) {
              p01_car0_B.m = p01_car0_B.traj.c[(p01_car0_B.yk + 1) << 1];
              p01_car0_B.fPpsi_m = p01_car0_B.tmp_size_idx_1 - 1;
              p01_car0_B.varargin_1_size[0] = 1;
              p01_car0_B.varargin_1_size[1] = p01_car0_B.tmp_size_idx_1;
              p01_car0_B.scalarLB = (p01_car0_B.tmp_size_idx_1 / 4) << 2;
              p01_car0_B.vectorUB = p01_car0_B.scalarLB - 4;
              for (p01_car0_B.q0 = 0; p01_car0_B.q0 <= p01_car0_B.vectorUB;
                   p01_car0_B.q0 += 4) {
                tmp_0 = _mm_loadu_ps(&p01_car0_B.b_t_data_d[p01_car0_B.q0]);
                tmp = _mm_loadu_ps(&p01_car0_B.varargin_1_data[p01_car0_B.q0]);
                _mm_storeu_ps(&p01_car0_B.varargin_1_data[p01_car0_B.q0],
                              _mm_add_ps(_mm_mul_ps(tmp_0, tmp), _mm_set1_ps
                  (p01_car0_B.m)));
              }

              for (p01_car0_B.q0 = p01_car0_B.scalarLB; p01_car0_B.q0 <=
                   p01_car0_B.fPpsi_m; p01_car0_B.q0++) {
                p01_car0_B.varargin_1_data[p01_car0_B.q0] =
                  p01_car0_B.b_t_data_d[p01_car0_B.q0] *
                  p01_car0_B.varargin_1_data[p01_car0_B.q0] + p01_car0_B.m;
              }
            } else {
              p01_car0_binary_expand_op(p01_car0_B.varargin_1_data,
                p01_car0_B.varargin_1_size, p01_car0_B.b_t_data_d,
                p01_car0_B.b_t_size, &p01_car0_B.traj, p01_car0_B.yk);
            }
          }
        }

        p01_car0_B.varargin_2_size[1] = p01_car0_B.tmp_size_idx_1;
        if (p01_car0_B.tmp_size_idx_1 != 0) {
          p01_car0_B.varargin_2_size[0] = 1;
          p01_car0_B.varargin_2_size[1] = p01_car0_B.tmp_size_idx_1;
          for (p01_car0_B.q0 = 0; p01_car0_B.q0 < p01_car0_B.tmp_size_idx_1;
               p01_car0_B.q0++) {
            p01_car0_B.varargin_2_data[p01_car0_B.q0] = p01_car0_B.traj.c[1];
          }

          for (p01_car0_B.yk = 0; p01_car0_B.yk < 5; p01_car0_B.yk++) {
            if (p01_car0_B.tmp_size_idx_1 == p01_car0_B.varargin_2_size[1]) {
              p01_car0_B.m = p01_car0_B.traj.c[((p01_car0_B.yk + 1) << 1) + 1];
              p01_car0_B.fPpsi_m = p01_car0_B.tmp_size_idx_1 - 1;
              p01_car0_B.varargin_2_size[0] = 1;
              p01_car0_B.varargin_2_size[1] = p01_car0_B.tmp_size_idx_1;
              p01_car0_B.scalarLB = (p01_car0_B.tmp_size_idx_1 / 4) << 2;
              p01_car0_B.vectorUB = p01_car0_B.scalarLB - 4;
              for (p01_car0_B.q0 = 0; p01_car0_B.q0 <= p01_car0_B.vectorUB;
                   p01_car0_B.q0 += 4) {
                tmp_0 = _mm_loadu_ps(&p01_car0_B.b_t_data_d[p01_car0_B.q0]);
                tmp = _mm_loadu_ps(&p01_car0_B.varargin_2_data[p01_car0_B.q0]);
                _mm_storeu_ps(&p01_car0_B.varargin_2_data[p01_car0_B.q0],
                              _mm_add_ps(_mm_mul_ps(tmp_0, tmp), _mm_set1_ps
                  (p01_car0_B.m)));
              }

              for (p01_car0_B.q0 = p01_car0_B.scalarLB; p01_car0_B.q0 <=
                   p01_car0_B.fPpsi_m; p01_car0_B.q0++) {
                p01_car0_B.varargin_2_data[p01_car0_B.q0] =
                  p01_car0_B.b_t_data_d[p01_car0_B.q0] *
                  p01_car0_B.varargin_2_data[p01_car0_B.q0] + p01_car0_B.m;
              }
            } else {
              p01_car0_binary_expand_op_1(p01_car0_B.varargin_2_data,
                p01_car0_B.varargin_2_size, p01_car0_B.b_t_data_d,
                p01_car0_B.b_t_size, &p01_car0_B.traj, p01_car0_B.yk);
            }
          }
        }

        p01_car0_B.fPpsi_m = p01_car0_B.varargin_1_size[1];
        for (p01_car0_B.q0 = 0; p01_car0_B.q0 < p01_car0_B.fPpsi_m;
             p01_car0_B.q0++) {
          p01_car0_B.pps[static_cast<int8_T>
            (p01_car0_B.tmp_data_bs[p01_car0_B.q0]) << 1] =
            p01_car0_B.varargin_1_data[p01_car0_B.q0];
        }

        p01_car0_B.fPpsi_m = p01_car0_B.varargin_2_size[1];
        for (p01_car0_B.q0 = 0; p01_car0_B.q0 < p01_car0_B.fPpsi_m;
             p01_car0_B.q0++) {
          p01_car0_B.pps[(static_cast<int8_T>
                          (p01_car0_B.tmp_data_bs[p01_car0_B.q0]) << 1) + 1] =
            p01_car0_B.varargin_2_data[p01_car0_B.q0];
        }

        p01_car0_B.xreal0 += p01_car0_B.dxtraje;
      }

      p01_car0_B.yk = 0;
      for (p01_car0_B.q0 = 0; p01_car0_B.q0 < 121; p01_car0_B.q0++) {
        if (p01_car0_B.xreal0 < m[p01_car0_B.q0]) {
          p01_car0_B.yk++;
        }
      }

      p01_car0_B.tmp_size_idx_1 = p01_car0_B.yk;
      p01_car0_B.yk = 0;
      for (p01_car0_B.q0 = 0; p01_car0_B.q0 < 121; p01_car0_B.q0++) {
        if (p01_car0_B.xreal0 < m[p01_car0_B.q0]) {
          p01_car0_B.tmp_data_n[p01_car0_B.yk] = p01_car0_B.q0;
          p01_car0_B.yk++;
        }
      }

      p01_car0_B.b_t_size[0] = 1;
      p01_car0_B.b_t_size[1] = p01_car0_B.tmp_size_idx_1;
      for (p01_car0_B.q0 = 0; p01_car0_B.q0 < p01_car0_B.tmp_size_idx_1;
           p01_car0_B.q0++) {
        p01_car0_B.b_t_data_d[p01_car0_B.q0] =
          (l[p01_car0_B.tmp_data_n[p01_car0_B.q0]] - p01_car0_B.xreal0) +
          p01_car0_B.x0;
      }

      if (p01_car0_B.tmp_size_idx_1 != 0) {
        for (p01_car0_B.q0 = 0; p01_car0_B.q0 < p01_car0_B.tmp_size_idx_1;
             p01_car0_B.q0++) {
          p01_car0_B.e_data[p01_car0_B.q0] = static_cast<int8_T>
            (p01_car0_B.tmp_data_n[p01_car0_B.q0]);
        }

        for (p01_car0_B.q0 = 0; p01_car0_B.q0 < 200; p01_car0_B.q0++) {
          p01_car0_B.track_lanes[p01_car0_B.q0] =
            p01_car0_B.track_lanes_idx_0_m.points[3 * p01_car0_B.q0];
        }

        p01_car0_B.b_t_data_c.set(&p01_car0_B.b_t_data_d[0],
          p01_car0_B.b_t_size[0], p01_car0_B.b_t_size[1]);
        p01_car0_mbc_ppval(p01_car0_B.track_lanes_idx_0_m.breakslen,
                           p01_car0_B.track_lanes,
                           p01_car0_B.track_lanes_idx_0_m.coefs,
                           p01_car0_B.b_t_data_c, p01_car0_B.fPpsi);
        for (p01_car0_B.q0 = 0; p01_car0_B.q0 < p01_car0_B.tmp_size_idx_1;
             p01_car0_B.q0++) {
          p01_car0_B.fPpsi_m = p01_car0_B.e_data[p01_car0_B.q0] << 1;
          p01_car0_B.pps[p01_car0_B.fPpsi_m] = p01_car0_B.fPpsi[p01_car0_B.q0 <<
            1];
          p01_car0_B.pps[p01_car0_B.fPpsi_m + 1] = p01_car0_B.fPpsi
            [(p01_car0_B.q0 << 1) + 1];
        }
      }

      p01_car0_spline(p01_car0_B.pps, p01_car0_B.expl_temp_l,
                      p01_car0_B.pp_coefs);
      for (p01_car0_B.q0 = 0; p01_car0_B.q0 < 121; p01_car0_B.q0++) {
        b_self->points[3 * p01_car0_B.q0] = m[p01_car0_B.q0];
      }

      for (p01_car0_B.q0 = 0; p01_car0_B.q0 < 121; p01_car0_B.q0++) {
        p01_car0_B.yk = p01_car0_B.q0 << 1;
        b_self->points[3 * p01_car0_B.q0 + 1] = p01_car0_B.pps[p01_car0_B.yk];
        b_self->points[3 * p01_car0_B.q0 + 2] = p01_car0_B.pps[p01_car0_B.yk + 1];
      }

      for (p01_car0_B.q0 = 0; p01_car0_B.q0 < 4; p01_car0_B.q0++) {
        for (p01_car0_B.yk = 0; p01_car0_B.yk < 120; p01_car0_B.yk++) {
          p01_car0_B.fPpsi_m = (p01_car0_B.yk << 1) + 240 * p01_car0_B.q0;
          b_self->coefs[p01_car0_B.fPpsi_m] =
            p01_car0_B.pp_coefs[p01_car0_B.fPpsi_m];
        }
      }

      for (p01_car0_B.q0 = 0; p01_car0_B.q0 < 4; p01_car0_B.q0++) {
        for (p01_car0_B.yk = 0; p01_car0_B.yk < 120; p01_car0_B.yk++) {
          p01_car0_B.fPpsi_m = ((p01_car0_B.yk << 1) + 240 * p01_car0_B.q0) + 1;
          b_self->coefs[p01_car0_B.fPpsi_m] =
            p01_car0_B.pp_coefs[p01_car0_B.fPpsi_m];
        }
      }
    }

    p01_car0_B.b_n = self->nPaths;
    if (p01_car0_B.b_n < 1) {
      p01_car0_B.b_n = 0;
    }

    p01_car0_B.validateOrder.set_size(1, p01_car0_B.b_n);
    if (p01_car0_B.b_n > 0) {
      p01_car0_B.validateOrder[0] = 1;
      p01_car0_B.yk = 1;
      for (p01_car0_B.q0 = 2; p01_car0_B.q0 <= p01_car0_B.b_n; p01_car0_B.q0++)
      {
        p01_car0_B.yk++;
        p01_car0_B.validateOrder[p01_car0_B.q0 - 1] = p01_car0_B.yk;
      }
    }

    p01_car0_B.b_n = self->nPaths;
    p01_car0_B.yk = 0;
    exitg1 = false;
    while ((!exitg1) && (p01_car0_B.yk <= p01_car0_B.b_n - 1)) {
      p01_car0_B.q0 = static_cast<int32_T>(carid + 1U);
      if (carid + 1U > 255U) {
        p01_car0_B.q0 = 255;
      }

      p01_c_Poly5PathPlanner_validate(self->
        paths[p01_car0_B.validateOrder[p01_car0_B.yk] - 1], poses[p01_car0_B.q0
        - 1].v, foreignPoses_t, foreignPoses_s, foreignPoses_psi, &p01_car0_B.te,
        &p01_car0_B.kappaValid, &p01_car0_B.gridValid);
      if (p01_car0_B.kappaValid && p01_car0_B.gridValid) {
        self->currentPath = p01_car0_B.validateOrder[p01_car0_B.yk];
        b_self = self->paths[p01_car0_B.validateOrder[p01_car0_B.yk] - 1];
        for (p01_car0_B.q0 = 0; p01_car0_B.q0 < 363; p01_car0_B.q0++) {
          points[p01_car0_B.q0] = b_self->points[p01_car0_B.q0];
        }

        for (p01_car0_B.q0 = 0; p01_car0_B.q0 < 960; p01_car0_B.q0++) {
          coefs[p01_car0_B.q0] = b_self->coefs[p01_car0_B.q0];
        }

        *valid = true;
        exitg1 = true;
      } else {
        p01_car0_B.yk++;
      }
    }
  }
}

// Function for MATLAB Function: '<S6>/Local Planner'
void p01_car0::p01_Poly5LaneChangePlanner_plan(Mbc_Poly5LaneChangePlanner_p0_T
  *self, uint8_T carid, const SL_Bus_mbmadmsgs_CarOutputsExt poses[2], real32_T
  lookbackLength, real_T maneuvertime, real32_T points[363], real32_T coefs[960],
  boolean_T *valid, coder::array<real32_T, 2U> &foreignPoses_t, coder::array<
  real32_T, 2U> &foreignPoses_s, coder::array<real32_T, 2U> &foreignPoses_psi,
  boolean_T *newPath)
{
  static const real32_T h[121]{ 0.0F, 0.05F, 0.1F, 0.15F, 0.2F, 0.25F, 0.3F,
    0.35F, 0.4F, 0.45F, 0.5F, 0.55F, 0.6F, 0.65F, 0.7F, 0.75F, 0.8F, 0.85F, 0.9F,
    0.95F, 1.0F, 1.05F, 1.1F, 1.15F, 1.2F, 1.25F, 1.3F, 1.35F, 1.4F, 1.45F, 1.5F,
    1.55F, 1.6F, 1.65F, 1.7F, 1.75F, 1.8F, 1.85F, 1.9F, 1.95F, 2.0F, 2.05F, 2.1F,
    2.15F, 2.2F, 2.25F, 2.3F, 2.35F, 2.4F, 2.45F, 2.5F, 2.55F, 2.6F, 2.65F, 2.7F,
    2.75F, 2.8F, 2.85F, 2.9F, 2.95F, 3.0F, 3.05F, 3.1F, 3.15F, 3.2F, 3.25F, 3.3F,
    3.35F, 3.4F, 3.45F, 3.5F, 3.55F, 3.6F, 3.65F, 3.7F, 3.75F, 3.8F, 3.85F, 3.9F,
    3.95F, 4.0F, 4.05F, 4.1F, 4.15F, 4.2F, 4.25F, 4.3F, 4.35F, 4.4F, 4.45F, 4.5F,
    4.55F, 4.6F, 4.65F, 4.7F, 4.75F, 4.8F, 4.85F, 4.9F, 4.95F, 5.0F, 5.05F, 5.1F,
    5.15F, 5.2F, 5.25F, 5.3F, 5.35F, 5.4F, 5.45F, 5.5F, 5.55F, 5.6F, 5.65F, 5.7F,
    5.75F, 5.8F, 5.85F, 5.9F, 5.95F, 6.0F };

  static const real32_T j[121]{ 0.0F, 0.05F, 0.1F, 0.15F, 0.2F, 0.25F, 0.3F,
    0.35F, 0.4F, 0.45F, 0.5F, 0.55F, 0.6F, 0.65F, 0.7F, 0.75F, 0.8F, 0.85F, 0.9F,
    0.95F, 1.0F, 1.05F, 1.1F, 1.15F, 1.2F, 1.25F, 1.3F, 1.35F, 1.4F, 1.45F, 1.5F,
    1.55F, 1.6F, 1.65F, 1.7F, 1.75F, 1.8F, 1.85F, 1.9F, 1.95F, 2.0F, 2.05F, 2.1F,
    2.15F, 2.2F, 2.25F, 2.3F, 2.35F, 2.4F, 2.45F, 2.5F, 2.55F, 2.6F, 2.65F, 2.7F,
    2.75F, 2.8F, 2.85F, 2.9F, 2.95F, 3.0F, 3.05F, 3.1F, 3.15F, 3.2F, 3.25F, 3.3F,
    3.35F, 3.4F, 3.45F, 3.5F, 3.55F, 3.6F, 3.65F, 3.7F, 3.75F, 3.8F, 3.85F, 3.9F,
    3.95F, 4.0F, 4.05F, 4.1F, 4.15F, 4.2F, 4.25F, 4.3F, 4.35F, 4.4F, 4.45F, 4.5F,
    4.55F, 4.6F, 4.65F, 4.7F, 4.75F, 4.8F, 4.85F, 4.9F, 4.95F, 5.0F, 5.05F, 5.1F,
    5.15F, 5.2F, 5.25F, 5.3F, 5.35F, 5.4F, 5.45F, 5.5F, 5.55F, 5.6F, 5.65F, 5.7F,
    5.75F, 5.8F, 5.85F, 5.9F, 5.95F, 6.0F };

  static const real32_T m[8]{ 2.0F, 1.71428573F, 1.42857146F, 1.14285707F,
    0.857142806F, 0.571428537F, 0.285714269F, 0.0F };

  __m128 tmp;
  __m128 tmp_0;
  Mbc_Poly5PathPlanner_p01_car0_T *b_self;
  boolean_T exitg1;
  boolean_T guard1;
  p01_car0_B.q0_d = static_cast<int32_T>(carid + 1U);
  if (carid + 1U > 255U) {
    p01_car0_B.q0_d = 255;
  }

  if (poses[p01_car0_B.q0_d - 1].v == 0.0F) {
    p01_car0_B.te_h = 1.0F;
  } else {
    p01_car0_B.q0_d = static_cast<int32_T>(carid + 1U);
    if (carid + 1U > 255U) {
      p01_car0_B.q0_d = 255;
    }

    p01_car0_B.te_h = 6.0F / poses[p01_car0_B.q0_d - 1].v;
  }

  *valid = false;
  p01_car0_Grid_updateDynamic(&self->grid, carid, poses);
  p01_car0_B.q0_d = static_cast<int32_T>(carid + 1U);
  if (carid + 1U > 255U) {
    p01_car0_B.q0_d = 255;
  }

  p01_car0_B.yk_g = static_cast<int32_T>(carid + 1U);
  if (carid + 1U > 255U) {
    p01_car0_B.yk_g = 255;
  }

  p01_car0_ObsGrid_update(&self->obsgrid, poses[p01_car0_B.q0_d - 1].s,
    poses[p01_car0_B.yk_g - 1].psi);
  p01_car0_B.q0_d = static_cast<int32_T>(carid + 1U);
  if (carid + 1U > 255U) {
    p01_car0_B.q0_d = 255;
  }

  p01_car0_B.expl_temp_n = poses[p01_car0_B.q0_d - 1];
  if (std::isnan(p01_car0_B.te_h)) {
    p01_car0_B.t_b.set_size(1, 1);
    p01_car0_B.t_b[0] = (rtNaNF);
  } else if (p01_car0_B.te_h < 0.0F) {
    p01_car0_B.t_b.set_size(1, 0);
  } else {
    p01_car0_eml_float_colon(p01_car0_B.te_h, p01_car0_B.t_b);
  }

  foreignPoses_s.set_size(2, p01_car0_B.t_b.size(1));
  p01_car0_B.yk_g = p01_car0_B.t_b.size(1) << 1;
  p01_car0_B.fPpsi_p.set_size(2, p01_car0_B.t_b.size(1));
  for (p01_car0_B.q0_d = 0; p01_car0_B.q0_d < p01_car0_B.yk_g; p01_car0_B.q0_d++)
  {
    foreignPoses_s[p01_car0_B.q0_d] = 0.0F;
    p01_car0_B.fPpsi_p[p01_car0_B.q0_d] = 0.0F;
  }

  if (p01_car0_B.t_b.size(1) == 0) {
    p01_car0_B.fPpsi_n = 0;
  } else if (p01_car0_B.t_b.size(1) < 2) {
    p01_car0_B.fPpsi_n = 2;
  } else {
    p01_car0_B.fPpsi_n = p01_car0_B.t_b.size(1);
  }

  for (p01_car0_B.b_n_a = 0; p01_car0_B.b_n_a < p01_car0_B.fPpsi_n;
       p01_car0_B.b_n_a++) {
    p01_car0_B.q0_d = static_cast<int32_T>(carid + 1U);
    if (carid + 1U > 255U) {
      p01_car0_B.q0_d = 255;
    }

    foreignPoses_s[p01_car0_B.b_n_a << 1] = poses[p01_car0_B.q0_d - 1].s[0];
    p01_car0_B.q0_d = static_cast<int32_T>(carid + 1U);
    if (carid + 1U > 255U) {
      p01_car0_B.q0_d = 255;
    }

    foreignPoses_s[1 + (p01_car0_B.b_n_a << 1)] = poses[p01_car0_B.q0_d - 1].s[1];
    p01_car0_B.q0_d = static_cast<int32_T>(carid + 1U);
    if (carid + 1U > 255U) {
      p01_car0_B.q0_d = 255;
    }

    p01_car0_B.fPpsi_p[p01_car0_B.b_n_a] = poses[p01_car0_B.q0_d - 1].psi;
  }

  foreignPoses_t.set_size(1, p01_car0_B.t_b.size(1));
  p01_car0_B.fPpsi_n = p01_car0_B.t_b.size(1);
  for (p01_car0_B.q0_d = 0; p01_car0_B.q0_d < p01_car0_B.fPpsi_n;
       p01_car0_B.q0_d++) {
    foreignPoses_t[p01_car0_B.q0_d] = p01_car0_B.t_b[p01_car0_B.q0_d];
  }

  foreignPoses_psi.set_size(2, p01_car0_B.fPpsi_p.size(1));
  for (p01_car0_B.q0_d = 0; p01_car0_B.q0_d < p01_car0_B.yk_g; p01_car0_B.q0_d++)
  {
    foreignPoses_psi[p01_car0_B.q0_d] = p01_car0_B.fPpsi_p[p01_car0_B.q0_d];
  }

  for (p01_car0_B.b_n_a = 0; p01_car0_B.b_n_a < 2; p01_car0_B.b_n_a++) {
    p01_car0_B.q0_d = static_cast<int32_T>(carid + 1U);
    if (carid + 1U > 255U) {
      p01_car0_B.q0_d = 255;
    }

    if (p01_car0_B.b_n_a + 1 != p01_car0_B.q0_d) {
      Poly5LaneChangePlanner_predictF(self, poses[p01_car0_B.b_n_a].s,
        poses[p01_car0_B.b_n_a].psi, poses[p01_car0_B.b_n_a].v, p01_car0_B.te_h,
        maneuvertime, foreignPoses_t, foreignPoses_s, p01_car0_B.t_b);
      p01_car0_B.yk_g = p01_car0_B.t_b.size(1);
      foreignPoses_psi.set_size(1, p01_car0_B.t_b.size(1));
      for (p01_car0_B.q0_d = 0; p01_car0_B.q0_d < p01_car0_B.yk_g;
           p01_car0_B.q0_d++) {
        foreignPoses_psi[p01_car0_B.q0_d] = p01_car0_B.t_b[p01_car0_B.q0_d];
      }
    }
  }

  guard1 = false;
  if (self->currentPath >= 2) {
    p01_car0_B.q0_d = static_cast<int32_T>(carid + 1U);
    if (carid + 1U > 255U) {
      p01_car0_B.q0_d = 255;
    }

    p01_c_Poly5PathPlanner_validate(self->paths[self->currentPath - 1],
      poses[p01_car0_B.q0_d - 1].v, foreignPoses_t, foreignPoses_s,
      foreignPoses_psi, &p01_car0_B.te_h, &p01_car0_B.kappaValid_f,
      &p01_car0_B.gridValid_n);
    b_self = self->paths[self->currentPath - 1];
    for (p01_car0_B.q0_d = 0; p01_car0_B.q0_d < 363; p01_car0_B.q0_d++) {
      points[p01_car0_B.q0_d] = b_self->points[p01_car0_B.q0_d];
    }

    for (p01_car0_B.q0_d = 0; p01_car0_B.q0_d < 960; p01_car0_B.q0_d++) {
      coefs[p01_car0_B.q0_d] = b_self->coefs[p01_car0_B.q0_d];
    }

    p01_car0_B.te_h = p01_ca_mbc_spline_get_nearest_m(points, coefs,
      p01_car0_B.expl_temp_n.s) - lookbackLength;
    if (p01_car0_B.kappaValid_f && p01_car0_B.gridValid_n) {
      p01_car0_B.q0_d = self->currentPath;
      if (p01_car0_B.q0_d < -2147483647) {
        p01_car0_B.q0_d = MIN_int32_T;
      } else {
        p01_car0_B.q0_d--;
      }

      if ((p01_car0_B.te_h + 0.4F >= m[p01_car0_B.q0_d - 1]) && (p01_car0_B.te_h
           + 0.8F <= points[360])) {
        *valid = true;
        *newPath = false;
      } else {
        guard1 = true;
      }
    } else {
      guard1 = true;
    }
  } else {
    guard1 = true;
  }

  if (guard1) {
    *newPath = true;
    p01_car0_B.te_h = p01_car0_mbc_spline_get_nearest(self->track.lanes[1].
      breakslen, self->track.lanes[1].points, self->track.lanes[1].coefs,
      self->track.lanes[1].periodic, p01_car0_B.expl_temp_n.s) - lookbackLength;
    b_self = self->paths[0];
    p01_car0_B.track_lanes_idx_1 = self->track.lanes[1];
    b_self->xEndValidate = 6.0F;
    for (p01_car0_B.q0_d = 0; p01_car0_B.q0_d < 200; p01_car0_B.q0_d++) {
      p01_car0_B.track_lanes_g[p01_car0_B.q0_d] =
        p01_car0_B.track_lanes_idx_1.points[3 * p01_car0_B.q0_d];
    }

    for (p01_car0_B.q0_d = 0; p01_car0_B.q0_d <= 116; p01_car0_B.q0_d += 4) {
      tmp_0 = _mm_loadu_ps(&h[p01_car0_B.q0_d]);
      _mm_storeu_ps(&p01_car0_B.xpose_f[p01_car0_B.q0_d], _mm_add_ps(_mm_set1_ps
        (p01_car0_B.te_h), tmp_0));
    }

    for (p01_car0_B.q0_d = 120; p01_car0_B.q0_d < 121; p01_car0_B.q0_d++) {
      p01_car0_B.xpose_f[p01_car0_B.q0_d] = p01_car0_B.te_h + h[p01_car0_B.q0_d];
    }

    p01_car0_mbc_ppval_f(p01_car0_B.track_lanes_idx_1.breakslen,
                         p01_car0_B.track_lanes_g,
                         p01_car0_B.track_lanes_idx_1.coefs, p01_car0_B.xpose_f,
                         p01_car0_B.pps_j);
    p01_car0_spline(p01_car0_B.pps_j, p01_car0_B.expl_temp_d,
                    p01_car0_B.pp_coefs_p);
    for (p01_car0_B.q0_d = 0; p01_car0_B.q0_d < 121; p01_car0_B.q0_d++) {
      b_self->points[3 * p01_car0_B.q0_d] = h[p01_car0_B.q0_d];
    }

    for (p01_car0_B.q0_d = 0; p01_car0_B.q0_d < 121; p01_car0_B.q0_d++) {
      p01_car0_B.yk_g = p01_car0_B.q0_d << 1;
      b_self->points[3 * p01_car0_B.q0_d + 1] = p01_car0_B.pps_j[p01_car0_B.yk_g];
      b_self->points[3 * p01_car0_B.q0_d + 2] = p01_car0_B.pps_j[p01_car0_B.yk_g
        + 1];
    }

    for (p01_car0_B.q0_d = 0; p01_car0_B.q0_d < 4; p01_car0_B.q0_d++) {
      for (p01_car0_B.yk_g = 0; p01_car0_B.yk_g < 120; p01_car0_B.yk_g++) {
        p01_car0_B.fPpsi_n = (p01_car0_B.yk_g << 1) + 240 * p01_car0_B.q0_d;
        b_self->coefs[p01_car0_B.fPpsi_n] =
          p01_car0_B.pp_coefs_p[p01_car0_B.fPpsi_n];
      }
    }

    for (p01_car0_B.q0_d = 0; p01_car0_B.q0_d < 4; p01_car0_B.q0_d++) {
      for (p01_car0_B.yk_g = 0; p01_car0_B.yk_g < 120; p01_car0_B.yk_g++) {
        p01_car0_B.fPpsi_n = ((p01_car0_B.yk_g << 1) + 240 * p01_car0_B.q0_d) +
          1;
        b_self->coefs[p01_car0_B.fPpsi_n] =
          p01_car0_B.pp_coefs_p[p01_car0_B.fPpsi_n];
      }
    }

    b_self = self->paths[0];
    for (p01_car0_B.q0_d = 0; p01_car0_B.q0_d < 363; p01_car0_B.q0_d++) {
      points[p01_car0_B.q0_d] = b_self->points[p01_car0_B.q0_d];
    }

    for (p01_car0_B.q0_d = 0; p01_car0_B.q0_d < 960; p01_car0_B.q0_d++) {
      coefs[p01_car0_B.q0_d] = b_self->coefs[p01_car0_B.q0_d];
    }

    for (p01_car0_B.b_n_a = 0; p01_car0_B.b_n_a < 8; p01_car0_B.b_n_a++) {
      p01_car0_B.xe_c = 0.0F;
      p01_car0_B.q0_d = static_cast<int32_T>(carid + 1U);
      if (carid + 1U > 255U) {
        p01_car0_B.q0_d = 255;
      }

      if (p01_car0_B.q0_d != 1) {
        if (poses[0].v >= 0.4F) {
          p01_car0_B.xe_c = 1.25F;
        } else if (poses[0].s[0] > 1.1F) {
          p01_car0_B.xe_c = 1.25F;
        } else {
          p01_car0_B.xe_c = 0.75F;
        }
      }

      p01_car0_B.q0_d = static_cast<int32_T>(carid + 1U);
      if (carid + 1U > 255U) {
        p01_car0_B.q0_d = 255;
      }

      if (p01_car0_B.q0_d != 2) {
        if (poses[1].v >= 0.4F) {
          p01_car0_B.xe_c = 1.25F;
        } else if (poses[1].s[0] > 1.1F) {
          p01_car0_B.xe_c = 1.25F;
        } else {
          p01_car0_B.xe_c = 0.75F;
        }
      }

      b_self = self->paths[p01_car0_B.b_n_a + 1];
      p01_car0_B.dxArr_idx_0 = m[p01_car0_B.b_n_a];
      p01_car0_B.track_lanes_idx_0 = self->track.lanes[0];
      p01_car0_B.track_lanes_idx_1 = self->track.lanes[1];
      b_self->xEndValidate = 6.0F;
      std::memset(&p01_car0_B.pps_j[0], 0, 242U * sizeof(real32_T));
      p01_car0_B.yk_g = 0;
      for (p01_car0_B.q0_d = 0; p01_car0_B.q0_d < 121; p01_car0_B.q0_d++) {
        if (p01_car0_B.dxArr_idx_0 >= h[p01_car0_B.q0_d]) {
          p01_car0_B.yk_g++;
        }
      }

      p01_car0_B.tmp_size_idx_1_f = p01_car0_B.yk_g;
      p01_car0_B.yk_g = 0;
      for (p01_car0_B.q0_d = 0; p01_car0_B.q0_d < 121; p01_car0_B.q0_d++) {
        if (p01_car0_B.dxArr_idx_0 >= h[p01_car0_B.q0_d]) {
          p01_car0_B.tmp_data_e[p01_car0_B.yk_g] = p01_car0_B.q0_d;
          p01_car0_B.yk_g++;
        }
      }

      for (p01_car0_B.q0_d = 0; p01_car0_B.q0_d < p01_car0_B.tmp_size_idx_1_f;
           p01_car0_B.q0_d++) {
        p01_car0_B.e_data_j[p01_car0_B.q0_d] = static_cast<int8_T>
          (p01_car0_B.tmp_data_e[p01_car0_B.q0_d]);
      }

      for (p01_car0_B.q0_d = 0; p01_car0_B.q0_d < 200; p01_car0_B.q0_d++) {
        p01_car0_B.track_lanes_g[p01_car0_B.q0_d] =
          p01_car0_B.track_lanes_idx_1.points[3 * p01_car0_B.q0_d];
      }

      p01_car0_B.b_t_size_m[0] = 1;
      p01_car0_B.b_t_size_m[1] = p01_car0_B.tmp_size_idx_1_f;
      for (p01_car0_B.q0_d = 0; p01_car0_B.q0_d < p01_car0_B.tmp_size_idx_1_f;
           p01_car0_B.q0_d++) {
        p01_car0_B.b_t_data_l[p01_car0_B.q0_d] =
          j[p01_car0_B.tmp_data_e[p01_car0_B.q0_d]] + p01_car0_B.te_h;
      }

      p01_car0_B.b_t_data_f.set(&p01_car0_B.b_t_data_l[0],
        p01_car0_B.b_t_size_m[0], p01_car0_B.b_t_size_m[1]);
      p01_car0_mbc_ppval(p01_car0_B.track_lanes_idx_1.breakslen,
                         p01_car0_B.track_lanes_g,
                         p01_car0_B.track_lanes_idx_1.coefs,
                         p01_car0_B.b_t_data_f, p01_car0_B.fPpsi_p);
      for (p01_car0_B.q0_d = 0; p01_car0_B.q0_d < p01_car0_B.tmp_size_idx_1_f;
           p01_car0_B.q0_d++) {
        p01_car0_B.fPpsi_n = p01_car0_B.e_data_j[p01_car0_B.q0_d] << 1;
        p01_car0_B.pps_j[p01_car0_B.fPpsi_n] =
          p01_car0_B.fPpsi_p[p01_car0_B.q0_d << 1];
        p01_car0_B.pps_j[p01_car0_B.fPpsi_n + 1] = p01_car0_B.fPpsi_p
          [(p01_car0_B.q0_d << 1) + 1];
      }

      p01_car0_B.x0_k = p01_car0_B.te_h + p01_car0_B.dxArr_idx_0;
      for (p01_car0_B.q0_d = 0; p01_car0_B.q0_d < 200; p01_car0_B.q0_d++) {
        p01_car0_B.track_lanes_g[p01_car0_B.q0_d] =
          p01_car0_B.track_lanes_idx_1.points[3 * p01_car0_B.q0_d];
      }

      p01_car0_mbc_ppval_fz(p01_car0_B.track_lanes_idx_1.breakslen,
                            p01_car0_B.track_lanes_g,
                            p01_car0_B.track_lanes_idx_1.coefs, p01_car0_B.x0_k,
                            p01_car0_B.s0_i, p01_car0_B.sd0_f, p01_car0_B.sdd0_i);
      for (p01_car0_B.q0_d = 0; p01_car0_B.q0_d < 200; p01_car0_B.q0_d++) {
        p01_car0_B.track_lanes_g[p01_car0_B.q0_d] =
          p01_car0_B.track_lanes_idx_0.points[3 * p01_car0_B.q0_d];
      }

      p01_car0_B.xe_c += p01_car0_B.x0_k;
      p01_car0_mbc_ppval_fz(p01_car0_B.track_lanes_idx_0.breakslen,
                            p01_car0_B.track_lanes_g,
                            p01_car0_B.track_lanes_idx_0.coefs, p01_car0_B.xe_c,
                            p01_car0_B.se_f, p01_car0_B.sde_g, p01_car0_B.sdde_c);
      p01_car0_B.x0_k = p01_car0_Poly5TrajPlanner_plan(&p01_car0_B.traj_o,
        p01_car0_B.s0_i, p01_car0_B.sd0_f, p01_car0_B.sdd0_i, p01_car0_B.se_f,
        p01_car0_B.sde_g, p01_car0_B.sdde_c);
      p01_car0_B.yk_g = 0;
      for (p01_car0_B.q0_d = 0; p01_car0_B.q0_d < 121; p01_car0_B.q0_d++) {
        p01_car0_B.h = h[p01_car0_B.q0_d];
        if ((p01_car0_B.dxArr_idx_0 < p01_car0_B.h) && (p01_car0_B.dxArr_idx_0 +
             p01_car0_B.x0_k >= p01_car0_B.h)) {
          p01_car0_B.yk_g++;
        }
      }

      p01_car0_B.tmp_size_idx_1_f = p01_car0_B.yk_g;
      p01_car0_B.yk_g = 0;
      for (p01_car0_B.q0_d = 0; p01_car0_B.q0_d < 121; p01_car0_B.q0_d++) {
        p01_car0_B.h = h[p01_car0_B.q0_d];
        if ((p01_car0_B.dxArr_idx_0 < p01_car0_B.h) && (p01_car0_B.dxArr_idx_0 +
             p01_car0_B.x0_k >= p01_car0_B.h)) {
          p01_car0_B.tmp_data_bj[p01_car0_B.yk_g] = p01_car0_B.q0_d;
          p01_car0_B.yk_g++;
        }
      }

      p01_car0_B.b_t_size_m[0] = 1;
      p01_car0_B.b_t_size_m[1] = p01_car0_B.tmp_size_idx_1_f;
      for (p01_car0_B.q0_d = 0; p01_car0_B.q0_d < p01_car0_B.tmp_size_idx_1_f;
           p01_car0_B.q0_d++) {
        p01_car0_B.b_t_data_l[p01_car0_B.q0_d] =
          (j[p01_car0_B.tmp_data_bj[p01_car0_B.q0_d]] - p01_car0_B.dxArr_idx_0) /
          p01_car0_B.traj_o.vref;
      }

      p01_car0_B.varargin_1_size_c[1] = p01_car0_B.tmp_size_idx_1_f;
      if (p01_car0_B.tmp_size_idx_1_f != 0) {
        p01_car0_B.varargin_1_size_c[0] = 1;
        p01_car0_B.varargin_1_size_c[1] = p01_car0_B.tmp_size_idx_1_f;
        for (p01_car0_B.q0_d = 0; p01_car0_B.q0_d < p01_car0_B.tmp_size_idx_1_f;
             p01_car0_B.q0_d++) {
          p01_car0_B.varargin_1_data_h[p01_car0_B.q0_d] = p01_car0_B.traj_o.c[0];
        }

        for (p01_car0_B.yk_g = 0; p01_car0_B.yk_g < 5; p01_car0_B.yk_g++) {
          if (p01_car0_B.tmp_size_idx_1_f == p01_car0_B.varargin_1_size_c[1]) {
            p01_car0_B.h = p01_car0_B.traj_o.c[(p01_car0_B.yk_g + 1) << 1];
            p01_car0_B.fPpsi_n = p01_car0_B.tmp_size_idx_1_f - 1;
            p01_car0_B.varargin_1_size_c[0] = 1;
            p01_car0_B.varargin_1_size_c[1] = p01_car0_B.tmp_size_idx_1_f;
            p01_car0_B.scalarLB_n = (p01_car0_B.tmp_size_idx_1_f / 4) << 2;
            p01_car0_B.vectorUB_c = p01_car0_B.scalarLB_n - 4;
            for (p01_car0_B.q0_d = 0; p01_car0_B.q0_d <= p01_car0_B.vectorUB_c;
                 p01_car0_B.q0_d += 4) {
              tmp_0 = _mm_loadu_ps(&p01_car0_B.b_t_data_l[p01_car0_B.q0_d]);
              tmp = _mm_loadu_ps(&p01_car0_B.varargin_1_data_h[p01_car0_B.q0_d]);
              _mm_storeu_ps(&p01_car0_B.varargin_1_data_h[p01_car0_B.q0_d],
                            _mm_add_ps(_mm_mul_ps(tmp_0, tmp), _mm_set1_ps
                (p01_car0_B.h)));
            }

            for (p01_car0_B.q0_d = p01_car0_B.scalarLB_n; p01_car0_B.q0_d <=
                 p01_car0_B.fPpsi_n; p01_car0_B.q0_d++) {
              p01_car0_B.varargin_1_data_h[p01_car0_B.q0_d] =
                p01_car0_B.b_t_data_l[p01_car0_B.q0_d] *
                p01_car0_B.varargin_1_data_h[p01_car0_B.q0_d] + p01_car0_B.h;
            }
          } else {
            p01_car0_binary_expand_op(p01_car0_B.varargin_1_data_h,
              p01_car0_B.varargin_1_size_c, p01_car0_B.b_t_data_l,
              p01_car0_B.b_t_size_m, &p01_car0_B.traj_o, p01_car0_B.yk_g);
          }
        }
      }

      p01_car0_B.varargin_2_size_f[1] = p01_car0_B.tmp_size_idx_1_f;
      if (p01_car0_B.tmp_size_idx_1_f != 0) {
        p01_car0_B.varargin_2_size_f[0] = 1;
        p01_car0_B.varargin_2_size_f[1] = p01_car0_B.tmp_size_idx_1_f;
        for (p01_car0_B.q0_d = 0; p01_car0_B.q0_d < p01_car0_B.tmp_size_idx_1_f;
             p01_car0_B.q0_d++) {
          p01_car0_B.varargin_2_data_b[p01_car0_B.q0_d] = p01_car0_B.traj_o.c[1];
        }

        for (p01_car0_B.yk_g = 0; p01_car0_B.yk_g < 5; p01_car0_B.yk_g++) {
          if (p01_car0_B.tmp_size_idx_1_f == p01_car0_B.varargin_2_size_f[1]) {
            p01_car0_B.h = p01_car0_B.traj_o.c[((p01_car0_B.yk_g + 1) << 1) + 1];
            p01_car0_B.fPpsi_n = p01_car0_B.tmp_size_idx_1_f - 1;
            p01_car0_B.varargin_2_size_f[0] = 1;
            p01_car0_B.varargin_2_size_f[1] = p01_car0_B.tmp_size_idx_1_f;
            p01_car0_B.scalarLB_n = (p01_car0_B.tmp_size_idx_1_f / 4) << 2;
            p01_car0_B.vectorUB_c = p01_car0_B.scalarLB_n - 4;
            for (p01_car0_B.q0_d = 0; p01_car0_B.q0_d <= p01_car0_B.vectorUB_c;
                 p01_car0_B.q0_d += 4) {
              tmp_0 = _mm_loadu_ps(&p01_car0_B.b_t_data_l[p01_car0_B.q0_d]);
              tmp = _mm_loadu_ps(&p01_car0_B.varargin_2_data_b[p01_car0_B.q0_d]);
              _mm_storeu_ps(&p01_car0_B.varargin_2_data_b[p01_car0_B.q0_d],
                            _mm_add_ps(_mm_mul_ps(tmp_0, tmp), _mm_set1_ps
                (p01_car0_B.h)));
            }

            for (p01_car0_B.q0_d = p01_car0_B.scalarLB_n; p01_car0_B.q0_d <=
                 p01_car0_B.fPpsi_n; p01_car0_B.q0_d++) {
              p01_car0_B.varargin_2_data_b[p01_car0_B.q0_d] =
                p01_car0_B.b_t_data_l[p01_car0_B.q0_d] *
                p01_car0_B.varargin_2_data_b[p01_car0_B.q0_d] + p01_car0_B.h;
            }
          } else {
            p01_car0_binary_expand_op_1(p01_car0_B.varargin_2_data_b,
              p01_car0_B.varargin_2_size_f, p01_car0_B.b_t_data_l,
              p01_car0_B.b_t_size_m, &p01_car0_B.traj_o, p01_car0_B.yk_g);
          }
        }
      }

      p01_car0_B.fPpsi_n = p01_car0_B.varargin_1_size_c[1];
      for (p01_car0_B.q0_d = 0; p01_car0_B.q0_d < p01_car0_B.fPpsi_n;
           p01_car0_B.q0_d++) {
        p01_car0_B.pps_j[static_cast<int8_T>
          (p01_car0_B.tmp_data_bj[p01_car0_B.q0_d]) << 1] =
          p01_car0_B.varargin_1_data_h[p01_car0_B.q0_d];
      }

      p01_car0_B.fPpsi_n = p01_car0_B.varargin_2_size_f[1];
      for (p01_car0_B.q0_d = 0; p01_car0_B.q0_d < p01_car0_B.fPpsi_n;
           p01_car0_B.q0_d++) {
        p01_car0_B.pps_j[(static_cast<int8_T>
                          (p01_car0_B.tmp_data_bj[p01_car0_B.q0_d]) << 1) + 1] =
          p01_car0_B.varargin_2_data_b[p01_car0_B.q0_d];
      }

      p01_car0_B.yk_g = 0;
      for (p01_car0_B.q0_d = 0; p01_car0_B.q0_d < 121; p01_car0_B.q0_d++) {
        if (p01_car0_B.dxArr_idx_0 + p01_car0_B.x0_k < h[p01_car0_B.q0_d]) {
          p01_car0_B.yk_g++;
        }
      }

      p01_car0_B.tmp_size_idx_1_f = p01_car0_B.yk_g;
      p01_car0_B.yk_g = 0;
      for (p01_car0_B.q0_d = 0; p01_car0_B.q0_d < 121; p01_car0_B.q0_d++) {
        if (p01_car0_B.dxArr_idx_0 + p01_car0_B.x0_k < h[p01_car0_B.q0_d]) {
          p01_car0_B.tmp_data_j[p01_car0_B.yk_g] = p01_car0_B.q0_d;
          p01_car0_B.yk_g++;
        }
      }

      p01_car0_B.b_t_size_m[0] = 1;
      p01_car0_B.b_t_size_m[1] = p01_car0_B.tmp_size_idx_1_f;
      p01_car0_B.dxArr_idx_0 += p01_car0_B.x0_k;
      for (p01_car0_B.q0_d = 0; p01_car0_B.q0_d < p01_car0_B.tmp_size_idx_1_f;
           p01_car0_B.q0_d++) {
        p01_car0_B.b_t_data_l[p01_car0_B.q0_d] =
          (j[p01_car0_B.tmp_data_j[p01_car0_B.q0_d]] - p01_car0_B.dxArr_idx_0) +
          p01_car0_B.xe_c;
      }

      if (p01_car0_B.tmp_size_idx_1_f != 0) {
        for (p01_car0_B.q0_d = 0; p01_car0_B.q0_d < p01_car0_B.tmp_size_idx_1_f;
             p01_car0_B.q0_d++) {
          p01_car0_B.e_data_j[p01_car0_B.q0_d] = static_cast<int8_T>
            (p01_car0_B.tmp_data_j[p01_car0_B.q0_d]);
        }

        for (p01_car0_B.q0_d = 0; p01_car0_B.q0_d < 200; p01_car0_B.q0_d++) {
          p01_car0_B.track_lanes_g[p01_car0_B.q0_d] =
            p01_car0_B.track_lanes_idx_0.points[3 * p01_car0_B.q0_d];
        }

        p01_car0_B.b_t_data_g.set(&p01_car0_B.b_t_data_l[0],
          p01_car0_B.b_t_size_m[0], p01_car0_B.b_t_size_m[1]);
        p01_car0_mbc_ppval(p01_car0_B.track_lanes_idx_0.breakslen,
                           p01_car0_B.track_lanes_g,
                           p01_car0_B.track_lanes_idx_0.coefs,
                           p01_car0_B.b_t_data_g, p01_car0_B.fPpsi_p);
        for (p01_car0_B.q0_d = 0; p01_car0_B.q0_d < p01_car0_B.tmp_size_idx_1_f;
             p01_car0_B.q0_d++) {
          p01_car0_B.fPpsi_n = p01_car0_B.e_data_j[p01_car0_B.q0_d] << 1;
          p01_car0_B.pps_j[p01_car0_B.fPpsi_n] =
            p01_car0_B.fPpsi_p[p01_car0_B.q0_d << 1];
          p01_car0_B.pps_j[p01_car0_B.fPpsi_n + 1] = p01_car0_B.fPpsi_p
            [(p01_car0_B.q0_d << 1) + 1];
        }
      }

      p01_car0_spline(p01_car0_B.pps_j, p01_car0_B.expl_temp_d,
                      p01_car0_B.pp_coefs_p);
      for (p01_car0_B.q0_d = 0; p01_car0_B.q0_d < 121; p01_car0_B.q0_d++) {
        b_self->points[3 * p01_car0_B.q0_d] = h[p01_car0_B.q0_d];
      }

      for (p01_car0_B.q0_d = 0; p01_car0_B.q0_d < 121; p01_car0_B.q0_d++) {
        p01_car0_B.yk_g = p01_car0_B.q0_d << 1;
        b_self->points[3 * p01_car0_B.q0_d + 1] =
          p01_car0_B.pps_j[p01_car0_B.yk_g];
        b_self->points[3 * p01_car0_B.q0_d + 2] =
          p01_car0_B.pps_j[p01_car0_B.yk_g + 1];
      }

      for (p01_car0_B.q0_d = 0; p01_car0_B.q0_d < 4; p01_car0_B.q0_d++) {
        for (p01_car0_B.yk_g = 0; p01_car0_B.yk_g < 120; p01_car0_B.yk_g++) {
          p01_car0_B.fPpsi_n = (p01_car0_B.yk_g << 1) + 240 * p01_car0_B.q0_d;
          b_self->coefs[p01_car0_B.fPpsi_n] =
            p01_car0_B.pp_coefs_p[p01_car0_B.fPpsi_n];
        }
      }

      for (p01_car0_B.q0_d = 0; p01_car0_B.q0_d < 4; p01_car0_B.q0_d++) {
        for (p01_car0_B.yk_g = 0; p01_car0_B.yk_g < 120; p01_car0_B.yk_g++) {
          p01_car0_B.fPpsi_n = ((p01_car0_B.yk_g << 1) + 240 * p01_car0_B.q0_d)
            + 1;
          b_self->coefs[p01_car0_B.fPpsi_n] =
            p01_car0_B.pp_coefs_p[p01_car0_B.fPpsi_n];
        }
      }
    }

    p01_car0_B.yk_g = self->nPaths;
    if (p01_car0_B.yk_g < 1) {
      p01_car0_B.b_n_a = 0;
    } else {
      p01_car0_B.b_n_a = p01_car0_B.yk_g;
    }

    p01_car0_B.validateOrder_c.set_size(1, p01_car0_B.b_n_a);
    if (p01_car0_B.b_n_a > 0) {
      p01_car0_B.validateOrder_c[0] = p01_car0_B.yk_g;
      for (p01_car0_B.q0_d = 2; p01_car0_B.q0_d <= p01_car0_B.b_n_a;
           p01_car0_B.q0_d++) {
        p01_car0_B.yk_g--;
        p01_car0_B.validateOrder_c[p01_car0_B.q0_d - 1] = p01_car0_B.yk_g;
      }
    }

    p01_car0_B.b_n_a = self->nPaths;
    p01_car0_B.yk_g = 0;
    exitg1 = false;
    while ((!exitg1) && (p01_car0_B.yk_g <= p01_car0_B.b_n_a - 1)) {
      p01_car0_B.q0_d = static_cast<int32_T>(carid + 1U);
      if (carid + 1U > 255U) {
        p01_car0_B.q0_d = 255;
      }

      p01_c_Poly5PathPlanner_validate(self->
        paths[p01_car0_B.validateOrder_c[p01_car0_B.yk_g] - 1],
        poses[p01_car0_B.q0_d - 1].v, foreignPoses_t, foreignPoses_s,
        foreignPoses_psi, &p01_car0_B.te_h, &p01_car0_B.kappaValid_f,
        &p01_car0_B.gridValid_n);
      if (p01_car0_B.kappaValid_f && p01_car0_B.gridValid_n) {
        self->currentPath = p01_car0_B.validateOrder_c[p01_car0_B.yk_g];
        b_self = self->paths[p01_car0_B.validateOrder_c[p01_car0_B.yk_g] - 1];
        for (p01_car0_B.q0_d = 0; p01_car0_B.q0_d < 363; p01_car0_B.q0_d++) {
          points[p01_car0_B.q0_d] = b_self->points[p01_car0_B.q0_d];
        }

        for (p01_car0_B.q0_d = 0; p01_car0_B.q0_d < 960; p01_car0_B.q0_d++) {
          coefs[p01_car0_B.q0_d] = b_self->coefs[p01_car0_B.q0_d];
        }

        *valid = true;
        exitg1 = true;
      } else {
        p01_car0_B.yk_g++;
      }
    }
  }
}

void p01_car0::p01_car0_SystemCore_setup_at(ros_slros2_internal_block_Pub_T *obj)
{
  static const char_T b_zeroDelimTopic_0[19]{ "/mad/car0/maneuver" };

  rmw_qos_profile_t qos_profile;
  char_T b_zeroDelimTopic[19];

  // Start for MATLABSystem: '<S29>/SinkBlock'
  obj->isInitialized = 1;
  qos_profile = rmw_qos_profile_default;

  // Start for MATLABSystem: '<S29>/SinkBlock'
  SET_QOS_VALUES(qos_profile, RMW_QOS_POLICY_HISTORY_KEEP_LAST, (size_t)1.0,
                 RMW_QOS_POLICY_DURABILITY_VOLATILE,
                 RMW_QOS_POLICY_RELIABILITY_RELIABLE);
  for (int32_T i{0}; i < 19; i++) {
    // Start for MATLABSystem: '<S29>/SinkBlock'
    b_zeroDelimTopic[i] = b_zeroDelimTopic_0[i];
  }

  Pub_p01_car0_732.createPublisher(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

void p01_car0::p01_car0_SystemCore_setup(ros_slros2_internal_block_Sub_T *obj)
{
  static const char_T b_zeroDelimTopic_0[26]{ "/mad/locate/caroutputsext" };

  rmw_qos_profile_t qos_profile;
  char_T b_zeroDelimTopic[26];

  // Start for MATLABSystem: '<S13>/SourceBlock'
  obj->isInitialized = 1;
  qos_profile = rmw_qos_profile_default;

  // Start for MATLABSystem: '<S13>/SourceBlock'
  SET_QOS_VALUES(qos_profile, RMW_QOS_POLICY_HISTORY_KEEP_LAST, (size_t)1.0,
                 RMW_QOS_POLICY_DURABILITY_VOLATILE,
                 RMW_QOS_POLICY_RELIABILITY_RELIABLE);
  for (int32_T i{0}; i < 26; i++) {
    // Start for MATLABSystem: '<S13>/SourceBlock'
    b_zeroDelimTopic[i] = b_zeroDelimTopic_0[i];
  }

  Sub_p01_car0_650.createSubscriber(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

void p01_car0::p01_car0_SystemCore_setup_a(ros_slros2_internal_block_Sub_T *obj)
{
  static const char_T b_zeroDelimTopic_0[16]{ "/mad/car0/route" };

  rmw_qos_profile_t qos_profile;
  char_T b_zeroDelimTopic[16];

  // Start for MATLABSystem: '<S21>/SourceBlock'
  obj->isInitialized = 1;
  qos_profile = rmw_qos_profile_default;

  // Start for MATLABSystem: '<S21>/SourceBlock'
  SET_QOS_VALUES(qos_profile, RMW_QOS_POLICY_HISTORY_KEEP_LAST, (size_t)1.0,
                 RMW_QOS_POLICY_DURABILITY_VOLATILE,
                 RMW_QOS_POLICY_RELIABILITY_RELIABLE);
  for (int32_T i{0}; i < 16; i++) {
    // Start for MATLABSystem: '<S21>/SourceBlock'
    b_zeroDelimTopic[i] = b_zeroDelimTopic_0[i];
  }

  Sub_p01_car0_691.createSubscriber(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

// Model step function
void p01_car0::step()
{
  Mbc_Grid_p01_car0_T *tmp;
  Mbc_Poly5PathPlanner_p01_car0_T *b_self;
  Mbc_Poly5PathPlanner_p01_car0_T *c_self;
  Mbc_Poly5PathPlanner_p01_car0_T *d_self;
  Mbc_Poly5PathPlanner_p01_car0_T *e_self;
  Mbc_Poly5PathPlanner_p01_car0_T *f_self;
  Mbc_Poly5PathPlanner_p01_car0_T *g_self;
  Mbc_Poly5PathPlanner_p01_car0_T *h_self;
  Mbc_Poly5PathPlanner_p01_car0_T *i_self;
  Mbc_Poly5PathPlanner_p01_car0_T *self;

  // MATLABSystem: '<S13>/SourceBlock'
  p01_car0_B.onLeftLane = Sub_p01_car0_650.getLatestMessage
    (&p01_car0_B.b_varargout_2_l);

  // Outputs for Enabled SubSystem: '<S13>/Enabled Subsystem' incorporates:
  //   EnablePort: '<S15>/Enable'

  // Start for MATLABSystem: '<S13>/SourceBlock'
  if (p01_car0_B.onLeftLane) {
    // SignalConversion generated from: '<S15>/In1'
    p01_car0_B.In1_g = p01_car0_B.b_varargout_2_l;
  }

  // End of Outputs for SubSystem: '<S13>/Enabled Subsystem'

  // DataTypeConversion: '<S16>/Data Type Conversion' incorporates:
  //   BusAssignment: '<S16>/Bus Assignment'
  //   Selector: '<S16>/Selector'

  p01_car0_B.d1 = p01_car0_B.In1_g.cpseq.cpseq[static_cast<int32_T>
    (p01_car0_B.In1_g.cpseq.cur_cpid)].seqctr;
  p01_car0_B.d_p = std::floor(p01_car0_B.d1);
  if (std::isnan(p01_car0_B.d_p) || std::isinf(p01_car0_B.d_p)) {
    p01_car0_B.d_p = 0.0;
  } else {
    p01_car0_B.d_p = std::fmod(p01_car0_B.d_p, 1.8446744073709552E+19);
  }

  if (p01_car0_B.d_p < 0.0) {
    // DataTypeConversion: '<S16>/Data Type Conversion'
    p01_car0_B.seqctr = static_cast<uint64_T>(-static_cast<int64_T>
      (static_cast<uint64_T>(-p01_car0_B.d_p)));
  } else {
    // DataTypeConversion: '<S16>/Data Type Conversion'
    p01_car0_B.seqctr = static_cast<uint64_T>(p01_car0_B.d_p);
  }

  // End of DataTypeConversion: '<S16>/Data Type Conversion'

  // MATLAB Function: '<S18>/MATLAB Function' incorporates:
  //   Constant: '<Root>/carid'
  //   Constant: '<S12>/channel'
  //   Constant: '<S18>/default'

  p01_car0_MATLABFunction(p01_car0_P.channel_Value, p01_car0_P.carid_Value,
    p01_car0_P.default_Value_h, p01_car0_B.uint32Array);
  for (p01_car0_B.i = 0; p01_car0_B.i < 8; p01_car0_B.i++) {
    // DataTypeConversion: '<S16>/Data Type Conversion2'
    p01_car0_B.DataTypeConversion2[p01_car0_B.i] =
      p01_car0_B.uint32Array[p01_car0_B.i];
  }

  // S-Function (mbrt_gettime_ext): '<S16>/mbrt_gettime_ext' incorporates:
  //   Constant: '<S16>/Constant'

  // S-Function Block: <S16>/mbrt_gettime_ext
  {
    uint64_T seqctr = p01_car0_B.seqctr;
    uint64_T cpId = p01_car0_P.Constant_Value_k;
    uint32_T uint32ArrayElem0 = p01_car0_B.DataTypeConversion2[0];
    uint32_T uint32ArrayElem1 = p01_car0_B.DataTypeConversion2[1];
    uint32_T uint32ArrayElem2 = p01_car0_B.DataTypeConversion2[2];
    uint32_T uint32ArrayElem3 = p01_car0_B.DataTypeConversion2[3];
    uint32_T uint32ArrayElem4 = p01_car0_B.DataTypeConversion2[4];
    uint32_T uint32ArrayElem5 = p01_car0_B.DataTypeConversion2[5];
    uint32_T uint32ArrayElem6 = p01_car0_B.DataTypeConversion2[6];
    uint32_T uint32ArrayElem7 = p01_car0_B.DataTypeConversion2[7];
    uint32_T uint32Array [UINT32_ARRAY_LEN] = { uint32ArrayElem0,
      uint32ArrayElem1, uint32ArrayElem2, uint32ArrayElem3, uint32ArrayElem4,
      uint32ArrayElem5, uint32ArrayElem6, uint32ArrayElem7 };

    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    p01_car0_B.mbrt_gettime_ext[0] = (int32_T)ts.tv_sec;
    p01_car0_B.mbrt_gettime_ext[1] = (int32_T)ts.tv_nsec;
    tracepoint(mbsafe, cp, seqctr, cpId, uint32Array);
  }

  // BusAssignment: '<S16>/Bus Assignment' incorporates:
  //   Constant: '<S17>/Constant'
  //   DataTypeConversion: '<S16>/Data Type Conversion5'

  p01_car0_B.Selector = p01_car0_P.Constant_Value_f;
  p01_car0_B.Selector.seqctr = p01_car0_B.d1;
  p01_car0_B.Selector.time.sec = p01_car0_B.mbrt_gettime_ext[0];
  p01_car0_B.Selector.time.nanosec = static_cast<uint32_T>
    (p01_car0_B.mbrt_gettime_ext[1]);

  // Assignment: '<S16>/Assignment' incorporates:
  //   Constant: '<S16>/Constant1'
  //   SignalConversion generated from: '<S16>/Assignment'

  std::memcpy(&p01_car0_B.Assignment[0], &p01_car0_B.In1_g.cpseq.cpseq[0], 23U *
              sizeof(SL_Bus_mbsafemsgs_Checkpoint));
  p01_car0_B.Assignment[static_cast<int32_T>(p01_car0_P.Constant1_Value_c)] =
    p01_car0_B.Selector;

  // BusAssignment: '<S14>/Bus Assignment' incorporates:
  //   SignalConversion generated from: '<S14>/Bus Assignment'

  p01_car0_B.BusAssignment_o = p01_car0_B.In1_g.cpseq;
  std::memcpy(&p01_car0_B.BusAssignment_o.cpseq[0], &p01_car0_B.Assignment[0],
              23U * sizeof(SL_Bus_mbsafemsgs_Checkpoint));

  // Logic: '<S12>/OR' incorporates:
  //   MATLABSystem: '<S13>/SourceBlock'
  //   UnitDelay: '<S12>/Unit Delay'
  //
  p01_car0_DW.UnitDelay_DSTATE = (p01_car0_DW.UnitDelay_DSTATE ||
    p01_car0_B.onLeftLane);

  // MATLABSystem: '<S21>/SourceBlock'
  p01_car0_B.onLeftLane = Sub_p01_car0_691.getLatestMessage
    (&p01_car0_B.b_varargout_2);

  // Outputs for Enabled SubSystem: '<S21>/Enabled Subsystem' incorporates:
  //   EnablePort: '<S22>/Enable'

  // Start for MATLABSystem: '<S21>/SourceBlock'
  if (p01_car0_B.onLeftLane) {
    // SignalConversion generated from: '<S22>/In1'
    p01_car0_B.In1 = p01_car0_B.b_varargout_2;
  }

  // End of Start for MATLABSystem: '<S21>/SourceBlock'
  // End of Outputs for SubSystem: '<S21>/Enabled Subsystem'

  // Outputs for Enabled SubSystem: '<Root>/maneuver msg' incorporates:
  //   EnablePort: '<S4>/Enable'

  // Outputs for Enabled SubSystem: '<S1>/triggered poly planner with message creation' incorporates:
  //   EnablePort: '<S5>/Enable'

  if (p01_car0_DW.UnitDelay_DSTATE) {
    // Bias: '<S5>/Bias' incorporates:
    //   Constant: '<Root>/carid'

    p01_car0_B.i = static_cast<int32_T>(static_cast<uint32_T>
      (p01_car0_P.carid_Value) + p01_car0_P.Bias_Bias);
    if (static_cast<uint32_T>(p01_car0_B.i) > 255U) {
      p01_car0_B.i = 255;
    }

    // MATLAB Function: '<S8>/getLeadID' incorporates:
    //   Bias: '<S5>/Bias'

    p01_car0_B.leadid = static_cast<uint8_T>(p01_car0_B.i);
    p01_car0_B.onLeftLane = false;
    if (static_cast<uint8_T>(p01_car0_B.i) != 1) {
      p01_car0_B.fv1[0] = p01_car0_B.In1_g.list[static_cast<uint8_T>
        (p01_car0_B.i) - 1].s[0];
      p01_car0_B.fv1[1] = p01_car0_B.In1_g.list[static_cast<uint8_T>
        (p01_car0_B.i) - 1].s[1];
      p01_ca_mbc_spline_get_reference(p01_car0_B.fv1, p01_car0_P.P_track.lanes[0]
        .breakslen, p01_car0_P.P_track.lanes[0].points,
        p01_car0_P.P_track.lanes[0].coefs, p01_car0_P.P_track.lanes[0].periodic,
        0.0, 0.0, p01_car0_B.self, &p01_car0_B.selfidx);
      p01_car0_B.fv1[0] = p01_car0_B.In1_g.list[0].s[0];
      p01_car0_B.fv1[1] = p01_car0_B.In1_g.list[0].s[1];
      p01_ca_mbc_spline_get_reference(p01_car0_B.fv1, p01_car0_P.P_track.lanes[0]
        .breakslen, p01_car0_P.P_track.lanes[0].points,
        p01_car0_P.P_track.lanes[0].coefs, p01_car0_P.P_track.lanes[0].periodic,
        0.0, 0.0, p01_car0_B.w, &p01_car0_B.selfidx);
      p01_car0_B.a = p01_car0_B.self[2] - p01_car0_B.In1_g.list
        [static_cast<uint8_T>(p01_car0_B.i) - 1].s[0];
      p01_car0_B.b_a = p01_car0_B.self[3] - p01_car0_B.In1_g.list
        [static_cast<uint8_T>(p01_car0_B.i) - 1].s[1];
      p01_car0_B.c_a = p01_car0_B.w[2] - p01_car0_B.In1_g.list[0].s[0];
      p01_car0_B.d_a_p = p01_car0_B.w[3] - p01_car0_B.In1_g.list[0].s[1];
      if (std::sqrt(p01_car0_B.c_a * p01_car0_B.c_a + p01_car0_B.d_a_p *
                    p01_car0_B.d_a_p) <= p01_car0_P.P_lead_eymax_car) {
        p01_car0_B.c_a = p01_car0_B.w[0] - p01_car0_B.self[0];
        p01_car0_B.d_a_p = p01_car0_P.P_track.lanes[0].points
          [(static_cast<int32_T>(p01_car0_P.P_track.lanes[0].breakslen) - 1) * 3];
        if (p01_car0_B.c_a < -p01_car0_B.d_a_p * 0.5F) {
          p01_car0_B.c_a += p01_car0_B.d_a_p;
        } else if (p01_car0_B.c_a > p01_car0_B.d_a_p * 0.5F) {
          p01_car0_B.c_a -= p01_car0_B.d_a_p;
        }

        if ((p01_car0_B.c_a <= p01_car0_P.P_lead_overtake_dist) &&
            (p01_car0_B.c_a >= 0.0F) && (p01_car0_B.c_a >=
             p01_car0_P.P_lead_overtake_xmin)) {
          p01_car0_B.leadid = 1U;
        }
      }

      p01_car0_B.onLeftLane = (std::sqrt(p01_car0_B.a * p01_car0_B.a +
        p01_car0_B.b_a * p01_car0_B.b_a) > p01_car0_P.P_lead_eymax_car);
    }

    if (static_cast<uint8_T>(p01_car0_B.i) != 2) {
      p01_car0_B.fv1[0] = p01_car0_B.In1_g.list[static_cast<uint8_T>
        (p01_car0_B.i) - 1].s[0];
      p01_car0_B.fv1[1] = p01_car0_B.In1_g.list[static_cast<uint8_T>
        (p01_car0_B.i) - 1].s[1];
      p01_ca_mbc_spline_get_reference(p01_car0_B.fv1, p01_car0_P.P_track.lanes[0]
        .breakslen, p01_car0_P.P_track.lanes[0].points,
        p01_car0_P.P_track.lanes[0].coefs, p01_car0_P.P_track.lanes[0].periodic,
        0.0, 0.0, p01_car0_B.self, &p01_car0_B.selfidx);
      p01_car0_B.fv1[0] = p01_car0_B.In1_g.list[1].s[0];
      p01_car0_B.fv1[1] = p01_car0_B.In1_g.list[1].s[1];
      p01_ca_mbc_spline_get_reference(p01_car0_B.fv1, p01_car0_P.P_track.lanes[0]
        .breakslen, p01_car0_P.P_track.lanes[0].points,
        p01_car0_P.P_track.lanes[0].coefs, p01_car0_P.P_track.lanes[0].periodic,
        0.0, 0.0, p01_car0_B.w, &p01_car0_B.selfidx);
      p01_car0_B.a = p01_car0_B.self[2] - p01_car0_B.In1_g.list
        [static_cast<uint8_T>(p01_car0_B.i) - 1].s[0];
      p01_car0_B.b_a = p01_car0_B.self[3] - p01_car0_B.In1_g.list
        [static_cast<uint8_T>(p01_car0_B.i) - 1].s[1];
      p01_car0_B.c_a = p01_car0_B.w[2] - p01_car0_B.In1_g.list[1].s[0];
      p01_car0_B.d_a_p = p01_car0_B.w[3] - p01_car0_B.In1_g.list[1].s[1];
      if (std::sqrt(p01_car0_B.c_a * p01_car0_B.c_a + p01_car0_B.d_a_p *
                    p01_car0_B.d_a_p) <= p01_car0_P.P_lead_eymax_car) {
        p01_car0_B.c_a = p01_car0_B.w[0] - p01_car0_B.self[0];
        p01_car0_B.i_e = (static_cast<int32_T>(p01_car0_P.P_track.lanes[0].
          breakslen) - 1) * 3;
        if (p01_car0_B.c_a < -p01_car0_P.P_track.lanes[0].points[p01_car0_B.i_e]
            * 0.5F) {
          p01_car0_B.c_a += p01_car0_P.P_track.lanes[0].points[p01_car0_B.i_e];
        } else if (p01_car0_B.c_a > p01_car0_P.P_track.lanes[0]
                   .points[p01_car0_B.i_e] * 0.5F) {
          p01_car0_B.c_a -= p01_car0_P.P_track.lanes[0].points[p01_car0_B.i_e];
        }

        if ((p01_car0_B.c_a <= p01_car0_P.P_lead_overtake_dist) &&
            (p01_car0_B.c_a >= 0.0F) && (p01_car0_B.c_a >=
             p01_car0_P.P_lead_overtake_xmin)) {
          p01_car0_B.leadid = 2U;
        }
      }

      p01_car0_B.onLeftLane = ((std::sqrt(p01_car0_B.a * p01_car0_B.a +
        p01_car0_B.b_a * p01_car0_B.b_a) > p01_car0_P.P_lead_eymax_car) ||
        p01_car0_B.onLeftLane);
    }

    // End of MATLAB Function: '<S8>/getLeadID'

    // Chart: '<S8>/velocity observation and lane localization' incorporates:
    //   Bias: '<S5>/Bias'

    if (p01_car0_DW.is_active_c17_mad_lib == 0U) {
      p01_car0_DW.is_active_c17_mad_lib = 1U;
      p01_car0_DW.durationCounter_1_n = 0U;
      p01_car0_DW.is_c17_mad_lib = p01_car0_IN_NoDetection;
      p01_car0_B.switchOK = false;
      p01_car0_B.breakup = false;
    } else {
      switch (p01_car0_DW.is_c17_mad_lib) {
       case p01_car0_IN_Breakup:
        p01_car0_B.breakup = true;
        p01_car0_B.switchOK = false;
        if (p01_car0_B.leadid != static_cast<uint8_T>(p01_car0_B.i)) {
          p01_car0_DW.durationCounter_1 = 0U;
        }

        if (p01_car0_DW.durationCounter_1 > 22U) {
          p01_car0_DW.durationCounter_1_n = 0U;
          p01_car0_DW.is_c17_mad_lib = p01_car0_IN_NoDetection;
          p01_car0_B.breakup = false;
        }
        break;

       case p01_car0_IN_Detected:
        p01_car0_B.switchOK = true;
        p01_car0_B.d_a_p = std::abs(p01_car0_B.In1_g.list[p01_car0_DW.tmpid - 1]
          .v);
        if ((!(p01_car0_B.d_a_p > 0.8F * p01_car0_B.In1.vmax)) ||
            (!(p01_car0_B.d_a_p < 1.2F * p01_car0_B.In1.vmax))) {
          p01_car0_DW.durationCounter_2 = 0U;
        }

        if (p01_car0_DW.durationCounter_2 > 22U) {
          if (!p01_car0_B.onLeftLane) {
            p01_car0_DW.durationCounter_3 = 0U;
          }

          p01_car0_B.out = (p01_car0_DW.durationCounter_3 > 22U);
        } else {
          p01_car0_B.out = false;
        }

        if (p01_car0_B.out) {
          p01_car0_DW.durationCounter_1 = 0U;
          p01_car0_DW.is_c17_mad_lib = p01_car0_IN_Breakup;
          p01_car0_B.breakup = true;
          p01_car0_B.switchOK = false;
        } else {
          if (p01_car0_B.onLeftLane) {
            p01_car0_DW.durationCounter_1_o = 0U;
          }

          if ((p01_car0_DW.durationCounter_1_o > 45U) && (p01_car0_B.leadid ==
               static_cast<uint8_T>(p01_car0_B.i))) {
            p01_car0_DW.durationCounter_1_n = 0U;
            p01_car0_DW.is_c17_mad_lib = p01_car0_IN_NoDetection;
            p01_car0_B.switchOK = false;
            p01_car0_B.breakup = false;
          }
        }
        break;

       default:
        // case IN_NoDetection:
        p01_car0_B.switchOK = false;
        p01_car0_B.breakup = false;
        if (!(std::abs(p01_car0_B.In1_g.list[p01_car0_B.leadid - 1].v) < 0.75F *
              p01_car0_B.In1.vmax)) {
          p01_car0_DW.durationCounter_1_n = 0U;
        }

        if ((p01_car0_DW.durationCounter_1_n > 22U) && (p01_car0_B.leadid !=
             static_cast<uint8_T>(p01_car0_B.i)) && (!p01_car0_B.onLeftLane)) {
          p01_car0_DW.tmpid = p01_car0_B.leadid;
          p01_car0_DW.durationCounter_3 = 0U;
          p01_car0_DW.durationCounter_2 = 0U;
          p01_car0_DW.durationCounter_1_o = 0U;
          p01_car0_DW.is_c17_mad_lib = p01_car0_IN_Detected;
          p01_car0_B.switchOK = true;
        }
        break;
      }
    }

    if (p01_car0_B.leadid == static_cast<uint8_T>(p01_car0_B.i)) {
      p01_car0_DW.durationCounter_1++;
    } else {
      p01_car0_DW.durationCounter_1 = 0U;
    }

    if (std::abs(p01_car0_B.In1_g.list[p01_car0_B.leadid - 1].v) < 0.75F *
        p01_car0_B.In1.vmax) {
      p01_car0_DW.durationCounter_1_n++;
    } else {
      p01_car0_DW.durationCounter_1_n = 0U;
    }

    if (!p01_car0_B.onLeftLane) {
      p01_car0_DW.durationCounter_1_o++;
    } else {
      p01_car0_DW.durationCounter_1_o = 0U;
    }

    p01_car0_B.d_a_p = std::abs(p01_car0_B.In1_g.list[p01_car0_DW.tmpid - 1].v);
    if ((p01_car0_B.d_a_p > 0.8F * p01_car0_B.In1.vmax) && (p01_car0_B.d_a_p <
         1.2F * p01_car0_B.In1.vmax)) {
      p01_car0_DW.durationCounter_2++;
    } else {
      p01_car0_DW.durationCounter_2 = 0U;
    }

    if (p01_car0_B.onLeftLane) {
      p01_car0_DW.durationCounter_3++;
    } else {
      p01_car0_DW.durationCounter_3 = 0U;
    }

    // End of Chart: '<S8>/velocity observation and lane localization'

    // Chart: '<S5>/Maneuver FSM' incorporates:
    //   Delay: '<S5>/Delay'

    switch (p01_car0_DW.is_c3_mad_lib) {
     case p01_car0_IN_BreakupLaneChange:
      p01_car0_B.leadid = p01_car0_P.ManeuverTypeBreakupLaneChange;
      if (!p01_car0_B.breakup) {
        p01_car0_DW.is_c3_mad_lib = p01_car0_IN_PathFollow;
        p01_car0_B.leadid = p01_car0_P.ManeuverTypePathFollow;
      }
      break;

     case p01_car0_IN_LaneChange:
      p01_car0_B.leadid = p01_car0_P.ManeuverTypeLaneChange;
      if (p01_car0_B.breakup) {
        p01_car0_DW.is_c3_mad_lib = p01_car0_IN_BreakupLaneChange;
        p01_car0_B.leadid = p01_car0_P.ManeuverTypeBreakupLaneChange;
      } else if (!p01_car0_B.switchOK) {
        p01_car0_DW.is_c3_mad_lib = p01_car0_IN_PathFollow;
        p01_car0_B.leadid = p01_car0_P.ManeuverTypePathFollow;
      }
      break;

     case p01_car0_IN_Parking:
      p01_car0_B.leadid = p01_car0_P.ManeuverTypePark;
      if (p01_car0_B.In1.xref == 0.0F) {
        p01_car0_DW.is_c3_mad_lib = p01_car0_IN_PathFollow;
        p01_car0_B.leadid = p01_car0_P.ManeuverTypePathFollow;
      }
      break;

     default:
      // case IN_PathFollow:
      p01_car0_B.leadid = p01_car0_P.ManeuverTypePathFollow;
      if (p01_car0_B.switchOK && p01_car0_DW.Delay_DSTATE) {
        p01_car0_DW.is_c3_mad_lib = p01_car0_IN_LaneChange;
        p01_car0_B.leadid = p01_car0_P.ManeuverTypeLaneChange;
      } else if (p01_car0_B.In1.xref != 0.0F) {
        p01_car0_DW.is_c3_mad_lib = p01_car0_IN_Parking;
        p01_car0_B.leadid = p01_car0_P.ManeuverTypePark;
      }
      break;
    }

    // End of Chart: '<S5>/Maneuver FSM'

    // Outputs for Atomic SubSystem: '<S5>/Local Planner'
    // MATLAB Function: '<S6>/Local Planner' incorporates:
    //   Constant: '<Root>/carid'

    std::memcpy(&p01_car0_B.outputsext[0], &p01_car0_B.In1_g.list[0], sizeof
                (SL_Bus_mbmadmsgs_CarOutputsExt) << 1U);
    if (!p01_car0_DW.planner_not_empty) {
      p01_car0_DW.planner.currentPath = 0;
      p01_car0_DW.planner.track = p01_car0_P.P_track;
      p01_car0_DW.planner.P_p_c_1 = static_cast<real32_T>(p01_car0_P.P_p_c_1);
      p01_car0_DW.planner.grid.ds = 0.02F;
      p01_car0_B.a = std::ceil(p01_car0_P.P_track.size[0] / 0.02F);
      p01_car0_B.b_a = std::ceil(p01_car0_P.P_track.size[1] / 0.02F);
      if (p01_car0_B.a < 4.2949673E+9F) {
        if (p01_car0_B.a >= 0.0F) {
          p01_car0_DW.planner.grid.sizeQ[0] = static_cast<uint32_T>(p01_car0_B.a);
        } else {
          p01_car0_DW.planner.grid.sizeQ[0] = 0U;
        }
      } else {
        p01_car0_DW.planner.grid.sizeQ[0] = MAX_uint32_T;
      }

      if (p01_car0_B.b_a < 4.2949673E+9F) {
        if (p01_car0_B.b_a >= 0.0F) {
          p01_car0_DW.planner.grid.sizeQ[1] = static_cast<uint32_T>
            (p01_car0_B.b_a);
        } else {
          p01_car0_DW.planner.grid.sizeQ[1] = 0U;
        }
      } else {
        p01_car0_DW.planner.grid.sizeQ[1] = MAX_uint32_T;
      }

      p01_car0_B.selfidx = static_cast<int32_T>(p01_car0_DW.planner.grid.sizeQ[1]);
      p01_car0_B.i = static_cast<int32_T>(p01_car0_DW.planner.grid.sizeQ[0]);
      p01_car0_DW.planner.grid.grid.set_size(p01_car0_B.selfidx, p01_car0_B.i);
      p01_car0_B.i *= p01_car0_B.selfidx;
      for (p01_car0_B.selfidx = 0; p01_car0_B.selfidx < p01_car0_B.i;
           p01_car0_B.selfidx++) {
        p01_car0_DW.planner.grid.grid[p01_car0_B.selfidx] = 0U;
      }

      p01_car0_DW.planner.grid.P_p_rear_1 = static_cast<real32_T>
        (p01_car0_P.P_p_rear_1);
      p01_car0_DW.planner.grid.P_p_c_1 = static_cast<real32_T>
        (p01_car0_P.P_p_c_1) + 0.01F;
      p01_car0_DW.planner.grid.P_p_c_2 = static_cast<real32_T>
        (p01_car0_P.P_p_c_2) + 0.01F;
      p01_car0_Grid_path(&p01_car0_DW.planner.grid,
                         p01_car0_P.P_track.left.breakslen,
                         p01_car0_P.P_track.left.points,
                         p01_car0_P.P_track.left.coefs);
      p01_car0_Grid_path(&p01_car0_DW.planner.grid,
                         p01_car0_P.P_track.right.breakslen,
                         p01_car0_P.P_track.right.points,
                         p01_car0_P.P_track.right.coefs);
      p01_car0_DW.planner.grid.staticGrid.set_size
        (p01_car0_DW.planner.grid.grid.size(0),
         p01_car0_DW.planner.grid.grid.size(1));
      p01_car0_B.i = p01_car0_DW.planner.grid.grid.size(0) *
        p01_car0_DW.planner.grid.grid.size(1);
      for (p01_car0_B.selfidx = 0; p01_car0_B.selfidx < p01_car0_B.i;
           p01_car0_B.selfidx++) {
        p01_car0_DW.planner.grid.staticGrid[p01_car0_B.selfidx] =
          p01_car0_DW.planner.grid.grid[p01_car0_B.selfidx];
      }

      tmp = &p01_car0_DW.planner.grid;
      p01_car0_DW.planner.obsgrid.worldgrid = tmp;
      p01_car0_DW.planner.obsgrid.window[0] = -0.75;
      p01_car0_DW.planner.obsgrid.window[1] = -0.75;
      p01_car0_DW.planner.obsgrid.window[2] = 0.75;
      p01_car0_DW.planner.obsgrid.window[3] = 0.75;
      p01_car0_B.a = p01_car0_DW.planner.obsgrid.worldgrid->ds;
      p01_car0_B.a = std::ceil(1.5F / p01_car0_B.a);
      if (p01_car0_B.a < 4.2949673E+9F) {
        if (p01_car0_B.a >= 0.0F) {
          p01_car0_DW.planner.obsgrid.sizeQ[0] = static_cast<uint32_T>
            (p01_car0_B.a);
        } else {
          p01_car0_DW.planner.obsgrid.sizeQ[0] = 0U;
        }

        if (p01_car0_B.a >= 0.0F) {
          p01_car0_DW.planner.obsgrid.sizeQ[1] = static_cast<uint32_T>
            (p01_car0_B.a);
        } else {
          p01_car0_DW.planner.obsgrid.sizeQ[1] = 0U;
        }
      } else {
        p01_car0_DW.planner.obsgrid.sizeQ[0] = MAX_uint32_T;
        p01_car0_DW.planner.obsgrid.sizeQ[1] = MAX_uint32_T;
      }

      p01_car0_B.selfidx = static_cast<int32_T>
        (p01_car0_DW.planner.obsgrid.sizeQ[1]);
      p01_car0_B.i = static_cast<int32_T>(p01_car0_DW.planner.obsgrid.sizeQ[0]);
      p01_car0_DW.planner.obsgrid.grid.set_size(p01_car0_B.selfidx, p01_car0_B.i);
      p01_car0_B.i *= p01_car0_B.selfidx;
      for (p01_car0_B.selfidx = 0; p01_car0_B.selfidx < p01_car0_B.i;
           p01_car0_B.selfidx++) {
        p01_car0_DW.planner.obsgrid.grid[p01_car0_B.selfidx] = 0U;
      }

      p01_car0_DW.planner.nPaths = 9;
      self = &p01_car0_DW.planner._pobj0[0];
      p01_car0_DW.planner._pobj0[0].xEndValidate = 0.0F;
      p01_car0_DW.planner._pobj0[0].grid = tmp;
      std::memset(&p01_car0_DW.planner._pobj0[0].points[0], 0, 363U * sizeof
                  (real32_T));
      std::memset(&p01_car0_DW.planner._pobj0[0].coefs[0], 0, 960U * sizeof
                  (real32_T));
      b_self = &p01_car0_DW.planner._pobj0[1];
      p01_car0_DW.planner._pobj0[1].xEndValidate = 0.0F;
      p01_car0_DW.planner._pobj0[1].grid = tmp;
      std::memset(&p01_car0_DW.planner._pobj0[1].points[0], 0, 363U * sizeof
                  (real32_T));
      std::memset(&p01_car0_DW.planner._pobj0[1].coefs[0], 0, 960U * sizeof
                  (real32_T));
      c_self = &p01_car0_DW.planner._pobj0[2];
      p01_car0_DW.planner._pobj0[2].xEndValidate = 0.0F;
      p01_car0_DW.planner._pobj0[2].grid = tmp;
      std::memset(&p01_car0_DW.planner._pobj0[2].points[0], 0, 363U * sizeof
                  (real32_T));
      std::memset(&p01_car0_DW.planner._pobj0[2].coefs[0], 0, 960U * sizeof
                  (real32_T));
      d_self = &p01_car0_DW.planner._pobj0[3];
      p01_car0_DW.planner._pobj0[3].xEndValidate = 0.0F;
      p01_car0_DW.planner._pobj0[3].grid = tmp;
      std::memset(&p01_car0_DW.planner._pobj0[3].points[0], 0, 363U * sizeof
                  (real32_T));
      std::memset(&p01_car0_DW.planner._pobj0[3].coefs[0], 0, 960U * sizeof
                  (real32_T));
      e_self = &p01_car0_DW.planner._pobj0[4];
      p01_car0_DW.planner._pobj0[4].xEndValidate = 0.0F;
      p01_car0_DW.planner._pobj0[4].grid = tmp;
      std::memset(&p01_car0_DW.planner._pobj0[4].points[0], 0, 363U * sizeof
                  (real32_T));
      std::memset(&p01_car0_DW.planner._pobj0[4].coefs[0], 0, 960U * sizeof
                  (real32_T));
      f_self = &p01_car0_DW.planner._pobj0[5];
      p01_car0_DW.planner._pobj0[5].xEndValidate = 0.0F;
      p01_car0_DW.planner._pobj0[5].grid = tmp;
      std::memset(&p01_car0_DW.planner._pobj0[5].points[0], 0, 363U * sizeof
                  (real32_T));
      std::memset(&p01_car0_DW.planner._pobj0[5].coefs[0], 0, 960U * sizeof
                  (real32_T));
      g_self = &p01_car0_DW.planner._pobj0[6];
      p01_car0_DW.planner._pobj0[6].xEndValidate = 0.0F;
      p01_car0_DW.planner._pobj0[6].grid = tmp;
      std::memset(&p01_car0_DW.planner._pobj0[6].points[0], 0, 363U * sizeof
                  (real32_T));
      std::memset(&p01_car0_DW.planner._pobj0[6].coefs[0], 0, 960U * sizeof
                  (real32_T));
      h_self = &p01_car0_DW.planner._pobj0[7];
      p01_car0_DW.planner._pobj0[7].xEndValidate = 0.0F;
      p01_car0_DW.planner._pobj0[7].grid = tmp;
      std::memset(&p01_car0_DW.planner._pobj0[7].points[0], 0, 363U * sizeof
                  (real32_T));
      std::memset(&p01_car0_DW.planner._pobj0[7].coefs[0], 0, 960U * sizeof
                  (real32_T));
      i_self = &p01_car0_DW.planner._pobj0[8];
      p01_car0_DW.planner._pobj0[8].xEndValidate = 0.0F;
      p01_car0_DW.planner._pobj0[8].grid = tmp;
      std::memset(&p01_car0_DW.planner._pobj0[8].points[0], 0, 363U * sizeof
                  (real32_T));
      std::memset(&p01_car0_DW.planner._pobj0[8].coefs[0], 0, 960U * sizeof
                  (real32_T));
      p01_car0_DW.planner.paths[0] = self;
      p01_car0_DW.planner.paths[1] = b_self;
      p01_car0_DW.planner.paths[2] = c_self;
      p01_car0_DW.planner.paths[3] = d_self;
      p01_car0_DW.planner.paths[4] = e_self;
      p01_car0_DW.planner.paths[5] = f_self;
      p01_car0_DW.planner.paths[6] = g_self;
      p01_car0_DW.planner.paths[7] = h_self;
      p01_car0_DW.planner.paths[8] = i_self;
      p01_car0_DW.planner_not_empty = true;
    }

    p01_car0_B.i = static_cast<int32_T>(p01_car0_P.carid_Value + 1U);
    if (p01_car0_P.carid_Value + 1U > 255U) {
      p01_car0_B.i = 255;
    }

    p01_car0_B.outputsext[p01_car0_B.i - 1].v = p01_car0_B.In1.vmax;
    if (p01_car0_B.onLeftLane) {
      p01_Poly5LaneChangePlanner_plan(&p01_car0_DW.planner,
        p01_car0_P.carid_Value, p01_car0_B.outputsext, 2.0F *
        static_cast<real32_T>(p01_car0_P.P_p_l), p01_car0_DW.maneuvertime,
        p01_car0_B.points, p01_car0_B.coefs, &p01_car0_DW.Delay_DSTATE,
        p01_car0_B.expl_temp, p01_car0_B.expl_temp_m, p01_car0_B.expl_temp_c,
        &p01_car0_B.onLeftLane);
    } else {
      p_Poly5LaneChangePlanner_plan_p(&p01_car0_DW.planner,
        p01_car0_P.carid_Value, p01_car0_B.outputsext, 2.0F *
        static_cast<real32_T>(p01_car0_P.P_p_l), p01_car0_DW.maneuvertime,
        p01_car0_B.points, p01_car0_B.coefs, &p01_car0_DW.Delay_DSTATE,
        p01_car0_B.expl_temp, p01_car0_B.expl_temp_m, p01_car0_B.expl_temp_c,
        &p01_car0_B.onLeftLane);
    }

    std::memset(&p01_car0_B.manpoints[0], 0, 600U * sizeof(real32_T));
    for (p01_car0_B.i = 0; p01_car0_B.i < 121; p01_car0_B.i++) {
      p01_car0_B.manpoints[3 * p01_car0_B.i] = p01_car0_B.points[3 *
        p01_car0_B.i];
      p01_car0_B.selfidx = 3 * p01_car0_B.i + 1;
      p01_car0_B.manpoints[p01_car0_B.selfidx] =
        p01_car0_B.points[p01_car0_B.selfidx];
      p01_car0_B.selfidx = 3 * p01_car0_B.i + 2;
      p01_car0_B.manpoints[p01_car0_B.selfidx] =
        p01_car0_B.points[p01_car0_B.selfidx];
    }

    std::memset(&p01_car0_B.mancoefs[0], 0, 1600U * sizeof(real32_T));
    for (p01_car0_B.i = 0; p01_car0_B.i < 240; p01_car0_B.i++) {
      p01_car0_B.mancoefs[p01_car0_B.i] = p01_car0_B.coefs[p01_car0_B.i];
      p01_car0_B.mancoefs[p01_car0_B.i + 400] = p01_car0_B.coefs[p01_car0_B.i +
        240];
      p01_car0_B.mancoefs[p01_car0_B.i + 800] = p01_car0_B.coefs[p01_car0_B.i +
        480];
      p01_car0_B.mancoefs[p01_car0_B.i + 1200] = p01_car0_B.coefs[p01_car0_B.i +
        720];
    }

    if ((p01_car0_B.leadid == p01_car0_P.ManeuverTypeLaneChange) ||
        (p01_car0_B.leadid == p01_car0_P.ManeuverTypeBreakupLaneChange)) {
      p01_car0_B.maneuver_h.vmax = p01_car0_B.In1.vmax;
      p01_car0_B.maneuver_h.type = p01_car0_B.leadid;
      p01_car0_B.maneuver_h.xref = p01_car0_B.In1.xref;
      p01_car0_B.maneuver_h.lapCount = 0U;
      p01_car0_B.maneuver_h.disableLaneMonitor = false;
      p01_car0_B.maneuver_h.isnew = true;
      p01_car0_B.maneuver_h.breakslen = 121U;
      std::memcpy(&p01_car0_B.maneuver_h.points[0], &p01_car0_B.manpoints[0],
                  600U * sizeof(real32_T));
      std::memcpy(&p01_car0_B.maneuver_h.coefs[0], &p01_car0_B.mancoefs[0],
                  1600U * sizeof(real32_T));
      std::memset(&p01_car0_B.maneuver_h.segments[0], 0, 200U * sizeof(uint32_T));
      p01_car0_B.maneuver_h.periodic = true;
      std::memcpy(&p01_car0_B.maneuver_h.cpseq.cpseq[0],
                  &p01_car0_P.P_cpseq.cpseq[0], 23U * sizeof(CHECKPOINTMSG));
      p01_car0_B.maneuver_h.cpseq.health = p01_car0_P.P_cpseq.health;
    } else {
      p01_car0_B.maneuver_h.vmax = p01_car0_B.In1.vmax;
      p01_car0_B.maneuver_h.type = p01_car0_B.leadid;
      p01_car0_B.maneuver_h.xref = p01_car0_B.In1.xref;
      p01_car0_B.maneuver_h.lapCount = 0U;
      p01_car0_B.maneuver_h.disableLaneMonitor = false;
      p01_car0_B.maneuver_h.isnew = true;
      p01_car0_B.maneuver_h.breakslen = p01_car0_P.P_w_breakslen;
      for (p01_car0_B.i = 0; p01_car0_B.i < 600; p01_car0_B.i++) {
        p01_car0_B.maneuver_h.points[p01_car0_B.i] = static_cast<real32_T>
          (p01_car0_P.P_w_points[p01_car0_B.i]);
      }

      for (p01_car0_B.i = 0; p01_car0_B.i < 1600; p01_car0_B.i++) {
        p01_car0_B.maneuver_h.coefs[p01_car0_B.i] = static_cast<real32_T>
          (p01_car0_P.P_w_coefs[p01_car0_B.i]);
      }

      std::memcpy(&p01_car0_B.maneuver_h.segments[0], &p01_car0_P.P_w_segments[0],
                  200U * sizeof(uint32_T));
      p01_car0_B.maneuver_h.periodic = p01_car0_B.In1.periodic;
      std::memcpy(&p01_car0_B.maneuver_h.cpseq.cpseq[0],
                  &p01_car0_P.P_cpseq.cpseq[0], 23U * sizeof(CHECKPOINTMSG));
      p01_car0_B.maneuver_h.cpseq.health = p01_car0_P.P_cpseq.health;
    }

    if (p01_car0_B.onLeftLane) {
      p01_car0_DW.maneuvertime = 0.0;
    }

    if (p01_car0_DW.Delay_DSTATE) {
      p01_car0_DW.maneuvertime += p01_car0_P.P_dt;
    }

    // End of MATLAB Function: '<S6>/Local Planner'
    // End of Outputs for SubSystem: '<S5>/Local Planner'

    // Outport: '<Root>/maneuvermsg' incorporates:
    //   SignalConversion generated from: '<S4>/maneuver'

    p01_car0_Y.maneuvermsg_h = p01_car0_B.maneuver_h;

    // DataTypeConversion: '<S30>/Data Type Conversion' incorporates:
    //   BusAssignment: '<S14>/Bus Assignment'
    //   BusAssignment: '<S30>/Bus Assignment'
    //   Constant: '<S14>/Constant1'
    //   DataTypeConversion: '<S14>/Data Type Conversion'
    //   Selector: '<S30>/Selector'

    p01_car0_B.d1 = p01_car0_B.Assignment[static_cast<int32_T>
      (static_cast<real_T>(p01_car0_P.Constant1_Value_p))].seqctr;
    p01_car0_B.d_p = std::floor(p01_car0_B.d1);
    if (std::isnan(p01_car0_B.d_p) || std::isinf(p01_car0_B.d_p)) {
      p01_car0_B.d_p = 0.0;
    } else {
      p01_car0_B.d_p = std::fmod(p01_car0_B.d_p, 1.8446744073709552E+19);
    }

    if (p01_car0_B.d_p < 0.0) {
      // DataTypeConversion: '<S30>/Data Type Conversion'
      p01_car0_B.seqctr_h = static_cast<uint64_T>(-static_cast<int64_T>(
        static_cast<uint64_T>(-p01_car0_B.d_p)));
    } else {
      // DataTypeConversion: '<S30>/Data Type Conversion'
      p01_car0_B.seqctr_h = static_cast<uint64_T>(p01_car0_B.d_p);
    }

    // End of DataTypeConversion: '<S30>/Data Type Conversion'

    // MATLAB Function: '<S32>/MATLAB Function' incorporates:
    //   Constant: '<Root>/carid'
    //   Constant: '<S24>/Constant'
    //   Constant: '<S32>/default'

    p01_car0_MATLABFunction(p01_car0_P.Constant_Value_m, p01_car0_P.carid_Value,
      p01_car0_P.default_Value, p01_car0_B.uint32Array);
    for (p01_car0_B.i = 0; p01_car0_B.i < 8; p01_car0_B.i++) {
      // DataTypeConversion: '<S30>/Data Type Conversion2'
      p01_car0_B.DataTypeConversion2_g[p01_car0_B.i] =
        p01_car0_B.uint32Array[p01_car0_B.i];
    }

    // S-Function (mbrt_gettime_ext): '<S30>/mbrt_gettime_ext' incorporates:
    //   Constant: '<S30>/Constant'

    // S-Function Block: <S30>/mbrt_gettime_ext
    {
      uint64_T seqctr = p01_car0_B.seqctr_h;
      uint64_T cpId = p01_car0_P.Constant_Value_ov;
      uint32_T uint32ArrayElem0 = p01_car0_B.DataTypeConversion2_g[0];
      uint32_T uint32ArrayElem1 = p01_car0_B.DataTypeConversion2_g[1];
      uint32_T uint32ArrayElem2 = p01_car0_B.DataTypeConversion2_g[2];
      uint32_T uint32ArrayElem3 = p01_car0_B.DataTypeConversion2_g[3];
      uint32_T uint32ArrayElem4 = p01_car0_B.DataTypeConversion2_g[4];
      uint32_T uint32ArrayElem5 = p01_car0_B.DataTypeConversion2_g[5];
      uint32_T uint32ArrayElem6 = p01_car0_B.DataTypeConversion2_g[6];
      uint32_T uint32ArrayElem7 = p01_car0_B.DataTypeConversion2_g[7];
      uint32_T uint32Array [UINT32_ARRAY_LEN] = { uint32ArrayElem0,
        uint32ArrayElem1, uint32ArrayElem2, uint32ArrayElem3, uint32ArrayElem4,
        uint32ArrayElem5, uint32ArrayElem6, uint32ArrayElem7 };

      struct timespec ts;
      clock_gettime(CLOCK_MONOTONIC, &ts);
      p01_car0_B.mbrt_gettime_ext_n[0] = (int32_T)ts.tv_sec;
      p01_car0_B.mbrt_gettime_ext_n[1] = (int32_T)ts.tv_nsec;
      tracepoint(mbsafe, cp, seqctr, cpId, uint32Array);
    }

    // BusAssignment: '<S30>/Bus Assignment' incorporates:
    //   Constant: '<S31>/Constant'
    //   DataTypeConversion: '<S30>/Data Type Conversion5'

    p01_car0_B.Selector = p01_car0_P.Constant_Value_o;
    p01_car0_B.Selector.seqctr = p01_car0_B.d1;
    p01_car0_B.Selector.time.sec = p01_car0_B.mbrt_gettime_ext_n[0];
    p01_car0_B.Selector.time.nanosec = static_cast<uint32_T>
      (p01_car0_B.mbrt_gettime_ext_n[1]);

    // BusAssignment: '<S26>/Bus Assignment' incorporates:
    //   Assignment: '<S30>/Assignment'
    //   BusAssignment: '<S14>/Bus Assignment'

    std::memcpy(&p01_car0_B.BusAssignment_o.cpseq[0], &p01_car0_B.Assignment[0],
                23U * sizeof(SL_Bus_mbsafemsgs_Checkpoint));

    // Assignment: '<S30>/Assignment' incorporates:
    //   BusAssignment: '<S26>/Bus Assignment'
    //   Constant: '<S30>/Constant1'

    p01_car0_B.BusAssignment_o.cpseq[static_cast<int32_T>
      (p01_car0_P.Constant1_Value)] = p01_car0_B.Selector;

    // BusAssignment: '<S26>/Bus Assignment' incorporates:
    //   Constant: '<S26>/Constant'
    //   Constant: '<S26>/Constant1'
    //   DataTypeConversion: '<S26>/Data Type Conversion'

    p01_car0_B.BusAssignment_o.cpseq_SL_Info.CurrentLength =
      p01_car0_ConstB.Width_c;
    p01_car0_B.BusAssignment_o.cur_cpid = static_cast<real_T>
      (p01_car0_P.Constant1_Value_d);
    p01_car0_B.BusAssignment_o.health = p01_car0_P.Constant_Value_d;

    // BusAssignment: '<S25>/Bus Assignment' incorporates:
    //   Constant: '<Root>/carid'
    //   Constant: '<S27>/Constant'
    //   MATLAB Function: '<S25>/MATLAB Function1'
    //   Outport: '<Root>/maneuvermsg'

    p01_car0_B.BusAssignment = p01_car0_P.Constant_Value;
    p01_car0_B.BusAssignment.carid = p01_car0_P.carid_Value;
    for (p01_car0_B.i = 0; p01_car0_B.i < 200; p01_car0_B.i++) {
      p01_car0_B.BusAssignment.breaks[p01_car0_B.i] =
        p01_car0_Y.maneuvermsg_h.points[3 * p01_car0_B.i];
      p01_car0_B.BusAssignment.s1[p01_car0_B.i] =
        p01_car0_Y.maneuvermsg_h.points[3 * p01_car0_B.i + 1];
      p01_car0_B.BusAssignment.s2[p01_car0_B.i] =
        p01_car0_Y.maneuvermsg_h.points[3 * p01_car0_B.i + 2];
      p01_car0_B.i_e = p01_car0_B.i << 1;
      p01_car0_B.selfidx = p01_car0_B.i << 2;
      p01_car0_B.fv[p01_car0_B.selfidx] =
        p01_car0_Y.maneuvermsg_h.coefs[p01_car0_B.i_e];
      p01_car0_B.fv[p01_car0_B.selfidx + 1] =
        p01_car0_Y.maneuvermsg_h.coefs[p01_car0_B.i_e + 400];
      p01_car0_B.fv[p01_car0_B.selfidx + 2] =
        p01_car0_Y.maneuvermsg_h.coefs[p01_car0_B.i_e + 800];
      p01_car0_B.fv[p01_car0_B.selfidx + 3] =
        p01_car0_Y.maneuvermsg_h.coefs[p01_car0_B.i_e + 1200];
    }

    std::memcpy(&p01_car0_B.BusAssignment.spline_coefs1[0], &p01_car0_B.fv[0],
                800U * sizeof(real32_T));

    // MATLAB Function: '<S25>/MATLAB Function1' incorporates:
    //   Outport: '<Root>/maneuvermsg'

    for (p01_car0_B.i = 0; p01_car0_B.i < 200; p01_car0_B.i++) {
      p01_car0_B.i_e = p01_car0_B.i << 1;
      p01_car0_B.selfidx = p01_car0_B.i << 2;
      p01_car0_B.fv[p01_car0_B.selfidx] =
        p01_car0_Y.maneuvermsg_h.coefs[p01_car0_B.i_e + 1];
      p01_car0_B.fv[p01_car0_B.selfidx + 1] =
        p01_car0_Y.maneuvermsg_h.coefs[p01_car0_B.i_e + 401];
      p01_car0_B.fv[p01_car0_B.selfidx + 2] =
        p01_car0_Y.maneuvermsg_h.coefs[p01_car0_B.i_e + 801];
      p01_car0_B.fv[p01_car0_B.selfidx + 3] =
        p01_car0_Y.maneuvermsg_h.coefs[p01_car0_B.i_e + 1201];
    }

    // BusAssignment: '<S25>/Bus Assignment' incorporates:
    //   Constant: '<S25>/Constant'
    //   Constant: '<S25>/Constant1'
    //   MATLAB Function: '<S25>/MATLAB Function1'
    //   Outport: '<Root>/maneuvermsg'

    std::memcpy(&p01_car0_B.BusAssignment.spline_coefs2[0], &p01_car0_B.fv[0],
                800U * sizeof(real32_T));
    std::memcpy(&p01_car0_B.BusAssignment.segments[0],
                &p01_car0_Y.maneuvermsg_h.segments[0], 200U * sizeof(uint32_T));
    p01_car0_B.BusAssignment.periodic = p01_car0_Y.maneuvermsg_h.periodic;
    p01_car0_B.BusAssignment.vmax = p01_car0_Y.maneuvermsg_h.vmax;
    p01_car0_B.BusAssignment.type = p01_car0_Y.maneuvermsg_h.type;
    p01_car0_B.BusAssignment.xref = p01_car0_Y.maneuvermsg_h.xref;
    p01_car0_B.BusAssignment.lapcount = 0U;
    p01_car0_B.BusAssignment.breaks_SL_Info.CurrentLength =
      p01_car0_Y.maneuvermsg_h.breakslen;
    p01_car0_B.BusAssignment.cpseq = p01_car0_B.BusAssignment_o;
    p01_car0_B.BusAssignment.s1_SL_Info.CurrentLength =
      p01_car0_P.Constant_Value_g;
    p01_car0_B.BusAssignment.segments_SL_Info.CurrentLength =
      p01_car0_P.Constant_Value_g;
    p01_car0_B.BusAssignment.s2_SL_Info.CurrentLength =
      p01_car0_P.Constant_Value_g;
    p01_car0_B.BusAssignment.spline_coefs1_SL_Info.CurrentLength =
      p01_car0_P.Constant1_Value_a;
    p01_car0_B.BusAssignment.spline_coefs2_SL_Info.CurrentLength =
      p01_car0_P.Constant1_Value_a;

    // MATLABSystem: '<S29>/SinkBlock'
    Pub_p01_car0_732.publish(&p01_car0_B.BusAssignment);
  }

  // End of Outputs for SubSystem: '<S1>/triggered poly planner with message creation' 
  // End of Outputs for SubSystem: '<Root>/maneuver msg'

  // Outport: '<Root>/default' incorporates:
  //   Inport: '<Root>/defaultin'

  p01_car0_Y.default_c1 = p01_car0_U.defaultin;
}

// Model initialize function
void p01_car0::initialize()
{
  // Registration code

  // initialize non-finites
  rt_InitInfAndNaN(sizeof(real_T));

  // InitializeConditions for Logic: '<S12>/OR' incorporates:
  //   UnitDelay: '<S12>/Unit Delay'

  p01_car0_DW.UnitDelay_DSTATE = p01_car0_P.UnitDelay_InitialCondition;

  // SystemInitialize for Enabled SubSystem: '<S13>/Enabled Subsystem'
  // SystemInitialize for SignalConversion generated from: '<S15>/In1' incorporates:
  //   Outport: '<S15>/Out1'

  p01_car0_B.In1_g = p01_car0_P.Out1_Y0_k;

  // End of SystemInitialize for SubSystem: '<S13>/Enabled Subsystem'

  // SystemInitialize for Enabled SubSystem: '<S21>/Enabled Subsystem'
  // SystemInitialize for SignalConversion generated from: '<S22>/In1' incorporates:
  //   Outport: '<S22>/Out1'

  p01_car0_B.In1 = p01_car0_P.Out1_Y0;

  // End of SystemInitialize for SubSystem: '<S21>/Enabled Subsystem'

  // SystemInitialize for Enabled SubSystem: '<S1>/triggered poly planner with message creation' 
  // InitializeConditions for Delay: '<S5>/Delay'
  p01_car0_DW.Delay_DSTATE = p01_car0_P.Delay_InitialCondition;

  // SystemInitialize for Chart: '<S8>/velocity observation and lane localization' 
  p01_car0_DW.tmpid = 1U;

  // Chart: '<S5>/Maneuver FSM'
  p01_car0_DW.is_c3_mad_lib = p01_car0_IN_PathFollow;

  // SystemInitialize for Outport: '<S5>/maneuver'
  p01_car0_B.maneuver_h = p01_car0_P.maneuver_Y0;

  // End of SystemInitialize for SubSystem: '<S1>/triggered poly planner with message creation' 

  // SystemInitialize for Enabled SubSystem: '<Root>/maneuver msg'
  // Start for MATLABSystem: '<S29>/SinkBlock'
  p01_car0_SystemCore_setup_at(&p01_car0_DW.obj_g);

  // SystemInitialize for Outport: '<Root>/maneuvermsg' incorporates:
  //   Outport: '<S4>/maneuvermsg'

  p01_car0_Y.maneuvermsg_h = p01_car0_P.maneuvermsg_Y0;

  // End of SystemInitialize for SubSystem: '<Root>/maneuver msg'

  // Start for MATLABSystem: '<S13>/SourceBlock'
  p01_car0_SystemCore_setup(&p01_car0_DW.obj_f);

  // Start for MATLABSystem: '<S21>/SourceBlock'
  p01_car0_SystemCore_setup_a(&p01_car0_DW.obj);
}

// Model terminate function
void p01_car0::terminate()
{
  // Terminate for MATLABSystem: '<S13>/SourceBlock'
  if (!p01_car0_DW.obj_f.matlabCodegenIsDeleted) {
    p01_car0_DW.obj_f.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S13>/SourceBlock'

  // Terminate for MATLABSystem: '<S21>/SourceBlock'
  if (!p01_car0_DW.obj.matlabCodegenIsDeleted) {
    p01_car0_DW.obj.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S21>/SourceBlock'

  // Terminate for Enabled SubSystem: '<Root>/maneuver msg'
  // Terminate for MATLABSystem: '<S29>/SinkBlock'
  if (!p01_car0_DW.obj_g.matlabCodegenIsDeleted) {
    p01_car0_DW.obj_g.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S29>/SinkBlock'
  // End of Terminate for SubSystem: '<Root>/maneuver msg'
}

// Constructor
p01_car0::p01_car0() :
  p01_car0_U(),
  p01_car0_Y(),
  p01_car0_B(),
  p01_car0_DW(),
  p01_car0_M()
{
  // Currently there is no constructor body generated.
}

// Destructor
// Currently there is no destructor body generated.
p01_car0::~p01_car0() = default;

// Real-Time Model get method
RT_MODEL_p01_car0_T * p01_car0::getRTM()
{
  return (&p01_car0_M);
}

//
// File trailer for generated code.
//
// [EOF]
//
