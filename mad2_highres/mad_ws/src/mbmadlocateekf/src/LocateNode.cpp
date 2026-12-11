/**
  * MODBAS
  * madcar
  * LocateNode
  *
  * Copyright (C) 2019, Frank Traenkle, http://www.modbas.de
  */

#include <memory>
#include <cstdint>
#include <unordered_map>
#include <rclcpp/rclcpp.hpp>
#include <diagnostic_updater/diagnostic_updater.hpp>
#include <geometry_msgs/msg/pose.hpp>
#include <std_msgs/msg/float32_multi_array.hpp>
#include "mbsafe/Platform.hpp"
#include "mbsafe/CheckpointSequence.hpp"
#include "mbsafe/CheckpointDeadlineMonitor.hpp"
#include "mbsafe/CheckpointJitterMonitor.hpp"
#include "mbsafe/Task.hpp"
#include "mbmadmsgs/msg/car_outputs_list.hpp"
#include "mbmadmsgs/msg/car_outputs_ext_list.hpp"
#include "mbmadmsgs/msg/car_inputs.hpp"
#include "mbmad/CarParameters24.hpp"
#include "mbmad/CheckpointGraph.hpp"
#include "Car.hpp"


namespace mbmad
{

using namespace std::chrono_literals;

/**
* @brief The LocateNode C++ class
*/
class LocateNode : public rclcpp::Node
{
public:
  /**
   * @brief The only constructor which is called on class instantiation
   */
  LocateNode()
    : Node { "locatenode", "/mad/ekf" }
  {
    cpSeq.registerMonitor(cpJitterMonReceive);
    cpSeq.registerMonitor(cpDeadlineMonPublish);
    cpSeq.registerMonitor(cpGraphMon);
    diagUpdater.setHardwareID(get_name());
    diagUpdater.add("CheckpointSequence", this, &LocateNode::diagCheckpointSequence);
  }

  bool init()
  {
    rclcpp::QoS qos { rclcpp::KeepLast(1) };
    qos.reliable();
    subOutputs = create_subscription<mbmadmsgs::msg::CarOutputsList>(
      "/mad/vision/caroutputs", qos, std::bind(&LocateNode::outputsCallback, this, std::placeholders::_1));
    //subCarInputs = create_subscription<mbmadmsgs::msg::CarInputs>(
    //  "/mad/car0/carinputs", qos, std::bind(&LocateNode::inputsCallback, this, std::placeholders::_1));

    // listen to the carinputs - messages of all cars
    for (uint32_t id = 0U; id < CarParameters::p()->carCnt; ++id) {
      subCarInputs.push_back(
            create_subscription<mbmadmsgs::msg::CarInputs>("/mad/car" +  std::to_string(id) + "/carinputs",
                                                           qos,
                                                           std::bind(&LocateNode::inputsCallback, this, std::placeholders::_1)));
    }

    pubOutputsExt = create_publisher<mbmadmsgs::msg::CarOutputsExtList>("caroutputsext", qos);
    pubPose = create_publisher<geometry_msgs::msg::Pose>("pose", qos);
    pubDebug = create_publisher<std_msgs::msg::Float32MultiArray>("debug", qos);
    //task.start();
    return true;
  }

private:
  mbsafe::CheckpointSequence cpSeq { *this, CheckpointGraph::lastCheckpoint };
  mbsafe::CheckpointJitterMonitor cpJitterMonReceive { *this, cpSeq,
                                    CheckpointGraph::Checkpoint::LocateStart,
                                    0.5 * static_cast<double>(mbmad::CarParameters::p()->Tva),
                                    1.5 * static_cast<double>(mbmad::CarParameters::p()->Tva) };
  mbsafe::CheckpointDeadlineMonitor cpDeadlineMonPublish { *this, cpSeq,
                                    CheckpointGraph::Checkpoint::CameraStart,
                                    CheckpointGraph::Checkpoint::LocatePublish,
                                    0.0, CheckpointGraph::maxDeadline };
  mbsafe::CheckpointGraphMonitor cpGraphMon { *this, CheckpointGraph::graph };
  diagnostic_updater::Updater diagUpdater { get_node_base_interface(),
        get_node_logging_interface(), get_node_parameters_interface(),
        get_node_timers_interface(), get_node_topics_interface(),
        1.0 };
  rclcpp::Subscription<mbmadmsgs::msg::CarOutputsList>::SharedPtr subOutputs;
  std::vector<rclcpp::Subscription<mbmadmsgs::msg::CarInputs>::SharedPtr> subCarInputs;
  rclcpp::Publisher<mbmadmsgs::msg::CarOutputsExtList>::SharedPtr pubOutputsExt;
  rclcpp::Publisher<geometry_msgs::msg::Pose>::SharedPtr pubPose;
  rclcpp::Publisher<std_msgs::msg::Float32MultiArray>::SharedPtr pubDebug;
  VecInputs uk;

//  static constexpr double dt = static_cast<double>(CarParameters::Tva);
//  static constexpr int64_t dtMicro = static_cast<int64_t>(dt * 1e6);
//  mbsafe::Task<1000UL, 91, dtMicro> task { std::bind(&LocateNode::step, this) };

  using CarMap = std::unordered_map<uint8_t, Car>;
  CarMap carMap;


  /**
  * @brief callback for /mad/vision/caroutputslist topic
  * @param[in] msg The ROS message
  */
  void outputsCallback(const mbmadmsgs::msg::CarOutputsList::SharedPtr msgList)
  {
    cpSeq.init(msgList->cpseq);
    cpSeq.update(CheckpointGraph::Checkpoint::LocateStart);
    mbmadmsgs::msg::CarOutputsExtList msgExtList;
    for (auto& msg : msgList->list) {
      auto car = carMap.find(msg.carid);
      if (car == carMap.end()) {
        // create new car
        carMap.emplace(msg.carid, msg);
      }
      // update existing car
      carMap.at(msg.carid).update(msgList->cpseq.cpseq.at(msgList->cpseq.cur_cpid).seqctr, msg, uk);
      mbmadmsgs::msg::CarOutputsExt msgExt = carMap.at(msg.carid).message();
      msgExtList.list.push_back(msgExt);
      geometry_msgs::msg::Pose poseMsg;
      poseMsg.position.x = static_cast<double>(msgExt.s.at(0));
      poseMsg.position.y = static_cast<double>(msgExt.s.at(1));
      poseMsg.position.z = static_cast<double>(msgExt.v);
      poseMsg.orientation.w = std::cos(static_cast<double>(msgExt.psi) * 0.5);
      poseMsg.orientation.x = static_cast<double>(msgExt.psi);
      poseMsg.orientation.y = 0.0;
      poseMsg.orientation.z = std::sin(static_cast<double>(msgExt.psi) * 0.5);
      pubPose->publish(poseMsg);
      std_msgs::msg::Float32MultiArray debugMsg;
      debugMsg.layout.dim.push_back(std_msgs::msg::MultiArrayDimension());
      debugMsg.layout.dim[0].size = 4;
      debugMsg.layout.dim[0].stride = 1;
      debugMsg.layout.dim[0].label = "x";
      debugMsg.data.clear();
      debugMsg.data.push_back(msgExt.s.at(0));
      debugMsg.data.push_back(msgExt.s.at(1));
      debugMsg.data.push_back(msgExt.psi);
      debugMsg.data.push_back(msgExt.v);
      pubDebug->publish(debugMsg);
    }
    cpSeq.update(CheckpointGraph::Checkpoint::LocatePublish);
    msgExtList.cpseq = cpSeq.message();
    pubOutputsExt->publish(msgExtList);
  }

  void inputsCallback(const mbmadmsgs::msg::CarInputs::SharedPtr inputs)
  {
      // update car 0
      if(inputs->carid == 0){
        uk << inputs->pedals,
              inputs->steering;
      }
  }

  /**
   * @brief step function to execute one sampling step
   */
  void step()
  {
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
  if (mbsafe::Platform::init(1000ULL, false, false)
        && mbsafe::Platform::setPrio(SCHED_FIFO, 90)
        && mbsafe::Platform::prefaultStack<1000ULL>()) {
    std::shared_ptr<mbmad::LocateNode> node = std::make_shared<mbmad::LocateNode>();
    if (node->init()) {
      rclcpp::spin(node);
    }
    mbsafe::Platform::exit();
  }
  rclcpp::shutdown();

  return EXIT_SUCCESS;
}

