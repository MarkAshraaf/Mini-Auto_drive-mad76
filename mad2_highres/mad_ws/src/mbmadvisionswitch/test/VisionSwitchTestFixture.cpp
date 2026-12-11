/**
  * MODBAS
  * mbmadfaultswitch
  * Vision Switch Node Test
  *
  * Copyright (C) 2019, Frank Traenkle, http://www.modbas.de
  */

#include <gtest/gtest.h>
#include <rclcpp/rclcpp.hpp>
#include <regex>
#include <csignal>
#include <cstdlib>
#include "mbsafe/Platform.hpp"
#include "mbsafe/Task.hpp"
#include "mbsafe/CheckpointSequence.hpp"
#include "mbsafe/CheckpointJitterMonitor.hpp"
#include "mbsafe/GtestFile.hpp"
#include "mbmadmsgs/msg/car_outputs_list.hpp"
#include "mbmadmsgs/msg/fault_injection.hpp"
#include "mbmad/CheckpointGraph.hpp"
#include "mbmad/CarParameters24.hpp"

using namespace std::chrono_literals;

extern int gtestIter; // --gtest_repeat iteration index

/**
* @brief The VisionNode Switch Test Fixture
*/
class VisionSwitchTestFixture : public ::testing::Test
{
public:
  VisionSwitchTestFixture() {
    cpSeq.registerMonitor(cpJitterMonReceive);
  }
protected:
  /**
  * @brief SetUp - Precondition of Test Run: launch Computervision Nodes
  */
  virtual void SetUp()
  {
    system("nohup ros2 launch mbmadvision vision2.launch.py &"); // start vision2 launch-file

    rclcpp::QoS qos { rclcpp::KeepLast(1) };
    qos.reliable();

    subOutputs = node.create_subscription<mbmadmsgs::msg::CarOutputsList>(
                 "/mad/visionswitch/caroutputs", qos, std::bind(&VisionSwitchTestFixture::outputsCallback, this, std::placeholders::_1));

    rclcpp::QoS qosOutputs { rclcpp::KeepLast(1) };
    qosOutputs.reliable().transient_local();

    pubFaultMode = node.create_publisher<mbmadmsgs::msg::FaultInjection>("faultinjection", qosOutputs);
  }

  /**
  * @brief TearDown - PostCondition of Test Run: reset parameter, kill launch process
  */
  virtual void TearDown()
  {
    faultmode.faultmode = "FaultFree";
    faultmode.test_namespace = "default";
    faultmode.parameter_list.clear();

    pubFaultMode->publish(faultmode);

    int rc = system("/bin/bash ~/mad2/bin/madkill.sh"); //harter kill not permitted? -> Analysieren
    std::cout << "/bin/bash ~/mad2/bin/madkill.sh returns " << rc << std::endl;
  }


  rclcpp::Node node { "visionswitchtest", "/mad/visionswitchtest" };

  mbmadmsgs::msg::CarOutputsList msgList;
  mbmadmsgs::msg::FaultInjection faultmode;
  rclcpp::Subscription<mbmadmsgs::msg::CarOutputsList>::SharedPtr subOutputs;
  rclcpp::Publisher<mbmadmsgs::msg::FaultInjection>::SharedPtr pubFaultMode;

  mbsafe::CheckpointSequence cpSeq { node, CheckpointGraph::lastCheckpoint };
  mbsafe::CheckpointJitterMonitor cpJitterMonReceive { node, cpSeq,
                                    CheckpointGraph::Checkpoint::VisionSwitchTestCallback,
                                    0.5 * static_cast<double>(mbmad::CarParameters::p()->Tva),
                                    1.5 * static_cast<double>(mbmad::CarParameters::p()->Tva), 0, 3};
  bool outputsReceived { false };
  uint64_t healthyListSize { 0ULL };

  /**
    * @brief initRun test precondition: healthy channel0/1 and detection of car(s)
    * @param[in] maxRuntime aborts init run if system is not healthy after max. runtime
    * @return systemOK defines the health of the system as true or false
    */
  bool initRun(const std::chrono::seconds& maxRuntimeInit)
  {
    rclcpp::Duration dur { 0s }; // time until test precondition is fullfilled
    bool systemOK { false };
    const auto start = std::chrono::high_resolution_clock::now();
    auto end = start;
    do {
      rclcpp::spin_some(node.get_node_base_interface());
      end = std::chrono::high_resolution_clock::now();
      dur = end - start;
      if ((outputsReceived == true) && (msgList.list.empty() == false) && (msgList.cpseq.health == true) && (msgList.source == "/mad/vision0(compared)")) {
        systemOK = true;
      }
    } while ((systemOK == false) && (end < start + maxRuntimeInit));
    return systemOK;
  }

  /**
    * @brief setRun - actual test: fault injection via published faultmode and error detection
    * @param[in] maxRuntime - aborts init run if system is not healthy after max. runtime
    * @param[in] qualifierFn - defines test specific qualifier for error detection
    */
  bool setRun(const std::chrono::seconds& maxRuntime, const std::function<bool()> qualifierFn)
  {
    rclcpp::Duration dur { 0s }; // time until error is detected after fault injection
    bool faultDetected { false };

    outputsReceived = false;
    msgList.source = "none";
    msgList.cpseq.health = false;
    msgList.list.clear();

    const auto start = std::chrono::high_resolution_clock::now();
    auto end = start;

    if (faultmode.faultmode == "killproc") {
      killProc(faultmode.test_namespace);
    } else {
      pubFaultMode->publish(faultmode);
    }

    do {
      rclcpp::spin_some(node.get_node_base_interface());
      end = std::chrono::high_resolution_clock::now();
      dur = end - start;
      faultDetected = qualifierFn();
    } while (faultDetected == false && dur < maxRuntime);
    if (faultDetected) {
      mbsafe::GtestFile::stream() << dur.seconds();
      std::cout << "error-detection duration: " << dur.seconds() << "s" << std::endl;
    } else {
      mbsafe::GtestFile::stream() << -dur.seconds();
      std::cout << "test aborted: " << dur.seconds() << "s" << " exceeds maxRuntime" << std::endl;
    }
    return faultDetected;
  }

private:
  /**
    * @brief killProc kill node(s) for specific test cases (VisionNode*-/SpinnakerNode*Kill)
    * @param[in] procname equlas faultmode.test_namespace and defines what node(s) should be killed
    * @return ret defines if kill-operation was successfull
    */
  bool killProc(const std::string& procname)
  {
    bool ret = true;
    char buf[512];
    std::string cmd = "pgrep -f __ns:=" + procname + " ";
    FILE *cmd_pipe = popen(cmd.c_str(), "r");
    while (fgets(buf, sizeof(buf), cmd_pipe) != NULL) {
      pid_t pid = static_cast<int>(std::strtol(buf, NULL, 10));
      std::cout << "!!!" << std::string(buf) << "!!! " << pid << std::endl;
      if (pid > 0) {
        int rc = kill(pid, 2);
        if (rc < 0) {
          perror("kill() failed");
          ret = false;
        }
      }
    }
    pclose(cmd_pipe);
    return ret;
  }

  void outputsCallback(const mbmadmsgs::msg::CarOutputsList::SharedPtr msgListPtr)
  {
    cpSeq.init(msgListPtr->cpseq);
    cpSeq.update(CheckpointGraph::Checkpoint::VisionSwitchTestCallback);
    outputsReceived = true;
    msgList = *msgListPtr;
  }
};


/**
  * @brief - Test Cases SpinnakerNode0/1Kill: kill CameraNode for specific path
  * @param maxRuntime - aborts test run if error is not detected after max. test runtime (tbd)
  */
TEST_F(VisionSwitchTestFixture, SpinnakerNode0Kill)
{ 
  const std::chrono::seconds maxRuntime { 1s };

  faultmode.faultmode = "killproc";
  faultmode.test_namespace = "/mad/camera0";
  outputsReceived = false;

  ASSERT_TRUE(initRun(10s));

  const bool faultDetected = setRun(maxRuntime,
                                    [this]() {
                                     return (msgList.list.empty() == false) && (msgList.cpseq.health == true) && (msgList.source == "/mad/vision1");
                                    });

  EXPECT_TRUE(msgList.cpseq.health);
  EXPECT_EQ(msgList.source, "/mad/vision1");
  EXPECT_FALSE(msgList.list.empty());
  EXPECT_TRUE(faultDetected);
}

TEST_F(VisionSwitchTestFixture, SpinnakerNode1Kill)
{ 
  const std::chrono::seconds maxRuntime { 1s };

  faultmode.faultmode = "killproc";
  faultmode.test_namespace = "/mad/camera1";
  outputsReceived = false;

  ASSERT_TRUE(initRun(10s));

  const bool faultDetected = setRun(maxRuntime,
                                    [this]() {
                                     return (msgList.list.empty() == false) && (msgList.cpseq.health == true) && (msgList.source == "/mad/vision0");
                                    });

  EXPECT_TRUE(msgList.cpseq.health);
  EXPECT_EQ(msgList.source, "/mad/vision0");
  EXPECT_FALSE(msgList.list.empty());
  EXPECT_TRUE(faultDetected);
}

/**
  * @brief - Test Cases VisionNode0/1Kill: kill VisionNode for specific path
  * @param maxRuntime - aborts test run if error is not detected after max. test runtime (tbd)
  */
TEST_F(VisionSwitchTestFixture, VisionNode0Kill)
{
  const std::chrono::seconds maxRuntime { 1s };

  faultmode.faultmode = "killproc";
  faultmode.test_namespace = "/mad/vision0";
  outputsReceived = false;

  ASSERT_TRUE(initRun(10s));

  const bool faultDetected = setRun(maxRuntime,
                                    [this]() {
                                    return (msgList.list.empty() == false) && (msgList.cpseq.health == true) && (msgList.source == "/mad/vision1");
                                    });

  EXPECT_TRUE(msgList.cpseq.health);
  EXPECT_EQ(msgList.source, "/mad/vision1");
  EXPECT_FALSE(msgList.list.empty());
  EXPECT_TRUE(faultDetected);
}

TEST_F(VisionSwitchTestFixture, VisionNode1Kill)
{
  const std::chrono::seconds maxRuntime { 1s };

  faultmode.faultmode = "killproc";
  faultmode.test_namespace = "/mad/vision1";
  outputsReceived = false;

  ASSERT_TRUE(initRun(10s));

  const bool faultDetected = setRun(maxRuntime,
                                    [this]() {
                                    return (msgList.list.empty() == false) && (msgList.cpseq.health == true) && (msgList.source == "/mad/vision0");
                                    });

  EXPECT_TRUE(msgList.cpseq.health);
  EXPECT_EQ(msgList.source, "/mad/vision0");
  EXPECT_FALSE(msgList.list.empty());
  EXPECT_TRUE(faultDetected);
}

TEST_F(VisionSwitchTestFixture, VisionNodeKill)
{
  const std::chrono::seconds maxRuntime { 5s };

  faultmode.faultmode = "killproc";
  faultmode.test_namespace = "/mad/vision[01]";
  outputsReceived = false;

  ASSERT_TRUE(initRun(10s));

  const bool faultDetected = setRun(maxRuntime,
                                    [this]() { return cpSeq.health().health() == false; } );

  EXPECT_FALSE(cpSeq.health().health());
  EXPECT_EQ(msgList.source, "none");
  EXPECT_TRUE(faultDetected);
}

/**
  * @brief - Test Cases VisionNode(0/1)SetGain: set max. camera gain value for specific path
  * @param maxRuntime - aborts test run if error is not detected after max. test runtime (tbd)
  */
TEST_F(VisionSwitchTestFixture, VisionNodeSetGainMax)
{
  const std::chrono::seconds maxRuntime { 1s };

  faultmode.faultmode = "SetGainMax";
  faultmode.test_namespace = "^/mad/vision[01]$";
  outputsReceived = false;

  ASSERT_TRUE(initRun(10s));

  const bool faultDetected = setRun(maxRuntime,
                                    [this]() {
                                    return (msgList.list.empty() == true) && (msgList.cpseq.health == false) && (msgList.source == "default");
                                    });

  EXPECT_FALSE(msgList.cpseq.health);
  EXPECT_EQ(msgList.source, "default");
  EXPECT_TRUE(msgList.list.empty());
  EXPECT_TRUE(faultDetected);
}

TEST_F(VisionSwitchTestFixture, VisionNode0SetGainMax)
{
  const std::chrono::seconds maxRuntime { 1s };

  faultmode.faultmode = "SetGainMax";
  faultmode.test_namespace = "^/mad/vision0$";
  outputsReceived = false;

  ASSERT_TRUE(initRun(10s));

  const bool faultDetected = setRun(maxRuntime,
                                    [this]() {
                                    return (msgList.list.empty() == false) && (msgList.cpseq.health == true) && (msgList.source == "/mad/vision1");
                                    });

  EXPECT_TRUE(msgList.cpseq.health);
  EXPECT_EQ(msgList.source, "/mad/vision1");
  EXPECT_FALSE(msgList.list.empty());
  EXPECT_TRUE(faultDetected);
}

TEST_F(VisionSwitchTestFixture, VisionNode1SetGainMax)
{
  const std::chrono::seconds maxRuntime { 1s };

  faultmode.faultmode = "SetGainMax";
  faultmode.test_namespace = "^/mad/vision1$";
  outputsReceived = false;

  ASSERT_TRUE(initRun(10s));

  const bool faultDetected = setRun(maxRuntime,
                                    [this]() {
                                    return (msgList.list.empty() == false) && (msgList.cpseq.health == true) && (msgList.source == "/mad/vision0");
                                     });

  EXPECT_TRUE(msgList.cpseq.health);
  EXPECT_EQ(msgList.source, "/mad/vision0");
  EXPECT_FALSE(msgList.list.empty());
  EXPECT_TRUE(faultDetected);
}

/**
  * @brief - Test Cases VisionNode(0/1)DeleteSingleCar: delete one detected car for specific path
  * @param maxRuntime - aborts test run if error is not detected after max. test runtime (tbd)
  * @param carid - ID of car that will be deleted out of msgOutputsList (tbd)
  */
TEST_F(VisionSwitchTestFixture, VisionNodeDeleteSingleCar)
{
  const std::chrono::seconds maxRuntime { 1s };
  const float carid = 1.0f;

  faultmode.faultmode = "DeleteSingleCar";
  faultmode.test_namespace = "^/mad/vision[01]$";
  faultmode.parameter_list.push_back(carid);
  outputsReceived = false;

  ASSERT_TRUE(initRun(10s));

  healthyListSize = msgList.list.size();
  const bool faultDetected = setRun(maxRuntime,
                                    [this]() {
                                    return (msgList.cpseq.health == true) && (msgList.source == "/mad/vision0(compared)") && (msgList.list.size() == healthyListSize-1);
                                    });

  EXPECT_TRUE(msgList.cpseq.health);
  EXPECT_EQ(msgList.source, "/mad/vision0(compared)");
  EXPECT_EQ(msgList.list.size(), (healthyListSize-1));
  for (uint8_t carCnt = 0; carCnt < msgList.list.size(); ++carCnt) {
    EXPECT_NE(msgList.list.at(carCnt).carid, static_cast<int>(carid));
  }
  EXPECT_TRUE(faultDetected);
}

TEST_F(VisionSwitchTestFixture, VisionNode0DeleteSingleCar)
{
  const std::chrono::seconds maxRuntime { 1s };
  const float carid = 0.0f;

  faultmode.faultmode = "DeleteSingleCar";
  faultmode.test_namespace = "^/mad/vision0$";
  faultmode.parameter_list.push_back(carid);
  outputsReceived = false;

  ASSERT_TRUE(initRun(10s));

  healthyListSize = msgList.list.size();
  const bool faultDetected = setRun(maxRuntime,
                                    [this]() {
                                    return (msgList.cpseq.health == true) && (msgList.source == "/mad/vision0(compared)") && (msgList.list.size() == healthyListSize-1);
         });

  EXPECT_TRUE(msgList.cpseq.health);
  EXPECT_EQ(msgList.source, "/mad/vision0(compared)");
  EXPECT_EQ(msgList.list.size(), healthyListSize-1);
  for (uint8_t carCnt = 0; carCnt < msgList.list.size(); ++carCnt) { //For (auto& msgListPtr : MsgList.list) {
    EXPECT_NE(msgList.list.at(carCnt).carid, static_cast<int>(carid));
  }
  EXPECT_TRUE(faultDetected);
}

TEST_F(VisionSwitchTestFixture, VisionNode1DeleteSingleCar)
{
  const std::chrono::seconds maxRuntime { 1s };
  const float carid = 3.0f;

  faultmode.faultmode = "DeleteSingleCar";
  faultmode.test_namespace = "^/mad/vision1$";
  faultmode.parameter_list.push_back(carid);
  outputsReceived = false;

  ASSERT_TRUE(initRun(10s));

  healthyListSize = msgList.list.size();
  const bool faultDetected = setRun(maxRuntime,
                                    [this]() {
                                    return (msgList.cpseq.health == true) && (msgList.source == "/mad/vision0(compared)") && (msgList.list.size() == healthyListSize-1);
         });

  EXPECT_TRUE(msgList.cpseq.health);
  EXPECT_EQ(msgList.source, "/mad/vision0(compared)");
  EXPECT_EQ(msgList.list.size(), healthyListSize-1);
  for (uint8_t carCnt = 0; carCnt < msgList.list.size(); ++carCnt) {
    EXPECT_NE(msgList.list.at(carCnt).carid, static_cast<int>(carid));
  }
  EXPECT_TRUE(faultDetected);
}

/**
  * @brief - Test Cases VisionNode(0/1)ChangeCarData: manipulate data of one detected car for specific path
  * @param maxRuntime - aborts test run if error is not detected after max. test runtime (tbd)
  * @param carid - ID of manipulated car (tbd)
  * @param offset_s1 - offset for s1-coordinate
  * @param offset_s2 - offset for s2-coordinate
  * @param offset_psi - offset for psi
  */
TEST_F(VisionSwitchTestFixture, VisionNode0ChangeCarData)
{
  const std::chrono::seconds maxRuntime { 1s };
  const float carid = 3.0f;
  const float offset_s1 = 0.0f;
  const float offset_s2 = 0.0f;
  const float offset_psi = 0.5f;

  faultmode.faultmode = "ChangeCarData";
  faultmode.test_namespace = "^/mad/vision0$";
  faultmode.parameter_list = {carid, offset_s1, offset_s2, offset_psi};
  outputsReceived = false;

  ASSERT_TRUE(initRun(10s));

  healthyListSize = msgList.list.size();
  const bool faultDetected = setRun(maxRuntime,
                                    [this]() {
                                    return (msgList.cpseq.health == true) && (msgList.source == "/mad/vision0(compared)") && (msgList.list.size() == healthyListSize-1);
                                    });

  EXPECT_TRUE(msgList.cpseq.health);
  EXPECT_EQ(msgList.source, "/mad/vision0(compared)");
  EXPECT_EQ(msgList.list.size(), healthyListSize-1);
  for (uint8_t carCnt = 0; carCnt < msgList.list.size(); ++carCnt) {
    EXPECT_NE(msgList.list.at(carCnt).carid, static_cast<int>(carid));
  }
  EXPECT_TRUE(faultDetected);
}

TEST_F(VisionSwitchTestFixture, VisionNode1ChangeCarData)
{
  const std::chrono::seconds maxRuntime { 1s };
  const float carid = 1.0f;
  const float offset_s1 = 0.5f;
  const float offset_s2 = 0.0f;
  const float offset_psi = 0.0f;

  faultmode.faultmode = "ChangeCarData";
  faultmode.test_namespace = "^/mad/vision1$";
  faultmode.parameter_list = {carid, offset_s1, offset_s2, offset_psi};
  outputsReceived = false;

  ASSERT_TRUE(initRun(10s));

  healthyListSize = msgList.list.size();
  const bool faultDetected = setRun(maxRuntime,
                                    [this]() {
                                    return (msgList.cpseq.health == true) && (msgList.source == "/mad/vision0(compared)") && (msgList.list.size() == healthyListSize-1);
                                    });

  EXPECT_TRUE(msgList.cpseq.health);
  EXPECT_EQ(msgList.source, "/mad/vision0(compared)");
  EXPECT_EQ(msgList.list.size(), healthyListSize-1);
  for (uint8_t carCnt = 0; carCnt < msgList.list.size(); ++carCnt) {
    EXPECT_NE(msgList.list.at(carCnt).carid, static_cast<int>(carid));
  }
  EXPECT_TRUE(faultDetected);
}

/**
  * @brief - Test Cases VisionNode(0/1)SetEmptyCarList: delete all cars for specific path
  * @param maxRuntime - aborts test run if error is not detected after max. test runtime (tbd)
  */
TEST_F(VisionSwitchTestFixture, VisionNodeSetEmptyCarList)
{
  const std::chrono::seconds maxRuntime { 1s };

  faultmode.faultmode = "SetEmptyCarList";
  faultmode.test_namespace = "^/mad/vision[01]$";
  outputsReceived = false;

  ASSERT_TRUE(initRun(10s));

  healthyListSize = msgList.list.size();
  const bool faultDetected = setRun(maxRuntime,
                                    [this]() {
                                    return (msgList.list.empty() == true) && (msgList.cpseq.health == false) && (msgList.source == "default");
                                    });

  EXPECT_FALSE(msgList.cpseq.health);
  EXPECT_EQ(msgList.source, "default");
  EXPECT_TRUE(msgList.list.empty());
  EXPECT_TRUE(faultDetected);
}

TEST_F(VisionSwitchTestFixture, VisionNode0SetEmptyCarList)
{
  const std::chrono::seconds maxRuntime { 1s };

  faultmode.faultmode = "SetEmptyCarList";
  faultmode.test_namespace = "^/mad/vision0$";
  outputsReceived = false;

  ASSERT_TRUE(initRun(10s));

  healthyListSize = msgList.list.size();
  const bool faultDetected = setRun(maxRuntime,
                                     [this]() {
                                     return (msgList.list.empty() == false) && (msgList.cpseq.health == true) && (msgList.source == "/mad/vision1");
                                     });

  EXPECT_TRUE(msgList.cpseq.health);
  EXPECT_EQ(msgList.source, "/mad/vision1");
  EXPECT_FALSE(msgList.list.empty());
  EXPECT_TRUE(faultDetected);
}

TEST_F(VisionSwitchTestFixture, VisionNode1SetEmptyCarList)
{
  const std::chrono::seconds maxRuntime { 1s };

  faultmode.faultmode = "SetEmptyCarList";
  faultmode.test_namespace = "^/mad/vision1$";
  outputsReceived = false;

  ASSERT_TRUE(initRun(10s));

  healthyListSize = msgList.list.size();
  const bool faultDetected = setRun(maxRuntime,
                                    [this]() {
                                    return (msgList.list.empty() == false) && (msgList.cpseq.health == true) && (msgList.source == "/mad/vision0");
                                    });

  EXPECT_TRUE(msgList.cpseq.health);
  EXPECT_EQ(msgList.source, "/mad/vision0");
  EXPECT_FALSE(msgList.list.empty());
  EXPECT_TRUE(faultDetected);
}

/**
  * @brief - Test Cases SetVisionHealth(0/1)False: set CombinedHealth of VisionNode false for specific path
  * @param maxRuntime - aborts test run if error is not detected after max. test Runtime (tbd)
  */
TEST_F(VisionSwitchTestFixture, SetVisionHealthFalse)
{
  const std::chrono::seconds maxRuntime { 1s };

  faultmode.faultmode = "SetVisionHealthFalse";
  faultmode.test_namespace = "^/mad/vision[01]$";
  outputsReceived = false;

  ASSERT_TRUE(initRun(10s));

  healthyListSize = msgList.list.size();
  const bool faultDetected = setRun(maxRuntime,
                                    [this]() {
                                    return (msgList.list.empty() == true) && (msgList.cpseq.health == false) && (msgList.source == "default");
                                    });

  EXPECT_FALSE(msgList.cpseq.health);
  EXPECT_EQ(msgList.source, "default");
  EXPECT_TRUE(msgList.list.empty());
  EXPECT_TRUE(faultDetected);
}

TEST_F(VisionSwitchTestFixture, SetVision0HealthFalse)
{
  const std::chrono::seconds maxRuntime { 1s };

  faultmode.faultmode = "SetVisionHealthFalse";
  faultmode.test_namespace = "^/mad/vision0$";
  outputsReceived = false;

  ASSERT_TRUE(initRun(10s));

  healthyListSize = msgList.list.size();
  const bool faultDetected = setRun(maxRuntime,
                                    [this]() {
                                    return (msgList.list.empty() == false) && (msgList.cpseq.health == true) && (msgList.source == "/mad/vision1");
                                    });

  EXPECT_TRUE(msgList.cpseq.health);
  EXPECT_EQ(msgList.source, "/mad/vision1");
  EXPECT_FALSE(msgList.list.empty());
  EXPECT_TRUE(faultDetected);
}

TEST_F(VisionSwitchTestFixture, SetVision1HealthFalse)
{
  const std::chrono::seconds maxRuntime { 1s };

  faultmode.faultmode = "SetVisionHealthFalse";
  faultmode.test_namespace = "^/mad/vision1$";
  outputsReceived = false;

  ASSERT_TRUE(initRun(10s));

  healthyListSize = msgList.list.size();
  const bool faultDetected = setRun(maxRuntime,
                                    [this]() {
                                    return (msgList.list.empty() == false) && (msgList.cpseq.health == true) && (msgList.source == "/mad/vision0");
                                    });

  EXPECT_TRUE(msgList.cpseq.health);
  EXPECT_EQ(msgList.source, "/mad/vision0");
  EXPECT_FALSE(msgList.list.empty());
  EXPECT_TRUE(faultDetected);
}

