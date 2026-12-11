/**
  * Mini-Auto-Drive MAD
  *
  * Copyright (C) 2017, Frank Traenkle, http://www.modbas.de
  *
  */

#ifndef MB_ROW_HPP_
#define MB_ROW_HPP_

#include <vector>
#include <memory>
#include <cstdint>
#include <opencv2/core/core.hpp>
#include "BoundingBoxList.hpp"
#include "RowLine.hpp"


namespace mbmad {

class Row
{
public:
  Row() noexcept
  {
  }

  Row(int16_t row, Row* lastrow, const cv::Mat* cvmat) noexcept
    : rowIdx { row }, lastrow { lastrow }, cvmat { cvmat }
  {
  }

  Row& operator=(const Row& other)
  {
    rowIdx = other.rowIdx;
    lastrow = nullptr;
    linelist = other.linelist;
    cvmat = nullptr;
    return *this;
  }

  enum class RowState { NoLine, Line };

  inline void traverse(const uint8_t pixelThreshold)
  {
    // traverse row pixels
    RowState state = RowState::NoLine; // initial state
    int16_t left = 0;
    int16_t right = 0;
    const uchar* cvrow = cvmat->ptr<uchar>(rowIdx);
    for (int col = 0; col < cvmat->cols; ++col) {
      switch (state) {
      case RowState::NoLine: // no line active state
        if (cvrow[col] >= pixelThreshold) {
          left = col;
          state = RowState::Line;
        }
        break;
      case RowState::Line: // line active state
        if (cvrow[col] < pixelThreshold || col == cvmat->cols - 1) {
          right = col - 1;
          linelist.emplace_back(left, right, rowIdx);
          state = RowState::NoLine;
        }
        break;
      }
    }

    // traverse new bounding boxes
    if (lastrow != nullptr) {
      auto lastline = lastrow->linelist.begin();
      auto line = linelist.begin();
      while (lastline != lastrow->linelist.end() && line != linelist.end())
      {
        if (line->overlap(*lastline)) {
          BoundingBoxPtr oldptr = lastline->join(*line);
          for (auto lastline2 = lastline + 1; lastline2 != lastrow->linelist.end(); ++lastline2) {
            lastline2->replaceBoundingBoxPtr(*lastline, oldptr);
          }
        }
        if (line->rightOfLastRow(*lastline)) {
          ++lastline;
        } else {
          ++line;
        }
      }
    }
  }


private:
  int16_t rowIdx = 0;
  Row* lastrow = nullptr;
  std::vector<RowLine> linelist;
  const cv::Mat* cvmat = nullptr;
};

}

#endif
