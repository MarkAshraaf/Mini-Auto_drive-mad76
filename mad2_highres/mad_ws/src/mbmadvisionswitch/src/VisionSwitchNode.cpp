/**
  * MODBAS
  * mbmadfault
  * Fault Node
  *
  * Copyright (C) 2019, Frank Traenkle, http://www.modbas.de
  */

#include <iostream>
#include <rclcpp/rclcpp.hpp>
#include "mbmadmsgs/msg/car_outputs_list.hpp"
#include "mbsafe/CheckpointSequence.hpp"
#include "mbsafe/CheckpointJitterMonitor.hpp"
#include "mbsafe/CheckpointDeadlineMonitor.hpp"
#include "mbmad/CheckpointGraph.hpp"
#include "mbsafe/Platform.hpp"
#include <map>
#include "mbmad/CarParameters24.hpp"
#include "Car.hpp"
#include <boost/log/core.hpp>
#include <boost/log/expressions.hpp>
#include <boost/log/trivial.hpp>
#include "mbsafe/Task.hpp"
#include <diagnostic_updater/diagnostic_updater.hpp>
#include <diagnostic_updater/publisher.hpp>
#include <mutex>

namespace mbmad
{

/**
* @brief The VisionNode Switch
*/
class VisionSwitchNode : public rclcpp::Node
{
public:
  /**
   * @brief The only constructor which is called on class instantiation
   * @param[in] samplingTimeArg the sampling time [ s ]
   */
  VisionSwitchNode()
    : Node { "visionnodeswitch", "/mad/visionswitch" }
  {
    cpSeq0.registerMonitor(cpJitterMonReceive0);
    //cpSeq0.registerMonitor(cpDeadlineMonReceive0);
    cpSeq1.registerMonitor(cpJitterMonReceive1);
    //cpSeq1.registerMonitor(cpDeadlineMonReceive1);

    //diagnostic updater
    diagUpdater.setHardwareID(get_name());
    diagUpdater.add("Channel0", this, &VisionSwitchNode::diagCheckpointSequence0);
    diagUpdater.add("Channel1", this, &VisionSwitchNode::diagCheckpointSequence1);
    diagUpdater.add("switchStat", this, &VisionSwitchNode::diagSwitchStat);
    diagUpdater.add("missingCarStat", this, &VisionSwitchNode::diagMissingCar0Stat);
    diagUpdater.add("missingCarStat", this, &VisionSwitchNode::diagMissingCar1Stat);
    diagUpdater.add("missingCarStat", this, &VisionSwitchNode::diagDeviationErrStat);
  }

  virtual ~VisionSwitchNode()
  {
  }

  bool init()
  {
    boost::log::core::get()->set_filter(
            boost::log::trivial::severity >= boost::log::trivial::error
            );

    rclcpp::QoS qos { rclcpp::KeepLast(1) };
    qos.reliable();

    subOutputs0 = create_subscription<mbmadmsgs::msg::CarOutputsList>(
      "/mad/vision0/caroutputs", qos, std::bind(&VisionSwitchNode::outputsCallback0, this, std::placeholders::_1));
    subOutputs1 = create_subscription<mbmadmsgs::msg::CarOutputsList>(
      "/mad/vision1/caroutputs", qos, std::bind(&VisionSwitchNode::outputsCallback1, this, std::placeholders::_1));

    rclcpp::QoS qosOutputs { rclcpp::KeepLast(1) };
    qosOutputs.reliable();

    pubOutputs = create_publisher<mbmadmsgs::msg::CarOutputsList>("caroutputs", qosOutputs);

    return true;
  }

private:
  rclcpp::Subscription<mbmadmsgs::msg::CarOutputsList>::SharedPtr subOutputs0;
  rclcpp::Subscription<mbmadmsgs::msg::CarOutputsList>::SharedPtr subOutputs1;
  rclcpp::Publisher<mbmadmsgs::msg::CarOutputsList>::SharedPtr pubOutputs;

  /*
   * cpSeq*: Checkpoint-Sequence for Self-Supervision of each channel in VisionSwitchNode
   * VisionSwitchCallback*: Checkpoint for Jitter-Monitoring (cpJitterMonReceive*), not part of cp-Graph
   */
  mbsafe::CheckpointSequence cpSeq0 { *this, CheckpointGraph::lastCheckpoint };
  mbsafe::CheckpointSequence cpSeq1 { *this, CheckpointGraph::lastCheckpoint };

//  mbsafe::CheckpointDeadlineMonitor cpDeadlineMonReceive0 { *this, cpSeq0,
//        CheckpointGraph::Checkpoint::VisionPublish,
//        CheckpointGraph::Checkpoint::VisionSwitchCallback0,
//        0.0e-6,
//        500.0e-6 };
//  mbsafe::CheckpointDeadlineMonitor cpDeadlineMonReceive1 { *this, cpSeq1,
//        CheckpointGraph::Checkpoint::VisionPublish,
//        CheckpointGraph::Checkpoint::VisionSwitchCallback1,
//        0.0e-6,
//        500.0e-6 };
  mbsafe::CheckpointJitterMonitor cpJitterMonReceive0 { *this, cpSeq0,
                                    CheckpointGraph::Checkpoint::VisionSwitchCallback0,
                                    0.5 * static_cast<double>(mbmad::CarParameters::p()->Tva),
                                    1.5 * static_cast<double>(mbmad::CarParameters::p()->Tva), 0, 3}; //debounceErrorMax = 0, debounceRecoverMax = 3
  mbsafe::CheckpointJitterMonitor cpJitterMonReceive1 { *this, cpSeq1,
                                    CheckpointGraph::Checkpoint::VisionSwitchCallback1,
                                    0.5 * static_cast<double>(mbmad::CarParameters::p()->Tva),
                                    1.5 * static_cast<double>(mbmad::CarParameters::p()->Tva), 0, 3}; //debounceErrorMax = 0, debounceRecoverMax = 3

  diagnostic_updater::Updater diagUpdater { get_node_base_interface(),
        get_node_logging_interface(), get_node_parameters_interface(),
        get_node_timers_interface(), get_node_topics_interface(),
        1.0 };

  /* using Map because number of detected cars is not defined (referring usage of emplace- and erase-function in updateCarMap())
     and value of car data has to be updated for every cycle (referring usage of update-function in updateCarMap())*/
  using CarMap = std::unordered_map<uint8_t, mbmadmsgs::msg::CarOutputs>;
  CarMap carMap0; // <first: carid, second: CarOutputs> data of msgList: saves car data of CarOutputsList-Message of VisionNode0, used for debounce of missing cars
  CarMap carMap1; // <first: carid, second: CarOutputs> data of msgList: saves car data of CarOutputsList-Message of VisionNode1, used for debounce of missing cars

  using ctrArray = std::array<uint8_t, CarParameters::carCnt>;
  ctrArray missingCarCtr0 {{}}; // position: carid, element: value - number of cycles that car is missin in carMap0
  ctrArray missingCarCtr1 {{}}; // position: carid, element: value - number of cycles that car is missin in carMap0
  ctrArray carDeviationCtr {{}}; // position: carid, element: value - number of cycles that car-data is not "equal" (see comparison in Car.hpp) in carMap0 and carMap1

  using statusArray = std::array<bool, CarParameters::carCnt>;
  statusArray updatedCars0 {{}}; // position: carid, element: 1 - car data in carMap0 updated during cycle
  statusArray updatedCars1 {{}}; // position: carid, element: 1 - car data in carMap1 updated during cycle

  static constexpr uint8_t carErrLimit { 3U }; /* number of cycles after a car will be deleted out of carmap
                                                  or car will not be included in outputsList-Message because of failed comparision */

  bool vision0Health { false }; // safe data of msgList->cpseq.health in outputsCallback0 for definition of channel0Health in outputscallback1
  bool vision1Health { false }; // safe data of msgList->cpseq.health in outputsCallback1 for definition of channel0Health in outputscallback0
  //used for Health definition of VisionSwitchNode and for Switch
  bool channel0Health { false }; // Fusion of channel0 Self-Supervision in VisionSwitch and Health of Vision0 in msglist
  bool channel1Health { false }; // Fusion of channel1 Self-Supervision in VisionSwitch and Health of Vision1 in msglist

  mbmadmsgs::msg::CarOutputsList msgOutputsList; // carOutputsList-Message that is published by VisionSwitchNode on topic /mad/visionswitch/caroutputs

  /**
   * @brief outputsCallback0 - defines function for state: SWITCH TO VISION0
   */
  void outputsCallback0(const mbmadmsgs::msg::CarOutputsList::SharedPtr msgList)
  {
    vision0Health = msgList->cpseq.health;
    cpSeq0.init(msgList->cpseq);
    cpSeq0.update(CheckpointGraph::Checkpoint::VisionSwitchCallback0);
    msgOutputsList.cpseq = cpSeq0.message();
    if (vision1Health && cpSeq1.health().health()) {
      channel1Health = true;
    } else {
      channel1Health = false;
    }
    if (vision0Health && cpSeq0.health().health()) {
      channel0Health = true;
      msgOutputsList.cpseq.health = true;
    } else {
      channel0Health = false;
    }
    BOOST_LOG_TRIVIAL(debug) << "msgList0Health:" << msgList->cpseq.health << "cpseq0Health:" << cpSeq0.health().health() << "cpseq1Health:" << cpSeq1.health().health();
    BOOST_LOG_TRIVIAL(debug) << "channel1Health:" << channel1Health << "channel0Health:" << channel0Health;

    BOOST_LOG_TRIVIAL(debug) << "Health0: " << channel0Health;

    if (channel0Health == true) {

      BOOST_LOG_TRIVIAL(debug) << "vision0: number of cars = " << msgList->list.size();

      updatecarMap(carMap0, updatedCars0, missingCarCtr0, msgList);

      for (const auto& ctr : missingCarCtr0) {
        BOOST_LOG_TRIVIAL(debug) << "missingCar0: " << static_cast<int>(ctr);
      }

      for (const auto& pair : carMap0) {
        BOOST_LOG_TRIVIAL(debug) << "carMap0 data for car " << static_cast<int>(pair.first) << ": pos_x:" << pair.second.s.at(0)
                                 << ", pos_y:" << pair.second.s.at(1) << ", psi:" << pair.second.psi;
      }

      if (channel1Health == false) {
        /*
         * SWITCH TO VISION0:
         * condition - only vision0 healthy (vision0 == true && vision1 == false)
         * instruction - publish cars that are detected from camera0, debounce detection failures through updatecarMap-function
         */
        BOOST_LOG_TRIVIAL(debug) << "SWITCH TO VISION0";

        msgOutputsList.list.clear();
        msgOutputsList.source = "/mad/vision0";

        defineOutputData(carMap0);

        pubOutputs->publish(msgOutputsList);
      }
    } else { // vision0Health == false
      carMap0.clear();
    }
  }

  /**
   * @brief outputsCallback1 - defines function for states: SWITCH TO VISION1, COMPARE VISION0 & VISION1, DEFAULT
   */
  void outputsCallback1(const mbmadmsgs::msg::CarOutputsList::SharedPtr msgList)
  {
    vision1Health = msgList->cpseq.health;
    cpSeq1.init(msgList->cpseq);
    cpSeq1.update(CheckpointGraph::Checkpoint::VisionSwitchCallback1); //würde ein true einen false wert überschreiben?
    msgOutputsList.cpseq = cpSeq1.message();
    if (vision1Health && cpSeq1.health().health()) {
      channel1Health = true;
      msgOutputsList.cpseq.health = true;
    } else {
      channel1Health = false;
    }
    if (vision0Health && cpSeq0.health().health()) {
      channel0Health = true;
    } else {
      channel0Health = false;
    }

    BOOST_LOG_TRIVIAL(debug) << "msgList1Health:" << msgList->cpseq.health << "cpseq0Health:" << cpSeq0.health().health() << "spseq1Health:" << cpSeq1.health().health();
    BOOST_LOG_TRIVIAL(debug) << "channel1Health:" << channel1Health << "channel0Health:" << channel0Health;

    /*
     * COMPARE VISION0 AND VISION1:
     * condition - both visions healthy (vision0 == true && vision1 == true)
     * instruction - compare carMap1 with carMap0, debounce detection failures through updatecarMap-function,
     *               publish cars that are detected from both cameras
     */
    if (channel0Health == true && channel1Health == true) {

      BOOST_LOG_TRIVIAL(debug) << "COMPARE VISIONS";
      BOOST_LOG_TRIVIAL(debug) << "vision1: number of cars = " << msgList->list.size();
        
      updatecarMap(carMap1, updatedCars1, missingCarCtr1, msgList);

      for (const auto& ctr : missingCarCtr1) {
        BOOST_LOG_TRIVIAL(debug) << "missingCar1: " << static_cast<int>(ctr);
      }

      for (const auto& pair : carMap1) {
        BOOST_LOG_TRIVIAL(debug) << "carMap1 data for car " << static_cast<int>(pair.first) << ": pos_x:" << pair.second.s.at(0)
                                 << ", pos_y:" << pair.second.s.at(1) << ", psi:" << pair.second.psi;
      }

      mbmadmsgs::msg::CarOutputs msgOutputs1;
      msgOutputsList.source = "/mad/vision0(compared)";
      msgOutputsList.list.clear();

      for (auto& carMap1ptr : carMap1) {

        auto carMap0ptr = carMap0.find(carMap1ptr.first);

        if (carMap0ptr != carMap0.end()) {
          /*
           * Car()-Konstruktor of Car.hpp:
           * param[in]: s1-coordinate [ m ], s2-coordinate [ m ], psi (yaw angle) [ rad ]
           *
           * == operator of Car.hpp:
           * comparison of car data with tolerance: euclidean distance <= 3 cm and psi difference <= 10°
           */
          Car car0 {carMap0ptr->second.s.at(0), carMap0ptr->second.s.at(1), carMap0ptr->second.psi};
          Car car1 {carMap1ptr.second.s.at(0), carMap1ptr.second.s.at(1), carMap1ptr.second.psi};

          static_assert(carErrLimit > 0U, "carErrLimit > 0U");

          if (car0 == car1) {
            msgOutputs1.carid = carMap0ptr->second.carid;
            msgOutputs1.s.at(0) = carMap0ptr->second.s.at(0);
            msgOutputs1.s.at(1) = carMap0ptr->second.s.at(1);
            msgOutputs1.psi = carMap0ptr->second.psi;

            msgOutputsList.list.push_back(msgOutputs1);

            carDeviationCtr.at(carMap0ptr->second.carid) = 0U;
            BOOST_LOG_TRIVIAL(debug) << "car " << static_cast<int>(carMap0ptr->first) << ": data of vision0 and vision1 are equal";

          } else if (carDeviationCtr.at(carMap0ptr->second.carid) < carErrLimit-1U){
            msgOutputs1.carid = carMap0ptr->second.carid;
            msgOutputs1.s.at(0) = carMap0ptr->second.s.at(0);
            msgOutputs1.s.at(1) = carMap0ptr->second.s.at(1);
            msgOutputs1.psi = carMap0ptr->second.psi;

            msgOutputsList.list.push_back(msgOutputs1);

            ++carDeviationCtr.at(carMap0ptr->second.carid);
            BOOST_LOG_TRIVIAL(debug) << "car " << static_cast<int>(carMap0ptr->first) << ": data of vision0/1 are not equal for "
                                     << static_cast<int>(carDeviationCtr.at(carMap0ptr->second.carid)) << " cycles";
          } else {
            ++carDeviationCtr.at(carMap0ptr->second.carid);
            BOOST_LOG_TRIVIAL(debug) << "stopp car " << static_cast<int>(carMap0ptr->first) << ": data of vision0/1 are not equal for "
                                     << static_cast<int>(carDeviationCtr.at(carMap0ptr->second.carid)) << " cycles";
          }
        } // if (carMap0ptr != carMap0.end()) {
      } // for (auto& carMap1ptr : carMap1) {
      BOOST_LOG_TRIVIAL(debug) << "number of published cars: " << static_cast<int>(msgOutputsList.list.size());
      pubOutputs->publish(msgOutputsList);

      /*
       * SWITCH TO VISION1:
       * condition - only camera1 path healthy (vision0 == false && vision1 == true)
       * instruction - publish cars that are detected from camera1, debounce detection failures through updatecarMap-function
       */
    } else if (channel0Health == false && channel1Health == true) {

      BOOST_LOG_TRIVIAL(debug) << "SWITCH TO VISION1";
      msgOutputsList.source = "/mad/vision1";
      msgOutputsList.list.clear();
      BOOST_LOG_TRIVIAL(debug) << "vision1: number of cars = " << msgList->list.size();

      updatecarMap(carMap1, updatedCars1, missingCarCtr1, msgList);
      for (const auto& ctr : missingCarCtr1) {
        BOOST_LOG_TRIVIAL(debug) << "missingCar1: " << static_cast<int>(ctr);
      }

      for (const auto& pair : carMap1) {
        BOOST_LOG_TRIVIAL(debug) << "carMap0 data for car " << static_cast<int>(pair.first) << ": pos_x:" << pair.second.s.at(0)
                                 << ", pos_y:" << pair.second.s.at(1) << ", psi:" << pair.second.psi;
      }

      defineOutputData (carMap1);

      BOOST_LOG_TRIVIAL(debug) << "number of published cars: " << static_cast<int>(msgOutputsList.list.size());
      pubOutputs->publish(msgOutputsList);
      /**
       * @brief DEFAULT
       *
       * condition - both paths are not healthy (vision0 == false && vision1 == false)
       * instruction - publish empty car list, set health to 0
       */
    } else if (channel0Health == false && channel1Health == false) {
      BOOST_LOG_TRIVIAL(debug) << "SWITCH TO DEFAULT";

      msgOutputsList.source = "default";
      msgOutputsList.list.clear();
      msgOutputsList.cpseq.health = false;

      pubOutputs->publish(msgOutputsList);

      /*
       * SWITCH TO VISION0:
       * condition - only camera0 path healthy (vision0 == true && vision1 == true)
       * instruction - publish cars that are detected from camera0 in OutPutsCallback0
       */
    } else { // vision0Health == true && vision1Health == false
      carMap1.clear();
    }
  }

  /**
   * @brief defineOutputData - safes carMap-data in published msgOutputsList
   * @param[in] CarMap <first: carid, second: CarOutputs> data of msgList
   */
  void defineOutputData(const CarMap& carMap)
  {
    mbmadmsgs::msg::CarOutputs msgOutputs;
    for (const auto& pair : carMap) {
      msgOutputs.carid = pair.second.carid;
      msgOutputs.s = pair.second.s; //typen müssen gleich sein
      msgOutputs.psi = pair.second.psi;

      msgOutputsList.list.push_back(msgOutputs);
    }
  }

  /**
   * @brief updatecarMap
   *
   * function: create new car in carMap if not available, replace car data of the previous cycle if car already exists in carMap,
   *           erase cars that are not available for a defined number of cycles
   * @param[inout] CarMap <first: carid, second: CarOutputs> data of msgList
   * @param[out] updatedCars position: carid, element: 1 - car data updated during cycle
   * @param[out] missingCars position: carid, element: value - number of cycles that car is missing
   * @param[in] msgList carOutputsList published by VisionNode0/1
   */
  void updatecarMap(CarMap& carMap, std::array<bool, CarParameters::carCnt>& updatedCars, std::array<uint8_t, CarParameters::carCnt>& missingCarCtr,
                    const mbmadmsgs::msg::CarOutputsList::SharedPtr& msgList)
  {
    updatedCars = {{false}};

    for (auto& msg : msgList->list) {
      auto carptr = carMap.find(msg.carid);
      if (carptr == carMap.end()) {
        // create new car
        carMap.emplace(msg.carid, msg);
        updatedCars.at(msg.carid) = true;
      } else {
        // replace data for car
        carptr->second = msg;
        updatedCars.at(msg.carid) = true;
      }
    }
    // erase cars that are not available for defined number (carErrLimit) of cycles
    for (std::size_t i = 0UL; i < updatedCars.size(); ++i) {
      if ((updatedCars.at(i) == false) && (carMap.find(static_cast<uint8_t>(i))!=carMap.end())) {
        ++missingCarCtr.at(i);

        BOOST_LOG_TRIVIAL(debug) << "missingCarCnt for " << static_cast<int>(i) << ": " << static_cast<int>(missingCarCtr.at(i));

        if (missingCarCtr.at(i) == carErrLimit) {
          carMap.erase(static_cast<uint8_t>(i));
          missingCarCtr.at(i) = 0U;
          BOOST_LOG_TRIVIAL(debug) << "car " << static_cast<int>(i) << " in CarMap erased";
        }
      } else { // if ((updatedCars.at(i) == true) && (carMap.find(static_cast<uint8_t>(i))!=carMap.end())) {
        missingCarCtr.at(i) = 0U;
      }
    }
  }

  /**
   * @brief diagSwitchStat - diagnostic for channel activation or errors
   */
  void diagCheckpointSequence0(diagnostic_updater::DiagnosticStatusWrapper& stat)
  {
    cpSeq0.health().diag(stat);
  }

  void diagCheckpointSequence1(diagnostic_updater::DiagnosticStatusWrapper& stat)
  {
    cpSeq1.health().diag(stat);
  }

  void diagSwitchStat(diagnostic_updater::DiagnosticStatusWrapper& stat)
  {
    if (channel0Health == true && channel1Health == false) {
      stat.summary(diagnostic_msgs::msg::DiagnosticStatus::WARN, "channel 1 error, channel 0 active"); //hier numbofcars ok
    } else if (channel0Health == false && channel1Health == true) {
      stat.summary(diagnostic_msgs::msg::DiagnosticStatus::WARN, "channel 0 error, channel 1 active");
    } else if (channel0Health == true && channel1Health == true) {
      stat.summaryf(diagnostic_msgs::msg::DiagnosticStatus::OK, "channel 0&1 active, ch0health=%s, ch0health=%s, numbofcars=%lu",
                    channel0Health?"true":"false", channel1Health?"true":"false", msgOutputsList.list.size());
    } else { //vision0Health == false && vision2Health == false
      stat.summary(diagnostic_msgs::msg::DiagnosticStatus::ERROR, "channel 0&1 error");
    }
    stat.addf("NumbOfcars", "%lu", msgOutputsList.list.size());
    stat.addf("MissingCar", "%u", missingCarCtr0.at(0));
  }

  void diagMissingCar0Stat(diagnostic_updater::DiagnosticStatusWrapper& stat)
  {
    uint8_t missingCar0Health { 0U };
    for (auto& ptr : missingCarCtr0) {
      missingCar0Health += ptr;
    }
    if (missingCar0Health > 0) {
      stat.summary(diagnostic_msgs::msg::DiagnosticStatus::WARN, "Car of carMap0 is missing");
    } else {
      stat.summary(diagnostic_msgs::msg::DiagnosticStatus::OK, "No missing car in carMap0");
    }

    stat.addf("MissingCar1Status", "%u", missingCarCtr0.at(0));
    stat.addf("MissingCar2Status", "%u", missingCarCtr0.at(1));
    stat.addf("MissingCar3Status", "%u", missingCarCtr0.at(2));
    stat.addf("MissingCar4Status", "%u", missingCarCtr0.at(3));

    for (const auto& ctr : missingCarCtr0) {
      BOOST_LOG_TRIVIAL(debug) << "DIAG-missingCar: " << static_cast<int>(ctr);
    }
  }

  void diagMissingCar1Stat(diagnostic_updater::DiagnosticStatusWrapper& stat)
  {
    uint8_t missingCar1Health { 0U };
    for (auto& ptr : missingCarCtr1) {
      missingCar1Health += ptr;
    }
    if (missingCar1Health > 0) {
      stat.summary(diagnostic_msgs::msg::DiagnosticStatus::WARN, "Car of carMap1 is missing");
    } else {
      stat.summary(diagnostic_msgs::msg::DiagnosticStatus::OK, "No missing car in carMap1");
    }

    stat.addf("MissingCar1Status", "%u", missingCarCtr1.at(0));
    stat.addf("MissingCar2Status", "%u", missingCarCtr1.at(1));
    stat.addf("MissingCar3Status", "%u", missingCarCtr1.at(2));
    stat.addf("MissingCar4Status", "%u", missingCarCtr1.at(3));

    for (const auto& ctr : missingCarCtr1) {
      BOOST_LOG_TRIVIAL(debug) << "DIAG-missingCar: " << static_cast<int>(ctr);
    }
  }

  void diagDeviationErrStat(diagnostic_updater::DiagnosticStatusWrapper& stat)
  {
    uint8_t deviationHealth { 0U };
    for (auto& ptr : carDeviationCtr) {
      deviationHealth += ptr;
    }
    if (deviationHealth > 0) {
      stat.summary(diagnostic_msgs::msg::DiagnosticStatus::WARN, "Car deviation error");
    } else {
      stat.summary(diagnostic_msgs::msg::DiagnosticStatus::OK, "No car deviation error");
    }

    stat.addf("Car1DeviationStatus", "%u", carDeviationCtr.at(0));
    stat.addf("Car2DeviationStatus", "%u", carDeviationCtr.at(1));
    stat.addf("Car3DeviationStatus", "%u", carDeviationCtr.at(2));
    stat.addf("Car4DeviationStatus", "%u", carDeviationCtr.at(3));
  }
};
}

int main(int argc, char **argv)
{
  rclcpp::init(argc, argv);
  if (mbsafe::Platform::init(1000ULL, false, false)
        && mbsafe::Platform::setPrio(SCHED_FIFO, 90)
        && mbsafe::Platform::prefaultStack<1000ULL>()) {
    std::shared_ptr<mbmad::VisionSwitchNode> node = std::make_shared<mbmad::VisionSwitchNode>();
    if (node->init()) {
      rclcpp::spin(node);
    }
    mbsafe::Platform::exit();
  }

  rclcpp::shutdown();

  return EXIT_SUCCESS;
}

