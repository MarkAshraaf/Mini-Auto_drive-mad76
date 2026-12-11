/**
  * MODBAS
  * mbmadvision
  * Vision Node
  *
  * Copyright (C) 2019, Frank Traenkle, http://www.modbas.de
  */

#ifndef MB_VISION_HPP_
#define MB_VISION_HPP_

#include <rclcpp/rclcpp.hpp>
#include <opencv2/highgui/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>
#include <cstdint>
#include <unordered_map>
#include "BoundingBoxList.hpp"
#include "Row.hpp"
#include "Car.hpp"
#include "Frame.hpp"
#include "mbmadmsgs/msg/fault_injection.hpp"

namespace mbmad {

class Vision
{
public:
  //using CarList = std::unordered_map<uint8_t, Car>;
  using CarList = std::map<uint8_t, Car>;

  Vision() noexcept
  {
  }

  bool init(rclcpp::Node::SharedPtr node) noexcept;
  bool step(cv::Mat& image, const uint64_t frameId) noexcept;
  bool exit() noexcept;
  bool setGain(const double gain) noexcept;

  const double gainMin { 1.0 };
  const double gainMax { 18.0 };
  double gain { gainMin };

  CarList& getCarList()
  {
    return carlist;
  }

private:  
  //const double gainMin { 1.0 };
  //const double gainMax { 18.0 };
  const uint8_t pixelThresholdMin { 120U };
  const uint8_t pixelThresholdMax { 160U };
  //double gain { gainMin };
  uint8_t pixelThreshold = static_cast<uint8_t>((static_cast<uint16_t>(pixelThresholdMin)
      + static_cast<uint16_t>(pixelThresholdMax)) / 2U);
  rclcpp::AsyncParametersClient::SharedPtr paramClient;

  BoundingBoxList bblist;
  enum class State { INIT, CALIBRATING, RUNNING };
  State state { State::INIT };
  uint8_t initCtr = 0U;
  const uint8_t initCnt = 2U;
  Frame frame;
  CarList carlist;

  bool calibrateThreshold(cv::Mat* cvimg) noexcept;
  bool run(cv::Mat* cvimg, const uint64_t frameId) noexcept;
  bool setExposureTime(const double exposureTime) noexcept;
};

}

#endif // _MAD2_CAMERA_H
