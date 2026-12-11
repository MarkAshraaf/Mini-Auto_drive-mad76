/**
  * MODBAS
  * mbtestlatency
  * Receiver
  *
  * Copyright (C) 2019, Frank Traenkle, http://www.modbas.de
  */

#include <memory>
#include <cstdint>
#include <iostream>
#include <rclcpp/rclcpp.hpp>
#include <diagnostic_updater/diagnostic_updater.hpp>
#include <std_msgs/msg/float64.hpp>
#include "mbsafe/Platform.hpp"
#include "mbsafe/CheckpointSequence.hpp"
#include "mbsafe/CheckpointDeadlineMonitor.hpp"
#include "mbsafe/CheckpointJitterMonitor.hpp"
#include "CheckpointGraph.hpp"

using std::placeholders::_1;
using namespace std::chrono_literals;

class Receiver : public rclcpp::Node
{
public:
  Receiver()
    : Node { "madreceiver" }
  {
//    boost::log::core::get()->set_filter(
//            boost::log::trivial::severity > boost::log::trivial::error
//            );
    cpSeq.registerMonitor(cpJitterMonReceive);
    cpSeq.registerMonitor(cpDeadlineMonReceive);
    cpSeq.registerMonitor(cpDeadlineMonPublish);
    cpSeq.registerMonitor(cpGraphMon);
    diagUpdater.setHardwareID(get_name());
    diagUpdater.add("CheckpointSequence", this, &Receiver::diagCheckpointSequence);
    subCpseq = this->create_subscription<mbsafemsgs::msg::CheckpointSequence>(
      "/madtest/cpseq", rclcpp::QoS(rclcpp::KeepLast(1)).best_effort(), std::bind(&Receiver::cpseqCallback, this, _1));
    subInput = create_subscription<std_msgs::msg::Float64>(
      "/madtest/input", rclcpp::QoS(rclcpp::KeepLast(1)).best_effort(), std::bind(&Receiver::inputCallback, this,
                                                                                 std::placeholders::_1));
  }

  virtual ~Receiver()
  {
  }

private:
  void cpseqCallback(const mbsafemsgs::msg::CheckpointSequence::SharedPtr msg)
  {
    // std::cout << "/madtest/cpseq received rxCtr=" << rxCtr << std::endl;
    if (rxCtr > 0ULL) {
      cpSeq.init(*msg);
      cpSeq.update(CheckpointGraph::Checkpoint::ReceiverReceive);
      //cpJitterMonReceive.log();
      cpSeq.update(CheckpointGraph::Checkpoint::ReceiverPublish);
      //RCLCPP_INFO(get_logger(), "health=%u errcnt=%3lu", cpSeq.health().health(), cpSeq.health().errorCount());
    }
    ++rxCtr;
  }

  void inputCallback(const std_msgs::msg::Float64::SharedPtr msg)
  {
    std::cout << "/madtest/input received input=" << msg->data << std::endl;
    rclcpp::sleep_for(10s);
  }

  void diagCheckpointSequence(diagnostic_updater::DiagnosticStatusWrapper& stat)
  {
    cpSeq.health().diag(stat);
  }

  diagnostic_updater::Updater diagUpdater { get_node_base_interface(),
        get_node_logging_interface(), get_node_parameters_interface(),
        get_node_timers_interface(), get_node_topics_interface(),
        1.0 };
  rclcpp::Subscription<mbsafemsgs::msg::CheckpointSequence>::SharedPtr subCpseq;
  rclcpp::Subscription<std_msgs::msg::Float64>::SharedPtr subInput;
  mbsafe::CheckpointSequence cpSeq { *this, CheckpointGraph::Checkpoint::ReceiverPublish };
  mbsafe::CheckpointJitterMonitor cpJitterMonReceive { *this, cpSeq,
                                    CheckpointGraph::Checkpoint::ReceiverReceive,
                                    0.010, 0.030 };
  mbsafe::CheckpointDeadlineMonitor cpDeadlineMonReceive { *this, cpSeq,
                                    CheckpointGraph::Checkpoint::SenderPublish,
                                    CheckpointGraph::Checkpoint::ReceiverReceive,
                                    0.0, 1.0e-3 };
  mbsafe::CheckpointDeadlineMonitor cpDeadlineMonPublish { *this, cpSeq,
                                    CheckpointGraph::Checkpoint::SenderPublish,
                                    CheckpointGraph::Checkpoint::ReceiverPublish,
                                    0.0, 1.0e-3 };
  mbsafe::CheckpointGraphMonitor cpGraphMon { *this, CheckpointGraph::graph };
  uint64_t rxCtr { 0ULL };
};

int main(int argc, char* argv[])
{
  rclcpp::init(argc, argv);
  if (mbsafe::Platform::init(1000ULL, false, false)
      && mbsafe::Platform::setPrio(SCHED_FIFO, 91)
      && mbsafe::Platform::prefaultStack<1000ULL>()) {
    rclcpp::spin(std::make_shared<Receiver>());
    mbsafe::Platform::exit();
  }
  rclcpp::shutdown();
  return EXIT_SUCCESS;
}
