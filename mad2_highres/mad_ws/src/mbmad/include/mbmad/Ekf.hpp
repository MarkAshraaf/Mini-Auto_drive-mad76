/**
  * @brief C++ template class Ekf for Extended Kalman Filter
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

#include <boost/numeric/ublas/vector.hpp>
#include <boost/numeric/ublas/matrix.hpp>
#include <boost/numeric/ublas/lu.hpp>
#include <boost/numeric/ublas/io.hpp>
#include "mdmad/EkfSystem.hpp"

namespace mbmad {

using namespace boost::numeric::ublas;

template <std::size_t XSIZE, std::size_t USIZE, std::size_t YSIZE, typename system_t>
class Ekf
{
public:
  Ekf(const double h)
    : h(h)
  {
    xh = sys.getx0();
    Ph = sys.getP0();
  }

  void reset(const vector<double>& x0, const matrix<double>& P0)
  {
    xh = x0;
    Ph = P0;
  }

  bool step(const vector<double>& u, const vector<double>& y, const bool yvalid)
  {
    const matrix<double>& Qu = sys.getQu();
    const matrix<double>& R = sys.getR();
    static matrix<double> F { XSIZE, XSIZE };
    static matrix<double> B { XSIZE, USIZE };
    static matrix<double> H { YSIZE, XSIZE };
    static matrix<double> K { XSIZE, YSIZE };
    const identity_matrix<double> eye { XSIZE, XSIZE };
    static vector<double> e { YSIZE };
    bool success = true;

    // time delay
    xhm = xh;
    Phm = Ph;

    // prediction step
    sys.f(h, xhm, u, xh);
    sys.jacobianF(h, xh, u, F);
    sys.jacobianB(h, xh, u, B);
    sys.h(xh, u, yh);
    sys.jacobianH(xh, u, H);
    Ph = prod(F, matrix<double>(prod(Phm, trans(F)))) +
        prod(B, matrix<double>(prod(Qu, trans(B))));

    // correction step
    if (yvalid) {
      const matrix<double> M1 = prod(H, matrix<double>(prod(Ph, trans(H)))) + R;
      matrix<double> M1inv (M1.size1(), M1.size2());
      success = invertMatrix(M1, M1inv);
      if (success) {
        K = prod(Ph, matrix<double>(prod(trans(H), M1inv)));
        sys.yerr(y, yh, e);
        xh += prod(K, e);
        const matrix<double> M2 = eye - prod(K, H);
        Ph = prod(M2, matrix<double>(prod(Ph, trans(M2)))) + prod(K, matrix<double>(prod(R, trans(K))));
        sys.h(xh, u, yh);
      }
    }

//    std::cout << xh << std::endl;
//    std::cout << Ph << std::endl;

    return success;
  }

  inline vector<double>& getXh()
  {
    return xh;
  }

  inline vector<double>& getYh()
  {
    return yh;
  }


private:
  double h = 0.0F;
  vector<double> xh { XSIZE };
  vector<double> xhm { XSIZE };
  vector<double> yh { YSIZE };
  matrix<double> Ph { XSIZE, XSIZE };
  matrix<double> Phm { XSIZE, XSIZE };
  system_t sys;

  /**
   * inverts matrix: from https://savingyoutime.wordpress.com/2009/09/21/c-matrix-inversion-boostublas/
   */
  bool invertMatrix(const matrix<double>& input, matrix<double>& inverse)
  {
    typedef permutation_matrix<std::size_t> pmatrix;

    // create a working copy of the input
    matrix<double> A(input);

    // create a permutation matrix for the LU-factorization
    pmatrix pm(A.size1());

    // perform LU-factorization
    int res = lu_factorize(A, pm);
    if (res != 0) {
      return false;
    }

    // create identity matrix of "inverse"
    inverse.assign(identity_matrix<double> (A.size1()));

    // backsubstitute to get the inverse
    lu_substitute(A, pm, inverse);

    return true;
  }
};

}