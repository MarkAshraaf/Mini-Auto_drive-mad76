#ifndef SAFETYVALIDATION_HPP
#define SAFETYVALIDATION_HPP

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
#include <iostream>
#include <fstream>
#include <nav_msgs/msg/occupancy_grid.hpp>
#include "mbmad/Spline.hpp"
#include "mbmad/FixDT.hpp"
#include "mbmad/Vector.hpp"
#include "mbmad/CarParameters24.hpp"
#include "Grid.hpp"


namespace mbmad {
/**
 * @brief The Safe Corridor class for the safe driving corridor of the vehicle
 */
class SafeCorridor
{
public:
  /**
   * @brief  Safe Corridor constructor
   */
  SafeCorridor(Grid& grid, Grid& gridPlanner)
    : grid { grid}, gridPlanner {gridPlanner }
  {

  }

  enum class SafetyBoundary {none = 0, soft = 1, hard = 2}; //enum to switch between the Safetyboundary types

  /**
   * @brief isValidateSpline validates if the planned Spline has any occupied Grid elements
   * @param[in] maneuver Spline of class Spline
   * @return true if Spline has an occupied Grid Element
   */
  bool isValidateSpline(Spline& maneuverSpline)
  {
    bool ret { true };
    for (float x = maneuverSpline.breaks.front(); x <= maneuverSpline.breaks.back(); x += 0.5F * Grid::S1Type::scale) {// running along the Spline from front to end
      std::array<float, 2> s { 0.0F };// s defines the points of the Spline
      std::array<float, 2> sd { 0.0F };// sd being the derivative of s
      std::array<float, 2> sdd { 0.0F };// sdd being the second derivative of s
      int16_t i1;
      int16_t i2;
      maneuverSpline.interpolate(x, s, sd, sdd);//function interpolate calculates the points (s1,s2) of the spline
      i1 = Grid::S1Type::v2q(s.at(0));//s.at(0) equals the s1 value of the point v2q converts the physical value"into the index of the gridelement
      i2 = Grid::S2Type::v2q(s.at(1));//s.at(1) equals the s2 value of the point v2q converts the physical value"into the index of the gridelement
      bool isOcc = grid.isOccupied(i1,i2); //function isOccupied(i1,i2) checks if the gridElement with the index i1,i2 is occupied
      if (isOcc) { //if Spline has an occupied gridelement
        ret = false;
        break;
      }
    }
    return ret; //returns true if the Spline has an occupied gridelement and false if all gridelements are unoccupied
  }

  /**
   * @brief intersection calculates the intersection of a line (Point o1 to o2) with a horizontal line (at the Point p1)
   * @param[in] o1 Point 1 of the variable line
   * @param[in] o2 Point 2 of the variable line
   * @param[in] p1 Point of the horizontal line
   * @return Intersection Point of the two lines
   */
  Vector<float> intersection(Vector<float> o1, Vector<float> o2, float p1)  {
    Vector<float> r(0.0F,0.0F);
    if (o1.s.at(0) == o2.s.at(0)) //if the s1 values of both points o1 and o2 are equal it is a vertical line
    {
      r = Vector( o1.s.at(0), p1); //the intersection ist at o1/o2 x-value and p1 (y-value)
    }
    else
    {
      r = Vector( o1.s.at(0)+((p1-o1.s.at(1))/(o2.s.at(1)-o1.s.at(1))*(o2.s.at(0)-o1.s.at(0))), p1); //using the vector interpolation to avoid lines with the gradient 0
    }
    return r; //return the intersection point
  }

  /**
   * @brief occupiedGridsinArea calculates all Grid elements that are or should be occupied in a specific area
   * @param[in] maneuverSpline is the Spline for the maneuver when the vehicle is driving
   * @param[in] safteyboundarydistance is the distance which should be considered around the vehicle [m]
   * @param[in] movingVehicle is set to true by default, if the vehicle is parked the bool variable is set to false
   * @param[in] posParkingVehicle is the coordinate of the parking vehicle and is only used for the case of a parking vehicle
   * @param[in] psiParkingVehicle is the yaw angel of the parking vehicle and is only used for the case of a parking vehicle
   * @return array of all Grid Elements with the bool value set to true if a grid Element is occupied
   */
  std::vector<std::vector<bool>> occupiedGridsinArea(Spline& maneuverSpline, const float safteyboundarydistance, bool movingVehicle = true, std::array<float, 2> posParkingVehicle = { 0.0F }, float psiParkingVehicle = 0.0F){
    //Definiton of Position
    std::array<float, 2> s { 0.0F };
    std::array<float, 2> sd { 0.0F };
    std::array<float, 2> sdd { 0.0F };
    //CarParameters
    //STEP 1: Determinating the Rectangle around the Vehicle with the variable safteyboundarydistance
    float CPLength = mbmad::CarParameters::p()->size.at(0)+2*safteyboundarydistance; //Length of the Vehicle from bumper front to rear plus the safety distance
    float CPWidth = mbmad::CarParameters::p()->size.at(1)+2*safteyboundarydistance; //width of the Vehicle plus the safety distance
    float CPCenter = mbmad::CarParameters::p()->center+safteyboundarydistance; //Distance from rear axle to center of the Vehicle plus the safety distance
    //Output Array with occupied grids within the Safteyboundary around the vehicle
    std::vector<std::vector<bool>>  occupiedGridsinArea(Grid::S1Type::n, std::vector<bool>(Grid::S2Type::n,false)); //array containing information on the grids which are occupied if set to true grids are occupied
    //initialise variables
    float maneuverposstart = 0.0F;
    float maneuverposend = 0.0F;
    float sampling = 0.0F;
    //Checking if the car ist moving or parking
    if (movingVehicle){
      maneuverposstart = maneuverSpline.breaks.front(); //start of the for loop
      maneuverposend = maneuverSpline.breaks.back(); //end of the for loop
      sampling = 0.5F * Grid::S1Type::scale; //step size of the for loop
    }
    if (!movingVehicle) { // if vehicle is not moving no spline needs to be checked, only one point
      maneuverposstart = 1;
      maneuverposend = 1;
      sampling = 1;
      s = posParkingVehicle;
    }
    //Checking the complete Spline for the Maneuver
    for (float maneuverpos = maneuverposstart; maneuverpos <= maneuverposend; maneuverpos += sampling){
      std::vector<Vector<int>> gridsToCheck; //vector for grids that have to be checked
      float psi = 0.0F;
      //Checking if the car is moving or parking
      if (movingVehicle){ //if vehicle is moving check the whole spline for occupiedgrids in the field around the vehicle
        maneuverSpline.interpolate(maneuverpos, s, sd, sdd);
        psi = std::atan2(sd.at(1),sd.at(0));
      }
      else { // if vehicle is parked only check the actual position
        psi = psiParkingVehicle;
      }
      //STEP 2: Calculating the Points p1, p2, p3, p4 which are located at corners of the vehicle outline
      //Front Right Bumper Corner
      Vector<float> p1 = Vector((CPCenter + CPLength / 2.0f) * std::cos(psi) + std::sin(psi) * CPWidth / 2.0f + s.at(0), (CPCenter + CPLength / 2.0f) * std::sin(psi) - (std::cos(psi) * CPWidth / 2.0f) + s.at(1));
      //Front Left Bumper Corner
      Vector<float> p2 = Vector((CPCenter + CPLength / 2.0f) * std::cos(psi) - std::sin(psi) * CPWidth / 2.0f + s.at(0), (CPCenter + CPLength / 2.0f) * std::sin(psi) + (std::cos(psi) * CPWidth / 2.0f) + s.at(1));
      //Rear Left Corner
      Vector<float> p3 = Vector(-(CPLength / 2.0f - CPCenter) * std::cos(psi) - std::sin(psi) * CPWidth / 2.0f + s.at(0), -(CPLength / 2.0f - CPCenter) * std::sin(psi) + std::cos(psi) * CPWidth / 2.0f + s.at(1));
      //Rear Right Corner
      Vector<float> p4 = Vector(-(CPLength / 2.0f - CPCenter) * std::cos(psi) + std::sin(psi) * CPWidth / 2.0f + s.at(0), -(CPLength / 2.0f - CPCenter) * std::sin(psi) - std::cos(psi) * CPWidth / 2.0f + s.at(1));
      psi = (psi /mbmad::Utils::pi) * 180 ;//psi in degree
      //Vector for saving the intersection between Vehicle Saftey Border and Grid
      std::vector<Vector<float>> intersectVect12;
      std::vector<Vector<float>> intersectVect34;
      std::vector<Vector<float>> intersectVect14;
      std::vector<Vector<float>> intersectVect23;
      //variables for saving lower and upper border
      std::size_t lower = 0;
      std::size_t upper = 0;
      //for negative psi
      if(psi<0){
        psi = 360 + psi;
      }
      //lower and upper border calculation
      lower = (psi/90);
      lower = lower * 90;
      upper = lower + 90;
      if (upper % 180 == 0) {//Area between 90-180 and 270-360 degrees
        //Defining the Corners of the Vehicle Outline in s2 relation to each other
        // e.g. lowerintersect23 is Point 2 or Point 3 which is smaller in s2 direction than the other
        // so if p2 = (2,3) and p3 = (4,8) then lowerintersect23 = p2.s.at(1) = 3 and upperintersect23 = p3.s.at(1) = 8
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
        if (p2.s.at(1)< p3.s.at(1)) {//for Case 4 in Area 270-360 degree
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
        else { //for Case 2 in Area 90-180 degree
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
        creatingGridlinesIntersection(lowerInterSect23,upperInterSect23, p2, p3, intersectVect23); //creatingGridlinesIntersection calculates the Intersetion points between Point p2 and p3
        creatingGridlinesIntersection(lowerInterSect14, upperInterSect14, p1, p4, intersectVect14);
        //FRONT & REAR
        creatingGridlinesIntersection(lowerInterSect12, upperInterSect12, p1, p2, intersectVect12);
        creatingGridlinesIntersection(lowerInterSect34, upperInterSect34, p3, p4, intersectVect34);
        //As result of creatingGrilines for all 4 lines around the vehicle 4 vectors with all intersections of these lines with the horizontal gridlines evolve
        //Now the gridelements which are missing in between the evaluated intersection gridelements are defined
        if (p4.s.at(1) <= p1.s.at(1)) { // Case 2
          checkHorizontalPointsToLeft(intersectVect14,intersectVect23, p1, p2, gridsToCheck);
          checkHorizontalPointsToRight(intersectVect12, intersectVect34, p1, p4, gridsToCheck);
        }
        else { // Case 4
          checkHorizontalPointsToLeft(intersectVect23, intersectVect14, p3, p4, gridsToCheck);
          checkHorizontalPointsToRight(intersectVect34, intersectVect12, p3, p2, gridsToCheck);
        }
      }
      //gridstoCheck now contains all gridelements building the surrounding boundary of the area of the vehicle
      // Area from 0-90 and 180-270 degree
      if (lower % 180 == 0) {
        //Defining the Corners of the Vehicle Outline in s2 relation to each other
        // e.g. lowerintersect23 is Point 2 or Point 3 which is smaller in s2 direction than the other
        // so if p2 = (2,3) and p3 = (4,8) then lowerintersect23 = p2.s.at(1) = 3 and upperintersect23 = p3.s.at(1) = 8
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
        creatingGridlinesIntersection(lowerInterSect23, upperInterSect23, p2, p3, intersectVect23);//creatingGridlinesIntersection calculates the Intersetion points between Point p2 and p3
        creatingGridlinesIntersection(lowerInterSect14, upperInterSect14, p1, p4, intersectVect14);
        //FRONT & REAR
        creatingGridlinesIntersection(lowerInterSect12, upperInterSect12, p1, p2, intersectVect12);
        creatingGridlinesIntersection(lowerInterSect34, upperInterSect34, p3, p4, intersectVect34);
        //As result of creatingGrilines for all 4 lines around the vehicle 4 vectors with all intersections of these lines with the horizontal gridlines evolve
        //Now the gridelements which are missing in between the evaluated intersection gridelements are defined
        if (p4.s.at(1) <= p1.s.at(1))  { //Case 1
          checkHorizontalPointsToRight(intersectVect23,intersectVect14, p2, p1, gridsToCheck);
          checkHorizontalPointsToLeft(intersectVect12, intersectVect34, p2, p3, gridsToCheck);
        }
        else  { //Case 3
          checkHorizontalPointsToRight(intersectVect14, intersectVect23, p4, p3, gridsToCheck);
          checkHorizontalPointsToLeft(intersectVect34, intersectVect12, p4, p1, gridsToCheck);
        }
      }
      //gridstoCheck now contains all gridelements building the surrounding boundary of the area of the vehicle

      //Defining all the missing grids inside the boundary evaluated with gridstocheck
      checkCompleteArea(gridsToCheck);
      //Differentation between parking and moving vehicle:
      //If the vehicle is moving the gridelements must be checked for occupancy since it should not drive into an occupied grid
      if (movingVehicle){
        for (std::size_t n=0; n<gridsToCheck.size();n++) {
          int i1 = gridsToCheck.at(n).s.at(0);
          int i2 = gridsToCheck.at(n).s.at(1);
          if (grid.isOccupied(i1,i2)) {
            occupiedGridsinArea.at(i1).at(i2) = true;
          }
        }
      }
      //if the vehicle is parked the evaluated gridelements must be occupied, so that the driving vehicle see this as an obstacle
      if (!movingVehicle){
        for (std::size_t n=0; n<gridsToCheck.size();n++) {
          int i1 = gridsToCheck.at(n).s.at(0);
          int i2 = gridsToCheck.at(n).s.at(1);
          occupiedGridsinArea.at(i1).at(i2) = true;
        }
      }
    }
    return occupiedGridsinArea;
  }

  /**
   * @brief setGrid occupied Grid Elements for a specified area for the Grid and the GridPlanner
   * @param[in] parkingCarPos Position of the parking vehicle [m, m]
   * @param[in] parkingCarPsi Yaw angle of the parking vehicle [rad]
   * @param[in] maneuverSpline default Maneuver
   */
  void setGrid(std::array<float,2> parkingCarPos, float parkingCarPsi, Spline & maneuverSpline){
    std::vector<std::vector<bool>> gridsParkingVehicle;
    //First define the gridelements which are shadowed by the parking vehicle
    //SafetyBoundary is set to 0.0F, since only the gridelements directly under the vehicle must be occupied
    gridsParkingVehicle = occupiedGridsinArea(maneuverSpline, 0.0F, false, parkingCarPos, parkingCarPsi); //setting grids occupied for a boundary of 0.0 m around the vehicle
    for (std::size_t x=0; x < Grid::S1Type::n; x++) {
      for (std::size_t y=0; y < Grid::S2Type::n; y++) {
        if (gridsParkingVehicle.at(x).at(y) == true) { //setting the gridelement to occupied if it beongs to the grids which should be occupied (information on which gridelements should be occupied comes from the function occupiedGridsinArea)
          gridPlanner.at(x,y) = 100;
          grid.at(x,y) = 100;
        }
      }
    }
  }

  /**
   * @brief checkGrid checks for occupied Grids in a specified Area
   * @param[in] maneuverSpline Spline of the driving maneuver
   * @param[in] safetyBoundaryhard Boundary distance for the hard safety validation [m]
   * @param[in] safetyBoundarysoft Boundary distance for the soft safety validation [m]
   * @param[in] safetyBoundary enum class which can be set to hard soft or none
   */
  void checkGrid(Spline& maneuverSpline, float safetyBoundaryhard, float safetyBoundarysoft,SafetyBoundary& safetyBoundary){
    safetyBoundary = SafetyBoundary::none;
    //this function evaluates if the gridelements the vehicle will be driving over are occupied
    //it is checked for an area which lays close around the vehicle with a boundary of the value safetyBoundaryhard
    std::vector<std::vector<bool>>  occupiedgridsHard(Grid::S1Type::n, std::vector<bool>(Grid::S2Type::n,false));
    occupiedgridsHard = occupiedGridsinArea(maneuverSpline, safetyBoundaryhard);
    for (std::size_t x = 0; x < Grid::S1Type::n; x++) {
      for (std::size_t y = 0; y < Grid::S2Type::n; y++) {
        if (occupiedgridsHard.at(x).at(y) == true) { //if one gridelement is occpied in the safeboundary distance the enum class safetyBoundary is set to hard
          safetyBoundary = SafetyBoundary::hard;
        }
      }
    }
    std::vector<std::vector<bool>>  occupiedgridsSoft(Grid::S1Type::n, std::vector<bool>(Grid::S2Type::n,false));
    if (safetyBoundary != SafetyBoundary::hard){ //only check for soft safetyBoundary if the hardsafety boundary is not fullfilled
      occupiedgridsSoft = occupiedGridsinArea(maneuverSpline, safetyBoundarysoft);
      for (std::size_t x = 0; x < Grid::S1Type::n; x++) {
        for (std::size_t y = 0; y < Grid::S2Type::n; y++) {
          if (occupiedgridsSoft.at(x).at(y) == true) {
            safetyBoundary = SafetyBoundary::soft;//if one gridelement is occupied in the safeboundary distance the enum class safetyBoundary is set to soft
          }
        }
      }
    }
  }
  //To understand this algorithm of the two following function it is very helpful to check the documentation "Seminararbeit SafeCorridor - Sandra Geisinger, Antonia Baumann"
  //Also for better understading check the example in the comment line starting at line 436 until 456
  //this function refers to the case, when there are gridelements missing to fill the boundary of the rectancle outline
  //this case evolves if the line has not a lot of intersections with the horizontal grid lines e.g. line Point2Point3 if the vehicle is driving to the right with a yaw angle of 270 degree
  // to evalute the gridelements missing one can look to the left or right from the gridelement which has been evaulated through the intersection
  /**
   * @brief checkHorizontalPointsToLeft checks if there are grid elements missing to the left
   * @param[in] intersectVectYlarger vector of intersection values for the line greater in s2 direction
   * @param[in] intersectVectYsmaller vector of intersection values for the line smaller in s2 direction
   * @param[in] pYlarger last Point of the line greater in s2 direction
   * @param[in] pYsmaller last Point of the line smaller in s2 direction
   * @param[out] vectorOfGrids returns all grid elements which form the boundary of the evaluated area
   */
  void checkHorizontalPointsToLeft(std::vector<Vector<float>> intersectVectYlarger, std::vector<Vector<float>> intersectVectYsmaller, Vector<float> pYlarger, Vector<float> pYsmaller, std::vector<Vector<int>> & vectorOfGrids)
  {
    intersectVectYlarger.push_back(pYlarger);
    intersectVectYsmaller.push_back(pYsmaller);
    //Evaluating the Vector with all gridelements
    for (std::size_t d = 1; d < intersectVectYlarger.size(); d++){ //for the one further in greater s2 direction
      //Now converting the grids from physical value into index value
      int16_t i1_0 = Grid::S1Type::v2q(intersectVectYlarger.at(d).s.at(0));
      int16_t i2_0 = Grid::S1Type::v2q(intersectVectYlarger.at(d).s.at(1));
      int16_t i1_1 = Grid::S1Type::v2q(intersectVectYlarger.at(d-1).s.at(0));
      int16_t i2_1 = Grid::S1Type::v2q(intersectVectYlarger.at(d-1).s.at(1));
      if (d==1) {// Check the points at d-1 to not miss them
        vectorOfGrids.push_back(Vector<int>(i1_1,i2_1));
      }
      //all other values are defined for d=1 until the size of the vector
      vectorOfGrids.push_back(Vector<int>(i1_0,i2_0));
      //now evaluate if grids are missing
      if (i1_1 - i1_0 > 1) {
        std::size_t numberFreeGrids = (i1_1 - i1_0) -1;
        for (std::size_t k = 0; k < numberFreeGrids; k++) {
          vectorOfGrids.push_back(Vector<int>(i1_1-(k+1),i2_1));
        }
      }
    }
    //Evaluating the Vector with all the intersection points
    for (std::size_t d = 1; d < intersectVectYsmaller.size(); d++) { //for the one further in the smaller s2 direction
      int16_t i1_0 = Grid::S1Type::v2q(intersectVectYsmaller[d].s[0]);
      int16_t i2_0 = Grid::S1Type::v2q(intersectVectYsmaller[d].s[1]);
      int16_t i1_1 = Grid::S1Type::v2q(intersectVectYsmaller[d-1].s[0]);
      int16_t i2_1 = Grid::S1Type::v2q(intersectVectYsmaller[d-1].s[1]);
      if (d==1) { // Check the points at d
        vectorOfGrids.push_back(Vector<int>(i1_1,i2_1));
      }
      if (d==intersectVectYsmaller.size()-1) {
        vectorOfGrids.push_back(Vector<int>(i1_0,i2_0));
      }
      if (d!=intersectVectYsmaller.size()-1 ) {
        vectorOfGrids.push_back(Vector<int>(i1_0,i2_0-1));
      }
      if (i1_1 - i1_0 > 1) { //Evaluating Missing grids
        std::size_t numberFreeGrids = (i1_1 - i1_0) -1;
        for (std::size_t k = 0; k < numberFreeGrids; k++) {
          vectorOfGrids.push_back(Vector<int>(i1_1-(k+1), i2_1));
        }
      }
    }
  }

  /**
   * @brief checkHorizontalPointsToRight checks if there are grid elements missing to the right
   * @param[in] intersectVectYlarger vector of intersection values for the line greater in s2 direction
   * @param[in] intersectVectYsmaller vector of intersection values for the line smaller in s2 direction
   * @param[in] pYlarger last Point of the line greater in s2 direction
   * @param[in] pYsmaller last Point of the line smaller in s2 direction
   * @param[out] vectorOfGrids returns all grid elements which form the boundary of the evaluated area
   */
  void checkHorizontalPointsToRight(std::vector<Vector<float>> intersectVectYlarger, std::vector<Vector<float>> intersectVectYsmaller, Vector<float> pYlarger, Vector<float> pYsmaller, std::vector<Vector<int>> & vectorOfGrids)
  {
    //define the vector (with the points and intersections) which is smaller or larger in s2 direction
    //e.g. if the intersectVect14 consists of (p4 = (0,1), (1,2), (3,3) , (5,4), p1 = (6,5)) and intersectVect23 consists of (p2 = (1,6) , (2,7), (4,8), (6,9), p3 = (7,10))
    //then intersectVectYlarger = intersectVect23 and intersectVectYsmaller = intersectVect14
    intersectVectYlarger.push_back(pYlarger);
    intersectVectYsmaller.push_back(pYsmaller);
    //Evaluating the Vector with all gridelements
    for (std::size_t d = 1; d < intersectVectYlarger.size(); d++) { //for the one further in greater y direction e.g. intersectVect23
      //Now converting the grids from physical value into index value
      int16_t i1_0 = Grid::S1Type::v2q(intersectVectYlarger.at(d).s.at(0));
      int16_t i2_0 = Grid::S1Type::v2q(intersectVectYlarger.at(d).s.at(1));
      int16_t i1_1 = Grid::S1Type::v2q(intersectVectYlarger.at(d-1).s.at(0));
      int16_t i2_1 = Grid::S1Type::v2q(intersectVectYlarger.at(d-1).s.at(1));
      if (d==1) { //Check the points at d
        //all other values are defined for d=1 until the size of the vector
        vectorOfGrids.push_back(Vector<int>(i1_1,i2_1));
      }
      vectorOfGrids.push_back(Vector<int>(i1_0,i2_0));
      if (i1_0 - i1_1 > 1) { //e.g.  d= 2 for intersectVect23 i1_1 = 2 (in index form)  i1_0 = 4 (in index form) i1_0 - i1_1 = 2 >1
        std::size_t numberFreeGrids = (i1_0 - i1_1) -1; //e.g. number of freegrids = 1
        for (std::size_t k = 0; k < numberFreeGrids; k++) { //e.g. k=0
          vectorOfGrids.push_back(Vector<int>(i1_1+(k+1),i2_1)); //i1_1+(k+1),i2_1 = 2 +(0+1), 7 = 3,7
        }
      }
    }
    //Evaluating the Vector with all the intersection points
    for (std::size_t d = 1; d < intersectVectYsmaller.size(); d++) { //for the one further in the smaller x direction
      int16_t i1_0 = Grid::S1Type::v2q(intersectVectYsmaller.at(d).s.at(0));
      int16_t i2_0 = Grid::S1Type::v2q(intersectVectYsmaller.at(d).s.at(1));
      int16_t i1_1 = Grid::S1Type::v2q(intersectVectYsmaller.at(d-1).s.at(0));
      int16_t i2_1 = Grid::S1Type::v2q(intersectVectYsmaller.at(d-1).s.at(1));
      if (d==1) { // Check if occupied at the points at d
        vectorOfGrids.push_back(Vector<int>(i1_1,i2_1));
      }
      if (d==intersectVectYsmaller.size()-1) {
        vectorOfGrids.push_back(Vector<int>(i1_0,i2_0));
      }
      if (d!=intersectVectYsmaller.size()-1 ) {
        vectorOfGrids.push_back(Vector<int>(i1_0,i2_0-1));
      }
      if (i1_0 - i1_1 > 1){ //Evaluating Missing grids
        std::size_t numberFreeGrids = (i1_0 - i1_1) -1;
        for (std::size_t k = 0; k < numberFreeGrids; k++){
          vectorOfGrids.push_back(Vector<int>(i1_1+(k+1),i2_1));
        }
      }
    }
  }

  /**
   * @brief checkCompleteArea finds all grid elements for the bounding box determined (vectorOfGrids)
   * @param[out] complete has all grid elements from the area of the bounding box
   */
  void checkCompleteArea(std::vector<Vector<int>> & complete) {
    //To find all gridelements which are inside the outlining rectangle
    //sorting the vector: sort from the smallest s1 value to the largest s1 value
    //if the s1 values are the same, then sort starting with the smaller s2 value to the larger s2 value
    std::sort(complete.begin(), complete.end());
    std::size_t upper = 0;
    std::size_t lower = 0;
    for (std::size_t j = 1; j<complete.size(); j++) {
      //comparing the two following s1 values if they are the same the gridelements are in the same colum
      //if the s1 values are not the same the column must be switched
      std::size_t x = complete.at(j).s.at(0);
      std::size_t xbefore = complete.at(j-1).s.at(0);
      if (x!=xbefore)  {
        //if the column is switched define the upper boundary of this colum
        upper = j;
        for (std::size_t k = lower+1; k<upper; k++){
          //now go through the whole column (all s1 values are the same, only the s2 values are different
          std::size_t y1 = complete.at(k).s.at(1);
          std::size_t y1before = complete.at(k-1).s.at(1);
          //Evaluate the two following s2 values in one column
          if (y1 - y1before > 1 ){ //if the following values differ more than one (e.g. 1,2,3,4,5 --> nothing missing 1,2,8,9 -->5 missing grids)
            std::size_t numberofgrids = y1 - y1before -1; //e.g. for the missing grids y1=8 y1before=2 --Y unberofgrids = 8-2-1 = 5
            for (std::size_t l=0;l<numberofgrids;l++){
              complete.push_back(Vector<int>(xbefore,y1before+l+1)); //pushback e.g. 3,4,5,6,7
            }
          }
        }
      }
      lower = upper; //now check the next column for missing grids
    }
  }

  /**
   * @brief creatingGridlinesIntersection determines all intersections for the sides and front and rear of the vehicle with the horizontal grid lines
   * @param[in] lowerInterSect in s2 direction smaller Point
   * @param[in] upperInterSect in s2 direction larger Point
   * @param[in] p_1 Point p1
   * @param[in] p_2 Point p2
   * @param[out] intersectVect has all Intersection Points of one line with the corresponding horizontal lines in this area
   */
  void creatingGridlinesIntersection(float lowerInterSect, float upperInterSect, Vector<float> p_1, Vector<float> p_2, std::vector<Vector<float>> & intersectVect) {
    //lower and upper border in cm
    std::size_t lowerbordercm = lowerInterSect*100+1;
    std::size_t upperbordercm = upperInterSect*100;
    int scaleGridS2 = Grid::S2Type::scale *100; //scale of grid in cm
    for (std::size_t j = lowerbordercm; j <= upperbordercm; j++){
      if ((j-1) % scaleGridS2 == 0){
        float n = static_cast<float>(j)/100.0F; //y-value of horizontal grid line from lowerborder to upperborder
        Vector<float> intersect = intersection(p_1, p_2, n); //calculate the intersection point
        intersectVect.push_back(intersect); //save intersection point
      }
    }
  }

private:
  Grid& grid;
  Grid& gridPlanner;

};

}

#endif // SAFETYVALIDATION_HPP
