/**
  * MODBAS
  * mbtestlatency
  * Sender
  *
  * Copyright (C) 2019, Frank Traenkle, http://www.modbas.de
  */

#include <chrono>
#include <memory>
#include <cstdint>
#include <rclcpp/rclcpp.hpp>
#include <diagnostic_updater/diagnostic_updater.hpp>
#include "mbsafe/Platform.hpp"
#include "mbsafe/CheckpointSequence.hpp"
#include "mbsafe/CheckpointJitterMonitor.hpp"
#include "mbsafe/Task.hpp"
#include "CheckpointGraph.hpp"

using namespace std::chrono_literals;

class Sender : public rclcpp::Node
{
public:
  Sender()
    : Node { "madsender" }
  {
//    boost::log::core::get()->set_filter(
//            boost::log::trivial::severity > boost::log::trivial::error
//            );
    cpSeq.registerMonitor(cpJitterMonSend);
    diagUpdater.setHardwareID(get_name());
    diagUpdater.add("CheckpointSequence", this, &Sender::diagCheckpointSequence);
    pubCpseq = this->create_publisher<mbsafemsgs::msg::CheckpointSequence>("/madtest/cpseq",
                                      rclcpp::QoS(rclcpp::KeepLast(1)).best_effort());
    task.start();
  }

  virtual ~Sender()
  {
    task.stop();
  }

private:  
  void step()
  {
    cpSeq.init(CheckpointGraph::Checkpoint::ReceiverPublish);
    cpSeq.update(CheckpointGraph::Checkpoint::SenderPublish, frameCtr);
    pubCpseq->publish(cpSeq.message());
    ++frameCtr;    
  }

  void diagCheckpointSequence(diagnostic_updater::DiagnosticStatusWrapper& stat)
  {
    cpSeq.health().diag(stat);
  }

  rclcpp::Publisher<mbsafemsgs::msg::CheckpointSequence>::SharedPtr pubCpseq;
  diagnostic_updater::Updater diagUpdater { get_node_base_interface(),
        get_node_logging_interface(), get_node_parameters_interface(),
        get_node_timers_interface(), get_node_topics_interface(),
        1.0 };
  mbsafe::CheckpointSequence cpSeq { *this, CheckpointGraph::Checkpoint::ReceiverPublish };
  mbsafe::CheckpointJitterMonitor cpJitterMonSend { *this, cpSeq,
                                    CheckpointGraph::Checkpoint::SenderPublish,
                                    0.010, 0.030 };
  mbsafe::Task<1000UL, 91> task { std::bind(&Sender::step, this), 20000L };
  uint64_t frameCtr { 0U };
};

int main(int argc, char* argv[])
{
  rclcpp::init(argc, argv);
  if (mbsafe::Platform::init(1000ULL, false, false)
      && mbsafe::Platform::setPrio(SCHED_FIFO, 90)
      && mbsafe::Platform::prefaultStack<1000ULL>()) {
    std::shared_ptr<Sender> senderNode = std::make_shared<Sender>();
    rclcpp::spin(senderNode);
    mbsafe::Platform::exit();
  }
  rclcpp::shutdown();
  return EXIT_SUCCESS;
}
