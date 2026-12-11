/**
  * MODBAS
  * mbtestlatency
  * Checkpoint
  *
  * Copyright (C) 2019, Frank Traenkle, http://www.modbas.de
  */

#ifndef MB_CHECKPOINT_GRAPH_HPP_
#define MB_CHECKPOINT_GRAPH_HPP_

#include <unordered_map>
#include <unordered_set>
#include <cstdint>
#include "mbsafe/CheckpointGraphMonitor.hpp"

class CheckpointGraph
{
public:
  enum Checkpoint : mbsafe::CheckpointMonitor::CheckpointType
  {
    SystemReceive, SystemPublish
  };

  static const mbsafe::CheckpointGraphMonitor::GraphType graph;
};

const mbsafe::CheckpointGraphMonitor::GraphType CheckpointGraph::graph
{{
  { Checkpoint::SystemReceive, { Checkpoint::SystemPublish } },
  { Checkpoint::SystemPublish, { Checkpoint::SystemReceive } }
}};


#endif
