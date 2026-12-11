#pragma once

#include <iostream>
#include <cmath>
#include <array>
#include "mbmad/Vector.hpp"

namespace mbmad {
class Poly5TrajPlanner {
private:
  static const int nsteps {20};
  std::array<std::array<float, 6>, 2> c{ {{{0.0F}}} };
  std::array<std::array<float, 5>, 2> cd{ {{{0.0F}}} };
  std::array<std::array<float, 4>, 2> cdd{ {{{0.0F}}} };
  float m_xe{ 0.0F };
  float m_te{ 0.0F};
  float m_vref{ 0.0F };

private:
  void planPolys(const std::array<float, 2>& s0, const std::array<float, 2>& sd0, const std::array<float, 2>& sdd0,
    const std::array<float, 2>& se, const std::array<float, 2>& sde, const std::array<float, 2>& sdde) {
    if (m_te == 0.0F) {
      m_te = 1.0F;
    }

    this->c.at(0).at(0) = -(12.0F * s0.at(0) - 12.0F * se.at(0) + 6.0F * sd0.at(0) * m_te + 6.0F * sde.at(0) * m_te
      + sdd0.at(0) * m_te * m_te - sdde.at(0) * m_te * m_te) / (2.0F * powf(m_te, 5.0F));
    this->c.at(0).at(1) =(30.0F * s0.at(0) - 30.0F * se.at(0) + 16.0F * sd0.at(0) * m_te + 14.0F * sde.at(0) * m_te
      + 3.0F * sdd0.at(0) * m_te * m_te - 2.0F * sdde.at(0) * m_te * m_te) / (2.0F * powf(m_te, 4.0F));
    this->c.at(0).at(2) = -(20.0F * s0.at(0) - 20.0F * se.at(0) + 12.0F * sd0.at(0) * m_te + 8.0F * sde.at(0) * m_te
      + 3.0F * sdd0.at(0) * m_te * m_te -  sdde.at(0) * m_te * m_te) / (2 * powf(m_te, 3.0F));
    this->c.at(0).at(3) = sdd0.at(0) / 2;
    this->c.at(0).at(4) = sd0.at(0);
    this->c.at(0).at(5) = s0.at(0);

    this->c.at(1).at(0) = -(12.0F * s0.at(1) - 12.0F * se.at(1) + 6.0F * sd0.at(1) * m_te + 6.0F * sde.at(1) * m_te
      + sdd0.at(1) * m_te * m_te - sdde.at(1) * m_te * m_te) / (2.0F * powf(m_te, 5.0F));
    this->c.at(1).at(1) = (30.0F * s0.at(1) - 30.0F * se.at(1) + 16.0F * sd0.at(1) * m_te + 14.0F * sde.at(1) * m_te
      + 3.0F * sdd0.at(1) * m_te * m_te - 2.0F * sdde.at(1) * m_te * m_te) / (2.0F * powf(m_te, 4.0F));
    this->c.at(1).at(2) = -(20.0F * s0.at(1) - 20.0F * se.at(1) + 12.0F * sd0.at(1) * m_te + 8.0F * sde.at(1) * m_te
      + 3.0F * sdd0.at(1) * m_te * m_te - sdde.at(1) * m_te * m_te) / (2.0F * powf(m_te, 3.0F));
    this->c.at(1).at(3) = sdd0.at(1) / 2.0F;
    this->c.at(1).at(4) = sd0.at(1);
    this->c.at(1).at(5) = s0.at(1);

    myPolyder(c);
    myPolyder(cd);
  }

private:
  void teEstimate(const Vector<float>& se, const Vector<float>& s0) {
    this->m_te = s0.dist(se) / this->m_vref;
  }

  //derivate function
  void myPolyder(const std::array<std::array<float, 6>,2>& c) {
    for (unsigned int i = 0; i < c.size(); ++i) {
      for (unsigned int idx = 0, order = 5; idx < c.at(0).size()-1; ++idx, --order) {
        this->cd.at(i).at(idx) = order * c.at(i).at(idx);
      }
    }
  }
  //derivate function overloading
  void myPolyder(const std::array<std::array<float, 5>, 2>& cd) {
    for (unsigned int i = 0; i < cd.size(); ++i) {
      for (unsigned int idx = 0, order = 4; idx < cd.at(0).size() - 1; ++idx, --order) {
        this->cdd.at(i).at(idx) = order * cd.at(i).at(idx);
      }
    }
  }
  //linspace with nsteps
  /*
  std::array<float, nsteps> myLinspace(const float t0, const float te) {
    std::array<float, nsteps> arr{ {0.0F} };
    //if (t0 > te || nsteps < 2) {
      //return;
    //}
    float delta = (te - t0) / (nsteps - 1);
    for (size_t idx = 0; idx < nsteps; ++idx) {
      arr.at(idx) = t0 + delta * idx;
    }
    return arr;
  }
*/
  void myLinspace(const float t0, const float te, std::array<float, nsteps>& arr)
  {
    float delta = (te - t0) / (nsteps - 1);
    for (size_t idx = 0; idx < nsteps; ++idx) {
      arr.at(idx) = t0 + delta * idx;
    }
  }

  std::array<float, nsteps> vPolyval(const std::array<float, nsteps>& t) {
    std::array<float, nsteps> v1 = { {0.0F} };
    for (size_t idx = 0; idx < nsteps; ++idx) {
      v1.at(idx) = cd.at(0).at(0)*powf(t.at(idx), 4.0F) + cd.at(0).at(1) * powf(t.at(idx), 3.0F)
        + cd.at(0).at(2) * powf(t.at(idx), 2.0F) + cd.at(0).at(3) * t.at(idx)+ cd.at(0).at(4);
    }
    std::array<float, nsteps> v2 = { {0.0F} };
    for (size_t idx = 0; idx < nsteps; ++idx) {
      v2.at(idx) = cd.at(1).at(0) * powf(t.at(idx), 4.0F) + cd.at(1).at(1) * powf(t.at(idx), 3.0F)
        + cd.at(1).at(2) * powf(t.at(idx), 2.0F) + cd.at(1).at(3) * t.at(idx) + cd.at(1).at(4);
    }
    std::array<float, nsteps> v = { {0.0F} };
    for (size_t idx = 0; idx < nsteps; ++idx) {
      v.at(idx) = sqrtf(v1.at(idx) * v1.at(idx) + v2.at(idx) * v2.at(idx));
    }
    return v;
  }

  std::array<float, 2> sPolyval(const float& t) {
    std::array<float, 2> s = { {0.0F} };
    for (unsigned int idx = 0; idx < s.size(); ++idx) {
      s.at(idx) = c.at(idx).at(0) * powf(t, 5.0F) + c.at(idx).at(1) * powf(t, 4.0F)
        + c.at(idx).at(2) * powf(t, 3.0F) + c.at(idx).at(3) * powf(t, 2.0F) + c.at(idx).at(4)*t+ c.at(idx).at(5);
    }
    return s;
  }


  void myTrapz(const std::array<float, nsteps>& v, const std::array<float, nsteps>& t) {
    float xe{ 0.0F };
    for (size_t idx = 0; idx < nsteps-1;++idx) {
      xe += (v.at(idx)+ v.at(idx+1))*(t.at(idx+1)- t.at(idx))/2;
    }
    m_xe = xe;
  }

public:
  float plan(const std::array<float,2>& s0, const std::array<float, 2>& sd0, const std::array<float, 2>& sdd0,
    const std::array<float, 2>& se, const std::array<float, 2>& sde, const std::array<float, 2>& sdde, const float vref) {
    m_vref = vref;
    teEstimate(se, s0);
    planPolys(s0, sd0, sdd0, se, sde, sdde);
    //std::array<float, nsteps> t = myLinspace(0.0F, m_te);
    std::array<float, nsteps> t;
    std::array<float, nsteps> t1;
    myLinspace(0.0F,m_te,t);
    std::array<float, nsteps> v = vPolyval(t);
    myTrapz(v, t);
    m_te = m_xe / m_vref;
    planPolys(s0, sd0, sdd0, se, sde, sdde);
    //std::array<float, nsteps> t1 = myLinspace(0.0F, m_te);
    myLinspace(0.0F,m_te,t1);
    std::array<float, nsteps> v1 = vPolyval(t1);
    myTrapz(v1, t1);
    //print
    /*
    std::cout<<"s0: "<<s0.at(0)<<" "<<s0.at(1)<<std::endl;
    std::cout<<"sd0: "<<sd0.at(0)<<" "<<sd0.at(1)<<std::endl;
    std::cout<<"sdd0: "<<sdd0.at(0)<<" "<<sdd0.at(1)<<std::endl;
    std::cout<<"se: "<<se.at(0)<<" "<<se.at(1)<<std::endl;
    std::cout<<"sde: "<<sde.at(0)<<" "<<sde.at(1)<<std::endl;
    std::cout<<"sdde: "<<sdde.at(0)<<" "<<sdde.at(1)<<std::endl;
    std::cout << "-----------------t1-------------" << std::endl;
    for (unsigned int i = 0; i < t1.size(); ++i) {
      std::cout << t1.at(i) << " ";
    }
    std::cout << std::endl;

    std::cout << "-----------------v1-------------" << std::endl;
    for (unsigned int i = 0; i < v1.size(); ++i) {
      std::cout << v1.at(i) << " ";
    }
    std::cout <<  std::endl;
    std::cout <<"xe="<<m_xe<< std::endl;
    */
    return m_xe;
  }
  std::array<float, 2> val(const float& x) {
    return sPolyval(x / m_vref);
  }
/*
  void printC() {
//    std::cout << std::endl<< "-----------------c-------------" << std::endl;
//    for (unsigned int i = 0; i < this->c.size(); i++) {
//      for (unsigned int j = 0; j < this->c.at(0).size(); j++) {
//        std::cout << c[i][j] << " ";
//      }
//      std::cout << std::endl;
//    }
//    std::cout << "te=" << m_te << std::endl;
//    std::cout << "-----------------cd-------------" << std::endl;
//    for (unsigned int i = 0; i < this->cd.size(); i++) {
//      for (unsigned int j = 0; j < this->cd.at(0).size(); j++) {
//        std::cout << cd[i][j] << " ";
//      }
//      std::cout << std::endl;
//    }
//    std::cout << "-----------------cdd-------------" << std::endl;
//    for (unsigned int i = 0; i < this->cdd.size(); i++) {
//      for (unsigned int j = 0; j < this->cdd.at(0).size(); j++) {
//        std::cout << cdd[i][j] << " ";
//      }
//      std::cout << std::endl;
//    }

//    std::cout << "-----------------vref-------------" << std::endl;
//    std::cout << "vref=" << m_vref << std::endl;

  }*/

};

}
