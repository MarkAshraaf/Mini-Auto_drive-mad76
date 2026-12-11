/**
  * AutoSys
  *
  * Copyright (C) 2019, Frank Traenkle, frank.traenkle@hs-heilbronn.de
  *
  * @brief PT2 State Space Model
  */

#ifndef MB_PT2_SYSTEM_HPP_
#define MB_PT2_SYSTEM_HPP_

// include STL array type
#include <array>
// std::bind
#include <functional>
// include boost odeint
#include <boost/numeric/odeint.hpp>

using namespace std::placeholders;

/**
 * @brief The Pt2System class
 */
class Pt2System {
public:
  using InputsType = std::array<double, 1>; /**< type definition for model inputs (array of doubles with 1 element) */
  using StatesType = std::array<double, 2>; /**< type definition for model states */
  using OutputsType = std::array<double, 1>; /**< type definition for model outputs */

  /**
   * @brief Only constructor
   * @param[in] k gain of PT2
   * @param[in] T time constant of PT2
   * @param[in] D damping of PT2
   */
  Pt2System(const double k, const double T, const double D) :
    k { k }, T { T }, D { D } // copy parameters to member variables
  {
    x.fill(0.0); // initialize state vector with zeros
    u.fill(0.0); // initialize input vector with zeros
  }

  /**
   * @brief initializes model by initial conditions (IC)
   * @param[in] x0 initial model state vector
   */
  void init(const StatesType& x0)
  {
    t = 0.0; // initialize simulation time to zero
    x = x0; // copy initial vector to state vector
  }

  /**
   * @brief execute one single integration step
   * @param[in] u input vector
   * @param[out] y output vector
   * @param[in] dt sampling time
   */
  void step(const InputsType& u, OutputsType& y,
            const double dt)
  {
    this->u = u; // copy input vector to member variable u

    // one step of Runge Kutta
    // *this is this object, Runge Kutta calls this object as a functor
    // which means that the operator() is called at every
    // (major and minor) integration step
    solver.do_step(std::bind(&Pt2System::ode, this, _1, _2, _3), x, t, dt);

    y.at(0) = x.at(0); // the output equals to the first state
    t += dt; // increase simulation time by sampling time
  }

private:
  /**
   * @brief ode computes RHS for odeint stepper
   * @param[in] x the current state vector
   * @param[out] xd the current differential of the state vector
   * @param[in] t the current simulation time
   */
  void ode(const StatesType& x, StatesType& xd, double t)
  {
    (void)t; // unused parameter
    xd.at(0) = x.at(1);
    xd.at(1) = (-x.at(0) - 2.0*D*T * x.at(1) + k * u.at(0)) / (T*T);
  }

  boost::numeric::odeint::runge_kutta4<StatesType> solver; /**< the Runge Kutta solver parameterized with states vector type */
  InputsType u; /**< input signal */
  StatesType x; /**< state signal */
  double t { 0.0 }; /**< simulation time */
  const double k { 1.0 }; /**< gain */
  const double T { 1.0 }; /**< time constant [ s ] */
  const double D { 1.0 }; /**< damping [ 1 ] */
};

#endif

