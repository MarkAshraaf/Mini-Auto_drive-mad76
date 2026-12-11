/**
  * MODBAS
  * mbmadspinnaker
  * Spinnaker Camera Node
  *
  * Copyright (C) 2019, Frank Traenkle, http://www.modbas.de
  */

#include <memory>
#include <cstring>
#include <cstdint>
#include <iostream>
#include <Spinnaker.h>
#include <SpinGenApi/SpinnakerGenApi.h>
#include <rclcpp/rclcpp.hpp>
#include <rcl_interfaces/msg/set_parameters_result.hpp>
#include <diagnostic_updater/diagnostic_updater.hpp>
#include "mbmadmsgs/msg/image.hpp"
#include "mbmad/CheckpointGraph.hpp"
#include "mbmad/CarParameters24.hpp"
#include "mbsafe/Platform.hpp"
#include "mbsafe/CheckpointSequence.hpp"
#include "mbsafe/CheckpointDeadlineMonitor.hpp"
#include "mbsafe/CheckpointJitterMonitor.hpp"
#include "mbsafe/CheckpointCounterMonitor.hpp"
#include "mbsafe/CombinedHealth.hpp"
#include "mbsafe/Task.hpp"

namespace mbmad
{

using namespace std::chrono_literals;

/**
* @brief The CameraNode C++ class
*/
class CameraNode : public rclcpp::Node
{
public:
  /**
   * @brief The only constructor which is called on class instantiation
   * @param[in] samplingTimeArg The sampling time [ s ]
   */
  CameraNode()
    : Node { "cameranode", "/mad/camera" }
  {
    cpSeq.registerMonitor(cpJitterMonAcquisition);
    cpSeq.registerMonitor(cpCounterMonReceive);
    cpSeq.registerMonitor(cpJitterMonReceive);
    cpSeq.registerMonitor(cpDeadlineMonPublish);
    cpSeq.registerMonitor(cpJitterMonPublish);
    cpSeq.registerMonitor(cpGraphMon);
    diagUpdater.setHardwareID(get_name());
    diagUpdater.add("CheckpointSequence", this, &CameraNode::diagCheckpointSequence);
    paramCallbackHandle = add_on_set_parameters_callback(std::bind(&CameraNode::callbackParamChange, this,
                                   std::placeholders::_1));
  }

  bool init()
  {
    rclcpp::QoS qos { rclcpp::KeepLast(1) };
    qos.best_effort();
    //qos.reliable();
    pubImage = create_publisher<mbmadmsgs::msg::Image>("image", qos);
    try {
      std::cout << "camera init called" << std::endl;
      system = Spinnaker::System::GetInstance();
      camera = 0L;
      Spinnaker::CameraList camList = system->GetCameras();
      uint32_t camCnt = camList.GetSize();
      std::cout << "number of cameras found = " << camCnt << std::endl;
      if (camCnt == 0U) {
        std::cerr << "no camera found" << std::endl;
        return false;
      }
      std::cout << "initializing camera with serial number " << cameraSerial << std::endl;
      camera = camList.GetBySerial(std::to_string(cameraSerial));
      camera->Init();
      std::cout << "camera initialized" << std::endl;
      camera->AcquisitionStop();
      std::cout << "acquisition stopped" << std::endl;
      if (camera->PixelFormat.GetValue() != Spinnaker::PixelFormat_Mono8) {
        std::cerr << "camera has pixel format " << camera->PixelFormat.GetValue()
                                 << " but must have " << Spinnaker::PixelFormat_Mono8 << std::endl;
        return false;
      }
      if (camera->Width.GetValue() != width) {
        std::cerr << "image width is " << camera->Width.GetValue()
                                 << " but must be " << width << std::endl;
        return false;
      }
      if (camera->Height.GetValue() != height) {
        std::cerr << "image height is " << camera->Height.GetValue()
                                 << " but must be " << height << std::endl;
        return false;
      }
      std::cout << "image format verified" << std::endl;
      camera->ExposureMode.SetValue(Spinnaker::ExposureMode_Timed);
      camera->ExposureAuto.SetValue(Spinnaker::ExposureAuto_Off);
      camera->ExposureTime.SetValue(exposureTime);
      std::cout << "exposure time set" << std::endl;
      camera->AcquisitionMode.SetValue(Spinnaker::AcquisitionMode_Continuous);
      if (!setNodeMapEntryEnum(&camera->GetNodeMap(), "AcquisitionFrameRateAuto", "Off")) {
        return false;
      }
      if (!setNodeMapEntryBool(&camera->GetNodeMap(), "AcquisitionFrameRateEnabled", true)) {
        return false;
      }
      camera->AcquisitionFrameRate.SetValue(fps);
      const double fpsGet = camera->AcquisitionFrameRate.GetValue();
      std::cout << "frame rate required=" << fps << " actual=" << fpsGet  << std::endl;
      camera->GainAuto.SetValue(Spinnaker::GainAuto_Off);
      camera->Gain.SetValue(gain);
      std::cout << "gain set" << std::endl;
      //camera->Gamma.SetValue(gamma);
      camera->TLStream.StreamBufferCountMode.SetValue(Spinnaker::StreamBufferCountMode_Manual);
      camera->TLStream.StreamBufferCountManual.SetValue(1);
      camera->TLStream.StreamBufferHandlingMode.SetValue(Spinnaker::StreamBufferHandlingMode_NewestOnly);
      std::cout << "stream buffer mode set" << std::endl;
      if (!setNodeMapEntryEnum(&camera->GetNodeMap(), "ChunkSelector", "FrameCounter")) {
        return false;
      }
      if (!setNodeMapEntryBool(&camera->GetNodeMap(), "ChunkEnable", true)) {
        return false;
      }
      if (!setNodeMapEntryEnum(&camera->GetNodeMap(), "ChunkSelector", "ExposureTime")) {
        return false;
      }
      if (!setNodeMapEntryBool(&camera->GetNodeMap(), "ChunkEnable", true)) {
        return false;
      }
      if (!setNodeMapEntryBool(&camera->GetNodeMap(), "ChunkModeActive", true)) {
        return false;
      }
      std::cout << "chunk data selected" << std::endl;
      camera->BeginAcquisition();
      std::cout << "camera acquisition started" << std::endl;
    } catch (Spinnaker::Exception& ex) {
      std::cerr << "Spinnaker exception: " << ex.GetErrorMessage() << std::endl;
      if (camera != 0) {
        camera->DeviceReset();
        std::cout << "camera device reset" << std::endl;
      }
      return false;
    }

    // clear camera buffer
    std::this_thread::sleep_for(200ms);
    for (;;) {
      try {
        camera->GetNextImage(0);
      } catch (Spinnaker::Exception &ex) {
        std::cout << "Image buffer is empty. Spinnaker exception: " << ex.GetErrorMessage() << std::endl;
        break;
      }
    }

    // initialize image message
    imageMsg.image.height = height;
    imageMsg.image.width = width;
    imageMsg.image.encoding = "mono8";
    imageMsg.image.is_bigendian = 0U;
    imageMsg.image.step = width;
    imageMsg.image.data.resize(width * height, 0U);

    // start task
    task.start();

    return true;
  }

  bool exit()
  {
    std::cout << "CameraNode::exit() invoked" << std::endl;
    std::cout << "task.stop()" << std::endl;
    task.stop();
    std::cout << "EndAcquisition()" << std::endl;
    camera->EndAcquisition();
    camera = 0L;
    std::cout << "Clear()" << std::endl;
    system->GetCameras().Clear();
    std::cout << "ReleaseInstance()" << std::endl;
    system->ReleaseInstance();

    return true;
  }

private:
  static constexpr double USEC_PER_SEC { 1e6 };
  static constexpr int64_t PeriodMicro { static_cast<int64_t>(static_cast<double>(mbmad::CarParameters::Tva) * USEC_PER_SEC) };
  const double fps { USEC_PER_SEC / static_cast<double>(PeriodMicro) };
  static constexpr int width { 1280 };
  static constexpr int height { 1024 };
  const double exposureTimeMin { 500.0 };
  const double exposureTimeMax { 4000.0 };
  const double gainMin { 1.0 };
  const double gainMax { 18.0 };
  OnSetParametersCallbackHandle::SharedPtr paramCallbackHandle;
  int32_t cameraSerial = declare_parameter<int32_t>("cameraSerial", 18379224);
  double exposureTime = declare_parameter<double>("exposureTime", exposureTimeMax);
  double gain = declare_parameter<double>("gain", gainMin);
  Spinnaker::SystemPtr system { 0L };
  Spinnaker::CameraPtr camera { 0L };
  mbmadmsgs::msg::Image imageMsg;
  uint64_t seqCtr { 0ULL };

  mbsafe::CheckpointSequence cpSeq { *this, CheckpointGraph::lastCheckpoint };
  mbsafe::CheckpointJitterMonitor cpJitterMonAcquisition { *this, cpSeq,
                                    CheckpointGraph::Checkpoint::CameraAcquisition,
                                    0.5 / fps,
                                    1.5 / fps };
  mbsafe::CheckpointCounterMonitor cpCounterMonReceive { *this, cpSeq,
                                    CheckpointGraph::Checkpoint::CameraStart };
  mbsafe::CheckpointJitterMonitor cpJitterMonReceive { *this, cpSeq,
                                    CheckpointGraph::Checkpoint::CameraStart,
                                    0.5 / fps,
                                    1.5 / fps };
  mbsafe::CheckpointDeadlineMonitor cpDeadlineMonPublish { *this, cpSeq,
                                    CheckpointGraph::Checkpoint::CameraStart,
                                    CheckpointGraph::Checkpoint::CameraPublish,
                                    0.0, 1.0e-3 };
  mbsafe::CheckpointJitterMonitor cpJitterMonPublish { *this, cpSeq,
                                    CheckpointGraph::Checkpoint::CameraPublish,
                                    0.5 / fps,
                                    1.5 / fps };
  mbsafe::CheckpointGraphMonitor cpGraphMon { *this, CheckpointGraph::graph };
  diagnostic_updater::Updater diagUpdater { this, 1.0 };
  mbsafe::Task<10U*1024U*1024U, 91> task { std::bind(&CameraNode::step, this), 0L };
  rclcpp::Publisher<mbmadmsgs::msg::Image>::SharedPtr pubImage;

  /**
   * @brief step function to execute one sampling step
   */
  void step()
  {
    Spinnaker::ImagePtr image = camera->GetNextImage();
    if (seqCtr > 2ULL) { // avoid long runtimes on first calls
      cpSeq.init(CheckpointGraph::lastCheckpoint);
      rclcpp::Time timeAcquisition { static_cast<int64_t>(image->GetTimeStamp()) };
      cpSeq.update(CheckpointGraph::Checkpoint::CameraAcquisition, image->GetFrameID(),
                   timeAcquisition);
      cpSeq.update(CheckpointGraph::Checkpoint::CameraStart);
//      if (image->IsIncomplete()) {
//        std::cerr << "image incomplete with image status" << image->GetImageStatus() << std::endl;
//      }
      imageMsg.image.header.stamp = now();
      std::memcpy(imageMsg.image.data.data(), image->GetData(), width * height);
      cpSeq.update(CheckpointGraph::Checkpoint::CameraPublish);

      imageMsg.cpseq = cpSeq.message();
      pubImage->publish(imageMsg);
    }
    image->Release();
    ++seqCtr;
    //std::cout << "seqCtr = " << seqCtr << std::endl;
  }

  void diagCheckpointSequence(diagnostic_updater::DiagnosticStatusWrapper& stat)
  {
    cpSeq.health().diag(stat);
  }


  bool setNodeMapEntryBool(Spinnaker::GenApi::INodeMap* nodeMap,
                           const std::string& nodeName, const bool value) noexcept
  {
    Spinnaker::GenApi::CBooleanPtr enable = nodeMap->GetNode(nodeName.c_str());
    if (!Spinnaker::GenApi::IsAvailable(enable) || !Spinnaker::GenApi::IsReadable(enable)) {
      std::cerr << "camera node " << nodeName << " is not available." << std::endl;
      return false;
    }
    enable->SetValue(value);
    return true;
  }

  bool setNodeMapEntryEnum(Spinnaker::GenApi::INodeMap* nodeMap,
                               const std::string& nodeName, const std::string& value) noexcept
  {
    Spinnaker::GenApi::CEnumerationPtr enumeration = nodeMap->GetNode(nodeName.c_str());
    if (!Spinnaker::GenApi::IsAvailable(enumeration) || !Spinnaker::GenApi::IsReadable(enumeration)) {
      std::cerr << "camera node " << nodeName << " is not available." << std::endl;
      return false;
    }
    Spinnaker::GenApi::CEnumEntryPtr entry = enumeration->GetEntryByName(value.c_str());
    if (!Spinnaker::GenApi::IsAvailable(entry) || !Spinnaker::GenApi::IsReadable(entry)) {
      std::cerr << "entry " << value << " in camera node " << nodeName << " is not available."  << std::endl;
      return false;
    }
    enumeration->SetIntValue(entry->GetValue());
    return true;
  }

  rcl_interfaces::msg::SetParametersResult callbackParamChange(const std::vector<rclcpp::Parameter>& paramList)
  {
    rcl_interfaces::msg::SetParametersResult result;
    result.successful = false;

    for (auto param : paramList) {
      if (param.get_name() == "gain") {
        const double val = param.get_value<double>();
        if (val >= gainMin && val <= gainMax) {
          try {
            camera->Gain.SetValue(val);
            std::cout << "setting gain to " << val << std::endl;
            gain = val;
            result.successful = true;
          } catch (Spinnaker::Exception& ex) {
            result.reason = ex.GetErrorMessage();
          }
        } else {
          result.reason = "gain is out of range";
        }
      } else if (param.get_name() == "exposureTime") {
        const double val = param.get_value<double>();
        if (val >= exposureTimeMin && val <= exposureTimeMax) {
          try {
            camera->ExposureTime.SetValue(val);
            exposureTime = val;
            result.successful = true;
          } catch (Spinnaker::Exception& ex) {
            result.reason = ex.GetErrorMessage();
          }
        } else {
          result.reason = "exposureTime is out of range";
        }
      } else {
        result.reason = "unknown parameter " + param.get_name();
      }
    }

    return result;
  }

};

}

int main(int argc, char **argv)
{
  rclcpp::init(argc, argv);
  if (mbsafe::Platform::init(1000ULL, false, false)
        && mbsafe::Platform::setPrio(SCHED_FIFO, 90)
        && mbsafe::Platform::prefaultStack<1000ULL>()) {
    std::shared_ptr<mbmad::CameraNode> node = std::make_shared<mbmad::CameraNode>();
    if (node->init()) {
      rclcpp::spin(node);
      node->exit();
    }
    mbsafe::Platform::exit();
  }
  rclcpp::shutdown();

  return EXIT_SUCCESS;
}

