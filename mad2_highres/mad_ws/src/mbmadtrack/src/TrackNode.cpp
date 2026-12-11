/**
  * Mini-Auto-Drive MAD
  *
  * Copyright (C) 2017, Frank Traenkle, http://www.mbmad.de
  *
  * ROS Node for the map
  */

#include <rclcpp/rclcpp.hpp>
#include <iostream>
#include "mbmad/CarParameters24.hpp"
#include "TrackNode.hpp"

#ifdef EXPORT_TRACK
#include "mbmad/Spline.hpp"
#include <fstream>
#include <jsoncpp/json/json.h>
#endif

using namespace std;


#ifdef EXPORT_TRACK
Json::Value spline_to_json(mbmad::Spline s){

  Json::Value spline_root, s1_array(Json::arrayValue ), s2_array(Json::arrayValue );

  for (auto &p : s.vals){
    s1_array.append(p[0]);
    s2_array.append(p[1]);
  }
  spline_root["s1"] = s1_array;
  spline_root["s2"] = s2_array;

  return spline_root;

}
#endif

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
  // circle
  //  const float r { 0.26F }; // radius of driving circles [ m ]
  //  track.addSegment(std::shared_ptr<mbmad::CircleSegment>(
  //          std::make_shared<mbmad::CircleSegment(pose, width, r, 0.5F * mbmad::Utils::pi)));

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
  const float dx { 0.02F }; // sampling step size for graphics [ m ]
  const float a1total { mbmad::CarParameters::a1total }; // total surface width [ m ]
  const float a2total { mbmad::CarParameters::a2total }; // total surface height [ m ]
  const float a1boundary { 0.05F }; // boundary for markers [ m ]
  const float a2boundary { 0.05F }; // boundary for markers [ m ]
  const float a1 { a1total - 2.0F * a1boundary };
  const float a2 { a2total - 2.0F * a2boundary };
  const float width { 0.45F }; // 0.4250F, 0.3F // track width [ m ]
  const float w0inner { -0.6F * width }; //{ -0.5F * width };
  const float w1inner { 0.6F * width }; //{ 0.5F * width };
  const float clothoidA { 8.0F }; // clothoid parameter
  const uint32_t parkCnt { 6U }; // number of parking spots
  const float parkWidth { 0.15F }; // radius of parking entry circles [ m ]
  const float parkRadius { 0.4F }; // radius of parking entry circles [ m ]
  const float parkAngle { mbmad::Utils::deg2rad(75.0F) }; // parking spot angle [ rad ]
  const float parkLength { 0.38F }; // length of parking space [ m ]

  // compute corner curve size
  float w1 { 0.0F };
  float w2 { 0.0F };
  computeCornerCurveSize(dx, w0inner, w1inner, clothoidA, turnFloat, w1, w2);

  // parking space parameters
  const float parkDisplacement { 0.0F }; // correction for vision displacement [ m ]
  const float parkDistance { (a1 - 2.0F * w1 - width) / (static_cast<float>(parkCnt) * 0.5F) }; // distance between parking spots [ m ]
  std::array<std::shared_ptr<mbmad::TrackPose>, parkCnt> parkPose; // starting poses of parking spaces

  mbmad::Track track { 0.0F, 0.0F, a1total, a2total, dx };
  track.initCircuit();
  std::shared_ptr<mbmad::TrackPose> pose {
    std::make_shared<mbmad::TrackPose>(0.0F, turn ? (a1total - (a1boundary + 0.5F * width)) : (a1boundary + 0.5F * width),
                         a2boundary + 0.5F * a2, -0.5F * mbmad::Utils::pi, w0inner, w1inner) };
  track.addPose(pose);
  // Straight 0 sequment
  track.addSegment(std::make_shared<mbmad::StraightSegment>(pose, w0inner, w1inner, 0.5F * a2 - w1 - 0.5F * width));
  // start corner sequment 1 and 2
  createCornerCurve(track, pose, w0inner, w1inner, clothoidA, turnFloat);
  if (parkDisplacement > 0.0F) {
    track.addSegment(std::make_shared<mbmad::StraightSegment>(pose, w0inner, w1inner, parkDisplacement));
  }
  for (uint32_t i = 0U; i < parkCnt / 2U; ++i) {
    if (turn) {
      parkPose.at(parkCnt / 2U - 1U - i) = pose;
    } else {
      parkPose.at(i) = pose;
    }
    float dist = parkDistance;
    if (i == parkCnt / 2U - 1) {
      dist -= parkDisplacement;
    }
    track.addSegment(std::make_shared<mbmad::StraightSegment>(pose, w0inner, w1inner, dist));
  }
  createCornerCurve(track, pose, w0inner, w1inner, clothoidA, turnFloat);
  track.addSegment(std::make_shared<mbmad::StraightSegment>(pose, w0inner, w1inner, a2 - 2.0F * w1 - width));
  createCornerCurve(track, pose, w0inner, w1inner, clothoidA, turnFloat);
  if (parkDisplacement > 0.0F) {
    track.addSegment(std::make_shared<mbmad::StraightSegment>(pose, w0inner, w1inner, parkDisplacement));
  }
  for (uint32_t i = parkCnt / 2U; i < parkCnt; ++i) {
    if (turn) {
      parkPose.at(parkCnt / 2U * 3U - 1U  - i) = pose;
    } else {
      parkPose.at(i) = pose;
    }
    float dist = parkDistance;
    if (i == parkCnt - 1) {
      dist -= parkDisplacement;
    }
    track.addSegment(std::make_shared<mbmad::StraightSegment>(pose, w0inner, w1inner, dist));
  }
  createCornerCurve(track, pose, w0inner, w1inner, clothoidA, turnFloat);
  track.addSegment(std::make_shared<mbmad::StraightSegment>(pose, w0inner, w1inner, 0.5F * a2 - w1 - 0.5F * width));

  if (!track.finalizeCircuit()) {
    std::cerr << "finalizing lap failed" << std::endl;
  }

  // parking spaces
  for (uint32_t i = 0U; i < parkCnt; ++i) {
    track.addSegment(
          std::make_shared<mbmad::CircleSegment>(parkPose.at(i), -0.5F*parkWidth, 0.5F*parkWidth, parkRadius, turnFloat * parkAngle, mbmad::TrackSegment::RoadType::ONELANE));
    track.addSegment(
          std::make_shared<mbmad::StraightSegment>(parkPose.at(i), -0.5F*parkWidth, 0.5F*parkWidth, parkLength, mbmad::TrackSegment::RoadType::PARKING));
  }

  #ifdef EXPORT_TRACK
  mbmad::Spline leftSpline = mbmad::Spline();
  mbmad::Spline rightSpline = mbmad::Spline();
  mbmad::Spline centerSpline= mbmad::Spline();
  float xEnd;

  vector<uint32_t> segments = {0};

  bool ret;

  ret = track.sample(segments, 0.01, 1.0, xEnd, leftSpline);
  ret = track.sample(segments, 0.01, 0.0, xEnd, rightSpline);
  ret = track.sample(segments, 0.01, 0.5, xEnd, centerSpline);

  // Create a root
  if (ret){
    Json::Value json_root;

    json_root["leftSpline"] =  spline_to_json(leftSpline);
    json_root["rightSpline"] =  spline_to_json(rightSpline);
    json_root["centerSpline"] =  spline_to_json(centerSpline);

    cout << "Writing track.json" << endl;

    std::ofstream file_id;
    file_id.open("track.json");

    Json::StyledWriter styledWriter;
    file_id << styledWriter.write(json_root);

    file_id.close();
    cout << "Done!" << endl;
  }
  #endif
  // Start ROS node
  std::shared_ptr<mbmad::TrackNode> trackNode = std::make_shared<mbmad::TrackNode>(track, turn);
  rclcpp::spin(trackNode);
  rclcpp::shutdown();
  return EXIT_SUCCESS;
}
