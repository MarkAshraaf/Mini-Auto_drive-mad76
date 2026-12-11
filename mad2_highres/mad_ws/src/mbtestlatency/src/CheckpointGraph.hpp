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
    SenderPublish, ReceiverReceive, ReceiverPublish
  };

  static const mbsafe::CheckpointGraphMonitor::GraphType graph;
};

const mbsafe::CheckpointGraphMonitor::GraphType CheckpointGraph::graph
{{
  { Checkpoint::SenderPublish, { Checkpoint::ReceiverReceive } },
  { Checkpoint::ReceiverReceive, { Checkpoint::ReceiverPublish } },
  { Checkpoint::ReceiverPublish, { Checkpoint::ReceiverReceive } }
}};


#endif
