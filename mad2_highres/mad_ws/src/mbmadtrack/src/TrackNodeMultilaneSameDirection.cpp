#include <rclcpp/rclcpp.hpp>
#include <iostream>
#include "mbmad/CarParameters24.hpp"
#include "TrackNode.hpp"

using namespace std;

/**
 * @brief createCornerCurve creates corner
 * @param track
 * @param pose
 * @param w0_inner
 * @param w1_inner
 * @param a
 * @param turn
 */
static void createCornerCurve(mbmad::Track& track, std::shared_ptr<mbmad::TrackPose>& pose,
                              const float w0_inner, const float w1_inner, const float a, const float turn)
{
  // circle
  //  const float r { 0.26F }; // radius of driving circles [ m ]
  //  track.addSegment(std::shared_ptr<mbmad::CircleSegment>(
  //          new mbmad::CircleSegment(pose, width, r, 0.5F * mbmad::Utils::pi)));

  // clothoids
  track.addSegment(std::shared_ptr<mbmad::ClothoidSegment>(
                      std::make_shared<mbmad::ClothoidSegment>(pose, w0_inner, w1_inner, a, turn * 0.25F * mbmad::Utils::pi,
                                                 mbmad::ClothoidSegment::ClothoidType::CLOSING)));
  track.addSegment(std::shared_ptr<mbmad::ClothoidSegment>(
                     std::make_shared<mbmad::ClothoidSegment>(pose, w0_inner, w1_inner, a, turn * 0.25F * mbmad::Utils::pi,
                                                 mbmad::ClothoidSegment::ClothoidType::OPENING)));
}

/**
 * @brief computeCornerCurveSize computes size of corner
 * @param dx
 * @param w0_inner
 * @param w1_inner
 * @param a
 * @param turn
 * @param w1
 * @param w2
 */
static void computeCornerCurveSize(const float dx, const float w0_inner, const float w1_inner, const float a, const float turn, float& w1, float& w2)
{
  mbmad::Track track { 0.0F, 0.0F, 3.0F, 3.0F, dx };
  std::shared_ptr<mbmad::TrackPose> pose {
     std::make_shared<mbmad::TrackPose>(0.0F, 0.0F, 0.0F, 0.0F, w0_inner, w1_inner) };
  track.addPose(pose);
  createCornerCurve(track, pose, w0_inner, w1_inner, a, turn);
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
    const float a1boundary { 0.15F }; // boundary for markers [ m ] old: value = 0.05F
    const float a2boundary { 0.15F }; // boundary for markers [ m ] old: value = 0.05F
    const float a1 { a1total - 2.0F * a1boundary };
    const float a2 { a2total - 2.0F * a2boundary };
    const float width { 0.20F }; // track width [ m ]
    const float clothoidA { 8.0F }; // clothoid parameter
    const uint32_t parkCnt { 6U }; // number of parking spots
  //  const float parkWidth { 0.15F }; // radius of parking entry circles [ m ]
    const float parkRadius { 0.4F }; // radius of parking entry circles [ m ]
    const float parkAngle { mbmad::Utils::deg2rad(75.0F) }; // parking spot angle [ rad ]
    const float parkLength { 0.32F }; // length of parking space [ m ] old value = 0.38F
    const float w0_inner { 0.0F*width };  // inner road orthogonal coordinate of right roadside [ m ]
    const float w1_inner { 1.0F*width };  // inner road orthogonal coordinate of left roadside [ m ]
    const float w0_outer { -1.0F*width }; // outer road orthogonal coordinate of right roadside [ m ]
    const float w1_outer { 0.0F*width };  // outer road orthogonal coordinate of left roadside [ m ]

    // compute corner curve size
    float w1 { 0.0F };
    float w2 { 0.0F };
    computeCornerCurveSize(dx, w0_inner, w1_inner, clothoidA, turnFloat, w1, w2);

    // parking space parameters
    const float parkDisplacement { 0.0F }; // correction for vision displacement [ m ]
    const float parkDistance { (a1 - 2.0F * w1 - width) / (static_cast<float>(parkCnt) * 0.5F) }; // distance between parking spots [ m ]
    std::array<std::shared_ptr<mbmad::TrackPose>, parkCnt> parkPose; // starting poses of parking spaces

    mbmad::Track track { 0.0F, 0.0F, a1total, a2total, dx };
    track.initCircuit();
    // inner pose
    std::shared_ptr<mbmad::TrackPose> poseInner {
       std::make_shared<mbmad::TrackPose>(0.0F, turn ? (a1total - (a1boundary + 0.5F * width)) : (a1boundary + 0.5F * width),
                           a2boundary + 0.5F * a2, -0.5F * mbmad::Utils::pi, w0_inner, w1_inner ) };
    // outer pose
    std::shared_ptr<mbmad::TrackPose> poseOuter {
       std::make_shared<mbmad::TrackPose>(0.0F, turn ? (a1total - (a1boundary + 0.5F * width)) : (a1boundary + 0.5F * width),
                           a2boundary + 0.5F * a2, -0.5F * mbmad::Utils::pi, w0_outer, w1_outer ) };


    track.addPose(poseInner);
    track.addPose(poseOuter);

  // inner lane
    // Straight segment
    track.addSegment(std::shared_ptr<mbmad::StraightSegment>(
             std::make_shared<mbmad::StraightSegment>(poseInner, w0_inner, w1_inner, 0.5F * a2 - w1 - 0.5F * width)));
    // corner
    createCornerCurve(track, poseInner, w0_inner, w1_inner, clothoidA, turnFloat);
    // parking slots
    if (parkDisplacement > 0.0F) {
      track.addSegment(std::shared_ptr<mbmad::StraightSegment>(
               std::make_shared<mbmad::StraightSegment>(poseInner, w0_inner, w1_inner, parkDisplacement)));
    }
    for (uint32_t i = 0U; i < parkCnt / 2U; ++i) {
      if (turn) {
        parkPose.at(parkCnt / 2U - 1U - i) = poseInner;
      } else {
        parkPose.at(i) = poseInner;
      }
      float dist = parkDistance;
      if (i == parkCnt / 2U - 1) {
        dist -= parkDisplacement;
      }
      track.addSegment(std::shared_ptr<mbmad::StraightSegment>(
               std::make_shared<mbmad::StraightSegment>(poseInner, w0_inner, w1_inner, dist)));
    }
    // corner
    createCornerCurve(track, poseInner, w0_inner, w1_inner, clothoidA, turnFloat);
    // straight segment
    track.addSegment(std::shared_ptr<mbmad::StraightSegment>(
             std::make_shared<mbmad::StraightSegment>(poseInner, w0_inner, w1_inner, a2 - 2.0F * w1 - width)));
    // corner
    createCornerCurve(track, poseInner, w0_inner, w1_inner, clothoidA, turnFloat);
    // parking slots
    if (parkDisplacement > 0.0F) {
      track.addSegment(std::shared_ptr<mbmad::StraightSegment>(
               std::make_shared<mbmad::StraightSegment>(poseInner, w0_inner, w1_inner, parkDisplacement)));
    }
    for (uint32_t i = parkCnt / 2U; i < parkCnt; ++i) {
      if (turn) {
        parkPose.at(parkCnt / 2U * 3U - 1U  - i) = poseInner;
      } else {
        parkPose.at(i) = poseInner;
      }
      float dist = parkDistance;
      if (i == parkCnt - 1) {
        dist -= parkDisplacement;
      }
      track.addSegment(std::shared_ptr<mbmad::StraightSegment>(
                     std::make_shared<mbmad::StraightSegment>(poseInner, w0_inner, w1_inner, dist)));
    }
    // corner
    createCornerCurve(track, poseInner, w0_inner, w1_inner, clothoidA, turnFloat);
    // straight segment
    track.addSegment(std::shared_ptr<mbmad::StraightSegment>(
             std::make_shared<mbmad::StraightSegment>(poseInner, w0_inner, w1_inner, 0.5F * a2 - w1 - 0.5F * width)));

    // parking spaces
    for (uint32_t i = 0U; i < parkCnt; ++i) {
        // offset parking slots to the inner lane: w0_inner + 0.025F =  0.025F --> parkWidth - 0.125F
        // offset parking slots to the inner lane: w1_inner - 0.025F =  0.175F --> parkWidth + 0.025F
      track.addSegment(std::shared_ptr<mbmad::CircleSegment>(
               std::make_shared<mbmad::CircleSegment>(parkPose.at(i),  w0_inner + 0.025F, w1_inner - 0.025F, parkRadius, turnFloat * parkAngle, mbmad::TrackSegment::RoadType::ONELANE)));
      track.addSegment(std::shared_ptr<mbmad::StraightSegment>(
               std::make_shared<mbmad::StraightSegment>(parkPose.at(i),  w0_inner + 0.025F, w1_inner - 0.025F, parkLength, mbmad::TrackSegment::RoadType::PARKING)));
    }
  if (!track.finalizeCircuit()) {
    std::cerr << "finalizing lap failed" << std::endl;
  }

  // outer lane
    // straight segment
    track.addSegment(std::shared_ptr<mbmad::StraightSegment>(
             std::make_shared<mbmad::StraightSegment>(poseOuter, w0_outer, w1_outer, 0.5F * a2 - w1 - 0.5F * width)));
    // corner
    createCornerCurve(track, poseOuter, w0_outer, w1_outer, clothoidA, turnFloat);

    // parking slots straight segment
    track.addSegment(std::shared_ptr<mbmad::StraightSegment>(
             std::make_shared<mbmad::StraightSegment>(poseOuter, w0_outer, w1_outer, a1 - 2.0F * w1 - width)));

    // corner
    createCornerCurve(track, poseOuter, w0_outer, w1_outer, clothoidA, turnFloat);

    // straight segment
    track.addSegment(std::shared_ptr<mbmad::StraightSegment>(
             std::make_shared<mbmad::StraightSegment>(poseOuter, w0_outer, w1_outer, a2 - 2.0F * w1 - width)));

    // corner
    createCornerCurve(track, poseOuter, w0_outer, w1_outer, clothoidA, turnFloat);

    // parking slots straight segment
    track.addSegment(std::shared_ptr<mbmad::StraightSegment>(
             std::make_shared<mbmad::StraightSegment>(poseOuter, w0_outer, w1_outer, a1 - 2.0F * w1 - width)));

    // corner
    createCornerCurve(track, poseOuter, w0_outer, w1_outer, clothoidA, turnFloat);

    // straight segment
    track.addSegment(std::shared_ptr<mbmad::StraightSegment>(
             std::make_shared<mbmad::StraightSegment>(poseOuter, w0_outer, w1_outer, 0.5F * a2 - w1 - 0.5F * width)));

  if (!track.finalizeCircuit()) {
    std::cerr << "finalizing lap failed" << std::endl;
  }

      // Start ROS node
      std::shared_ptr<mbmad::TrackNode> trackNode = std::make_shared<mbmad::TrackNode>(track, turn);
      rclcpp::spin(trackNode);
      rclcpp::shutdown();
      return EXIT_SUCCESS;
}
