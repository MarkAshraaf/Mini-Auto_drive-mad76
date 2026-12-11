/**
  * MODBAS
  * madmadbehavior
  * LocalPlannerNode
  *
  * Copyright (C) 2020, Frank Traenkle, http://www.modbas.de
  */

#include <cstdint>
#include <memory>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <boost/log/core.hpp>
#include <boost/log/expressions.hpp>
#include <boost/log/trivial.hpp>
#include <rclcpp/rclcpp.hpp>
#include <iostream>
#include <fstream>
#include <visualization_msgs/msg/marker_array.hpp>
#include <diagnostic_updater/diagnostic_updater.hpp>
#include "mbsafe/Platform.hpp"
#include "mbsafe/CheckpointSequence.hpp"
#include "mbsafe/CheckpointDeadlineMonitor.hpp"
#include "mbsafe/CheckpointJitterMonitor.hpp"
#include "mbsafe/Task.hpp"
#include "mbmadmsgs/msg/car_outputs_ext_list.hpp"
#include "mbmadmsgs/msg/drive_route.hpp"
#include "mbmadmsgs/msg/drive_maneuver.hpp"
#include "mbmadmsgs/srv/track_get_waypoints.hpp"
#include "mbmad/CarParameters24.hpp"
#include "mbmad/CheckpointGraph.hpp"
#include "mbmad/Spline.hpp"
//#include "SafeCorridor.hpp"
// with NDEBUG to deactivate assert()
//#define NDEBUG
#include <assert.h>
#include "Poly5TrajPlanner.hpp"
#include "Grid.hpp"
#include "Poly5PathPlanner.hpp"

namespace mbmad {
class Poly5LaneChangePlanner
{
private:
  int32_t nPaths {0};
  int32_t currentPath {0};
  Grid& m_grid;
  std::vector<mbmad::Poly5PathPlanner> paths;
  bool pathFound {false};
public:
  using ActionListType = std::array<float, 8>; // x0 = 2, xe = 0, step = 2/7
  Poly5LaneChangePlanner(Grid& grid) noexcept
    : m_grid{grid}
  {
    init();
    nPaths = static_cast<int32_t>(dxStarts.size()*dxEnds.size()+1);
    for (int32_t i = 0; i< nPaths; ++i) {
      paths.push_back(Poly5PathPlanner(m_grid));
    }
    //assert(nPaths==static_cast<int32_t>(paths.size()));
    //seems not necessary in C++ because paths as vector implemented
  }


  bool plan(const Vector<float>& s, const uint8_t& laneid0, const uint8_t& laneide, const float& kappaLimit, const std::array<std::shared_ptr<Spline>,2>& lanes, const float lookbackLength)
  {
    pathFound = false;
    // build laneidArr
    std::array<uint8_t,3> laneidArr {laneid0,laneide,laneid0};
    // dummy kappaMax, kappaGrid and gridValid
    float kappaMax {0.0F};
    bool kappaValid {false};
    bool gridValid {false};
    // debug xpose
    float xpose {0.0F};
    Poly5PathPlanner::BreaksType breaks {0};
    Poly5PathPlanner::ValsType vals {{{0}}};
    float dist {0.0F};
    std::array<float, Spline::dim> sArr {s.s.at(0), s.s.at(1)};
    if(currentPath >= 1){
//      std::cout<<std::endl<<"---------current path is "<<currentPath<<std::endl;
      // currentPath begin with 0
      paths.at(currentPath).validate(kappaLimit, kappaMax, kappaValid, gridValid);
      paths.at(currentPath).getPp(breaks, vals);
      // build spline
      //std::vector<uint32_t> segmentIds(breaks.size(), 0U);
      //Spline pp(breaks, paths.at(currentPath).getVals(vals,0), paths.at(currentPath).getVals(vals,1), segmentIds, false);    //std::cout<<std::endl<<"---------pathplanner constructor called--------------"<<std::endl;
      // build Spline and load points
      Spline pp;
      for (std::size_t i = 0; i<breaks.size(); ++i){
        pp.pushPoint(breaks.at(i), vals.at(i));
      }
      pp.computeCoefficients(Spline::BoundaryCondition::natural);
      pp.getNearest(sArr, xpose, dist);
      xpose -= lookbackLength;
      if(kappaValid && gridValid && (xpose+0.4F>=dxStarts.at(currentPath-1))&& (xpose+0.8F<=breaks.back())){
        pathFound = true;
//        std::cout<<std::endl<<"---------path Found will be returned--------------"<<std::endl;
        return pathFound;
      }
    }
      lanes.at(laneid0)->getNearest(sArr, xpose, dist);
      xpose -= lookbackLength;
      int32_t i {0}; // attention to different indexing with Matlab
      paths.at(0).planNoLaneChange(lanes.at(laneid0), xpose);
      //paths.at(0).getPp(breaks, vals);
      // currently dxArr not built

      for (auto it_d0 = dxStarts.begin(); it_d0!= dxStarts.end();++it_d0) {
        for (auto it_de = dxEnds.begin(); it_de!= dxEnds.end();++it_de) {
          i = i + 1;
          // build dxArr
          std::array<float, 3> dxArr {*it_d0, *it_de, *it_de};
          paths.at(i).plan(laneidArr, dxArr, lanes, xpose);
        }
      }
      for (int32_t i = 0; i< nPaths; ++i) {
        //std::cout<<std::endl<<"---------path "<<i<<" grid valid before: "<< gridValid<<" kappa valid before: "<<kappaValid<<std::endl;
        paths.at(i).validate(kappaLimit, kappaMax,kappaValid, gridValid);
        if (kappaValid&&gridValid){
          currentPath = i;
          pathFound = true;
          //std::cout<<std::endl<<"---------path found with "<<i<<std::endl;
          //paths.at(i).printPath();
          break;
        }
      }
//      std::cout<<std::endl<<"---------path planned--------------"<<std::endl;
      return pathFound;
    }

  bool getPath(Poly5PathPlanner::BreaksType& breaks, Poly5PathPlanner::ValsType& vals)
  {
    if (pathFound) {
      paths.at(currentPath).getPp(breaks, vals);
    }
    return pathFound;
  }
/*
  void testGrid()
  {
    std::cout<<"size of grid in LaneChangePlanner: "<<this->m_grid.getGriddata().size()<<std::endl;
  }
*/


private:
  ActionListType dxStarts {0.0F};
  std::array<float,1> dxEnds {0.75F};
  void init()
  {
    for (std::size_t i= 0; i<dxStarts.size();++i) {
      dxStarts.at(i) = 2.0F - i* 2.0F/7.0F;
    }
  }
};
}
