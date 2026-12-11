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
//#include "Grid.hpp"
//#include "OptimAStar.hpp"
//#include "SafeCorridor.hpp"
#include "Poly5TrajPlanner.hpp"
#include "Grid.hpp"
#include "Poly5PathPlanner.hpp"
#include "Poly5Lanechangeplanner.hpp"
#include "isvalid.h"

namespace mbmad
{

using namespace std::chrono_literals;

/**
* @brief The LocalPlannerNode C++ class
*/
class LocalPlannerNode : public rclcpp::Node
{
public:
  /**
   * @brief The only constructor which is called on class instantiation
   */
  LocalPlannerNode()
    : Node { "localplannernode", "/mad/car0" }
  {
    CarParameters::p()->setCarid(this->get_namespace());
    //    cpSeq.registerMonitor(std::shared_ptr<mbsafe::CheckpointMonitor>(&cpJitterMonReceive));
    diagUpdater.setHardwareID(get_name());
    diagUpdater.add("CheckpointSequence", this, &LocalPlannerNode::diagCheckpointSequence);
  }

  virtual ~LocalPlannerNode()
  {
    condvarPlan.notify_one();
    taskPlan.stop();
  }

  bool init()
  {
    boost::log::core::get()->set_filter(
          boost::log::trivial::severity >= boost::log::trivial::info
          );
    grid.init(shared_from_this());
    //gridPlanner.init(shared_from_this());
    rclcpp::QoS qosReliable { rclcpp::KeepLast(1) };
    qosReliable.reliable();
    subOutputs = create_subscription<mbmadmsgs::msg::CarOutputsExtList>(
          "/mad/locate/caroutputsext", qosReliable,
          std::bind(&LocalPlannerNode::outputsCallback, this, std::placeholders::_1));
    subRoute = create_subscription<mbmadmsgs::msg::DriveRoute>(
          "route", qosReliable,
          std::bind(&LocalPlannerNode::routeCallback, this, std::placeholders::_1));
    callbackGroup = create_callback_group(rclcpp::CallbackGroupType::MutuallyExclusive);
    clientWaypoints = create_client<mbmadmsgs::srv::TrackGetWaypoints>("/mad/get_waypoints",
                                                                       rmw_qos_profile_services_default,
                                                                       callbackGroup);
    pubManeuver = create_publisher<mbmadmsgs::msg::DriveManeuver>("maneuver", qosReliable);
    pubPath = create_publisher<visualization_msgs::msg::Marker>("path", qosReliable);
    taskPlan.start();
    return true;
  }

private:
  std::string plannerType = declare_parameter<std::string>("plannerType", "poly5");
  const float dx { 0.1F }; // sampling step size of curb path [ m ]
  mbsafe::CheckpointSequence cpSeq { *this, CheckpointGraph::lastCheckpoint };
  //  mbsafe::CheckpointJitterMonitor cpJitterMonReceive { *this, cpSeq,
  //                                    CheckpointGraph::Checkpoint::BehaviorStart,
  //                                    0.5 * static_cast<double>(mbmad::CarParameters::p()->Tva),
  //                                    1.5 * static_cast<double>(mbmad::CarParameters::p()->Tva) };
  diagnostic_updater::Updater diagUpdater { get_node_base_interface(),
        get_node_logging_interface(), get_node_parameters_interface(),
        get_node_timers_interface(), get_node_topics_interface(),
        1.0 };
  rclcpp::Subscription<mbmadmsgs::msg::CarOutputsExtList>::SharedPtr subOutputs;
  rclcpp::Subscription<mbmadmsgs::msg::DriveRoute>::SharedPtr subRoute;
  rclcpp::CallbackGroup::SharedPtr callbackGroup;
  rclcpp::Client<mbmadmsgs::srv::TrackGetWaypoints>::SharedPtr clientWaypoints;
  rclcpp::Publisher<mbmadmsgs::msg::DriveManeuver>::SharedPtr pubManeuver;
  rclcpp::Publisher<visualization_msgs::msg::Marker>::SharedPtr pubPath;
  static constexpr float P_p_rear_1 { -0.034F };
  static constexpr float P_p_c_1 { 0.167F };
  static constexpr float P_p_c_2 { 0.083F };
  static constexpr float safetyMargin {8e-3F};
  Grid grid {P_p_rear_1, P_p_c_1 + safetyMargin, P_p_c_2 + safetyMargin};
  //Grid gridPlanner;
  //SafeCorridor safetyValidation { grid, gridPlanner };
  //OptimAStar plannerHastar { gridPlanner };
  Poly5LaneChangePlanner plannerPoly5 {grid};
  Spline maneuverSpline;
  //std::vector<float> oldbreaks;
  uint64_t seqctr = 0ULL;
  std::mutex mutexPlan;
  std::condition_variable condvarPlan;
  bool notifyPlan { false };
  bool carLocated { false };
  std::shared_ptr<Spline> leftSpline { nullptr };
  std::shared_ptr<Spline> rightSpline  { nullptr };
  std::shared_ptr<Spline> leftLane { nullptr };
  std::shared_ptr<Spline> rightLane  { nullptr };
  mbmadmsgs::msg::CarOutputsExt carOutputsExtMsg;
  mbmadmsgs::msg::DriveRoute routeMsg;
  mbsafe::Task<230000UL, 81> taskPlan { std::bind(&LocalPlannerNode::plan, this), 0L };
  std::array<float,2> parkingCarPos = { 0.0F}; //position of parking vehicle
  float parkingCarPsi= 0.0F; //psi of parking vehicle
  //SafeCorridor::SafetyBoundary safetyBoundary; //Set to none by default
  //float oldbreaksend = { 0.0F}; //breaksend from maneuver before
  /**
  * @brief callback for /mad/locate/caroutputslist topic
  * @param[in] msg The ROS message
  */
  void outputsCallback(const mbmadmsgs::msg::CarOutputsExtList::SharedPtr msgList)
  {
    BOOST_LOG_TRIVIAL(debug) << "outputsCallback() entered";
    std::cout.flush();
    cpSeq.init(msgList->cpseq);

    carLocated = false;
    for (auto& msg : msgList->list) {
      if (msg.carid == CarParameters::p()->carid
          && !(msg.prob < 1.0F)) {
        carLocated = true;
        carOutputsExtMsg = msg;
        if (maneuverSpline.breaks.empty() == false && routeMsg.periodic) {
          // maneuver has already been planned, replan
          {
            std::unique_lock<std::mutex> lock(mutexPlan);
            notifyPlan = true;
          }
          condvarPlan.notify_one();
        }
        break;
      }
    }
    for (auto& msg : msgList->list) {
      if (msg.carid == 1 && !(msg.prob < 1.0F)) { // vehicle with ID=1 is parking
        parkingCarPos.at(0) = msg.s.at(0);
        parkingCarPos.at(1) = msg.s.at(1);
        parkingCarPsi = msg.psi;
      }
    }

    BOOST_LOG_TRIVIAL(debug) << "outputsCallback() returns";
    std::cout.flush();
  }

  /**
  * @brief callback for /mad/car0/route topic
  * @param[in] msg The ROS message
  */
  void routeCallback(const mbmadmsgs::msg::DriveRoute::SharedPtr msg)
  {
    bool ret { true };

    routeMsg = *msg;
    BOOST_LOG_TRIVIAL(info) << "routeCallback() entered";
    std::cout.flush();
    if (carLocated == false) {
      BOOST_LOG_TRIVIAL(error) << "Car has not been located.";
      ret = false;
    }
    /*
    if (ret == true && getWaypoints(routeMsg.segments, 0.0F, routeMsg.periodic, leftSpline) == false) {
      BOOST_LOG_TRIVIAL(error) << "Failed to retrieve left curb of route.";
      ret = false;
    }
    if (ret == true && getWaypoints(routeMsg.segments, 1.0F,  routeMsg.periodic, rightSpline) == false) {
      BOOST_LOG_TRIVIAL(error) << "Failed to retrieve right curb of route.";
      ret = false;
    }
    */
    if (ret == true && getWaypoints(routeMsg.segments, 1.0F, routeMsg.periodic, leftSpline) == false) {
          BOOST_LOG_TRIVIAL(error) << "Failed to retrieve left curb of route.";
          BOOST_LOG_TRIVIAL(debug) <<  "left curb of route sucessfully retrieved.";
          ret = false;
    }
    if (ret == true && getWaypoints(routeMsg.segments, 0.0F,  routeMsg.periodic, rightSpline) == false) {
          BOOST_LOG_TRIVIAL(error) << "Failed to retrieve right curb of route.";
          ret = false;
    }
    if (ret == true && getWaypoints(routeMsg.segments, 0.65F, routeMsg.periodic, leftLane) == false) {
          BOOST_LOG_TRIVIAL(error) << "Failed to retrieve left lane of route.";
          ret = false;
    }
    if (ret == true && getWaypoints(routeMsg.segments, 0.25F,  routeMsg.periodic, rightLane) == false) {
          BOOST_LOG_TRIVIAL(error) << "Failed to retrieve right lane of route.";
          ret = false;
    }
    if (ret == true) {
      {
        std::unique_lock<std::mutex> lock(mutexPlan);
        notifyPlan = true;
      }
      condvarPlan.notify_one();
    } else {
      BOOST_LOG_TRIVIAL(error) << "Error occured in routeCallback. No maneuver planned.";
    }
    BOOST_LOG_TRIVIAL(debug) << "routeCallback() returned";
    std::cout.flush();
  }

  /**
  * @brief plans maneuver
  */
  void plan()
  {
    std::unique_lock<std::mutex> lock(mutexPlan);
    condvarPlan.wait(lock, [&]{return !mbsafe::Platform::isRunning() || notifyPlan;});
    if (!mbsafe::Platform::isRunning()) {
      return;
    }
    ++seqctr;
    tracepoint(mbsafe, cp, seqctr, 20);
    notifyPlan = false;
    BOOST_LOG_TRIVIAL(debug) << "plan() entered and lock obtained";
    std::cout.flush();
    // set occupancy grids of tracks
    grid.path(leftSpline,true);
    grid.path(rightSpline,true);
    grid.storeStatic();
    // set occupancy grid car 1
    Vector<float> sCar1 {parkingCarPos.at(0), parkingCarPos.at(1)};
    grid.updateDynamic(sCar1, parkingCarPsi);
    //grid.gridInfo();
    //Vector sCur {carOutputsExtMsg.s};
    // test case: start point
    //Vector<float> sCur {2.45F, 0.35F};
    //Vector<float> sCur {0.4F, 0.4F};
      //Vector<float> sCur {1.0F, 1.6F};
    Vector<float> sCur { carOutputsExtMsg.s.at(0), carOutputsExtMsg.s.at(1) };
    float kappaMax {std::tan(mbmad::CarParameters::p()->deltaMax)/mbmad::CarParameters::p()->l};
    std::array<std::shared_ptr<Spline>,2> lanes {rightLane, leftLane};
    // dummy for plan()
    Poly5PathPlanner::BreaksType breaks;
    Poly5PathPlanner::ValsType vals;
    bool pathFound {false};
    //printLane(leftLane);
    if (plannerType == "poly5") {
      pathFound = plannerPoly5.plan(sCur, 0U, 1U, kappaMax, lanes, 2.0F*mbmad::CarParameters::p()->l);
    } else {
      // TODO plannerFrenet.run(sStart, psiStart);
    }
    std::cout.flush();
    mbmadmsgs::msg::DriveManeuver msgManeuver;
    if (pathFound /*&& (safetyBoundary != SafeCorridor::SafetyBoundary::hard)*/) {
      if (plannerType == "poly5") {
        //plannerHastar.getPath(breaks, s1, s2);
        plannerPoly5.getPath(breaks, vals);
      } else {
        // TODO plannerFrenet.getPath(breaks, s1, s2);
      }
      //BOOST_LOG_TRIVIAL(info) << "path found with length=" << std::setw(24) << std::scientific << breaks.back();
      //std::vector<uint32_t> segmentIds(breaks.size(), 0U);
      std::cout.flush();
      // new in poly5planner, replaceWayPoints not used to build spline
      // load points in maneuverSpline
      //std::cout<<std::endl<<"---------print path in MsgManeuver--------"<<std::endl;
      // load waypoints in maneuverSpline
      std::size_t len = breaks.size();
      maneuverSpline.breaks.resize(len);
      maneuverSpline.vals.resize(len);
      maneuverSpline.segmentIds.resize(len);
      for (std::size_t idx = 0; idx < len; ++idx) {
        maneuverSpline.breaks.at(idx) = breaks.at(idx);
        maneuverSpline.vals.at(idx) = vals.at(idx);
      }
      // shorten path
      /*idxPathCur -= idxExtension;
         *             if (idxPathCur > 0) {
         *               maneuverSpline.popWaypoints(idxPathCur);
         *             }*/
      // interpolate spline
      maneuverSpline.computeCoefficients(Spline::BoundaryCondition::natural);
      /*std::vector<float> val0;
         *             maneuverSpline.getValVector(val0, 0U);
         *             std::vector<float> val1;
         *             maneuverSpline.getValVector(val1, 1U);*/
      //tracepoint(mbsafe, cp, seqctr, 0);
      //Checking Safe Corridor
      //1cm hard Safety Boundary, 4cm soft Safety Boundary
      //safetyValidation.checkGrid(maneuverSpline, 0.01F, 0.04F, safetyBoundary);
      tracepoint(mbsafe, cp, seqctr, 21);
      std::cout.flush();
      msgManeuver.carid = routeMsg.carid;
      // TODO: coefsreceived
      msgManeuver.breaks = maneuverSpline.breaks;
      maneuverSpline.getValVector(msgManeuver.s1, 0U);
      maneuverSpline.getValVector(msgManeuver.s2, 1U);
      msgManeuver.periodic = false;
      msgManeuver.vmax = routeMsg.vmax;
      msgManeuver.type = msgManeuver.TYPE_PATHFOLLOW;
      msgManeuver.xref = routeMsg.xref;
      msgManeuver.lapcount = 0;
      /*if (safetyBoundary == SafeCorridor::SafetyBoundary::hard || ! pathFound){
                        BOOST_LOG_TRIVIAL(error) << "hard Safety Boundary could not be fulfilled, VEHICLE MUST STOP!";
                        pathFound = false;
                        break;
                        msgManeuver.breaks = breaks;
                        msgManeuver.vmax = 0.0F;
                      }
                      breaks = msgManeuver.breaks;
                      if (safetyBoundary == SafeCorridor::SafetyBoundary::soft){
              BOOST_LOG_TRIVIAL(info) << "soft Safety Boundary could not be fulfilled. ";
              //reference speed set to 0.2 m/s
              msgManeuver.vmax = 0.2F;
            }*/
    } else {
      BOOST_LOG_TRIVIAL(error) << "no path found, no new maneuver published";
      msgManeuver.vmax = 0.0F;
    }
    //oldbreaks = maneuverSpline.breaks;
    pubManeuver->publish(msgManeuver);
    // publish grid to Rviz
    grid.publish(); // to publish the Grid of the Planner do: gridPlanner.publish
    BOOST_LOG_TRIVIAL(debug) << "plan() returned";
    std::cout.flush();
  }

  /*
  void splineTest(const std::shared_ptr<Spline>& lane)
  {
    std::array<float, Spline::dim> y {2.0F,0.35F};
    float x;
    float dist;
    lane->getNearest(y, x, dist);
    std::array<float, Spline::dim> r;
    std::array<float, Spline::dim> rd;
    std::array<float, Spline::dim> rdd;
    lane->interpolate(x, r,rd,rdd);
    std::cout<<std::endl<<"---------input getNearest: "<<y.at(0)<<" "<<y.at(1)<<std::endl<<
               " with arc length: "<<x<<std::endl<<" interpolated coordinates: "<<r.at(0)<<" "<<r.at(1)<<std::endl;
  }
  void printLane(const std::shared_ptr<Spline>& lane)
  {
    std::vector<float> val0;
    std::vector<float> val1;
    lane->getValVector(val0,0);
    lane->getValVector(val1,1);
    std::cout<<"---------val0 of lane"<<std::endl;
    for(size_t idx= 0; idx<val0.size();++idx){
      std::cout<<val0.at(idx)<<std::endl;
    }
    std::cout<<"---------val1 of lane"<<std::endl;
    for(size_t idx= 0; idx<val1.size();++idx){
      std::cout<<val1.at(idx)<<std::endl;
    }

  }
  */

  /**
   * @brief getWaypoints service client. This function is not reentrant.
   */
  bool getWaypoints(const mbmadmsgs::msg::DriveRoute::_segments_type& segments, const float alpha, const bool periodic,
                    std::shared_ptr<Spline>& spline)
  {
    bool ret { false };
    static bool received { false };
    static std::mutex mutex; // static variables required because getWaypoints may terminate before wait_for returns
    static std::condition_variable condvar;
    static mbmadmsgs::srv::TrackGetWaypoints::Response::SharedPtr resp;

    received = false;
    if (clientWaypoints->wait_for_service(10ms)) {
      mbmadmsgs::srv::TrackGetWaypoints::Request::SharedPtr req =
          std::make_shared<mbmadmsgs::srv::TrackGetWaypoints::Request>();
      req->segment_sequence = segments;
      req->alpha = alpha;
      req->dx = dx;
      auto callback = [&](rclcpp::Client<mbmadmsgs::srv::TrackGetWaypoints>::SharedFuture respFuture)
      {
        {
          std::lock_guard<std::mutex> lock(mutex);
          resp = respFuture.get();
          received = true;
        }
        condvar.notify_one();
      };
      auto futureRes = clientWaypoints->async_send_request(req, callback);
      // wait for future callback
      std::unique_lock<std::mutex> lock(mutex);
      if (condvar.wait_for(lock, 20000ms, [&]{return received;}) != true) {
        BOOST_LOG_TRIVIAL(error) << "Timeout in waiting for response of service /mad/get_waypoints";
      } else {
        spline = std::make_shared<Spline>(resp->breaks, resp->s1, resp->s2, resp->segments, periodic);
        ret = true;
      }
    } else {
      BOOST_LOG_TRIVIAL(error) << "Timeout in waiting for service /mad/get_waypoints failed";
    }
    if (ret == false) {
      BOOST_LOG_TRIVIAL(error) << "Service call to /mad/get_waypoints failed";
    }
    return ret;
  }

  void diagCheckpointSequence(diagnostic_updater::DiagnosticStatusWrapper& stat)
  {
    cpSeq.health().diag(stat);
  }

};

}

int main(int argc, char **argv)
{
  rclcpp::init(argc, argv);
  if (mbsafe::Platform::init(1000ULL, false, false)
      && mbsafe::Platform::setPrio(SCHED_FIFO, 90)
      && mbsafe::Platform::prefaultStack<1000ULL>()) {
    rclcpp::executors::MultiThreadedExecutor executor;
    std::shared_ptr<mbmad::LocalPlannerNode> node = std::make_shared<mbmad::LocalPlannerNode>();
    executor.add_node(node);
    if (node->init()) {
      executor.spin();
    }
    mbsafe::Platform::exit();
  }
  rclcpp::shutdown();

  return EXIT_SUCCESS;
}

