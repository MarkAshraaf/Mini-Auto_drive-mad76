/**
  * MODBAS
  * madmadbehavior
  * OptimAStar
  *
  * Copyright (C) 2020, Frank Traenkle, http://www.modbas.de
  *
  * @brief A* planner
  */


#pragma once

#include <unordered_map>
#include <cassert>
#include <vector>
#include <algorithm>
#include "Grid.hpp"
#include "OptimNode.hpp"

namespace mbmad {

class OptimAStar
{
public:
  using SetType = std::unordered_map<OptimNodeKey, OptimNode, std::hash<OptimNodeKey>>;

  OptimAStar(Grid const& grid)
    : grid { grid }
  {

  }

  bool run(const Vector<float>& startS, const float startPsi)
  {
    pathFound = false;
    OptimNodeKey key;

    // clear set and heap
    set.clear();
    openHeap.clear();

    // enqueue start node
    std::pair<SetType::iterator, bool> pair =
        set.emplace(std::piecewise_construct,
                    std::forward_as_tuple(startS.s.at(0),
                                    startS.s.at(1),
                                    startPsi),
                    std::forward_as_tuple(&grid,
                                    startS.s.at(0),
                                    startS.s.at(1),
                                    startPsi));
    assert(pair.second);
    key = pair.first->second.getKey();
    HeapType::handle_type handle = openHeap.emplace(key, pair.first->second.getAStarF());
    pair.first->second.handle = handle;
    assert(!(openHeap.empty()));

    // iterate
    while (!(openHeap.empty()) && pathFound == false) {
      OptimHeapNode const& currentHeapNode = openHeap.top();
      key = currentHeapNode.key;
      openHeap.pop();
      // move node from open set to closed set
      set.at(key).isClosed = true;
      // check if goal has been reached
      if (set.at(key).isGoalReached()) {
        optimalKey = key;
        pathFound = true;
      } else {
        expandNode(key);
      }
    }

    return pathFound;
  }

  bool getPath(std::vector<float>& x, std::vector<float>& s1, std::vector<float>& s2)
  {
    x.clear();
    s1.clear();
    s2.clear();

    if (pathFound) {
      OptimNodeKey key = optimalKey;
      while (!(key.isEmpty())) {
        OptimNode& node = set.at(key);
        x.push_back(node.sumDist);
        s1.push_back(node.s.s.at(0));
        s2.push_back(node.s.s.at(1));
        key = node.prevKey;
      }
      std::reverse(std::begin(x), std::end(x));
      std::reverse(std::begin(s1), std::end(s1));
      std::reverse(std::begin(s2), std::end(s2));
    }
    return pathFound;
  }

private:
  Grid const& grid;
  SetType set; // open + closed set
  HeapType openHeap; // open set
  OptimNodeKey optimalKey;
  bool pathFound { false };

  void expandNode(OptimNodeKey const& key)
  {
    OptimNode& currentNode = set.at(key);
    // loop over successors
    for (const float action : currentNode.getActionList()) {
      OptimNode successor { &grid };
      const bool valid = currentNode.integrateForward(successor, action);
      if (valid) {
        OptimNodeKey successorKey = successor.getKey();
        auto search = set.find(successorKey);
        if (search != set.end()) {
          // successor already is in open or closed list
          if (!search->second.isClosed) {
            const float newG = successor.getAStarG();
            const float oldG = search->second.getAStarG();
            if (newG < oldG) {
              // successor already is in open list and the new one is better
              search->second.s = successor.s;
              search->second.sumDist = successor.sumDist;
              search->second.sumKappa = successor.sumKappa;
              search->second.prevKey = successor.prevKey;
              (*search->second.handle).f = successor.getAStarF();
              openHeap.decrease(search->second.handle);
            }
          }
        } else {
          // successor is neither in open nor closed list
          // enqueue it in open list
          std::pair<SetType::iterator,bool> pair = set.emplace(successorKey, successor);
          assert(pair.second);
          HeapType::handle_type handle = openHeap.emplace(successorKey, pair.first->second.getAStarF());
          pair.first->second.handle = handle;
        }
      }
    }
  }

};

}
