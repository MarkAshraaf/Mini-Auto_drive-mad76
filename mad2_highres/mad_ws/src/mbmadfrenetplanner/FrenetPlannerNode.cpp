/**
  * MODBAS
  * mbmadfrenetplanner
  * FrenetPlannerNode
  *
  * Copyright (C) 2020, Frank Traenkle, http://www.modbas.de
  */

#include <cstdint>
#include <memory>
#include <thread>
#include <mutex>
#include <chrono>
#include <condition_variable>
#include <boost/log/core.hpp>
#include <boost/log/expressions.hpp>
#include <boost/log/trivial.hpp>
#include <rclcpp/rclcpp.hpp>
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
#include "mbmadmsgs/msg/car_inputs.hpp"
#include "mbmadmsgs/srv/track_get_waypoints.hpp"
#include "mbmad/CarParameters24.hpp"
#include "mbmad/CheckpointGraph.hpp"
#include "mbmad/Spline.hpp"

#include "Planner.h"
#include "Grid.hpp"
#include "Utils.hpp"

#define NUMBER_SPLINE_COEFS 4

namespace mbmad
{

using namespace std::chrono_literals;

/**
* @brief The FrenetPlannerNode C++ class
*/
class FrenetPlannerNode : public rclcpp::Node
{
public:
  /**
   * @brief The only constructor which is called on class instantiation
   */
  FrenetPlannerNode()
    : Node { "frenetplannernode", "/mad/car0" }
  {
  //    cpSeq.registerMonitor(std::shared_ptr<mbsafe::CheckpointMonitor>(&cpJitterMonReceive));
    diagUpdater.setHardwareID(get_name());
    diagUpdater.add("CheckpointSequence", this, &FrenetPlannerNode::diagCheckpointSequence);
  }

  bool init()
  {
    boost::log::core::get()->set_filter(
            boost::log::trivial::severity >= boost::log::trivial::debug
            );

    grid.init(shared_from_this());

    planner.initialize();
    rclcpp::QoS qosBestEffort { rclcpp::KeepLast(1) };
    qosBestEffort.best_effort();
    rclcpp::QoS qosReliable { rclcpp::KeepLast(1) };
    qosReliable.reliable();

    // Subscriptions
    subOutputs = create_subscription<mbmadmsgs::msg::CarOutputsExtList>(
          "/mad/locate/caroutputsext", qosBestEffort,
          std::bind(&FrenetPlannerNode::outputsCallback, this, std::placeholders::_1));
    subCarInputs = create_subscription<mbmadmsgs::msg::CarInputs>("carinputs", qosBestEffort,
      std::bind(&FrenetPlannerNode::carInputsCallback, this, std::placeholders::_1));
    subRoute = create_subscription<mbmadmsgs::msg::DriveRoute>(
          "route", qosReliable,
          std::bind(&FrenetPlannerNode::routeCallback, this, std::placeholders::_1));
    callbackGroup = create_callback_group(rclcpp::callback_group::CallbackGroupType::MutuallyExclusive);
    clientWaypoints = create_client<mbmadmsgs::srv::TrackGetWaypoints>("/mad/get_waypoints",
                                                                       rmw_qos_profile_services_default,
                                                                       callbackGroup);

    // Publishers
    pubManeuver = create_publisher<mbmadmsgs::msg::DriveManeuver>("maneuver", qosReliable);
    pubPath = create_publisher<visualization_msgs::msg::Marker>("path", qosReliable);

    // plan step
    timer_ = this->create_wall_timer(50ms, std::bind(&FrenetPlannerNode::planStep, this));

    BOOST_LOG_TRIVIAL(info) << "new node initialized!";
    return true;
  }

private:
  const float dx { 0.1F }; // sampling step size of curb path [ m ]
  mbsafe::CheckpointSequence cpSeq { *this, CheckpointGraph::lastCheckpoint };
  mbsafe::CheckpointJitterMonitor cpJitterMonReceive { *this, cpSeq,
                                    CheckpointGraph::Checkpoint::BehaviorStart,
                                    0.5 * static_cast<double>(mbmad::CarParameters::p()->Tva),
                                    1.5 * static_cast<double>(mbmad::CarParameters::p()->Tva) };
  diagnostic_updater::Updater diagUpdater { get_node_base_interface(),
        get_node_logging_interface(), get_node_parameters_interface(),
        get_node_timers_interface(), get_node_topics_interface(),
        1.0 };
  rclcpp::Subscription<mbmadmsgs::msg::CarOutputsExtList>::SharedPtr subOutputs;
  rclcpp::Subscription<mbmadmsgs::msg::DriveRoute>::SharedPtr subRoute;
  rclcpp::Subscription<mbmadmsgs::msg::CarInputs>::SharedPtr subCarInputs;
  rclcpp::callback_group::CallbackGroup::SharedPtr callbackGroup;
  rclcpp::Client<mbmadmsgs::srv::TrackGetWaypoints>::SharedPtr clientWaypoints;
  rclcpp::Publisher<mbmadmsgs::msg::DriveManeuver>::SharedPtr pubManeuver;
  rclcpp::Publisher<visualization_msgs::msg::Marker>::SharedPtr pubPath;
  Grid grid;
  
  PlannerModelClass planner;
  Spline maneuverSpline;

  std::mutex planningMutex;
  bool carLocated { false };
  std::shared_ptr<Spline> leftSpline { nullptr };
  std::shared_ptr<Spline> rightSpline  { nullptr };
  std::shared_ptr<Spline> centerSpline  { nullptr };
  mbmadmsgs::msg::CarOutputsExt carOutputsExtMsg;
  mbmadmsgs::msg::DriveRoute routeMsg;
  mbmadmsgs::msg::CarInputs carInputsMsg;

  // main timer for planning
  bool carOutputsReceived{ false };
  bool routeReceived{ false };
  bool carInputsReceived{ false };
  rclcpp::TimerBase::SharedPtr timer_;


  void planStep(){
    // Timer callback for planning
    
    if (carOutputsReceived && routeReceived && carInputsReceived) {
        // plan only if all required msgs are received
        BOOST_LOG_TRIVIAL(info) << "planning...";
        auto start = std::chrono::high_resolution_clock::now(); // Record start time
        plan();
        auto finish = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> elapsed = finish - start;
        BOOST_LOG_TRIVIAL(info) << "Planning took: " << elapsed.count() << " s\n";
        carOutputsReceived = false;
        carInputsReceived = false;
    } else {
        BOOST_LOG_TRIVIAL(info) << "inputs are incomplete!";
    }
    
  }

  /**
  * @brief callback for /mad/locate/caroutputslist topic
  * @param[in] msg The ROS message
  */
  void outputsCallback(const mbmadmsgs::msg::CarOutputsExtList::SharedPtr msgList)
  {
    BOOST_LOG_TRIVIAL(info) << "CarOutputs received.";
    cpSeq.init(msgList->cpseq);
    cpSeq.update(CheckpointGraph::Checkpoint::BehaviorStart);
    carLocated = false;
    for (auto& msg : msgList->list) {
      if (msg.carid == CarParameters::p()->carid
          && !(msg.prob < 1.0F)) {
        carLocated = true;
        carOutputsExtMsg = msg;
        carOutputsReceived = true;
        if (maneuverSpline.breaks.empty() == false && routeMsg.periodic) {
          // maneuver has already been planned, replan
          //plan(routeMsg);
        }
        break;
      }
    }
  }


 /**
  * @brief callback for /mad/locate/caroutputslist topic
  * @param[in] msg The ROS message
  */
  void carInputsCallback(const mbmadmsgs::msg::CarInputs::SharedPtr msg)
  {
    BOOST_LOG_TRIVIAL(info) << "CarInputs received.";
    carInputsMsg = *msg;
    carInputsReceived = true;
  }

  /**
  * @brief callback for /mad/car0/route topic
  * @param[in] msg The ROS message
  */
  void routeCallback(const mbmadmsgs::msg::DriveRoute::SharedPtr msg)
  {
    bool ret { true };

    routeMsg = *msg;
    BOOST_LOG_TRIVIAL(info) << "routeCallback entered";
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
    if (ret == true && getWaypoints(routeMsg.segments, 0.5F,  routeMsg.periodic, centerSpline) == false) {
      BOOST_LOG_TRIVIAL(error) << "Failed to retrieve center curb of route.";
      ret = false;
    }
    if (ret == true) {
      // plan(routeMsg);
      routeReceived = true;
    } else {
      BOOST_LOG_TRIVIAL(error) << "Error occured in routeCallback. No maneuver planned.";
    }
    std::cout.flush();
  }

  void fill_planner_inputs(float vref, const Spline reference_path,
                           const float s1, const float s2, const float v, const float psi)
  {

    PlannerModelClass::ExtU_Planner_T planner_inputs;

    MANEUVER global_route;

    global_route.vmax = vref;

    // dummy fill
    global_route.isnew = true;
    global_route.type = 3;         // path follow
    global_route.xManeuverEnd = 4; //same as in Simulink

    planner_inputs.route = global_route;

    SPLINE center_line;

    int num_spline_breaks = reference_path.breaks.size();
    int num_segments = num_spline_breaks - 1;

    center_line.breakslen = num_spline_breaks;

    int pts_nrows = 3;
    int pts_ncols = 256;

    // fill points
    for (int i = 0; i < num_spline_breaks; i++)
    {
      center_line.points[matrix_indices_to_column_major_index(pts_nrows, pts_ncols, 0, i)] = reference_path.breaks[i];
      center_line.points[matrix_indices_to_column_major_index(pts_nrows, pts_ncols, 1, i)] = reference_path.vals[i][0];
      center_line.points[matrix_indices_to_column_major_index(pts_nrows, pts_ncols, 2, i)] = reference_path.vals[i][1];

      center_line.segments[i] = reference_path.segmentIds[i];
    }

    // fill coefficients
    int coefs_nrows = 512;

    int ncoefs = NUMBER_SPLINE_COEFS;

    for (int i = 0; i < num_segments; i++)
    {
      for (int c = 0; c < ncoefs; c++)
      {
        auto coef_value_dim1 = reference_path.coefs[i][0][ncoefs-1-c];
        auto coef_value_dim2 = reference_path.coefs[i][1][ncoefs-1-c];

        auto index_coef_dim1 = matrix_indices_to_column_major_index(coefs_nrows, ncoefs, i * 2, c);
        auto index_coef_dim2 = matrix_indices_to_column_major_index(coefs_nrows, ncoefs, i * 2 + 1, c);

        center_line.coefs[index_coef_dim1] = coef_value_dim1;
        center_line.coefs[index_coef_dim2] = coef_value_dim2;
      }
    }

    // TODO: check for boundary condition
    center_line.periodic = true;

    planner_inputs.center_line = center_line;
    
    /* // some artificial obstacles
    grid.rectangle(80, 0, 5, 13);
    grid.rectangle(120, 50, 5, 5);
    grid.rectangle(80, 80, 5, 5);
    */

    const int grid_nrows {mbmad::Grid::S2Type::n};
    const int grid_ncols {mbmad::Grid::S1Type::n};
    for (int i1 = 0; i1 < grid_ncols; i1++)
    {
      for (int i2 = 0; i2 < grid_nrows; i2++)
      {   
          // matlab's origin of occupancy-grid is left-bottom, thus grid_nrows - i2
          auto r = grid_nrows - i2;
          int matlab_idx = matrix_indices_to_column_major_index(grid_nrows, grid_ncols, r, i1);
          planner_inputs.grid[matlab_idx] = false; // clean all cells

          auto x = grid.isOccupied(i1, i2);
          if (x){
              planner_inputs.grid[matlab_idx] = true;
            }
      }
    }

    planner_inputs.resolution = 0.02;

    CAROUTPUTSEXT carinfo;

    carinfo.s1 = s1;
    carinfo.s2 = s2;
    carinfo.v = v;
    carinfo.psi = psi;
    planner_inputs.caroutputsext = carinfo;

    CARINPUTS carinputs;
    //carinputs.cmd = carInputsMsg.cmd;
    //carinputs.pedals = carInputsMsg.pedals;
    carinputs.steering = carInputsMsg.steering;
    //carinputs.steering = 0;

    planner_inputs.steering = carinputs;

    planner.setExternalInputs(&planner_inputs);
  }

  /**
  * @brief plans maneuver
  */
  void plan()
  {
    std::lock_guard<std::mutex> lock(planningMutex);
    bool ret { true };
    const float xExtension { 0.2F }; // add arc length at start and end for path following control
    std::array<float, Spline::dim> sd { 0.0F }; // dummy for interpolate
    std::array<float, Spline::dim> sdd { 0.0F }; // dummy for interpolate
    Vector<float> startS { 0.0F, 0.0F };
    float x0 { 0.0F };
    std::array<float, Spline::dim> s0 { carOutputsExtMsg.s.at(0), carOutputsExtMsg.s.at(1)};

    if (ret) {
      // reference point on left and right curb
      std::array<float, Spline::dim> goalSl { 0.0F };
      std::array<float, Spline::dim> goalSr { 0.0F };
      leftSpline->interpolate(x0 + routeMsg.xref + xExtension, goalSl, sd, sdd);
      rightSpline->interpolate(x0 + routeMsg.xref + xExtension, goalSr, sd, sdd);
      grid.reset(goalSl, goalSr);
      // occupy left and right curbs
      grid.sampleRouteCurb(leftSpline);
      grid.sampleRouteCurb(rightSpline);
      // plan path
      BOOST_LOG_TRIVIAL(debug) << "planner.run()";

      // FRENETPLANNER
      float vref = routeMsg.vmax;
      float s1 = s0[0];
      float s2 = s0[1];
      float v = carOutputsExtMsg.v;
      float psi = carOutputsExtMsg.psi;
      Spline reference_path = *centerSpline;

      fill_planner_inputs(vref, reference_path, s1, s2, v, psi);
      planner.step0();
      planner.step1();

      if (true) {
        std::vector<float> x { 0.0F };
        std::vector<float> s1 { 0.0F };
        std::vector<float> s2 { 0.0F };

        // Get planned path into vector containers
        getPath(x, s1, s2);
        
        std::vector<uint32_t> segmentIds(x.size(), 0U);

        // Fit spline
        maneuverSpline = Spline(x, s1, s2, segmentIds, false);

        mbmadmsgs::msg::DriveManeuver msgManeuver;

        int breakslen = static_cast<int>(maneuverSpline.breaks.size());
        int num_segments = breakslen - 1;
        int ncoefs = NUMBER_SPLINE_COEFS;

        // # Fill output message
        std::vector<float> spline_coefs1(num_segments * ncoefs),
            spline_coefs2(num_segments * ncoefs),
            breaks(breakslen), spline_s1(breakslen), spline_s2(breakslen);
        std::vector<uint> segments(breakslen);

        msgManeuver.carid = routeMsg.carid;
        msgManeuver.breaks = maneuverSpline.breaks;

        for (int i=0; i<breakslen; i++){
          spline_s1[i] = maneuverSpline.vals[i][0];
          spline_s2[i] = maneuverSpline.vals[i][1];
          segments[i] = 0;
        }

        msgManeuver.s1 = spline_s1;
        msgManeuver.s2 = spline_s2;
        msgManeuver.segments = segments;

        // spline coefs
        for (int i = 0; i < num_segments; i++)
        {
          for (int c = 0; c < ncoefs; c++)
          {
            auto coef_value_dim1 = maneuverSpline.coefs[i][0][ncoefs-1-c];
            auto coef_value_dim2 = maneuverSpline.coefs[i][1][ncoefs-1-c];

            spline_coefs1[i*ncoefs+c] = coef_value_dim1;
            spline_coefs2[i*ncoefs+c] = coef_value_dim2;
          }
        }

        msgManeuver.spline_coefs1 = spline_coefs1;
        msgManeuver.spline_coefs2 = spline_coefs2;

        // END

        msgManeuver.periodic = false;
        msgManeuver.vmax = routeMsg.vmax;
        msgManeuver.type = msgManeuver.TYPE_PATHFOLLOW;
        msgManeuver.xref = routeMsg.xref;
        msgManeuver.lapcount = 0;

        // publish 
        pubManeuver->publish(msgManeuver);
        publishReferencePathMarkers(maneuverSpline);
      }
      // publish grid to Rviz
      grid.publish();
    }
    planningMutex.unlock();
  }

  void getPath(std::vector<float> &x, std::vector<float> &s1, std::vector<float> &s2)
  {
    x.clear();
    s1.clear();
    s2.clear();

    // TODO extract maneuver type

    PlannerModelClass::ExtY_Planner_T planner_output = planner.getExternalOutputs();

    //auto maneuver = planner_output.maneuver;
    auto local_maneuver = planner_output.local_maneuver;

    int breakslen = static_cast<int>(local_maneuver.breakslen);

    std::vector<uint> segments(breakslen);

    // get spline breaks and s1, s2 points
    int pts_nrows = 3;
    int pts_ncols = 256;

    for (int i = 0; i < breakslen; i++)
    {
      auto idx_point_path_length = matrix_indices_to_column_major_index(pts_nrows, pts_ncols, 0, i);
      x.push_back(local_maneuver.points[idx_point_path_length]);

      auto idx_s1 = matrix_indices_to_column_major_index(pts_nrows, pts_ncols, 1, i);
      s1.push_back(local_maneuver.points[idx_s1]);

      auto idx_s2 = matrix_indices_to_column_major_index(pts_nrows, pts_ncols, 2, i);
      s2.push_back(local_maneuver.points[idx_s2]);
    }
  }

  void publishReferencePathMarkers(const Spline& spline)
  {
    const std::string ns { "map" };
    visualization_msgs::msg::Marker marker;
    marker.header.frame_id = ns;
    marker.header.stamp = now();
    marker.ns = ns;
    marker.id = 0;
    marker.type = visualization_msgs::msg::Marker::LINE_STRIP;
    marker.action = visualization_msgs::msg::Marker::ADD;
    marker.text = ns;
    marker.pose.position.x = 0.0;
    marker.pose.position.y = 0.0;
    marker.pose.position.z = 0.0;
    marker.pose.orientation.x = 0.0;
    marker.pose.orientation.y = 0.0;
    marker.pose.orientation.z = 0.0;
    marker.pose.orientation.w = 1.0;
    marker.scale.x = 0.01;
    marker.scale.y = 0.01;
    marker.scale.z = 0.01;
    marker.color.r = 1.0;
    marker.color.g = 0.0;
    marker.color.b = 0.0;
    marker.color.a = 1.0;
    for (std::size_t idx = 0U; idx < spline.breaks.size(); ++idx) {
      geometry_msgs::msg::Point p;
      p.x = static_cast<double>(spline.vals.at(idx).at(0));
      p.y = static_cast<double>(spline.vals.at(idx).at(1));
      p.z = 0.11;
      marker.points.push_back(p);
    }
    BOOST_LOG_TRIVIAL(debug) << "path marker count = " << marker.points.size();
    pubPath->publish(marker);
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
  rclcpp::executors::MultiThreadedExecutor executor;
  if (mbsafe::Platform::init(1000ULL, false, false)
        && mbsafe::Platform::setPrio(SCHED_FIFO, 90)
        && mbsafe::Platform::prefaultStack<1000ULL>()) {
    std::shared_ptr<mbmad::FrenetPlannerNode> node = std::make_shared<mbmad::FrenetPlannerNode>();
    executor.add_node(node);
    if (node->init()) {
      executor.spin();
    }
    mbsafe::Platform::exit();
  }
  rclcpp::shutdown();

  return EXIT_SUCCESS;
}
