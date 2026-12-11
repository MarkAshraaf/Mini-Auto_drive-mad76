/**
  * MODBAS
  * mbsafe
  * CheckpointDeadlineMonitor
  *
  * Copyright (C) 2019, Frank Traenkle, http://www.modbas.de
  */

#ifndef MBSAFE_CHECKPOINT_DEADLINE_MONITOR_HPP_
#define MBSAFE_CHECKPOINT_DEADLINE_MONITOR_HPP_

#include <cstdint>
#include <rclcpp/rclcpp.hpp>
#include "MeasureQuantity.hpp"
#include "CheckpointSequence.hpp"
#include "CheckpointMonitor.hpp"

namespace mbsafe
{

class CheckpointDeadlineMonitor : public CheckpointMonitor
{
public:
  CheckpointDeadlineMonitor() = delete;

  explicit CheckpointDeadlineMonitor(rclcpp::Node& node,
                                     CheckpointSequence& cpSeq,
                                     const CheckpointType ticId, const CheckpointType tacId,
                                     const double minLimit, const double maxLimit,
                                     const int32_t debounceErrorMax = 0, const int32_t debounceRecoverMax = 0)
    : dt { "CpDeadlineMon " + std::to_string(ticId) + "->" + std::to_string(tacId), minLimit, maxLimit,
           debounceErrorMax, debounceRecoverMax },
      node { node }, cpSeq { cpSeq }, ticId { ticId }, tacId { tacId }
  {
  }

  virtual ~CheckpointDeadlineMonitor()
  {
  }

  virtual void init(const CheckpointType cp)
  {
    (void)cp; // unused param
  }

  virtual void update(const CheckpointType cp)
  {
#ifndef MBNORT
    if (cp == tacId) {
      const rclcpp::Duration dur =
          rclcpp::Time(cpSeq.at(tacId).time) - cpSeq.at(ticId).time;
      const double dtVal { dur.seconds() };
      dt.update(dtVal);
    }
#endif
  }

  void log()
  {
    RCLCPP_INFO(node.get_logger(), "%s: health=%u dt=%5.3lfms min=%5.3lf max=%5.3lf avg=%5.3lf errcnt=%3lu",
                dt.health().name().c_str(), dt.health().health(), 1000.0 * dt.curValue(), 1000.0 * dt.minValue(), 1000.0 * dt.maxValue(),
                1000.0 * dt.avgValue(), dt.health().errorCount());
  }

  virtual Health& health()
  {
    return dt.health();
  }

private:
  MeasureQuantity<double> dt;
  rclcpp::Node& node;
  CheckpointSequence& cpSeq;
  const uint64_t ticId;
  const uint64_t tacId;
};

}

#endif
