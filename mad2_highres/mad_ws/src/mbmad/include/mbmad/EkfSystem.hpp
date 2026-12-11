/**
  * @brief C++ class EkfSystem for Extended Kalman Filter observer model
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

namespace mbmad {

using namespace boost::numeric::ublas;

class EkfSystem
{
  public:
    EkfSystem()
    {
    }

    virtual void f(const double h, const vector<double>& xm, const vector<double>& u, vector<double>& x) = 0;
    virtual void h(const vector<double>& x, const vector<double>& u, vector<double>& y) = 0;
    virtual void jacobianF(const double h, const vector<double>& x, const vector<double>& u,
                           matrix<double>& F) = 0;
    virtual void jacobianB(const double h, const vector<double>& x, const vector<double>& u,
                           matrix<double>& B) = 0;
    virtual void jacobianH(const vector<double>& x, const vector<double>& u, matrix<double>& H) = 0;

    virtual void yerr(const vector<double>& y, const vector<double>& yh, vector<double>& e)
    {
      e = y - yh;
    }

    virtual inline matrix<double>& getQu() = 0;
    virtual inline matrix<double>& getR() = 0;
    virtual inline vector<double>& getx0() = 0;
    virtual inline matrix<double>& getP0() = 0;
};

}
