/**
  * Mini-Auto-Drive MAD
  *
  * Copyright (C) 2017, Frank Traenkle, http://www.modbas.de
  *
  * ROS Node that defines the track
  */

#ifndef MB_TRACK_NODE_HPP_
#define MB_TRACK_NODE_HPP_

#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/u_int32.hpp>
#include <visualization_msgs/msg/marker_array.hpp>
#include <cstdio>
#include "mbmad/Track.hpp"
#include "mbmad/StraightSegment.hpp"
#include "mbmad/CircleSegment.hpp"
#include "mbmad/ClothoidSegment.hpp"
#include "mbmad/Utils.hpp"
#include "mbmadmsgs/srv/track_get_graph.hpp"
#include "mbmadmsgs/srv/track_get_waypoints.hpp"
#include "mbmadmsgs/srv/track_get_nearest.hpp"

namespace mbmad {

using namespace std::placeholders;
using namespace std::chrono_literals;

/**
 * @brief The TrackNode class
 */
class TrackNode : public rclcpp::Node
{

public:

  /**
   * @brief TrackNode
   * @param track The track aggregated from segments
   */
  TrackNode(Track& track, const bool turn)
    : Node { "tracknode", "/mad" }, track { track }, turn { turn } {

    // Create markers for rviz
    createTrackMarkers();

    // Setup publishers, subscribers and services
    rclcpp::QoS qos { rclcpp::KeepLast(1) };
    qos.reliable();
    pubTrack = create_publisher<visualization_msgs::msg::MarkerArray>("track", qos);
    pubTrackPin = create_publisher<visualization_msgs::msg::Marker>("trackpin", qos);
    subPin = create_subscription<std_msgs::msg::UInt32>("pin", qos, std::bind(&TrackNode::pinCallback, this, _1));
    srvGraph = create_service<mbmadmsgs::srv::TrackGetGraph>("get_graph", std::bind(&TrackNode::graphCallback, this, _1, _2, _3));
    srvWaypoints = create_service<mbmadmsgs::srv::TrackGetWaypoints>("get_waypoints", std::bind(&TrackNode::waypointsCallback, this, _1, _2, _3));
    srvNearest = create_service<mbmadmsgs::srv::TrackGetNearest>("get_nearest", std::bind(&TrackNode::nearestCallback, this, _1, _2, _3));

    // Cyclic task
    timerStep = create_wall_timer(1000ms, std::bind(&TrackNode::step, this));
  }

private:
  using ColorType = std::array<float, 4>;

  rclcpp::Publisher<visualization_msgs::msg::MarkerArray>::SharedPtr pubTrack;
  rclcpp::Publisher<visualization_msgs::msg::Marker>::SharedPtr pubTrackPin;
  rclcpp::Subscription<std_msgs::msg::UInt32>::SharedPtr subPin;
  rclcpp::TimerBase::SharedPtr timerStep;
  rclcpp::Service<mbmadmsgs::srv::TrackGetGraph>::SharedPtr srvGraph;
  rclcpp::Service<mbmadmsgs::srv::TrackGetWaypoints>::SharedPtr srvWaypoints;
  rclcpp::Service<mbmadmsgs::srv::TrackGetNearest>::SharedPtr srvNearest;

  visualization_msgs::msg::MarkerArray markerArray;
  const std::string ns { "map" };

  Track& track;
  const bool turn { false };

  std::size_t trackSubscribersCnt = 0ULL;

  visualization_msgs::msg::Marker pinMarker;

  /**
   * @brief cyclic step function
   */
  void step()
  {
    std::size_t newTrackSubscribersCnt = count_subscribers(pubTrack->get_topic_name());
    if (newTrackSubscribersCnt > trackSubscribersCnt) {
        // a new node has subscribed to trackPublisher
        // publish markers only once for good performance
        pubTrack->publish(markerArray);
    }
    trackSubscribersCnt = newTrackSubscribersCnt;
  }

  /**
   * @brief The service function of service /mad/get_graph
   * @param[in] request - none
   * @param[out] response - track
   * @return true on success
   */
  void graphCallback(
    const std::shared_ptr<rmw_request_id_t> request_header,
    const mbmadmsgs::srv::TrackGetGraph::Request::SharedPtr request,
    mbmadmsgs::srv::TrackGetGraph::Response::SharedPtr response)
  {
    (void)request_header; // unused param
    (void)request; // unused param

    response->segments.clear();
    response->segments.reserve(Track::singleton->getSegments().size());
    for (std::shared_ptr<TrackSegment> segment : Track::singleton->getSegments()) {
      mbmadmsgs::msg::TrackSegment seg;
      if (segment->circuit == nullptr) {
        seg.circuit_id = -1;
      } else {
        seg.circuit_id = static_cast<int32_t>(segment->circuit->id);
      }
      seg.type = static_cast<uint8_t>(segment->type);
      seg.front_segment_ids.clear();
      for (std::shared_ptr<TrackSegment> frontSegment : segment->frontPose->frontSegments) {
        seg.front_segment_ids.push_back(static_cast<uint32_t>(frontSegment->id));
      }
      seg.rear_segment_ids.clear();
      for (std::shared_ptr<TrackSegment> rearSegment : segment->rearPose->rearSegments) {
        seg.rear_segment_ids.push_back(static_cast<uint32_t>(rearSegment->id));
      }
      response->segments.push_back(seg);
    }
  }

  /**
   * @brief The service function of service /mad/get_nearest
   * @param[in] request - position of car
   * @param[out] response - segmentid, arclength x and dist of track
   * @return true on success
   */
  void nearestCallback(
    const std::shared_ptr<rmw_request_id_t> request_header,
    const mbmadmsgs::srv::TrackGetNearest::Request::SharedPtr request,
    mbmadmsgs::srv::TrackGetNearest::Response::SharedPtr response)
  {
    (void)request_header; // unused param
    std::array<float, Spline::dim> s { { request->s.at(0), request->s.at(1) } };
    Track::singleton->getNearestSegment(s, response->segment, response->x, response->dist);
  }

  /**
   * @brief The service function of service /mad/get_waypoints
   * @param[in] request alpha (0.5 for center, 0.0 for right, 1.0 for left border)
   * @param[out] response waypoints in arrays x, s1, s2
   * @return true on success
   */
  void waypointsCallback(
    const std::shared_ptr<rmw_request_id_t> request_header,
    const mbmadmsgs::srv::TrackGetWaypoints::Request::SharedPtr request,
    mbmadmsgs::srv::TrackGetWaypoints::Response::SharedPtr response)
  {
    (void)request_header; // unused param
    bool ret { false };
    Spline spline;
    float xEnd { 0.0F };
    ret = track.sample(request->segment_sequence, request->dx, request->alpha, xEnd, spline);
    if (ret) {
      response->breaks = spline.breaks; // copy the breaks
      response->segments = spline.segmentIds; // copy the segment id of each break
      response->s1.clear();
      response->s1.reserve(spline.breaks.size());
      response->s2.clear();
      response->s2.reserve(spline.breaks.size());
      response->spline_coefs1.clear();
      response->spline_coefs1.reserve(spline.breaks.size() - 1);
      response->spline_coefs2.clear();
      response->spline_coefs2.reserve(spline.breaks.size() - 1);
      for (int32_t i = 0; i < static_cast<int32_t>(spline.breaks.size()); ++i) {
        response->s1.push_back(spline.vals.at(static_cast<std::size_t>(i)).at(0));
        response->s2.push_back(spline.vals.at(static_cast<std::size_t>(i)).at(1));
        if (i < static_cast<int>(spline.breaks.size()) - 1) {
          for (int32_t j = Spline::order; j >= 0; --j) {
            response->spline_coefs1.push_back(spline.coefs.at(static_cast<std::size_t>(i)).at(0).at(static_cast<std::size_t>(j)));
            response->spline_coefs2.push_back(spline.coefs.at(static_cast<std::size_t>(i)).at(1).at(static_cast<std::size_t>(j)));
          }
        }
      }
      response->x_end = xEnd;
    }
  }


  void createTrackMarkers()
  {
    // background
    Spline rightSpline;
    std::array<float, Spline::dim> val1 { { track.s01, track.s02 } };
    rightSpline.pushPoint(0.0F, val1);
    std::array<float, Spline::dim> val2 { { track.s01 + track.s1, track.s02 } };
    rightSpline.pushPoint(track.s1, val2);
    Spline leftSpline;
    std::array<float, Spline::dim> val3 { { track.s01, track.s02 + track.s2 } };
    leftSpline.pushPoint(0.0F, val3);
    std::array<float, Spline::dim> val4 { { track.s01 + track.s1, track.s02 + track.s2 } };
    rightSpline.pushPoint(track.s1, val4);
    const ColorType bgColor { { 0.0F, 0.8F, 0.2F, 1.0F } };
    createSegmentAreaMarkers(rightSpline, leftSpline, bgColor, -0.03F);

    // track
    for (std::shared_ptr<TrackSegment>& segment : track.getSegments()) {
      createSegmentMarkers(segment);
    }

    // Logos
//    const float ds2 = 0.05F;
//    float s1 = 1.99F;
//    if (turn) {
//      s1 = 0.71F;
//    }
//    float s2 = 1.29F;
//    createLogoMarker("MINI-AUTO-DRIVE", s1, s2);
//    s2 -= 2.0F * ds2;
//    createLogoMarker("24 students + researchers", s1, s2);
//    s2 -= ds2;
//    createLogoMarker("Hochschule Heilbronn", s1, s2);
//    s2 -= ds2;
//    createLogoMarker("Automotive", s1, s2);
//    s2 -= ds2;
//    createLogoMarker("Systems Engineering", s1, s2);
//    s2 -= 2.0F * ds2;
//    createLogoMarker("frank.traenkle@hs-heilbronn.de", s1, s2);

//    s1 = 0.7F;
//    if (turn) {
//      s1 = 2.0F;
//    }
//    s2 = 0.85F;
//    createLogoMarker("Connect to parking system ...", s1, s2);
//    s2 -= 2.0F * ds2;
//    createLogoMarker("https://mad2.te1.hs-heilbronn.de", s1, s2);
//    s2 -= 3.0F * ds2;
//    createPinMarker("PIN 0000", s1, s2);
//    createLogoMarker("start [Alt+s]", s1, s2);
//    s2 -= ds2;
//    createLogoMarker("stop [Alt+x]", s1, s2);
//    s2 -= ds2;
//    createLogoMarker("shutdown [Alt+h]", s1, s2);
    createPinMarker("PIN0000", 0.65F, 0.5F);
  }

  void createSegmentMarkers(std::shared_ptr<TrackSegment>& segment)
  {
    const ColorType leftColor { { 1.0F, 1.0F, 1.0F, 1.0F } };
    const ColorType rightColor { { 1.0F, 0.8F, 0.8F, 1.0F } };
    const ColorType centerColor { { 1.0F, 1.0F, 1.0F, 0.5F } };
    const ColorType surfaceColor { { 0.2F, 0.2F, 0.2F, 1.0F } };
    const ColorType parkLineColor { { 1.0F, 1.0F, 0.0F, 1.0F } };
    const ColorType parkSurfaceColor { { 0.5F, 0.2F, 0.2F, 1.0F } };
    if (segment->type == TrackSegment::RoadType::PARKING) {
      createSegmentLineMarkers(segment->rightSpline, parkLineColor, -0.02F);
      createSegmentLineMarkers(segment->centerSpline, centerColor, -0.01F);
      createSegmentLineMarkers(segment->leftSpline, parkLineColor, -0.02F);
      createSegmentAreaMarkers(segment->rightSpline, segment->leftSpline, parkSurfaceColor, -0.021F);
    } else {
      createSegmentLineMarkers(segment->rightSpline, rightColor, -0.025F);
      createSegmentLineMarkers(segment->centerSpline, centerColor, -0.01F);
      createSegmentLineMarkers(segment->leftSpline, leftColor, -0.025F);
      createSegmentAreaMarkers(segment->rightSpline, segment->leftSpline, surfaceColor, -0.011F);
    }
    createSegmentNameMarker(segment);
  }

  void createSegmentLineMarkers(const Spline& spline, const ColorType& color, const float depth)
  {
    visualization_msgs::msg::Marker marker;
    marker.header.frame_id = ns;
    marker.header.stamp = now();
    marker.ns = ns;
    marker.id = static_cast<int>(markerArray.markers.size());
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
    marker.color.r = color.at(0);
    marker.color.g = color.at(1);
    marker.color.b = color.at(2);
    marker.color.a = color.at(3);
    for (std::size_t idx = 0U; idx < spline.breaks.size(); ++idx) {
      geometry_msgs::msg::Point p;
      p.x = static_cast<double>(spline.vals.at(idx).at(0));
      p.y = static_cast<double>(spline.vals.at(idx).at(1));
      p.z = static_cast<double>(depth);
      marker.points.push_back(p);
    }
    markerArray.markers.push_back(marker);
  }

  void createSegmentNameMarker(std::shared_ptr<TrackSegment>& segment)
  {
    visualization_msgs::msg::Marker marker;
    marker.header.frame_id = ns;
    marker.header.stamp = now();
    marker.ns = ns;
    marker.id = static_cast<int>(markerArray.markers.size());
    marker.type = visualization_msgs::msg::Marker::TEXT_VIEW_FACING;
    marker.action = visualization_msgs::msg::Marker::ADD;
    marker.text = std::to_string(segment->id);
    marker.pose.position.x = static_cast<double>(segment->rearPose->s1);
    marker.pose.position.y = static_cast<double>(segment->rearPose->s2);
    marker.pose.position.z = 0.0;
    marker.pose.orientation.x = 0.0;
    marker.pose.orientation.y = 0.0;
    marker.pose.orientation.z = 0.0;
    marker.pose.orientation.w = 0.0;
    marker.scale.x = 0.0;
    marker.scale.y = 0.0;
    marker.scale.z = 100e-3;
    marker.color.r = 1.0F;
    marker.color.g = 1.0F;
    marker.color.b = 1.0F;
    marker.color.a = 1.0F;
    markerArray.markers.push_back(marker);
  }

  void createSegmentAreaMarkers(const Spline& rightSpline, const Spline& leftSpline, const ColorType& color, const float depth)
  {
    visualization_msgs::msg::Marker marker;
    marker.header.frame_id = ns;
    marker.header.stamp = now();
    marker.ns = ns;
    marker.id = static_cast<int>(markerArray.markers.size());
    marker.type = visualization_msgs::msg::Marker::TRIANGLE_LIST;
    marker.action = visualization_msgs::msg::Marker::ADD;
    marker.pose.position.x = 0.0;
    marker.pose.position.y = 0.0;
    marker.pose.position.z = 0.0;
    marker.pose.orientation.x = 0.0;
    marker.pose.orientation.y = 0.0;
    marker.pose.orientation.z = 0.0;
    marker.pose.orientation.w = 1.0;
    marker.scale.x = 1.0;
    marker.scale.y = 1.0;
    marker.scale.z = 1.0;
    marker.color.r = color.at(0);
    marker.color.g = color.at(1);
    marker.color.b = color.at(2);
    marker.color.a = color.at(3);
    std::size_t rightIdx = 0U;
    std::size_t leftIdx = 0U;

    for (;;) {
      geometry_msgs::msg::Point p;
      p.x = static_cast<double>(leftSpline.vals.at(leftIdx).at(0));
      p.y = static_cast<double>(leftSpline.vals.at(leftIdx).at(1));
      p.z = static_cast<double>(depth);
      marker.points.push_back(p);
      p.x = static_cast<double>(rightSpline.vals.at(rightIdx).at(0));
      p.y = static_cast<double>(rightSpline.vals.at(rightIdx).at(1));
      p.z = static_cast<double>(depth);
      marker.points.push_back(p);
      if (rightIdx <= leftIdx || leftIdx+1U == leftSpline.vals.size()) {
        ++rightIdx;
        if (rightIdx < rightSpline.vals.size()) {
          p.x = static_cast<double>(rightSpline.vals.at(rightIdx).at(0));
          p.y = static_cast<double>(rightSpline.vals.at(rightIdx).at(1));
          p.z = static_cast<double>(depth);
          marker.points.push_back(p);
        }
      } else if (leftIdx <= rightIdx || rightIdx+1U == rightSpline.vals.size()) {
        ++leftIdx;
        if (leftIdx < leftSpline.vals.size()) {
          p.x = static_cast<double>(leftSpline.vals.at(leftIdx).at(0));
          p.y = static_cast<double>(leftSpline.vals.at(leftIdx).at(1));
          p.z = static_cast<double>(depth);
          marker.points.push_back(p);
        }
      }
      if (rightIdx+1U == rightSpline.vals.size() && leftIdx+1U == leftSpline.vals.size()) {
        break;
      }
    }
    markerArray.markers.push_back(marker);
  }

  void createLogoMarker(const std::string& text, const float s1, const float s2)
  {
    visualization_msgs::msg::Marker marker;
    marker.header.frame_id = ns;
    marker.header.stamp = now();
    marker.ns = ns;
    marker.id = static_cast<int>(markerArray.markers.size());
    marker.type = visualization_msgs::msg::Marker::TEXT_VIEW_FACING;
    marker.action = visualization_msgs::msg::Marker::ADD;
    marker.text = text;
    marker.pose.position.x = static_cast<double>(s1);
    marker.pose.position.y = static_cast<double>(s2);
    marker.pose.position.z = 0.0;
    marker.pose.orientation.x = 0.0;
    marker.pose.orientation.y = 0.0;
    marker.pose.orientation.z = 0.0;
    marker.pose.orientation.w = 0.0;
    marker.scale.x = 0.0;
    marker.scale.y = 0.0;
    marker.scale.z = 50e-3;
    marker.color.r = 0.0F;
    marker.color.g = 0.0F;
    marker.color.b = 0.0F;
    marker.color.a = 1.0F;
    markerArray.markers.push_back(marker);
  }

  void createPinMarker(const std::string& text, const float s1, const float s2)
  {
    visualization_msgs::msg::Marker& marker = pinMarker;
    marker.header.frame_id = ns;
    marker.header.stamp = now();
    marker.ns = ns;
    marker.id = static_cast<int>(markerArray.markers.size());
    marker.type = visualization_msgs::msg::Marker::TEXT_VIEW_FACING;
    marker.action = visualization_msgs::msg::Marker::ADD;
    marker.text = text;
    marker.pose.position.x = static_cast<double>(s1);
    marker.pose.position.y = static_cast<double>(s2);
    marker.pose.position.z = 0.0;
    marker.pose.orientation.x = 0.0;
    marker.pose.orientation.y = 0.0;
    marker.pose.orientation.z = 0.0;
    marker.pose.orientation.w = 0.0;
    marker.scale.x = 0.0;
    marker.scale.y = 0.0;
    marker.scale.z = 150e-3;
    marker.color.r = 0.0F;
    marker.color.g = 0.0F;
    marker.color.b = 0.0F;
    marker.color.a = 1.0F;
  }


  void pinCallback(const std_msgs::msg::UInt32::SharedPtr msg)
  {
    char sz[16];
    std::snprintf(sz, 15, "PIN%04u", msg->data);
    pinMarker.text = std::string(sz);
    pubTrackPin->publish(pinMarker);
  }
};

}

#endif // TRACK_NODE_H
