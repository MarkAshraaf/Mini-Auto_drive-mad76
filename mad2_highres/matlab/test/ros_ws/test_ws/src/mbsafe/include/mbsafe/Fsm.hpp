/**
  * MODBAS
  * mbsafe
  * Finite State Machine
  *
  * Copyright (C) 2020, Frank Traenkle, http://www.modbas.de
  */

#pragma once

#include <optional>
#include <variant>
#include <utility>

namespace mbsafe
{

template<typename Derived, typename StateVariant>
class Fsm {

public:
  const StateVariant& getState() const
  {
    return state_;
  }

  StateVariant& getState()
  {
    return state_;
  }

  template<typename Event>
  void dispatch(Event&& event)
  {
    Derived& child = static_cast<Derived&>(*this);
    auto newState = std::visit(
                        [&](auto& s) -> std::optional<StateVariant> { return child.onEvent(s, std::forward<Event>(event)); },
                        state_);
    if (newState) {
      state_ = *std::move(newState);
    }
  }

private:
  StateVariant state_;
};

}
