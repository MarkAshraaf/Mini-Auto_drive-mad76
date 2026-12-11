/**
  * @brief C++ template class PID for PID controllers
  *    
  * Copyright (C) 2024, Frank Traenkle, Hochschule Heilbronn
  * 
  * This file is part of MAD.
  * MAD is free software: you can redistribute it and/or modify it under the terms 
  * of the GNU General Public License as published by the Free Software Foundation,
  * either version 3 of the License, or (at your option) any later version.
  * MAD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY 
  * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
  * See the GNU General Public License for more details.
  * You should have received a copy of the GNU General Public License along with MAD.
  * If not, see <https://www.gnu.org/licenses/>.
  */

#pragma once

#include "mbmad/Saturation.hpp"

namespace mbmad
{

/**
 * @brief Parameters of a discrete PID controller.
 */
struct PIDParameters
{
    //! controller proportional gain
    float kp;
    //! integral time
    float Ti;
    //! derivative time
    float Td;
    //! sample time
    float Ts;
};

/**
 * @brief A PID controller as a SISO sub system in Modern C++.
 * @tparam SignalType is the type of the signal going through this subsystem
 * e.g. float, double or integer, even a more complex type is possible if it
 * offers the required operators.
 * @tparam AntiWindup prevents from adding up the integral part if the
 * controller output is in saturation.
 */
template <typename SignalType, bool AntiWindupEnable>
class PID
{
  public:
    using PIDType = PID<SignalType, AntiWindupEnable>;

    /**
     * @param[in] w the control target as input signal reference
     * @param[in] y the control value as input signal reference
     * @param[in] sat saturation
     * @param[in] p the PID control parameters
     */
    explicit PID(Saturation<SignalType>&& sat,
                 PIDParameters&& p) noexcept
      : saturation { sat }, p { p }
    {
    }

    /**
     * @brief do_step is implemented by all subsystems. this
     */
    void step(const SignalType w, const SignalType y, SignalType& u,
              const SignalType feedforward = 0) noexcept
    {
        // get all the parameters.
        const auto& kp = p.kp;
        const auto& Ti = p.Ti;
        const auto& Td = p.Td;
        const auto& TA = p.Ts;
        const auto& Ki = TA / Ti;
        const auto& Kd = Td / TA;
        // deviation e(t) = w(t) - y(t)
        const SignalType e_k = w - y;
        // proportional error
        const SignalType u_pk = e_k;
        // integral error
        SignalType u_ik = u_ikm + (Ki * e_k);
        // The derivative error is the difference of the current step
        // and the error before
        const SignalType u_dk = Kd * (e_k - e_km);
        // Store current error e_k-1 for next control step
        e_km = e_k;
        // The controller output is the sum of
        // proportional, integral, derivative error multiplied by the
        // proportional gain.
        u = kp * (u_pk + u_ik + u_dk) + feedforward;
        // in reality we have a saturation so the output is limited to
        // a minimum and a maximum value. E.g. [-3V, +3V]
        satActive = saturation.step(u);
        // anti windup if the controller output exceeds limits
        // limit u_ik
        antiWindup(u_ik, satActive);
        // store current integral u_ik-1 for next control step
        u_ikm = u_ik;
    }

    /**
     * @brief Checks if the real output is smaller than the output from the
     * controller. If so, the integral part of a PID controller will
     * integrate the error, because the real output does not reach
     * its desired output. Thus, the controller output grows. If the
     * setpoint changes it takes too long until the integral part reacts.
     * @param[in/out] i_val the value of the integral part
     * @param[in] sat true if the controller output is limited
     */
    void antiWindup(SignalType& i_val, const bool sat) noexcept
    {
        if (AntiWindupEnable == true) {
            // if saturation of control output is reached
            if (sat == true) {
                // hold the old integral value
                // clamping.
                i_val = u_ikm;
            }
        }
    }

    /**
     * @brief Return the parameters of this PID controller. These may be
     * modified from outside this class.
     */
    PIDParameters& getParameters() noexcept { return p; }

    //! every real controller must have a saturation output
    Saturation<SignalType> saturation;

    //! parameters of this PID controller
    PIDParameters p;

    //! boolean flag if the control output is in saturation
    bool satActive { false };

    //! integral value from step before.
    SignalType u_ikm { ZERO };

    //! derivative value from step before.
    SignalType e_km { ZERO };

    //! this is a uniform cast to the specified SignalType.
    static SignalType constexpr ZERO {0};
};
}
