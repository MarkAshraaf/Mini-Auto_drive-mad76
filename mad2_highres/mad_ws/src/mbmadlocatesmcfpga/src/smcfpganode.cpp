/**
  * Mini-Auto-Drive MAD
  *
  * Copyright (C) 2019, Frank Traenkle, http://www.modbas.de
  *
  * Car Location by Sequential Monte Carlo
  */

#include <rclcpp/rclcpp.hpp>
#include <visualization_msgs/msg/marker.hpp>
#include <std_msgs/msg/color_rgba.hpp>
#include <chrono>
#include <thread>
#include "mbmadmsgs/msg/car_outputs_list.hpp"
#include "mbmadmsgs/msg/car_outputs_ext_list.hpp"
#include "mbmad/CarParameters24.hpp"
#include "Smc.hpp"
//#include "ParticleKinematics.hpp"
#include <diagnostic_updater/diagnostic_updater.hpp>
#include "mbmad/CheckpointGraph.hpp"
#include "mbsafe/Platform.hpp"
#include "mbsafe/CheckpointSequence.hpp"
#include "mbsafe/CheckpointDeadlineMonitor.hpp"
#include "mbsafe/CheckpointJitterMonitor.hpp"
#include "mbsafe/Task.hpp"

using namespace std::chrono_literals;

namespace mbmad {

/**
 * @brief ROS Node for SMC
 */
class SmcNode : public rclcpp::Node
{
public:
    /**
   * @brief Constructor
   */
    SmcNode()
        : Node{ "smc_node", "/mad/locatesmc" } // noexcept
    {
      diagUpdater.setHardwareID(get_name());
      cpSeq.registerMonitor(cpDeadlineMonSample);
      cpSeq.registerMonitor(cpDeadlineMonWeight);
      cpSeq.registerMonitor(cpDeadlineMonResample);
      cpSeq.registerMonitor(cpDeadlineMonPublish);
      diagUpdater.add("CheckpointSequence", this, &SmcNode::diagCheckpointSequence);
      /*
        cpSeq.registerMonitor(cpJitterMonReceive);
        cpSeq.registerMonitor(cpDeadlineMonPublish);
        cpSeq.registerMonitor(cpGraphMon);        
        diagUpdater.add("CheckpointSequence", this, &SmcNode::diagCheckpointSequence);
        */
    }

    bool init(int argc, char** argv)
    {
        rclcpp::QoS qos { rclcpp::KeepLast(1) };
        qos.reliable();
        outputsSub = create_subscription<mbmadmsgs::msg::CarOutputsList>(
                         "/mad/vision/caroutputs", qos, std::bind(&SmcNode::outputsCallback, this, std::placeholders::_1));
        outputsextPublisher = create_publisher<mbmadmsgs::msg::CarOutputsExtList> ("caroutputssmc", qos);
        particlesPublisher = create_publisher<visualization_msgs::msg::Marker> ("particles", qos);
        //task.start();
        smc.init(argc, argv);
        return true;
    }

    void diagCheckpointSequence(diagnostic_updater::DiagnosticStatusWrapper& stat)
    {
      cpSeq.health().diag(stat);
    }


private:

    mbsafe::CheckpointSequence cpSeq { *this, CheckpointGraph::lastCheckpoint };
    mbsafe::CheckpointJitterMonitor cpJitterMonReceive { *this, cpSeq,
                                      CheckpointGraph::Checkpoint::LocateStart,
                                      0.5 * static_cast<double>(mbmad::CarParameters::p()->Tva),
                                      1.5 * static_cast<double>(mbmad::CarParameters::p()->Tva) };
    mbsafe::CheckpointDeadlineMonitor cpDeadlineMonSample { *this, cpSeq,
                                      CheckpointGraph::Checkpoint::SmcStart,
                                      CheckpointGraph::Checkpoint::SmcSample,
                                      0.0, CheckpointGraph::maxDeadline };
    mbsafe::CheckpointDeadlineMonitor cpDeadlineMonWeight { *this, cpSeq,
                                      CheckpointGraph::Checkpoint::SmcSample,
                                      CheckpointGraph::Checkpoint::SmcWeight,
                                      0.0, CheckpointGraph::maxDeadline };
    mbsafe::CheckpointDeadlineMonitor cpDeadlineMonResample { *this, cpSeq,
                                      CheckpointGraph::Checkpoint::SmcWeight,
                                      CheckpointGraph::Checkpoint::SmcPublish,
                                      0.0, CheckpointGraph::maxDeadline };
    mbsafe::CheckpointDeadlineMonitor cpDeadlineMonPublish { *this, cpSeq,
                                      CheckpointGraph::Checkpoint::SmcStart,
                                      CheckpointGraph::Checkpoint::SmcPublish,
                                      0.0, CheckpointGraph::maxDeadline };
    mbsafe::CheckpointGraphMonitor cpGraphMon { *this, CheckpointGraph::graph };

    diagnostic_updater::Updater diagUpdater { get_node_base_interface(), get_node_clock_interface(),
          get_node_logging_interface(), get_node_parameters_interface(),
          get_node_timers_interface(), get_node_topics_interface(),
          1.0 };

    rclcpp::Subscription<mbmadmsgs::msg::CarOutputsList>::SharedPtr outputsSub;
    rclcpp::Publisher<mbmadmsgs::msg::CarOutputsExtList>::SharedPtr outputsextPublisher;
    rclcpp::Publisher<visualization_msgs::msg::Marker>::SharedPtr particlesPublisher;
    Smc<1024U> smc;
    // Smc<8192U, ParticleKinematics> smc;
    // ParticleKinematics::DataType Tva = CarParameters::p()->Tva;
    const uint32_t downsampleCtrMax = 5U;
    uint32_t downsampleCtr = downsampleCtrMax;
    /**
     * @brief outputsCallback triggers SMC
     * @param msg CarOutputsList message
     */
    void outputsCallback(const mbmadmsgs::msg::CarOutputsList::SharedPtr msgList)
    {
        cpSeq.init(msgList->cpseq);
        //cpSeq.update(CheckpointGraph::Checkpoint::LocateStart);

        for (auto& msg : msgList->list) {
          if (msg.prob >= 0.5F && msg.carid == 0) {
            //ParticleKinematics::OutputsType z;
            std::array<float, 3> z;
            z.at(0) = msg.s.at(0);
            z.at(1) = msg.s.at(1);
            z.at(2) = msg.psi;

            // cpSeq.update(CheckpointGraph::Checkpoint::SmcStart);
            smc.step(z, cpSeq);
            // cpSeq.update(CheckpointGraph::Checkpoint::SmcSample);
            // cpSeq.update(CheckpointGraph::Checkpoint::SmcWeight);
            //smc.stepWeight(z);
            //smc.stepResample();
            // cpSeq.update(CheckpointGraph::Checkpoint::SmcPublish);
          }
        }
        //smc.stepResample();

        if (downsampleCtr >= downsampleCtrMax) {
          visualization_msgs::msg::Marker marker;

          const std::string ns { "map" };
          marker.header.frame_id = "map";
          marker.header.stamp = now();
          marker.ns = ns;
          marker.id = 0;
          marker.type = visualization_msgs::msg::Marker::POINTS;
          marker.action = visualization_msgs::msg::Marker::ADD;
          marker.pose.position.x = 0.0;
          marker.pose.position.y = 0.0;
          marker.pose.position.z = 0.0;
          marker.pose.orientation.x = 0.0;
          marker.pose.orientation.y = 0.0;
          marker.pose.orientation.z = 0.0;
          marker.pose.orientation.w = 1.0;
          marker.scale.x = 0.01;
          marker.scale.y = 0.01;
          marker.scale.z = 0.01;
          marker.color.r = 1.0F;
          marker.color.g = 1.0F;
          marker.color.b = 1.0F;
          marker.color.a = 1.0F;
          //marker.lifetime = rclcpp::Duration();
          float wmin = std::numeric_limits<float>::infinity();
          float wmax = 0.0F;
          for (std::size_t i = 0U; i < smc.wvec.size(); ++i) {
            if (smc.wvec.at(i) < wmin) {
              wmin = smc.wvec.at(i);
            }
            if (smc.wvec.at(i) > wmax) {
              wmax = smc.wvec.at(i);
            }
          }
          for (std::size_t i = 0U; i < smc.xvec.size(); ++i) {
              geometry_msgs::msg::Point p;
              p.x = static_cast<double>(smc.xvec.at(i).at(0));
              p.y = static_cast<double>(smc.xvec.at(i).at(1));
              p.z = 0.2;
              marker.points.push_back(p);
              std_msgs::msg::ColorRGBA color;
              const float bright = (smc.wvec.at(i) - wmin) / (wmax - wmin);
              //ROS_INFO("%g", bright);
              color.r = 1.0F;
              color.g = 0.0F;
              color.b = 0.0F;
              color.a = 1.0F;
              marker.colors.push_back(color);
          }
          particlesPublisher->publish(marker);
          downsampleCtr = 0U;
        }
        ++downsampleCtr;
        // cpSeq.update(CheckpointGraph::Checkpoint::LocatePublish);
        // msgExtList.cpseq = cpSeq.message();
        // outputsextPublisher->publish(msgExtList);

    /*
        for (size_t m = 0U; m < validList.size(); ++m) {
            if (validList.at(m) == true) {
                smc.average(x, m);
                msgExt.carid = m;
                msgExt.prob = 1.0F;
                // msgExt.s.at(0) = x.at(0);
                // msgExt.s.at(1) = x.at(1);
                // msgExt.psi = x.at(2);
                msgExt.s.at(0) = caroutputsList.at(m).at(0);
                msgExt.s.at(1) = caroutputsList.at(m).at(1);
                msgExt.psi = caroutputsList.at(m).at(2);
                msgExt.v = x.at(3);
                msgExtList.list.push_back(msgExt);
                marker.header.frame_id = ns;
                //marker.header.stamp = rclcpp::Time::now();

            
        }
        cpSeq.update(CheckpointGraph::Checkpoint::LocatePublish);
        msgExtList.cpseq = cpSeq.message();
        outputsextPublisher->publish(msgExtList);
        validList = { {} };
        */
    }
};

}

int main(int argc, char** argv)
{
    rclcpp::init(argc, argv);
    std::this_thread::sleep_for(5s);
    if (mbsafe::Platform::init(1000ULL, false, false)
          && mbsafe::Platform::setPrio(SCHED_FIFO, 90)
          && mbsafe::Platform::prefaultStack<1000ULL>()) {
      std::shared_ptr<mbmad::SmcNode> node = std::make_shared<mbmad::SmcNode>();
      if (node->init(argc, argv)) {
        rclcpp::spin(node);
      }
      mbsafe::Platform::exit();
    }
    rclcpp::shutdown();
}
