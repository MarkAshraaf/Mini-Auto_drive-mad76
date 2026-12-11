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
#include <algorithm>
#include <rclcpp/rclcpp.hpp>
#include <nav_msgs/msg/occupancy_grid.hpp>
#include "mbmad/Spline.hpp"
#include "mbmad/FixDT.hpp"
#include "mbmad/Vector.hpp"

namespace mbmad {

class Grid
{
public:
  struct S1Bounds {
    static constexpr float vmin { 0.0F };
    static constexpr float vmax { 3.0F };
  };
  using S1Type = FixDT<int16_t, 0, 150, S1Bounds>; // ds = 2cm
  struct S2Bounds {
    static constexpr float vmin { 0.0F };
    static constexpr float vmax { 2.0F };
  };
  using S2Type = FixDT<int16_t, 0, 100, S2Bounds>; // ds = 2cm

  /**
   * @brief Grid constructor
   */
  Grid()
  {
    grid.data.resize(S1Type::n * S2Type::n, 0);
    // RViz message
    grid.header.frame_id = ns;
    grid.info.width = S1Type::n;
    grid.info.height = S2Type::n;
    grid.info.resolution = S1Type::scale;
    grid.info.origin.position.x = static_cast<double>(S1Type::vmin);
    grid.info.origin.position.y = static_cast<double>(S2Type::vmin);
    grid.info.origin.position.z = 0.1;
    grid.info.origin.orientation.x = 0.0;
    grid.info.origin.orientation.y = 0.0;
    grid.info.origin.orientation.z = 0.0;
    grid.info.origin.orientation.w = 1.0;
  }

  bool init(std::shared_ptr<rclcpp::Node> nodeArg)
  {
    node = nodeArg;
    rclcpp::QoS qosRviz(rclcpp::KeepLast(1));
    qosRviz.reliable();
    pubGrid = node->create_publisher<nav_msgs::msg::OccupancyGrid>("grid", qosRviz);

    return true;
  }

  int8_t &at(int16_t i1, int16_t i2)
  {
    i1 = std::min(std::max(i1, S1Type::qmin), S1Type::qmax);
    i2 = std::min(std::max(i2, S2Type::qmin), S2Type::qmax);
    return grid.data.at(static_cast<std::size_t>(S1Type::n * i2 + i1));
  }


  void rectangle(int16_t i1, int16_t i2, int16_t w, int16_t h){
    for (int i=i1; i < std::min(std::max(i1+w, (int) S1Type::qmin), (int) S1Type::qmax); i++){
      for (int j=i2; j < std::min(std::max(i2+h, (int) S2Type::qmin), (int) S2Type::qmax); j++){
          at(i,j) = 100;
      }      
    }
  }

  bool isOccupied(int16_t i) const
  {
    bool ret{false};
    if ((i > S1Type::n * S2Type::n) | (i < 0))
    {
      ret = true;
    }
    else
    {
      ret = grid.data.at(static_cast<std::size_t>(i)) > 0;
    }
    return ret;
  }

  bool isOccupied(int16_t i1, int16_t i2) const
  {
    bool ret { false };
    if (i1 < S1Type::qmin || i1 > S1Type::qmax || i2 < S2Type::qmin || i2 > S2Type::qmax) {
      ret = true;
    } else {
      ret = grid.data.at(static_cast<std::size_t>(S1Type::n * i2 + i1)) > 0;
    }
    return ret;
  }

//  int8_t& at(const float s1, const float s2)
//  {
//    return at(S1Type::v2q(s1), S1Type::v2q(s2));
//  }

  void reset(){
    std::fill(grid.data.begin(), grid.data.end(), 0);
  }

  void reset(const Vector<float>& sl, const Vector<float>& sr)
  {
    slGoal = sl;
    srGoal = sr;
    srl = slGoal - srGoal; // difference vector
    srlAbs = srl.abs(); // norm of difference vector
    srl /= srlAbs; // normalized difference
    nrl.s[0] = -srl.s[1]; // normal vector
    nrl.s[1] = srl.s[0];
    std::fill(grid.data.begin(), grid.data.end(), 0);
  }

  void sampleRouteCurb(std::shared_ptr<Spline> spline)
  {
    std::array<float, 2> s { 0.0F };
    std::array<float, 2> sd { 0.0F };
    std::array<float, 2> sdd { 0.0F };
    for (float x = spline->breaks.front(); x <= spline->breaks.back(); x += 0.1F * S1Type::scale) {
      spline->interpolate(x, s, sd, sdd);
      int16_t i1 = S1Type::v2q(s.at(0));
      int16_t i2 = S2Type::v2q(s.at(1));
      int R_inflate = 1;
      for (int16_t idx1 = i1-R_inflate; idx1 <= i1+R_inflate; ++idx1) {
        for (int16_t idx2 = i2-R_inflate; idx2 <= i2+R_inflate; ++idx2) {
          at(idx1, idx2) = 100;
        }
      }
    }
  }

  void publish()
  {
    grid.header.stamp = node->now();
    grid.info.map_load_time = grid.header.stamp;
    pubGrid->publish(grid);
  }

  float shortestDistance2Goal(const Vector<float>& s) const
  {
    Vector<float> slDiff = slGoal - s;
    Vector<float> srDiff = srGoal - s;
    return std::min(slDiff.abs(), srDiff.abs());
  }

  bool isGoalReached(const Vector<float>& s) const
  {
    bool reached { false };

    Vector<float> srs = s - srGoal;
    const float srsAbs = srs * srl; // project s to srl
    reached = srsAbs >= 0.0F && srsAbs <= srlAbs; // s is inbetween srGoal and slGoal
    if (reached == true) {
      const float dist = srs * nrl; // HNF: distance to (slGoal - srGoal)
      reached = std::abs(dist) <= 2.0F * S1Type::scale;
    }
    return reached;
  }

private:
  const std::string ns { "map" };
  nav_msgs::msg::OccupancyGrid grid;
  Vector<float> slGoal { 0.0F, 0.0F };
  Vector<float> srGoal { 0.0F, 0.0F };
  Vector<float> srl { 0.0F, 0.0F };
  Vector<float> nrl { 0.0F, 0.0F };
  float srlAbs { 0.0F };
  std::shared_ptr<rclcpp::Node> node;
  rclcpp::Publisher<nav_msgs::msg::OccupancyGrid>::SharedPtr pubGrid;
};

}
