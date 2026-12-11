/**
  * @brief ROS2 node VisionNode for MAD76 ArUco marker tracking
  *    
  * Copyright (C) 2024, Frank Traenkle, Hochschule Heilbronn
  * 
  * This file is part of MAD.
  * MAD is free software: you can redistribute it and/or modify it under the terms 
  * of the GNU General Public License as published by the Free Software Foundation,
  * either version 3 of the License, or (at your option) any later version.
  * MAD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY 
  * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
  * See the GNU General Public License for more details.
  * You should have received a copy of the GNU General Public License along with MAD.
  * If not, see <https://www.gnu.org/licenses/>.
  */

#include <opencv2/opencv.hpp>
#include <opencv2/aruco.hpp>
#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/image_encodings.hpp>
#include <sensor_msgs/msg/camera_info.hpp>
#include <sensor_msgs/msg/compressed_image.hpp>
#include <sensor_msgs/msg/image.hpp>
#include <cv_bridge/cv_bridge.hpp>
#include <algorithm>
#include <map>
#include <vector>
#include "mbmadmsgs/msg/car_outputs_list.hpp"
#include "mbmadmsgs/srv/vision_transform_points.hpp"
#include "mbmad/CheckpointGraph.hpp"
#include "mbmad/CarParameters.hpp"
#include "mbsafe/Platform.hpp"
#include "mbsafe/CheckpointSequence.hpp"
#include "mbsafe/CheckpointDeadlineMonitor.hpp"
#include "mbsafe/CheckpointCounterMonitor.hpp"
#include "mbsafe/CheckpointJitterMonitor.hpp"
#include "mbsafe/Task.hpp"
#include "mbsafe/SingleHealth.hpp"
#include "Frame.hpp"
#include "RoiTracker.hpp"

#undef _MB_DEBUG
//#define _MB_DEBUG

namespace mbmad {

const std::string namespaceDefault { "/mad/vision" };

class VisionNode : public rclcpp::Node
{
public:
  VisionNode() : Node("visionnode", namespaceDefault)
  {
    // create aruco dictionary and detector parameters
    dictionary = cv::aruco::generateCustomDictionary(8, 3);
    detectorParams = cv::aruco::DetectorParameters::create();
    detectorParams->markerBorderBits = 1;
    detectorParams->cornerRefinementMethod = cv::aruco::CORNER_REFINE_CONTOUR;    
    // detectorParams->cornerRefinementWinSize = 3;
    detectorParams->cornerRefinementMaxIterations = 30;
    detectorParams->cornerRefinementMinAccuracy = 0.01f;
    detectorParams->polygonalApproxAccuracyRate = 0.05f;

    // enable OpenCV optimized SIMD paths
    cv::setUseOptimized(true);

    cpSeq.registerMonitor(cpJitterMonCameraAcquisition);
    cpSeq.registerMonitor(cpJitterMonReceive);
    cpSeq.registerMonitor(cpDeadlineMonReceive);
    cpSeq.registerMonitor(cpDeadlineMonPublish);

    diagUpdater.setHardwareID(get_name());
    diagUpdater.add("CheckpointSequence", this, &VisionNode::diagCheckpointSequence);
  }

  bool init()
  {
    boost::log::core::get()->set_filter(
        boost::log::trivial::severity >= boost::log::trivial::error
        );
    RCLCPP_INFO(get_logger(), "Initializing VisionNode");

    // ROS2 param HeightCompensation
    heightCompensation = declare_parameter<std::vector<double>>("HeightCompensation", heightCompensation);
    if (heightCompensation.size() != 4) {
      RCLCPP_ERROR(get_logger(), "Invalid height compensation configuration: number of height compensations must be 4: bottom, top, left, right.");
      return false;
    }

    // ROS2 param UndistoredImageSize
    imageSize = cv::Size(declare_parameter<int>("UndistoredImageSizeWidth", imageSize.width), declare_parameter<int>("UndistoredImageSizeHeight", imageSize.height));

    // ROS2 param DisplayImage
    displayImage = declare_parameter<bool>("DisplayImage", displayImage);
    
    // ROS2 param Undistort
    undistort = declare_parameter<bool>("Undistort", undistort);
    
    // frame markers parameters
    std::vector<int64> frameMarkersId = {4, 7, 5, 6};
    std::vector<double> frameMarkersS1 = {0.0, 0.80, 0.80, 0.0};
    std::vector<double> frameMarkersS2 = {0.0, 0.0, 0.45, 0.45};
    /*
    std::vector<int64> frameMarkersId = {4, 7, 6};
    std::vector<double> frameMarkersS1 = {0.0, 0.80, 0.0};
    std::vector<double> frameMarkersS2 = {0.0, 0.0, 0.45};
    */
   
    frameMarkersId = declare_parameter<std::vector<int64>>("FrameMarkersId", frameMarkersId);
    carMaxId = (*std::min_element(frameMarkersId.begin(), frameMarkersId.end())) - 1;
    frameMarkersS1 = declare_parameter<std::vector<double>>("FrameMarkersS1", frameMarkersS1);
    frameMarkersS2 = declare_parameter<std::vector<double>>("FrameMarkersS2", frameMarkersS2);

    if (frameMarkersId.size() != 3 && frameMarkersId.size() != 4) {
      RCLCPP_ERROR(get_logger(), "Invalid frame markers configuration: number of frame markers must be 3 or 4.");
      return false;
    }
    if (frameMarkersS1.size() != frameMarkersId.size() || frameMarkersS2.size() != frameMarkersId.size()) {
      RCLCPP_ERROR(get_logger(), "Invalid frame markers configuration: number of s1 and s2 coordinates must be equal to number of ids.");
      return false;
    }

    cv::Vec2f heightCompensationBottomTop(heightCompensation[0], heightCompensation[1]);
    cv::Vec2f heightCompensationLeftRight(heightCompensation[2], heightCompensation[3]);

    frame = std::make_shared<mbmad::Frame>(
      frameMarkersId[0], cv::Point2f(frameMarkersS1[0], frameMarkersS2[0]), 
      frameMarkersId[1], cv::Point2f(frameMarkersS1[1], frameMarkersS2[1]), 
      frameMarkersId[2], cv::Point2f(frameMarkersS1[2], frameMarkersS2[2]),
      frameMarkersId[3], cv::Point2f(frameMarkersS1[3], frameMarkersS2[3]),
      heightCompensationBottomTop, heightCompensationLeftRight);

    // ROS2 param ArucoMarginPerCell: margin of each marker cell ignored when reading the bits
    // (OpenCV default 0.13; 0.3 makes the small car markers robust in grayscale NV21 images)
    detectorParams->perspectiveRemoveIgnoredMarginPerCell = declare_parameter<double>("ArucoMarginPerCell",
      detectorParams->perspectiveRemoveIgnoredMarginPerCell);

    // ROS2 params ROI tracking
    roiTracking = declare_parameter<bool>("RoiTracking", roiTracking);
    RoiTracker::Params roiParams;
    roiParams.roiSizeFactor = declare_parameter<double>("RoiSizeFactor", roiParams.roiSizeFactor);
    roiParams.roiMaxHalfSize = declare_parameter<double>("RoiMaxHalfSize", roiParams.roiMaxHalfSize);
    roiParams.vMax = declare_parameter<double>("RoiVMax", roiParams.vMax);
    roiParams.maxLostTime = declare_parameter<double>("RoiMaxLostTime", roiParams.maxLostTime);
    roiParams.tileGrid = declare_parameter<int>("RoiTileGrid", roiParams.tileGrid);
    roiParams.expectedCars = declare_parameter<int>("RoiExpectedCars", roiParams.expectedCars);
    roiParams.tileEveryN = declare_parameter<int>("RoiTileEveryN", roiParams.tileEveryN);
    roiParams.confirmFrames = declare_parameter<int>("RoiConfirmFrames", roiParams.confirmFrames);
    // small car markers (2026-12-07): enlarge car ROIs (RoiScale 1 = off) and small threshold windows
    roiParams.roiScale = static_cast<float>(declare_parameter<double>("RoiScale", roiParams.roiScale));
    roiParams.roiSmallThresh = declare_parameter<bool>("RoiSmallThresh", roiParams.roiSmallThresh);
    roiParams.roiCarDict = declare_parameter<bool>("RoiCarDict", roiParams.roiCarDict);
    // read through the paper square (2026-12-11), false = off
    roiParams.roiPaperRead = declare_parameter<bool>("RoiPaperRead", roiParams.roiPaperRead);
    roiParams.paperMaxBits = declare_parameter<int>("RoiPaperMaxBits", roiParams.paperMaxBits);
    roiParams.paperMaxRun = declare_parameter<int>("RoiPaperMaxRun", roiParams.paperMaxRun);
    if (roiParams.roiScale < 1.0f) {
      RCLCPP_ERROR(get_logger(), "Invalid ROI configuration: RoiScale must be >= 1.");
      return false;
    }
    // display only: boxes around the frame markers in the live window (2026-12-07)
    frameMarkerBoxes = declare_parameter<bool>("FrameMarkerBoxes", frameMarkerBoxes);
    // live check of the frame markers for the display: every N-th frame, small search around the start positions
    frameMarkerLive = declare_parameter<bool>("FrameMarkerLive", frameMarkerLive);
    frameMarkerLiveEveryN = declare_parameter<int>("FrameMarkerLiveEveryN", frameMarkerLiveEveryN);
    if (frameMarkerLiveEveryN < 1) {
      RCLCPP_ERROR(get_logger(), "Invalid configuration: FrameMarkerLiveEveryN must be >= 1.");
      return false;
    }
    frameMarkerIds.assign(frameMarkersId.begin(), frameMarkersId.end());
    roiParams.markerLength = markerLength;
    roiParams.frameTime = static_cast<float>(mbmad::CarParameters::p()->Tva);
    if (roiParams.tileGrid < 1) {
      RCLCPP_ERROR(get_logger(), "Invalid ROI configuration: RoiTileGrid must be >= 1.");
      return false;
    }
    roiTracker = std::make_shared<mbmad::RoiTracker>(dictionary, detectorParams, carMaxId, roiParams);
    RCLCPP_INFO(get_logger(), "FrameMarkerBoxes %s, FrameMarkerLive %s (every %d frames)", frameMarkerBoxes ? "on" : "off",
                frameMarkerLive ? "on" : "off", frameMarkerLiveEveryN);
    RCLCPP_INFO(get_logger(), "ROI tracking %s, RoiScale %.1f, RoiSmallThresh %s, RoiCarDict %s", roiTracking ? "on" : "off",
                static_cast<double>(roiParams.roiScale), roiParams.roiSmallThresh ? "on" : "off",
                roiParams.roiCarDict ? "on" : "off");
    RCLCPP_INFO(get_logger(), "RoiPaperRead %s (max bits %d, max run %d)", roiParams.roiPaperRead ? "on" : "off",
                roiParams.paperMaxBits, roiParams.paperMaxRun);

    // ROS2 params for testing only: drop TestDropCount frames every TestDropEvery seconds (0 = off)
    testDropEvery = declare_parameter<double>("TestDropEvery", testDropEvery);
    testDropCount = declare_parameter<int>("TestDropCount", testDropCount);
    if (testDropEvery > 0.0) {
      RCLCPP_WARN(get_logger(), "TEST MODE: dropping %d frames every %.1f s", testDropCount, testDropEvery);
    }

    rclcpp::QoS qos { rclcpp::KeepLast(1) };
    //qos.reliable();
    qos.best_effort().durability_volatile();
    
    subImg = this->create_subscription<sensor_msgs::msg::Image>("/mad/camera/image_raw", qos, std::bind(&VisionNode::imageCallback, this, std::placeholders::_1));
    subCaminfo = this->create_subscription<sensor_msgs::msg::CameraInfo>("/mad/camera/camera_info", qos, std::bind(&VisionNode::camerainfoCallback, this, std::placeholders::_1));
    pubImg = this->create_publisher<sensor_msgs::msg::Image>("image", qos );
    pubOutputs = this->create_publisher<mbmadmsgs::msg::CarOutputsList>("caroutputs", qos);
    timer = this->create_wall_timer(std::chrono::milliseconds(1000), std::bind(&VisionNode::timerCallback, this));

    return true;
  }

  
  bool exit()
  {
    RCLCPP_INFO(get_logger(), "Exiting VisionNode");

    return true;
  }

private:
  const float markerLength = 0.021f;
  const int detectBoardCtrMax = 100;
  const uint32_t displayImageDownsample = 4;
  int carMaxId = 3;
  
  // ROS2 params
  std::vector<double> heightCompensation = {0.0, 0.0, 0.0, 0.0};
  cv::Size imageSize = cv::Size(860, 645);
  bool displayImage = false;
  bool undistort = true;
  bool roiTracking = false;
  bool frameMarkerBoxes = true;
  std::vector<int> frameMarkerIds;
  std::map<int, std::vector<cv::Point2f>> frameMarkerCorners; // last seen corners per frame marker id
  bool frameMarkerLive = true;
  int frameMarkerLiveEveryN = 8;
  std::map<int, bool> frameMarkerSeen; // result of the last live check per frame marker id
  double testDropEvery = 0.0;
  int testDropCount = 10;
  double testDropLast = -1.0;
  int testDropRemaining = 0;
  double imgTime = 0.0; // camera timestamp of the current image [s]

  rclcpp::Subscription<sensor_msgs::msg::Image>::SharedPtr subImg;
  rclcpp::Subscription<sensor_msgs::msg::CameraInfo>::SharedPtr subCaminfo;
  rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr pubImg;
  rclcpp::Publisher<mbmadmsgs::msg::CarOutputsList>::SharedPtr pubOutputs;
  rclcpp::Service<mbmadmsgs::srv::VisionTransformPoints>::SharedPtr srvTransform;
  rclcpp::TimerBase::SharedPtr timer;
  
  cv::Mat undistortMap1;
  cv::Mat undistortMap2;
  
  bool camCalibDone = false;
  bool boardCalibDone = false;
  bool imageProcDone = false;
  
  cv_bridge::CvImage cvImg;
  
  cv::Ptr<cv::aruco::Dictionary> dictionary;
  cv::Ptr<cv::aruco::DetectorParameters> detectorParams;    
  std::shared_ptr<mbmad::Frame> frame;
  std::shared_ptr<mbmad::RoiTracker> roiTracker;

  mbsafe::CheckpointSequence cpSeq { *this, CheckpointGraph::lastCheckpoint };
  mbsafe::CheckpointJitterMonitor cpJitterMonCameraAcquisition { *this, cpSeq,
                                    CheckpointGraph::Checkpoint::CameraAcquisition,
                                    0.5 * static_cast<double>(mbmad::CarParameters::p()->Tva),
                                    1.5 * static_cast<double>(mbmad::CarParameters::p()->Tva), 0, 1 };
  mbsafe::CheckpointJitterMonitor cpJitterMonReceive { *this, cpSeq,
                                    CheckpointGraph::Checkpoint::VisionStart,
                                    0.5 * static_cast<double>(mbmad::CarParameters::p()->Tva),
                                    1.5 * static_cast<double>(mbmad::CarParameters::p()->Tva), 0, 1 };
  // mbsafe::CheckpointCounterMonitor cpCounterMonReceive { *this, cpSeq,
  //                                   CheckpointGraph::Checkpoint::VisionStart };
  mbsafe::CheckpointDeadlineMonitor cpDeadlineMonReceive { *this, cpSeq,
                                    CheckpointGraph::Checkpoint::CameraPublish,
                                    CheckpointGraph::Checkpoint::VisionStart,
                                    0.0, 2.0 * static_cast<double>(mbmad::CarParameters::p()->Tva), 0, 1 };
  mbsafe::CheckpointDeadlineMonitor cpDeadlineMonPublish { *this, cpSeq,
                                    CheckpointGraph::Checkpoint::VisionStart,
                                    CheckpointGraph::Checkpoint::VisionPublish,
                                    0.0, static_cast<double>(mbmad::CarParameters::p()->Tva), 0, 1 };
  //mbsafe::CheckpointGraphMonitor cpGraphMon { *this, CheckpointGraph::graph };
  diagnostic_updater::Updater diagUpdater { this, 1.0 };
  uint64_t seqctr = 0ULL;

  // store vectors globally to avoid reallocations
  std::vector<int> ids;
  std::vector<std::vector<cv::Point2f>> corners;
  std::vector<std::vector<cv::Point2f>> rejected;
  std::vector<cv::Point2f> points;
  std::vector<Frame::dtype> psis;


  void camerainfoCallback(const sensor_msgs::msg::CameraInfo::SharedPtr msg)
  {
    if (!camCalibDone) {
      cv::Mat camMatrix = cv::Mat(3, 3, CV_64F, (void *)msg->k.data()).clone();
      cv::Mat distCoeffs = cv::Mat(1, 5, CV_64F, (void *)msg->d.data()).clone();
      cv::initUndistortRectifyMap(camMatrix, distCoeffs, cv::Mat(),
                                  camMatrix, imageSize,
                                  CV_16SC2, undistortMap1, undistortMap2);
  #ifdef _MB_DEBUG
      std::cout << "camMatrix=" << camMatrix << std::endl;
      std::cout << "distCoeffs=" << distCoeffs << std::endl;
  #endif
      camCalibDone = true;
    }
  }

  void imageCallback(const sensor_msgs::msg::Image::SharedPtr msg)
  {
    imgTime = rclcpp::Time(msg->header.stamp).seconds();
    if (testDropEvery > 0.0 && boardCalibDone) {
      // test mode: simulate lost frames
      if (testDropLast < 0.0) {
        testDropLast = imgTime;
      }
      if (testDropRemaining > 0) {
        --testDropRemaining;
        return;
      }
      if (imgTime - testDropLast >= testDropEvery) {
        testDropLast = imgTime;
        testDropRemaining = testDropCount - 1;
        return;
      }
    }
    if (camCalibDone) {
      // ArUco needs grayscale only: use grayscale images (camera format R8) as they are
      // and the luma plane of NV21 images (camera format NV21) without conversion
      cv::Mat img;
      if (msg->encoding == sensor_msgs::image_encodings::NV21) {
        cvImg.encoding = sensor_msgs::image_encodings::MONO8;
        // copy, because cvImg.image is used after msg is released
        img = cv::Mat(static_cast<int>(msg->height), static_cast<int>(msg->width), CV_8UC1,
                      msg->data.data(), msg->step).clone();
      } else if (msg->encoding == sensor_msgs::image_encodings::MONO8) {
        cvImg.encoding = sensor_msgs::image_encodings::MONO8;
        img = cv_bridge::toCvShare(msg, cvImg.encoding)->image.clone();
      } else {
        cvImg.encoding = sensor_msgs::image_encodings::BGR8;
        img = cv_bridge::toCvShare(msg, cvImg.encoding)->image;
      }

      if (boardCalibDone) {        
        ++seqctr;
        rclcpp::Time camTime(msg->header.stamp);
        cpSeq.update(CheckpointGraph::Checkpoint::CameraAcquisition, seqctr, 
                     camTime);
        cpSeq.update(CheckpointGraph::Checkpoint::CameraStart, seqctr,
                     camTime);
        cpSeq.update(CheckpointGraph::Checkpoint::CameraPublish, seqctr,
                     camTime);
        cpSeq.update(CheckpointGraph::Checkpoint::VisionStart);
      }

      // rectify image
      if (undistort) {
        cv::remap(img, cvImg.image, undistortMap1, undistortMap2, cv::INTER_LINEAR);
      } else {
        cvImg.image = img;
      }
      
      if (boardCalibDone) {        
        detectMarkers(cvImg.image);
        // after the car outputs are published, so the cars get no extra latency
        if (frameMarkerBoxes && frameMarkerLive && seqctr % static_cast<uint64_t>(frameMarkerLiveEveryN) == 0U) {
          checkFrameMarkers(cvImg.image);
        }
      } else {
        detectBoard(cvImg.image);    
      }

      if (displayImage && seqctr % displayImageDownsample == 0U) {
        if (roiTracking && boardCalibDone) {
          roiTracker->draw(cvImg.image);
        }
        if (frameMarkerBoxes) {
          drawFrameMarkerBoxes(cvImg.image);
        }
        cv::imshow("VisionNode", cvImg.image);
        cv::waitKey(1);
      }
    }
  }

  /**
   * @brief ROS2 service for coordinate transformation
   * @param request_header
   * @param request 
   * @param response
   */
  void transformCallback(
    const std::shared_ptr<rmw_request_id_t> request_header,
    const mbmadmsgs::srv::VisionTransformPoints::Request::SharedPtr request,
    mbmadmsgs::srv::VisionTransformPoints::Response::SharedPtr response)
  {
    (void)request_header;
    response->s1.clear();
    response->s2.clear();
    if (request->s1.size() != request->s2.size()) {
      RCLCPP_ERROR(get_logger(), "Invalid request: s1 and s2 vectors must have the same size.");
      return;
    }
    if (camCalibDone && boardCalibDone) {      
      for (std::size_t i=0; i<request->s1.size(); ++i) {
        const cv::Point2f point(request->s1[i], request->s2[i]);
        cv::Point2f pointW;
        frame->point2point(point, pointW);
        response->s1.push_back(pointW.x);
        response->s2.push_back(pointW.y);
      }
    } else {
      RCLCPP_ERROR(get_logger(), "Calibration not ready.");
    }      
  }

  void timerCallback()
  {
    if (camCalibDone) {
      cvImg.header.stamp = rclcpp::Clock().now();
      cvImg.header.frame_id = "camera";
      pubImg->publish(*cvImg.toImageMsg());
    }
  }

  
  void detectBoard(const cv::Mat& img)
  {
    
    std::vector< int > ids;
    std::vector< std::vector< cv::Point2f > > corners, rejected;
         
    cv::aruco::detectMarkers(img, dictionary, corners, ids, detectorParams, rejected);
    // remember the frame marker corners for the display boxes
    for (std::size_t i = 0; i < ids.size(); ++i) {
      if (std::find(frameMarkerIds.begin(), frameMarkerIds.end(), ids[i]) != frameMarkerIds.end()) {
        frameMarkerCorners[ids[i]] = corners[i];
      }
    }
    boardCalibDone = frame->computeFrame(ids, corners);
    if (boardCalibDone) {
      if (srvTransform == nullptr) {
          srvTransform = this->create_service<mbmadmsgs::srv::VisionTransformPoints>("transform_points",
            std::bind(&VisionNode::transformCallback, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
      }
    }
  }

  /**
   * @brief Draw a box around each frame marker (display only, no effect on detection)
   * The corners are taken while the frame is computed at start, so restart the vision after a camera move.
   */
  void drawFrameMarkerBoxes(cv::Mat& img) const
  {
    // grayscale image: seen = box, not seen = box with a cross and "NOT SEEN"; colour image: green / red
    const bool gray = img.channels() == 1;
    for (const auto& [id, c] : frameMarkerCorners) {
      const auto it = frameMarkerSeen.find(id);
      const bool seen = !frameMarkerLive || it == frameMarkerSeen.end() || it->second;
      const cv::Scalar color = gray ? cv::Scalar(255) : (seen ? cv::Scalar(0, 255, 0) : cv::Scalar(0, 0, 255));
      const cv::Rect box = frameMarkerBox(c);
      cv::rectangle(img, box, color, 3);
      std::string label = "F" + std::to_string(id);
      if (!seen) {
        cv::line(img, box.tl(), box.br(), color, 3);
        cv::line(img, cv::Point(box.x + box.width, box.y), cv::Point(box.x, box.y + box.height), color, 3);
        label += " NOT SEEN";
      }
      cv::putText(img, label, box.tl() + cv::Point(0, -8), cv::FONT_HERSHEY_SIMPLEX, 0.8, color, 2);
    }
  }

  static cv::Rect frameMarkerBox(const std::vector<cv::Point2f>& c)
  {
    const cv::Rect marker = cv::boundingRect(c);
    const int margin = std::max(6, marker.width / 2);
    return cv::Rect(marker.x - margin, marker.y - margin, marker.width + 2 * margin, marker.height + 2 * margin);
  }

  /**
   * @brief Live check (display only): search each frame marker in a small box around its start position.
   * Uses the original dictionary and parameters; the coordinate frame is NOT changed.
   */
  void checkFrameMarkers(const cv::Mat& img)
  {
    const cv::Rect imgRect(0, 0, img.cols, img.rows);
    std::vector<int> fIds;
    std::vector<std::vector<cv::Point2f>> fCorners, fRejected;
    for (const auto& [id, c] : frameMarkerCorners) {
      const cv::Rect marker = cv::boundingRect(c);
      const int margin = std::max(10, marker.width);
      const cv::Rect roi = cv::Rect(marker.x - margin, marker.y - margin, marker.width + 2 * margin,
                                    marker.height + 2 * margin) & imgRect;
      bool seen = false;
      if (roi.area() > 0) {
        cv::aruco::detectMarkers(img(roi), dictionary, fCorners, fIds, detectorParams, fRejected);
        seen = std::find(fIds.begin(), fIds.end(), id) != fIds.end();
      }
      frameMarkerSeen[id] = seen;
    }
  }

  void detectMarkers(const cv::Mat& img)
  {
    ids.clear();
    corners.clear();
    rejected.clear();
    points.clear();
    psis.clear();
    
    // detect markers and estimate pose
    if (roiTracking) {
      roiTracker->detect(img, imgTime, ids, corners);
    } else {
      cv::aruco::detectMarkers(img, dictionary, corners, ids, detectorParams, rejected);
    }

    // for better performance, prereserve vector sizes based on number of detected markers
    points.reserve(ids.size());
    psis.reserve(ids.size());
        
    for (std::size_t i = 0; i < ids.size(); ++i) {
      std::array<cv::Point2f, 4> cornersW;
      frame->corners2corners(corners[i], cornersW);
      cv::Point2f point;
      frame->corners2point(cornersW, point);
      points.push_back(point);
      psis.push_back(frame->corners2yawangle(cornersW));
    }

    mbmadmsgs::msg::CarOutputsList msg;      
    if (ids.size() > 0) {
      cv::aruco::drawDetectedMarkers(cvImg.image, corners, ids);
      for (std::size_t i = 0; i < ids.size(); ++i) {
        if (ids[i] <= carMaxId) {
          mbmadmsgs::msg::CarOutputs carOutputs;
          cv::Point2f pointCompensated;
          frame->compensateHeight(points[i], pointCompensated);
          carOutputs.carid = ids[i];
          carOutputs.s.at(0) = pointCompensated.x;
          carOutputs.s.at(1) = pointCompensated.y;
          carOutputs.psi = psis[i];
          carOutputs.prob = 1.0f;
          msg.list.push_back(std::move(carOutputs));
        }
#ifdef _MB_DEBUG
        std::cout << "i=" << i << " id=" << ids[i] << " s=" << points[i] << " psi=" << psis[i]*180.0f/M_PIf << " corners=" << corners[i] << std::endl;
#endif
      }      
    }
    cpSeq.update(CheckpointGraph::Checkpoint::VisionPublish);
    msg.cpseq = cpSeq.message();
    pubOutputs->publish(msg);
    imageProcDone = true;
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
  if (mbsafe::Platform::init(10000ULL, false, false)
        && mbsafe::Platform::setPrio(SCHED_FIFO, 90)
        && mbsafe::Platform::prefaultStack<10000ULL>()) {
    std::shared_ptr<mbmad::VisionNode> node = std::make_shared<mbmad::VisionNode>();
    if (node->init()) {
      rclcpp::spin(node);
    }
    mbsafe::Platform::exit();
  }
  rclcpp::shutdown();

  return EXIT_SUCCESS;
}
