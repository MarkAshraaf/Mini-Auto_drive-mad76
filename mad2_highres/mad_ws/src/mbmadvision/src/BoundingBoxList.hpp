/**
  * Mini-Auto-Drive MAD
  *
  * Copyright (C) 2017, Frank Traenkle, http://www.modbas.de
  *
  */

#ifndef MB_BOUNDINGBOXLIST_HPP_
#define MB_BOUNDINGBOXLIST_HPP_

#include <unordered_set>
#include <cstdint>
#include <boost/log/trivial.hpp>
#include "BoundingBox.hpp"

namespace mbmad {

class BoundingBoxList
{
public:
  static BoundingBoxList* singleton;

  static inline BoundingBoxList* getSingleton()
  {
    return singleton;
  }

  BoundingBoxList() noexcept;

  inline void clear()
  {
    list.clear();
  }

  inline BoundingBoxPtr createBoundingBox(const int16_t left, const int16_t right, const int16_t row) noexcept
  {
    BoundingBoxPtr bb = std::make_shared<BoundingBox>(left, right, row, row);
    list.insert(bb);
    return bb;
  }

  inline void joinBoundingBoxes(BoundingBoxPtr bb1, BoundingBoxPtr bb2) noexcept
  {
    if (bb1 != bb2) {
      bb1->join(*bb2);
      list.erase(bb2);
    }
  }

  inline void filter(const cv::Mat* cvmat, const uint8_t pixelThreshold) noexcept
  {
    markersCnt = 0U;
    for (uint32_t idx = 0; idx < VisionParameters::markersCnt; ++idx) {
      markers.at(idx) = nullptr;
    }

    bool firstOutput = false;
    for (auto it = list.begin(); it != list.end(); )
    {
      uint32_t markerIdx = 0U;
      BoundingBox::Type type = (*it)->filter(cvmat, markerIdx, pixelThreshold);
      if (firstOutput == false) {
        BOOST_LOG_TRIVIAL(debug) << "Bounding Boxes: v0, v1, diag, pixelsum, whitepixelsum, pixelangle, pixeleig0/pixeleig1";
        firstOutput = true;
      }
      BOOST_LOG_TRIVIAL(debug) << "(" << (*it)->getCenter().s[0]
                               << "," << (*it)->getCenter().s[1] << ")"
                               << " [" << (*it)->v[0].s[0]
                               << "," << (*it)->v[0].s[1] << "]"
                               << " [" << (*it)->v[1].s[0]
                               << "," << (*it)->v[1].s[1] << "]"
                               << " " << (*it)->getDiag()
                               << " " << (*it)->getPixelSum()
                               << " " << (*it)->getWhitePixelSum()
                               << " " << Utils::rad2deg((*it)->getPixelAngle())
                               << " " << (*it)->getPixelEigDiv();
      if (type == BoundingBox::Type::CAR) {
        // leave car in list        
        ++it;
      } else if (type == BoundingBox::Type::MARKER) {
        // store bounding box as marker
        markers.at(markerIdx) = *it;
        ++markersCnt;
        ++it;
      } else {
        // invalid bounding box: erase it
        it = list.erase(it);
      }
    }
  }

  inline std::unordered_set<BoundingBoxPtr>& getList()
  {
    return list;
  }

  inline Markers& getMarkers()
  {
    return markers;
  }

  inline uint32_t getMarkersCnt()
  {
    return markersCnt;
  }

private:
  std::unordered_set<BoundingBoxPtr> list;
  Markers markers;
  uint32_t markersCnt = 0U;
};

}

#endif // BOUNDINGBOXLIST_H
