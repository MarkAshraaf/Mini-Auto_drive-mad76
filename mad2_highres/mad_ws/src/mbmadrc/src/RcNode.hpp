/**
  * MODBAS
  * madcar
  * RcNode for Nordic BLE
  *
  * Copyright (C) 2019, Frank Traenkle, http://www.modbas.de
  */

#ifndef MB_MAD_RC_NODE_HPP_
#define MB_MAD_RC_NODE_HPP_

#include <rclcpp/rclcpp.hpp>
#include <diagnostic_updater/diagnostic_updater.hpp>
#include <diagnostic_updater/publisher.hpp>
#include <array>
#include <vector>
#include <string>
#include <cstdint>
#include <boost/log/core.hpp>
#include <boost/log/expressions.hpp>
#include <boost/log/trivial.hpp>
#include "mbsafe/CheckpointSequence.hpp"
#include "mbsafe/CheckpointDeadlineMonitor.hpp"
#include "mbsafe/CheckpointJitterMonitor.hpp"
#include "mbmadmsgs/msg/car_inputs.hpp"
#include "mbmadmsgs/msg/car_state.hpp"
#include "mbmad/CheckpointGraph.hpp"
#include "mbmad/CarParameters24.hpp"
#include "SerialPort.hpp"

//#define _DEBUG 1

namespace mbmad {

/**
 * @brief The RcNode class
 */
class RcNode : public rclcpp::Node
{
public:
  RcNode()
    : Node { "rcnode", "/mad/rc" }
  {
    for (auto it = stateMsgList.begin(); it != stateMsgList.end(); ++it) {
      it->ctr = 0xFF;
      it->state = it->STATE_DISCONNECT;
    }
    lastInputsMsgTimes.fill(0.0);
    cpSeq.registerMonitor(cpJitterMonReceive);
    //cpSeq.registerMonitor(cpDeadlineMonPublish);
    //cpSeq.registerMonitor(cpGraphMon);
  }

  bool init()
  {
    bool rc { false };

    // read ROS parameters
    ttyDeviceName = declare_parameter<std::string>("device", ttyDeviceName);
    baudRate = declare_parameter<int>("baudrate", baudRate);
    steeringOffsets = declare_parameter<std::vector<double>>("steeringoffsets", steeringOffsets);

    // initialize mapping from virtual carid to real carid
    for (uint32_t realCarid = 0U; realCarid < CarParameters::realCarCnt; ++realCarid) {
      realCarids.at(virtualCarids.at(realCarid)) = realCarid;
    }

    // create subscribers and publishers
    rclcpp::QoS qos { rclcpp::KeepLast(1) };
    qos.best_effort();
    for (uint32_t id = 0U; id < CarParameters::p()->carCnt; ++id) {
      subInputs.push_back(
            create_subscription<mbmadmsgs::msg::CarInputs>("/mad/car" +  std::to_string(id) + "/carinputs",
                                                           qos,
                                                           std::bind(&RcNode::inputsCallback, this, std::placeholders::_1)));
    }
    pubState = create_publisher<mbmadmsgs::msg::CarState>("carstate", qos);

    // diagnostics updater
    diagUpdater.setHardwareID(get_name());
    diagUpdater.add("CheckpointSequence", this, &RcNode::diagCheckpointSequence);
    diagUpdater.add("comm", this, &RcNode::diagCom);
    diagUpdater.add("carids", this, &RcNode::diagCaridMapping);
    for (uint8_t idx = 0U; idx < CarParameters::realCarCnt; ++idx) {
      std::string name = std::to_string(idx);
      diagUpdater.add(name, this, &RcNode::diagCar);
    }
    rc = serialPort.open(ttyDeviceName, baudRate, std::bind(&RcNode::rxMsgHandler, this,
                         std::placeholders::_1, std::placeholders::_2));
    if (rc) {
      BOOST_LOG_TRIVIAL(info) << "RC: serialPort.open of " << ttyDeviceName << " succeeded";
    } else {
      BOOST_LOG_TRIVIAL(error) << "RC: serialPort.open of " << ttyDeviceName << " failed";
    }

    return rc;
  }

  bool step()
  {
    return true;
  }

  bool exit()
  {
    return serialPort.exit();
  }


private:
  mbsafe::CheckpointSequence cpSeq { *this, CheckpointGraph::lastCheckpoint };
  mbsafe::CheckpointJitterMonitor cpJitterMonReceive { *this, cpSeq,
                                    CheckpointGraph::Checkpoint::RcStart,
                                    0.5 * static_cast<double>(mbmad::CarParameters::p()->Tva),
                                    1.5 * static_cast<double>(mbmad::CarParameters::p()->Tva) };
  mbsafe::CheckpointDeadlineMonitor cpDeadlineMonPublish { *this, cpSeq,
                                    CheckpointGraph::Checkpoint::CameraStart,
                                    CheckpointGraph::Checkpoint::RcPublish,
                                    0.0, CheckpointGraph::maxDeadline };
  mbsafe::CheckpointGraphMonitor cpGraphMon { *this, CheckpointGraph::graph };
  std::vector<rclcpp::Subscription<mbmadmsgs::msg::CarInputs>::SharedPtr> subInputs;
  rclcpp::Publisher<mbmadmsgs::msg::CarState>::SharedPtr pubState;
  diagnostic_updater::Updater diagUpdater { this, 1.0 };
  std::string ttyDeviceName { "/dev/ttyACM0" };
  int baudRate { 460800 }; //{ 1000000 };
  SerialPort serialPort;
  uint8_t inputsMsgCtr { 0U };
  uint8_t inputsAckMsgCtr { 0U };
  std::vector<double> steeringOffsets;
  const std::array<uint8_t, CarParameters::realCarCnt> virtualCarids {{ 0U, 1U, 2U, 3U, 0U, 1U, 2U, 3U, 0U, 1U }};
  std::array<uint8_t, CarParameters::carCnt> realCarids {{ 0U, 1U, 2U, 3U }};

  const uint8_t RX_ACK_BASE = 0x80;
  const std::size_t RX_ACK_LEN = 3U;
  const std::size_t RX_ACK_CARID = 0U;
  const std::size_t RX_ACK_COMERR = 1U;
  const std::size_t RX_ACK_CTR = 2U;
  const uint8_t RX_STATE_BASE = 0x00;
  const std::size_t RX_STATE_LEN = 6U;
  const std::size_t RX_STATE_CARID = 0U;
  const std::size_t RX_STATE_COMERR = 1U;
  const std::size_t RX_STATE_BAT = 2U;
  const float RX_STATE_BAT_MIN = 3.5F; // [ V ]
  const float RX_STATE_BAT_MAX = 6.4F; // [ V ]
  const float RX_STATE_BAT_SCALE = (RX_STATE_BAT_MAX - RX_STATE_BAT_MIN) / 127.0F;
  const std::size_t RX_STATE_ERR_CAL_STATE = 3U;
  const std::size_t RX_STATE_CUR_MOT = 4U;
  const float RX_STATE_CUR_MOT_SCALE = 5.0F / 127.0F;
  const std::size_t RX_STATE_CTR = 5U;

  std::array<mbmadmsgs::msg::CarState, CarParameters::realCarCnt> stateMsgList;

  uint32_t diagComErrCnt = 0U;
  std::string diagComErrText;

  std::array<double, CarParameters::carCnt> lastInputsMsgTimes; // for monitoring carinputs message receive times

  inline uint8_t convertFloat32(float u)
  {
    if (u > 1.0F) {
      u = 1.0F;
    } else if (u < -1.0F) {
      u = -1.0F;
    }
    int16_t y = static_cast<int16_t>(std::floor(u * 127.0F));
    if (y < -127) {
      y = -127;
    } else if (y > 127) {
      y = 127;
    }
    return static_cast<uint8_t>(y + 127);
  }

  MB_SERIAL_ERROR rxMsgHandler(const SerialPort::Message& msg, MB_SERIAL_ERROR err)
  {
    std::ostringstream stream;
#ifdef _DEBUG
    uint32_t oldDiagComErrCnt = diagComErrCnt;
#endif
    stream << "RX: ";
    SerialPort::debugMsg(stream, msg);
    if (err == MB_SERIAL_SUCCESS) {
      if (msg.size() == RX_ACK_LEN
          && msg.at(RX_ACK_CARID) >= RX_ACK_BASE && msg.at(RX_ACK_CARID) < RX_ACK_BASE + CarParameters::p()->realCarCnt) {
        if (msg.at(RX_ACK_COMERR) != 0x00) {
          stream << " ACK comerr=" << static_cast<int>(msg.at(RX_ACK_COMERR));
          diagComErrText = stream.str();
          ++diagComErrCnt;
        } else {
          inputsAckMsgCtr = msg.at(RX_ACK_CTR);
          uint8_t realCarid = msg.at(RX_STATE_CARID) - RX_ACK_BASE;
          mbmadmsgs::msg::CarState& stateMsg { stateMsgList.at(realCarid) };
          stateMsg.inputs_ack_ctr = inputsAckMsgCtr;
        }
      } else if (msg.size() == RX_STATE_LEN
                  && msg.at(RX_STATE_CARID) >= RX_STATE_BASE && msg.at(RX_STATE_CARID) < RX_STATE_BASE + CarParameters::p()->realCarCnt) {
        if (msg.at(RX_STATE_COMERR) != 0x00) {
          stream << " STATE comerr=" << static_cast<int>(msg.at(RX_STATE_COMERR));
          diagComErrText = stream.str();
          ++diagComErrCnt;
        } else {
          uint8_t realCarid = msg.at(RX_STATE_CARID) - RX_STATE_BASE;
          uint8_t virtualCarid = virtualCarids.at(realCarid);
          mbmadmsgs::msg::CarState& stateMsg { stateMsgList.at(realCarid) };
          stateMsg.carid = virtualCarid;
          stateMsg.comerr = mbmadmsgs::msg::CarState::COMERR_NONE;
          stateMsg.battery_voltage = RX_STATE_BAT_SCALE * static_cast<float>(msg.at(RX_STATE_BAT) >> 1) +
              RX_STATE_BAT_MIN;
          stateMsg.battery_low = msg.at(RX_STATE_BAT) & 0x01;
          stateMsg.err = msg.at(RX_STATE_ERR_CAL_STATE) >> 5;
          stateMsg.calib_flag = (msg.at(RX_STATE_ERR_CAL_STATE) >> 4) & 0x01;
          stateMsg.state = msg.at(RX_STATE_ERR_CAL_STATE) & 0x0F;
          stateMsg.motor_current = (static_cast<float>(msg.at(RX_STATE_CUR_MOT)) - 127.0F) * RX_STATE_CUR_MOT_SCALE;
          uint8_t ctr = msg.at(RX_STATE_CTR);
          if (stateMsg.state != mbmadmsgs::msg::CarState::STATE_DISCONNECT) {
            if (ctr == stateMsg.ctr) {
              // counter has not changed
              // assume state ERROR
              stateMsg.comerr = mbmadmsgs::msg::CarState::COMERR_STATE_TIMEOUT;
              stateMsg.state = mbmadmsgs::msg::CarState::STATE_ERROR;
              stream << " state message counter lost on car " << static_cast<int>(realCarid);
              diagComErrText = stream.str();
              ++diagComErrCnt;
              BOOST_LOG_TRIVIAL(error) << "RC car " << static_cast<uint32_t>(stateMsg.carid)
                                       << ": realid=" << static_cast<uint32_t>(realCarid)
                                       << " state=" << CarParameters::p()->carState.at(stateMsg.state)
                                       << " comerr=" << static_cast<uint32_t>(stateMsg.comerr);
            } else {
              // update mapping from virtual id to real id
              // (the most recent one of the real id receive messages wins)
              realCarids.at(virtualCarid) = realCarid;
            }
          }
          stateMsg.ctr = ctr;
          if (stateMsg.err != mbmadmsgs::msg::CarState::ERR_NONE) {
            BOOST_LOG_TRIVIAL(error) << "RC car " << static_cast<uint32_t>(stateMsg.carid)
                                     << ": realid=" << static_cast<uint32_t>(realCarid)
                                     << " state=" << CarParameters::p()->carState.at(stateMsg.state)
                                     << " err=" << CarParameters::p()->carErr.at(stateMsg.err)
                                     << " comerr=" << static_cast<uint32_t>(stateMsg.comerr);
          }
#ifdef _DEBUG
          if (realCarid == 2U || realCarid == 4U) {
              ROS_INFO("RC2 car %u: realid=%u state=%s err=%s comerr=%u batteryVoltage=%g batteryLow=%u calibFlag=%u motorCurrent=%g",
                        stateMsg.carid, realCarid,
                        CarParameters::p()->carState.at(stateMsg.state).c_str(),
                        CarParameters::p()->carErr.at(stateMsg.err).c_str(),
                        stateMsg.comerr,
                        stateMsg.batteryVoltage, stateMsg.batteryLow, stateMsg.calibFlag, stateMsg.motorCurrent);
          }
#endif

          if (realCarids.at(virtualCarid) == realCarid) {
            pubState->publish(stateMsg);
          }
        }
      } else {
        stream << " unknown message type";
        diagComErrText = stream.str();
        ++diagComErrCnt;
      }
    } else {
      stream << " rxerr=" << static_cast<int>(err);
      diagComErrText = stream.str();
      ++diagComErrCnt;
    }
#ifdef _DEBUG
    if (err != MB_SERIAL_SUCCESS || diagComErrCnt != oldDiagComErrCnt) {
      ROS_ERROR("RC2 comerror: %s", diagComErrText.c_str());
    }
#endif

    return err;
  }

  void inputsCallback(const mbmadmsgs::msg::CarInputs::SharedPtr msg)
  {
    std::ostringstream stream;
    if (serialPort.isOpened() == false) {
      diagComErrText = "serialPort is not opened";
      ++diagComErrCnt;
    } else if (msg->carid >= CarParameters::carCnt) {
      stream << "carinputs message with invalid virtual carid " << static_cast<int>(msg->carid) << " received";
      std::cout << stream.str();
      diagComErrText = stream.str();
      ++diagComErrCnt;
    } else {
      // monitor message receive time
      cpSeq.init(msg->cpseq);
      if (cpSeq.empty() == false) {
        cpSeq.update(CheckpointGraph::Checkpoint::RcStart);
      }
      rclcpp::Time time { now() };
      const double now = time.seconds();
      const double diff = now - lastInputsMsgTimes.at(msg->carid);
      const double diffMax = 2.0 * static_cast<double>(CarParameters::p()->Tva);
      if (diff > diffMax) {
        BOOST_LOG_TRIVIAL(error) << "RC car " << static_cast<uint32_t>(msg->carid)
                                 << ": received carinputs message time delta " << diff
                                 << "s exceeds " << diffMax << "s";
      }
      lastInputsMsgTimes.at(msg->carid) = now;

      float offset = 0.0F;
      uint8_t realCarid = realCarids.at(msg->carid);
      if (realCarid < steeringOffsets.size()) {
        offset = static_cast<float>(steeringOffsets.at(realCarid));
      }
      SerialPort::Message serialmsg { realCarid,
            msg->cmd,
            convertFloat32(msg->pedals),
            convertFloat32(msg->steering + offset),
            inputsMsgCtr };
#ifdef _DEBUG
      if (msg->carid == 2U || msg->carid == 0U) {
        stream << "TX: ";
        SerialPort::debugMsg(stream, serialmsg);
        ROS_INFO("RC2 car %u: %s", realCarid, stream.str().c_str());
      }
#endif
      if (cpSeq.empty() == false) {
        cpSeq.update(CheckpointGraph::Checkpoint::RcPublish);
      }
      if (serialPort.writeMsg(serialmsg) == MB_SERIAL_ERROR::MB_SERIAL_SUCCESS) {
//#ifdef _DEBUG
//        ROS_INFO("madrc realCarid=%u virtualCarid=%u: cmd %u sent", realCarid, msg->carid, msg->cmd);
//#endif
        ++inputsMsgCtr;
      } else {
         stream << " serialPort.writeMsg failed";
         diagComErrText = stream.str();
         ++diagComErrCnt;
      }
    }
//    madmsgs::CarInputs debugMsg = *msg;
//    debugMsg.header.stamp = ros::Time::now();
//    inputsDebugPub.publish(debugMsg);
  }

  void diagCom(diagnostic_updater::DiagnosticStatusWrapper& stat)
  {
    static uint32_t lastRxErrCnt = 0U;
    static uint8_t lastInputsMsgCtr = 0U;
    static uint8_t lastInputsAckMsgCtr = 0U;

    // check input message acknowledges
    if (inputsMsgCtr != lastInputsMsgCtr) {
      // input message sending is active
      if (inputsAckMsgCtr == lastInputsAckMsgCtr) {
        // but no ACKs have been received
        diagComErrText = "carinputs acknowledge messages timeout";
        ++diagComErrCnt;
        // safety halt all cars
        for (mbmadmsgs::msg::CarState& msg : stateMsgList) {
          msg.comerr = mbmadmsgs::msg::CarState::COMERR_INPUTS_ACK_TIMEOUT;
          msg.state = mbmadmsgs::msg::CarState::STATE_ERROR;
        }
        BOOST_LOG_TRIVIAL(error) << "RC: " << diagComErrText;
      }
    }
    lastInputsMsgCtr = inputsMsgCtr;
    lastInputsAckMsgCtr = inputsAckMsgCtr;

    if (diagComErrCnt != lastRxErrCnt) {
      stat.summary(diagnostic_msgs::msg::DiagnosticStatus::WARN, "new communication error");
    } else {
      stat.summary(diagnostic_msgs::msg::DiagnosticStatus::OK, "no communication error");
    }
    stat.add("LastErrorMessage", diagComErrText);
    stat.addf("ErrorCount", "%u", diagComErrCnt);
    lastRxErrCnt = diagComErrCnt;
  }

  void diagCaridMapping(diagnostic_updater::DiagnosticStatusWrapper& stat)
  {
    std::ostringstream stream;
    for (uint8_t virtualCarid = 0U; virtualCarid < CarParameters::carCnt; ++virtualCarid) {
      stream << static_cast<int>(virtualCarid) << ":" << static_cast<int>(realCarids.at(virtualCarid)) << " ";
    }
    stream << "(virtualid:realid)";
    stat.summaryf(diagnostic_msgs::msg::DiagnosticStatus::OK, stream.str().c_str());
  }

  void diagCar(diagnostic_updater::DiagnosticStatusWrapper& stat)
  {
    uint8_t realCarid = static_cast<uint8_t>(std::stoi(stat.name));
    mbmadmsgs::msg::CarState& msg { stateMsgList.at(realCarid) };
    if (msg.err != mbmadmsgs::msg::CarState::ERR_NONE) {
      stat.summary(diagnostic_msgs::msg::DiagnosticStatus::ERROR, "onboard car error");
    } else if (msg.comerr != mbmadmsgs::msg::CarState::COMERR_NONE) {
      stat.summary(diagnostic_msgs::msg::DiagnosticStatus::ERROR, "communication error");
    } else {
      stat.summaryf(diagnostic_msgs::msg::DiagnosticStatus::OK, "state=%s err=%s battery=%gV %s virtualid=%u",
                    CarParameters::p()->carState.at(msg.state).c_str(),
                    CarParameters::p()->carErr.at(msg.err).c_str(),
                    msg.battery_voltage,
                    msg.battery_low?"low":"normal",
                    msg.carid);
    }
    stat.addf("virtualCarId", "%u", msg.carid);
    stat.addf("state", "%s", CarParameters::p()->carState.at(msg.state).c_str());
    stat.addf("err", "%s", CarParameters::p()->carErr.at(msg.err).c_str());
    stat.addf("batteryVoltage", "%gV", msg.battery_voltage);
    stat.addf("batteryLow", "%u", msg.battery_low);
    stat.addf("motorCurrent", "%g", msg.motor_current);
    stat.addf("comerr", "%u", msg.comerr);
    stat.addf("stateCtr", "%u", msg.ctr);
    stat.addf("inputsAckCtr", "%u", msg.inputs_ack_ctr);
    stat.addf("calibFlag", "%u", msg.calib_flag);
  }

  void diagCheckpointSequence(diagnostic_updater::DiagnosticStatusWrapper& stat)
  {
    cpSeq.health().diag(stat);
  }

};

}

#endif // RC_NODE_H
