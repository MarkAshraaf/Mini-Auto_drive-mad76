/**
  * MODBAS
  * mbtestlatency
  * Pt2SystemNode
  *
  * Copyright (C) 2019, Frank Traenkle, http://www.modbas.de
  */

#include <memory>
#include <cstdint>
#include <rclcpp/rclcpp.hpp>
#include <std_msgs/msg/float64.hpp>
#include <diagnostic_updater/diagnostic_updater.hpp>
#include "mbsafe/Platform.hpp"
#include "mbsafe/CheckpointSequence.hpp"
#include "mbsafe/CheckpointDeadlineMonitor.hpp"
#include "mbsafe/CheckpointJitterMonitor.hpp"
#include "mbsafe/Task.hpp"
#include "CheckpointGraph.hpp"
#include "Pt2System.hpp"

class Pt2SystemNode : public rclcpp::Node
{
public:
  Pt2SystemNode()
    : Node { "systemnode" }
  {
    cpSeq.registerMonitor(cpJitterMonReceive);
    cpSeq.registerMonitor(cpDeadlineMonPublish);
    cpSeq.registerMonitor(cpGraphMon);
    diagUpdater.setHardwareID(get_name());
    diagUpdater.add("CheckpointSequence", this, &Pt2SystemNode::diagCheckpointSequence);
    subInput = create_subscription<std_msgs::msg::Float64>(
      "/system/input", rclcpp::QoS(rclcpp::KeepLast(1)).best_effort(), std::bind(&Pt2SystemNode::topicCallback, this,
                                                                                 std::placeholders::_1));
    pubOutput = create_publisher<std_msgs::msg::Float64>("/system/output",
                                                         rclcpp::QoS(rclcpp::KeepLast(1)).best_effort());
    task.start();
    task1000.start();
  }

  virtual ~Pt2SystemNode()
  {
    task1000.stop();
    task.stop();
  }

private:
  void topicCallback(const std_msgs::msg::Float64::SharedPtr msg)
  {
    u.at(0) = msg->data;
    task.triggerStep(static_cast<int64_t>(dt * 1.5 * 1.0e6)); // switch to receive mode, fallback: timer activates in 30ms
    //RCLCPP_INFO(get_logger(), "health=%u errcnt=%3lu", cpSeq.health().health(), cpSeq.health().errorCount());
  }

  void step()
  {
    cpSeq.init(CheckpointGraph::Checkpoint::SystemPublish);
    cpSeq.update(CheckpointGraph::Checkpoint::SystemReceive, seqCtr);
    ++seqCtr;
    Pt2System::OutputsType y;
    system.step(u, y, dt);
    //cpJitterMonReceive.log();
    std_msgs::msg::Float64 msgOutput;
    msgOutput.data = y.at(0);
    cpSeq.update(CheckpointGraph::Checkpoint::SystemPublish);
    pubOutput->publish(msgOutput);
  }

  void step1000()
  {
    std::cout << "step1000" << std::endl;
  }

  void diagCheckpointSequence(diagnostic_updater::DiagnosticStatusWrapper& stat)
  {
    cpSeq.health().diag(stat);
  }

  static constexpr int64_t dtMicro = 20000LL;
  const double dt { static_cast<double>(dtMicro) * 1.0e-6 }; // sampling time
  diagnostic_updater::Updater diagUpdater { get_node_base_interface(),
        get_node_logging_interface(), get_node_parameters_interface(),
        get_node_timers_interface(), get_node_topics_interface(),
        1.0 };
  rclcpp::Subscription<std_msgs::msg::Float64>::SharedPtr subInput;
  rclcpp::Publisher<std_msgs::msg::Float64>::SharedPtr pubOutput;
  mbsafe::CheckpointSequence cpSeq { *this, CheckpointGraph::Checkpoint::SystemPublish };
  mbsafe::CheckpointJitterMonitor cpJitterMonReceive { *this, cpSeq,
                                    CheckpointGraph::Checkpoint::SystemReceive,
                                    dt - 1.0e-3, dt + 1.0e-3 };
  mbsafe::CheckpointDeadlineMonitor cpDeadlineMonPublish { *this, cpSeq,
                                    CheckpointGraph::Checkpoint::SystemReceive,
                                    CheckpointGraph::Checkpoint::SystemPublish,
                                    0.0, 1.0e-3 };
  mbsafe::CheckpointGraphMonitor cpGraphMon { *this, CheckpointGraph::graph };
  mbsafe::Task<1000UL, 91> task { std::bind(&Pt2SystemNode::step, this), dtMicro };
  mbsafe::Task<1000UL, 90> task1000 { std::bind(&Pt2SystemNode::step1000, this), 1000000L };
  uint64_t seqCtr { 0ULL };
  Pt2System system { 1.0, 0.1, 0.1 };
  Pt2System::InputsType u;
};

int main(int argc, char* argv[])
{
  rclcpp::init(argc, argv);
  if (mbsafe::Platform::init(1000ULL, false, false)
        && mbsafe::Platform::setPrio(SCHED_FIFO, 90)
        && mbsafe::Platform::prefaultStack<1000ULL>()) {
    rclcpp::spin(std::make_shared<Pt2SystemNode>());
    mbsafe::Platform::exit();
  }
  rclcpp::shutdown();
  return EXIT_SUCCESS;
}
