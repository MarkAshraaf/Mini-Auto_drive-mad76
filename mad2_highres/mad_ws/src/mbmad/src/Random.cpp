/**
  * Mini-Auto-Drive MAD
  *
  * Copyright (C) 2019, Frank Traenkle, http://www.modbas.de
  *
  * Random Generator
  */

#include "mbmad/Random.hpp"

namespace mbmad {

Random* Random::singleton = nullptr;

static Random dummy;

Random::Random() noexcept
{
  singleton = this;
}

}
