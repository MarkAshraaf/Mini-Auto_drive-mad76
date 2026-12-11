/**
  * MODBAS
  * madmadbehavior
  * OptimNode
  *
  * Copyright (C) 2020, Frank Traenkle, http://www.modbas.de
  *
  * @brief discrete car pose (s1, s2, psi), inertial frame
  */


#pragma once

#include <array>
#include <cmath>
#include <cstdint>
#include <cassert>
#include <limits>
#include <boost/heap/fibonacci_heap.hpp>
#include "mbmad/Utils.hpp"
#include "mbmad/FixDT.hpp"
#include "mbmad/Vector.hpp"
#include "mbmad/CarParameters24.hpp"
#include "Grid.hpp"

namespace mbmad {

class OptimNodeKey
{
public:
  struct PsiBounds {
    static constexpr float vmin { -Utils::pi };
    static constexpr float vmax { Utils::pi };
  };
  using PsiType = FixDT<int16_t, 0, 720, PsiBounds>; // dpsi = 0.5°

  Grid::S1Type s1 { 0.0F }; // [ m ]
  Grid::S2Type s2 { 0.0F }; // [ m ]
  PsiType psi { 0.0F }; // [ rad ]

  /**
   * @brief Constructor
   */
  OptimNodeKey()
  {
  }

  OptimNodeKey(const float s1, const float s2, const float psi) noexcept
    : s1(s1), s2(s2), psi(psi)
  {
  }

  OptimNodeKey(const OptimNodeKey& other) noexcept
    : s1(other.s1), s2(other.s2), psi(other.psi)
  {
  }

  OptimNodeKey& operator=(const OptimNodeKey& other) noexcept
  {
    s1 = other.s1;
    s2 = other.s2;
    psi = other.psi;
    return *this;
  }

  bool operator==(const OptimNodeKey& other) const
  {
    return (s1 == other.s1 &&
            s2 == other.s2 &&
            psi == other.psi);
  }

  bool isEmpty()
  {
    return s1.q == 0 && s2.q == 0;
  }
};

class OptimHeapNode;
using HeapType = boost::heap::fibonacci_heap<OptimHeapNode>;

class OptimNode
{
private:
  Grid const* grid;

public:
  using ActionListType = std::array<float, 17>; // dpsi = 0.5°, // dpsiMax = dx / l * deltaMax = 2cm / 9.9cm * 21.58° = 4.35° = 4° = 8 * 0.5°
  static constexpr float dx { Grid::S1Type::scale };

  bool isClosed { false };
  Vector<float> s { 0.0F, 0.0F };
  OptimNodeKey prevKey { 0.0F, 0.0F, 0.0F };
  float sumDist { 0.0F };
  float sumKappa { 0.0F };
  HeapType::handle_type handle;

  OptimNode(Grid const* grid) noexcept
    : grid { grid }
  {
    init();
  }

  OptimNode(Grid const* grid, const float s1, const float s2, const float psi) noexcept
    : grid { grid }, s { s1, s2 }, key { s1, s2, psi }
  {
    init();
  }

  bool integrateForward(OptimNode& nextNode, const float dpsi)
  {
    nextNode.key.psi = Utils::normalizeRad(key.psi.v() + dpsi);
    if (std::fabs(dpsi) <= std::numeric_limits<float>::epsilon()) {
      // straight drive
      nextNode.s = s + Vector<float> { dx * std::cos(key.psi.v()), dx * std::sin(key.psi.v()) };
    } else {
      // circular drive
      nextNode.s = s + Vector<float> { dx * (std::sin(nextNode.key.psi.v()) - std::sin(key.psi.v())) / dpsi,
          dx * (-std::cos(nextNode.key.psi.v()) + std::cos(key.psi.v())) / dpsi };
    }
    nextNode.key.s1 = nextNode.s.s.at(0);
    nextNode.key.s2 = nextNode.s.s.at(1);
    nextNode.sumDist = sumDist + dx;
    nextNode.sumKappa = sumKappa + std::fabs(dpsi) / dx;
    nextNode.prevKey = key;

    // check occupancy
    return grid->isOccupied(nextNode.key.s1.q, nextNode.key.s2.q) == false;
  }

  bool isGoalReached()
  {
    return grid->isGoalReached(s);
  }

  float getAStarF() const
  {
    return getAStarG() + getAStarH();
  }

  float getAStarG() const
  {
    // kappa must be less than dist such that A* converges
    // per integration step: kappa = dpsiMax / dx = 4° / 0.02 = 3.49
    // dx = 0.02
    // --> scale < dx / kappa = 0.0057
    const float scaleKappa { 0.5e-3F };
    return sumDist + scaleKappa * sumKappa;
  }

  float getAStarH() const
  {
    return grid->shortestDistance2Goal(s);
  }

  OptimNodeKey& getKey()
  {
    return key;
  }

  const ActionListType& getActionList()
  {
    return dpsiList;
  }

private:
  OptimNodeKey key;
  ActionListType dpsiList { 0.0F };

  void init()
  {
    dpsiList.at(0) = 0.0F;    
    for (std::size_t i = 1; i <= (dpsiList.size() - 1UL) / 2UL; ++i) {
      dpsiList.at(2U*i - 1U) = static_cast<float>(i) * OptimNodeKey::PsiType::scale;
      dpsiList.at(2U*i) = -dpsiList.at(2U*i - 1U);
    }
  }
};

}

namespace std {
//! hash for OptimNode in unordered_set
template<> struct hash<mbmad::OptimNodeKey>{
  size_t operator()(const mbmad::OptimNodeKey& obj) const
  {
    return hash<int>()((obj.s1.q * obj.s2.n + obj.s2.q) * obj.psi.n + obj.psi.q);
  }
};
}

namespace mbmad {

class OptimHeapNode
{
public:
  OptimHeapNode() = delete;

  OptimHeapNode(const OptimNodeKey& key, const float f) noexcept
    : key(key), f(f)
  {
  }

  const OptimNodeKey key;
  float f { 0.0F };

  bool operator<(OptimHeapNode const& rhs) const {
     return f > rhs.f;
  }
};

}
