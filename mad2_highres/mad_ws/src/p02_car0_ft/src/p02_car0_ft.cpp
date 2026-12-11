//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: p02_car0_ft.cpp
//
// Code generated for Simulink model 'p02_car0_ft'.
//
// Model version                  : 4.6
// Simulink Coder version         : 9.9 (R2023a) 19-Nov-2022
// C/C++ source code generated on : Wed Aug  9 11:11:20 2023
//
// Target selection: ert.tlc
// Embedded hardware selection: Intel->x86-64 (Linux 64)
// Code generation objectives: Unspecified
// Validation result: Not run
//
#include "p02_car0_ft.h"
#include "rtwtypes.h"
#include "p02_car0_ft_types.h"
#include <cmath>
#include <cstring>
#include <xmmintrin.h>
#include "p02_car0_ft_private.h"
#include "rmw/qos_profiles.h"
#include "rmw/types.h"
#include <stddef.h>
#include "rt_defines.h"
#include <cstdlib>

extern "C"
{

#include "rt_nonfinite.h"

}

// Named constants for Chart: '<S6>/Maneuver FSM'
const uint8_T p02_car0_f_IN_BreakupLaneChange{ 1U };

const uint8_T p02_car0_ft_IN_LaneChange{ 2U };

const uint8_T p02_car0_ft_IN_Parking{ 3U };

const uint8_T p02_car0_ft_IN_PathFollow{ 4U };

// Named constants for Chart: '<S13>/standstill detection and lane localization' 
const uint8_T p02_car0_ft_IN_Breakup{ 1U };

const uint8_T p02_car0_ft_IN_Detected{ 2U };

const uint8_T p02_car0_ft_IN_NoDetection{ 3U };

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
//    '<S10>/Extract seqctr mutex'
//    '<S11>/Extract seqctr mutex'
//
void p02_car0_ft::p02_car0_ft_Extractseqctrmutex(uint64_T rtu_seqctr, uint32_T
  rty_y[8])
{
  uint64_T tmp;
  tmp = rtu_seqctr;
  if (rtu_seqctr > 4294967295UL) {
    tmp = 4294967295UL;
  }

  rty_y[0] = static_cast<uint32_T>(tmp);
  rty_y[1] = 0U;
  rty_y[2] = 0U;
  rty_y[3] = 0U;
  rty_y[4] = 0U;
  rty_y[5] = 0U;
  rty_y[6] = 0U;
  rty_y[7] = 0U;
}

// Function for MATLAB Function: '<S13>/getLeadID'
void p02_car0_ft::p02_car0_ft_mbc_ppval_a(uint32_T varargin_1, const real32_T
  varargin_2[200], const real32_T varargin_3[1600], real32_T varargin_4, int32_T
  varargin_5, real32_T y[2], real32_T yd[2], real32_T ydd[2], int32_T *pidx)
{
  *pidx = varargin_5;
  if (varargin_5 > 1073741823) {
    p02_car0_ft_B.b = MAX_int32_T;
  } else if (varargin_5 <= -1073741824) {
    p02_car0_ft_B.b = MIN_int32_T;
  } else {
    p02_car0_ft_B.b = varargin_5 << 1;
  }

  if (p02_car0_ft_B.b < -2147483647) {
    p02_car0_ft_B.b = MIN_int32_T;
  } else {
    p02_car0_ft_B.b--;
  }

  for (p02_car0_ft_B.y_tmp = 0; p02_car0_ft_B.y_tmp < 4; p02_car0_ft_B.y_tmp++)
  {
    p02_car0_ft_B.c_tmp_f = 400 * p02_car0_ft_B.y_tmp + p02_car0_ft_B.b;
    p02_car0_ft_B.c_tmp_p = p02_car0_ft_B.y_tmp << 1;
    p02_car0_ft_B.c_p[p02_car0_ft_B.c_tmp_p] = varargin_3[p02_car0_ft_B.c_tmp_f
      - 1];
    p02_car0_ft_B.c_p[p02_car0_ft_B.c_tmp_p + 1] =
      varargin_3[p02_car0_ft_B.c_tmp_f];
  }

  p02_car0_ft_B.dx_m = (varargin_4 - varargin_2[static_cast<int32_T>(varargin_1)
                        - 1] * 0.0F) - varargin_2[varargin_5 - 1];
  p02_car0_ft_B.y_m = p02_car0_ft_B.c_p[0];
  p02_car0_ft_B.y_j = p02_car0_ft_B.c_p[1];
  for (p02_car0_ft_B.b = 0; p02_car0_ft_B.b < 3; p02_car0_ft_B.b++) {
    p02_car0_ft_B.y_tmp = (p02_car0_ft_B.b + 1) << 1;
    p02_car0_ft_B.y_m = p02_car0_ft_B.y_m * p02_car0_ft_B.dx_m +
      p02_car0_ft_B.c_p[p02_car0_ft_B.y_tmp];
    p02_car0_ft_B.y_j = p02_car0_ft_B.c_p[p02_car0_ft_B.y_tmp + 1] +
      p02_car0_ft_B.y_j * p02_car0_ft_B.dx_m;
  }

  y[1] = p02_car0_ft_B.y_j;
  y[0] = p02_car0_ft_B.y_m;
  p02_car0_ft_B.y_m = 2.0F * p02_car0_ft_B.c_p[2];
  yd[0] = (3.0F * p02_car0_ft_B.c_p[0] * p02_car0_ft_B.dx_m + p02_car0_ft_B.y_m)
    * p02_car0_ft_B.dx_m + p02_car0_ft_B.c_p[4];
  ydd[0] = 6.0F * p02_car0_ft_B.c_p[0] * p02_car0_ft_B.dx_m + p02_car0_ft_B.y_m;
  p02_car0_ft_B.y_m = 2.0F * p02_car0_ft_B.c_p[3];
  yd[1] = (3.0F * p02_car0_ft_B.c_p[1] * p02_car0_ft_B.dx_m + p02_car0_ft_B.y_m)
    * p02_car0_ft_B.dx_m + p02_car0_ft_B.c_p[5];
  ydd[1] = 6.0F * p02_car0_ft_B.c_p[1] * p02_car0_ft_B.dx_m + p02_car0_ft_B.y_m;
}

real32_T p02_car0_ft::p02_car0_ft_rt_atan2f_snf(real32_T u0, real32_T u1)
{
  real32_T y;
  if (std::isnan(u0) || std::isnan(u1)) {
    y = (rtNaNF);
  } else if (std::isinf(u0) && std::isinf(u1)) {
    if (u0 > 0.0F) {
      p02_car0_ft_B.i2 = 1;
    } else {
      p02_car0_ft_B.i2 = -1;
    }

    if (u1 > 0.0F) {
      p02_car0_ft_B.i3 = 1;
    } else {
      p02_car0_ft_B.i3 = -1;
    }

    y = std::atan2(static_cast<real32_T>(p02_car0_ft_B.i2), static_cast<real32_T>
                   (p02_car0_ft_B.i3));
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

real32_T rt_powf_snf(real32_T u0, real32_T u1)
{
  real32_T y;
  if (std::isnan(u0) || std::isnan(u1)) {
    y = (rtNaNF);
  } else {
    real32_T tmp;
    real32_T tmp_0;
    tmp = std::abs(u0);
    tmp_0 = std::abs(u1);
    if (std::isinf(u1)) {
      if (tmp == 1.0F) {
        y = 1.0F;
      } else if (tmp > 1.0F) {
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
    } else if (tmp_0 == 0.0F) {
      y = 1.0F;
    } else if (tmp_0 == 1.0F) {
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

// Function for MATLAB Function: '<S13>/getLeadID'
void p02_car0_ft::p02_ca_mbc_spline_get_reference(const real32_T s[2], uint32_T
  breakslen, const real32_T points[600], const real32_T ppcoefs[1600], boolean_T
  periodic, real_T vref, real_T Tt, real32_T w[5], int32_T *widx)
{
  boolean_T exitg1;
  if (breakslen > 0U) {
    p02_car0_ft_B.u1 = breakslen;
    if (breakslen > 2147483647U) {
      p02_car0_ft_B.u1 = 2147483647U;
    }

    p02_car0_ft_B.n = static_cast<int32_T>(p02_car0_ft_B.u1);
    p02_car0_ft_B.dmin = (rtInfF);
    p02_car0_ft_B.lap_m = -1;
    std::memset(&p02_car0_ft_B.d[0], 0, 200U * sizeof(real32_T));
    for (p02_car0_ft_B.i_m = 0; p02_car0_ft_B.i_m < p02_car0_ft_B.n;
         p02_car0_ft_B.i_m++) {
      p02_car0_ft_B.wxlookahead = points[3 * p02_car0_ft_B.i_m + 1] - s[0];
      p02_car0_ft_B.x12_n = points[3 * p02_car0_ft_B.i_m + 2] - s[1];
      p02_car0_ft_B.wxlookahead = p02_car0_ft_B.wxlookahead *
        p02_car0_ft_B.wxlookahead + p02_car0_ft_B.x12_n * p02_car0_ft_B.x12_n;
      p02_car0_ft_B.d[p02_car0_ft_B.i_m] = p02_car0_ft_B.wxlookahead;
      if (p02_car0_ft_B.wxlookahead < p02_car0_ft_B.dmin) {
        p02_car0_ft_B.dmin = p02_car0_ft_B.wxlookahead;
        p02_car0_ft_B.lap_m = p02_car0_ft_B.i_m;
      }
    }

    p02_car0_ft_B.i_m = p02_car0_ft_B.lap_m;
    if (p02_car0_ft_B.lap_m + 1 > 2147483646) {
      p02_car0_ft_B.n = MAX_int32_T;
    } else {
      p02_car0_ft_B.n = p02_car0_ft_B.lap_m + 2;
    }

    if (periodic) {
      if (p02_car0_ft_B.lap_m < 1) {
        p02_car0_ft_B.i_m = static_cast<int32_T>(p02_car0_ft_B.u1) - 1;
      }

      if (p02_car0_ft_B.n > static_cast<int32_T>(p02_car0_ft_B.u1)) {
        p02_car0_ft_B.n = 2;
      }
    }

    if ((p02_car0_ft_B.i_m >= 1) && (p02_car0_ft_B.i_m <= static_cast<int32_T>
         (p02_car0_ft_B.u1))) {
      if (p02_car0_ft_B.n > static_cast<int32_T>(p02_car0_ft_B.u1)) {
        p02_car0_ft_B.n = p02_car0_ft_B.lap_m + 1;
        p02_car0_ft_B.lap_m = p02_car0_ft_B.i_m - 1;
      } else if (p02_car0_ft_B.d[p02_car0_ft_B.i_m - 1] <
                 p02_car0_ft_B.d[p02_car0_ft_B.n - 1]) {
        p02_car0_ft_B.n = p02_car0_ft_B.lap_m + 1;
        p02_car0_ft_B.lap_m = p02_car0_ft_B.i_m - 1;
      }
    }

    p02_car0_ft_B.i_m = (p02_car0_ft_B.n - 1) * 3;
    p02_car0_ft_B.dmin = points[3 * p02_car0_ft_B.lap_m + 1];
    p02_car0_ft_B.d12[0] = points[p02_car0_ft_B.i_m + 1] - p02_car0_ft_B.dmin;
    p02_car0_ft_B.deltax = points[3 * p02_car0_ft_B.lap_m + 2];
    p02_car0_ft_B.d12[1] = points[p02_car0_ft_B.i_m + 2] - p02_car0_ft_B.deltax;
    p02_car0_ft_B.wxlookahead = points[3 * p02_car0_ft_B.lap_m];
    p02_car0_ft_B.x12_n = points[p02_car0_ft_B.i_m] - p02_car0_ft_B.wxlookahead;
    if (periodic) {
      p02_car0_ft_B.xinit_m = points[(static_cast<int32_T>(breakslen) - 1) * 3];
      if (p02_car0_ft_B.x12_n > p02_car0_ft_B.xinit_m) {
        p02_car0_ft_B.x12_n -= p02_car0_ft_B.xinit_m;
      } else if (p02_car0_ft_B.x12_n < 0.0F) {
        p02_car0_ft_B.x12_n += p02_car0_ft_B.xinit_m;
      }
    }

    p02_car0_ft_B.dmin = ((s[0] - p02_car0_ft_B.dmin) * p02_car0_ft_B.d12[0] +
                          (s[1] - p02_car0_ft_B.deltax) * p02_car0_ft_B.d12[1]) *
      p02_car0_ft_B.x12_n / (p02_car0_ft_B.d12[0] * p02_car0_ft_B.d12[0] +
      p02_car0_ft_B.d12[1] * p02_car0_ft_B.d12[1]);
    if (p02_car0_ft_B.dmin < 0.0F) {
      p02_car0_ft_B.dmin -= p02_car0_ft_B.dmin;
    } else if (p02_car0_ft_B.dmin > p02_car0_ft_B.x12_n) {
      p02_car0_ft_B.dmin = p02_car0_ft_B.x12_n;
    }

    p02_car0_ft_B.xinit_m = p02_car0_ft_B.wxlookahead + p02_car0_ft_B.dmin;
    p02_car0_ft_B.dmin = p02_car0_ft_B.xinit_m;
    p02_car0_ft_B.n = 0;
    exitg1 = false;
    while ((!exitg1) && (p02_car0_ft_B.n < 3)) {
      for (p02_car0_ft_B.i_m = 0; p02_car0_ft_B.i_m < 200; p02_car0_ft_B.i_m++)
      {
        p02_car0_ft_B.d[p02_car0_ft_B.i_m] = points[3 * p02_car0_ft_B.i_m];
      }

      p02_car0_ft_mbc_ppval_a(breakslen, p02_car0_ft_B.d, ppcoefs,
        p02_car0_ft_B.dmin, p02_car0_ft_B.lap_m + 1, p02_car0_ft_B.d12,
        p02_car0_ft_B.sdv, p02_car0_ft_B.sddv, &p02_car0_ft_B.i_m);
      p02_car0_ft_B.deltax = s[0] - p02_car0_ft_B.d12[0];
      p02_car0_ft_B.ddd_tmp = s[1] - p02_car0_ft_B.d12[1];
      p02_car0_ft_B.ddd_c = ((1.0F - p02_car0_ft_B.deltax * p02_car0_ft_B.sddv[0])
        - p02_car0_ft_B.ddd_tmp * p02_car0_ft_B.sddv[1]) * 2.0F;
      if (std::abs(p02_car0_ft_B.ddd_c) < 0.001) {
        exitg1 = true;
      } else {
        p02_car0_ft_B.deltax = -((p02_car0_ft_B.deltax * p02_car0_ft_B.sdv[0] +
          p02_car0_ft_B.ddd_tmp * p02_car0_ft_B.sdv[1]) * -2.0F) /
          p02_car0_ft_B.ddd_c;
        p02_car0_ft_B.dmin += p02_car0_ft_B.deltax;
        if (std::abs(p02_car0_ft_B.deltax) < 0.001) {
          exitg1 = true;
        } else {
          p02_car0_ft_B.n++;
        }
      }
    }

    if (p02_car0_ft_B.dmin < p02_car0_ft_B.wxlookahead) {
      p02_car0_ft_B.dmin = p02_car0_ft_B.xinit_m;
    } else if (p02_car0_ft_B.dmin > p02_car0_ft_B.wxlookahead +
               p02_car0_ft_B.x12_n) {
      p02_car0_ft_B.dmin = p02_car0_ft_B.xinit_m;
    }

    for (p02_car0_ft_B.i_m = 0; p02_car0_ft_B.i_m < 200; p02_car0_ft_B.i_m++) {
      p02_car0_ft_B.d[p02_car0_ft_B.i_m] = points[3 * p02_car0_ft_B.i_m];
    }

    p02_car0_ft_mbc_ppval_a(breakslen, p02_car0_ft_B.d, ppcoefs,
      p02_car0_ft_B.dmin, p02_car0_ft_B.lap_m + 1, p02_car0_ft_B.d12,
      p02_car0_ft_B.sdv, p02_car0_ft_B.sddv, &p02_car0_ft_B.i_m);
    p02_car0_ft_B.wxlookahead = static_cast<real32_T>(vref * Tt) +
      p02_car0_ft_B.dmin;
    if (periodic) {
      p02_car0_ft_B.xinit_m = points[(static_cast<int32_T>(breakslen) - 1) * 3];
      if (p02_car0_ft_B.wxlookahead > p02_car0_ft_B.xinit_m) {
        p02_car0_ft_B.wxlookahead -= p02_car0_ft_B.xinit_m;
      } else if (p02_car0_ft_B.dmin < 0.0F) {
        p02_car0_ft_B.wxlookahead += p02_car0_ft_B.xinit_m;
      }
    }

    p02_car0_ft_B.lap_m = 0;
    p02_car0_ft_B.xinit_m = points[(static_cast<int32_T>(breakslen) - 1) * 3];
    if (p02_car0_ft_B.wxlookahead > p02_car0_ft_B.xinit_m) {
      p02_car0_ft_B.lap_m = 1;
    }

    p02_car0_ft_B.wxlookahead -= p02_car0_ft_B.xinit_m * static_cast<real32_T>
      (p02_car0_ft_B.lap_m);
    *widx = 1;
    p02_car0_ft_B.u1 = breakslen;
    if (breakslen > 2147483647U) {
      p02_car0_ft_B.u1 = 2147483647U;
    }

    p02_car0_ft_B.lap_m = static_cast<int32_T>(p02_car0_ft_B.u1);
    while (*widx < p02_car0_ft_B.lap_m - 1) {
      if ((*widx < 0) && (p02_car0_ft_B.lap_m < MIN_int32_T - *widx)) {
        p02_car0_ft_B.i_m = MIN_int32_T;
      } else if ((*widx > 0) && (p02_car0_ft_B.lap_m > MAX_int32_T - *widx)) {
        p02_car0_ft_B.i_m = MAX_int32_T;
      } else {
        p02_car0_ft_B.i_m = *widx + p02_car0_ft_B.lap_m;
      }

      p02_car0_ft_B.i_m = static_cast<int32_T>(std::floor(static_cast<real32_T>
        (p02_car0_ft_B.i_m) / 2.0F));
      p02_car0_ft_B.xinit_m = points[(p02_car0_ft_B.i_m - 1) * 3];
      if (p02_car0_ft_B.wxlookahead >= p02_car0_ft_B.xinit_m) {
        *widx = p02_car0_ft_B.i_m;
      } else if (p02_car0_ft_B.wxlookahead < p02_car0_ft_B.xinit_m) {
        p02_car0_ft_B.lap_m = p02_car0_ft_B.i_m;
      }
    }

    if (*widx > 1073741823) {
      p02_car0_ft_B.lap_m = MAX_int32_T;
    } else if (*widx <= -1073741824) {
      p02_car0_ft_B.lap_m = MIN_int32_T;
    } else {
      p02_car0_ft_B.lap_m = *widx << 1;
    }

    for (p02_car0_ft_B.i_m = 0; p02_car0_ft_B.i_m < 4; p02_car0_ft_B.i_m++) {
      p02_car0_ft_B.n = 400 * p02_car0_ft_B.i_m + p02_car0_ft_B.lap_m;
      p02_car0_ft_B.c_tmp_cn = p02_car0_ft_B.i_m << 1;
      p02_car0_ft_B.c_n[p02_car0_ft_B.c_tmp_cn] = ppcoefs[p02_car0_ft_B.n - 2];
      p02_car0_ft_B.c_n[p02_car0_ft_B.c_tmp_cn + 1] = ppcoefs[p02_car0_ft_B.n -
        1];
    }

    p02_car0_ft_B.wxlookahead -= points[(*widx - 1) * 3];
    p02_car0_ft_B.x12_n = 2.0F * p02_car0_ft_B.c_n[2];
    p02_car0_ft_B.xinit_m = (3.0F * p02_car0_ft_B.c_n[0] *
      p02_car0_ft_B.wxlookahead + p02_car0_ft_B.x12_n) *
      p02_car0_ft_B.wxlookahead + p02_car0_ft_B.c_n[4];
    p02_car0_ft_B.deltax = 6.0F * p02_car0_ft_B.c_n[0] *
      p02_car0_ft_B.wxlookahead + p02_car0_ft_B.x12_n;
    p02_car0_ft_B.x12_n = 2.0F * p02_car0_ft_B.c_n[3];
    p02_car0_ft_B.ddd_tmp = (3.0F * p02_car0_ft_B.c_n[1] *
      p02_car0_ft_B.wxlookahead + p02_car0_ft_B.x12_n) *
      p02_car0_ft_B.wxlookahead + p02_car0_ft_B.c_n[5];
    w[0] = p02_car0_ft_B.dmin;
    w[1] = p02_car0_ft_rt_atan2f_snf(p02_car0_ft_B.sdv[1], p02_car0_ft_B.sdv[0]);
    w[2] = p02_car0_ft_B.d12[0];
    w[3] = p02_car0_ft_B.d12[1];
    w[4] = ((6.0F * p02_car0_ft_B.c_n[1] * p02_car0_ft_B.wxlookahead +
             p02_car0_ft_B.x12_n) * p02_car0_ft_B.xinit_m - p02_car0_ft_B.deltax
            * p02_car0_ft_B.ddd_tmp) / rt_powf_snf(std::sqrt
      (p02_car0_ft_B.xinit_m * p02_car0_ft_B.xinit_m + p02_car0_ft_B.ddd_tmp *
       p02_car0_ft_B.ddd_tmp), 3.0F);
  } else {
    for (p02_car0_ft_B.i_m = 0; p02_car0_ft_B.i_m < 5; p02_car0_ft_B.i_m++) {
      w[p02_car0_ft_B.i_m] = 0.0F;
    }

    *widx = -1;
  }
}

void p02_car0_ft::p02_c_emxEnsureCapacity_uint8_T(emxArray_uint8_T_p02_car0_ft_T
  *emxArray, int32_T oldNumel)
{
  int32_T i;
  int32_T newNumel;
  void *newData;
  if (oldNumel < 0) {
    oldNumel = 0;
  }

  newNumel = 1;
  for (i = 0; i < emxArray->numDimensions; i++) {
    newNumel *= emxArray->size[i];
  }

  if (newNumel > emxArray->allocatedSize) {
    i = emxArray->allocatedSize;
    if (i < 16) {
      i = 16;
    }

    while (i < newNumel) {
      if (i > 1073741823) {
        i = MAX_int32_T;
      } else {
        i <<= 1;
      }
    }

    newData = std::calloc(static_cast<uint32_T>(i), sizeof(uint8_T));
    if (emxArray->data != nullptr) {
      std::memcpy(newData, emxArray->data, sizeof(uint8_T)
                  * static_cast<uint32_T>(oldNumel));
      if (emxArray->canFreeData) {
        std::free(emxArray->data);
      }
    }

    emxArray->data = static_cast<uint8_T *>(newData);
    emxArray->allocatedSize = i;
    emxArray->canFreeData = true;
  }
}

void p02_car0_ft::p02_car0_ft_emxInit_real32_T(emxArray_real32_T_p02_car0_ft_T **
  pEmxArray, int32_T numDimensions)
{
  emxArray_real32_T_p02_car0_ft_T *emxArray;
  *pEmxArray = static_cast<emxArray_real32_T_p02_car0_ft_T *>(std::malloc(sizeof
    (emxArray_real32_T_p02_car0_ft_T)));
  emxArray = *pEmxArray;
  emxArray->data = static_cast<real32_T *>(nullptr);
  emxArray->numDimensions = numDimensions;
  emxArray->size = static_cast<int32_T *>(std::malloc(sizeof(int32_T) *
    static_cast<uint32_T>(numDimensions)));
  emxArray->allocatedSize = 0;
  emxArray->canFreeData = true;
  for (int32_T i{0}; i < numDimensions; i++) {
    emxArray->size[i] = 0;
  }
}

void p02_car0_ft::p02__emxEnsureCapacity_real32_T
  (emxArray_real32_T_p02_car0_ft_T *emxArray, int32_T oldNumel)
{
  void *newData;
  if (oldNumel < 0) {
    oldNumel = 0;
  }

  p02_car0_ft_B.newNumel = 1;
  for (p02_car0_ft_B.i_l = 0; p02_car0_ft_B.i_l < emxArray->numDimensions;
       p02_car0_ft_B.i_l++) {
    p02_car0_ft_B.newNumel *= emxArray->size[p02_car0_ft_B.i_l];
  }

  if (p02_car0_ft_B.newNumel > emxArray->allocatedSize) {
    p02_car0_ft_B.i_l = emxArray->allocatedSize;
    if (p02_car0_ft_B.i_l < 16) {
      p02_car0_ft_B.i_l = 16;
    }

    while (p02_car0_ft_B.i_l < p02_car0_ft_B.newNumel) {
      if (p02_car0_ft_B.i_l > 1073741823) {
        p02_car0_ft_B.i_l = MAX_int32_T;
      } else {
        p02_car0_ft_B.i_l <<= 1;
      }
    }

    newData = std::calloc(static_cast<uint32_T>(p02_car0_ft_B.i_l), sizeof
                          (real32_T));
    if (emxArray->data != nullptr) {
      std::memcpy(newData, emxArray->data, sizeof(real32_T)
                  * static_cast<uint32_T>(oldNumel));
      if (emxArray->canFreeData) {
        std::free(emxArray->data);
      }
    }

    emxArray->data = static_cast<real32_T *>(newData);
    emxArray->allocatedSize = p02_car0_ft_B.i_l;
    emxArray->canFreeData = true;
  }
}

// Function for MATLAB Function: '<S7>/Local Planner'
void p02_car0_ft::p02_car0_ft_mbc_ppval(uint32_T varargin_1, const real32_T
  varargin_2[200], const real32_T varargin_3[1600], const
  emxArray_real32_T_p02_car0_ft_T *varargin_4, emxArray_real32_T_p02_car0_ft_T
  *y)
{
  p02_car0_ft_B.lap_o = 0.0F;
  p02_car0_ft_B.f = varargin_2[static_cast<int32_T>(varargin_1) - 1];
  p02_car0_ft_B.bidx2_f = 0;
  if (varargin_4->data[p02_car0_ft_B.bidx2_f] > p02_car0_ft_B.f) {
    p02_car0_ft_B.lap_o = 1.0F;
  }

  p02_car0_ft_B.dx_i = varargin_4->data[p02_car0_ft_B.bidx2_f] - p02_car0_ft_B.f
    * p02_car0_ft_B.lap_o;
  p02_car0_ft_B.bidx1_i = 1;
  p02_car0_ft_B.u = varargin_1;
  if (varargin_1 > 2147483647U) {
    p02_car0_ft_B.u = 2147483647U;
  }

  p02_car0_ft_B.bidx2_f = static_cast<int32_T>(p02_car0_ft_B.u);
  while (p02_car0_ft_B.bidx1_i < p02_car0_ft_B.bidx2_f - 1) {
    if ((p02_car0_ft_B.bidx1_i < 0) && (p02_car0_ft_B.bidx2_f < MIN_int32_T
         - p02_car0_ft_B.bidx1_i)) {
      p02_car0_ft_B.d_g = MIN_int32_T;
    } else if ((p02_car0_ft_B.bidx1_i > 0) && (p02_car0_ft_B.bidx2_f >
                MAX_int32_T - p02_car0_ft_B.bidx1_i)) {
      p02_car0_ft_B.d_g = MAX_int32_T;
    } else {
      p02_car0_ft_B.d_g = p02_car0_ft_B.bidx1_i + p02_car0_ft_B.bidx2_f;
    }

    p02_car0_ft_B.pidx_f = static_cast<int32_T>(std::floor(static_cast<real32_T>
      (p02_car0_ft_B.d_g) / 2.0F));
    p02_car0_ft_B.x_n = varargin_2[p02_car0_ft_B.pidx_f - 1];
    if (p02_car0_ft_B.dx_i >= p02_car0_ft_B.x_n) {
      p02_car0_ft_B.bidx1_i = p02_car0_ft_B.pidx_f;
    } else if (p02_car0_ft_B.dx_i < p02_car0_ft_B.x_n) {
      p02_car0_ft_B.bidx2_f = p02_car0_ft_B.pidx_f;
    }
  }

  p02_car0_ft_B.pidx_f = p02_car0_ft_B.bidx1_i;
  p02_car0_ft_B.bidx2_f = y->size[0] * y->size[1];
  y->size[0] = 2;
  y->size[1] = varargin_4->size[1];
  p02__emxEnsureCapacity_real32_T(y, p02_car0_ft_B.bidx2_f);
  p02_car0_ft_B.bidx2_f = varargin_4->size[1] << 1;
  if (p02_car0_ft_B.bidx2_f - 1 >= 0) {
    std::memset(&y->data[0], 0, static_cast<uint32_T>(p02_car0_ft_B.bidx2_f) *
                sizeof(real32_T));
  }

  p02_car0_ft_B.bidx1_i = varargin_4->size[1];
  for (p02_car0_ft_B.bidx2_f = 0; p02_car0_ft_B.bidx2_f < p02_car0_ft_B.bidx1_i;
       p02_car0_ft_B.bidx2_f++) {
    p02_car0_ft_B.dx_i = varargin_4->data[p02_car0_ft_B.bidx2_f];
    p02_car0_ft_B.x_n = p02_car0_ft_B.dx_i - p02_car0_ft_B.f *
      p02_car0_ft_B.lap_o;
    if (p02_car0_ft_B.bidx2_f + 1 > 1) {
      if (p02_car0_ft_B.x_n >= varargin_2[p02_car0_ft_B.pidx_f]) {
        p02_car0_ft_B.pidx_f++;
      }

      p02_car0_ft_B.u = varargin_1;
      if (varargin_1 > 2147483647U) {
        p02_car0_ft_B.u = 2147483647U;
      }

      if (p02_car0_ft_B.pidx_f >= static_cast<int32_T>(p02_car0_ft_B.u)) {
        p02_car0_ft_B.lap_o++;
        p02_car0_ft_B.x_n = p02_car0_ft_B.dx_i - p02_car0_ft_B.f *
          p02_car0_ft_B.lap_o;
        p02_car0_ft_B.pidx_f = 1;
      }
    }

    if (p02_car0_ft_B.pidx_f > 1073741823) {
      p02_car0_ft_B.d_g = MAX_int32_T;
    } else if (p02_car0_ft_B.pidx_f <= -1073741824) {
      p02_car0_ft_B.d_g = MIN_int32_T;
    } else {
      p02_car0_ft_B.d_g = p02_car0_ft_B.pidx_f << 1;
    }

    if (p02_car0_ft_B.d_g < -2147483647) {
      p02_car0_ft_B.qY = MIN_int32_T;
    } else {
      p02_car0_ft_B.qY = p02_car0_ft_B.d_g - 1;
    }

    for (p02_car0_ft_B.d_g = 0; p02_car0_ft_B.d_g < 4; p02_car0_ft_B.d_g++) {
      p02_car0_ft_B.c_tmp_c = 400 * p02_car0_ft_B.d_g + p02_car0_ft_B.qY;
      p02_car0_ft_B.c_tmp_o3 = p02_car0_ft_B.d_g << 1;
      p02_car0_ft_B.c_m[p02_car0_ft_B.c_tmp_o3] =
        varargin_3[p02_car0_ft_B.c_tmp_c - 1];
      p02_car0_ft_B.c_m[p02_car0_ft_B.c_tmp_o3 + 1] =
        varargin_3[p02_car0_ft_B.c_tmp_c];
    }

    p02_car0_ft_B.dx_i = p02_car0_ft_B.x_n - varargin_2[p02_car0_ft_B.pidx_f - 1];
    p02_car0_ft_B.x_n = p02_car0_ft_B.c_m[0];
    p02_car0_ft_B.y_o = p02_car0_ft_B.c_m[1];
    for (p02_car0_ft_B.d_g = 0; p02_car0_ft_B.d_g < 3; p02_car0_ft_B.d_g++) {
      p02_car0_ft_B.qY = (p02_car0_ft_B.d_g + 1) << 1;
      p02_car0_ft_B.x_n = p02_car0_ft_B.x_n * p02_car0_ft_B.dx_i +
        p02_car0_ft_B.c_m[p02_car0_ft_B.qY];
      p02_car0_ft_B.y_o = p02_car0_ft_B.c_m[p02_car0_ft_B.qY + 1] +
        p02_car0_ft_B.y_o * p02_car0_ft_B.dx_i;
    }

    y->data[1 + (p02_car0_ft_B.bidx2_f << 1)] = p02_car0_ft_B.y_o;
    y->data[p02_car0_ft_B.bidx2_f << 1] = p02_car0_ft_B.x_n;
  }
}

void p02_car0_ft::p02_car0_ft_emxFree_real32_T(emxArray_real32_T_p02_car0_ft_T **
  pEmxArray)
{
  if (*pEmxArray != static_cast<emxArray_real32_T_p02_car0_ft_T *>(nullptr)) {
    if (((*pEmxArray)->data != static_cast<real32_T *>(nullptr)) && (*pEmxArray
        )->canFreeData) {
      std::free((*pEmxArray)->data);
    }

    std::free((*pEmxArray)->size);
    std::free(*pEmxArray);
    *pEmxArray = static_cast<emxArray_real32_T_p02_car0_ft_T *>(nullptr);
  }
}

// Function for MATLAB Function: '<S7>/Local Planner'
void p02_car0_ft::p02_car0_ft_Grid_path(Mbc_Grid_p02_car0_ft_T *self, uint32_T
  breakslen, const real32_T points[600], const real32_T coefs[1600])
{
  emxArray_real32_T_p02_car0_ft_T *s;
  emxArray_real32_T_p02_car0_ft_T *x;
  boolean_T guard1;
  p02_car0_ft_B.d_j = self->ds * 0.5F;
  p02_car0_ft_emxInit_real32_T(&x, 2);
  if (std::isnan(points[0])) {
    p02_car0_ft_B.b_k = x->size[0] * x->size[1];
    x->size[0] = 1;
    x->size[1] = 1;
    p02__emxEnsureCapacity_real32_T(x, p02_car0_ft_B.b_k);
    x->data[0] = (rtNaNF);
  } else if (std::isnan(p02_car0_ft_B.d_j)) {
    p02_car0_ft_B.b_k = x->size[0] * x->size[1];
    x->size[0] = 1;
    x->size[1] = 1;
    p02__emxEnsureCapacity_real32_T(x, p02_car0_ft_B.b_k);
    x->data[0] = (rtNaNF);
  } else {
    p02_car0_ft_B.b_k = (static_cast<int32_T>(breakslen) - 1) * 3;
    p02_car0_ft_B.b1 = points[p02_car0_ft_B.b_k];
    if (std::isnan(p02_car0_ft_B.b1)) {
      p02_car0_ft_B.b_k = x->size[0] * x->size[1];
      x->size[0] = 1;
      x->size[1] = 1;
      p02__emxEnsureCapacity_real32_T(x, p02_car0_ft_B.b_k);
      x->data[0] = (rtNaNF);
    } else if (p02_car0_ft_B.d_j == 0.0F) {
      x->size[0] = 1;
      x->size[1] = 0;
    } else if ((points[0] < p02_car0_ft_B.b1) && (p02_car0_ft_B.d_j < 0.0F)) {
      x->size[0] = 1;
      x->size[1] = 0;
    } else if ((p02_car0_ft_B.b1 < points[0]) && (p02_car0_ft_B.d_j > 0.0F)) {
      x->size[0] = 1;
      x->size[1] = 0;
    } else {
      guard1 = false;
      if (std::isinf(points[0]) || std::isinf(p02_car0_ft_B.b1)) {
        if (std::isinf(p02_car0_ft_B.d_j)) {
          p02_car0_ft_B.b_k = x->size[0] * x->size[1];
          x->size[0] = 1;
          x->size[1] = 1;
          p02__emxEnsureCapacity_real32_T(x, p02_car0_ft_B.b_k);
          x->data[0] = (rtNaNF);
        } else if (p02_car0_ft_B.b1 == points[0]) {
          p02_car0_ft_B.b_k = x->size[0] * x->size[1];
          x->size[0] = 1;
          x->size[1] = 1;
          p02__emxEnsureCapacity_real32_T(x, p02_car0_ft_B.b_k);
          x->data[0] = (rtNaNF);
        } else {
          guard1 = true;
        }
      } else {
        guard1 = true;
      }

      if (guard1) {
        if (std::isinf(p02_car0_ft_B.d_j)) {
          p02_car0_ft_B.b_k = x->size[0] * x->size[1];
          x->size[0] = 1;
          x->size[1] = 1;
          p02__emxEnsureCapacity_real32_T(x, p02_car0_ft_B.b_k);
          x->data[0] = points[0];
        } else {
          p02_car0_ft_B.kd = std::floor(points[0]);
          if ((p02_car0_ft_B.kd == points[0]) && (std::floor(p02_car0_ft_B.d_j) ==
               p02_car0_ft_B.d_j)) {
            if (std::abs(points[0]) >= 1.07374182E+9F) {
              p02_car0_ft_B.ndbl = points[0];
              p02_car0_ft_B.b_k = x->size[0] * x->size[1];
              x->size[0] = 1;
              p02_car0_ft_B.c_n_i = static_cast<int32_T>((static_cast<real_T>
                (p02_car0_ft_B.b1) - points[0]) / p02_car0_ft_B.d_j);
              x->size[1] = p02_car0_ft_B.c_n_i + 1;
              p02__emxEnsureCapacity_real32_T(x, p02_car0_ft_B.b_k);
              for (p02_car0_ft_B.b_k = 0; p02_car0_ft_B.b_k <=
                   p02_car0_ft_B.c_n_i; p02_car0_ft_B.b_k++) {
                x->data[p02_car0_ft_B.b_k] = static_cast<real32_T>
                  (p02_car0_ft_B.d_j * static_cast<real_T>(p02_car0_ft_B.b_k) +
                   p02_car0_ft_B.ndbl);
              }
            } else if (std::abs(p02_car0_ft_B.d_j) >= 1.07374182E+9F) {
              p02_car0_ft_B.ndbl = points[0];
              p02_car0_ft_B.b_k = x->size[0] * x->size[1];
              x->size[0] = 1;
              p02_car0_ft_B.c_n_i = static_cast<int32_T>((static_cast<real_T>
                (p02_car0_ft_B.b1) - points[0]) / p02_car0_ft_B.d_j);
              x->size[1] = p02_car0_ft_B.c_n_i + 1;
              p02__emxEnsureCapacity_real32_T(x, p02_car0_ft_B.b_k);
              for (p02_car0_ft_B.b_k = 0; p02_car0_ft_B.b_k <=
                   p02_car0_ft_B.c_n_i; p02_car0_ft_B.b_k++) {
                x->data[p02_car0_ft_B.b_k] = static_cast<real32_T>
                  (p02_car0_ft_B.d_j * static_cast<real_T>(p02_car0_ft_B.b_k) +
                   p02_car0_ft_B.ndbl);
              }
            } else if (std::abs(p02_car0_ft_B.b1) >= 1.07374182E+9F) {
              p02_car0_ft_B.ndbl = points[0];
              p02_car0_ft_B.b_k = x->size[0] * x->size[1];
              x->size[0] = 1;
              p02_car0_ft_B.c_n_i = static_cast<int32_T>((static_cast<real_T>
                (p02_car0_ft_B.b1) - points[0]) / p02_car0_ft_B.d_j);
              x->size[1] = p02_car0_ft_B.c_n_i + 1;
              p02__emxEnsureCapacity_real32_T(x, p02_car0_ft_B.b_k);
              for (p02_car0_ft_B.b_k = 0; p02_car0_ft_B.b_k <=
                   p02_car0_ft_B.c_n_i; p02_car0_ft_B.b_k++) {
                x->data[p02_car0_ft_B.b_k] = static_cast<real32_T>
                  (p02_car0_ft_B.d_j * static_cast<real_T>(p02_car0_ft_B.b_k) +
                   p02_car0_ft_B.ndbl);
              }
            } else {
              p02_car0_ft_B.c_n_i = div_s32(static_cast<int32_T>(std::trunc
                (p02_car0_ft_B.b1)) - static_cast<int32_T>(p02_car0_ft_B.kd),
                static_cast<int32_T>(p02_car0_ft_B.d_j));
              p02_car0_ft_B.b_k = x->size[0] * x->size[1];
              x->size[0] = 1;
              x->size[1] = p02_car0_ft_B.c_n_i + 1;
              p02__emxEnsureCapacity_real32_T(x, p02_car0_ft_B.b_k);
              for (p02_car0_ft_B.b_k = 0; p02_car0_ft_B.b_k <=
                   p02_car0_ft_B.c_n_i; p02_car0_ft_B.b_k++) {
                x->data[p02_car0_ft_B.b_k] = static_cast<real32_T>
                  (p02_car0_ft_B.b_k * static_cast<int32_T>(p02_car0_ft_B.d_j) +
                   static_cast<int32_T>(p02_car0_ft_B.kd));
              }
            }
          } else {
            p02_car0_ft_B.ndbl = std::floor((static_cast<real_T>
              (p02_car0_ft_B.b1) - points[0]) / p02_car0_ft_B.d_j + 0.5);
            p02_car0_ft_B.apnd = p02_car0_ft_B.ndbl * p02_car0_ft_B.d_j +
              points[0];
            if (p02_car0_ft_B.d_j > 0.0F) {
              p02_car0_ft_B.cdiff = p02_car0_ft_B.apnd - p02_car0_ft_B.b1;
            } else {
              p02_car0_ft_B.cdiff = p02_car0_ft_B.b1 - p02_car0_ft_B.apnd;
            }

            if (std::abs(p02_car0_ft_B.cdiff) < std::fmax(std::abs
                 (static_cast<real_T>(points[0])), std::abs(static_cast<real_T>
                  (p02_car0_ft_B.b1))) * 2.384185791015625E-7) {
              p02_car0_ft_B.ndbl++;
              p02_car0_ft_B.b1 = points[p02_car0_ft_B.b_k];
            } else if (p02_car0_ft_B.cdiff > 0.0) {
              p02_car0_ft_B.b1 = static_cast<real32_T>((p02_car0_ft_B.ndbl - 1.0)
                * p02_car0_ft_B.d_j + points[0]);
            } else {
              p02_car0_ft_B.ndbl++;
              p02_car0_ft_B.b1 = static_cast<real32_T>(p02_car0_ft_B.apnd);
            }

            if (p02_car0_ft_B.ndbl >= 0.0) {
              p02_car0_ft_B.c_n_i = static_cast<int32_T>(p02_car0_ft_B.ndbl) - 1;
            } else {
              p02_car0_ft_B.c_n_i = -1;
            }

            p02_car0_ft_B.b_k = x->size[0] * x->size[1];
            x->size[0] = 1;
            x->size[1] = p02_car0_ft_B.c_n_i + 1;
            p02__emxEnsureCapacity_real32_T(x, p02_car0_ft_B.b_k);
            if (p02_car0_ft_B.c_n_i + 1 > 0) {
              x->data[0] = points[0];
              if (p02_car0_ft_B.c_n_i + 1 > 1) {
                x->data[p02_car0_ft_B.c_n_i] = p02_car0_ft_B.b1;
                p02_car0_ft_B.nm1d2 = p02_car0_ft_B.c_n_i / 2;
                for (p02_car0_ft_B.b_k = 0; p02_car0_ft_B.b_k <=
                     p02_car0_ft_B.nm1d2 - 2; p02_car0_ft_B.b_k++) {
                  p02_car0_ft_B.kd = static_cast<real32_T>(p02_car0_ft_B.b_k + 1)
                    * p02_car0_ft_B.d_j;
                  x->data[p02_car0_ft_B.b_k + 1] = points[0] + p02_car0_ft_B.kd;
                  x->data[(p02_car0_ft_B.c_n_i - p02_car0_ft_B.b_k) - 1] =
                    p02_car0_ft_B.b1 - p02_car0_ft_B.kd;
                }

                if (p02_car0_ft_B.nm1d2 << 1 == p02_car0_ft_B.c_n_i) {
                  x->data[p02_car0_ft_B.nm1d2] = (points[0] + p02_car0_ft_B.b1) /
                    2.0F;
                } else {
                  p02_car0_ft_B.kd = static_cast<real32_T>(p02_car0_ft_B.nm1d2) *
                    p02_car0_ft_B.d_j;
                  x->data[p02_car0_ft_B.nm1d2] = points[0] + p02_car0_ft_B.kd;
                  x->data[p02_car0_ft_B.nm1d2 + 1] = p02_car0_ft_B.b1 -
                    p02_car0_ft_B.kd;
                }
              }
            }
          }
        }
      }
    }
  }

  for (p02_car0_ft_B.b_k = 0; p02_car0_ft_B.b_k < 200; p02_car0_ft_B.b_k++) {
    p02_car0_ft_B.points[p02_car0_ft_B.b_k] = points[3 * p02_car0_ft_B.b_k];
  }

  p02_car0_ft_emxInit_real32_T(&s, 2);
  p02_car0_ft_mbc_ppval(breakslen, p02_car0_ft_B.points, coefs, x, s);
  p02_car0_ft_emxFree_real32_T(&x);
  if (s->size[1] == 0) {
    p02_car0_ft_B.c_n_i = 0;
  } else if (s->size[1] < 2) {
    p02_car0_ft_B.c_n_i = 2;
  } else {
    p02_car0_ft_B.c_n_i = s->size[1];
  }

  for (p02_car0_ft_B.b_k = 0; p02_car0_ft_B.b_k < p02_car0_ft_B.c_n_i;
       p02_car0_ft_B.b_k++) {
    p02_car0_ft_B.d_j = std::floor(s->data[p02_car0_ft_B.b_k << 1] / self->ds);
    if (p02_car0_ft_B.d_j < 4.2949673E+9F) {
      if (p02_car0_ft_B.d_j >= 0.0F) {
        p02_car0_ft_B.q0_g = static_cast<uint32_T>(p02_car0_ft_B.d_j);
      } else {
        p02_car0_ft_B.q0_g = 0U;
      }
    } else {
      p02_car0_ft_B.q0_g = MAX_uint32_T;
    }

    p02_car0_ft_B.qY_ao = p02_car0_ft_B.q0_g + /*MW:OvSatOk*/ 1U;
    if (p02_car0_ft_B.q0_g + 1U < p02_car0_ft_B.q0_g) {
      p02_car0_ft_B.qY_ao = MAX_uint32_T;
    }

    p02_car0_ft_B.d_j = std::floor(s->data[(p02_car0_ft_B.b_k << 1) + 1] /
      self->ds);
    if (p02_car0_ft_B.d_j < 4.2949673E+9F) {
      if (p02_car0_ft_B.d_j >= 0.0F) {
        p02_car0_ft_B.q0_g = static_cast<uint32_T>(p02_car0_ft_B.d_j);
      } else {
        p02_car0_ft_B.q0_g = 0U;
      }
    } else {
      p02_car0_ft_B.q0_g = MAX_uint32_T;
    }

    p02_car0_ft_B.qY_b = p02_car0_ft_B.q0_g + /*MW:OvSatOk*/ 1U;
    if (p02_car0_ft_B.q0_g + 1U < p02_car0_ft_B.q0_g) {
      p02_car0_ft_B.qY_b = MAX_uint32_T;
    }

    if ((p02_car0_ft_B.qY_ao <= self->sizeQ[0]) && (p02_car0_ft_B.qY_b <=
         self->sizeQ[1])) {
      self->grid->data[(static_cast<int32_T>(p02_car0_ft_B.qY_b) + self->
                        grid->size[0] * (static_cast<int32_T>
        (p02_car0_ft_B.qY_ao) - 1)) - 1] = 1U;
    }
  }

  p02_car0_ft_emxFree_real32_T(&s);
}

// Function for MATLAB Function: '<S7>/Local Planner'
real32_T p02_car0_ft::p02_car0_ft_norm(const real32_T x[2])
{
  real32_T y;
  p02_car0_ft_B.scale = 1.29246971E-26F;
  p02_car0_ft_B.absxk = std::abs(x[0]);
  if (p02_car0_ft_B.absxk > 1.29246971E-26F) {
    y = 1.0F;
    p02_car0_ft_B.scale = p02_car0_ft_B.absxk;
  } else {
    p02_car0_ft_B.t_a = p02_car0_ft_B.absxk / 1.29246971E-26F;
    y = p02_car0_ft_B.t_a * p02_car0_ft_B.t_a;
  }

  p02_car0_ft_B.absxk = std::abs(x[1]);
  if (p02_car0_ft_B.absxk > p02_car0_ft_B.scale) {
    p02_car0_ft_B.t_a = p02_car0_ft_B.scale / p02_car0_ft_B.absxk;
    y = y * p02_car0_ft_B.t_a * p02_car0_ft_B.t_a + 1.0F;
    p02_car0_ft_B.scale = p02_car0_ft_B.absxk;
  } else {
    p02_car0_ft_B.t_a = p02_car0_ft_B.absxk / p02_car0_ft_B.scale;
    y += p02_car0_ft_B.t_a * p02_car0_ft_B.t_a;
  }

  return p02_car0_ft_B.scale * std::sqrt(y);
}

// Function for MATLAB Function: '<S7>/Local Planner'
void p02_car0_ft::p02_c_Poly5PathPlanner_validate
  (Mbc_Poly5PathPlanner_p02_car0_T *self, real32_T *kappaMax, boolean_T
   *kappaValid, boolean_T *gridValid)
{
  static const real32_T l[51]{ 0.0F, 0.05F, 0.1F, 0.15F, 0.2F, 0.25F, 0.3F,
    0.35F, 0.4F, 0.45F, 0.5F, 0.55F, 0.6F, 0.65F, 0.7F, 0.75F, 0.8F, 0.85F, 0.9F,
    0.95F, 1.0F, 1.05F, 1.1F, 1.15F, 1.2F, 1.25F, 1.3F, 1.35F, 1.4F, 1.45F, 1.5F,
    1.55F, 1.6F, 1.65F, 1.7F, 1.75F, 1.8F, 1.85F, 1.9F, 1.95F, 2.0F, 2.05F, 2.1F,
    2.15F, 2.2F, 2.25F, 2.3F, 2.35F, 2.4F, 2.45F, 2.5F };

  Mbc_Grid_p02_car0_ft_T *b_self;
  boolean_T exitg1;
  for (p02_car0_ft_B.d_o = 0; p02_car0_ft_B.d_o < 51; p02_car0_ft_B.d_o++) {
    p02_car0_ft_B.adivv[p02_car0_ft_B.d_o] = self->points[3 * p02_car0_ft_B.d_o];
  }

  for (p02_car0_ft_B.d_o = 0; p02_car0_ft_B.d_o < 400; p02_car0_ft_B.d_o++) {
    p02_car0_ft_B.varargin_3[p02_car0_ft_B.d_o] = self->coefs[p02_car0_ft_B.d_o];
  }

  p02_car0_ft_B.lap = 0.0F;
  if (p02_car0_ft_B.adivv[50] < 0.0F) {
    p02_car0_ft_B.lap = 1.0F;
  }

  p02_car0_ft_B.b_x_d = 0.0F - p02_car0_ft_B.lap * p02_car0_ft_B.adivv[50];
  p02_car0_ft_B.bidx1 = 1;
  p02_car0_ft_B.bidx2_l = 51;
  while (p02_car0_ft_B.bidx1 < p02_car0_ft_B.bidx2_l - 1) {
    if ((p02_car0_ft_B.bidx1 < 0) && (p02_car0_ft_B.bidx2_l < MIN_int32_T
         - p02_car0_ft_B.bidx1)) {
      p02_car0_ft_B.d_o = MIN_int32_T;
    } else if ((p02_car0_ft_B.bidx1 > 0) && (p02_car0_ft_B.bidx2_l > MAX_int32_T
                - p02_car0_ft_B.bidx1)) {
      p02_car0_ft_B.d_o = MAX_int32_T;
    } else {
      p02_car0_ft_B.d_o = p02_car0_ft_B.bidx1 + p02_car0_ft_B.bidx2_l;
    }

    p02_car0_ft_B.pidx_i = static_cast<int32_T>(std::floor(static_cast<real32_T>
      (p02_car0_ft_B.d_o) / 2.0F));
    p02_car0_ft_B.x_h = p02_car0_ft_B.adivv[p02_car0_ft_B.pidx_i - 1];
    if (p02_car0_ft_B.b_x_d >= p02_car0_ft_B.x_h) {
      p02_car0_ft_B.bidx1 = p02_car0_ft_B.pidx_i;
    } else if (p02_car0_ft_B.b_x_d < p02_car0_ft_B.x_h) {
      p02_car0_ft_B.bidx2_l = p02_car0_ft_B.pidx_i;
    }
  }

  p02_car0_ft_B.pidx_i = p02_car0_ft_B.bidx1;
  std::memset(&p02_car0_ft_B.r[0], 0, 102U * sizeof(real32_T));
  for (p02_car0_ft_B.bidx1 = 0; p02_car0_ft_B.bidx1 < 51; p02_car0_ft_B.bidx1++)
  {
    p02_car0_ft_B.b_x_d = l[p02_car0_ft_B.bidx1];
    p02_car0_ft_B.x_h = p02_car0_ft_B.b_x_d - p02_car0_ft_B.lap *
      p02_car0_ft_B.adivv[50];
    if (p02_car0_ft_B.bidx1 + 1 > 1) {
      if (p02_car0_ft_B.x_h >= p02_car0_ft_B.adivv[p02_car0_ft_B.pidx_i]) {
        p02_car0_ft_B.pidx_i++;
      }

      if (p02_car0_ft_B.pidx_i >= 51) {
        p02_car0_ft_B.lap++;
        p02_car0_ft_B.x_h = p02_car0_ft_B.b_x_d - p02_car0_ft_B.lap *
          p02_car0_ft_B.adivv[50];
        p02_car0_ft_B.pidx_i = 1;
      }
    }

    if (p02_car0_ft_B.pidx_i > 1073741823) {
      p02_car0_ft_B.d_o = MAX_int32_T;
    } else if (p02_car0_ft_B.pidx_i <= -1073741824) {
      p02_car0_ft_B.d_o = MIN_int32_T;
    } else {
      p02_car0_ft_B.d_o = p02_car0_ft_B.pidx_i << 1;
    }

    if (p02_car0_ft_B.d_o < -2147483647) {
      p02_car0_ft_B.bidx2_l = MIN_int32_T;
    } else {
      p02_car0_ft_B.bidx2_l = p02_car0_ft_B.d_o - 1;
    }

    for (p02_car0_ft_B.d_o = 0; p02_car0_ft_B.d_o < 4; p02_car0_ft_B.d_o++) {
      p02_car0_ft_B.c_tmp = 100 * p02_car0_ft_B.d_o + p02_car0_ft_B.bidx2_l;
      p02_car0_ft_B.c_tmp_o = p02_car0_ft_B.d_o << 1;
      p02_car0_ft_B.c[p02_car0_ft_B.c_tmp_o] =
        p02_car0_ft_B.varargin_3[p02_car0_ft_B.c_tmp - 1];
      p02_car0_ft_B.c[p02_car0_ft_B.c_tmp_o + 1] =
        p02_car0_ft_B.varargin_3[p02_car0_ft_B.c_tmp];
    }

    p02_car0_ft_B.dx_b = p02_car0_ft_B.x_h -
      p02_car0_ft_B.adivv[p02_car0_ft_B.pidx_i - 1];
    p02_car0_ft_B.b_x_d = p02_car0_ft_B.c[0];
    p02_car0_ft_B.x_h = p02_car0_ft_B.c[1];
    for (p02_car0_ft_B.d_o = 0; p02_car0_ft_B.d_o < 3; p02_car0_ft_B.d_o++) {
      p02_car0_ft_B.bidx2_l = (p02_car0_ft_B.d_o + 1) << 1;
      p02_car0_ft_B.b_x_d = p02_car0_ft_B.b_x_d * p02_car0_ft_B.dx_b +
        p02_car0_ft_B.c[p02_car0_ft_B.bidx2_l];
      p02_car0_ft_B.x_h = p02_car0_ft_B.x_h * p02_car0_ft_B.dx_b +
        p02_car0_ft_B.c[p02_car0_ft_B.bidx2_l + 1];
    }

    p02_car0_ft_B.bidx2_l = p02_car0_ft_B.bidx1 << 1;
    p02_car0_ft_B.r[p02_car0_ft_B.bidx2_l + 1] = p02_car0_ft_B.x_h;
    p02_car0_ft_B.r[p02_car0_ft_B.bidx2_l] = p02_car0_ft_B.b_x_d;
    p02_car0_ft_B.ds1len_e = 2.0F * p02_car0_ft_B.c[2];
    p02_car0_ft_B.x_h = (3.0F * p02_car0_ft_B.c[0] * p02_car0_ft_B.dx_b +
                         p02_car0_ft_B.ds1len_e) * p02_car0_ft_B.dx_b +
      p02_car0_ft_B.c[4];
    p02_car0_ft_B.rd[p02_car0_ft_B.bidx2_l] = p02_car0_ft_B.x_h;
    p02_car0_ft_B.rdd[p02_car0_ft_B.bidx2_l] = 6.0F * p02_car0_ft_B.c[0] *
      p02_car0_ft_B.dx_b + p02_car0_ft_B.ds1len_e;
    p02_car0_ft_B.ds1len_e = 2.0F * p02_car0_ft_B.c[3];
    p02_car0_ft_B.b_x_d = (3.0F * p02_car0_ft_B.c[1] * p02_car0_ft_B.dx_b +
      p02_car0_ft_B.ds1len_e) * p02_car0_ft_B.dx_b + p02_car0_ft_B.c[5];
    p02_car0_ft_B.rd[p02_car0_ft_B.bidx2_l + 1] = p02_car0_ft_B.b_x_d;
    p02_car0_ft_B.rdd[p02_car0_ft_B.bidx2_l + 1] = 6.0F * p02_car0_ft_B.c[1] *
      p02_car0_ft_B.dx_b + p02_car0_ft_B.ds1len_e;
    p02_car0_ft_B.psi[p02_car0_ft_B.bidx1] = p02_car0_ft_rt_atan2f_snf
      (p02_car0_ft_B.b_x_d, p02_car0_ft_B.x_h);
    p02_car0_ft_B.v[p02_car0_ft_B.bidx1] = std::sqrt(p02_car0_ft_B.x_h *
      p02_car0_ft_B.x_h + p02_car0_ft_B.b_x_d * p02_car0_ft_B.b_x_d);
  }

  for (p02_car0_ft_B.pidx_i = 0; p02_car0_ft_B.pidx_i < 51; p02_car0_ft_B.pidx_i
       ++) {
    p02_car0_ft_B.bidx1 = p02_car0_ft_B.pidx_i << 1;
    p02_car0_ft_B.x_h = p02_car0_ft_B.rd[p02_car0_ft_B.bidx1];
    p02_car0_ft_B.b_x_d = p02_car0_ft_B.rd[p02_car0_ft_B.bidx1 + 1];
    p02_car0_ft_B.ds1len_e = p02_car0_ft_B.rdd[p02_car0_ft_B.bidx1];
    p02_car0_ft_B.dx_b = p02_car0_ft_B.rdd[p02_car0_ft_B.bidx1 + 1];
    p02_car0_ft_B.v_j = p02_car0_ft_B.v[p02_car0_ft_B.pidx_i];
    p02_car0_ft_B.lap = (p02_car0_ft_B.x_h * p02_car0_ft_B.ds1len_e +
                         p02_car0_ft_B.b_x_d * p02_car0_ft_B.dx_b) /
      p02_car0_ft_B.v_j / p02_car0_ft_B.v_j;
    p02_car0_ft_B.v_j *= p02_car0_ft_B.v_j;
    p02_car0_ft_B.x_h = (p02_car0_ft_B.ds1len_e - p02_car0_ft_B.x_h *
                         p02_car0_ft_B.lap) / p02_car0_ft_B.v_j;
    p02_car0_ft_B.lap = (p02_car0_ft_B.dx_b - p02_car0_ft_B.b_x_d *
                         p02_car0_ft_B.lap) / p02_car0_ft_B.v_j;
    p02_car0_ft_B.adivv[p02_car0_ft_B.pidx_i] = std::sqrt(p02_car0_ft_B.x_h *
      p02_car0_ft_B.x_h + p02_car0_ft_B.lap * p02_car0_ft_B.lap);
  }

  if (!std::isnan(p02_car0_ft_B.adivv[0])) {
    p02_car0_ft_B.bidx1 = 1;
  } else {
    p02_car0_ft_B.bidx1 = 0;
    p02_car0_ft_B.pidx_i = 2;
    exitg1 = false;
    while ((!exitg1) && (p02_car0_ft_B.pidx_i < 52)) {
      if (!std::isnan(p02_car0_ft_B.adivv[p02_car0_ft_B.pidx_i - 1])) {
        p02_car0_ft_B.bidx1 = p02_car0_ft_B.pidx_i;
        exitg1 = true;
      } else {
        p02_car0_ft_B.pidx_i++;
      }
    }
  }

  if (p02_car0_ft_B.bidx1 == 0) {
    *kappaMax = p02_car0_ft_B.adivv[0];
  } else {
    *kappaMax = p02_car0_ft_B.adivv[p02_car0_ft_B.bidx1 - 1];
    for (p02_car0_ft_B.pidx_i = p02_car0_ft_B.bidx1 + 1; p02_car0_ft_B.pidx_i <
         52; p02_car0_ft_B.pidx_i++) {
      p02_car0_ft_B.lap = p02_car0_ft_B.adivv[p02_car0_ft_B.pidx_i - 1];
      if (*kappaMax < p02_car0_ft_B.lap) {
        *kappaMax = p02_car0_ft_B.lap;
      }
    }
  }

  *kappaValid = (*kappaMax <= 3.9952F);
  *gridValid = true;
  p02_car0_ft_B.pidx_i = 0;
  exitg1 = false;
  while ((!exitg1) && (p02_car0_ft_B.pidx_i < 26)) {
    p02_car0_ft_B.bidx1 = p02_car0_ft_B.pidx_i << 1;
    if (l[p02_car0_ft_B.bidx1] > self->xEndValidate) {
      exitg1 = true;
    } else {
      b_self = self->grid;
      p02_car0_ft_B.x_h = std::cos(p02_car0_ft_B.psi[p02_car0_ft_B.bidx1]);
      p02_car0_ft_B.dx_b = std::sin(p02_car0_ft_B.psi[p02_car0_ft_B.bidx1]);
      p02_car0_ft_B.b_x_d = b_self->P_p_rear_1;
      p02_car0_ft_B.ds1len_e = b_self->P_p_c_2 * 0.5F;
      p02_car0_ft_B.bidx1 <<= 1;
      p02_car0_ft_B.lap = (p02_car0_ft_B.b_x_d * p02_car0_ft_B.x_h +
                           p02_car0_ft_B.r[p02_car0_ft_B.bidx1]) -
        p02_car0_ft_B.ds1len_e * -p02_car0_ft_B.dx_b;
      p02_car0_ft_B.b_x_d = (p02_car0_ft_B.r[p02_car0_ft_B.bidx1 + 1] +
        p02_car0_ft_B.b_x_d * p02_car0_ft_B.dx_b) - p02_car0_ft_B.ds1len_e *
        p02_car0_ft_B.x_h;
      p02_car0_ft_B.ds1len_e = b_self->P_p_c_1;
      p02_car0_ft_B.ds1_l[0] = p02_car0_ft_B.ds1len_e * p02_car0_ft_B.x_h;
      p02_car0_ft_B.ds1_l[1] = p02_car0_ft_B.ds1len_e * p02_car0_ft_B.dx_b;
      p02_car0_ft_B.v_j = b_self->P_p_c_2;
      p02_car0_ft_B.ds1len_e = p02_car0_ft_norm(p02_car0_ft_B.ds1_l);
      p02_car0_ft_B.ds2_o[0] = p02_car0_ft_B.v_j * -p02_car0_ft_B.dx_b;
      p02_car0_ft_B.ds1_l[0] /= p02_car0_ft_B.ds1len_e;
      p02_car0_ft_B.ds2_o[1] = p02_car0_ft_B.v_j * p02_car0_ft_B.x_h;
      p02_car0_ft_B.ds1_l[1] /= p02_car0_ft_B.ds1len_e;
      p02_car0_ft_B.x_h = p02_car0_ft_norm(p02_car0_ft_B.ds2_o);
      p02_car0_ft_B.ds2_o[0] /= p02_car0_ft_B.x_h;
      p02_car0_ft_B.ds2_o[1] /= p02_car0_ft_B.x_h;
      p02_car0_ft_B.b_f = true;
      p02_car0_ft_B.dx_b = 0.5F * b_self->ds;
      p02_car0_ft_B.bidx2_l = static_cast<int32_T>((p02_car0_ft_B.ds1len_e +
        p02_car0_ft_B.dx_b) / p02_car0_ft_B.dx_b);
      for (p02_car0_ft_B.bidx1 = 0; p02_car0_ft_B.bidx1 < p02_car0_ft_B.bidx2_l;
           p02_car0_ft_B.bidx1++) {
        p02_car0_ft_B.ds1len_e = static_cast<real32_T>(p02_car0_ft_B.bidx1) *
          p02_car0_ft_B.dx_b;
        p02_car0_ft_B.v_j = 0.5F * b_self->ds;
        p02_car0_ft_B.c_tmp = static_cast<int32_T>((p02_car0_ft_B.x_h +
          p02_car0_ft_B.v_j) / p02_car0_ft_B.v_j);
        for (p02_car0_ft_B.d_o = 0; p02_car0_ft_B.d_o < p02_car0_ft_B.c_tmp;
             p02_car0_ft_B.d_o++) {
          p02_car0_ft_B.e_a = static_cast<real32_T>(p02_car0_ft_B.d_o) *
            p02_car0_ft_B.v_j;
          p02_car0_ft_B.y_bj = b_self->ds;
          p02_car0_ft_B.b_y_f = std::floor(((p02_car0_ft_B.ds1len_e *
            p02_car0_ft_B.ds1_l[0] + p02_car0_ft_B.lap) + p02_car0_ft_B.e_a *
            p02_car0_ft_B.ds2_o[0]) / p02_car0_ft_B.y_bj);
          if (p02_car0_ft_B.b_y_f < 4.2949673E+9F) {
            if (p02_car0_ft_B.b_y_f >= 0.0F) {
              p02_car0_ft_B.q0_o = static_cast<uint32_T>(p02_car0_ft_B.b_y_f);
            } else {
              p02_car0_ft_B.q0_o = 0U;
            }
          } else {
            p02_car0_ft_B.q0_o = MAX_uint32_T;
          }

          p02_car0_ft_B.qY_e = p02_car0_ft_B.q0_o + /*MW:OvSatOk*/ 1U;
          if (p02_car0_ft_B.q0_o + 1U < p02_car0_ft_B.q0_o) {
            p02_car0_ft_B.qY_e = MAX_uint32_T;
          }

          p02_car0_ft_B.b_y_f = std::floor(((p02_car0_ft_B.ds1len_e *
            p02_car0_ft_B.ds1_l[1] + p02_car0_ft_B.b_x_d) + p02_car0_ft_B.e_a *
            p02_car0_ft_B.ds2_o[1]) / p02_car0_ft_B.y_bj);
          if (p02_car0_ft_B.b_y_f < 4.2949673E+9F) {
            if (p02_car0_ft_B.b_y_f >= 0.0F) {
              p02_car0_ft_B.q0_o = static_cast<uint32_T>(p02_car0_ft_B.b_y_f);
            } else {
              p02_car0_ft_B.q0_o = 0U;
            }
          } else {
            p02_car0_ft_B.q0_o = MAX_uint32_T;
          }

          p02_car0_ft_B.qY_j = p02_car0_ft_B.q0_o + /*MW:OvSatOk*/ 1U;
          if (p02_car0_ft_B.q0_o + 1U < p02_car0_ft_B.q0_o) {
            p02_car0_ft_B.qY_j = MAX_uint32_T;
          }

          p02_car0_ft_B.j_h = false;
          if ((p02_car0_ft_B.qY_e <= b_self->sizeQ[0]) && (p02_car0_ft_B.qY_j <=
               b_self->sizeQ[1])) {
            p02_car0_ft_B.j_h = (b_self->grid->data[((static_cast<int32_T>
              (p02_car0_ft_B.qY_e) - 1) * b_self->grid->size[0] +
              static_cast<int32_T>(p02_car0_ft_B.qY_j)) - 1] == 0);
          }

          p02_car0_ft_B.b_f = (p02_car0_ft_B.b_f && p02_car0_ft_B.j_h);
        }
      }

      *gridValid = ((*gridValid) && p02_car0_ft_B.b_f);
      p02_car0_ft_B.pidx_i++;
    }
  }
}

// Function for MATLAB Function: '<S7>/Local Planner'
real32_T p02_car0_ft::p02_car0_mbc_spline_get_nearest(uint32_T breakslen, const
  real32_T splinepoints[600], const real32_T ppcoefs[1600], boolean_T
  splineperiodic, const real32_T s[2])
{
  real32_T x;
  boolean_T exitg1;
  p02_car0_ft_B.u2 = breakslen;
  if (breakslen > 2147483647U) {
    p02_car0_ft_B.u2 = 2147483647U;
  }

  p02_car0_ft_B.n_e = static_cast<int32_T>(p02_car0_ft_B.u2);
  p02_car0_ft_B.dmin_h = (rtInfF);
  p02_car0_ft_B.imin1_o = -1;
  std::memset(&p02_car0_ft_B.d_c[0], 0, 200U * sizeof(real32_T));
  for (p02_car0_ft_B.inext = 0; p02_car0_ft_B.inext < p02_car0_ft_B.n_e;
       p02_car0_ft_B.inext++) {
    p02_car0_ft_B.x12_c = splinepoints[3 * p02_car0_ft_B.inext + 1] - s[0];
    p02_car0_ft_B.d12_idx_0 = splinepoints[3 * p02_car0_ft_B.inext + 2] - s[1];
    p02_car0_ft_B.x12_c = p02_car0_ft_B.x12_c * p02_car0_ft_B.x12_c +
      p02_car0_ft_B.d12_idx_0 * p02_car0_ft_B.d12_idx_0;
    p02_car0_ft_B.d_c[p02_car0_ft_B.inext] = p02_car0_ft_B.x12_c;
    if (p02_car0_ft_B.x12_c < p02_car0_ft_B.dmin_h) {
      p02_car0_ft_B.dmin_h = p02_car0_ft_B.x12_c;
      p02_car0_ft_B.imin1_o = p02_car0_ft_B.inext;
    }
  }

  p02_car0_ft_B.n_e = p02_car0_ft_B.imin1_o - 1;
  if (p02_car0_ft_B.imin1_o + 1 > 2147483646) {
    p02_car0_ft_B.inext = MAX_int32_T;
  } else {
    p02_car0_ft_B.inext = p02_car0_ft_B.imin1_o + 2;
  }

  if (splineperiodic) {
    if (p02_car0_ft_B.imin1_o < 1) {
      p02_car0_ft_B.n_e = static_cast<int32_T>(p02_car0_ft_B.u2) - 2;
    }

    if (p02_car0_ft_B.inext > static_cast<int32_T>(p02_car0_ft_B.u2)) {
      p02_car0_ft_B.inext = 2;
    }
  }

  if ((p02_car0_ft_B.n_e + 1 < 1) || (p02_car0_ft_B.n_e + 1 >
       static_cast<int32_T>(p02_car0_ft_B.u2))) {
    p02_car0_ft_B.inext--;
  } else if (p02_car0_ft_B.inext > static_cast<int32_T>(p02_car0_ft_B.u2)) {
    p02_car0_ft_B.inext = p02_car0_ft_B.imin1_o;
    p02_car0_ft_B.imin1_o = p02_car0_ft_B.n_e;
  } else if (p02_car0_ft_B.d_c[p02_car0_ft_B.n_e] <
             p02_car0_ft_B.d_c[p02_car0_ft_B.inext - 1]) {
    p02_car0_ft_B.inext = p02_car0_ft_B.imin1_o;
    p02_car0_ft_B.imin1_o = p02_car0_ft_B.n_e;
  } else {
    p02_car0_ft_B.inext--;
  }

  p02_car0_ft_B.xinit_c = splinepoints[3 * p02_car0_ft_B.imin1_o + 1];
  p02_car0_ft_B.d12_idx_0 = splinepoints[3 * p02_car0_ft_B.inext + 1] -
    p02_car0_ft_B.xinit_c;
  p02_car0_ft_B.b_dx_p = splinepoints[3 * p02_car0_ft_B.imin1_o + 2];
  p02_car0_ft_B.d12_idx_1 = splinepoints[3 * p02_car0_ft_B.inext + 2] -
    p02_car0_ft_B.b_dx_p;
  p02_car0_ft_B.dmin_h = splinepoints[3 * p02_car0_ft_B.imin1_o];
  p02_car0_ft_B.x12_c = splinepoints[3 * p02_car0_ft_B.inext] -
    p02_car0_ft_B.dmin_h;
  if (splineperiodic) {
    p02_car0_ft_B.sddv_a = splinepoints[(static_cast<int32_T>(breakslen) - 1) *
      3];
    if (p02_car0_ft_B.x12_c > p02_car0_ft_B.sddv_a) {
      p02_car0_ft_B.x12_c -= p02_car0_ft_B.sddv_a;
    } else if (p02_car0_ft_B.x12_c < 0.0F) {
      p02_car0_ft_B.x12_c += p02_car0_ft_B.sddv_a;
    }
  }

  p02_car0_ft_B.d12_idx_0 = ((s[0] - p02_car0_ft_B.xinit_c) *
    p02_car0_ft_B.d12_idx_0 + (s[1] - p02_car0_ft_B.b_dx_p) *
    p02_car0_ft_B.d12_idx_1) * p02_car0_ft_B.x12_c / (p02_car0_ft_B.d12_idx_0 *
    p02_car0_ft_B.d12_idx_0 + p02_car0_ft_B.d12_idx_1 * p02_car0_ft_B.d12_idx_1);
  if (p02_car0_ft_B.d12_idx_0 < 0.0F) {
    p02_car0_ft_B.d12_idx_0 -= p02_car0_ft_B.d12_idx_0;
  } else if (p02_car0_ft_B.d12_idx_0 > p02_car0_ft_B.x12_c) {
    p02_car0_ft_B.d12_idx_0 = p02_car0_ft_B.x12_c;
  }

  p02_car0_ft_B.xinit_c = p02_car0_ft_B.dmin_h + p02_car0_ft_B.d12_idx_0;
  x = p02_car0_ft_B.xinit_c;
  p02_car0_ft_B.n_e = 0;
  exitg1 = false;
  while ((!exitg1) && (p02_car0_ft_B.n_e < 3)) {
    if (p02_car0_ft_B.imin1_o + 1 > 1073741823) {
      p02_car0_ft_B.e_h = MAX_int32_T;
    } else {
      p02_car0_ft_B.e_h = (p02_car0_ft_B.imin1_o + 1) << 1;
    }

    for (p02_car0_ft_B.inext = 0; p02_car0_ft_B.inext < 4; p02_car0_ft_B.inext++)
    {
      p02_car0_ft_B.c_tmp_l = 400 * p02_car0_ft_B.inext + p02_car0_ft_B.e_h;
      p02_car0_ft_B.c_tmp_h = p02_car0_ft_B.inext << 1;
      p02_car0_ft_B.c_l[p02_car0_ft_B.c_tmp_h] = ppcoefs[p02_car0_ft_B.c_tmp_l -
        2];
      p02_car0_ft_B.c_l[p02_car0_ft_B.c_tmp_h + 1] =
        ppcoefs[p02_car0_ft_B.c_tmp_l - 1];
    }

    p02_car0_ft_B.b_dx_p = (x - splinepoints[(static_cast<int32_T>(breakslen) -
      1) * 3] * 0.0F) - p02_car0_ft_B.dmin_h;
    p02_car0_ft_B.d12_idx_0 = p02_car0_ft_B.c_l[0];
    p02_car0_ft_B.d12_idx_1 = p02_car0_ft_B.c_l[1];
    for (p02_car0_ft_B.inext = 0; p02_car0_ft_B.inext < 3; p02_car0_ft_B.inext++)
    {
      p02_car0_ft_B.e_h = (p02_car0_ft_B.inext + 1) << 1;
      p02_car0_ft_B.d12_idx_0 = p02_car0_ft_B.d12_idx_0 * p02_car0_ft_B.b_dx_p +
        p02_car0_ft_B.c_l[p02_car0_ft_B.e_h];
      p02_car0_ft_B.d12_idx_1 = p02_car0_ft_B.c_l[p02_car0_ft_B.e_h + 1] +
        p02_car0_ft_B.d12_idx_1 * p02_car0_ft_B.b_dx_p;
    }

    p02_car0_ft_B.sddv_a = 2.0F * p02_car0_ft_B.c_l[2];
    p02_car0_ft_B.sdv_idx_0 = (3.0F * p02_car0_ft_B.c_l[0] *
      p02_car0_ft_B.b_dx_p + p02_car0_ft_B.sddv_a) * p02_car0_ft_B.b_dx_p +
      p02_car0_ft_B.c_l[4];
    p02_car0_ft_B.ddd_p = 6.0F * p02_car0_ft_B.c_l[0] * p02_car0_ft_B.b_dx_p +
      p02_car0_ft_B.sddv_a;
    p02_car0_ft_B.sddv_a = 2.0F * p02_car0_ft_B.c_l[3];
    p02_car0_ft_B.d12_idx_1 = s[1] - p02_car0_ft_B.d12_idx_1;
    p02_car0_ft_B.d12_idx_0 = s[0] - p02_car0_ft_B.d12_idx_0;
    p02_car0_ft_B.ddd_p = ((1.0F - p02_car0_ft_B.d12_idx_0 * p02_car0_ft_B.ddd_p)
      - (6.0F * p02_car0_ft_B.c_l[1] * p02_car0_ft_B.b_dx_p +
         p02_car0_ft_B.sddv_a) * p02_car0_ft_B.d12_idx_1) * 2.0F;
    if (std::abs(p02_car0_ft_B.ddd_p) < 0.001) {
      exitg1 = true;
    } else {
      p02_car0_ft_B.d12_idx_0 = -((((3.0F * p02_car0_ft_B.c_l[1] *
        p02_car0_ft_B.b_dx_p + p02_car0_ft_B.sddv_a) * p02_car0_ft_B.b_dx_p +
        p02_car0_ft_B.c_l[5]) * p02_car0_ft_B.d12_idx_1 +
        p02_car0_ft_B.d12_idx_0 * p02_car0_ft_B.sdv_idx_0) * -2.0F) /
        p02_car0_ft_B.ddd_p;
      x += p02_car0_ft_B.d12_idx_0;
      if (std::abs(p02_car0_ft_B.d12_idx_0) < 0.001) {
        exitg1 = true;
      } else {
        p02_car0_ft_B.n_e++;
      }
    }
  }

  if (x < p02_car0_ft_B.dmin_h) {
    x = p02_car0_ft_B.xinit_c;
  } else if (x > p02_car0_ft_B.dmin_h + p02_car0_ft_B.x12_c) {
    x = p02_car0_ft_B.xinit_c;
  }

  return x;
}

// Function for MATLAB Function: '<S7>/Local Planner'
void p02_car0_ft::p02_car0_ft_spline(const real32_T y[102], real32_T
  output_breaks[51], real32_T output_coefs[400])
{
  static const real32_T b[51]{ 0.0F, 0.05F, 0.1F, 0.15F, 0.2F, 0.25F, 0.3F,
    0.35F, 0.4F, 0.45F, 0.5F, 0.55F, 0.6F, 0.65F, 0.7F, 0.75F, 0.8F, 0.85F, 0.9F,
    0.95F, 1.0F, 1.05F, 1.1F, 1.15F, 1.2F, 1.25F, 1.3F, 1.35F, 1.4F, 1.45F, 1.5F,
    1.55F, 1.6F, 1.65F, 1.7F, 1.75F, 1.8F, 1.85F, 1.9F, 1.95F, 2.0F, 2.05F, 2.1F,
    2.15F, 2.2F, 2.25F, 2.3F, 2.35F, 2.4F, 2.45F, 2.5F };

  for (p02_car0_ft_B.pg = 0; p02_car0_ft_B.pg < 50; p02_car0_ft_B.pg++) {
    p02_car0_ft_B.r_j = b[p02_car0_ft_B.pg + 1] - b[p02_car0_ft_B.pg];
    p02_car0_ft_B.dx[p02_car0_ft_B.pg] = p02_car0_ft_B.r_j;
    p02_car0_ft_B.dpg = p02_car0_ft_B.pg << 1;
    p02_car0_ft_B.pgp1 = (p02_car0_ft_B.pg + 1) << 1;
    p02_car0_ft_B.dvdf[p02_car0_ft_B.dpg] = (y[p02_car0_ft_B.pgp1] -
      y[p02_car0_ft_B.dpg]) / p02_car0_ft_B.r_j;
    p02_car0_ft_B.dvdf[p02_car0_ft_B.dpg + 1] = (y[p02_car0_ft_B.pgp1 + 1] -
      y[p02_car0_ft_B.dpg + 1]) / p02_car0_ft_B.r_j;
  }

  p02_car0_ft_B.r_j = (p02_car0_ft_B.dx[0] + 0.2F) * p02_car0_ft_B.dx[1];
  p02_car0_ft_B.s_tmp = p02_car0_ft_B.dx[0] * p02_car0_ft_B.dx[0];
  p02_car0_ft_B.s[0] = (p02_car0_ft_B.r_j * p02_car0_ft_B.dvdf[0] +
                        p02_car0_ft_B.s_tmp * p02_car0_ft_B.dvdf[2]) / 0.1F;
  p02_car0_ft_B.s[1] = (p02_car0_ft_B.r_j * p02_car0_ft_B.dvdf[1] +
                        p02_car0_ft_B.s_tmp * p02_car0_ft_B.dvdf[3]) / 0.1F;
  p02_car0_ft_B.r_j = (p02_car0_ft_B.dx[49] + 0.199999809F) * p02_car0_ft_B.dx
    [48];
  p02_car0_ft_B.s_tmp = p02_car0_ft_B.dx[49] * p02_car0_ft_B.dx[49];
  p02_car0_ft_B.s[100] = (p02_car0_ft_B.r_j * p02_car0_ft_B.dvdf[98] +
    p02_car0_ft_B.s_tmp * p02_car0_ft_B.dvdf[96]) / 0.0999999046F;
  p02_car0_ft_B.s[101] = (p02_car0_ft_B.r_j * p02_car0_ft_B.dvdf[99] +
    p02_car0_ft_B.s_tmp * p02_car0_ft_B.dvdf[97]) / 0.0999999046F;
  p02_car0_ft_B.md[0] = p02_car0_ft_B.dx[1];
  p02_car0_ft_B.md[50] = p02_car0_ft_B.dx[48];
  for (p02_car0_ft_B.dpg = 0; p02_car0_ft_B.dpg < 49; p02_car0_ft_B.dpg++) {
    p02_car0_ft_B.pg = (p02_car0_ft_B.dpg + 1) << 1;
    p02_car0_ft_B.pgp1 = p02_car0_ft_B.dpg << 1;
    p02_car0_ft_B.r_j = p02_car0_ft_B.dx[p02_car0_ft_B.dpg + 1];
    p02_car0_ft_B.s_tmp = p02_car0_ft_B.dx[p02_car0_ft_B.dpg];
    p02_car0_ft_B.s[p02_car0_ft_B.pg] = (p02_car0_ft_B.r_j *
      p02_car0_ft_B.dvdf[p02_car0_ft_B.pgp1] + p02_car0_ft_B.s_tmp *
      p02_car0_ft_B.dvdf[p02_car0_ft_B.pg]) * 3.0F;
    p02_car0_ft_B.s[p02_car0_ft_B.pg + 1] =
      (p02_car0_ft_B.dvdf[p02_car0_ft_B.pgp1 + 1] * p02_car0_ft_B.r_j +
       p02_car0_ft_B.dvdf[p02_car0_ft_B.pg + 1] * p02_car0_ft_B.s_tmp) * 3.0F;
    p02_car0_ft_B.md[p02_car0_ft_B.dpg + 1] = (p02_car0_ft_B.r_j +
      p02_car0_ft_B.s_tmp) * 2.0F;
  }

  p02_car0_ft_B.r_j = p02_car0_ft_B.dx[1] / p02_car0_ft_B.md[0];
  p02_car0_ft_B.md[1] -= p02_car0_ft_B.r_j * 0.1F;
  p02_car0_ft_B.s[2] -= p02_car0_ft_B.r_j * p02_car0_ft_B.s[0];
  p02_car0_ft_B.s[3] -= p02_car0_ft_B.r_j * p02_car0_ft_B.s[1];
  for (p02_car0_ft_B.dpg = 0; p02_car0_ft_B.dpg < 48; p02_car0_ft_B.dpg++) {
    p02_car0_ft_B.r_j = p02_car0_ft_B.dx[p02_car0_ft_B.dpg + 2] /
      p02_car0_ft_B.md[p02_car0_ft_B.dpg + 1];
    p02_car0_ft_B.md[p02_car0_ft_B.dpg + 2] -= p02_car0_ft_B.r_j *
      p02_car0_ft_B.dx[p02_car0_ft_B.dpg];
    p02_car0_ft_B.pg = (p02_car0_ft_B.dpg + 2) << 1;
    p02_car0_ft_B.pgp1 = (p02_car0_ft_B.dpg + 1) << 1;
    p02_car0_ft_B.s[p02_car0_ft_B.pg] -= p02_car0_ft_B.r_j *
      p02_car0_ft_B.s[p02_car0_ft_B.pgp1];
    p02_car0_ft_B.s[p02_car0_ft_B.pg + 1] -= p02_car0_ft_B.s[p02_car0_ft_B.pgp1
      + 1] * p02_car0_ft_B.r_j;
  }

  p02_car0_ft_B.r_j = 0.0999999046F / p02_car0_ft_B.md[49];
  p02_car0_ft_B.md[50] -= p02_car0_ft_B.r_j * p02_car0_ft_B.dx[48];
  p02_car0_ft_B.s[100] = (p02_car0_ft_B.s[100] - p02_car0_ft_B.r_j *
    p02_car0_ft_B.s[98]) / p02_car0_ft_B.md[50];
  p02_car0_ft_B.s[101] = (p02_car0_ft_B.s[101] - p02_car0_ft_B.r_j *
    p02_car0_ft_B.s[99]) / p02_car0_ft_B.md[50];
  for (p02_car0_ft_B.dpg = 48; p02_car0_ft_B.dpg >= 0; p02_car0_ft_B.dpg--) {
    p02_car0_ft_B.pg = (p02_car0_ft_B.dpg + 1) << 1;
    p02_car0_ft_B.pgp1 = (p02_car0_ft_B.dpg + 2) << 1;
    p02_car0_ft_B.r_j = p02_car0_ft_B.dx[p02_car0_ft_B.dpg];
    p02_car0_ft_B.s_tmp = p02_car0_ft_B.md[p02_car0_ft_B.dpg + 1];
    p02_car0_ft_B.s[p02_car0_ft_B.pg] = (p02_car0_ft_B.s[p02_car0_ft_B.pg] -
      p02_car0_ft_B.r_j * p02_car0_ft_B.s[p02_car0_ft_B.pgp1]) /
      p02_car0_ft_B.s_tmp;
    p02_car0_ft_B.s[p02_car0_ft_B.pg + 1] = (p02_car0_ft_B.s[p02_car0_ft_B.pg +
      1] - p02_car0_ft_B.s[p02_car0_ft_B.pgp1 + 1] * p02_car0_ft_B.r_j) /
      p02_car0_ft_B.s_tmp;
  }

  p02_car0_ft_B.s[0] = (p02_car0_ft_B.s[0] - 0.1F * p02_car0_ft_B.s[2]) /
    p02_car0_ft_B.md[0];
  p02_car0_ft_B.s[1] = (p02_car0_ft_B.s[1] - 0.1F * p02_car0_ft_B.s[3]) /
    p02_car0_ft_B.md[0];
  std::memcpy(&output_breaks[0], &b[0], 51U * sizeof(real32_T));
  for (p02_car0_ft_B.pg = 0; p02_car0_ft_B.pg < 50; p02_car0_ft_B.pg++) {
    p02_car0_ft_B.r_j = p02_car0_ft_B.dx[p02_car0_ft_B.pg];
    p02_car0_ft_B.pgp1 = p02_car0_ft_B.pg << 1;
    p02_car0_ft_B.divdifij = p02_car0_ft_B.dvdf[p02_car0_ft_B.pgp1];
    p02_car0_ft_B.s_tmp = p02_car0_ft_B.s[p02_car0_ft_B.pgp1];
    p02_car0_ft_B.dzzdx = (p02_car0_ft_B.divdifij - p02_car0_ft_B.s_tmp) /
      p02_car0_ft_B.r_j;
    p02_car0_ft_B.divdifij = (p02_car0_ft_B.s[p02_car0_ft_B.pgp1 + 2] -
      p02_car0_ft_B.divdifij) / p02_car0_ft_B.r_j;
    output_coefs[p02_car0_ft_B.pgp1] = (p02_car0_ft_B.divdifij -
      p02_car0_ft_B.dzzdx) / p02_car0_ft_B.r_j;
    output_coefs[p02_car0_ft_B.pgp1 + 100] = 2.0F * p02_car0_ft_B.dzzdx -
      p02_car0_ft_B.divdifij;
    output_coefs[p02_car0_ft_B.pgp1 + 200] = p02_car0_ft_B.s_tmp;
    output_coefs[p02_car0_ft_B.pgp1 + 300] = y[p02_car0_ft_B.pgp1];
    p02_car0_ft_B.divdifij = p02_car0_ft_B.dvdf[p02_car0_ft_B.pgp1 + 1];
    p02_car0_ft_B.s_tmp = p02_car0_ft_B.s[p02_car0_ft_B.pgp1 + 1];
    p02_car0_ft_B.dzzdx = (p02_car0_ft_B.divdifij - p02_car0_ft_B.s_tmp) /
      p02_car0_ft_B.r_j;
    p02_car0_ft_B.divdifij = (p02_car0_ft_B.s[p02_car0_ft_B.pgp1 + 3] -
      p02_car0_ft_B.divdifij) / p02_car0_ft_B.r_j;
    output_coefs[p02_car0_ft_B.pgp1 + 1] = (p02_car0_ft_B.divdifij -
      p02_car0_ft_B.dzzdx) / p02_car0_ft_B.r_j;
    output_coefs[p02_car0_ft_B.pgp1 + 101] = 2.0F * p02_car0_ft_B.dzzdx -
      p02_car0_ft_B.divdifij;
    output_coefs[p02_car0_ft_B.pgp1 + 201] = p02_car0_ft_B.s_tmp;
    output_coefs[p02_car0_ft_B.pgp1 + 301] = y[p02_car0_ft_B.pgp1 + 1];
  }
}

// Function for MATLAB Function: '<S7>/Local Planner'
void p02_car0_ft::p02_car0_ft_mbc_ppval_p(uint32_T varargin_1, const real32_T
  varargin_2[200], const real32_T varargin_3[1600], real32_T varargin_4,
  real32_T y[2], real32_T yd[2], real32_T ydd[2])
{
  p02_car0_ft_B.lap_h = 0;
  p02_car0_ft_B.dx_e = varargin_2[static_cast<int32_T>(varargin_1) - 1];
  if (varargin_4 > p02_car0_ft_B.dx_e) {
    p02_car0_ft_B.lap_h = 1;
  }

  p02_car0_ft_B.x_tmp = varargin_4 - p02_car0_ft_B.dx_e * static_cast<real32_T>
    (p02_car0_ft_B.lap_h);
  p02_car0_ft_B.lap_h = 1;
  p02_car0_ft_B.u3 = varargin_1;
  if (varargin_1 > 2147483647U) {
    p02_car0_ft_B.u3 = 2147483647U;
  }

  p02_car0_ft_B.bidx2_k = static_cast<int32_T>(p02_car0_ft_B.u3);
  while (p02_car0_ft_B.lap_h < p02_car0_ft_B.bidx2_k - 1) {
    if ((p02_car0_ft_B.lap_h < 0) && (p02_car0_ft_B.bidx2_k < MIN_int32_T
         - p02_car0_ft_B.lap_h)) {
      p02_car0_ft_B.pidx_c = MIN_int32_T;
    } else if ((p02_car0_ft_B.lap_h > 0) && (p02_car0_ft_B.bidx2_k > MAX_int32_T
                - p02_car0_ft_B.lap_h)) {
      p02_car0_ft_B.pidx_c = MAX_int32_T;
    } else {
      p02_car0_ft_B.pidx_c = p02_car0_ft_B.lap_h + p02_car0_ft_B.bidx2_k;
    }

    p02_car0_ft_B.pidx_c = static_cast<int32_T>(std::floor(static_cast<real32_T>
      (p02_car0_ft_B.pidx_c) / 2.0F));
    p02_car0_ft_B.dx_e = varargin_2[p02_car0_ft_B.pidx_c - 1];
    if (p02_car0_ft_B.x_tmp >= p02_car0_ft_B.dx_e) {
      p02_car0_ft_B.lap_h = p02_car0_ft_B.pidx_c;
    } else if (p02_car0_ft_B.x_tmp < p02_car0_ft_B.dx_e) {
      p02_car0_ft_B.bidx2_k = p02_car0_ft_B.pidx_c;
    }
  }

  if (p02_car0_ft_B.lap_h > 1073741823) {
    p02_car0_ft_B.pidx_c = MAX_int32_T;
  } else if (p02_car0_ft_B.lap_h <= -1073741824) {
    p02_car0_ft_B.pidx_c = MIN_int32_T;
  } else {
    p02_car0_ft_B.pidx_c = p02_car0_ft_B.lap_h << 1;
  }

  if (p02_car0_ft_B.pidx_c < -2147483647) {
    p02_car0_ft_B.bidx2_k = MIN_int32_T;
  } else {
    p02_car0_ft_B.bidx2_k = p02_car0_ft_B.pidx_c - 1;
  }

  for (p02_car0_ft_B.pidx_c = 0; p02_car0_ft_B.pidx_c < 4; p02_car0_ft_B.pidx_c
       ++) {
    p02_car0_ft_B.c_tmp_pc = 400 * p02_car0_ft_B.pidx_c + p02_car0_ft_B.bidx2_k;
    p02_car0_ft_B.c_tmp_px = p02_car0_ft_B.pidx_c << 1;
    p02_car0_ft_B.c_j[p02_car0_ft_B.c_tmp_px] =
      varargin_3[p02_car0_ft_B.c_tmp_pc - 1];
    p02_car0_ft_B.c_j[p02_car0_ft_B.c_tmp_px + 1] =
      varargin_3[p02_car0_ft_B.c_tmp_pc];
  }

  p02_car0_ft_B.dx_e = p02_car0_ft_B.x_tmp - varargin_2[p02_car0_ft_B.lap_h - 1];
  p02_car0_ft_B.x_tmp = p02_car0_ft_B.c_j[0];
  p02_car0_ft_B.y_a = p02_car0_ft_B.c_j[1];
  for (p02_car0_ft_B.lap_h = 0; p02_car0_ft_B.lap_h < 3; p02_car0_ft_B.lap_h++)
  {
    p02_car0_ft_B.pidx_c = (p02_car0_ft_B.lap_h + 1) << 1;
    p02_car0_ft_B.x_tmp = p02_car0_ft_B.x_tmp * p02_car0_ft_B.dx_e +
      p02_car0_ft_B.c_j[p02_car0_ft_B.pidx_c];
    p02_car0_ft_B.y_a = p02_car0_ft_B.c_j[p02_car0_ft_B.pidx_c + 1] +
      p02_car0_ft_B.y_a * p02_car0_ft_B.dx_e;
  }

  y[1] = p02_car0_ft_B.y_a;
  y[0] = p02_car0_ft_B.x_tmp;
  p02_car0_ft_B.x_tmp = 2.0F * p02_car0_ft_B.c_j[2];
  yd[0] = (3.0F * p02_car0_ft_B.c_j[0] * p02_car0_ft_B.dx_e +
           p02_car0_ft_B.x_tmp) * p02_car0_ft_B.dx_e + p02_car0_ft_B.c_j[4];
  ydd[0] = 6.0F * p02_car0_ft_B.c_j[0] * p02_car0_ft_B.dx_e +
    p02_car0_ft_B.x_tmp;
  p02_car0_ft_B.x_tmp = 2.0F * p02_car0_ft_B.c_j[3];
  yd[1] = (3.0F * p02_car0_ft_B.c_j[1] * p02_car0_ft_B.dx_e +
           p02_car0_ft_B.x_tmp) * p02_car0_ft_B.dx_e + p02_car0_ft_B.c_j[5];
  ydd[1] = 6.0F * p02_car0_ft_B.c_j[1] * p02_car0_ft_B.dx_e +
    p02_car0_ft_B.x_tmp;
}

// Function for MATLAB Function: '<S7>/Local Planner'
void p02_car0_ft::p02_car0_ft_linspace(real32_T d2, real32_T y[20])
{
  y[19] = d2;
  y[0] = 0.0F;
  if (-d2 == 0.0F) {
    real32_T delta1;
    delta1 = d2 / 19.0F;
    for (int32_T c_k{0}; c_k < 18; c_k++) {
      y[c_k + 1] = ((static_cast<real32_T>(c_k) + 2.0F) * 2.0F - 21.0F) * delta1;
    }
  } else if ((d2 < 0.0F) && (std::abs(d2) > 1.70141173E+38F)) {
    real32_T delta1;
    delta1 = d2 / 19.0F;
    for (int32_T c_k{0}; c_k < 18; c_k++) {
      y[c_k + 1] = (static_cast<real32_T>(c_k) + 1.0F) * delta1;
    }
  } else {
    real32_T delta1;
    delta1 = d2 / 19.0F;
    for (int32_T c_k{0}; c_k < 18; c_k++) {
      y[c_k + 1] = (static_cast<real32_T>(c_k) + 1.0F) * delta1;
    }
  }
}

// Function for MATLAB Function: '<S7>/Local Planner'
void p02_car0_ft::p02_car0_ft_polyval(const real32_T p[5], const real32_T x[20],
  real32_T y[20])
{
  for (p02_car0_ft_B.i1 = 0; p02_car0_ft_B.i1 < 20; p02_car0_ft_B.i1++) {
    y[p02_car0_ft_B.i1] = p[0];
  }

  for (p02_car0_ft_B.k = 0; p02_car0_ft_B.k < 4; p02_car0_ft_B.k++) {
    p02_car0_ft_B.p_a = p[p02_car0_ft_B.k + 1];
    for (p02_car0_ft_B.i1 = 0; p02_car0_ft_B.i1 <= 16; p02_car0_ft_B.i1 += 4) {
      __m128 tmp;
      tmp = _mm_loadu_ps(&y[p02_car0_ft_B.i1]);
      _mm_storeu_ps(&y[p02_car0_ft_B.i1], _mm_add_ps(_mm_mul_ps(_mm_loadu_ps
        (&x[p02_car0_ft_B.i1]), tmp), _mm_set1_ps(p02_car0_ft_B.p_a)));
    }
  }
}

// Function for MATLAB Function: '<S7>/Local Planner'
real32_T p02_car0_ft::p02_car0_ft_trapz(const real32_T x[20], const real32_T y
  [20])
{
  real32_T z;
  p02_car0_ft_B.b_x[0] = (x[1] - x[0]) * 0.5F;
  for (p02_car0_ft_B.ix = 0; p02_car0_ft_B.ix <= 12; p02_car0_ft_B.ix += 4) {
    _mm_storeu_ps(&p02_car0_ft_B.b_x[p02_car0_ft_B.ix + 1], _mm_mul_ps
                  (_mm_sub_ps(_mm_loadu_ps(&x[p02_car0_ft_B.ix + 2]),
      _mm_loadu_ps(&x[p02_car0_ft_B.ix])), _mm_set1_ps(0.5F)));
  }

  for (p02_car0_ft_B.ix = 16; p02_car0_ft_B.ix < 18; p02_car0_ft_B.ix++) {
    p02_car0_ft_B.b_x[p02_car0_ft_B.ix + 1] = (x[p02_car0_ft_B.ix + 2] -
      x[p02_car0_ft_B.ix]) * 0.5F;
  }

  p02_car0_ft_B.b_x[19] = (x[19] - x[18]) * 0.5F;
  z = 0.0F;
  p02_car0_ft_B.ix = 0;
  for (p02_car0_ft_B.b_iac = 0; p02_car0_ft_B.b_iac < 20; p02_car0_ft_B.b_iac++)
  {
    p02_car0_ft_B.iac = p02_car0_ft_B.b_iac + 1;
    for (p02_car0_ft_B.ia = p02_car0_ft_B.iac; p02_car0_ft_B.ia <=
         p02_car0_ft_B.iac; p02_car0_ft_B.ia++) {
      z += y[p02_car0_ft_B.ia - 1] * p02_car0_ft_B.b_x[p02_car0_ft_B.ix];
    }

    p02_car0_ft_B.ix++;
  }

  return z;
}

void p02_car0_ft::p02_car0_ft_binary_expand_op(real32_T in1_data[], int32_T
  in1_size[2], const real32_T in2_data[], const int32_T in2_size[2], const
  real32_T in3[6], int32_T in4)
{
  p02_car0_ft_B.in3 = in3[in4 + 1];
  p02_car0_ft_B.loop_ub_m = in1_size[1] == 1 ? in2_size[1] : in1_size[1];
  p02_car0_ft_B.stride_0_1 = (in2_size[1] != 1);
  p02_car0_ft_B.stride_1_1 = (in1_size[1] != 1);
  for (p02_car0_ft_B.i_me = 0; p02_car0_ft_B.i_me < p02_car0_ft_B.loop_ub_m;
       p02_car0_ft_B.i_me++) {
    p02_car0_ft_B.in2_data[p02_car0_ft_B.i_me] = in2_data[p02_car0_ft_B.i_me *
      p02_car0_ft_B.stride_0_1] * in1_data[p02_car0_ft_B.i_me *
      p02_car0_ft_B.stride_1_1] + p02_car0_ft_B.in3;
  }

  in1_size[0] = 1;
  in1_size[1] = p02_car0_ft_B.loop_ub_m;
  if (p02_car0_ft_B.loop_ub_m - 1 >= 0) {
    std::memcpy(&in1_data[0], &p02_car0_ft_B.in2_data[0], static_cast<uint32_T>
                (p02_car0_ft_B.loop_ub_m) * sizeof(real32_T));
  }
}

// Function for MATLAB Function: '<S7>/Local Planner'
void p02_car0_ft::p02_car0_ft_polyval_m(const real32_T p[6], const real32_T
  x_data[], const int32_T x_size[2], real32_T y_data[], int32_T y_size[2])
{
  __m128 tmp;
  y_size[0] = 1;
  y_size[1] = x_size[1];
  if (x_size[1] != 0) {
    p02_car0_ft_B.y_idx_1 = x_size[1];
    y_size[0] = 1;
    y_size[1] = x_size[1];
    for (p02_car0_ft_B.y_data_tmp = 0; p02_car0_ft_B.y_data_tmp <
         p02_car0_ft_B.y_idx_1; p02_car0_ft_B.y_data_tmp++) {
      y_data[p02_car0_ft_B.y_data_tmp] = p[0];
    }

    for (p02_car0_ft_B.y_idx_1 = 0; p02_car0_ft_B.y_idx_1 < 5;
         p02_car0_ft_B.y_idx_1++) {
      if (x_size[1] == y_size[1]) {
        p02_car0_ft_B.p = p[p02_car0_ft_B.y_idx_1 + 1];
        p02_car0_ft_B.loop_ub = x_size[1] - 1;
        y_size[0] = 1;
        y_size[1] = x_size[1];
        p02_car0_ft_B.scalarLB = (x_size[1] / 4) << 2;
        p02_car0_ft_B.vectorUB = p02_car0_ft_B.scalarLB - 4;
        for (p02_car0_ft_B.y_data_tmp = 0; p02_car0_ft_B.y_data_tmp <=
             p02_car0_ft_B.vectorUB; p02_car0_ft_B.y_data_tmp += 4) {
          tmp = _mm_loadu_ps(&y_data[p02_car0_ft_B.y_data_tmp]);
          _mm_storeu_ps(&y_data[p02_car0_ft_B.y_data_tmp], _mm_add_ps(_mm_mul_ps
            (_mm_loadu_ps(&x_data[p02_car0_ft_B.y_data_tmp]), tmp), _mm_set1_ps
            (p02_car0_ft_B.p)));
        }

        for (p02_car0_ft_B.y_data_tmp = p02_car0_ft_B.scalarLB;
             p02_car0_ft_B.y_data_tmp <= p02_car0_ft_B.loop_ub;
             p02_car0_ft_B.y_data_tmp++) {
          y_data[p02_car0_ft_B.y_data_tmp] = x_data[p02_car0_ft_B.y_data_tmp] *
            y_data[p02_car0_ft_B.y_data_tmp] + p02_car0_ft_B.p;
        }
      } else {
        p02_car0_ft_binary_expand_op(y_data, y_size, x_data, x_size, p,
          p02_car0_ft_B.y_idx_1);
      }
    }
  }
}

// Function for MATLAB Function: '<S7>/Local Planner'
void p02_car0_ft::p02_Poly5LaneChangePlanner_plan
  (Mbc_Poly5LaneChangePlanner_p0_T *self, uint8_T carid, const
   SL_Bus_mbmadmsgs_CarOutputsExt poses[2], real32_T lookbackLength, real32_T
   points[153], real32_T coefs[400], boolean_T *valid)
{
  static const real32_T l[51]{ 0.0F, 0.05F, 0.1F, 0.15F, 0.2F, 0.25F, 0.3F,
    0.35F, 0.4F, 0.45F, 0.5F, 0.55F, 0.6F, 0.65F, 0.7F, 0.75F, 0.8F, 0.85F, 0.9F,
    0.95F, 1.0F, 1.05F, 1.1F, 1.15F, 1.2F, 1.25F, 1.3F, 1.35F, 1.4F, 1.45F, 1.5F,
    1.55F, 1.6F, 1.65F, 1.7F, 1.75F, 1.8F, 1.85F, 1.9F, 1.95F, 2.0F, 2.05F, 2.1F,
    2.15F, 2.2F, 2.25F, 2.3F, 2.35F, 2.4F, 2.45F, 2.5F };

  static const real32_T l_0[51]{ 0.0F, 0.05F, 0.1F, 0.15F, 0.2F, 0.25F, 0.3F,
    0.35F, 0.4F, 0.45F, 0.5F, 0.55F, 0.6F, 0.65F, 0.7F, 0.75F, 0.8F, 0.85F, 0.9F,
    0.95F, 1.0F, 1.05F, 1.1F, 1.15F, 1.2F, 1.25F, 1.3F, 1.35F, 1.4F, 1.45F, 1.5F,
    1.55F, 1.6F, 1.65F, 1.7F, 1.75F, 1.8F, 1.85F, 1.9F, 1.95F, 2.0F, 2.05F, 2.1F,
    2.15F, 2.2F, 2.25F, 2.3F, 2.35F, 2.4F, 2.45F, 2.5F };

  static const real32_T n[8]{ 2.0F, 1.71428573F, 1.42857146F, 1.14285707F,
    0.857142806F, 0.571428537F, 0.285714269F, 0.0F };

  static const int8_T p[3]{ 0, 1, 0 };

  __m128 tmp_0;
  __m128 tmp_1;
  Mbc_Grid_p02_car0_ft_T *b_self;
  Mbc_Poly5PathPlanner_p02_car0_T *c_self;
  emxArray_real32_T_p02_car0_ft_T *tmp;
  boolean_T exitg1;
  boolean_T exitg2;
  boolean_T guard1;
  *valid = false;
  b_self = &self->grid;
  p02_car0_ft_B.bidx2 = self->grid.staticGrid->size[0] * self->
    grid.staticGrid->size[1];
  p02_car0_ft_B.imin2 = self->grid.grid->size[0] * self->grid.grid->size[1];
  self->grid.grid->size[0] = self->grid.staticGrid->size[0];
  self->grid.grid->size[1] = self->grid.staticGrid->size[1];
  p02_c_emxEnsureCapacity_uint8_T(self->grid.grid, p02_car0_ft_B.imin2);
  for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < p02_car0_ft_B.bidx2;
       p02_car0_ft_B.imin2++) {
    self->grid.grid->data[p02_car0_ft_B.imin2] = self->grid.staticGrid->
      data[p02_car0_ft_B.imin2];
  }

  for (p02_car0_ft_B.imin1 = 0; p02_car0_ft_B.imin1 < 2; p02_car0_ft_B.imin1++)
  {
    p02_car0_ft_B.imin2 = static_cast<int32_T>(carid + 1U);
    if (carid + 1U > 255U) {
      p02_car0_ft_B.imin2 = 255;
    }

    if (p02_car0_ft_B.imin1 + 1 != p02_car0_ft_B.imin2) {
      p02_car0_ft_B.ds1len = poses[p02_car0_ft_B.imin1].psi;
      p02_car0_ft_B.ds2len = std::cos(p02_car0_ft_B.ds1len);
      p02_car0_ft_B.b_dx = std::sin(p02_car0_ft_B.ds1len);
      p02_car0_ft_B.ds1len = b_self->P_p_rear_1;
      p02_car0_ft_B.ddd = b_self->P_p_c_2 * 0.5F;
      p02_car0_ft_B.s0[0] = (p02_car0_ft_B.ds1len * p02_car0_ft_B.ds2len +
        poses[p02_car0_ft_B.imin1].s[0]) - p02_car0_ft_B.ddd *
        -p02_car0_ft_B.b_dx;
      p02_car0_ft_B.s0[1] = (p02_car0_ft_B.ds1len * p02_car0_ft_B.b_dx +
        poses[p02_car0_ft_B.imin1].s[1]) - p02_car0_ft_B.ddd *
        p02_car0_ft_B.ds2len;
      p02_car0_ft_B.ds1len = b_self->P_p_c_1;
      p02_car0_ft_B.ds1[0] = p02_car0_ft_B.ds1len * p02_car0_ft_B.ds2len;
      p02_car0_ft_B.ds1[1] = p02_car0_ft_B.ds1len * p02_car0_ft_B.b_dx;
      p02_car0_ft_B.ddd = b_self->P_p_c_2;
      p02_car0_ft_B.ds1len = p02_car0_ft_norm(p02_car0_ft_B.ds1);
      p02_car0_ft_B.ds2[0] = p02_car0_ft_B.ddd * -p02_car0_ft_B.b_dx;
      p02_car0_ft_B.ds1[0] /= p02_car0_ft_B.ds1len;
      p02_car0_ft_B.ds2[1] = p02_car0_ft_B.ddd * p02_car0_ft_B.ds2len;
      p02_car0_ft_B.ds1[1] /= p02_car0_ft_B.ds1len;
      p02_car0_ft_B.ds2len = p02_car0_ft_norm(p02_car0_ft_B.ds2);
      p02_car0_ft_B.ds2[0] /= p02_car0_ft_B.ds2len;
      p02_car0_ft_B.ds2[1] /= p02_car0_ft_B.ds2len;
      p02_car0_ft_B.ddd = 0.5F * b_self->ds;
      p02_car0_ft_B.bidx2 = static_cast<int32_T>((p02_car0_ft_B.ds1len +
        p02_car0_ft_B.ddd) / p02_car0_ft_B.ddd);
      for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < p02_car0_ft_B.bidx2;
           p02_car0_ft_B.imin2++) {
        p02_car0_ft_B.b_dx = static_cast<real32_T>(p02_car0_ft_B.imin2) *
          p02_car0_ft_B.ddd;
        p02_car0_ft_B.b_x_n = 0.5F * b_self->ds;
        p02_car0_ft_B.j = static_cast<int32_T>((p02_car0_ft_B.ds2len +
          p02_car0_ft_B.b_x_n) / p02_car0_ft_B.b_x_n);
        for (p02_car0_ft_B.pidx = 0; p02_car0_ft_B.pidx < p02_car0_ft_B.j;
             p02_car0_ft_B.pidx++) {
          p02_car0_ft_B.x12 = static_cast<real32_T>(p02_car0_ft_B.pidx) *
            p02_car0_ft_B.b_x_n;
          p02_car0_ft_B.xinit = b_self->ds;
          p02_car0_ft_B.ds1len = std::floor(((p02_car0_ft_B.b_dx *
            p02_car0_ft_B.ds1[0] + p02_car0_ft_B.s0[0]) + p02_car0_ft_B.x12 *
            p02_car0_ft_B.ds2[0]) / p02_car0_ft_B.xinit);
          if (p02_car0_ft_B.ds1len < 4.2949673E+9F) {
            if (p02_car0_ft_B.ds1len >= 0.0F) {
              p02_car0_ft_B.q0 = static_cast<uint32_T>(p02_car0_ft_B.ds1len);
            } else {
              p02_car0_ft_B.q0 = 0U;
            }
          } else {
            p02_car0_ft_B.q0 = MAX_uint32_T;
          }

          p02_car0_ft_B.qY_a = p02_car0_ft_B.q0 + /*MW:OvSatOk*/ 1U;
          if (p02_car0_ft_B.q0 + 1U < p02_car0_ft_B.q0) {
            p02_car0_ft_B.qY_a = MAX_uint32_T;
          }

          p02_car0_ft_B.ds1len = std::floor(((p02_car0_ft_B.b_dx *
            p02_car0_ft_B.ds1[1] + p02_car0_ft_B.s0[1]) + p02_car0_ft_B.x12 *
            p02_car0_ft_B.ds2[1]) / p02_car0_ft_B.xinit);
          if (p02_car0_ft_B.ds1len < 4.2949673E+9F) {
            if (p02_car0_ft_B.ds1len >= 0.0F) {
              p02_car0_ft_B.q0 = static_cast<uint32_T>(p02_car0_ft_B.ds1len);
            } else {
              p02_car0_ft_B.q0 = 0U;
            }
          } else {
            p02_car0_ft_B.q0 = MAX_uint32_T;
          }

          p02_car0_ft_B.qY_p = p02_car0_ft_B.q0 + /*MW:OvSatOk*/ 1U;
          if (p02_car0_ft_B.q0 + 1U < p02_car0_ft_B.q0) {
            p02_car0_ft_B.qY_p = MAX_uint32_T;
          }

          if ((p02_car0_ft_B.qY_a <= b_self->sizeQ[0]) && (p02_car0_ft_B.qY_p <=
               b_self->sizeQ[1])) {
            b_self->grid->data[(static_cast<int32_T>(p02_car0_ft_B.qY_p) +
                                b_self->grid->size[0] * (static_cast<int32_T>
              (p02_car0_ft_B.qY_a) - 1)) - 1] = 1U;
          }
        }
      }
    }
  }

  p02_car0_ft_B.imin2 = static_cast<int32_T>(carid + 1U);
  if (carid + 1U > 255U) {
    p02_car0_ft_B.imin2 = 255;
  }

  p02_car0_ft_B.expl_temp = poses[p02_car0_ft_B.imin2 - 1];
  p02_car0_ft_emxInit_real32_T(&tmp, 2);
  guard1 = false;
  if (self->currentPath >= 2) {
    p02_c_Poly5PathPlanner_validate(self->paths[self->currentPath - 1],
      &p02_car0_ft_B.ds1len, &p02_car0_ft_B.kappaValid, &p02_car0_ft_B.gridValid);
    c_self = self->paths[self->currentPath - 1];
    for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < 153; p02_car0_ft_B.imin2
         ++) {
      points[p02_car0_ft_B.imin2] = c_self->points[p02_car0_ft_B.imin2];
    }

    for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < 400; p02_car0_ft_B.imin2
         ++) {
      coefs[p02_car0_ft_B.imin2] = c_self->coefs[p02_car0_ft_B.imin2];
    }

    p02_car0_ft_B.ds1len = (rtInfF);
    p02_car0_ft_B.imin1 = -1;
    p02_car0_ft_B.ds2len = p02_car0_ft_B.expl_temp.s[0];
    p02_car0_ft_B.ddd = p02_car0_ft_B.expl_temp.s[1];
    for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < 51; p02_car0_ft_B.imin2
         ++) {
      p02_car0_ft_B.b_dx = points[3 * p02_car0_ft_B.imin2 + 1] -
        p02_car0_ft_B.ds2len;
      p02_car0_ft_B.b_x_n = points[3 * p02_car0_ft_B.imin2 + 2] -
        p02_car0_ft_B.ddd;
      p02_car0_ft_B.b_dx = p02_car0_ft_B.b_dx * p02_car0_ft_B.b_dx +
        p02_car0_ft_B.b_x_n * p02_car0_ft_B.b_x_n;
      p02_car0_ft_B.d_p[p02_car0_ft_B.imin2] = p02_car0_ft_B.b_dx;
      if (p02_car0_ft_B.b_dx < p02_car0_ft_B.ds1len) {
        p02_car0_ft_B.ds1len = p02_car0_ft_B.b_dx;
        p02_car0_ft_B.imin1 = p02_car0_ft_B.imin2;
      }
    }

    if (p02_car0_ft_B.imin1 < 1) {
      p02_car0_ft_B.imin2 = p02_car0_ft_B.imin1 + 1;
    } else if (p02_car0_ft_B.imin1 + 2 > 51) {
      p02_car0_ft_B.imin2 = p02_car0_ft_B.imin1;
      p02_car0_ft_B.imin1--;
    } else if (p02_car0_ft_B.d_p[p02_car0_ft_B.imin1 - 1] <
               p02_car0_ft_B.d_p[p02_car0_ft_B.imin1 + 1]) {
      p02_car0_ft_B.imin2 = p02_car0_ft_B.imin1;
      p02_car0_ft_B.imin1--;
    } else {
      p02_car0_ft_B.imin2 = p02_car0_ft_B.imin1 + 1;
    }

    p02_car0_ft_B.b_x_n = points[3 * p02_car0_ft_B.imin1];
    p02_car0_ft_B.x12 = points[3 * p02_car0_ft_B.imin2] - p02_car0_ft_B.b_x_n;
    p02_car0_ft_B.ds1len = points[3 * p02_car0_ft_B.imin1 + 1];
    p02_car0_ft_B.ds2len = points[3 * p02_car0_ft_B.imin2 + 1] -
      p02_car0_ft_B.ds1len;
    p02_car0_ft_B.b_dx = (p02_car0_ft_B.expl_temp.s[0] - p02_car0_ft_B.ds1len) *
      p02_car0_ft_B.ds2len;
    p02_car0_ft_B.ddd = p02_car0_ft_B.ds2len * p02_car0_ft_B.ds2len;
    p02_car0_ft_B.ds1len = points[3 * p02_car0_ft_B.imin1 + 2];
    p02_car0_ft_B.ds2len = points[3 * p02_car0_ft_B.imin2 + 2] -
      p02_car0_ft_B.ds1len;
    p02_car0_ft_B.ds1len = ((p02_car0_ft_B.expl_temp.s[1] - p02_car0_ft_B.ds1len)
      * p02_car0_ft_B.ds2len + p02_car0_ft_B.b_dx) * p02_car0_ft_B.x12 /
      (p02_car0_ft_B.ds2len * p02_car0_ft_B.ds2len + p02_car0_ft_B.ddd);
    if (p02_car0_ft_B.ds1len < 0.0F) {
      p02_car0_ft_B.ds1len -= p02_car0_ft_B.ds1len;
    } else if (p02_car0_ft_B.ds1len > p02_car0_ft_B.x12) {
      p02_car0_ft_B.ds1len = p02_car0_ft_B.x12;
    }

    p02_car0_ft_B.xinit = p02_car0_ft_B.b_x_n + p02_car0_ft_B.ds1len;
    p02_car0_ft_B.x = p02_car0_ft_B.xinit;
    p02_car0_ft_B.pidx = 0;
    exitg2 = false;
    while ((!exitg2) && (p02_car0_ft_B.pidx < 3)) {
      p02_car0_ft_B.e = (p02_car0_ft_B.imin1 + 1) << 1;
      for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < 4; p02_car0_ft_B.imin2
           ++) {
        p02_car0_ft_B.bidx2 = 100 * p02_car0_ft_B.imin2 + p02_car0_ft_B.e;
        p02_car0_ft_B.j = p02_car0_ft_B.imin2 << 1;
        p02_car0_ft_B.b_c[p02_car0_ft_B.j] = coefs[p02_car0_ft_B.bidx2 - 2];
        p02_car0_ft_B.b_c[p02_car0_ft_B.j + 1] = coefs[p02_car0_ft_B.bidx2 - 1];
      }

      p02_car0_ft_B.c_dx = (p02_car0_ft_B.x - 0.0F * points[150]) -
        p02_car0_ft_B.b_x_n;
      p02_car0_ft_B.ds2len = p02_car0_ft_B.b_c[0];
      p02_car0_ft_B.b_dx = p02_car0_ft_B.b_c[1];
      for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < 3; p02_car0_ft_B.imin2
           ++) {
        p02_car0_ft_B.bidx2 = (p02_car0_ft_B.imin2 + 1) << 1;
        p02_car0_ft_B.ds2len = p02_car0_ft_B.ds2len * p02_car0_ft_B.c_dx +
          p02_car0_ft_B.b_c[p02_car0_ft_B.bidx2];
        p02_car0_ft_B.b_dx = p02_car0_ft_B.b_c[p02_car0_ft_B.bidx2 + 1] +
          p02_car0_ft_B.b_dx * p02_car0_ft_B.c_dx;
      }

      p02_car0_ft_B.ds1len = 2.0F * p02_car0_ft_B.b_c[2];
      p02_car0_ft_B.ds2[0] = (3.0F * p02_car0_ft_B.b_c[0] * p02_car0_ft_B.c_dx +
        p02_car0_ft_B.ds1len) * p02_car0_ft_B.c_dx + p02_car0_ft_B.b_c[4];
      p02_car0_ft_B.ddd = 6.0F * p02_car0_ft_B.b_c[0] * p02_car0_ft_B.c_dx +
        p02_car0_ft_B.ds1len;
      p02_car0_ft_B.ds1len = 2.0F * p02_car0_ft_B.b_c[3];
      p02_car0_ft_B.b_dx = p02_car0_ft_B.expl_temp.s[1] - p02_car0_ft_B.b_dx;
      p02_car0_ft_B.ds2len = p02_car0_ft_B.expl_temp.s[0] - p02_car0_ft_B.ds2len;
      p02_car0_ft_B.ddd = ((1.0F - p02_car0_ft_B.ds2len * p02_car0_ft_B.ddd) -
                           (6.0F * p02_car0_ft_B.b_c[1] * p02_car0_ft_B.c_dx +
                            p02_car0_ft_B.ds1len) * p02_car0_ft_B.b_dx) * 2.0F;
      if (std::abs(p02_car0_ft_B.ddd) < 0.001) {
        exitg2 = true;
      } else {
        p02_car0_ft_B.ds1len = -((((3.0F * p02_car0_ft_B.b_c[1] *
          p02_car0_ft_B.c_dx + p02_car0_ft_B.ds1len) * p02_car0_ft_B.c_dx +
          p02_car0_ft_B.b_c[5]) * p02_car0_ft_B.b_dx + p02_car0_ft_B.ds2len *
          p02_car0_ft_B.ds2[0]) * -2.0F) / p02_car0_ft_B.ddd;
        p02_car0_ft_B.x += p02_car0_ft_B.ds1len;
        if (std::abs(p02_car0_ft_B.ds1len) < 0.001) {
          exitg2 = true;
        } else {
          p02_car0_ft_B.pidx++;
        }
      }
    }

    if (p02_car0_ft_B.x < p02_car0_ft_B.b_x_n) {
      p02_car0_ft_B.x = p02_car0_ft_B.xinit;
    } else if (p02_car0_ft_B.x > p02_car0_ft_B.b_x_n + p02_car0_ft_B.x12) {
      p02_car0_ft_B.x = p02_car0_ft_B.xinit;
    }

    p02_car0_ft_B.ds2len = p02_car0_ft_B.x - lookbackLength;
    if (p02_car0_ft_B.kappaValid && p02_car0_ft_B.gridValid) {
      p02_car0_ft_B.imin2 = self->currentPath;
      if (p02_car0_ft_B.imin2 < -2147483647) {
        p02_car0_ft_B.imin2 = MIN_int32_T;
      } else {
        p02_car0_ft_B.imin2--;
      }

      if ((p02_car0_ft_B.ds2len + 0.4F >= n[p02_car0_ft_B.imin2 - 1]) &&
          (p02_car0_ft_B.ds2len + 0.8F <= points[150])) {
        *valid = true;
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
    p02_car0_ft_B.ds2len = p02_car0_mbc_spline_get_nearest(self->track.lanes[0].
      breakslen, self->track.lanes[0].points, self->track.lanes[0].coefs,
      self->track.lanes[0].periodic, p02_car0_ft_B.expl_temp.s) - lookbackLength;
    c_self = self->paths[0];
    p02_car0_ft_B.track_lanes[0] = self->track.lanes[0];
    c_self->xEndValidate = 2.0F;
    p02_car0_ft_B.q0 = p02_car0_ft_B.track_lanes[0].breakslen;
    for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 <= 44; p02_car0_ft_B.imin2
         += 4) {
      _mm_storeu_ps(&p02_car0_ft_B.d_p[p02_car0_ft_B.imin2], _mm_add_ps
                    (_mm_set1_ps(p02_car0_ft_B.ds2len), _mm_loadu_ps
                     (&l[p02_car0_ft_B.imin2])));
    }

    for (p02_car0_ft_B.imin2 = 48; p02_car0_ft_B.imin2 < 51; p02_car0_ft_B.imin2
         ++) {
      p02_car0_ft_B.d_p[p02_car0_ft_B.imin2] = p02_car0_ft_B.ds2len +
        l_0[p02_car0_ft_B.imin2];
    }

    p02_car0_ft_B.ds1len = 0.0F;
    p02_car0_ft_B.ddd = p02_car0_ft_B.track_lanes[0].points[(static_cast<int32_T>
      (p02_car0_ft_B.track_lanes[0].breakslen) - 1) * 3];
    if (p02_car0_ft_B.d_p[0] > p02_car0_ft_B.ddd) {
      p02_car0_ft_B.ds1len = 1.0F;
    }

    p02_car0_ft_B.b_dx = p02_car0_ft_B.d_p[0] - p02_car0_ft_B.ddd *
      p02_car0_ft_B.ds1len;
    p02_car0_ft_B.imin1 = 1;
    p02_car0_ft_B.qY_a = p02_car0_ft_B.track_lanes[0].breakslen;
    if (p02_car0_ft_B.track_lanes[0].breakslen > 2147483647U) {
      p02_car0_ft_B.qY_a = 2147483647U;
    }

    p02_car0_ft_B.bidx2 = static_cast<int32_T>(p02_car0_ft_B.qY_a);
    while (p02_car0_ft_B.imin1 < p02_car0_ft_B.bidx2 - 1) {
      if ((p02_car0_ft_B.imin1 < 0) && (p02_car0_ft_B.bidx2 < MIN_int32_T
           - p02_car0_ft_B.imin1)) {
        p02_car0_ft_B.imin2 = MIN_int32_T;
      } else if ((p02_car0_ft_B.imin1 > 0) && (p02_car0_ft_B.bidx2 > MAX_int32_T
                  - p02_car0_ft_B.imin1)) {
        p02_car0_ft_B.imin2 = MAX_int32_T;
      } else {
        p02_car0_ft_B.imin2 = p02_car0_ft_B.imin1 + p02_car0_ft_B.bidx2;
      }

      p02_car0_ft_B.pidx = static_cast<int32_T>(std::floor(static_cast<real32_T>
        (p02_car0_ft_B.imin2) / 2.0F));
      p02_car0_ft_B.b_x_n = p02_car0_ft_B.track_lanes[0].points
        [(p02_car0_ft_B.pidx - 1) * 3];
      if (p02_car0_ft_B.b_dx >= p02_car0_ft_B.b_x_n) {
        p02_car0_ft_B.imin1 = p02_car0_ft_B.pidx;
      } else if (p02_car0_ft_B.b_dx < p02_car0_ft_B.b_x_n) {
        p02_car0_ft_B.bidx2 = p02_car0_ft_B.pidx;
      }
    }

    p02_car0_ft_B.pidx = p02_car0_ft_B.imin1;
    std::memset(&p02_car0_ft_B.pps[0], 0, 102U * sizeof(real32_T));
    for (p02_car0_ft_B.imin1 = 0; p02_car0_ft_B.imin1 < 51; p02_car0_ft_B.imin1
         ++) {
      p02_car0_ft_B.b_dx = p02_car0_ft_B.d_p[p02_car0_ft_B.imin1];
      p02_car0_ft_B.b_x_n = p02_car0_ft_B.b_dx - p02_car0_ft_B.ddd *
        p02_car0_ft_B.ds1len;
      if (p02_car0_ft_B.imin1 + 1 > 1) {
        if (p02_car0_ft_B.b_x_n >= p02_car0_ft_B.track_lanes[0].points[3 *
            p02_car0_ft_B.pidx]) {
          p02_car0_ft_B.pidx++;
        }

        p02_car0_ft_B.qY_a = p02_car0_ft_B.q0;
        if (p02_car0_ft_B.q0 > 2147483647U) {
          p02_car0_ft_B.qY_a = 2147483647U;
        }

        if (p02_car0_ft_B.pidx >= static_cast<int32_T>(p02_car0_ft_B.qY_a)) {
          p02_car0_ft_B.ds1len++;
          p02_car0_ft_B.b_x_n = p02_car0_ft_B.b_dx - p02_car0_ft_B.ddd *
            p02_car0_ft_B.ds1len;
          p02_car0_ft_B.pidx = 1;
        }
      }

      if (p02_car0_ft_B.pidx > 1073741823) {
        p02_car0_ft_B.imin2 = MAX_int32_T;
      } else if (p02_car0_ft_B.pidx <= -1073741824) {
        p02_car0_ft_B.imin2 = MIN_int32_T;
      } else {
        p02_car0_ft_B.imin2 = p02_car0_ft_B.pidx << 1;
      }

      if (p02_car0_ft_B.imin2 < -2147483647) {
        p02_car0_ft_B.e = MIN_int32_T;
      } else {
        p02_car0_ft_B.e = p02_car0_ft_B.imin2 - 1;
      }

      for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < 4; p02_car0_ft_B.imin2
           ++) {
        p02_car0_ft_B.bidx2 = 400 * p02_car0_ft_B.imin2 + p02_car0_ft_B.e;
        p02_car0_ft_B.j = p02_car0_ft_B.imin2 << 1;
        p02_car0_ft_B.b_c[p02_car0_ft_B.j] = p02_car0_ft_B.track_lanes[0]
          .coefs[p02_car0_ft_B.bidx2 - 1];
        p02_car0_ft_B.b_c[p02_car0_ft_B.j + 1] = p02_car0_ft_B.track_lanes[0].
          coefs[p02_car0_ft_B.bidx2];
      }

      p02_car0_ft_B.b_dx = p02_car0_ft_B.b_x_n - p02_car0_ft_B.track_lanes[0].
        points[(p02_car0_ft_B.pidx - 1) * 3];
      p02_car0_ft_B.b_x_n = p02_car0_ft_B.b_c[0];
      p02_car0_ft_B.x12 = p02_car0_ft_B.b_c[1];
      for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < 3; p02_car0_ft_B.imin2
           ++) {
        p02_car0_ft_B.j = (p02_car0_ft_B.imin2 + 1) << 1;
        p02_car0_ft_B.b_x_n = p02_car0_ft_B.b_x_n * p02_car0_ft_B.b_dx +
          p02_car0_ft_B.b_c[p02_car0_ft_B.j];
        p02_car0_ft_B.x12 = p02_car0_ft_B.x12 * p02_car0_ft_B.b_dx +
          p02_car0_ft_B.b_c[p02_car0_ft_B.j + 1];
      }

      p02_car0_ft_B.j = p02_car0_ft_B.imin1 << 1;
      p02_car0_ft_B.pps[p02_car0_ft_B.j + 1] = p02_car0_ft_B.x12;
      p02_car0_ft_B.pps[p02_car0_ft_B.j] = p02_car0_ft_B.b_x_n;
    }

    p02_car0_ft_spline(p02_car0_ft_B.pps, p02_car0_ft_B.d_p,
                       p02_car0_ft_B.pp_coefs);
    for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < 51; p02_car0_ft_B.imin2
         ++) {
      c_self->points[3 * p02_car0_ft_B.imin2] = l_0[p02_car0_ft_B.imin2];
    }

    for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < 51; p02_car0_ft_B.imin2
         ++) {
      p02_car0_ft_B.pidx = p02_car0_ft_B.imin2 << 1;
      c_self->points[3 * p02_car0_ft_B.imin2 + 1] =
        p02_car0_ft_B.pps[p02_car0_ft_B.pidx];
      c_self->points[3 * p02_car0_ft_B.imin2 + 2] =
        p02_car0_ft_B.pps[p02_car0_ft_B.pidx + 1];
    }

    for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < 4; p02_car0_ft_B.imin2++)
    {
      for (p02_car0_ft_B.pidx = 0; p02_car0_ft_B.pidx < 50; p02_car0_ft_B.pidx++)
      {
        p02_car0_ft_B.bidx2 = (p02_car0_ft_B.pidx << 1) + 100 *
          p02_car0_ft_B.imin2;
        c_self->coefs[p02_car0_ft_B.bidx2] =
          p02_car0_ft_B.pp_coefs[p02_car0_ft_B.bidx2];
      }
    }

    for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < 4; p02_car0_ft_B.imin2++)
    {
      for (p02_car0_ft_B.pidx = 0; p02_car0_ft_B.pidx < 50; p02_car0_ft_B.pidx++)
      {
        p02_car0_ft_B.bidx2 = ((p02_car0_ft_B.pidx << 1) + 100 *
          p02_car0_ft_B.imin2) + 1;
        c_self->coefs[p02_car0_ft_B.bidx2] =
          p02_car0_ft_B.pp_coefs[p02_car0_ft_B.bidx2];
      }
    }

    c_self = self->paths[0];
    for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < 153; p02_car0_ft_B.imin2
         ++) {
      points[p02_car0_ft_B.imin2] = c_self->points[p02_car0_ft_B.imin2];
    }

    for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < 400; p02_car0_ft_B.imin2
         ++) {
      coefs[p02_car0_ft_B.imin2] = c_self->coefs[p02_car0_ft_B.imin2];
    }

    for (p02_car0_ft_B.imin1 = 0; p02_car0_ft_B.imin1 < 8; p02_car0_ft_B.imin1++)
    {
      c_self = self->paths[p02_car0_ft_B.imin1 + 1];
      p02_car0_ft_B.b_x_n = n[p02_car0_ft_B.imin1];
      p02_car0_ft_B.track_lanes[0] = self->track.lanes[0];
      p02_car0_ft_B.track_lanes[1] = self->track.lanes[1];
      c_self->xEndValidate = 2.5F;
      std::memset(&p02_car0_ft_B.pps[0], 0, 102U * sizeof(real32_T));
      p02_car0_ft_B.bidx2 = 0;
      for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < 51;
           p02_car0_ft_B.imin2++) {
        if (p02_car0_ft_B.b_x_n >= l_0[p02_car0_ft_B.imin2]) {
          p02_car0_ft_B.bidx2++;
        }
      }

      p02_car0_ft_B.j = p02_car0_ft_B.bidx2;
      p02_car0_ft_B.bidx2 = 0;
      for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < 51;
           p02_car0_ft_B.imin2++) {
        if (p02_car0_ft_B.b_x_n >= l_0[p02_car0_ft_B.imin2]) {
          p02_car0_ft_B.tmp_data_f[p02_car0_ft_B.bidx2] = p02_car0_ft_B.imin2;
          p02_car0_ft_B.bidx2++;
        }
      }

      for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < 200;
           p02_car0_ft_B.imin2++) {
        p02_car0_ft_B.track_lanes_k[p02_car0_ft_B.imin2] =
          p02_car0_ft_B.track_lanes[0].points[3 * p02_car0_ft_B.imin2];
      }

      p02_car0_ft_B.b_t_size[0] = 1;
      p02_car0_ft_B.b_t_size[1] = p02_car0_ft_B.j;
      for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < p02_car0_ft_B.j;
           p02_car0_ft_B.imin2++) {
        p02_car0_ft_B.b_t_data[p02_car0_ft_B.imin2] =
          l_0[p02_car0_ft_B.tmp_data_f[p02_car0_ft_B.imin2]] +
          p02_car0_ft_B.ds2len;
      }

      p02_car0_ft_B.b_t_data_d.data = &p02_car0_ft_B.b_t_data[0];
      p02_car0_ft_B.b_t_data_d.size = &p02_car0_ft_B.b_t_size[0];
      p02_car0_ft_B.b_t_data_d.allocatedSize = 51;
      p02_car0_ft_B.b_t_data_d.numDimensions = 2;
      p02_car0_ft_B.b_t_data_d.canFreeData = false;
      p02_car0_ft_mbc_ppval(p02_car0_ft_B.track_lanes[0].breakslen,
                            p02_car0_ft_B.track_lanes_k,
                            p02_car0_ft_B.track_lanes[0].coefs,
                            &p02_car0_ft_B.b_t_data_d, tmp);
      p02_car0_ft_B.bidx2 = tmp->size[1];
      for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < p02_car0_ft_B.bidx2;
           p02_car0_ft_B.imin2++) {
        p02_car0_ft_B.j = p02_car0_ft_B.tmp_data_f[p02_car0_ft_B.imin2] << 1;
        p02_car0_ft_B.pps[p02_car0_ft_B.j] = tmp->data[p02_car0_ft_B.imin2 << 1];
        p02_car0_ft_B.pps[p02_car0_ft_B.j + 1] = tmp->data[(p02_car0_ft_B.imin2 <<
          1) + 1];
      }

      p02_car0_ft_B.b_dx = p02_car0_ft_B.ds2len + p02_car0_ft_B.b_x_n;
      for (p02_car0_ft_B.pidx = 0; p02_car0_ft_B.pidx < 2; p02_car0_ft_B.pidx++)
      {
        for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < 200;
             p02_car0_ft_B.imin2++) {
          p02_car0_ft_B.track_lanes_k[p02_car0_ft_B.imin2] =
            p02_car0_ft_B.track_lanes[p[p02_car0_ft_B.pidx]].points[3 *
            p02_car0_ft_B.imin2];
        }

        p02_car0_ft_B.p_e = p[p02_car0_ft_B.pidx];
        p02_car0_ft_mbc_ppval_p(p02_car0_ft_B.track_lanes[p02_car0_ft_B.p_e].
          breakslen, p02_car0_ft_B.track_lanes_k,
          p02_car0_ft_B.track_lanes[p02_car0_ft_B.p_e].coefs, p02_car0_ft_B.b_dx,
          p02_car0_ft_B.s0, p02_car0_ft_B.ds1, p02_car0_ft_B.ds2);
        for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < 200;
             p02_car0_ft_B.imin2++) {
          p02_car0_ft_B.track_lanes_k[p02_car0_ft_B.imin2] =
            p02_car0_ft_B.track_lanes[p[p02_car0_ft_B.pidx + 1]].points[3 *
            p02_car0_ft_B.imin2];
        }

        p02_car0_ft_B.p_e = p[p02_car0_ft_B.pidx + 1];
        p02_car0_ft_mbc_ppval_p(p02_car0_ft_B.track_lanes[p02_car0_ft_B.p_e].
          breakslen, p02_car0_ft_B.track_lanes_k,
          p02_car0_ft_B.track_lanes[p02_car0_ft_B.p_e].coefs, p02_car0_ft_B.b_dx
          + 0.75F, p02_car0_ft_B.h_y, p02_car0_ft_B.sde, p02_car0_ft_B.sdde);
        p02_car0_ft_B.h_y_d[0] = p02_car0_ft_B.h_y[0] - p02_car0_ft_B.s0[0];
        p02_car0_ft_B.x12 = 12.0F * p02_car0_ft_B.s0[0] - 12.0F *
          p02_car0_ft_B.h_y[0];
        p02_car0_ft_B.xinit = 30.0F * p02_car0_ft_B.s0[0] - 30.0F *
          p02_car0_ft_B.h_y[0];
        p02_car0_ft_B.ds1len = 20.0F * p02_car0_ft_B.s0[0] - 20.0F *
          p02_car0_ft_B.h_y[0];
        p02_car0_ft_B.h_y_d[1] = p02_car0_ft_B.h_y[1] - p02_car0_ft_B.s0[1];
        p02_car0_ft_B.x = 12.0F * p02_car0_ft_B.s0[1] - 12.0F *
          p02_car0_ft_B.h_y[1];
        p02_car0_ft_B.c_dx = 30.0F * p02_car0_ft_B.s0[1] - 30.0F *
          p02_car0_ft_B.h_y[1];
        p02_car0_ft_B.ddd = 20.0F * p02_car0_ft_B.s0[1] - 20.0F *
          p02_car0_ft_B.h_y[1];
        p02_car0_ft_B.traj_te = p02_car0_ft_norm(p02_car0_ft_B.h_y_d);
        p02_car0_ft_B.b_b_tmp = p02_car0_ft_B.traj_te * p02_car0_ft_B.traj_te;
        p02_car0_ft_B.y_b = 2.0F * rt_powf_snf(p02_car0_ft_B.traj_te, 5.0F);
        p02_car0_ft_B.b_y = 2.0F * rt_powf_snf(p02_car0_ft_B.traj_te, 4.0F);
        p02_car0_ft_B.c_y = 2.0F * rt_powf_snf(p02_car0_ft_B.traj_te, 3.0F);
        p02_car0_ft_B.traj_c_tmp_l = p02_car0_ft_B.sdde[0] *
          p02_car0_ft_B.b_b_tmp;
        p02_car0_ft_B.traj_c[0] = -((((6.0F * p02_car0_ft_B.ds1[0] *
          p02_car0_ft_B.traj_te + p02_car0_ft_B.x12) + 6.0F * p02_car0_ft_B.sde
          [0] * p02_car0_ft_B.traj_te) + p02_car0_ft_B.ds2[0] *
          p02_car0_ft_B.b_b_tmp) - p02_car0_ft_B.traj_c_tmp_l) /
          p02_car0_ft_B.y_b;
        p02_car0_ft_B.traj_c_tmp = 3.0F * p02_car0_ft_B.ds2[0] *
          p02_car0_ft_B.b_b_tmp;
        p02_car0_ft_B.traj_c[2] = ((((16.0F * p02_car0_ft_B.ds1[0] *
          p02_car0_ft_B.traj_te + p02_car0_ft_B.xinit) + 14.0F *
          p02_car0_ft_B.sde[0] * p02_car0_ft_B.traj_te) +
          p02_car0_ft_B.traj_c_tmp) - 2.0F * p02_car0_ft_B.sdde[0] *
          p02_car0_ft_B.b_b_tmp) / p02_car0_ft_B.b_y;
        p02_car0_ft_B.traj_c[4] = -((((12.0F * p02_car0_ft_B.ds1[0] *
          p02_car0_ft_B.traj_te + p02_car0_ft_B.ds1len) + 8.0F *
          p02_car0_ft_B.sde[0] * p02_car0_ft_B.traj_te) +
          p02_car0_ft_B.traj_c_tmp) - p02_car0_ft_B.traj_c_tmp_l) /
          p02_car0_ft_B.c_y;
        p02_car0_ft_B.traj_c[6] = p02_car0_ft_B.ds2[0] / 2.0F;
        p02_car0_ft_B.traj_c[8] = p02_car0_ft_B.ds1[0];
        p02_car0_ft_B.traj_c[10] = p02_car0_ft_B.s0[0];
        p02_car0_ft_B.traj_c_tmp_l = p02_car0_ft_B.sdde[1] *
          p02_car0_ft_B.b_b_tmp;
        p02_car0_ft_B.traj_c[1] = -((((6.0F * p02_car0_ft_B.ds1[1] *
          p02_car0_ft_B.traj_te + p02_car0_ft_B.x) + 6.0F * p02_car0_ft_B.sde[1]
          * p02_car0_ft_B.traj_te) + p02_car0_ft_B.ds2[1] *
          p02_car0_ft_B.b_b_tmp) - p02_car0_ft_B.traj_c_tmp_l) /
          p02_car0_ft_B.y_b;
        p02_car0_ft_B.traj_c_tmp = 3.0F * p02_car0_ft_B.ds2[1] *
          p02_car0_ft_B.b_b_tmp;
        p02_car0_ft_B.traj_c[3] = ((((16.0F * p02_car0_ft_B.ds1[1] *
          p02_car0_ft_B.traj_te + p02_car0_ft_B.c_dx) + 14.0F *
          p02_car0_ft_B.sde[1] * p02_car0_ft_B.traj_te) +
          p02_car0_ft_B.traj_c_tmp) - 2.0F * p02_car0_ft_B.sdde[1] *
          p02_car0_ft_B.b_b_tmp) / p02_car0_ft_B.b_y;
        p02_car0_ft_B.traj_c[5] = -((((12.0F * p02_car0_ft_B.ds1[1] *
          p02_car0_ft_B.traj_te + p02_car0_ft_B.ddd) + 8.0F * p02_car0_ft_B.sde
          [1] * p02_car0_ft_B.traj_te) + p02_car0_ft_B.traj_c_tmp) -
          p02_car0_ft_B.traj_c_tmp_l) / p02_car0_ft_B.c_y;
        p02_car0_ft_B.traj_c[7] = p02_car0_ft_B.ds2[1] / 2.0F;
        p02_car0_ft_B.traj_c[9] = p02_car0_ft_B.ds1[1];
        p02_car0_ft_B.traj_c[11] = p02_car0_ft_B.s0[1];
        p02_car0_ft_linspace(p02_car0_ft_B.traj_te, p02_car0_ft_B.t);
        for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < 5;
             p02_car0_ft_B.imin2++) {
          p02_car0_ft_B.bidx2 = p02_car0_ft_B.imin2 << 1;
          p02_car0_ft_B.traj_te = (5.0F - static_cast<real32_T>
            (p02_car0_ft_B.imin2)) * p02_car0_ft_B.traj_c[p02_car0_ft_B.bidx2];
          p02_car0_ft_B.traj_cd[p02_car0_ft_B.bidx2] = p02_car0_ft_B.traj_te;
          p02_car0_ft_B.traj_cd[p02_car0_ft_B.bidx2 + 1] =
            p02_car0_ft_B.traj_c[p02_car0_ft_B.bidx2 + 1] * (5.0F - static_cast<
            real32_T>(p02_car0_ft_B.imin2));
          p02_car0_ft_B.traj_cd_d[p02_car0_ft_B.imin2] = p02_car0_ft_B.traj_te;
        }

        p02_car0_ft_polyval(p02_car0_ft_B.traj_cd_d, p02_car0_ft_B.t,
                            p02_car0_ft_B.d_x);
        for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 <= 16;
             p02_car0_ft_B.imin2 += 4) {
          tmp_1 = _mm_loadu_ps(&p02_car0_ft_B.d_x[p02_car0_ft_B.imin2]);
          _mm_storeu_ps(&p02_car0_ft_B.v_g[p02_car0_ft_B.imin2], _mm_mul_ps
                        (tmp_1, tmp_1));
        }

        for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < 5;
             p02_car0_ft_B.imin2++) {
          p02_car0_ft_B.traj_cd_d[p02_car0_ft_B.imin2] = p02_car0_ft_B.traj_cd
            [(p02_car0_ft_B.imin2 << 1) + 1];
        }

        p02_car0_ft_polyval(p02_car0_ft_B.traj_cd_d, p02_car0_ft_B.t,
                            p02_car0_ft_B.d_x);
        for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 <= 16;
             p02_car0_ft_B.imin2 += 4) {
          tmp_1 = _mm_loadu_ps(&p02_car0_ft_B.d_x[p02_car0_ft_B.imin2]);
          tmp_0 = _mm_loadu_ps(&p02_car0_ft_B.v_g[p02_car0_ft_B.imin2]);
          _mm_storeu_ps(&p02_car0_ft_B.v_g[p02_car0_ft_B.imin2], _mm_sqrt_ps
                        (_mm_add_ps(_mm_mul_ps(tmp_1, tmp_1), tmp_0)));
        }

        p02_car0_ft_B.traj_te = p02_car0_ft_trapz(p02_car0_ft_B.t,
          p02_car0_ft_B.v_g);
        p02_car0_ft_B.b_b_tmp = p02_car0_ft_B.traj_te * p02_car0_ft_B.traj_te;
        p02_car0_ft_B.y_b = 2.0F * rt_powf_snf(p02_car0_ft_B.traj_te, 5.0F);
        p02_car0_ft_B.b_y = 2.0F * rt_powf_snf(p02_car0_ft_B.traj_te, 4.0F);
        p02_car0_ft_B.c_y = 2.0F * rt_powf_snf(p02_car0_ft_B.traj_te, 3.0F);
        p02_car0_ft_B.traj_c_tmp_l = p02_car0_ft_B.sdde[0] *
          p02_car0_ft_B.b_b_tmp;
        p02_car0_ft_B.traj_c[0] = -((((6.0F * p02_car0_ft_B.ds1[0] *
          p02_car0_ft_B.traj_te + p02_car0_ft_B.x12) + 6.0F * p02_car0_ft_B.sde
          [0] * p02_car0_ft_B.traj_te) + p02_car0_ft_B.ds2[0] *
          p02_car0_ft_B.b_b_tmp) - p02_car0_ft_B.traj_c_tmp_l) /
          p02_car0_ft_B.y_b;
        p02_car0_ft_B.traj_c_tmp = 3.0F * p02_car0_ft_B.ds2[0] *
          p02_car0_ft_B.b_b_tmp;
        p02_car0_ft_B.traj_c[2] = ((((16.0F * p02_car0_ft_B.ds1[0] *
          p02_car0_ft_B.traj_te + p02_car0_ft_B.xinit) + 14.0F *
          p02_car0_ft_B.sde[0] * p02_car0_ft_B.traj_te) +
          p02_car0_ft_B.traj_c_tmp) - 2.0F * p02_car0_ft_B.sdde[0] *
          p02_car0_ft_B.b_b_tmp) / p02_car0_ft_B.b_y;
        p02_car0_ft_B.traj_c[4] = -((((12.0F * p02_car0_ft_B.ds1[0] *
          p02_car0_ft_B.traj_te + p02_car0_ft_B.ds1len) + 8.0F *
          p02_car0_ft_B.sde[0] * p02_car0_ft_B.traj_te) +
          p02_car0_ft_B.traj_c_tmp) - p02_car0_ft_B.traj_c_tmp_l) /
          p02_car0_ft_B.c_y;
        p02_car0_ft_B.traj_c[6] = p02_car0_ft_B.ds2[0] / 2.0F;
        p02_car0_ft_B.traj_c[8] = p02_car0_ft_B.ds1[0];
        p02_car0_ft_B.traj_c[10] = p02_car0_ft_B.s0[0];
        p02_car0_ft_B.traj_c_tmp_l = p02_car0_ft_B.sdde[1] *
          p02_car0_ft_B.b_b_tmp;
        p02_car0_ft_B.traj_c[1] = -((((6.0F * p02_car0_ft_B.ds1[1] *
          p02_car0_ft_B.traj_te + p02_car0_ft_B.x) + 6.0F * p02_car0_ft_B.sde[1]
          * p02_car0_ft_B.traj_te) + p02_car0_ft_B.ds2[1] *
          p02_car0_ft_B.b_b_tmp) - p02_car0_ft_B.traj_c_tmp_l) /
          p02_car0_ft_B.y_b;
        p02_car0_ft_B.traj_c_tmp = 3.0F * p02_car0_ft_B.ds2[1] *
          p02_car0_ft_B.b_b_tmp;
        p02_car0_ft_B.traj_c[3] = ((((16.0F * p02_car0_ft_B.ds1[1] *
          p02_car0_ft_B.traj_te + p02_car0_ft_B.c_dx) + 14.0F *
          p02_car0_ft_B.sde[1] * p02_car0_ft_B.traj_te) +
          p02_car0_ft_B.traj_c_tmp) - 2.0F * p02_car0_ft_B.sdde[1] *
          p02_car0_ft_B.b_b_tmp) / p02_car0_ft_B.b_y;
        p02_car0_ft_B.traj_c[5] = -((((12.0F * p02_car0_ft_B.ds1[1] *
          p02_car0_ft_B.traj_te + p02_car0_ft_B.ddd) + 8.0F * p02_car0_ft_B.sde
          [1] * p02_car0_ft_B.traj_te) + p02_car0_ft_B.traj_c_tmp) -
          p02_car0_ft_B.traj_c_tmp_l) / p02_car0_ft_B.c_y;
        p02_car0_ft_B.traj_c[7] = p02_car0_ft_B.ds2[1] / 2.0F;
        p02_car0_ft_B.traj_c[9] = p02_car0_ft_B.ds1[1];
        p02_car0_ft_B.traj_c[11] = p02_car0_ft_B.s0[1];
        p02_car0_ft_linspace(p02_car0_ft_B.traj_te, p02_car0_ft_B.t);
        for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < 5;
             p02_car0_ft_B.imin2++) {
          p02_car0_ft_B.bidx2 = p02_car0_ft_B.imin2 << 1;
          p02_car0_ft_B.traj_te = (5.0F - static_cast<real32_T>
            (p02_car0_ft_B.imin2)) * p02_car0_ft_B.traj_c[p02_car0_ft_B.bidx2];
          p02_car0_ft_B.traj_cd[p02_car0_ft_B.bidx2] = p02_car0_ft_B.traj_te;
          p02_car0_ft_B.traj_cd[p02_car0_ft_B.bidx2 + 1] =
            p02_car0_ft_B.traj_c[p02_car0_ft_B.bidx2 + 1] * (5.0F - static_cast<
            real32_T>(p02_car0_ft_B.imin2));
          p02_car0_ft_B.traj_cd_d[p02_car0_ft_B.imin2] = p02_car0_ft_B.traj_te;
        }

        p02_car0_ft_polyval(p02_car0_ft_B.traj_cd_d, p02_car0_ft_B.t,
                            p02_car0_ft_B.d_x);
        for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 <= 16;
             p02_car0_ft_B.imin2 += 4) {
          tmp_1 = _mm_loadu_ps(&p02_car0_ft_B.d_x[p02_car0_ft_B.imin2]);
          _mm_storeu_ps(&p02_car0_ft_B.v_g[p02_car0_ft_B.imin2], _mm_mul_ps
                        (tmp_1, tmp_1));
        }

        for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < 5;
             p02_car0_ft_B.imin2++) {
          p02_car0_ft_B.traj_cd_d[p02_car0_ft_B.imin2] = p02_car0_ft_B.traj_cd
            [(p02_car0_ft_B.imin2 << 1) + 1];
        }

        p02_car0_ft_polyval(p02_car0_ft_B.traj_cd_d, p02_car0_ft_B.t,
                            p02_car0_ft_B.d_x);
        for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 <= 16;
             p02_car0_ft_B.imin2 += 4) {
          tmp_1 = _mm_loadu_ps(&p02_car0_ft_B.d_x[p02_car0_ft_B.imin2]);
          tmp_0 = _mm_loadu_ps(&p02_car0_ft_B.v_g[p02_car0_ft_B.imin2]);
          _mm_storeu_ps(&p02_car0_ft_B.v_g[p02_car0_ft_B.imin2], _mm_sqrt_ps
                        (_mm_add_ps(_mm_mul_ps(tmp_1, tmp_1), tmp_0)));
        }

        p02_car0_ft_B.ds1len = p02_car0_ft_trapz(p02_car0_ft_B.t,
          p02_car0_ft_B.v_g);
        p02_car0_ft_B.bidx2 = 0;
        for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < 51;
             p02_car0_ft_B.imin2++) {
          p02_car0_ft_B.ddd = l_0[p02_car0_ft_B.imin2];
          if ((p02_car0_ft_B.b_x_n < p02_car0_ft_B.ddd) && (p02_car0_ft_B.b_x_n
               + p02_car0_ft_B.ds1len >= p02_car0_ft_B.ddd)) {
            p02_car0_ft_B.bidx2++;
          }
        }

        p02_car0_ft_B.j = p02_car0_ft_B.bidx2;
        p02_car0_ft_B.bidx2 = 0;
        for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < 51;
             p02_car0_ft_B.imin2++) {
          p02_car0_ft_B.ddd = l_0[p02_car0_ft_B.imin2];
          if ((p02_car0_ft_B.b_x_n < p02_car0_ft_B.ddd) && (p02_car0_ft_B.b_x_n
               + p02_car0_ft_B.ds1len >= p02_car0_ft_B.ddd)) {
            p02_car0_ft_B.tmp_data_c[p02_car0_ft_B.bidx2] = p02_car0_ft_B.imin2;
            p02_car0_ft_B.bidx2++;
          }
        }

        p02_car0_ft_B.b_t_size[0] = 1;
        p02_car0_ft_B.b_t_size[1] = p02_car0_ft_B.j;
        for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < p02_car0_ft_B.j;
             p02_car0_ft_B.imin2++) {
          p02_car0_ft_B.b_t_data[p02_car0_ft_B.imin2] =
            l_0[p02_car0_ft_B.tmp_data_c[p02_car0_ft_B.imin2]] -
            p02_car0_ft_B.b_x_n;
        }

        for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < 6;
             p02_car0_ft_B.imin2++) {
          p02_car0_ft_B.traj_c_l[p02_car0_ft_B.imin2] =
            p02_car0_ft_B.traj_c[p02_car0_ft_B.imin2 << 1];
        }

        p02_car0_ft_polyval_m(p02_car0_ft_B.traj_c_l, p02_car0_ft_B.b_t_data,
                              p02_car0_ft_B.b_t_size, p02_car0_ft_B.d_p,
                              p02_car0_ft_B.tmp_size);
        for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < 6;
             p02_car0_ft_B.imin2++) {
          p02_car0_ft_B.traj_c_l[p02_car0_ft_B.imin2] = p02_car0_ft_B.traj_c
            [(p02_car0_ft_B.imin2 << 1) + 1];
        }

        p02_car0_ft_polyval_m(p02_car0_ft_B.traj_c_l, p02_car0_ft_B.b_t_data,
                              p02_car0_ft_B.b_t_size, p02_car0_ft_B.tmp_data_g,
                              p02_car0_ft_B.tmp_size_b);
        p02_car0_ft_B.bidx2 = p02_car0_ft_B.tmp_size[1];
        for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < p02_car0_ft_B.bidx2;
             p02_car0_ft_B.imin2++) {
          p02_car0_ft_B.pps[p02_car0_ft_B.tmp_data_c[p02_car0_ft_B.imin2] << 1] =
            p02_car0_ft_B.d_p[p02_car0_ft_B.imin2];
        }

        p02_car0_ft_B.bidx2 = p02_car0_ft_B.tmp_size_b[1];
        for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < p02_car0_ft_B.bidx2;
             p02_car0_ft_B.imin2++) {
          p02_car0_ft_B.pps[(p02_car0_ft_B.tmp_data_c[p02_car0_ft_B.imin2] << 1)
            + 1] = p02_car0_ft_B.tmp_data_g[p02_car0_ft_B.imin2];
        }

        p02_car0_ft_B.b_dx += 0.75F;
        p02_car0_ft_B.b_x_n += p02_car0_ft_B.ds1len;
      }

      p02_car0_ft_B.bidx2 = 0;
      for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < 51;
           p02_car0_ft_B.imin2++) {
        if (p02_car0_ft_B.b_x_n < l_0[p02_car0_ft_B.imin2]) {
          p02_car0_ft_B.bidx2++;
        }
      }

      p02_car0_ft_B.j = p02_car0_ft_B.bidx2;
      p02_car0_ft_B.bidx2 = 0;
      for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < 51;
           p02_car0_ft_B.imin2++) {
        if (p02_car0_ft_B.b_x_n < l_0[p02_car0_ft_B.imin2]) {
          p02_car0_ft_B.tmp_data[p02_car0_ft_B.bidx2] = p02_car0_ft_B.imin2;
          p02_car0_ft_B.bidx2++;
        }
      }

      p02_car0_ft_B.b_t_size[0] = 1;
      p02_car0_ft_B.b_t_size[1] = p02_car0_ft_B.j;
      for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < p02_car0_ft_B.j;
           p02_car0_ft_B.imin2++) {
        p02_car0_ft_B.b_t_data[p02_car0_ft_B.imin2] =
          (l_0[p02_car0_ft_B.tmp_data[p02_car0_ft_B.imin2]] -
           p02_car0_ft_B.b_x_n) + p02_car0_ft_B.b_dx;
      }

      if (p02_car0_ft_B.b_t_size[1] != 0) {
        for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < 200;
             p02_car0_ft_B.imin2++) {
          p02_car0_ft_B.track_lanes_k[p02_car0_ft_B.imin2] =
            p02_car0_ft_B.track_lanes[0].points[3 * p02_car0_ft_B.imin2];
        }

        p02_car0_ft_B.b_t_data_g.data = &p02_car0_ft_B.b_t_data[0];
        p02_car0_ft_B.b_t_data_g.size = &p02_car0_ft_B.b_t_size[0];
        p02_car0_ft_B.b_t_data_g.allocatedSize = 51;
        p02_car0_ft_B.b_t_data_g.numDimensions = 2;
        p02_car0_ft_B.b_t_data_g.canFreeData = false;
        p02_car0_ft_mbc_ppval(p02_car0_ft_B.track_lanes[0].breakslen,
                              p02_car0_ft_B.track_lanes_k,
                              p02_car0_ft_B.track_lanes[0].coefs,
                              &p02_car0_ft_B.b_t_data_g, tmp);
        p02_car0_ft_B.bidx2 = tmp->size[1];
        for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < p02_car0_ft_B.bidx2;
             p02_car0_ft_B.imin2++) {
          p02_car0_ft_B.j = p02_car0_ft_B.tmp_data[p02_car0_ft_B.imin2] << 1;
          p02_car0_ft_B.pps[p02_car0_ft_B.j] = tmp->data[p02_car0_ft_B.imin2 <<
            1];
          p02_car0_ft_B.pps[p02_car0_ft_B.j + 1] = tmp->data
            [(p02_car0_ft_B.imin2 << 1) + 1];
        }
      }

      p02_car0_ft_spline(p02_car0_ft_B.pps, p02_car0_ft_B.d_p,
                         p02_car0_ft_B.pp_coefs);
      for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < 51;
           p02_car0_ft_B.imin2++) {
        c_self->points[3 * p02_car0_ft_B.imin2] = l_0[p02_car0_ft_B.imin2];
      }

      for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < 51;
           p02_car0_ft_B.imin2++) {
        p02_car0_ft_B.pidx = p02_car0_ft_B.imin2 << 1;
        c_self->points[3 * p02_car0_ft_B.imin2 + 1] =
          p02_car0_ft_B.pps[p02_car0_ft_B.pidx];
        c_self->points[3 * p02_car0_ft_B.imin2 + 2] =
          p02_car0_ft_B.pps[p02_car0_ft_B.pidx + 1];
      }

      for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < 4; p02_car0_ft_B.imin2
           ++) {
        for (p02_car0_ft_B.pidx = 0; p02_car0_ft_B.pidx < 50; p02_car0_ft_B.pidx
             ++) {
          p02_car0_ft_B.bidx2 = (p02_car0_ft_B.pidx << 1) + 100 *
            p02_car0_ft_B.imin2;
          c_self->coefs[p02_car0_ft_B.bidx2] =
            p02_car0_ft_B.pp_coefs[p02_car0_ft_B.bidx2];
        }
      }

      for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < 4; p02_car0_ft_B.imin2
           ++) {
        for (p02_car0_ft_B.pidx = 0; p02_car0_ft_B.pidx < 50; p02_car0_ft_B.pidx
             ++) {
          p02_car0_ft_B.bidx2 = ((p02_car0_ft_B.pidx << 1) + 100 *
            p02_car0_ft_B.imin2) + 1;
          c_self->coefs[p02_car0_ft_B.bidx2] =
            p02_car0_ft_B.pp_coefs[p02_car0_ft_B.bidx2];
        }
      }
    }

    p02_car0_ft_B.imin2 = self->nPaths;
    p02_car0_ft_B.imin1 = 0;
    exitg1 = false;
    while ((!exitg1) && (p02_car0_ft_B.imin1 <= p02_car0_ft_B.imin2 - 1)) {
      p02_c_Poly5PathPlanner_validate(self->paths[p02_car0_ft_B.imin1],
        &p02_car0_ft_B.ds1len, &p02_car0_ft_B.kappaValid,
        &p02_car0_ft_B.gridValid);
      if (p02_car0_ft_B.kappaValid && p02_car0_ft_B.gridValid) {
        self->currentPath = p02_car0_ft_B.imin1 + 1;
        c_self = self->paths[p02_car0_ft_B.imin1];
        for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < 153;
             p02_car0_ft_B.imin2++) {
          points[p02_car0_ft_B.imin2] = c_self->points[p02_car0_ft_B.imin2];
        }

        for (p02_car0_ft_B.imin2 = 0; p02_car0_ft_B.imin2 < 400;
             p02_car0_ft_B.imin2++) {
          coefs[p02_car0_ft_B.imin2] = c_self->coefs[p02_car0_ft_B.imin2];
        }

        *valid = true;
        exitg1 = true;
      } else {
        p02_car0_ft_B.imin1++;
      }
    }
  }

  p02_car0_ft_emxFree_real32_T(&tmp);
}

void p02_car0_ft::p02_car0_ft_emxFree_uint8_T(emxArray_uint8_T_p02_car0_ft_T
  **pEmxArray)
{
  if (*pEmxArray != static_cast<emxArray_uint8_T_p02_car0_ft_T *>(nullptr)) {
    if (((*pEmxArray)->data != static_cast<uint8_T *>(nullptr)) && (*pEmxArray
        )->canFreeData) {
      std::free((*pEmxArray)->data);
    }

    std::free((*pEmxArray)->size);
    std::free(*pEmxArray);
    *pEmxArray = static_cast<emxArray_uint8_T_p02_car0_ft_T *>(nullptr);
  }
}

void p02_car0_ft::p02_car0_emxFreeStruct_Mbc_Grid(Mbc_Grid_p02_car0_ft_T
  *pStruct)
{
  p02_car0_ft_emxFree_uint8_T(&pStruct->grid);
  p02_car0_ft_emxFree_uint8_T(&pStruct->staticGrid);
}

void p02_car0_ft::emxFreeStruct_Mbc_Poly5LaneChan
  (Mbc_Poly5LaneChangePlanner_p0_T *pStruct)
{
  p02_car0_emxFreeStruct_Mbc_Grid(&pStruct->grid);
}

void p02_car0_ft::p02_car0_ft_emxInit_uint8_T(emxArray_uint8_T_p02_car0_ft_T
  **pEmxArray, int32_T numDimensions)
{
  emxArray_uint8_T_p02_car0_ft_T *emxArray;
  *pEmxArray = static_cast<emxArray_uint8_T_p02_car0_ft_T *>(std::malloc(sizeof
    (emxArray_uint8_T_p02_car0_ft_T)));
  emxArray = *pEmxArray;
  emxArray->data = static_cast<uint8_T *>(nullptr);
  emxArray->numDimensions = numDimensions;
  emxArray->size = static_cast<int32_T *>(std::malloc(sizeof(int32_T) *
    static_cast<uint32_T>(numDimensions)));
  emxArray->allocatedSize = 0;
  emxArray->canFreeData = true;
  for (int32_T i{0}; i < numDimensions; i++) {
    emxArray->size[i] = 0;
  }
}

void p02_car0_ft::p02_car0_emxInitStruct_Mbc_Grid(Mbc_Grid_p02_car0_ft_T
  *pStruct)
{
  p02_car0_ft_emxInit_uint8_T(&pStruct->grid, 2);
  p02_car0_ft_emxInit_uint8_T(&pStruct->staticGrid, 2);
}

void p02_car0_ft::emxInitStruct_Mbc_Poly5LaneChan
  (Mbc_Poly5LaneChangePlanner_p0_T *pStruct)
{
  p02_car0_emxInitStruct_Mbc_Grid(&pStruct->grid);
}

void p02_car0_ft::p02_car0_ft_SystemCore_setup(ros_slros2_internal_block_Pub_T
  *obj)
{
  static const char_T tmp[27]{ '/', 'm', 'a', 'd', '/', 'c', 'a', 'r', '0', '/',
    'c', 'h', 'a', 'n', 'n', 'e', 'l', '1', '/', 'm', 'a', 'n', 'e', 'u', 'v',
    'e', 'r' };

  rmw_qos_durability_policy_t durability;
  rmw_qos_history_policy_t history;
  rmw_qos_profile_t qos_profile;
  rmw_qos_reliability_policy_t reliability;
  char_T b_zeroDelimTopic[28];
  obj->isInitialized = 1;
  qos_profile = rmw_qos_profile_default;
  history = RMW_QOS_POLICY_HISTORY_KEEP_LAST;
  reliability = RMW_QOS_POLICY_RELIABILITY_RELIABLE;
  durability = RMW_QOS_POLICY_DURABILITY_VOLATILE;
  SET_QOS_VALUES(qos_profile, history, (size_t)1.0, durability, reliability);
  for (int32_T i{0}; i < 27; i++) {
    b_zeroDelimTopic[i] = tmp[i];
  }

  b_zeroDelimTopic[27] = '\x00';
  Pub_p02_car0_ft_235_11193.createPublisher(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

void p02_car0_ft::p02_car0_ft_SystemCore_setup_l(ros_slros2_internal_block_Sub_T
  *obj)
{
  static const char_T tmp[26]{ '/', 'm', 'a', 'd', '/', 'l', 'o', 'c', 'a', 't',
    'e', '1', '/', 'c', 'a', 'r', 'o', 'u', 't', 'p', 'u', 't', 's', 'e', 'x',
    't' };

  rmw_qos_durability_policy_t durability;
  rmw_qos_history_policy_t history;
  rmw_qos_profile_t qos_profile;
  rmw_qos_reliability_policy_t reliability;
  char_T b_zeroDelimTopic[27];
  obj->isInitialized = 1;
  qos_profile = rmw_qos_profile_default;
  history = RMW_QOS_POLICY_HISTORY_KEEP_LAST;
  reliability = RMW_QOS_POLICY_RELIABILITY_RELIABLE;
  durability = RMW_QOS_POLICY_DURABILITY_VOLATILE;
  SET_QOS_VALUES(qos_profile, history, (size_t)1.0, durability, reliability);
  for (int32_T i{0}; i < 26; i++) {
    b_zeroDelimTopic[i] = tmp[i];
  }

  b_zeroDelimTopic[26] = '\x00';
  Sub_p02_car0_ft_127.createSubscriber(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

void p02_car0_ft::p02_car0_ft_SystemCore_setup_l2
  (ros_slros2_internal_block_Sub_T *obj)
{
  static const char_T tmp[15]{ '/', 'm', 'a', 'd', '/', 'c', 'a', 'r', '0', '/',
    'r', 'o', 'u', 't', 'e' };

  rmw_qos_durability_policy_t durability;
  rmw_qos_history_policy_t history;
  rmw_qos_profile_t qos_profile;
  rmw_qos_reliability_policy_t reliability;
  char_T b_zeroDelimTopic[16];
  obj->isInitialized = 1;
  qos_profile = rmw_qos_profile_default;
  history = RMW_QOS_POLICY_HISTORY_KEEP_LAST;
  reliability = RMW_QOS_POLICY_RELIABILITY_RELIABLE;
  durability = RMW_QOS_POLICY_DURABILITY_VOLATILE;
  SET_QOS_VALUES(qos_profile, history, (size_t)1.0, durability, reliability);
  for (int32_T i{0}; i < 15; i++) {
    b_zeroDelimTopic[i] = tmp[i];
  }

  b_zeroDelimTopic[15] = '\x00';
  Sub_p02_car0_ft_119.createSubscriber(&b_zeroDelimTopic[0], qos_profile);
  obj->isSetupComplete = true;
}

// Model step function
void p02_car0_ft::step()
{
  Mbc_Grid_p02_car0_ft_T *tmp;
  Mbc_Poly5PathPlanner_p02_car0_T *b_self;
  Mbc_Poly5PathPlanner_p02_car0_T *c_self;
  Mbc_Poly5PathPlanner_p02_car0_T *d_self;
  Mbc_Poly5PathPlanner_p02_car0_T *e_self;
  Mbc_Poly5PathPlanner_p02_car0_T *f_self;
  Mbc_Poly5PathPlanner_p02_car0_T *g_self;
  Mbc_Poly5PathPlanner_p02_car0_T *h_self;
  Mbc_Poly5PathPlanner_p02_car0_T *i_self;
  Mbc_Poly5PathPlanner_p02_car0_T *self;

  // Outport: '<Root>/default' incorporates:
  //   Constant: '<S5>/Constant'

  p02_car0_ft_Y.default_c = p02_car0_ft_P.Constant_Value_ou;

  // MATLABSystem: '<S42>/SourceBlock'
  p02_car0_ft_B.onLeftLane = Sub_p02_car0_ft_127.getLatestMessage
    (&p02_car0_ft_B.b_varargout_2_c);

  // Outputs for Enabled SubSystem: '<S42>/Enabled Subsystem' incorporates:
  //   EnablePort: '<S43>/Enable'

  if (p02_car0_ft_B.onLeftLane) {
    // SignalConversion generated from: '<S43>/In1'
    p02_car0_ft_B.In1_h = p02_car0_ft_B.b_varargout_2_c;
  }

  // End of Outputs for SubSystem: '<S42>/Enabled Subsystem'

  // MATLABSystem: '<S44>/SourceBlock'
  p02_car0_ft_B.switchOK = Sub_p02_car0_ft_119.getLatestMessage
    (&p02_car0_ft_B.b_varargout_2);

  // Outputs for Enabled SubSystem: '<S44>/Enabled Subsystem' incorporates:
  //   EnablePort: '<S45>/Enable'

  if (p02_car0_ft_B.switchOK) {
    // SignalConversion generated from: '<S45>/In1'
    p02_car0_ft_B.In1 = p02_car0_ft_B.b_varargout_2;
  }

  // End of MATLABSystem: '<S44>/SourceBlock'
  // End of Outputs for SubSystem: '<S44>/Enabled Subsystem'

  // Outputs for Enabled SubSystem: '<S5>/triggered poly planner with message creation' incorporates:
  //   EnablePort: '<S6>/Enable'

  // MATLABSystem: '<S42>/SourceBlock'
  if (p02_car0_ft_B.onLeftLane) {
    // Bias: '<S16>/Bias' incorporates:
    //   UnitDelay: '<S16>/Unit Delay'

    p02_car0_ft_B.ctr = p02_car0_ft_DW.UnitDelay_DSTATE +
      p02_car0_ft_P.Bias_Bias;

    // MATLAB Function: '<S10>/Extract seqctr mutex'
    p02_car0_ft_Extractseqctrmutex(p02_car0_ft_B.ctr, p02_car0_ft_B.y_l);

    // Outputs for Atomic SubSystem: '<S10>/mbrt_checkpoint'
    // S-Function (mbrt_gettime_ext): '<S17>/mbrt_gettime_ext' incorporates:
    //   Constant: '<S17>/Constant'

    // S-Function Block: <S17>/mbrt_gettime_ext
    {
      const uint64_T seqctr = p02_car0_ft_B.ctr;
      const uint64_T cpId = p02_car0_ft_P.P_C1.p01.cp1;
      const uint32_T uint32ArrayElem0 = p02_car0_ft_B.y_l[0];
      const uint32_T uint32ArrayElem1 = p02_car0_ft_B.y_l[1];
      const uint32_T uint32ArrayElem2 = p02_car0_ft_B.y_l[2];
      const uint32_T uint32ArrayElem3 = p02_car0_ft_B.y_l[3];
      const uint32_T uint32ArrayElem4 = p02_car0_ft_B.y_l[4];
      const uint32_T uint32ArrayElem5 = p02_car0_ft_B.y_l[5];
      const uint32_T uint32ArrayElem6 = p02_car0_ft_B.y_l[6];
      const uint32_T uint32ArrayElem7 = p02_car0_ft_B.y_l[7];
      uint32_T uint32Array[UINT32_ARRAY_LEN] = { uint32ArrayElem0,
        uint32ArrayElem1, uint32ArrayElem2, uint32ArrayElem3, uint32ArrayElem4,
        uint32ArrayElem5, uint32ArrayElem6, uint32ArrayElem7 };

      struct timespec ts;
      clock_gettime(CLOCK_MONOTONIC, &ts);
      p02_car0_ft_B.mbrt_gettime_ext_j[0] = (int32_T)ts.tv_sec;
      p02_car0_ft_B.mbrt_gettime_ext_j[1] = (int32_T)ts.tv_nsec;
      tracepoint(mbsafe, cp, seqctr, cpId, uint32Array);
    }

    // End of Outputs for SubSystem: '<S10>/mbrt_checkpoint'

    // Bias: '<S19>/Bias' incorporates:
    //   UnitDelay: '<S19>/Unit Delay'

    p02_car0_ft_B.ctr_d = p02_car0_ft_DW.UnitDelay_DSTATE_j +
      p02_car0_ft_P.Bias_Bias_n;

    // MATLAB Function: '<S11>/Extract seqctr mutex'
    p02_car0_ft_Extractseqctrmutex(p02_car0_ft_B.ctr_d, p02_car0_ft_B.y);

    // Bias: '<S6>/Bias' incorporates:
    //   Constant: '<Root>/carid'

    p02_car0_ft_B.i = static_cast<int32_T>(static_cast<uint32_T>
      (p02_car0_ft_P.carid_Value_b) + p02_car0_ft_P.Bias_Bias_h);
    if (static_cast<uint32_T>(p02_car0_ft_B.i) > 255U) {
      p02_car0_ft_B.i = 255;
    }

    // MATLAB Function: '<S13>/getLeadID' incorporates:
    //   Bias: '<S6>/Bias'

    p02_car0_ft_B.leadid = static_cast<uint8_T>(p02_car0_ft_B.i);
    p02_car0_ft_B.onLeftLane = false;
    if (static_cast<uint8_T>(p02_car0_ft_B.i) != 1) {
      p02_car0_ft_B.fv[0] = p02_car0_ft_B.In1_h.list[static_cast<uint8_T>
        (p02_car0_ft_B.i) - 1].s[0];
      p02_car0_ft_B.fv[1] = p02_car0_ft_B.In1_h.list[static_cast<uint8_T>
        (p02_car0_ft_B.i) - 1].s[1];
      p02_ca_mbc_spline_get_reference(p02_car0_ft_B.fv,
        p02_car0_ft_P.P_track.lanes[0].breakslen, p02_car0_ft_P.P_track.lanes[0]
        .points, p02_car0_ft_P.P_track.lanes[0].coefs,
        p02_car0_ft_P.P_track.lanes[0].periodic, 0.0, 0.0, p02_car0_ft_B.self,
        &p02_car0_ft_B.selfidx);
      p02_car0_ft_B.fv[0] = p02_car0_ft_B.In1_h.list[0].s[0];
      p02_car0_ft_B.fv[1] = p02_car0_ft_B.In1_h.list[0].s[1];
      p02_ca_mbc_spline_get_reference(p02_car0_ft_B.fv,
        p02_car0_ft_P.P_track.lanes[0].breakslen, p02_car0_ft_P.P_track.lanes[0]
        .points, p02_car0_ft_P.P_track.lanes[0].coefs,
        p02_car0_ft_P.P_track.lanes[0].periodic, 0.0, 0.0, p02_car0_ft_B.w,
        &p02_car0_ft_B.selfidx);
      p02_car0_ft_B.a = p02_car0_ft_B.self[2] - p02_car0_ft_B.In1_h.list[
        static_cast<uint8_T>(p02_car0_ft_B.i) - 1].s[0];
      p02_car0_ft_B.b_a = p02_car0_ft_B.self[3] - p02_car0_ft_B.In1_h.list[
        static_cast<uint8_T>(p02_car0_ft_B.i) - 1].s[1];
      p02_car0_ft_B.dist = p02_car0_ft_B.w[2] - p02_car0_ft_B.In1_h.list[0].s[0];
      p02_car0_ft_B.d_a = p02_car0_ft_B.w[3] - p02_car0_ft_B.In1_h.list[0].s[1];
      if (std::sqrt(p02_car0_ft_B.dist * p02_car0_ft_B.dist + p02_car0_ft_B.d_a *
                    p02_car0_ft_B.d_a) <= p02_car0_ft_P.P_lead_eymax_car) {
        p02_car0_ft_B.dist = p02_car0_ft_B.w[0] - p02_car0_ft_B.self[0];
        p02_car0_ft_B.d_a = p02_car0_ft_P.P_track.lanes[0].points
          [(static_cast<int32_T>(p02_car0_ft_P.P_track.lanes[0].breakslen) - 1) *
          3];
        if (p02_car0_ft_B.dist < -p02_car0_ft_B.d_a * 0.5F) {
          p02_car0_ft_B.dist += p02_car0_ft_B.d_a;
        } else if (p02_car0_ft_B.dist > p02_car0_ft_B.d_a * 0.5F) {
          p02_car0_ft_B.dist -= p02_car0_ft_B.d_a;
        }

        if ((p02_car0_ft_B.dist <= p02_car0_ft_P.P_lead_overtake_dist) &&
            (p02_car0_ft_B.dist >= 0.0F) && (p02_car0_ft_B.dist >=
             p02_car0_ft_P.P_lead_overtake_xmin)) {
          p02_car0_ft_B.leadid = 1U;
        }
      }

      p02_car0_ft_B.onLeftLane = (std::sqrt(p02_car0_ft_B.a * p02_car0_ft_B.a +
        p02_car0_ft_B.b_a * p02_car0_ft_B.b_a) > p02_car0_ft_P.P_lead_eymax_car);
    }

    if (static_cast<uint8_T>(p02_car0_ft_B.i) != 2) {
      p02_car0_ft_B.fv[0] = p02_car0_ft_B.In1_h.list[static_cast<uint8_T>
        (p02_car0_ft_B.i) - 1].s[0];
      p02_car0_ft_B.fv[1] = p02_car0_ft_B.In1_h.list[static_cast<uint8_T>
        (p02_car0_ft_B.i) - 1].s[1];
      p02_ca_mbc_spline_get_reference(p02_car0_ft_B.fv,
        p02_car0_ft_P.P_track.lanes[0].breakslen, p02_car0_ft_P.P_track.lanes[0]
        .points, p02_car0_ft_P.P_track.lanes[0].coefs,
        p02_car0_ft_P.P_track.lanes[0].periodic, 0.0, 0.0, p02_car0_ft_B.self,
        &p02_car0_ft_B.selfidx);
      p02_car0_ft_B.fv[0] = p02_car0_ft_B.In1_h.list[1].s[0];
      p02_car0_ft_B.fv[1] = p02_car0_ft_B.In1_h.list[1].s[1];
      p02_ca_mbc_spline_get_reference(p02_car0_ft_B.fv,
        p02_car0_ft_P.P_track.lanes[0].breakslen, p02_car0_ft_P.P_track.lanes[0]
        .points, p02_car0_ft_P.P_track.lanes[0].coefs,
        p02_car0_ft_P.P_track.lanes[0].periodic, 0.0, 0.0, p02_car0_ft_B.w,
        &p02_car0_ft_B.selfidx);
      p02_car0_ft_B.a = p02_car0_ft_B.self[2] - p02_car0_ft_B.In1_h.list[
        static_cast<uint8_T>(p02_car0_ft_B.i) - 1].s[0];
      p02_car0_ft_B.b_a = p02_car0_ft_B.self[3] - p02_car0_ft_B.In1_h.list[
        static_cast<uint8_T>(p02_car0_ft_B.i) - 1].s[1];
      p02_car0_ft_B.dist = p02_car0_ft_B.w[2] - p02_car0_ft_B.In1_h.list[1].s[0];
      p02_car0_ft_B.d_a = p02_car0_ft_B.w[3] - p02_car0_ft_B.In1_h.list[1].s[1];
      if (std::sqrt(p02_car0_ft_B.dist * p02_car0_ft_B.dist + p02_car0_ft_B.d_a *
                    p02_car0_ft_B.d_a) <= p02_car0_ft_P.P_lead_eymax_car) {
        p02_car0_ft_B.dist = p02_car0_ft_B.w[0] - p02_car0_ft_B.self[0];
        p02_car0_ft_B.mancoefs_tmp = (static_cast<int32_T>
          (p02_car0_ft_P.P_track.lanes[0].breakslen) - 1) * 3;
        if (p02_car0_ft_B.dist < -p02_car0_ft_P.P_track.lanes[0]
            .points[p02_car0_ft_B.mancoefs_tmp] * 0.5F) {
          p02_car0_ft_B.dist += p02_car0_ft_P.P_track.lanes[0]
            .points[p02_car0_ft_B.mancoefs_tmp];
        } else if (p02_car0_ft_B.dist > p02_car0_ft_P.P_track.lanes[0]
                   .points[p02_car0_ft_B.mancoefs_tmp] * 0.5F) {
          p02_car0_ft_B.dist -= p02_car0_ft_P.P_track.lanes[0]
            .points[p02_car0_ft_B.mancoefs_tmp];
        }

        if ((p02_car0_ft_B.dist <= p02_car0_ft_P.P_lead_overtake_dist) &&
            (p02_car0_ft_B.dist >= 0.0F) && (p02_car0_ft_B.dist >=
             p02_car0_ft_P.P_lead_overtake_xmin)) {
          p02_car0_ft_B.leadid = 2U;
        }
      }

      p02_car0_ft_B.onLeftLane = ((std::sqrt(p02_car0_ft_B.a * p02_car0_ft_B.a +
        p02_car0_ft_B.b_a * p02_car0_ft_B.b_a) > p02_car0_ft_P.P_lead_eymax_car)
        || p02_car0_ft_B.onLeftLane);
    }

    // End of MATLAB Function: '<S13>/getLeadID'

    // Chart: '<S13>/standstill detection and lane localization' incorporates:
    //   Bias: '<S6>/Bias'

    if (p02_car0_ft_DW.is_active_c17_mad_lib == 0U) {
      p02_car0_ft_DW.is_active_c17_mad_lib = 1U;
      p02_car0_ft_DW.durationCounter_1_j = 0U;
      p02_car0_ft_DW.is_c17_mad_lib = p02_car0_ft_IN_NoDetection;
      p02_car0_ft_B.switchOK = false;
      p02_car0_ft_B.breakup = false;
    } else {
      switch (p02_car0_ft_DW.is_c17_mad_lib) {
       case p02_car0_ft_IN_Breakup:
        p02_car0_ft_B.breakup = true;
        p02_car0_ft_B.switchOK = false;
        if (p02_car0_ft_B.leadid != static_cast<uint8_T>(p02_car0_ft_B.i)) {
          p02_car0_ft_DW.durationCounter_1 = 0U;
        }

        if (p02_car0_ft_DW.durationCounter_1 > 22U) {
          p02_car0_ft_DW.durationCounter_1_j = 0U;
          p02_car0_ft_DW.is_c17_mad_lib = p02_car0_ft_IN_NoDetection;
          p02_car0_ft_B.breakup = false;
        }
        break;

       case p02_car0_ft_IN_Detected:
        p02_car0_ft_B.switchOK = true;
        if (std::abs(p02_car0_ft_B.In1_h.list[p02_car0_ft_DW.tmpid - 1].v) >
            0.15) {
          p02_car0_ft_DW.durationCounter_1 = 0U;
          p02_car0_ft_DW.is_c17_mad_lib = p02_car0_ft_IN_Breakup;
          p02_car0_ft_B.breakup = true;
          p02_car0_ft_B.switchOK = false;
        } else {
          if (p02_car0_ft_B.onLeftLane) {
            p02_car0_ft_DW.durationCounter_1_i = 0U;
          }

          if ((p02_car0_ft_DW.durationCounter_1_i > 45U) &&
              (p02_car0_ft_B.leadid == static_cast<uint8_T>(p02_car0_ft_B.i))) {
            p02_car0_ft_DW.durationCounter_1_j = 0U;
            p02_car0_ft_DW.is_c17_mad_lib = p02_car0_ft_IN_NoDetection;
            p02_car0_ft_B.switchOK = false;
            p02_car0_ft_B.breakup = false;
          }
        }
        break;

       default:
        // case IN_NoDetection:
        p02_car0_ft_B.switchOK = false;
        p02_car0_ft_B.breakup = false;
        if (!(std::abs(p02_car0_ft_B.In1_h.list[p02_car0_ft_B.leadid - 1].v) <
              0.1)) {
          p02_car0_ft_DW.durationCounter_1_j = 0U;
        }

        if ((p02_car0_ft_DW.durationCounter_1_j > 22U) && (p02_car0_ft_B.leadid
             != static_cast<uint8_T>(p02_car0_ft_B.i)) &&
            (!p02_car0_ft_B.onLeftLane)) {
          p02_car0_ft_DW.tmpid = p02_car0_ft_B.leadid;
          p02_car0_ft_DW.durationCounter_1_i = 0U;
          p02_car0_ft_DW.is_c17_mad_lib = p02_car0_ft_IN_Detected;
          p02_car0_ft_B.switchOK = true;
        }
        break;
      }
    }

    if (p02_car0_ft_B.leadid == static_cast<uint8_T>(p02_car0_ft_B.i)) {
      p02_car0_ft_DW.durationCounter_1++;
    } else {
      p02_car0_ft_DW.durationCounter_1 = 0U;
    }

    if (std::abs(p02_car0_ft_B.In1_h.list[p02_car0_ft_B.leadid - 1].v) < 0.1) {
      p02_car0_ft_DW.durationCounter_1_j++;
    } else {
      p02_car0_ft_DW.durationCounter_1_j = 0U;
    }

    if (!p02_car0_ft_B.onLeftLane) {
      p02_car0_ft_DW.durationCounter_1_i++;
    } else {
      p02_car0_ft_DW.durationCounter_1_i = 0U;
    }

    // End of Chart: '<S13>/standstill detection and lane localization'

    // Chart: '<S6>/Maneuver FSM' incorporates:
    //   Delay: '<S6>/Delay'
    //   SignalConversion generated from: '<S45>/In1'

    switch (p02_car0_ft_DW.is_c9_p02_car0_ft) {
     case p02_car0_f_IN_BreakupLaneChange:
      p02_car0_ft_B.leadid = p02_car0_ft_P.ManeuverTypeBreakupLaneChange;
      if (!p02_car0_ft_B.breakup) {
        p02_car0_ft_DW.is_c9_p02_car0_ft = p02_car0_ft_IN_PathFollow;
        p02_car0_ft_B.leadid = p02_car0_ft_P.ManeuverTypePathFollow;
      }
      break;

     case p02_car0_ft_IN_LaneChange:
      p02_car0_ft_B.leadid = p02_car0_ft_P.ManeuverTypeLaneChange;
      if (p02_car0_ft_B.breakup) {
        p02_car0_ft_DW.is_c9_p02_car0_ft = p02_car0_f_IN_BreakupLaneChange;
        p02_car0_ft_B.leadid = p02_car0_ft_P.ManeuverTypeBreakupLaneChange;
      } else if (!p02_car0_ft_B.switchOK) {
        p02_car0_ft_DW.is_c9_p02_car0_ft = p02_car0_ft_IN_PathFollow;
        p02_car0_ft_B.leadid = p02_car0_ft_P.ManeuverTypePathFollow;
      }
      break;

     case p02_car0_ft_IN_Parking:
      p02_car0_ft_B.leadid = p02_car0_ft_P.ManeuverTypePark;
      if (p02_car0_ft_B.In1.xref == 0.0F) {
        p02_car0_ft_DW.is_c9_p02_car0_ft = p02_car0_ft_IN_PathFollow;
        p02_car0_ft_B.leadid = p02_car0_ft_P.ManeuverTypePathFollow;
      }
      break;

     default:
      // case IN_PathFollow:
      p02_car0_ft_B.leadid = p02_car0_ft_P.ManeuverTypePathFollow;
      if (p02_car0_ft_B.switchOK && p02_car0_ft_DW.Delay_DSTATE) {
        p02_car0_ft_DW.is_c9_p02_car0_ft = p02_car0_ft_IN_LaneChange;
        p02_car0_ft_B.leadid = p02_car0_ft_P.ManeuverTypeLaneChange;
      } else if (p02_car0_ft_B.In1.xref != 0.0F) {
        p02_car0_ft_DW.is_c9_p02_car0_ft = p02_car0_ft_IN_Parking;
        p02_car0_ft_B.leadid = p02_car0_ft_P.ManeuverTypePark;
      }
      break;
    }

    // End of Chart: '<S6>/Maneuver FSM'

    // Outputs for Atomic SubSystem: '<S6>/Local Planner'
    // Outputs for Atomic SubSystem: '<S10>/mbrt_checkpoint'
    // MATLAB Function: '<S7>/Local Planner' incorporates:
    //   Constant: '<Root>/carid'
    //   Delay: '<S6>/Delay'
    //   SignalConversion generated from: '<S17>/signalIn'
    //   SignalConversion generated from: '<S45>/In1'

    std::memcpy(&p02_car0_ft_B.outputsext[0], &p02_car0_ft_B.In1_h.list[0],
                sizeof(SL_Bus_mbmadmsgs_CarOutputsExt) << 1U);

    // End of Outputs for SubSystem: '<S10>/mbrt_checkpoint'
    if (!p02_car0_ft_DW.planner_not_empty) {
      p02_car0_ft_DW.planner.currentPath = 0;
      p02_car0_ft_DW.planner.track = p02_car0_ft_P.P_track;
      p02_car0_ft_DW.planner.grid.ds = 0.02F;
      p02_car0_ft_B.d_a = std::round(p02_car0_ft_P.P_track.size[0] / 0.02F);
      if (p02_car0_ft_B.d_a < 4.2949673E+9F) {
        if (p02_car0_ft_B.d_a >= 0.0F) {
          p02_car0_ft_DW.planner.grid.sizeQ[0] = static_cast<uint32_T>
            (p02_car0_ft_B.d_a);
        } else {
          p02_car0_ft_DW.planner.grid.sizeQ[0] = 0U;
        }
      } else {
        p02_car0_ft_DW.planner.grid.sizeQ[0] = MAX_uint32_T;
      }

      p02_car0_ft_B.d_a = std::round(p02_car0_ft_P.P_track.size[1] / 0.02F);
      if (p02_car0_ft_B.d_a < 4.2949673E+9F) {
        if (p02_car0_ft_B.d_a >= 0.0F) {
          p02_car0_ft_DW.planner.grid.sizeQ[1] = static_cast<uint32_T>
            (p02_car0_ft_B.d_a);
        } else {
          p02_car0_ft_DW.planner.grid.sizeQ[1] = 0U;
        }
      } else {
        p02_car0_ft_DW.planner.grid.sizeQ[1] = MAX_uint32_T;
      }

      p02_car0_ft_B.selfidx = static_cast<int32_T>
        (p02_car0_ft_DW.planner.grid.sizeQ[1]);
      p02_car0_ft_B.i = static_cast<int32_T>(p02_car0_ft_DW.planner.grid.sizeQ[0]);
      p02_car0_ft_B.mancoefs_tmp = p02_car0_ft_DW.planner.grid.grid->size[0] *
        p02_car0_ft_DW.planner.grid.grid->size[1];
      p02_car0_ft_DW.planner.grid.grid->size[0] = p02_car0_ft_B.selfidx;
      p02_car0_ft_DW.planner.grid.grid->size[1] = p02_car0_ft_B.i;
      p02_c_emxEnsureCapacity_uint8_T(p02_car0_ft_DW.planner.grid.grid,
        p02_car0_ft_B.mancoefs_tmp);
      p02_car0_ft_B.i *= p02_car0_ft_B.selfidx;
      for (p02_car0_ft_B.selfidx = 0; p02_car0_ft_B.selfidx < p02_car0_ft_B.i;
           p02_car0_ft_B.selfidx++) {
        p02_car0_ft_DW.planner.grid.grid->data[p02_car0_ft_B.selfidx] = 0U;
      }

      p02_car0_ft_DW.planner.grid.P_p_rear_1 = static_cast<real32_T>
        (p02_car0_ft_P.P_p_rear_1);
      p02_car0_ft_DW.planner.grid.P_p_c_1 = static_cast<real32_T>
        (p02_car0_ft_P.P_p_c_1) + 0.01F;
      p02_car0_ft_DW.planner.grid.P_p_c_2 = static_cast<real32_T>
        (p02_car0_ft_P.P_p_c_2) + 0.01F;
      p02_car0_ft_Grid_path(&p02_car0_ft_DW.planner.grid,
                            p02_car0_ft_P.P_track.left.breakslen,
                            p02_car0_ft_P.P_track.left.points,
                            p02_car0_ft_P.P_track.left.coefs);
      p02_car0_ft_Grid_path(&p02_car0_ft_DW.planner.grid,
                            p02_car0_ft_P.P_track.right.breakslen,
                            p02_car0_ft_P.P_track.right.points,
                            p02_car0_ft_P.P_track.right.coefs);
      p02_car0_ft_B.mancoefs_tmp = p02_car0_ft_DW.planner.grid.staticGrid->size
        [0] * p02_car0_ft_DW.planner.grid.staticGrid->size[1];
      p02_car0_ft_DW.planner.grid.staticGrid->size[0] =
        p02_car0_ft_DW.planner.grid.grid->size[0];
      p02_car0_ft_DW.planner.grid.staticGrid->size[1] =
        p02_car0_ft_DW.planner.grid.grid->size[1];
      p02_c_emxEnsureCapacity_uint8_T(p02_car0_ft_DW.planner.grid.staticGrid,
        p02_car0_ft_B.mancoefs_tmp);
      p02_car0_ft_B.i = p02_car0_ft_DW.planner.grid.grid->size[0] *
        p02_car0_ft_DW.planner.grid.grid->size[1];
      for (p02_car0_ft_B.selfidx = 0; p02_car0_ft_B.selfidx < p02_car0_ft_B.i;
           p02_car0_ft_B.selfidx++) {
        p02_car0_ft_DW.planner.grid.staticGrid->data[p02_car0_ft_B.selfidx] =
          p02_car0_ft_DW.planner.grid.grid->data[p02_car0_ft_B.selfidx];
      }

      p02_car0_ft_DW.planner.nPaths = 9;
      self = &p02_car0_ft_DW.planner._pobj0[0];
      p02_car0_ft_DW.planner._pobj0[0].xEndValidate = 0.0F;
      tmp = &p02_car0_ft_DW.planner.grid;
      p02_car0_ft_DW.planner._pobj0[0].grid = tmp;
      std::memset(&p02_car0_ft_DW.planner._pobj0[0].points[0], 0, 153U * sizeof
                  (real32_T));
      std::memset(&p02_car0_ft_DW.planner._pobj0[0].coefs[0], 0, 400U * sizeof
                  (real32_T));
      b_self = &p02_car0_ft_DW.planner._pobj0[1];
      p02_car0_ft_DW.planner._pobj0[1].xEndValidate = 0.0F;
      p02_car0_ft_DW.planner._pobj0[1].grid = tmp;
      std::memset(&p02_car0_ft_DW.planner._pobj0[1].points[0], 0, 153U * sizeof
                  (real32_T));
      std::memset(&p02_car0_ft_DW.planner._pobj0[1].coefs[0], 0, 400U * sizeof
                  (real32_T));
      c_self = &p02_car0_ft_DW.planner._pobj0[2];
      p02_car0_ft_DW.planner._pobj0[2].xEndValidate = 0.0F;
      p02_car0_ft_DW.planner._pobj0[2].grid = tmp;
      std::memset(&p02_car0_ft_DW.planner._pobj0[2].points[0], 0, 153U * sizeof
                  (real32_T));
      std::memset(&p02_car0_ft_DW.planner._pobj0[2].coefs[0], 0, 400U * sizeof
                  (real32_T));
      d_self = &p02_car0_ft_DW.planner._pobj0[3];
      p02_car0_ft_DW.planner._pobj0[3].xEndValidate = 0.0F;
      p02_car0_ft_DW.planner._pobj0[3].grid = tmp;
      std::memset(&p02_car0_ft_DW.planner._pobj0[3].points[0], 0, 153U * sizeof
                  (real32_T));
      std::memset(&p02_car0_ft_DW.planner._pobj0[3].coefs[0], 0, 400U * sizeof
                  (real32_T));
      e_self = &p02_car0_ft_DW.planner._pobj0[4];
      p02_car0_ft_DW.planner._pobj0[4].xEndValidate = 0.0F;
      p02_car0_ft_DW.planner._pobj0[4].grid = tmp;
      std::memset(&p02_car0_ft_DW.planner._pobj0[4].points[0], 0, 153U * sizeof
                  (real32_T));
      std::memset(&p02_car0_ft_DW.planner._pobj0[4].coefs[0], 0, 400U * sizeof
                  (real32_T));
      f_self = &p02_car0_ft_DW.planner._pobj0[5];
      p02_car0_ft_DW.planner._pobj0[5].xEndValidate = 0.0F;
      p02_car0_ft_DW.planner._pobj0[5].grid = tmp;
      std::memset(&p02_car0_ft_DW.planner._pobj0[5].points[0], 0, 153U * sizeof
                  (real32_T));
      std::memset(&p02_car0_ft_DW.planner._pobj0[5].coefs[0], 0, 400U * sizeof
                  (real32_T));
      g_self = &p02_car0_ft_DW.planner._pobj0[6];
      p02_car0_ft_DW.planner._pobj0[6].xEndValidate = 0.0F;
      p02_car0_ft_DW.planner._pobj0[6].grid = tmp;
      std::memset(&p02_car0_ft_DW.planner._pobj0[6].points[0], 0, 153U * sizeof
                  (real32_T));
      std::memset(&p02_car0_ft_DW.planner._pobj0[6].coefs[0], 0, 400U * sizeof
                  (real32_T));
      h_self = &p02_car0_ft_DW.planner._pobj0[7];
      p02_car0_ft_DW.planner._pobj0[7].xEndValidate = 0.0F;
      p02_car0_ft_DW.planner._pobj0[7].grid = tmp;
      std::memset(&p02_car0_ft_DW.planner._pobj0[7].points[0], 0, 153U * sizeof
                  (real32_T));
      std::memset(&p02_car0_ft_DW.planner._pobj0[7].coefs[0], 0, 400U * sizeof
                  (real32_T));
      i_self = &p02_car0_ft_DW.planner._pobj0[8];
      p02_car0_ft_DW.planner._pobj0[8].xEndValidate = 0.0F;
      p02_car0_ft_DW.planner._pobj0[8].grid = tmp;
      std::memset(&p02_car0_ft_DW.planner._pobj0[8].points[0], 0, 153U * sizeof
                  (real32_T));
      std::memset(&p02_car0_ft_DW.planner._pobj0[8].coefs[0], 0, 400U * sizeof
                  (real32_T));
      p02_car0_ft_DW.planner.paths[0] = self;
      p02_car0_ft_DW.planner.paths[1] = b_self;
      p02_car0_ft_DW.planner.paths[2] = c_self;
      p02_car0_ft_DW.planner.paths[3] = d_self;
      p02_car0_ft_DW.planner.paths[4] = e_self;
      p02_car0_ft_DW.planner.paths[5] = f_self;
      p02_car0_ft_DW.planner.paths[6] = g_self;
      p02_car0_ft_DW.planner.paths[7] = h_self;
      p02_car0_ft_DW.planner.paths[8] = i_self;
      p02_car0_ft_DW.planner_not_empty = true;
    }

    p02_car0_ft_B.i = static_cast<int32_T>(p02_car0_ft_P.carid_Value_b + 1U);
    if (p02_car0_ft_P.carid_Value_b + 1U > 255U) {
      p02_car0_ft_B.i = 255;
    }

    p02_car0_ft_B.outputsext[p02_car0_ft_B.i - 1].v = p02_car0_ft_B.In1.vmax;
    p02_Poly5LaneChangePlanner_plan(&p02_car0_ft_DW.planner,
      p02_car0_ft_P.carid_Value_b, p02_car0_ft_B.outputsext, 2.0F * static_cast<
      real32_T>(p02_car0_ft_P.P_p_l), p02_car0_ft_B.points_b,
      p02_car0_ft_B.coefs, &p02_car0_ft_DW.Delay_DSTATE);
    std::memset(&p02_car0_ft_B.manpoints[0], 0, 600U * sizeof(real32_T));
    for (p02_car0_ft_B.i = 0; p02_car0_ft_B.i < 51; p02_car0_ft_B.i++) {
      p02_car0_ft_B.manpoints[3 * p02_car0_ft_B.i] = p02_car0_ft_B.points_b[3 *
        p02_car0_ft_B.i];
      p02_car0_ft_B.selfidx = 3 * p02_car0_ft_B.i + 1;
      p02_car0_ft_B.manpoints[p02_car0_ft_B.selfidx] =
        p02_car0_ft_B.points_b[p02_car0_ft_B.selfidx];
      p02_car0_ft_B.selfidx = 3 * p02_car0_ft_B.i + 2;
      p02_car0_ft_B.manpoints[p02_car0_ft_B.selfidx] =
        p02_car0_ft_B.points_b[p02_car0_ft_B.selfidx];
    }

    std::memset(&p02_car0_ft_B.mancoefs[0], 0, 1600U * sizeof(real32_T));
    for (p02_car0_ft_B.i = 0; p02_car0_ft_B.i < 100; p02_car0_ft_B.i++) {
      p02_car0_ft_B.mancoefs[p02_car0_ft_B.i] =
        p02_car0_ft_B.coefs[p02_car0_ft_B.i];
      p02_car0_ft_B.mancoefs[p02_car0_ft_B.i + 400] =
        p02_car0_ft_B.coefs[p02_car0_ft_B.i + 100];
      p02_car0_ft_B.mancoefs[p02_car0_ft_B.i + 800] =
        p02_car0_ft_B.coefs[p02_car0_ft_B.i + 200];
      p02_car0_ft_B.mancoefs[p02_car0_ft_B.i + 1200] =
        p02_car0_ft_B.coefs[p02_car0_ft_B.i + 300];
    }

    if ((p02_car0_ft_B.leadid == p02_car0_ft_P.ManeuverTypeLaneChange) ||
        (p02_car0_ft_B.leadid == p02_car0_ft_P.ManeuverTypeBreakupLaneChange)) {
      p02_car0_ft_B.a = p02_car0_ft_B.In1.vmax;
      p02_car0_ft_B.b_a = p02_car0_ft_B.In1.xref;
      p02_car0_ft_B.rtb_maneuver_breakslen = 51U;
      std::memset(&p02_car0_ft_B.rtb_maneuver_segments[0], 0, 200U * sizeof
                  (uint32_T));
      p02_car0_ft_B.onLeftLane = true;
    } else {
      p02_car0_ft_B.a = p02_car0_ft_B.In1.vmax;
      p02_car0_ft_B.b_a = p02_car0_ft_B.In1.xref;
      p02_car0_ft_B.rtb_maneuver_breakslen = p02_car0_ft_P.P_w_breakslen;
      for (p02_car0_ft_B.i = 0; p02_car0_ft_B.i < 600; p02_car0_ft_B.i++) {
        p02_car0_ft_B.manpoints[p02_car0_ft_B.i] = static_cast<real32_T>
          (p02_car0_ft_P.P_w_points[p02_car0_ft_B.i]);
      }

      for (p02_car0_ft_B.i = 0; p02_car0_ft_B.i < 1600; p02_car0_ft_B.i++) {
        p02_car0_ft_B.mancoefs[p02_car0_ft_B.i] = static_cast<real32_T>
          (p02_car0_ft_P.P_w_coefs[p02_car0_ft_B.i]);
      }

      std::memcpy(&p02_car0_ft_B.rtb_maneuver_segments[0],
                  &p02_car0_ft_P.P_w_segments[0], 200U * sizeof(uint32_T));
      p02_car0_ft_B.onLeftLane = p02_car0_ft_B.In1.periodic;
    }

    // End of MATLAB Function: '<S7>/Local Planner'
    // End of Outputs for SubSystem: '<S6>/Local Planner'

    // Outputs for Atomic SubSystem: '<S11>/mbrt_checkpoint'
    // S-Function (mbrt_gettime_ext): '<S20>/mbrt_gettime_ext' incorporates:
    //   Constant: '<S20>/Constant'

    // S-Function Block: <S20>/mbrt_gettime_ext
    {
      const uint64_T seqctr = p02_car0_ft_B.ctr_d;
      const uint64_T cpId = p02_car0_ft_P.P_C1.p01.cp2;
      const uint32_T uint32ArrayElem0 = p02_car0_ft_B.y[0];
      const uint32_T uint32ArrayElem1 = p02_car0_ft_B.y[1];
      const uint32_T uint32ArrayElem2 = p02_car0_ft_B.y[2];
      const uint32_T uint32ArrayElem3 = p02_car0_ft_B.y[3];
      const uint32_T uint32ArrayElem4 = p02_car0_ft_B.y[4];
      const uint32_T uint32ArrayElem5 = p02_car0_ft_B.y[5];
      const uint32_T uint32ArrayElem6 = p02_car0_ft_B.y[6];
      const uint32_T uint32ArrayElem7 = p02_car0_ft_B.y[7];
      uint32_T uint32Array[UINT32_ARRAY_LEN] = { uint32ArrayElem0,
        uint32ArrayElem1, uint32ArrayElem2, uint32ArrayElem3, uint32ArrayElem4,
        uint32ArrayElem5, uint32ArrayElem6, uint32ArrayElem7 };

      struct timespec ts;
      clock_gettime(CLOCK_MONOTONIC, &ts);
      p02_car0_ft_B.mbrt_gettime_ext[0] = (int32_T)ts.tv_sec;
      p02_car0_ft_B.mbrt_gettime_ext[1] = (int32_T)ts.tv_nsec;
      tracepoint(mbsafe, cp, seqctr, cpId, uint32Array);
    }

    // End of Outputs for SubSystem: '<S11>/mbrt_checkpoint'

    // BusAssignment: '<S27>/Bus Assignment' incorporates:
    //   Bias: '<S16>/Bias'
    //   BusCreator: '<S17>/Bus Creator1'
    //   Constant: '<S33>/Constant'
    //   DataTypeConversion: '<S27>/Data Type Conversion4'
    //
    p02_car0_ft_B.BusAssignment_e = p02_car0_ft_P.Constant_Value_i;

    // Outputs for Atomic SubSystem: '<S10>/mbrt_checkpoint'
    p02_car0_ft_B.BusAssignment_e.seqctr = p02_car0_ft_B.ctr;
    p02_car0_ft_B.BusAssignment_e.time.sec = p02_car0_ft_B.mbrt_gettime_ext_j[0];
    p02_car0_ft_B.BusAssignment_e.time.nanosec = static_cast<uint32_T>
      (p02_car0_ft_B.mbrt_gettime_ext_j[1]);

    // End of Outputs for SubSystem: '<S10>/mbrt_checkpoint'

    // BusAssignment: '<S28>/Bus Assignment' incorporates:
    //   Bias: '<S19>/Bias'
    //   BusCreator: '<S20>/Bus Creator1'
    //   Constant: '<S34>/Constant'
    //   DataTypeConversion: '<S28>/Data Type Conversion4'
    //
    p02_car0_ft_B.BusAssignment_f = p02_car0_ft_P.Constant_Value_p;

    // Outputs for Atomic SubSystem: '<S11>/mbrt_checkpoint'
    p02_car0_ft_B.BusAssignment_f.seqctr = p02_car0_ft_B.ctr_d;
    p02_car0_ft_B.BusAssignment_f.time.sec = p02_car0_ft_B.mbrt_gettime_ext[0];
    p02_car0_ft_B.BusAssignment_f.time.nanosec = static_cast<uint32_T>
      (p02_car0_ft_B.mbrt_gettime_ext[1]);

    // End of Outputs for SubSystem: '<S11>/mbrt_checkpoint'

    // BusAssignment: '<S29>/Bus Assignment' incorporates:
    //   BusCreator: '<S9>/Bus Creator'
    //   Concatenate: '<S9>/Vector Concatenate'
    //   Constant: '<S35>/Constant'
    //   Constant: '<S9>/Constant'
    //   DataTypeConversion: '<S29>/Data Type Conversion4'

    p02_car0_ft_B.BusAssignment_c = p02_car0_ft_P.Constant_Value_d;
    p02_car0_ft_B.BusAssignment_c.seqctr = p02_car0_ft_P.P_cp.seqctr;
    p02_car0_ft_B.BusAssignment_c.time.sec = p02_car0_ft_P.P_cp.time.sec;
    p02_car0_ft_B.BusAssignment_c.time.nanosec = static_cast<uint32_T>
      (p02_car0_ft_P.P_cp.time.nsec);

    // BusAssignment: '<S30>/Bus Assignment' incorporates:
    //   BusAssignment: '<S29>/Bus Assignment'
    //   BusCreator: '<S9>/Bus Creator'
    //   Concatenate: '<S9>/Vector Concatenate'
    //   Constant: '<S36>/Constant'
    //   Constant: '<S9>/Constant'
    //   DataTypeConversion: '<S29>/Data Type Conversion4'

    p02_car0_ft_B.BusAssignment_g = p02_car0_ft_P.Constant_Value_j;
    p02_car0_ft_B.BusAssignment_g.seqctr = p02_car0_ft_P.P_cp.seqctr;
    p02_car0_ft_B.BusAssignment_g.time.sec = p02_car0_ft_P.P_cp.time.sec;
    p02_car0_ft_B.BusAssignment_g.time.nanosec = static_cast<uint32_T>
      (p02_car0_ft_P.P_cp.time.nsec);

    // BusAssignment: '<S31>/Bus Assignment' incorporates:
    //   BusAssignment: '<S29>/Bus Assignment'
    //   BusCreator: '<S9>/Bus Creator'
    //   Concatenate: '<S9>/Vector Concatenate'
    //   Constant: '<S37>/Constant'
    //   Constant: '<S9>/Constant'
    //   DataTypeConversion: '<S29>/Data Type Conversion4'

    p02_car0_ft_B.BusAssignment_g1 = p02_car0_ft_P.Constant_Value_b;
    p02_car0_ft_B.BusAssignment_g1.seqctr = p02_car0_ft_P.P_cp.seqctr;
    p02_car0_ft_B.BusAssignment_g1.time.sec = p02_car0_ft_P.P_cp.time.sec;
    p02_car0_ft_B.BusAssignment_g1.time.nanosec = static_cast<uint32_T>
      (p02_car0_ft_P.P_cp.time.nsec);

    // BusAssignment: '<S32>/Bus Assignment' incorporates:
    //   BusAssignment: '<S29>/Bus Assignment'
    //   BusCreator: '<S9>/Bus Creator'
    //   Concatenate: '<S9>/Vector Concatenate'
    //   Constant: '<S38>/Constant'
    //   Constant: '<S9>/Constant'
    //   DataTypeConversion: '<S29>/Data Type Conversion4'

    p02_car0_ft_B.BusAssignment_g1h = p02_car0_ft_P.Constant_Value_n;
    p02_car0_ft_B.BusAssignment_g1h.seqctr = p02_car0_ft_P.P_cp.seqctr;
    p02_car0_ft_B.BusAssignment_g1h.time.sec = p02_car0_ft_P.P_cp.time.sec;
    p02_car0_ft_B.BusAssignment_g1h.time.nanosec = static_cast<uint32_T>
      (p02_car0_ft_P.P_cp.time.nsec);

    // BusAssignment: '<S25>/Bus Assignment2' incorporates:
    //   BusAssignment: '<S27>/Bus Assignment'
    //   BusAssignment: '<S28>/Bus Assignment'
    //   BusAssignment: '<S29>/Bus Assignment'
    //   BusAssignment: '<S30>/Bus Assignment'
    //   BusAssignment: '<S31>/Bus Assignment'
    //   BusAssignment: '<S32>/Bus Assignment'
    //   Concatenate: '<S25>/Vector Concatenate'
    //   Constant: '<S25>/Constant'
    //   Constant: '<S25>/Constant1'
    //   Constant: '<S26>/Constant'

    p02_car0_ft_B.BusAssignment2 = p02_car0_ft_P.Constant_Value_m;
    p02_car0_ft_B.BusAssignment2.cpseq[0] = p02_car0_ft_B.BusAssignment_e;
    p02_car0_ft_B.BusAssignment2.cpseq[1] = p02_car0_ft_B.BusAssignment_f;
    p02_car0_ft_B.BusAssignment2.cpseq[2] = p02_car0_ft_B.BusAssignment_c;
    p02_car0_ft_B.BusAssignment2.cpseq[3] = p02_car0_ft_B.BusAssignment_g;
    p02_car0_ft_B.BusAssignment2.cpseq[4] = p02_car0_ft_B.BusAssignment_g1;
    p02_car0_ft_B.BusAssignment2.cpseq[5] = p02_car0_ft_B.BusAssignment_g1h;
    p02_car0_ft_B.BusAssignment2.cpseq_SL_Info.CurrentLength =
      p02_car0_ft_ConstB.Width;
    p02_car0_ft_B.BusAssignment2.cur_cpid = p02_car0_ft_P.Constant1_Value;
    p02_car0_ft_B.BusAssignment2.health = p02_car0_ft_P.Constant_Value_dj;

    // BusAssignment: '<S21>/Bus Assignment' incorporates:
    //   Constant: '<S21>/carid'
    //   Constant: '<S22>/Constant'
    //   MATLAB Function: '<S21>/MATLAB Function1'
    //   SignalConversion generated from: '<S20>/signalIn'

    p02_car0_ft_B.BusAssignment = p02_car0_ft_P.Constant_Value;
    p02_car0_ft_B.BusAssignment.carid = p02_car0_ft_P.carid_Value;
    for (p02_car0_ft_B.i = 0; p02_car0_ft_B.i < 200; p02_car0_ft_B.i++) {
      // Outputs for Atomic SubSystem: '<S11>/mbrt_checkpoint'
      p02_car0_ft_B.BusAssignment.breaks[p02_car0_ft_B.i] =
        p02_car0_ft_B.manpoints[3 * p02_car0_ft_B.i];
      p02_car0_ft_B.BusAssignment.s1[p02_car0_ft_B.i] = p02_car0_ft_B.manpoints
        [3 * p02_car0_ft_B.i + 1];
      p02_car0_ft_B.BusAssignment.s2[p02_car0_ft_B.i] = p02_car0_ft_B.manpoints
        [3 * p02_car0_ft_B.i + 2];

      // End of Outputs for SubSystem: '<S11>/mbrt_checkpoint'
      p02_car0_ft_B.selfidx = p02_car0_ft_B.i << 1;
      p02_car0_ft_B.mancoefs_tmp = p02_car0_ft_B.i << 2;

      // Outputs for Atomic SubSystem: '<S11>/mbrt_checkpoint'
      p02_car0_ft_B.mancoefs_m[p02_car0_ft_B.mancoefs_tmp] =
        p02_car0_ft_B.mancoefs[p02_car0_ft_B.selfidx];
      p02_car0_ft_B.mancoefs_m[p02_car0_ft_B.mancoefs_tmp + 1] =
        p02_car0_ft_B.mancoefs[p02_car0_ft_B.selfidx + 400];
      p02_car0_ft_B.mancoefs_m[p02_car0_ft_B.mancoefs_tmp + 2] =
        p02_car0_ft_B.mancoefs[p02_car0_ft_B.selfidx + 800];
      p02_car0_ft_B.mancoefs_m[p02_car0_ft_B.mancoefs_tmp + 3] =
        p02_car0_ft_B.mancoefs[p02_car0_ft_B.selfidx + 1200];

      // End of Outputs for SubSystem: '<S11>/mbrt_checkpoint'
    }

    std::memcpy(&p02_car0_ft_B.BusAssignment.spline_coefs1[0],
                &p02_car0_ft_B.mancoefs_m[0], 800U * sizeof(real32_T));

    // MATLAB Function: '<S21>/MATLAB Function1' incorporates:
    //   SignalConversion generated from: '<S20>/signalIn'

    for (p02_car0_ft_B.i = 0; p02_car0_ft_B.i < 200; p02_car0_ft_B.i++) {
      p02_car0_ft_B.selfidx = p02_car0_ft_B.i << 1;
      p02_car0_ft_B.mancoefs_tmp = p02_car0_ft_B.i << 2;

      // Outputs for Atomic SubSystem: '<S11>/mbrt_checkpoint'
      p02_car0_ft_B.mancoefs_m[p02_car0_ft_B.mancoefs_tmp] =
        p02_car0_ft_B.mancoefs[p02_car0_ft_B.selfidx + 1];
      p02_car0_ft_B.mancoefs_m[p02_car0_ft_B.mancoefs_tmp + 1] =
        p02_car0_ft_B.mancoefs[p02_car0_ft_B.selfidx + 401];
      p02_car0_ft_B.mancoefs_m[p02_car0_ft_B.mancoefs_tmp + 2] =
        p02_car0_ft_B.mancoefs[p02_car0_ft_B.selfidx + 801];
      p02_car0_ft_B.mancoefs_m[p02_car0_ft_B.mancoefs_tmp + 3] =
        p02_car0_ft_B.mancoefs[p02_car0_ft_B.selfidx + 1201];

      // End of Outputs for SubSystem: '<S11>/mbrt_checkpoint'
    }

    // BusAssignment: '<S21>/Bus Assignment' incorporates:
    //   BusAssignment: '<S25>/Bus Assignment2'
    //   Constant: '<S21>/Constant'
    //   Constant: '<S21>/Constant1'
    //   MATLAB Function: '<S21>/MATLAB Function1'
    //   SignalConversion generated from: '<S20>/signalIn'

    std::memcpy(&p02_car0_ft_B.BusAssignment.spline_coefs2[0],
                &p02_car0_ft_B.mancoefs_m[0], 800U * sizeof(real32_T));

    // Outputs for Atomic SubSystem: '<S11>/mbrt_checkpoint'
    std::memcpy(&p02_car0_ft_B.BusAssignment.segments[0],
                &p02_car0_ft_B.rtb_maneuver_segments[0], 200U * sizeof(uint32_T));
    p02_car0_ft_B.BusAssignment.periodic = p02_car0_ft_B.onLeftLane;
    p02_car0_ft_B.BusAssignment.vmax = p02_car0_ft_B.a;
    p02_car0_ft_B.BusAssignment.type = p02_car0_ft_B.leadid;
    p02_car0_ft_B.BusAssignment.xref = p02_car0_ft_B.b_a;
    p02_car0_ft_B.BusAssignment.lapcount = 0U;
    p02_car0_ft_B.BusAssignment.breaks_SL_Info.CurrentLength =
      p02_car0_ft_B.rtb_maneuver_breakslen;

    // End of Outputs for SubSystem: '<S11>/mbrt_checkpoint'
    p02_car0_ft_B.BusAssignment.cpseq = p02_car0_ft_B.BusAssignment2;
    p02_car0_ft_B.BusAssignment.s1_SL_Info.CurrentLength =
      p02_car0_ft_P.Constant_Value_e;
    p02_car0_ft_B.BusAssignment.segments_SL_Info.CurrentLength =
      p02_car0_ft_P.Constant_Value_e;
    p02_car0_ft_B.BusAssignment.s2_SL_Info.CurrentLength =
      p02_car0_ft_P.Constant_Value_e;
    p02_car0_ft_B.BusAssignment.spline_coefs1_SL_Info.CurrentLength =
      p02_car0_ft_P.Constant1_Value_i;
    p02_car0_ft_B.BusAssignment.spline_coefs2_SL_Info.CurrentLength =
      p02_car0_ft_P.Constant1_Value_i;

    // MATLABSystem: '<S24>/SinkBlock' incorporates:
    //   BusAssignment: '<S21>/Bus Assignment'

    Pub_p02_car0_ft_235_11193.publish(&p02_car0_ft_B.BusAssignment);

    // Update for UnitDelay: '<S16>/Unit Delay' incorporates:
    //   Bias: '<S16>/Bias'

    p02_car0_ft_DW.UnitDelay_DSTATE = p02_car0_ft_B.ctr;

    // Update for UnitDelay: '<S19>/Unit Delay' incorporates:
    //   Bias: '<S19>/Bias'

    p02_car0_ft_DW.UnitDelay_DSTATE_j = p02_car0_ft_B.ctr_d;
  }

  // End of Outputs for SubSystem: '<S5>/triggered poly planner with message creation' 
}

// Model initialize function
void p02_car0_ft::initialize()
{
  // Registration code

  // initialize non-finites
  rt_InitInfAndNaN(sizeof(real_T));

  // SystemInitialize for Enabled SubSystem: '<S42>/Enabled Subsystem'
  // SystemInitialize for SignalConversion generated from: '<S43>/In1' incorporates:
  //   Outport: '<S43>/Out1'

  p02_car0_ft_B.In1_h = p02_car0_ft_P.Out1_Y0_a;

  // End of SystemInitialize for SubSystem: '<S42>/Enabled Subsystem'

  // SystemInitialize for Enabled SubSystem: '<S44>/Enabled Subsystem'
  // SystemInitialize for SignalConversion generated from: '<S45>/In1' incorporates:
  //   Outport: '<S45>/Out1'

  p02_car0_ft_B.In1 = p02_car0_ft_P.Out1_Y0;

  // End of SystemInitialize for SubSystem: '<S44>/Enabled Subsystem'

  // SystemInitialize for Enabled SubSystem: '<S5>/triggered poly planner with message creation' 
  // InitializeConditions for UnitDelay: '<S16>/Unit Delay'
  p02_car0_ft_DW.UnitDelay_DSTATE = p02_car0_ft_P.UnitDelay_InitialCondition;

  // InitializeConditions for UnitDelay: '<S19>/Unit Delay'
  p02_car0_ft_DW.UnitDelay_DSTATE_j = p02_car0_ft_P.UnitDelay_InitialCondition_o;

  // InitializeConditions for Delay: '<S6>/Delay'
  p02_car0_ft_DW.Delay_DSTATE = p02_car0_ft_P.Delay_InitialCondition;

  // Chart: '<S6>/Maneuver FSM'
  p02_car0_ft_DW.is_c9_p02_car0_ft = p02_car0_ft_IN_PathFollow;

  // End of SystemInitialize for SubSystem: '<S5>/triggered poly planner with message creation' 
  emxInitStruct_Mbc_Poly5LaneChan(&p02_car0_ft_DW.planner);

  // SystemInitialize for Enabled SubSystem: '<S5>/triggered poly planner with message creation' 
  // Start for MATLABSystem: '<S24>/SinkBlock'
  p02_car0_ft_DW.obj.isInitialized = 0;
  p02_car0_ft_DW.obj.matlabCodegenIsDeleted = false;
  p02_car0_ft_SystemCore_setup(&p02_car0_ft_DW.obj);

  // End of SystemInitialize for SubSystem: '<S5>/triggered poly planner with message creation' 

  // Start for MATLABSystem: '<S42>/SourceBlock'
  p02_car0_ft_DW.obj_o.isInitialized = 0;
  p02_car0_ft_DW.obj_o.matlabCodegenIsDeleted = false;
  p02_car0_ft_SystemCore_setup_l(&p02_car0_ft_DW.obj_o);

  // Start for MATLABSystem: '<S44>/SourceBlock'
  p02_car0_ft_DW.obj_e.isInitialized = 0;
  p02_car0_ft_DW.obj_e.matlabCodegenIsDeleted = false;
  p02_car0_ft_SystemCore_setup_l2(&p02_car0_ft_DW.obj_e);
}

// Model terminate function
void p02_car0_ft::terminate()
{
  // Terminate for MATLABSystem: '<S42>/SourceBlock'
  if (!p02_car0_ft_DW.obj_o.matlabCodegenIsDeleted) {
    p02_car0_ft_DW.obj_o.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S42>/SourceBlock'

  // Terminate for MATLABSystem: '<S44>/SourceBlock'
  if (!p02_car0_ft_DW.obj_e.matlabCodegenIsDeleted) {
    p02_car0_ft_DW.obj_e.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S44>/SourceBlock'
  emxFreeStruct_Mbc_Poly5LaneChan(&p02_car0_ft_DW.planner);

  // Terminate for Enabled SubSystem: '<S5>/triggered poly planner with message creation' 
  // Terminate for MATLABSystem: '<S24>/SinkBlock'
  if (!p02_car0_ft_DW.obj.matlabCodegenIsDeleted) {
    p02_car0_ft_DW.obj.matlabCodegenIsDeleted = true;
  }

  // End of Terminate for MATLABSystem: '<S24>/SinkBlock'
  // End of Terminate for SubSystem: '<S5>/triggered poly planner with message creation' 
}

// Constructor
p02_car0_ft::p02_car0_ft() :
  p02_car0_ft_Y(),
  p02_car0_ft_B(),
  p02_car0_ft_DW(),
  p02_car0_ft_M()
{
  // Currently there is no constructor body generated.
}

// Destructor
// Currently there is no destructor body generated.
p02_car0_ft::~p02_car0_ft() = default;

// Real-Time Model get method
RT_MODEL_p02_car0_ft_T * p02_car0_ft::getRTM()
{
  return (&p02_car0_ft_M);
}

//
// File trailer for generated code.
//
// [EOF]
//
