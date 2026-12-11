/**
  * Mini-Auto-Drive MAD
  *
  * Copyright (C) 2017, Frank Traenkle, http://www.mbmad.de
  *
  * ROS Node for the map
  */

#include <rclcpp/rclcpp.hpp>
#include <iostream>
#include "mbmad/CarParameters76.hpp"
#include "TrackNode.hpp"


using namespace std;

/**
 * @brief createCornerCurve
 * @param track
 * @param pose
 * @param w0inner
 * @param w1inner
 * @param a
 * @param turn
 */
static void createCornerCurve(mbmad::Track& track, std::shared_ptr<mbmad::TrackPose>& pose,
                              const float w0inner, const float w1inner, const float a, const float turn)
{
  // clothoids
  track.addSegment(std::make_shared<mbmad::ClothoidSegment>(pose, w0inner, w1inner, a, turn * 0.25F * mbmad::Utils::pi,
                                                 mbmad::ClothoidSegment::ClothoidType::CLOSING));
  track.addSegment(std::make_shared<mbmad::ClothoidSegment>(pose, w0inner, w1inner, a, turn * 0.25F * mbmad::Utils::pi,
                                                 mbmad::ClothoidSegment::ClothoidType::OPENING));
}

/**
 * @brief computeCornerCurveSize
 * @param dx
 * @param w0inner
 * @param w1inner
 * @param a
 * @param turn
 * @param w1
 * @param w2
 */
static void computeCornerCurveSize(const float dx, const float w0inner, const float w1inner, const float a, const float turn, float& w1, float& w2)
{
  mbmad::Track track { 0.0F, 0.0F, 3.0F, 3.0F, dx };
  std::shared_ptr<mbmad::TrackPose> pose { std::make_shared<mbmad::TrackPose>(0.0F, 0.0F, 0.0F, 0.0F, w0inner, w1inner) };
  track.addPose(pose);
  createCornerCurve(track, pose, w0inner, w1inner, a, turn);
  w1 = pose->s1;
  w2 = pose->s2;
}

/**
 * @brief the main function
 * @param argc
 * @param argv
 * @return
 */
int main(int argc, char* argv[])
{

//    ROS_INFO("Press any key to continue ... TrackParkingNode");
//    getchar();

  // Set up ROS
  rclcpp::init(argc, argv);

  bool turn { false };


  // Mini Auto Drive track
  const float turnFloat { turn ? -1.0F : 1.0F };
  const float dx { 0.005F }; // sampling step size for graphics [ m ]
  const float a1total { mbmad::CarParameters::a1total }; // total surface width [ m ]
  const float a2total { mbmad::CarParameters::a2total }; // total surface height [ m ]
  const float a1boundary { 0.05F }; // boundary for markers [ m ]
  const float a2boundary { 0.05F }; // boundary for markers [ m ]
  const float a1 { a1total - 2.0F * a1boundary };
  const float a2 { a2total - 2.0F * a2boundary };
  const float width { 0.04F }; // 0.4250F, 0.3F // track width [ m ]
  const float w0inner { -0.5F * width }; //{ -0.5F * width };
  const float w1inner { 0.5F * width }; //{ 0.5F * width };
  const float clothoidA { 80.0F }; // clothoid parameter
  
  // compute corner curve size
  float w1 { 0.0F };
  float w2 { 0.0F };
  computeCornerCurveSize(dx, w0inner, w1inner, clothoidA, turnFloat, w1, w2);

  mbmad::Track track { -0.100F, -0.020F, a1total, a2total, dx };
  track.initCircuit();
  std::shared_ptr<mbmad::TrackPose> pose {
    std::make_shared<mbmad::TrackPose>(0.0F,
                         turn ? (track.s01 + a1total - a1boundary - 0.5F * width) : (track.s01 + a1boundary + 0.5F * width),
                         0.5F * a2total + track.s02, -0.5F * mbmad::Utils::pi, w0inner, w1inner) };
  track.addPose(pose);
  createCornerCurve(track, pose, w0inner, w1inner, clothoidA, turnFloat);
  const float straightLength { a1 - 2.0F*w1 - width }; // straight length [ m ]
  track.addSegment(std::make_shared<mbmad::StraightSegment>(pose, w0inner, w1inner, straightLength));
  createCornerCurve(track, pose, w0inner, w1inner, clothoidA, turnFloat);
  createCornerCurve(track, pose, w0inner, w1inner, clothoidA, turnFloat);
  track.addSegment(std::make_shared<mbmad::StraightSegment>(pose, w0inner, w1inner, straightLength));
  createCornerCurve(track, pose, w0inner, w1inner, clothoidA, turnFloat);

  // track.addSegment(std::make_shared<mbmad::StraightSegment>(pose, w0inner, w1inner, 0.5F * a2 - w1 - 0.5F * width));
  // createCornerCurve(track, pose, w0inner, w1inner, clothoidA, turnFloat);
  // track.addSegment(std::make_shared<mbmad::StraightSegment>(pose, w0inner, w1inner, a1 - 2.0F * w1 - width));
  // createCornerCurve(track, pose, w0inner, w1inner, clothoidA, turnFloat);
  // track.addSegment(std::make_shared<mbmad::StraightSegment>(pose, w0inner, w1inner, a2 - 2.0F * w1 - width));
  // createCornerCurve(track, pose, w0inner, w1inner, clothoidA, turnFloat);
  // track.addSegment(std::make_shared<mbmad::StraightSegment>(pose, w0inner, w1inner, 0.5F * a2 - w1 - 0.5F * width));
  // createCornerCurve(track, pose, w0inner, w1inner, clothoidA, turnFloat);
  // track.addSegment(std::make_shared<mbmad::StraightSegment>(pose, w0inner, w1inner, 0.5F * a2 - w1 - 0.5F * width));

  if (!track.finalizeCircuit()) {
    std::cerr << "finalizing lap failed" << std::endl;
  }

  // Start ROS node
  std::shared_ptr<mbmad::TrackNode> trackNode = std::make_shared<mbmad::TrackNode>(track, turn);
  rclcpp::spin(trackNode);
  rclcpp::shutdown();
  return EXIT_SUCCESS;
}
