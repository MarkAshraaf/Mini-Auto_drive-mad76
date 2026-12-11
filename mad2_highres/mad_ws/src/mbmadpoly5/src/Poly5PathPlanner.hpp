/**
 * MODBAS
 * madmadbehavior
 * Grid
 *
 * Copyright (C) 2020, Frank Traenkle, http://www.modbas.de
 */


#pragma once

#include <cmath>
#include <cstdint>
#include <cassert>
#include <string>
#include <array>
#include <vector>
#include <algorithm>
#include <rclcpp/rclcpp.hpp>
#include <nav_msgs/msg/occupancy_grid.hpp>
#include <boost/log/trivial.hpp>
#include "mbmad/Spline.hpp"
#include "mbmad/FixDT.hpp"
#include "mbmad/Vector.hpp"
#include "mbmad/CarParameters24.hpp"
#include "Grid.hpp"
#include "Poly5TrajPlanner.hpp"

namespace mbmad {
class Poly5PathPlanner{

private:
  float xEndValidate {0.0F};
  static constexpr float vref {1.0F};
  //Grid* grid;  // not as const* set, because functions such as pixel modify the object
  Grid& grid;

public:
  using BreaksType = std::array<float, 51>; // x0 = 0, xe = 2.5, xstep = 0.05
  using ValsType = std::array<std::array<float, Spline::dim>,51>;
  // constructor
  Poly5PathPlanner(Grid& grid) noexcept
    : grid{grid}
  {
    init();
  }

  void planNoLaneChange(const std::shared_ptr<Spline>& spline, const float& xpose)
  {
    xEndValidate = 2.0F;
    //Vector<float> pps;
    std::array<float, 2> s { 0.0F };
    std::array<float, 2> sd { 0.0F };
    std::array<float, 2> sdd { 0.0F };
    for (std::size_t i = 0; i<breaks.size(); ++i) {
      spline->interpolate(breaks.at(i)+xpose, s, sd, sdd);
      vals.at(i)= s;
    }
  }
  void plan(const std::array<uint8_t,3>& laneidArr, const std::array<float,3>& dxArr,
            const std::array<std::shared_ptr<Spline>,2>& lanes, const float& xpose)
  {
    xEndValidate = breaks.back();
    Poly5TrajPlanner traj;
    // traverse breaks and extract the elements which <=1
    std::vector<float> xlane0;
    std::vector<float> xtraj;
    std::array<float,Spline::dim> y;
    std::array<float,Spline::dim> yd;
    std::array<float,Spline::dim> ydd;
    std::array<float,Spline::dim> s0;
    std::array<float,Spline::dim> sd0;
    std::array<float,Spline::dim> sdd0;
    std::array<float,Spline::dim> se;
    std::array<float,Spline::dim> sde;
    std::array<float,Spline::dim> sdde;
    ;
    // reserve
    xlane0.reserve(breaks.size());
    xtraj.reserve(breaks.size());
    // get the coordinates from current pose to start of lane change
    for (std::size_t i = 0; i<breaks.size(); ++i) {
      float breakcur {breaks.at(i)};
        if (breakcur <=dxArr.at(0)){
          xlane0.push_back(breakcur);
          lanes.at(0)->interpolate(breakcur+xpose, y, yd, ydd); //right lane
          vals.at(i)= y;
        }
    }
    //std::cout<<"---------current pose to start of lane change, size xlane0: "<<xlane0.size()<<std::endl;
    // test: print waypoints
    //std::cout<<"---------current pose to start of lane change: --------------"<<std::endl;
    //printVals(vals);

    float x0 = xpose + dxArr.at(0); // x0: arc length relative to track origin
    float xreal0 = dxArr.at(0);  // xreal0: arc length relative to current pose
    // get the waypoints of lane changes: 2 loops for 2 routes (lane change and change back)
    for (std::size_t i = 0; i< laneidArr.size()-1; ++i) {
        lanes.at(laneidArr.at(i))->interpolate(x0, s0, sd0, sdd0);
        lanes.at(laneidArr.at(i+1))->interpolate(x0+dxArr.at(i+1), se, sde, sdde);
        float dxtraje = traj.plan(s0, sd0, sdd0, se, sde, sdde, vref);

        for (std::size_t i = 0; i<breaks.size(); ++i) {
          float breakcur {breaks.at(i)};
          if (breakcur > xreal0 && breakcur < (xreal0 + dxtraje)){
            xtraj.push_back(breakcur);
            vals.at(i)= traj.val(breakcur-xreal0); // attention: here arc length relative to start point of lane change
          }
        }
        // set x0 as the start point of second half lane change
        x0 += dxArr.at(i+1);
        xreal0 += dxtraje;
    }

    // get final waypoints after lane changes
    if (breaks.back()> xreal0){
      for (std::size_t i = 0; i<breaks.size(); ++i){
        float breakcur {breaks.at(i)};
        if (breakcur > xreal0){
          lanes.at(laneidArr.back())->interpolate(breakcur-xreal0+x0, y, yd, ydd);
          vals.at(i)= y;
        }
      }
    }
    // test: print final waypoints
    //std::cout<<"---------final waypoints: --------------"<<std::endl;
    //printVals(vals);
  }
  /**
   * @brief collision check
   * @param[in] kappaLimit [ m ]
   * @param[out] kappaMax [ m ]
   * @param[out] kappaValid [bool]
   * @param[out] gridValid [bool]
   */
  void validate(const float& kappaLimit, float& kappaMax, bool& kappaValid, bool& gridValid)
  {
    std::vector<float> kappa;
    std::vector<float> psiVec;
    kappa.reserve(breaks.size());
    psiVec.reserve(breaks.size());
    std::array<float,Spline::dim> r;
    std::array<float,Spline::dim> rd;
    std::array<float,Spline::dim> rdd;
    std::vector<uint32_t> segmentIds(breaks.size(), 0U);
    // build spline
    if (breaks.empty()){
      BOOST_LOG_TRIVIAL(error) << "check the spline in path planner";
      };
    Spline pp;
    // load points in spline
    for (std::size_t i = 0; i<breaks.size(); ++i){
      pp.pushPoint(breaks.at(i), vals.at(i));
    }
    pp.computeCoefficients(Spline::BoundaryCondition::natural);
    //std::cout<<std::endl<<"---------spline built--------------"<<std::endl;
    //std::cout<<"is coef empty? "<<pp.coefs.empty()<<std::endl;
    // calculate the curvaculture
    // debug, print r, rd, rdd
    //std::cout<<std::endl<<"---------x, r, rd, rdd, kappa: --------------"<<std::endl;
    for (auto itr = breaks.begin(); itr!= breaks.end(); ++itr){
      pp.interpolate(*itr, r, rd, rdd);
      //sVec.push_back(r);
      float v = static_cast<float>(sqrtf(rd.at(0)*rd.at(0) + rd.at(1)*rd.at(1)));
      float psi = std::atan2(rd.at(1), rd.at(0));
      psiVec.push_back(psi);
      float a = (rd.at(0)*rdd.at(0)+ rd.at(1)*rdd.at(1))/v;
      float adivv = a/v;
      float vsquared = v*v;
      float sdd0 = (rdd.at(0)-rd.at(0)*adivv)/vsquared;
      float sdd1 = (rdd.at(1)-rd.at(1)*adivv)/vsquared;
      float kappa_ele = sqrtf(sdd0*sdd0+sdd1*sdd1);
      kappa.push_back(kappa_ele);
      //std::cout<<*itr<<" "<<r.at(0)<<" "<<r.at(1)<<" "<<rd.at(0)<<" "<<rd.at(1)<<" "<<rdd.at(0)<<" "<<rdd.at(1)<<" "<<kappa_ele<<std::endl;
    }
    sort(kappa.begin(), kappa.end(), std::less<float>());
    // debug kappa
    //printKappa(kappa);
    kappaMax = kappa.back();
    kappaValid= false;
    if (kappaMax<= kappaLimit){
      kappaValid = true;
    }
    // sample with 10cm
    gridValid = true;
    for (std::size_t i = 0; i< breaks.size(); i+=2 ) {
      if (breaks.at(i)>xEndValidate){
//        std::cout<<"i= "<<i<<" >xEndvalidate, breaks(i)= "<<breaks.at(i)<<std::endl;
        break;
      }
      //if (!gridValid){
        //break;}
      //gridValid = (gridValid&&(grid->car(sVec.at(i), psiVec.at(i),false)));
      gridValid = gridValid&&(grid.car(vals.at(i), psiVec.at(i),false));
      //std::cout<<"pose "<<sVec.at(i).at(0)<<" "<<sVec.at(i).at(1)<<" "<<psiVec.at(i)<<"  checked, gridValid "<<gridValid<<std::endl;
    }
  }
  void getPp(BreaksType& breaks, ValsType& vals)
  {
    breaks = this->breaks;
    vals = this->vals;
  }

  // get row 0 or 1 of vector
  static std::vector<float> getVals(const std::vector<std::array<float, Spline::dim>>& pps, uint8_t i){
    std::vector<float> ppsi;
    ppsi.reserve(pps.size());
    for (auto itr= pps.begin(); itr!= pps.end(); ++itr) {
      ppsi.push_back((*itr).at(i));
    }
    return  ppsi;
  }
/*
  void printPath()
  {
    std::cout<<std::endl<<"---------vals: --------------"<<std::endl;
    for (auto itr = vals.begin(); itr != vals.end(); ++itr) {
      std::cout<<(*itr).at(0)<<" "<<(*itr).at(1)<<std::endl;
    }

  }*/




private:
  BreaksType breaks { 0.0F };
  ValsType vals {{{0.0F}}};

  void init()
  {
    breaks.at(0) = 0.0F;
    for (std::size_t i = 0; i < breaks.size() ; ++i) {
      breaks.at(i) = 0.05F * i;
    }
    //reserve();
  }
/*
  void printCoefs(std::vector<std::array<std::array<float,Spline::order+1>, Spline::dim>>& coefs)
  {
    std::cout<<std::endl<<"---------coefs: --------------"<<std::endl;
    for (auto itr = coefs.begin(); itr != coefs.end(); ++itr) {
      for (std::size_t i = 0; i< Spline::dim; ++i) {
        std::cout<<"dim"<<i<<": ";
        for (std::size_t j = 0; j< Spline::order+1; ++j) {
          std::cout<<(*itr).at(i).at(j)<<" ";
        }
        std::cout<<std::endl;
      }
    }
  }

  void printVals(const ValsType& pps)
  {
    std::cout<<std::endl<<"---------vals: --------------"<<std::endl;
    for (auto itr = pps.begin(); itr != pps.end(); ++itr) {
      std::cout<<(*itr).at(0)<<" "<<(*itr).at(1)<<std::endl;
    }
  }
  void printVec(const BreaksType& breaks)
  {
    for (auto itr = breaks.begin(); itr!= breaks.end(); ++itr) {
      std::cout<<*itr<<std::endl;
    }
  }

  void printKappa (const std::vector<float>& kappa)
  {
    std::cout<<std::endl<<"---------kappa: --------------"<<std::endl;
    for (auto itr = kappa.begin(); itr!= kappa.end(); ++itr) {
      std::cout<<*itr<<std::endl;
    }
  }

  void testPoly5Traj()
{
    Poly5TrajPlanner poly5;
    std::array<float, 2> s0{ {2.3734324,0.2584993} };
    std::array<float, 2> sd0{ {1.0482470,0.8185045} };
    std::array<float, 2> sdd0{ {-2.3127296,3.4405363} };
    std::array<float, 2> sdde{ {-0.1575462,-0.7010382} };
    std::array<float, 2> sde{ {-0.0048285,0.9774402} };
    std::array<float, 2> se{ {2.3499837,1.0477450} };
    poly5.plan(s0, sd0, sdd0, se, sde, sdde, 1);
    poly5.printC();
    std::array<float, 2>sTest = poly5.val(0.87);
    std::cout << "-----------------sTest-------------" << std::endl;
    for (unsigned int i = 0; i < sTest.size(); ++i) {
        std::cout << sTest.at(i) << " ";
    }
    std::cout << std::endl;
}
*/
};
}
