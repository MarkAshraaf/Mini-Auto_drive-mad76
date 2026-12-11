/**
  * MODBAS
  * mbsafe
  * CheckpointDelayMonitor
  *
  * Copyright (C) 2019, Frank Traenkle, http://www.modbas.de
  */

#ifndef MBSAFE_CHECKPOINT_DELAY_MONITOR_HPP_
#define MBSAFE_CHECKPOINT_DELAY_MONITOR_HPP_

#include <unordered_map>
#include <unordered_set>
#include <cstdint>
#include <string>
#include <rclcpp/rclcpp.hpp>
#include "SingleHealth.hpp"
#include "CheckpointMonitor.hpp"

namespace mbsafe
{

class CheckpointGraphMonitor : public CheckpointMonitor
{
public:
  using SuccessorsType = std::unordered_set<CheckpointType>;
  using GraphType = std::unordered_map<CheckpointType, SuccessorsType>;

  CheckpointGraphMonitor() = delete;

  explicit CheckpointGraphMonitor(rclcpp::Node& node,
                                  const GraphType& graph)
    :  node { node }, graph { graph }
  {
  }

  virtual ~CheckpointGraphMonitor()
  {
  }

  /**
   * @brief init resets current checkpoint
   * @param cp
   */
  virtual void init(const CheckpointType cp)
  {
    if (graph.find(cp) == graph.end()) {
      health_.update(false, "fatal error", "checkpoint " + std::to_string(cp) + " is not defined");
    } else {
      curCp = cp;
    }
  }

  virtual void update(const CheckpointType cp)
  {
    if (curCp == cpUndefined) {
      // initial state
      init(cp);
    } else {
      // check if cp is a valid successor of curCp
      const SuccessorsType& successors = graph.at(curCp);
      if (successors.find(cp) == successors.end()) {
        health_.update(false, "fatal error",
                       "checkpoint " + std::to_string(curCp) + " has no successor " + std::to_string(cp));
      } else {
        curCp = cp;
      }
    }
  }

  virtual Health& health()
  {
    return health_;
  }

private:
  SingleHealth health_ { "CpGraphMon" };
  rclcpp::Node& node;
  const GraphType graph;
  CheckpointType curCp { cpUndefined };
};

}

#endif
