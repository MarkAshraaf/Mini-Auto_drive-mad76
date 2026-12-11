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
#include <vector>
#include <algorithm>
#include <rclcpp/rclcpp.hpp>
#include <nav_msgs/msg/occupancy_grid.hpp>
#include "mbmad/Spline.hpp"
#include "mbmad/FixDT.hpp"
#include "mbmad/Vector.hpp"
#include "mbmad/CarParameters24.hpp"
//#include <typeinfo>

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
  Grid(const float& P_p_rear_1, const float& P_p_c_1, const float& P_p_c_2):
    P_p_rear_1 {P_p_rear_1}, P_p_c_1 {P_p_c_1}, P_p_c_2 {P_p_c_2}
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
// grid node initiation
  bool init(std::shared_ptr<rclcpp::Node> nodeArg)
  {
    node = nodeArg;
    rclcpp::QoS qosRviz(rclcpp::KeepLast(1));
    qosRviz.reliable();
    pubGrid = node->create_publisher<nav_msgs::msg::OccupancyGrid>("grid", qosRviz);
    /*
    if (pubGrid != nullptr){
      std::cout<<"pubGrid assigned"<<std::endl;
    }
    else {
      std::cout<<"pubGrid empty"<<std::endl;
    }
    */
    return true;
  }

  int8_t& at(int16_t i1, int16_t i2)
  {
    i1 = std::min(std::max(i1, S1Type::qmin), S1Type::qmax);
    i2 = std::min(std::max(i2, S2Type::qmin), S2Type::qmax);
    return grid.data.at(static_cast<std::size_t>(S1Type::n * i2 + i1));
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

  void storeStatic()
  {
    if(!staticStored){
      staticGrid = grid;
      staticStored = true;
      //std::cout<<"--------static grid stored------------"<<std::endl;
    }
  }


  void updateDynamic(const Vector<float>& s, const float psi)
  {
    grid = staticGrid;
    car(s, psi, true);
  }

  /**
   * @brief check whether the nodes of spline occupied and set the nodes asoccupied if set == true
   * @param[in] pointer to spline object
   * @param[in] set [bool]
   * @return return whether occupied: not occupied, return true
   */

  bool path(const std::shared_ptr<Spline>& spline, const bool& set)
  {
    bool ret = true;
    std::array<float,2> y {0.0F,0.0F};
    std::array<float,2> yd {0.0F,0.0F};
    std::array<float,2> ydd {0.0F,0.0F};
    bool bPixel {false};
    for (float x = spline->breaks.front(); x<= spline->breaks.back(); x+= 0.5F* S1Type::scale) {
      // get the coordinates on spline with arc length x
      spline->interpolate(x,y,yd,ydd);
      // once ret as false, the returned result is false
      //std::cout<<"x "<<x<<" "<<"y "<<y.at(0)<<" "<<y.at(1)<<std::endl;
      bPixel = pixel(Vector {y},set);
      ret = ret && bPixel;
      // ret = ret&&pixel(Vector {y},set); // pixel can not completely set, reason unclear
    }
    return ret;
  }

  /**
   * @brief check whether occupied at positon s, and set the nodes asoccupied if set == true
   * @param[in] position s [ m, m ]
   * @param[in] set [bool]
   * @return return whether occupied: not occupied, return true
   */
  bool pixel(const Vector<float>& s, const bool& set)
  {
    int16_t i1 = S1Type::v2q(s.s.at(0));
    int16_t i2 = S2Type::v2q(s.s.at(1));
    bool ret = false;
    if(i1 >= S1Type::qmin && i1 <= S1Type::qmax && i2 >= S2Type::qmin && i2 <= S2Type::qmax){
      // not occupied, return true
      ret = grid.data.at(static_cast<std::size_t>(S1Type::n * i2 + i1))< std::numeric_limits<float>::epsilon();
      if(set){
        grid.data.at(static_cast<std::size_t>(S1Type::n * i2 + i1)) = 100;
        //std::cout<<"pixel set; vs0, vs1 "<<s.s.at(0)<<" "<<s.s.at(1)<<"qs0, qs1 "<<i1<<" "<<i2<<std::endl;
      }
    }
    return ret;
  }
  /**
   * @brief check whether occupied when a rectangular at positon s0, and set the nodes as occupied if set == true
   * @param[in] position s0 [ m, m ]
   * @param[in] rectangular vector in direction ds1 [ m, m ]
   * @param[in] rectangular vector in direction ds2 [ m, m ]
   * @param[in] set [bool]
   * @return return whether occupied: not occupied, return true
   */
  bool rect(const Vector<float>& s0, const Vector<float>& ds1, const Vector<float>& ds2, const bool& set)
  {
    float ds1len = ds1.abs();
    Vector ds1norm = ds1; // ds1 stays as const
    ds1norm /= ds1len;
    float ds2len = ds2.abs();
    Vector ds2norm = ds2;
    ds2norm /= ds2len;
    bool bPixel {false};
    bool ret = true;
    for (float v1 = 0.0F; v1<= ds1len; v1+=0.5F*S1Type::scale) {
      for (float v2 = 0.0F; v2<= ds2len; v2+=0.5F*S1Type::scale) {
        Vector s = s0 + v1 * ds1norm + v2 * ds2norm;
        // if set as false, pixel return true if not occupied
        bPixel = pixel(s, set);
        ret = (ret && bPixel);
      }
    }
    return ret;
  }
  /**
   * @brief check whether occupied when a car at positon s with steer angle psi and set the nodes as occupied if set == true
   * @param[in] position [ m, m ]
   * @param[in] steer angle
   * @param[in] set [bool]
   * @return return whether occupied: not occupied, return true
   */

  bool car(const Vector<float>& s, const float& psi, const bool& set)
  {
    Vector ds1 {std::cos(psi), std::sin(psi)};
    Vector ds2 {-ds1.s.at(1), ds1.s.at(0)};
    Vector s0 = s + P_p_rear_1 * ds1 - P_p_c_2 * 0.5F * ds2;
    return rect(s0, P_p_c_1 * ds1, P_p_c_2 * ds2, set);
  }

  std::vector<int8_t> getGriddata()
  {
    std::vector<int8_t> gdata;
    gdata.resize(this->grid.data.size());
    gdata.assign(grid.data.begin(),grid.data.end());
    return gdata;
  }
  int8_t* getGriddataPt(){
    return this->grid.data.data();
  }

  void gridInfo()
  {
    unsigned int n_notOccu {0U};
    unsigned int n_occu {0U};
    unsigned int n_unknown {0U};
    // output
    for (auto itr = grid.data.begin(); itr!= grid.data.end(); ++itr) {
      if (*itr <= std::numeric_limits<float>::epsilon()){
        n_notOccu++;}
        else if (*itr >= 100) {
          n_occu++;}
          else {
            n_unknown++;}
      }
    std::cout<<"og size: "<<grid.data.size()<<std::endl;
    std::cout<<"not occupied: "<<n_notOccu<<std::endl;
    std::cout<<"occupied: "<<n_occu<<std::endl;
    std::cout<<"unknown: "<<n_unknown<<std::endl;  
  }

  float getP_p_rear_1()
  {
    return this->P_p_rear_1;
  }

  float getP_p_c_2()
  {
    return this->P_p_c_2;
  }





//  int8_t& at(const float s1, const float s2)
//  {
//    return at(S1Type::v2q(s1), S1Type::v2q(s2));
//  }
/*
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
*/
  /*
  void sampleRouteCurb(std::shared_ptr<Spline> spline, int16_t safetydistance)
  {
    std::array<float, 2> s { 0.0F };
    std::array<float, 2> sd { 0.0F };
    std::array<float, 2> sdd { 0.0F };
    for (float x = spline->breaks.front(); x <= spline->breaks.back(); x += 0.5F * S1Type::scale) {
      spline->interpolate(x, s, sd, sdd);
      int16_t i1 = S1Type::v2q(s.at(0));
      int16_t i2 = S2Type::v2q(s.at(1));
      for (int16_t idx1 = i1-safetydistance; idx1 <= i1+safetydistance; ++idx1) {
        for (int16_t idx2 = i2-safetydistance; idx2 <= i2+safetydistance; ++idx2) {
          at(idx1, idx2) = 100;

        }
      }
    }

  }*/

  void publish()
  {
    grid.header.stamp = node->now();
    grid.info.map_load_time = grid.header.stamp;
    pubGrid->publish(grid);
  }
/*
  void subscribe()
  {
    subGrid = node->create_subscription<nav_msgs::msg::OccupancyGrid>(
          "map", 10,
          std::bind(&Grid::gridCallback, this, std::placeholders::_1));
  }

  void gridCallback(const nav_msgs::msg::OccupancyGrid::SharedPtr grid) const
  {
    //RCLCPP_INFO(node->get_logger(),"grid heard with width: '%u'", grid->info.width);
    std::cout<<"-------------grid subscribed--------------"<<grid->info.width<<std::endl;
  }
*/

/*
  float shortestDistance2Goal(const Vector<float>& s) const
  {
    float dist { 0.0F };
    Vector<float> srs = s - srGoal;
    const float srsAbs = srs * srl; // project s to srl
    if (srsAbs < 0.0F) {
      // right curb point is closest
      Vector<float> srDiff = srGoal - s;
      dist = srDiff.abs();
    } else if (srsAbs > srlAbs) {
      // right curb point is closest
      Vector<float> slDiff = slGoal - s;
      dist = slDiff.abs();
    } else {
      // goal line is closest
      dist = std::abs(srs * nrl); // HNF: distance to (slGoal - srGoal)
    }
    return dist;
  }

  bool isGoalReached(const Vector<float>& s) const
  {
    return shortestDistance2Goal(s) <= 0.75F * S1Type::scale;
  }
  bool isValidateSpline(Spline& maneuverSpline)
  {
    bool ret { true };
    for (float x = maneuverSpline.breaks.front(); x <= maneuverSpline.breaks.back(); x += 0.5F * S1Type::scale) {
      std::array<float, 2> s { 0.0F };
      std::array<float, 2> sd { 0.0F };
      std::array<float, 2> sdd { 0.0F };
      int16_t i1;
      int16_t i2;
      maneuverSpline.interpolate(x, s, sd, sdd);
      i1 = S1Type::v2q(s.at(0));
      i2 = S2Type::v2q(s.at(1));
      bool isOcc = isOccupied(i1,i2);
      if (isOcc) {
        ret=false;
        break;
      }
    }
    return ret;
  }
*/
  /*
  Vector<float> intersection(Vector<float> o1, Vector<float> o2, float p1)  {
    float grad1 {0.0F};
    float c1 {0.0F};
    Vector<float> r(0.0F,0.0F);
    if(o1.s.at(0)==o1.s.at(0))
    {
      r = Vector( o1.s.at(0), p1);
    }
    else
    {
      grad1 = (o2.s.at(1) - o1.s.at(1)) / (o2.s.at(0) - o1.s.at(0));
      c1 = o1.s.at(1) - (grad1*o1.s.at(0));
      r = Vector( (p1-c1)/grad1, p1);
    }

    return r;
  }
  std::vector<std::vector<bool>> occupiedGridsinArea(Spline& maneuverSpline, float safteyboundarydistance) {
// std::vector<vector<bool>> occupiedGridsinArea(Spline& maneuverSpline, float safteyboundarydistance) {
// std::vector<float> occupiedGridsinArea(Spline& maneuverSpline, float safteyboundarydistance) {
    //Definiton of Position
    std::array<float, 2> s { 0.0F };
    std::array<float, 2> sd { 0.0F };
    std::array<float, 2> sdd { 0.0F };
    //CarParameters
    //STEP 1: Determinating the Rectangle around the Vehicle with the variable safteyboundarydistance
    float CPLength = mbmad::CarParameters::p()->size.at(0)+2*safteyboundarydistance;
    float CPWidth = mbmad::CarParameters::p()->size.at(1)+2*safteyboundarydistance;
    float CPCenter = mbmad::CarParameters::p()->center+safteyboundarydistance;
    //Output Array with occupied grids within the Safteyboundary around the vehicle
    std::vector<std::vector<bool>>  occupiedGridsinArea(Grid::S1Type::n, std::vector<bool>(Grid::S2Type::n,false));
    //std::vector<vector<bool>> occupiedGridsinArea;
    //std::vector<float> occupiedGridsinArea;
//    for (std::size_t x=0; x < 150; x++){
//      for (std::size_t y=0; y < 100; y++){
//        occupiedGridsinArea.at(x).at(y)=false;
//      }
//     }
    //Checking the compete Spline for the Maneuver
    for (float maneuverpos= maneuverSpline.breaks.front(); maneuverpos <= maneuverSpline.breaks.back(); maneuverpos += 0.5F * S1Type::scale){
      //Interpolate
      maneuverSpline.interpolate(maneuverpos, s, sd, sdd);
      float psi=std::atan2(sd.at(1),sd.at(0));
      //STEP 2: Calculating the Points
      Vector<float> p1 = Vector((CPCenter + CPLength / 2)*std::cos(psi) + std::sin(psi)*CPWidth / 2 + s.at(0), (CPCenter + CPLength / 2)*std::sin(psi) - (std::cos(psi)*CPWidth / 2) + s.at(1));
      Vector<float> p2 = Vector((CPCenter + CPLength / 2)*std::cos(psi) - std::sin(psi)*CPWidth / 2 + s.at(0), (CPCenter + CPLength / 2)*std::sin(psi) + (std::cos(psi)*CPWidth / 2) + s.at(1));
      Vector<float> p3 = Vector(-(CPLength / 2 - CPCenter)*std::cos(psi) - std::sin(psi)*CPWidth / 2 + s.at(0), -(CPLength / 2 - CPCenter)*std::sin(psi) + std::cos(psi)*CPWidth / 2 + s.at(1));
      Vector<float> p4 = Vector(-(CPLength / 2 - CPCenter)*std::cos(psi) + std::sin(psi)*CPWidth / 2 + s.at(0), -(CPLength / 2 - CPCenter)*std::sin(psi) - std::cos(psi)*CPWidth / 2 + s.at(1));

      //psi in degree
      psi = (psi / 3.14) * 180 ;//NACHFRAGEN wegen PI
      //Vector for saving the intersection between Vehicle Saftey Border and Grid
      std::vector<Vector<float>> intersectVect12;
      std::vector<Vector<float>> intersectVect34;
      std::vector<Vector<float>> intersectVect14;
      std::vector<Vector<float>> intersectVect23;
      std::size_t lower = 0;
      std::size_t upper = 0;
      std::vector<Vector<int>> gridsToCheck;

      //for negative psi
      if(psi<0){
        psi = 360 + psi;
      }

      lower = (psi/90);
      lower = lower * 90;
      upper = lower + 90;

      //Area between 90-180 and 270-360 degrees
      if (upper % 180 == 0)
      {
        //SIDES
        float lowerInterSect23{ 0.0F };
        float upperInterSect23{ 0.0F };
        float lowerInterSect14{ 0.0F };
        float upperInterSect14{ 0.0F };
        //FRONT & REAR
        float lowerInterSect12{ 0.0F };
        float upperInterSect12{ 0.0F };
        float lowerInterSect34{ 0.0F };
        float upperInterSect34{ 0.0F };

        if (p2.s.at(1)< p3.s.at(1)) //for Case 4 in Area 270-360 degree
        {
          lowerInterSect23 = p2.s.at(1);
          upperInterSect23 = p3.s.at(1);
          intersectVect23.push_back(p2);
          lowerInterSect14 = p1.s.at(1);
          upperInterSect14 = p4.s.at(1);
          intersectVect14.push_back(p1);
          lowerInterSect12 = p1.s.at(1);
          upperInterSect12 = p2.s.at(1);
          intersectVect12.push_back(p1);
          lowerInterSect34 = p4.s.at(1);
          upperInterSect34 = p3.s.at(1);
          intersectVect34.push_back(p4);
        }
        else //for Case 2 in Area 90-180 degree
        {
          lowerInterSect23 = p3.s.at(1);
          upperInterSect23 = p2.s.at(1);
          intersectVect23.push_back(p3);
          lowerInterSect14 = p4.s.at(1);
          upperInterSect14 = p1.s.at(1);
          intersectVect14.push_back(p4);
          lowerInterSect12 = p2.s.at(1);
          upperInterSect12 = p1.s.at(1);
          intersectVect12.push_back(p2);
          lowerInterSect34 = p3.s.at(1);
          upperInterSect34 = p4.s.at(1);
          intersectVect34.push_back(p3);
        }
        //Checking the intersection values
        //SIDES
        creatingGridlinesIntersection(lowerInterSect23,upperInterSect23, p2, p3, intersectVect23);
        creatingGridlinesIntersection(lowerInterSect14, upperInterSect14, p1, p4, intersectVect14);
        //FRONT & REAR
        creatingGridlinesIntersection(lowerInterSect12, upperInterSect12, p1, p2, intersectVect12);
        creatingGridlinesIntersection(lowerInterSect34, upperInterSect34, p3, p4, intersectVect34);

        // Case 2
        if (p4.s.at(1) < p1.s.at(1)) {
          checkHorizontalPointsToLeft(intersectVect14,intersectVect23, p1, p2, gridsToCheck);
          checkHorizontalPointsToRight(intersectVect12, intersectVect34, p1, p4, gridsToCheck);
        }
        // Case 4
        else {
          checkHorizontalPointsToLeft(intersectVect23, intersectVect14, p3, p4, gridsToCheck);
          checkHorizontalPointsToRight(intersectVect34, intersectVect12, p3, p2, gridsToCheck);
        }


      }
      // Area from 0-90 and 180-270 degree
      if (lower % 180 == 0) {
        //std::cout << "in Area between  0-90 and 180-270 degree" << std::endl;
        //SIDES
        float lowerInterSect23{ 0.0F };
        float upperInterSect23{ 0.0F };
        float lowerInterSect14{ 0.0F };
        float upperInterSect14{ 0.0F };
        //FRONT & REAR
        float lowerInterSect12{ 0.0F };
        float upperInterSect12{ 0.0F };
        float lowerInterSect34{ 0.0F };
        float upperInterSect34{ 0.0F };
        if (p2.s.at(1) < p3.s.at(1)) {// Case 3 in Area 180-270 degree
          lowerInterSect23 = p2.s.at(1);
          upperInterSect23 = p3.s.at(1);
          intersectVect23.push_back(p2);
          lowerInterSect14 = p1.s.at(1);
          upperInterSect14 = p4.s.at(1);
          intersectVect14.push_back(p1);
          lowerInterSect12 = p2.s.at(1);
          upperInterSect12 = p1.s.at(1);
          intersectVect12.push_back(p2);
          lowerInterSect34 = p3.s.at(1);
          upperInterSect34 = p4.s.at(1);
          intersectVect34.push_back(p4);
        }
        else { // Case 1 in Area 0-90 degree
          lowerInterSect23 = p3.s.at(1);
          upperInterSect23 = p2.s.at(1);
          intersectVect23.push_back(p3);
          lowerInterSect14 = p4.s.at(1);
          upperInterSect14 = p1.s.at(1);
          intersectVect14.push_back(p4);
          lowerInterSect12 = p1.s.at(1);
          upperInterSect12 = p2.s.at(1);
          intersectVect12.push_back(p1);
          lowerInterSect34 = p4.s.at(1);
          upperInterSect34 = p3.s.at(1);
          intersectVect34.push_back(p4);
        }

        //Intersection
        //SIDES
        creatingGridlinesIntersection(lowerInterSect23, upperInterSect23, p2, p3, intersectVect23);
        creatingGridlinesIntersection(lowerInterSect14, upperInterSect14, p1, p4, intersectVect14);
        //FRONT & REAR
        creatingGridlinesIntersection(lowerInterSect12, upperInterSect12, p1, p2, intersectVect12);
        creatingGridlinesIntersection(lowerInterSect34, upperInterSect34, p3, p4, intersectVect34);
        //Case 1
        if (p4.s.at(1) < p1.s.at(1))  {
          checkHorizontalPointsToRight(intersectVect23,intersectVect14, p2, p1, gridsToCheck);
          checkHorizontalPointsToLeft(intersectVect12, intersectVect34, p2, p3, gridsToCheck);
        }
        //Case 3
        else  {
          checkHorizontalPointsToRight(intersectVect14, intersectVect23, p4, p3, gridsToCheck);
          checkHorizontalPointsToLeft(intersectVect34, intersectVect12, p4, p1, gridsToCheck);
        }
      }
      checkCompleteArea(gridsToCheck);
      for(std::size_t n=0; n<gridsToCheck.size();n++) {
        int i1 = gridsToCheck.at(n).s.at(0);
        int i2 = gridsToCheck.at(n).s.at(1);
        if(isOccupied(i1,i2)) {
          occupiedGridsinArea.at(i1).at(i2)=true;
          //occupiedGridsinArea.push_back(
        }
      }
    }
    return occupiedGridsinArea;
  }
  void checkHorizontalPointsToLeft(std::vector<Vector<float>> intersectVectYlarger, std::vector<Vector<float>> intersectVectYsmaller, Vector<float> pYlarger, Vector<float> pYsmaller, std::vector<Vector<int>> & vectorOfGrids)
  {
    intersectVectYlarger.push_back(pYlarger);
    intersectVectYsmaller.push_back(pYsmaller);
    //Evaluating the Vector with all the intersection points
    //for the one further in greater y direction
    for (std::size_t d = 1; d < intersectVectYlarger.size(); d++){
      int16_t i1_0 = S1Type::v2q(intersectVectYlarger.at(d).s.at(0));
      int16_t i2_0 = S1Type::v2q(intersectVectYlarger.at(d).s.at(1));
      int16_t i1_1 = S1Type::v2q(intersectVectYlarger.at(d-1).s.at(0));
      int16_t i2_1 = S1Type::v2q(intersectVectYlarger.at(d-1).s.at(1));
      // Check the points at d
      if(d==1) {
        vectorOfGrids.push_back(Vector<int>(i1_1,i2_1));
      }
      vectorOfGrids.push_back(Vector<int>(i1_0,i2_0));
      //Evaluating Missing grids
      if (i1_1 - i1_0 > 1) {
        std::size_t numberFreeGrids = (i1_1 - i1_0) -1;
        for (std::size_t k = 0; k < numberFreeGrids; k++) {
          vectorOfGrids.push_back(Vector<int>(i1_1-(k+1),i2_1));
        }
      }
    }


    //Evaluating the Vector with all the intersection points
    //for the one further in the smaller y direction
    for (std::size_t d = 1; d < intersectVectYsmaller.size(); d++) {
      int16_t i1_0 = S1Type::v2q(intersectVectYsmaller[d].s[0]); //Kachel x 20
      int16_t i2_0 = S1Type::v2q(intersectVectYsmaller[d].s[1]);
      int16_t i1_1 = S1Type::v2q(intersectVectYsmaller[d-1].s[0]); //Kachel x 24
      int16_t i2_1 = S1Type::v2q(intersectVectYsmaller[d-1].s[1]);
      // Check the points at d
      if(d==1) {
        vectorOfGrids.push_back(Vector<int>(i1_1,i2_1));
      }
      if(d==intersectVectYsmaller.size()-1) {
        vectorOfGrids.push_back(Vector<int>(i1_0,i2_0));
      }
      if(d!=intersectVectYsmaller.size()-1 ) {
        vectorOfGrids.push_back(Vector<int>(i1_0,i2_0-1));
      }
      //Evaluating Missing grids
      if (i1_1 - i1_0 > 1) {
         std::size_t numberFreeGrids = (i1_1 - i1_0) -1;
        for (std::size_t k = 0; k < numberFreeGrids; k++) {
          vectorOfGrids.push_back(Vector<int>(i1_1-(k+1), i2_1));
        }
      }
    }
  }
  void checkHorizontalPointsToRight(std::vector<Vector<float>> intersectVectYlarger, std::vector<Vector<float>> intersectVectYsmaller, Vector<float> pYlarger, Vector<float> pYsmaller, std::vector<Vector<int>> & vectorOfGrids)
  {

    intersectVectYlarger.push_back(pYlarger);
    intersectVectYsmaller.push_back(pYsmaller);

    //Evaluating the Vector with all the intersection points
    //for the one further in greater y direction
    for (std::size_t d = 1; d < intersectVectYlarger.size(); d++) {
      int16_t i1_0 = S1Type::v2q(intersectVectYlarger.at(d).s.at(0));
      int16_t i2_0 = S1Type::v2q(intersectVectYlarger.at(d).s.at(1));
      int16_t i1_1 = S1Type::v2q(intersectVectYlarger.at(d-1).s.at(0));
      int16_t i2_1 = S1Type::v2q(intersectVectYlarger.at(d-1).s.at(1));
      //Check the points at d
      if(d==1) {
        vectorOfGrids.push_back(Vector<int>(i1_1,i2_1));
      }
      vectorOfGrids.push_back(Vector<int>(i1_0,i2_0));
      //Evaluating Missing grids
      if (i1_0 - i1_1 > 1) {
        std::size_t numberFreeGrids = (i1_0 - i1_1) -1;
        for (std::size_t k = 0; k < numberFreeGrids; k++) {
          vectorOfGrids.push_back(Vector<int>(i1_1+(k+1),i2_1));
        }
      }
    }


    //Evaluating the Vector with all the intersection points
    //for the one further in the smaller x direction
    for (std::size_t d = 1; d < intersectVectYsmaller.size(); d++) {
      int16_t i1_0 = S1Type::v2q(intersectVectYsmaller.at(d).s.at(0));
      int16_t i2_0 = S1Type::v2q(intersectVectYsmaller.at(d).s.at(1));
      int16_t i1_1 = S1Type::v2q(intersectVectYsmaller.at(d-1).s.at(0));
      int16_t i2_1 = S1Type::v2q(intersectVectYsmaller.at(d-1).s.at(1));
      // Check if occupied at the points at d
      if(d==1) {
        vectorOfGrids.push_back(Vector<int>(i1_1,i2_1));
      }
      if(d==intersectVectYsmaller.size()-1) {
        vectorOfGrids.push_back(Vector<int>(i1_0,i2_0));
      }
      if(d!=intersectVectYsmaller.size()-1 ) {
        vectorOfGrids.push_back(Vector<int>(i1_0,i2_0-1));
      }
      //Evaluating Missing grids
      if (i1_0 - i1_1 > 1){
        std::size_t numberFreeGrids = (i1_0 - i1_1) -1;
        for (std::size_t k = 0; k < numberFreeGrids; k++){
          vectorOfGrids.push_back(Vector<int>(i1_1+(k+1),i2_1));
        }
      }
    }
  }
  void checkCompleteArea(std::vector<Vector<int>> & complete) {

    //sort
    //getting the x value first then sorting the y value
    std::sort(complete.begin(), complete.end());
    std::size_t upper = 0;
    std::size_t lower = 0;
    for (std::size_t j=1;j<complete.size();j++) {
      std::size_t x = complete.at(j).s.at(0);
      std::size_t xbefore = complete.at(j-1).s.at(0);
      if(x!=xbefore)  {
        upper = j;
        for (std::size_t k=lower+1;k<upper;k++){
          std::size_t y1 = complete.at(k).s.at(1);
          std::size_t y1before = complete.at(k-1).s.at(1);
          if(y1 - y1before > 1 ){
            std::size_t numberofgrids = y1 - y1before -1;
            for (std::size_t l=0;l<numberofgrids;l++){
              complete.push_back(Vector<int>(xbefore,y1before+l+1));
            }
          }
        }
      }
      lower = upper;
    }
  }
  void creatingGridlinesIntersection(float lowerInterSect, float upperInterSect, Vector<float> p_1, Vector<float> p_2, std::vector<Vector<float>> & intersectVect) {
    std::size_t lowerbordercm = lowerInterSect*100+1;
    std::size_t upperbordercm = upperInterSect*100;
    int scaleGridS2 = Grid::S2Type::scale *100;
    for (std::size_t j = lowerbordercm; j <= upperbordercm; j++){
      if ((j-1) % scaleGridS2 == 0){
        float n = j/100.0F;
        Vector<float> intersect = intersection(p_1, p_2, n);
        intersectVect.push_back(intersect);
      }
    }
  }
*/
private:
  const std::string ns { "map" };
  nav_msgs::msg::OccupancyGrid grid;
  //nav_msgs::msg::OccupancyGrid staticGrid;//nur Fahrbahnränder
  /*
  Vector<float> slGoal { 0.0F, 0.0F };
  Vector<float> srGoal { 0.0F, 0.0F };
  Vector<float> srl { 0.0F, 0.0F };
  Vector<float> nrl { 0.0F, 0.0F };
  float srlAbs { 0.0F };
  */
  nav_msgs::msg::OccupancyGrid staticGrid;
  float P_p_rear_1 { 0.0F };
  float P_p_c_1 { 0.0F };
  float P_p_c_2 { 0.0F };
  bool staticStored {false};
  std::shared_ptr<rclcpp::Node> node;
  rclcpp::Publisher<nav_msgs::msg::OccupancyGrid>::SharedPtr pubGrid;
  //rclcpp::Subscription<nav_msgs::msg::OccupancyGrid>::SharedPtr subGrid;
};

}
