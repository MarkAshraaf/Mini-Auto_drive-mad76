/**
  * Mini-Auto-Drive MAD
  *
  * Copyright (C) 2017, Frank Traenkle, http://www.modbas.de
  *
  */

#include "BoundingBoxList.hpp"

namespace mbmad {

BoundingBoxList* BoundingBoxList::singleton = nullptr;

BoundingBoxList::BoundingBoxList() noexcept
{
  singleton = this;
}

}
