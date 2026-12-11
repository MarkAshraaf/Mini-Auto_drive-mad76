/**
  * MODBAS
  * mbsafe
  * CheckpointMonitor Base Class
  *
  * Copyright (C) 2019, Frank Traenkle, http://www.modbas.de
  */

#ifndef MBSAFE_CHECKPOINT_MONITOR_HPP_
#define MBSAFE_CHECKPOINT_MONITOR_HPP_

#include <limits>
#include <memory>
#include "Health.hpp"

namespace mbsafe
{

class CheckpointMonitor
{
public:
  using CheckpointType = uint64_t;
  static const CheckpointType cpUndefined { std::numeric_limits<CheckpointType>::max() };

  CheckpointMonitor()
  {
  }

  virtual ~CheckpointMonitor()
  {
  }

  virtual void init(const CheckpointType cp) = 0;

  virtual void update(const CheckpointType cp) = 0;

  virtual Health& health() = 0;
};

}

#endif
