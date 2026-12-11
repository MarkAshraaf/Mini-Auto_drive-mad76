/**
  * Mini-Auto-Drive MAD
  *
  * Copyright (C) 2017, Frank Traenkle, http://www.modbas.de
  *
  * VISION Parameters
  */

#ifndef MB_VISIONPARAMETERS_HPP_
#define MB_VISIONPARAMETERS_HPP_

#include <memory>
#include <cstdint>
#include <iostream>
#include <rclcpp/rclcpp.hpp>
#include <array>
#include <opencv2/highgui/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>
#include <opencv2/calib3d/calib3d.hpp>
#include "mbmad/Vector.hpp"
#include "mbmad/Utils.hpp"

namespace mbmad {

/**
 * @brief The VisiionParameters class defines all vision parameters
 */
class VisionParameters
{
public:
  /**
   * @brief VisionParameters constructor used by singleton
   */
  VisionParameters() noexcept;

  /**
   * @brief Use this static method to access the parameters globally
   * @return
   */
  static inline VisionParameters* p()
  {
    return singleton;
  }

  /**
   * @brief Reads in ROS parameters
   * @param node ROS node handle
   */
  void init(rclcpp::Node::SharedPtr node) noexcept
  {
    // init rectification
    //    cv::Mat cvProjectionMatrix = { 3, 4, CV_32FC1, projectionMatrix };
    //    cv::Size size { ImageData::width, ImageData::height };
    //    cv::initUndistortRectifyMap(cvCameraMatrix, cvDistCoeffs, cv::Mat(), cvProjectionMatrix, size, CV_32FC1, m1, m2);

    // ROS params of markers [ distorted pixels ]
    float markerNWx = node->declare_parameter<float>("markerNWxPixels", 178.0F);
    float markerNWy = node->declare_parameter<float>("markerNWyPixels", 101.0F);
    float markerSEx = node->declare_parameter<float>("markerSExPixels", 1162.0F);
    float markerSEy = node->declare_parameter<float>("markerSEyPixels", 920.0F);
//          float markerNWx = node->declare_parameter<float>("markerNWxPixels", 146.0F);
//          float markerNWy = node->declare_parameter<float>("markerNWyPixels", 38.0F);
//          float markerSEx = node->declare_parameter<float>("markerSExPixels", 1131.0F);
//          float markerSEy = node->declare_parameter<float>("markerSEyPixels", 857.0F);

    fixedMarkers.at(0).s[0] = markerNWx; // NW
    fixedMarkers.at(0).s[1] = markerNWy;
    fixedMarkers.at(1).s[0] = markerSEx; // NE
    fixedMarkers.at(1).s[1] = markerNWy;
    fixedMarkers.at(2).s[0] = markerNWx; // SW
    fixedMarkers.at(2).s[1] = markerSEy;
    fixedMarkers.at(3).s[0] = markerSEx; // SE
    fixedMarkers.at(3).s[1] = markerSEy;

    // ROS params of markers [ meters ]
    float markerNWxM = node->declare_parameter<float>("markerNWxMeters", 0.3F);
    float markerNWyM = node->declare_parameter<float>("markerNWyMeters", 1.774F);
    float markerSExM = node->declare_parameter<float>("markerSExMeters", 2.3995F);
    float markerSEyM = node->declare_parameter<float>("markerSEyMeters", 0.02675F);

    fixedMarkersM.at(0).s[0] = markerNWxM; // NW
    fixedMarkersM.at(0).s[1] = markerNWyM;
    fixedMarkersM.at(1).s[0] = markerSExM; // NE
    fixedMarkersM.at(1).s[1] = markerNWyM;
    fixedMarkersM.at(2).s[0] = markerNWxM; // SW
    fixedMarkersM.at(2).s[1] = markerSEyM;
    fixedMarkersM.at(3).s[0] = markerSExM; // SE
    fixedMarkersM.at(3).s[1] = markerSEyM;

    // ROS param pixel threshold control
    pixelThresholdScale = node->declare_parameter<float>("pixelThresholdScale", pixelThresholdScale);

    // undistort marker positions
    // intial guess which is later overridden by Frame::calibrate
    for (std::size_t i = 0; i < markersCnt; ++i) {
      fixedMarkersUndistorted.at(i).s[0] = fixedMarkers.at(i).s[0];
      fixedMarkersUndistorted.at(i).s[1] = fixedMarkers.at(i).s[1];
      undistortPixels(fixedMarkersUndistorted.at(i));
    }

    // init pixel to meter scaling
    initScaling();
  }

  void initScaling()
  {
    // scale meters to pixel
    sP2M.s[0] = (fixedMarkersM.at(3).s[0] - fixedMarkersM.at(0).s[0])
        / (fixedMarkersUndistorted.at(3).s[0] - fixedMarkersUndistorted.at(0).s[0]);
    sP2M.s[1] = (fixedMarkersM.at(0).s[1] - fixedMarkersM.at(3).s[1])
        / (fixedMarkersUndistorted.at(3).s[1] - fixedMarkersUndistorted.at(0).s[1]);
    sP2Mxy = 0.5F * (sP2M.s[0] + sP2M.s[1]); // average of x and y scales
  }

  /**
   * @brief Scale meters to pixels
   * @param m distance in meters
   * @return distance in pixels
   */
  static float scaleM2P(const float m)
  {
    return m / p()->sP2Mxy;
  }

  static void scaleP2M(const Vector<float>& pixels, Vector<float>& meters)
  {
      meters.s[0] = (pixels.s[0] - p()->fixedMarkersUndistorted.at(0).s[0]) * p()->sP2M.s[0] + p()->fixedMarkersM.at(0).s[0];
      meters.s[1] = (p()->fixedMarkersUndistorted.at(2).s[1] - p()->fixedMarkersUndistorted.at(0).s[1]
              - (pixels.s[1] - p()->fixedMarkersUndistorted.at(0).s[1])) * p()->sP2M.s[1]
              + p()->fixedMarkersM.at(2).s[1];
  }

  void undistortPixels(Vector<float>& pixels)
  {
    cv::Mat src(1, 1, CV_32FC2);
    src.at<float>(0,0) = pixels.s[0];
    src.at<float>(0,1) = pixels.s[1];
    cv::Mat dst(1, 1, CV_32FC2);
    cv::undistortPoints(src, dst, cvCameraMatrix, cvDistCoeffs, cv::noArray(), cvProjectionMatrix);
    pixels.s[0] = dst.at<float>(0,0);
    pixels.s[1] = dst.at<float>(0,1);
  }

  // number of fixed markers
  static constexpr uint32_t markersCnt = 4U;

  // fixed marker positions [distorted pixels]
  std::array<Vector<float>, markersCnt> fixedMarkers { { Vector<float> { 0.0F, 0.0F },
      Vector<float> { 0.0F, 0.0F },
      Vector<float> { 0.0F, 0.0F },
      Vector<float> { 0.0F, 0.0F } } };

  // fixed marker positions [undistorted pixels]
  std::array<Vector<float>, markersCnt> fixedMarkersUndistorted { { Vector<float> { 0.0F, 0.0F },
      Vector<float> { 0.0F, 0.0F },
      Vector<float> { 0.0F, 0.0F },
      Vector<float> { 0.0F, 0.0F } } };

  // pixel threshold scale for gain / pixel threshold control
  float pixelThresholdScale = 0.7F;

private:
    static VisionParameters* singleton; /**< This class is a singleton */    

    // fixed marker positions [meters]
    std::array<Vector<float>, markersCnt> fixedMarkersM { { Vector<float> { 0.0F, 0.0F },
        Vector<float> { 0.0F, 0.0F },
        Vector<float> { 0.0F, 0.0F },
        Vector<float> { 0.0F, 0.0F } } };

    // scale pixels to meters
    Vector<float> sP2M { 0.0F, 0.0F };
    float sP2Mxy = 0.0F;

    // camera data

    float cameraMatrix[9] = { 1317.402834927413F, 0.0F, 642.3625593748368F ,
      0.0F, 1316.630656481951F, 512.576165204964F,
      0.0F, 0.0F, 1.0F };
    float distCoeffs[5] = { -0.2538952190324834F, 0.2699557680741548F, 0.0004609075117205581F, -0.001787070764494085F, 0.0F };
    float projectionMatrix[12] = { 1254.440795898438F, 0.0F, 640.5587818635177F,
                                   0.0F, 0.0F, 1271.79248046875F,
                                   512.9227603962645F, 0.0F, 0.0F,
                                   0.0F, 1.0F, 0.0F };
    cv::Mat cvCameraMatrix { 3, 3, CV_32FC1, cameraMatrix };
    cv::Mat cvDistCoeffs { 1, 5, CV_32FC1, distCoeffs };
    cv::Mat cvProjectionMatrix { 3, 4, CV_32FC1, projectionMatrix };
};

}

#endif
