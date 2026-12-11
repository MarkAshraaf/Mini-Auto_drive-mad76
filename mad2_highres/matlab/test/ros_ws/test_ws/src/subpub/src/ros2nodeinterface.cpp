
//
// File ros2nodeinterface.cpp
//
// Code generated for Simulink model 'subpub'.
//
// Model version                  : 1.30
// Simulink Coder version         : 9.8 (R2022b) 13-May-2022
// C/C++ source code generated on : Wed Nov 16 10:34:25 2022
//
#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4244)
#pragma warning(disable : 4265)
#pragma warning(disable : 4458)
#pragma warning(disable : 4100)
#else
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wpedantic"
#pragma GCC diagnostic ignored "-Wunused-local-typedefs"
#pragma GCC diagnostic ignored "-Wredundant-decls"
#pragma GCC diagnostic ignored "-Wnon-virtual-dtor"
#pragma GCC diagnostic ignored "-Wdelete-non-virtual-dtor"
#pragma GCC diagnostic ignored "-Wunused-parameter"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wshadow"
#endif //_MSC_VER
#include "rclcpp/rclcpp.hpp"
#include "subpub.h"
#include "ros2nodeinterface.h"
#include <thread>
#include <chrono>
#include <utility>
const std::string SLROSNodeName("subpub");
extern rclcpp::Node::SharedPtr SLROSNodePtr;
//
// Forward declare the ROS 2 Time stepping and notification related
// functions and global flags/variables
//
// Flag to determine that model should continue to run
static volatile bool modelRuns;
static int numOverruns;
static int32_t _clock_msg_sec;
static uint32_t _clock_msg_nsec;
//
// Function to publish notification update status of step call
//
static void publishDone(bool status) {
  modelRuns = !status;
}
namespace ros2 {
namespace matlab {
NodeInterface::NodeInterface()
    : mModel()
    , mExec()
    , mBaseRateSem()
    , mBaseRateThread()
    , mSchedulerThread()
    , mStopSem()
    , mRunModel(true){
  }
NodeInterface::~NodeInterface() {
    terminate();
  }
void NodeInterface::initialize(int argc, char * const argv[]) {
    try {
        //initialize ros2
        std::vector<char *> args(argv, argv + argc);
        rclcpp::init(static_cast<int>(args.size()), args.data());
        //create the Node specified in Model
        std::string NodeName("subpub");
        SLROSNodePtr = std::make_shared<rclcpp::Node>(NodeName);
        RCLCPP_INFO(SLROSNodePtr->get_logger(),"** Starting the model \"subpub\" **\n");
        mExec = std::make_shared<rclcpp::executors::MultiThreadedExecutor>();
        mExec->add_node(SLROSNodePtr);
        //initialize the model which will initialize the publishers and subscribers
        mModel = std::make_shared<subpub>(
        );
		rtmSetErrorStatus(mModel->getRTM(), (NULL));
        mModel->initialize();
        //create the threads for the rates in the Model
        mBaseRateThread = std::make_shared<std::thread>(&NodeInterface::baseRateTask, this);
		mSchedulerThread = std::make_shared<std::thread>(&NodeInterface::schedulerThreadCallback, this);
    }
    catch (std::exception& ex) {
        std::cout << ex.what() << std::endl;
        throw ex;
    }
    catch (...) {
        std::cout << "Unknown exception" << std::endl;
        throw;
    }
}
int NodeInterface::run() {
  // Wait for ROSTime scheduler to finish
  mStopSem.wait();
  mRunModel = false;
  return 0;
}
boolean_T NodeInterface::getStopRequestedFlag(void) {
    #ifndef rtmGetStopRequested
    return (!(rtmGetErrorStatus(mModel->getRTM())
        == (NULL)));
    #else
    return (!(rtmGetErrorStatus(mModel->getRTM())
        == (NULL)) || rtmGetStopRequested(mModel->getRTM()));
    #endif
}
void NodeInterface::stop(void) {
  if (mExec.get()) {
    mExec->cancel();
    if (SLROSNodePtr) {
      mExec->remove_node(SLROSNodePtr);
    }
    while (mExec.use_count() > 1);
  }
}
void NodeInterface::terminate(void) {
    if (mBaseRateThread.get()) {
        mRunModel = false;
        mBaseRateSem.notify(); // break out wait
        mBaseRateThread->join();
        if (mSchedulerThread.get()) {
            mSchedulerThread->join();
            mSchedulerThread.reset();
        }
        mBaseRateThread.reset();
        if (mModel.get()) {
            mModel->terminate();
        }
        mModel.reset();
        mExec.reset();
        SLROSNodePtr.reset();
        rclcpp::shutdown();
    }
}
//
// ROS Clock topic subscriber callback to run the base rate task
//
void NodeInterface::rosClockSubscriberCallback(const rosgraph_msgs::msg::Clock::SharedPtr msg)
{
  static bool termFlag = false;
  static bool waitingFlag = false;
  static int stateFlag = 1;
  const uint64_t baseRateNanoSec = 1000000;
  static uint64_t nextTimeSlot = baseRateNanoSec;
  uint64_t longTime;
  if ((1 == stateFlag) && (0U != msg->clock.nanosec) ) {
    RCLCPP_INFO(SLROSNodePtr->get_logger(),"Waiting for time synchronization at time %u.000000000",
             msg->clock.sec + 1U);
  }
  if (false != termFlag) {
    return;
  }
  longTime = static_cast<uint64_t>(msg->clock.nanosec) + static_cast<uint64_t>(msg->clock.sec) * 1E9;
  // Check if time fits into model steps
  if ((0 == stateFlag) && (true == waitingFlag) ) {
    if (longTime > nextTimeSlot) {
      fflush(stdout);
      RCLCPP_FATAL(SLROSNodePtr->get_logger(),"The clock missed time slot at %f for the model step. Actual clock = %.6f\n",
                nextTimeSlot/1E9, (double)longTime/1E9);
      fflush(stderr);
      mRunModel = false;
      mBaseRateSem.notify();
      termFlag = true;
      return;
    }
  }
  // Store into global variable published by clock topic
  _clock_msg_sec = msg->clock.sec;
  _clock_msg_nsec = msg->clock.nanosec;
  // Starting the model code at time of "nsec" at 0ns
  if (!waitingFlag) {
    if (0U == msg->clock.nanosec) {
      waitingFlag = true;
      RCLCPP_INFO(SLROSNodePtr->get_logger(),"** Unblocking base-rate at %.6f", (double)longTime/1E9);
      modelRuns = true;
      mBaseRateSem.notify();     // Launch for first time
      nextTimeSlot = longTime + baseRateNanoSec;
    } else {
        // Check if there was no termination in the meantime
        mRunModel = (rtmGetErrorStatus(mModel->getRTM()) == (NULL));
        if (mRunModel == false) {
            termFlag = true;
        }
       else {
          // Publish "done", because there is nothing to do in this time slot
          publishDone(false);
      }
    }
  } else {
    if ((msg->clock.nanosec % baseRateNanoSec) == 0U) {
      if(false != modelRuns) {
        // modelRuns is true - base-rate has still not returned
        numOverruns++;
        RCLCPP_ERROR(SLROSNodePtr->get_logger(),"Overrun %d\n", numOverruns);
      }
      modelRuns = true;
      mBaseRateSem.notify();
      nextTimeSlot += baseRateNanoSec;
    }
  }
  if (stateFlag > 0) {
    stateFlag--;
  }
}
//
// Scheduler Task using ROS 2 Time published by "/clock" topic to run base-rate
//
void NodeInterface::schedulerThreadCallback(void)
{
  rclcpp::QoS qos(rclcpp::QoSInitialization::from_rmw(rmw_qos_profile_default));
#ifdef MW_DEBUG_LOG
  RCLCPP_INFO(SLROSNodePtr->get_logger(),"ROS 2 schedulerTask entered\n");
#endif
  std::string sClockTopic = "/clock";
  auto sub = SLROSNodePtr->create_subscription<rosgraph_msgs::msg::Clock>(sClockTopic, qos, std::bind(&ros2::matlab::NodeInterface::rosClockSubscriberCallback,this,std::placeholders::_1));
  if (mExec) {
    mExec->spin();
  }
  // Unblock main thread and terminate
  mStopSem.notify();
  return;
}
//
//Model specific
// Base-rate task
void NodeInterface::baseRateTask(void) {
  mRunModel = (rtmGetErrorStatus(mModel->getRTM()) ==
              (NULL));
  while (mRunModel) {
    mBaseRateSem.wait();
#ifdef MW_DEBUG_LOG
    RCLCPP_INFO(SLROSNodePtr->get_logger(),"** Base rate task semaphore received\n");
#endif
    if (!mRunModel) break;
    mModel->step();
    mRunModel &= !NodeInterface::getStopRequestedFlag(); //If RunModel and not stop requested
    if (mRunModel) {
        publishDone(true);
    }
  }
  NodeInterface::stop();
}
}//namespace matlab
}//namespace ros2
#ifdef _MSC_VER
#pragma warning(pop)
#else
#pragma GCC diagnostic pop
#endif //_MSC_VER
