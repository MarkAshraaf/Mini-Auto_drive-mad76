/**
  * Mini-Auto-Drive MAD
  *
  * Copyright (C) 2017, Frank Traenkle, http://www.modbas.de
  *
  */

#include "VisionParameters.hpp"

namespace mbmad {

VisionParameters* VisionParameters::singleton = nullptr;

static VisionParameters dummy;

VisionParameters::VisionParameters() noexcept
{
  singleton = this;
}

}
