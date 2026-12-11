/**
  * MODBAS
  * madcar
  *
  * LocateNode Extended Kalman Filter E7
  * Michael Knörzer
  *
  * Copyright (C) 2021, Frank Traenkle, http://www.modbas.de
  */

#ifndef EXTENDEDKALMANFILTERE7_HPP_
#define EXTENDEDKALMANFILTERE7_HPP_


//#include "e7dt_GenerateMatrices.hpp"
#include "e7_GenerateMatrices.hpp"
#include "mbmadmsgs/msg/car_outputs_ext.hpp"

// Class Extended Kalman Filter
template<class EKF_TYPE>

class EKF
{
public:
        EKF(VecInputs u)
        {
            uk = ekf.input_delay(u);
            xk = ekf.nonlinsys_f(ekf.getx0(),uk,Ts);
            Pk = ekf.getP0();
            C = Matrix<float,1,nstates>::Zero();
            C(2) = 1;
            e = 0;
            Sk_temp = 0;
            Kk_temp = Matrix<float, nstates, 1>::Zero();
            temp1 = Matrix<float,nstates, 1>::Zero();
        }

        void prediction(VecInputs u)
        {
            uk = ekf.input_delay(u);
            xkm = xk;
            xk = ekf.nonlinsys_f(xkm,uk,Ts);
            ekf.linsys(xk,xkm,uk,Ts);
            Ak = ekf.getAk();
            Ck = ekf.getCk();
            Gk = ekf.getGk();
            Pk = Ak * Pk * Ak.transpose() + Gk * ekf.getQuk() * Gk.transpose();
        }
        void correction(VecOutputs yk, float yk_psi)
        {
            yerr = yk - ekf.nonlinsys_h(xk, uk, Ts);
            temp = Pk * Ck.transpose();
            Sk = Ck * temp + ekf.getRk();
            Kk = temp * Sk.inverse();
            xk = xk + Kk * yerr;
            Pk = (MatrA::Identity()- Kk * Ck) * Pk;
            if (std::abs(xk(3))<ekf.v_thresh)
            {
                temp1 = Pk * C.transpose();
                Sk_temp = C * temp1 + ekf.getR();
                Kk_temp = temp1 / Sk_temp;
                e = std::fmod((yk_psi-xk(2)),(2*M_PIf32));
                if (e > M_PIf32){
                    e = e - (2*M_PIf32);
                }
                xk = xk + Kk_temp * e;
                Pk = (MatrA::Identity()- Kk_temp * C) * Pk;
            }
        }

        mbmadmsgs::msg::CarOutputsExt& nonlinsys_output(mbmadmsgs::msg::CarOutputsExt& msgExt, float yk_psi)
        {
          msgExt.s.at(0) = xk(0);
          msgExt.s.at(1) = xk(1);
          msgExt.psi = xk(2);
          //msgExt.psi = yk_psi; // necessary for closed loop mode
          msgExt.v = xk(3);
          msgExt.x = xk(4);
          msgExt.prob = xk(5);
          //msgExt.prob = 1; // necessary for closed loop mode
          return msgExt;
        }

private:

        VecState xk; // State Vector
        VecState xkm;
        VecInputs uk; // Input Vector
        MatrA Pk; // Covariance Matrix
        MatrK Kk; // Kalman-Gain
        MatrA Ak;
        MatrC Ck;
        MatrG Gk;
        VecOutputs yerr;
        MatrR Sk;
        Matrix<float,nstates, noutputs> temp;
        float Ts {0.022F};
        EKF_TYPE ekf{Ts};

        Matrix<float,1,nstates> C;
        float e;
        Matrix<float,nstates, 1> temp1;
        float Sk_temp;
        Matrix<float, nstates, 1> Kk_temp;

};

#endif // EXTENDEDKALMANFILTERE7_HPP_
