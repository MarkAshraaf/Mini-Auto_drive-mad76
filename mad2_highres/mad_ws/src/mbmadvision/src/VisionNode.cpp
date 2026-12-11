/**
  * MODBAS
  * mbmadvision
  * Vision Node
  *
  * Copyright (C) 2019, Frank Traenkle, http://www.modbas.de
  */


#include <memory>
#include <cstdint>
#include <iostream>
#include <string>
#include <ostream>
#include <rclcpp/rclcpp.hpp>
//#include <opencv2/highgui/highgui.hpp>
//#include <opencv2/imgproc/imgproc.hpp>
#include <cv_bridge/cv_bridge.h>
#include <sensor_msgs/image_encodings.hpp>
#include <diagnostic_updater/diagnostic_updater.hpp>
#include <image_transport/image_transport.hpp>
#include "mbmadmsgs/msg/image.hpp"
#include "mbmadmsgs/msg/car_outputs_list.hpp"
#include "mbmadmsgs/msg/fault_injection.hpp"
#include "mbmad/CheckpointGraph.hpp"
#include "mbmad/CarParameters24.hpp"
#include "mbsafe/Platform.hpp"
#include "mbsafe/CheckpointSequence.hpp"
#include "mbsafe/CheckpointDeadlineMonitor.hpp"
#include "mbsafe/CheckpointCounterMonitor.hpp"
#include "mbsafe/CheckpointJitterMonitor.hpp"
#include "mbsafe/Task.hpp"
#include "Vision.hpp"
#include "mbsafe/SingleHealth.hpp"
#include <regex>

namespace mbmad
{

using namespace std::chrono_literals;
const std::string namespaceDefault { "/mad/vision" };

/**
* @brief The VisionNode C++ class
*/
class VisionNode : public rclcpp::Node
{
public:
  /**
   * @brief The only constructor which is called on class instantiation
   * @param[in] samplingTimeArg The sampling time [ s ]
   */
  VisionNode()
    : Node { "visionnode", namespaceDefault }
  {
    cpSeq.registerMonitor(cpCounterMonReceive);
    cpSeq.registerMonitor(cpJitterMonReceive);
    cpSeq.registerMonitor(cpDeadlineMonReceive);
    cpSeq.registerMonitor(cpDeadlineMonPublish);
    cpSeq.registerMonitor(cpGraphMon);
    cpSeq.health().registerSubHealth(healthCarList);
    cpSeq.health().registerSubHealth(healthVision);

    diagUpdater.setHardwareID(get_name());
    diagUpdater.add("CheckpointSequence", this, &VisionNode::diagCheckpointSequence);
  }

  bool init()
  {
    boost::log::core::get()->set_filter(
            boost::log::trivial::severity >= boost::log::trivial::info
            );

    vision.init(this->shared_from_this());

    rclcpp::QoS qosImage { rclcpp::KeepLast(1) };
    qosImage.best_effort();
    //qosImage.reliable();
    std::string namespaceTopic { "/mad/camera" };
    std::string name = this->get_namespace();
    if (name != namespaceDefault && name.length() > namespaceDefault.length()) {
        namespaceTopic = namespaceTopic + name.substr(namespaceDefault.length());
    }
    subImage = create_subscription<mbmadmsgs::msg::Image>(
      namespaceTopic + "/image", qosImage, std::bind(&VisionNode::imageCallback, this, std::placeholders::_1));

    rclcpp::QoS qosFault { rclcpp::KeepLast(1) };
    qosFault.reliable().transient_local();
    subFaultMode = create_subscription<mbmadmsgs::msg::FaultInjection>(
      "/mad/visionswitchtest/faultinjection", qosFault, std::bind(&VisionNode::faultmodeCallback, this, std::placeholders::_1));
    pubRosImage = image_transport::create_publisher(this, "rosimage", rmw_qos_profile_default);

    rclcpp::QoS qosOutputs { rclcpp::KeepLast(1) };
    qosOutputs.reliable();
    pubOutputs = create_publisher<mbmadmsgs::msg::CarOutputsList>("caroutputs", qosOutputs);

    visionFaultMode.faultmode = "FaultFree";
    visionFaultMode.parameter_list.clear();
    visionFaultMode.test_namespace = "default";

    return true;
  }

private:
  rclcpp::AsyncParametersClient::SharedPtr paramClient;

  rclcpp::Subscription<mbmadmsgs::msg::Image>::SharedPtr subImage;
  rclcpp::Subscription<mbmadmsgs::msg::FaultInjection>::SharedPtr subFaultMode;
  rclcpp::Publisher<mbmadmsgs::msg::CarOutputsList>::SharedPtr pubOutputs;
  image_transport::Publisher pubRosImage;

  mbsafe::CheckpointSequence cpSeq { *this, CheckpointGraph::lastCheckpoint };
  mbsafe::CheckpointCounterMonitor cpCounterMonReceive { *this, cpSeq,
                                    CheckpointGraph::Checkpoint::VisionStart };
  mbsafe::CheckpointJitterMonitor cpJitterMonReceive { *this, cpSeq,
                                    CheckpointGraph::Checkpoint::VisionStart,
                                    0.5 * static_cast<double>(mbmad::CarParameters::p()->Tva),
                                    1.5 * static_cast<double>(mbmad::CarParameters::p()->Tva), 0, 1 };
  mbsafe::CheckpointDeadlineMonitor cpDeadlineMonReceive { *this, cpSeq,
                                    CheckpointGraph::Checkpoint::CameraPublish,
                                    CheckpointGraph::Checkpoint::VisionStart,
                                    0.0, CheckpointGraph::maxDeadline, 0, 1 };
  mbsafe::CheckpointDeadlineMonitor cpDeadlineMonPublish { *this, cpSeq,
                                    CheckpointGraph::Checkpoint::CameraStart,
                                    CheckpointGraph::Checkpoint::VisionPublish,
                                    0.0, CheckpointGraph::maxDeadline, 0, 1 };
  mbsafe::CheckpointGraphMonitor cpGraphMon { *this, CheckpointGraph::graph };
  diagnostic_updater::Updater diagUpdater { this, 1.0 };

  cv_bridge::CvImage cvImage;
  Vision vision;
  uint64_t seqCtr { 0ULL };

  mbsafe::SingleHealth healthCarList { "Car detection status", 0, 3 };
  mbsafe::SingleHealth healthVision { "Reference markers health" };

  // parameters for fault injection
  mbmadmsgs::msg::FaultInjection visionFaultMode;
  std::string visionNamespace {"default"};

  std::mutex visionMutex;

  /**
   * @brief faultmodeCallback - sets parameter for specific test case
   * @param[in] faultmode - defines fault injection parameter
   * @param ->faultmode - test case name (string)
   * @param ->test_namespace - regex that defines vision namespace (string)
   * @param ->parameter_list - defines carid, parameter offset for test cases
   */
  void faultmodeCallback(const mbmadmsgs::msg::FaultInjection::SharedPtr faultmode)
  {
      visionFaultMode.faultmode = faultmode->faultmode;
      visionFaultMode.test_namespace = faultmode->test_namespace;
      visionFaultMode.parameter_list = faultmode->parameter_list;
      BOOST_LOG_TRIVIAL(debug) << "Fault Injection";
  }

  void imageCallback(const mbmadmsgs::msg::Image::SharedPtr msg)
  {
    std::lock_guard<std::mutex> lock(visionMutex);
    visionNamespace = this->get_namespace();
    BOOST_LOG_TRIVIAL(debug) << visionNamespace << " Callback";
    BOOST_LOG_TRIVIAL(debug) << " Callback vision namespace: " << visionNamespace;
    BOOST_LOG_TRIVIAL(debug) << visionFaultMode.faultmode << " for " << visionFaultMode.test_namespace << std:: endl;

    if (seqCtr == 0ULL) { // avoid long runtimes on first calls
      cvImage.encoding = msg->image.encoding;
      cvImage.header = msg->image.header;
      cvImage.image.create(static_cast<int>(msg->image.height),
                           static_cast<int>(msg->image.width),
                           CV_8UC1);
    } else {
      cpSeq.init(msg->cpseq);
      cpSeq.update(CheckpointGraph::Checkpoint::VisionStart);
      mbmadmsgs::msg::CarOutputsList msgOutputsList;

      std::memcpy(cvImage.image.ptr(), msg->image.data.data(), msg->image.height * msg->image.width);
      if (vision.step(cvImage.image, msg->cpseq.cpseq.at(msg->cpseq.cur_cpid).seqctr)) {
        healthVision.recover();
      } else {
        healthVision.update(false, "less than 4 reference markers detected", "car detection deactivated");
      }

      msgOutputsList.cpseq = cpSeq.message();

      for (const auto& car : vision.getCarList()) {
        mbmadmsgs::msg::CarOutputs msgOutputs;
        msgOutputs.carid = car.second.carid;
        msgOutputs.s.at(0) = car.second.front.s[0];
        msgOutputs.s.at(1) = car.second.front.s[1];
        msgOutputs.psi = car.second.psi;
        msgOutputs.prob = 1.0F;
        msgOutputsList.list.push_back(msgOutputs);
      }

      /*
       * test case: fault injection
       */
      if (regex_match(visionNamespace, std::regex(visionFaultMode.test_namespace))) { // only do fault injection for defined VisionNode
        BOOST_LOG_TRIVIAL(debug) << "SetTestParameter for testVision0 ";
        setTestParameter(visionFaultMode, msgOutputsList);
      }

      // health of /mad/vision*/caroutputs includes health of car detection
      if (msgOutputsList.list.empty()) {
        healthCarList.update(false, "fatal error: no cars are detected",
                          "gain or exposure time may be set wrong "
                          "or vehicles can be at the edge of the track");
        BOOST_LOG_TRIVIAL(debug) << "empty carList detected";
      } else {
        healthCarList.update(true, "cars are detected", "");
      }

      BOOST_LOG_TRIVIAL(debug) << "Publish data for " << this->get_namespace() << ": health-" << msgOutputsList.cpseq.health << ", emptyList(): " << msgOutputsList.list.empty()
                << "CarListsize: " << msgOutputsList.list.size();
      cpSeq.update(CheckpointGraph::Checkpoint::VisionPublish);

      msgOutputsList.cpseq = cpSeq.message();

      if (msgOutputsList.cpseq.health == false) {
        BOOST_LOG_TRIVIAL(debug) << "msgListcpseqHealth false";
      }
      pubOutputs->publish(msgOutputsList);
      pubRosImage.publish(cvImage.toImageMsg());
    }
    ++seqCtr;
  }

  /**
   * @brief step function to execute one sampling step
   */
  void step()
  {
  }

  /**
   * @brief setTestParameter - specific fault injection for test cases (faultmode)
   * @param[in] faultmode - defines fault injection parameter
   * @param[in/out] msgOutputsList - manipulated object during fault injection
   */
  void setTestParameter(mbmadmsgs::msg::FaultInjection& faultmode, mbmadmsgs::msg::CarOutputsList& msgOutputsList)
  {
    if (faultmode.faultmode == "SetGainMax") {
      vision.setGain(vision.gainMax);
    } else if (faultmode.faultmode == "SetEmptyCarList") {
      msgOutputsList.list.clear();
    } else if (faultmode.faultmode == "DeleteSingleCar") {
      uint8_t cnt { 0U }; // used to find position of car in unsorted msgOutputsList
      auto it = msgOutputsList.list.begin();
      for (const auto& car : msgOutputsList.list) {
        if (car.carid == static_cast<int>(faultmode.parameter_list.at(0))) {
          msgOutputsList.list.erase(it + cnt);
        }
        ++cnt;
      }
      cnt = 0U;
    } else if (faultmode.faultmode == "SetVisionHealthFalse") {
      msgOutputsList.cpseq.health = false;
    } else if (faultmode.faultmode == "ChangeCarData") {
      uint8_t cnt { 0U };
      for (const auto& car : msgOutputsList.list) {
        if (car.carid == static_cast<int>(faultmode.parameter_list.at(0))) {
          BOOST_LOG_TRIVIAL(debug) << "Change x-coordinate of car " << car.carid << ": " << msgOutputsList.list.at(cnt).s.at(0)
                    << "to " << msgOutputsList.list.at(cnt).s.at(0) + faultmode.parameter_list.at(1);
          BOOST_LOG_TRIVIAL(debug) << "Change y-coordinate of car " << car.carid << ": " << msgOutputsList.list.at(cnt).s.at(1)
                    << "to " << msgOutputsList.list.at(cnt).s.at(1) + faultmode.parameter_list.at(2);
          BOOST_LOG_TRIVIAL(debug) << "Change psi of car " << car.carid << ": " << msgOutputsList.list.at(cnt).psi
                    << "to " << msgOutputsList.list.at(cnt).psi + faultmode.parameter_list.at(3);
          msgOutputsList.list.at(cnt).s.at(0) = msgOutputsList.list.at(cnt).s.at(0) + faultmode.parameter_list.at(1);
          msgOutputsList.list.at(cnt).s.at(1) = msgOutputsList.list.at(cnt).s.at(1) + faultmode.parameter_list.at(2);
          msgOutputsList.list.at(cnt).psi = msgOutputsList.list.at(cnt).psi + faultmode.parameter_list.at(3);
        }
        ++cnt;
      }
      cnt = 0U;
    } else {
      faultmode.faultmode = "default";
    }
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

