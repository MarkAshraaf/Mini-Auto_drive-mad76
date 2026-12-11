/**
  * MODBAS
  * mbmadvision
  * Vision Node
  *
  * Copyright (C) 2019, Frank Traenkle, http://www.modbas.de
  */

#include "Vision.hpp"
#include "VisionParameters.hpp"
#include <iostream>
#include <cstring>
#include <limits>
#include <vector>
#include <thread>
#include <chrono>
#include <boost/log/core.hpp>
#include <boost/log/expressions.hpp>
#include <boost/log/trivial.hpp>


using namespace std::chrono_literals;

namespace mbmad {


bool Vision::init(rclcpp::Node::SharedPtr node) noexcept
{
  VisionParameters::p()->init(node);
  paramClient = std::make_shared<rclcpp::AsyncParametersClient>(node, "/mad/camera/cameranode");
  for (int iter = 5; !paramClient->wait_for_service(1s) && iter > 0; --iter) {
    // try 5 times to allow bag playback
    if (!rclcpp::ok()) {
      BOOST_LOG_TRIVIAL(info) << "Interrupted while waiting for parameter client service. Exiting.";
      return false;
    }
    BOOST_LOG_TRIVIAL(info) <<  "Parameter client service not availabl"
                                "e, waiting again...";
  }
  return true;
}


bool Vision::step(cv::Mat& cvimgrect, const uint64_t frameId) noexcept
{
  bool health { true };
  const uint32_t downsampleCalibration { 1U };
  static uint32_t downsampleCalibrationCtr { downsampleCalibration };

  //static cv::Mat cvimgrect;
  //cv::remap(cvimg, cvimgrect, m1, m2, cv::INTER_NEAREST, cv::BORDER_CONSTANT);

  // identify bounding boxes
  bblist.clear();
  Row lastRow;
  for (int row = 0; row < cvimgrect.rows; ++row) {
    Row curRow(row, &lastRow, &cvimgrect);
    curRow.traverse(pixelThreshold);
    lastRow = curRow;
  }

  bblist.filter(&cvimgrect, pixelThreshold);

  // FSM
  switch (state) {
  case State::INIT:
    // gain set of camera has initial delay: wait some cycles
    ++initCtr;
    if (initCtr == initCnt) {
      state = State::CALIBRATING;
      downsampleCalibrationCtr = downsampleCalibration;
    }
    break;
  case State::CALIBRATING:
    --downsampleCalibrationCtr;
    if (downsampleCalibrationCtr == 0U) {
      if (frame.calibrate(bblist) == true) {
        BOOST_LOG_TRIVIAL(info) << "frame.calibrate() succeeded: markers: " << bblist.getMarkersCnt() << " pixelThreshold: " <<
                                   static_cast<int>(pixelThreshold) << " gain: " << gain;
        state = State::RUNNING;
      } else if (gain < gainMax) {
        // gain control
        gain += 1.0;
        setGain(gain);
        BOOST_LOG_TRIVIAL(info) << "frame.calibrate() failed: increase gain to: " << gain;
      } else {
        BOOST_LOG_TRIVIAL(info) << "frame.calibrate() failed: gain is already max: " << gain;
      }
      downsampleCalibrationCtr = downsampleCalibration;
    }
    break;
  case State::RUNNING:
    // calibrate camera
    health = calibrateThreshold(&cvimgrect);
    // locate cars
    if (run(&cvimgrect, frameId) == false) {
      // car lost
      const std::string filename = "/tmp/frame" + std::to_string(frameId) + ".png";
      cv::imwrite(filename, cvimgrect);
    }
    break;
  default:
    BOOST_LOG_TRIVIAL(error) << "should never go there";
  }

  // display bounding boxes
  for (auto& bb : bblist.getList()) {
    cv::rectangle(cvimgrect,
                  cv::Point(bb->v[0].s[0], bb->v[0].s[1]),
                  cv::Point(bb->v[1].s[0], bb->v[1].s[1]),
                  255);
  }

  return health;
}

//?????????????????????????????????
bool Vision::calibrateThreshold(cv::Mat* cvimg) noexcept
{
  float maxPixelVal = 255.0F;
  float minPixelVal = 0.0F;
  const int16_t darkOffset = 100;

  for (uint32_t idx = 0; idx < VisionParameters::markersCnt; ++idx) {
    BoundingBoxPtr markerptr = bblist.getMarkers().at(idx);
    if (markerptr != nullptr) {
      float pixelVal = markerptr->getAveragePixel();
      if (pixelVal < maxPixelVal) {
        maxPixelVal = pixelVal;
      }
      int16_t left = markerptr->v[0].s[0];
      int16_t right = markerptr->v[1].s[0];
      if (idx % 2 == 0) {
        left += darkOffset;
        right += darkOffset;
      } else {
        left -= darkOffset;
        right -= darkOffset;
      }
      BoundingBox bbdark(left, right, markerptr->v[0].s[1], markerptr->v[1].s[1]);
      bbdark.computeProperties(cvimg, pixelThreshold);
      pixelVal = bbdark.getAveragePixel();
      if (pixelVal > minPixelVal) {
        minPixelVal = pixelVal;
      }
    }
  }
  pixelThreshold = static_cast<uint8_t>((1.0F - VisionParameters::p()->pixelThresholdScale) * minPixelVal
                                        + VisionParameters::p()->pixelThresholdScale * maxPixelVal);

  // exposure gain control
  if (pixelThreshold < pixelThresholdMin && gain < gainMax) {
    gain += 1.0;
    BOOST_LOG_TRIVIAL(info) << "calibrateThreshold: increase gain to: " << gain << " pixelThreshold: " << static_cast<uint16_t>(pixelThreshold);
    setGain(gain);
  } else if (pixelThreshold > pixelThresholdMax && gain > gainMin) {
    gain -= 1.0;
    BOOST_LOG_TRIVIAL(info) << "calibrateThreshold: decrease gain to: " << gain << " pixelThreshold: " << static_cast<uint16_t>(pixelThreshold);
    setGain(gain);
  }

  return bblist.getMarkersCnt() == VisionParameters::markersCnt;
}

bool Vision::run(cv::Mat* cvimg, const uint64_t frameId) noexcept // identify cars
{
  bool ret = true;

  // copy old carlist from last frame step
  CarList oldcarlist = carlist;
  const size_t oldcarlistsize = oldcarlist.size();
  // clear new carlist
  carlist.clear();
  // temporary new carlist
  std::vector<Car> newcarlist;
  // locate and identify cars
  for (auto bb1 = bblist.getList().begin(); bb1 != bblist.getList().end(); ++bb1) {
    if ((*bb1)->getType() == BoundingBox::Type::CAR) {
      auto bb2 = bb1;
      ++bb2;
      for (; bb2 != bblist.getList().end(); ++bb2) {
        if ((*bb2)->getType() == BoundingBox::Type::CAR) {
          Car car;
          if (Car::createCar(**bb2, **bb1,
                             frame,
                             frameId,
                             car) == true) {
            newcarlist.push_back(car);
          }
        }
      }
    }
  }

  // traverse possible cars
  bool carFound { false };
  do { // traverse as long as cars have been found, in order to detect cars in a row
    carFound = false;
    for (auto& car : newcarlist) {
      // car is only valid if either of the 2 bounding boxes belongs to exactly one car
      if ((car.bbrear->numberOfCars == 1U && car.bbfront->numberOfCars > 0U)
          || (car.bbrear->numberOfCars > 0U && car.bbfront->numberOfCars == 1U)) {
        carFound = true;
        car.bbrear->numberOfCars--;
        car.bbfront->numberOfCars--;
        float distMin = std::numeric_limits<float>::max();
        uint8_t carid = Car::invalidCarid;
        for (const auto& oldpair : oldcarlist) {
          BOOST_LOG_TRIVIAL(debug) << "oldcarid=" << static_cast<uint16_t>(oldpair.second.carid);
          if (oldpair.second.carid != Car::invalidCarid) {
            // this old car has not yet been matched and has a valid carid
            const float dist = car.distCars(oldpair.second);
            if (dist >= 0.0F && dist < distMin) {
              // valid pair of cars
              distMin = dist;
              carid = oldpair.second.carid;
            }
          }
        }
        if (carid != Car::invalidCarid) {
          // matching old car found
          BOOST_LOG_TRIVIAL(debug) << "matching car with carid " << static_cast<uint16_t>(carid) << " found in oldlist";
          if (oldcarlist.at(carid).validFrameCnt < Car::validFrameCntThreshold) {
            // matching old car is uncertain
            car.computeCarId(cvimg);
            if (car.carid == carid) {
              // new car matches to old car: old car gets more certain
              car.validFrameCnt = oldcarlist.at(carid).validFrameCnt + 1U;
            } else {
              // new car does not match old car: remove it
              BOOST_LOG_TRIVIAL(error) << "new carid " << static_cast<uint16_t>(car.carid) << " does not match old carid "
                                       << static_cast<uint16_t>(carid);
              ret = false;
            }
          } else {
            // matching old car is certain
            car.carid = carid;
            car.validFrameCnt = oldcarlist.at(carid).validFrameCnt;
          }
          oldcarlist.erase(carid); // remove carid from old list
        } else {
          // no matching old car found
          // detect carid by vision
          car.computeCarId(cvimg);
          if (car.carid == Car::invalidCarid) {
            BOOST_LOG_TRIVIAL(error) << "no matching old car found and carid not detected on car with position" <<
                                        " (" << car.frontPixel.s[0] << "," << car.frontPixel.s[1] << ")" <<
                                        " = (" << car.front.s[0] << "," << car.front.s[1] << ")m";
            ret = false;
          }
        }
        if (car.carid != Car::invalidCarid && carlist.find(car.carid) != carlist.end()) {
          BOOST_LOG_TRIVIAL(error) << "non-unique carid " << static_cast<uint16_t>(car.carid) << " on car with position" <<
                                      " (" << car.frontPixel.s[0] << "," << car.frontPixel.s[1] << ")" <<
                                      " = (" << car.front.s[0] << "," << car.front.s[1] << ")m";
          ret = false;
        } else {
          carlist.emplace(car.carid, car);
        }
      } // if ((car.bbrear->numberOfCars == 1U && car.bbf ...
    } // for (auto& car : newcarlist)
  } while (carFound == true); // do


  if (ret == false || carlist.size() != oldcarlistsize) {
    BOOST_LOG_TRIVIAL(debug) << "Bounding Boxes: center, diag, pixelsum, whitepixelsum, pixelangle, pixeleig0/pixeleig1, numberOfCars";
    for (auto it = bblist.getList().begin(); it != bblist.getList().end(); ++it)
    {
      BOOST_LOG_TRIVIAL(debug) << "(" << (*it)->getCenter().s[0]
                               << "," << (*it)->getCenter().s[1] << ")"
                               << " " << (*it)->getDiag()
                               << " " << (*it)->getPixelSum()
                               << " " << (*it)->getWhitePixelSum()
                               << " " << Utils::rad2deg((*it)->getPixelAngle())
                               << " " << (*it)->getPixelEigDiv()
                               << " " << (*it)->getTypeString()
                               << " " << (*it)->numberOfCars;
    }
    BOOST_LOG_TRIVIAL(error) << "run() end: frameid=" << frameId << " size(carlist)=" << carlist.size()
                             << " size(oldcarlist)=" << oldcarlistsize
                             << " size(newcarlist)=" << newcarlist.size();
    ret = false;
  }

  // publish cars to ROS
//   TODO: if (carlist.size() > 0) {
//    CarList::data()->write(carlist);
//  }

  // display cars
  for (const auto& car : carlist) {
    cv::line(*cvimg,
                  cv::Point(car.second.rearPixel.s[0], car.second.rearPixel.s[1]),
                  cv::Point(car.second.frontPixel.s[0], car.second.frontPixel.s[1]),
                  255);
  }

  return ret;
}

bool Vision::setGain(const double gain) noexcept
{
  if (paramClient->service_is_ready()) {
    paramClient->set_parameters({ rclcpp::Parameter("gain", gain) });
  }
  return true;
}

bool Vision::setExposureTime(const double exposureTime) noexcept
{
  if (paramClient->service_is_ready()) {
    paramClient->set_parameters({ rclcpp::Parameter("exposureTime", exposureTime) });
  }
  return true;
}

}
