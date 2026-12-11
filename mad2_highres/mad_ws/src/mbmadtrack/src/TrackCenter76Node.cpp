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
  const float clothoidA { 100.0F }; // clothoid parameter
  
  mbmad::Track track { -0.100F, -0.020F, a1total, a2total, dx };
  track.initCircuit();
  std::shared_ptr<mbmad::TrackPose> pose {
    std::make_shared<mbmad::TrackPose>(0.0F, 495e-3F, 375e-3F, 0.0F, w0inner, w1inner) };
  std::cout << "first pose = (" << pose->s1 << "," << pose->s2 << ")" << std::endl;
  track.addPose(pose);
  track.addSegment(std::make_shared<mbmad::StraightSegment>(pose, w0inner, w1inner, 137.0e-3F));
  createCornerCurve(track, pose, w0inner, w1inner, clothoidA, -1.0F);
  track.addSegment(std::make_shared<mbmad::ClothoidSegment>(pose, w0inner, w1inner, clothoidA, 
    -0.25F * mbmad::Utils::pi, mbmad::ClothoidSegment::ClothoidType::CLOSING));
  const float angle = mbmad::Utils::deg2rad(20.0F);
  track.addSegment(std::make_shared<mbmad::ClothoidSegment>(pose, w0inner, w1inner, clothoidA,
    -0.25F * mbmad::Utils::pi - angle, mbmad::ClothoidSegment::ClothoidType::OPENING));
  track.addSegment(std::make_shared<mbmad::StraightSegment>(pose, w0inner, w1inner, 276.0e-3F));
  track.addSegment(std::make_shared<mbmad::ClothoidSegment>(pose, w0inner, w1inner, clothoidA, 
     0.125F * mbmad::Utils::pi + 0.5F*angle, mbmad::ClothoidSegment::ClothoidType::CLOSING));
  track.addSegment(std::make_shared<mbmad::ClothoidSegment>(pose, w0inner, w1inner, clothoidA, 0.125F * mbmad::Utils::pi + 0.5F*angle,
     mbmad::ClothoidSegment::ClothoidType::OPENING));
  track.addSegment(std::make_shared<mbmad::ClothoidSegment>(pose, w0inner, w1inner, clothoidA,
    -0.5F * mbmad::Utils::pi, mbmad::ClothoidSegment::ClothoidType::CLOSING));
  const float r = 162e-3F;
  track.addSegment(std::make_shared<mbmad::CircleSegment>(pose, w0inner, w1inner, r, -0.5F * mbmad::Utils::pi));
  track.addSegment(std::make_shared<mbmad::ClothoidSegment>(pose, w0inner, w1inner, clothoidA, -0.25F * mbmad::Utils::pi,
     mbmad::ClothoidSegment::ClothoidType::OPENING));
  track.addSegment(std::make_shared<mbmad::StraightSegment>(pose, w0inner, w1inner, 372.0e-3F));
  std::cout << "last pose = (" << pose->s1 << "," << pose->s2 << ")" << std::endl;

  if (!track.finalizeCircuit()) {
    std::cerr << "finalizing lap failed" << std::endl;
  }

  // Start ROS node
  std::shared_ptr<mbmad::TrackNode> trackNode = std::make_shared<mbmad::TrackNode>(track, turn);
  rclcpp::spin(trackNode);
  rclcpp::shutdown();
  return EXIT_SUCCESS;
}
