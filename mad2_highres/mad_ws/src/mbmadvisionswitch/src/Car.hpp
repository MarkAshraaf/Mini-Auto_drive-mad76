#ifndef MB_MAD_VISIONSWITCH_CAR_HPP_
#define MB_MAD_VISIONSWITCH_CAR_HPP_

#include <iostream>
#include "mbmad/CarParameters24.hpp"
#include <boost/log/trivial.hpp>

namespace mbmad {

class Car
{
public:
/**
  * @brief Car constructor
  * @param[in] s1-coordinate [ m ]
  * @param[in] s2-coordinate [ m ]
  * @param[in] psi orientation (yaw angle) [ rad ]
  */

  Car(const float s1, const float s2, const float psi)
    : s1(s1), s2(s2), psi(psi) {}

/**
  * @brief Compare on equal
  */

  bool operator==(const Car& other)
  {
    ds1 = s1 - other.s1;
    ds2 = s2 - other.s2;

    BOOST_LOG_TRIVIAL(debug) << "ds: " << std::sqrt(ds1*ds1 + ds2*ds2) << std::endl;
    BOOST_LOG_TRIVIAL(debug) << "dpsi: " << psi-other.psi << std::endl;

    return std::fabs(std::sqrt(ds1*ds1 + ds2*ds2)) <= tol_s
           && Utils::compareRads(psi, other.psi, tol_psi) ;
   }

private:
  float s1; /**< s1-coordinate [ m ] */
  float s2; /**< s2-coordinate [ m ] */
  float psi; /**< orientation (yaw angle) [ rad ] */

  float ds1 = 0.0f; /**< s1-coordinate deviation [ m ] */
  float ds2 = 0.0f; /**< s2-coordinate deviation [ m ] */

  const float tol_s = 0.03f; /**< coordinate deviation (euclidean distance) [ m ] */
  const float tol_psi = 0.1745f; /**< orientation deviation (yaw angle) [ rad ] */
};

}

#endif

