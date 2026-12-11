/**
  * Mini-Auto-Drive MAD
  *
  * Copyright (C) 2017, Frank Traenkle, http://www.modbas.de
  *
  */

#include "mbmad/Track.hpp"
#include "mbmad/TrackCircuit.hpp"
#include <cstdint>
#include <iostream>

namespace mbmad {

TrackCircuit::TrackCircuit() noexcept
{
}

bool TrackCircuit::init(std::shared_ptr<TrackCircuit> circuit, std::shared_ptr<TrackSegment> startSegment)
{
  bool ret = false;
  const uint32_t cntMax = 1000U; // avoid endless loops

  std::shared_ptr<TrackSegment> segment = startSegment;
  for (uint32_t cnt = 0U; segment != nullptr && cnt < cntMax; ++cnt) {
    segments.push_back(segment);
    if (segment->frontPose->frontSegments.empty()) {
      // we have no loop
      segment = nullptr;
      std::cerr << "track has dead end" << std::endl;
    } else {
      // next segment
      segment = segment->frontPose->frontSegments.front();
      if (segment == startSegment) {
        segment = nullptr;
        ret = true;
      }
    }
  }
  if (ret) {
    for (std::shared_ptr<TrackSegment> segment : segments) {
      segment->circuit = circuit;
    }
  } else {
    std::cout << "first segment is not in a loop" << std::endl;
  }

  return ret;
}

}
