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
#include "Grid.hpp"
#include "OptimAStar.hpp"
#include "SafeCorridor.hpp"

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
    gridPlanner.init(shared_from_this());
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
  std::string plannerType = declare_parameter<std::string>("plannerType", "hybridastar");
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
  Grid grid;
  Grid gridPlanner;
  SafeCorridor safetyValidation { grid, gridPlanner };
  OptimAStar plannerHastar { gridPlanner };
  Spline maneuverSpline;
  std::vector<float> oldbreaks;
  uint64_t seqctr = 0ULL;
  std::mutex mutexPlan;
  std::condition_variable condvarPlan;
  bool notifyPlan { false };
  bool carLocated { false };
  std::shared_ptr<Spline> leftSpline { nullptr };
  std::shared_ptr<Spline> rightSpline  { nullptr };
  mbmadmsgs::msg::CarOutputsExt carOutputsExtMsg;
  mbmadmsgs::msg::DriveRoute routeMsg;
  mbsafe::Task<100000UL, 81> taskPlan { std::bind(&LocalPlannerNode::plan, this), 0L };
  std::array<float,2> parkingCarPos = { 0.0F}; //position of parking vehicle
  float parkingCarPsi= 0.0F; //psi of parking vehicle
  SafeCorridor::SafetyBoundary safetyBoundary; //Set to none by default
  float oldbreaksend = { 0.0F}; //breaksend from maneuver before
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
    if (ret == true && getWaypoints(routeMsg.segments, 0.0F, routeMsg.periodic, leftSpline) == false) {
      BOOST_LOG_TRIVIAL(error) << "Failed to retrieve left curb of route.";
      ret = false;
    }
    if (ret == true && getWaypoints(routeMsg.segments, 1.0F,  routeMsg.periodic, rightSpline) == false) {
      BOOST_LOG_TRIVIAL(error) << "Failed to retrieve right curb of route.";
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
    tracepoint(mbsafe, cp, seqctr, 0, NULL);
    notifyPlan = false;
    BOOST_LOG_TRIVIAL(debug) << "plan() entered and lock obtained";
    std::cout.flush();
    bool ret { false };
    //const int idxExtension { 7 }; // add arc length at start and end for path following control
    const int idxExtension = CarParameters::p()->idxExtension;
    //const float xExtension { static_cast<float>(idxExtension) * OptimNode::dx }; // add arc length at start and end for path following control
    const float xExtension = CarParameters::p()->xExtension;
    const int idxCurStartDiff { 24 }; // starting position of planning w.r.t. to current position
    const float xCurStartDiff { static_cast<float>(idxCurStartDiff) * OptimNode::dx }; // starting position of planning w.r.t. to current position
    std::array<float, Spline::dim> sd { 0.0F }; // dummy for interpolate
    std::array<float, Spline::dim> sdd { 0.0F }; // dummy for interpolate
    Vector<float> sStart { 0.0F, 0.0F };
    float psiStart { 0.0F };
    int idxPathCur { 0 }; // index of nearest waypoint on path w.r.t. current car position
    float xTrackStart { 0.0F }; // start arc length of planning on track
    int idxPathStart { 0 }; // start waypoint index of planning on path
    std::array<float, Spline::dim> sCur { carOutputsExtMsg.s.at(0), carOutputsExtMsg.s.at(1) };
    float dist { 0.0F }; // dummy
    if (maneuverSpline.breaks.empty()) { // TODO || routeMsg.periodic == false) {
      // this is the first call to planner
      // locate nearest point on left spline to current car position
      leftSpline->getNearest(sCur, xTrackStart, dist);
      xTrackStart -= xExtension;
      std::array<float, Spline::dim> slStart { 0.0F };
      std::array<float, Spline::dim> srStart { 0.0F };
      leftSpline->interpolate(xTrackStart, slStart, sd, sdd);
      rightSpline->interpolate(xTrackStart, srStart, sd, sdd);
      // compute center of left and right reference points
      sStart.s.at(0) = (slStart.at(0) + srStart.at(0)) * 0.5F;
      sStart.s.at(1) = (slStart.at(1) + srStart.at(1)) * 0.5F;
      psiStart = carOutputsExtMsg.psi;
      ret = true;
    } else {
      // maneuver has already been planned
      // shorten spline at beginning
      float xPathCur { 0.0F };
      idxPathCur = maneuverSpline.getNearestWaypoint(sCur, xPathCur, dist);
      if (idxPathCur < 0) {
        BOOST_LOG_TRIVIAL(error) << "maneuverSpline.getNearestWaypoint failed";
        std::cerr.flush();
      } else {
        // starting arc length of planning on spline
        float xPathStart = xPathCur + xCurStartDiff;
        idxPathStart = idxPathCur + idxCurStartDiff;
        // limit this arc length to end of current spline
        if (xPathStart > maneuverSpline.breaks.back()) {
          xPathStart = maneuverSpline.breaks.back();
          idxPathStart = static_cast<int>(maneuverSpline.breaks.size() - 1U);
        }
        std::array<float, Spline::dim> sStartArr { 0.0F };
        maneuverSpline.interpolate(xPathStart, sStartArr, sd, sdd);
        sStart.s.at(0) = sStartArr.at(0);
        sStart.s.at(1) = sStartArr.at(1);
        psiStart = std::atan2(sd.at(1), sd.at(0));
        // locate nearest point on left spline to current car position -> starting arc length on track
        leftSpline->getNearest(sStartArr, xTrackStart, dist);
        ret = true;
      }
    }

    if (ret) {
      // reference point on left and right curb
      std::array<float, Spline::dim> goalSl { 0.0F };
      std::array<float, Spline::dim> goalSr { 0.0F };
      const float xTrackEnd = xTrackStart + routeMsg.xref + xExtension;
      leftSpline->interpolate(xTrackEnd, goalSl, sd, sdd);
      rightSpline->interpolate(xTrackEnd, goalSr, sd, sdd);
      grid.reset(goalSl, goalSr);
      gridPlanner.reset(goalSl, goalSr);
      // occupy left and right curbs
      gridPlanner.sampleRouteCurb(leftSpline, 7); // resolution occupies more grid elements
      gridPlanner.sampleRouteCurb(rightSpline, 7);
      grid.sampleRouteCurb(leftSpline, 1);
      grid.sampleRouteCurb(rightSpline, 1);
//      grid.at(70,65) = 100; //for testing reason
//      grid.at(70,66) = 100;
//      grid.at(70,67) = 100;
      safetyValidation.setGrid(parkingCarPos, parkingCarPsi, maneuverSpline); //set Grid occupied at position of parking vehicle
      // plan path
      bool pathFound { false };
      if (plannerType == "hybridastar") {
        pathFound = plannerHastar.run(sStart, psiStart);
      } else {
        // TODO plannerFrenet.run(sStart, psiStart);
      }
      std::cout.flush();
      mbmadmsgs::msg::DriveManeuver msgManeuver;
      if (pathFound /*&& (safetyBoundary != SafeCorridor::SafetyBoundary::hard)*/) {
        std::vector<float> breaks;
        std::vector<float> s1;
        std::vector<float> s2;
        if (plannerType == "hybridastar") {
          plannerHastar.getPath(breaks, s1, s2);
        } else {
          // TODO plannerFrenet.getPath(breaks, s1, s2);
        }
        //BOOST_LOG_TRIVIAL(info) << "path found with length=" << std::setw(24) << std::scientific << breaks.back();
        std::vector<uint32_t> segmentIds(breaks.size(), 0U);
        std::cout.flush();
        maneuverSpline.replaceWaypoints(static_cast<std::size_t>(idxPathStart), breaks, s1, s2, segmentIds);
        // shorten path
        idxPathCur -= idxExtension;
        if (idxPathCur > 0) {
          maneuverSpline.popWaypoints(idxPathCur);
        }
        // interpolate spline
        maneuverSpline.computeCoefficients(Spline::BoundaryCondition::natural);
        std::vector<float> val0;
        maneuverSpline.getValVector(val0, 0U);
        std::vector<float> val1;
        maneuverSpline.getValVector(val1, 1U);
        tracepoint(mbsafe, cp, seqctr, 0, NULL);
        //Checking Safe Corridor
        //1cm hard Safety Boundary, 4cm soft Safety Boundary
        safetyValidation.checkGrid(maneuverSpline, 0.01F, 0.04F, safetyBoundary);
        tracepoint(mbsafe, cp, seqctr, 1, NULL);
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
        if (safetyBoundary == SafeCorridor::SafetyBoundary::hard || ! pathFound){
          BOOST_LOG_TRIVIAL(error) << "hard Safety Boundary could not be fulfilled, VEHICLE MUST STOP!";
          //pathFound = false;
          //break;
          msgManeuver.breaks = breaks;
          //msgManeuver.vmax = 0.0F;
        }
        breaks = msgManeuver.breaks;
        if (safetyBoundary == SafeCorridor::SafetyBoundary::soft){
          BOOST_LOG_TRIVIAL(info) << "soft Safety Boundary could not be fulfilled. ";
          //reference speed set to 0.2 m/s
          msgManeuver.vmax = 0.2F;
        }
      } else {
        BOOST_LOG_TRIVIAL(error) << "no path found, no new maneuver published";
        msgManeuver.vmax = 0.0F;
      }
      oldbreaks = maneuverSpline.breaks;
      pubManeuver->publish(msgManeuver);
      // publish grid to Rviz
      grid.publish(); // to publish the Grid of the Planner do: gridPlanner.publish
    }

    ++seqctr;
    BOOST_LOG_TRIVIAL(debug) << "plan() returned";
    std::cout.flush();
  }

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

