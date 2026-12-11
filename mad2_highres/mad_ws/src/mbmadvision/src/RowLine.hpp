/**
  * Mini-Auto-Drive MAD
  *
  * Copyright (C) 2017, Frank Traenkle, http://www.modbas.de
  *
  */

#ifndef MB_ROWLINE_HPP_
#define MB_ROWLINE_HPP_

#include <cstdint>
#include "BoundingBoxList.hpp"


namespace mbmad {

class RowLine
{
public:
  RowLine(const int16_t left, const int16_t right, const int16_t row) noexcept
    : left(left), right(right), row(row)
  {
    bbptr = BoundingBoxList::getSingleton()->createBoundingBox(left, right, row);
  }

  inline bool overlap(const RowLine& other) const noexcept
  {
    return left <= other.right + 1 && right >= other.left;
  }

  inline bool rightOfLastRow(const RowLine& other) const noexcept
  {
    return right > other.right;
  }

  inline BoundingBoxPtr join(RowLine& other) noexcept
  {
    BoundingBoxPtr oldptr = other.bbptr;

    BoundingBoxList::getSingleton()->joinBoundingBoxes(bbptr, other.bbptr);
    other.bbptr = bbptr;
    return oldptr;
  }

  inline void replaceBoundingBoxPtr(RowLine& other, BoundingBoxPtr oldptr)
  {
    if (bbptr == oldptr) {
      bbptr = other.bbptr;
    }
  }

private:
  int16_t left = 0;
  int16_t right = 0;
  int16_t row = 0;
  BoundingBoxPtr bbptr = nullptr;
};

}

#endif
