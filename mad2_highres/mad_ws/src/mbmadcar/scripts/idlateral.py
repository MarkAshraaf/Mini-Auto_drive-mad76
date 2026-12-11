#!/usr/bin/env python3

#
# identifies radius, steering angle, v, beta, EG, cr, cf
# Copyright (C) 2024, Frank Traenkle
# frank.traenkle@hs-heilbronn.de
#

import numpy as np
import matplotlib.pyplot as plt
from carparameters import CarParameters
import utils

class IdLateral():
  def __init__(self):
    self.p = CarParameters()
    
    
  def idRadius(self, d, kappa, vmax, plot=False):
    # linear regression for radius
    A = np.vstack([-2 * d[:,1], -2 * d[:,2], np.ones((1, d.shape[0]))]).T
    b = np.hstack([-(d[:,1]**2 + d[:,2]**2)])
    x, residuals, *_ = np.linalg.lstsq(A, b, rcond=None)
    s1 = x[0]
    s2 = x[1]
    r = np.sqrt(-x[2] + s1**2 + s2**2)
    delta = np.arctan(self.p.l / r) # from measurement, only valid for low speeds
    if kappa < 0.0:
      delta = -delta
    # average deltan
    deltan = np.mean(d[:,6])

    # EG
    # only valid if mbmadrcpi runs interpolation mode and inverses steering characteristic
    delta_from_deltan = deltan * self.p.delta_max / self.p.deltan_max 
    # psidot / vr = 1 / r = kappa = tan(delta) / (l + EG * vr^2)
    EG = (r * np.tan(np.abs(delta_from_deltan)) - self.p.l) / (vmax**2 * np.sign(vmax))

    if plot:
      plt.ion()
      fig, (ax1, ax2, ax3) = plt.subplots(3, 1)
      ax1.scatter(d[:,1], d[:,2], s=1, label="s1s2")
      ax1.plot(s1 + r * np.cos(np.linspace(0, 2.0 * np.pi, 100)), s2 + r * np.sin(np.linspace(0, 2.0 * np.pi, 100)), color='r',label="fit")
      ax1.legend()
      ax1.set_xlim([0.0, 1.0])
      ax1.set_ylim([0.0, 0.5])
      ax2.plot(d[:,0], d[:,6], '.', label="deltan")
      ax2.plot(d[:,0], d[:,4], '.', color='r', label="v")
      ax2.axhline(y=deltan, color='r', label="mean deltan")
      ax2.legend()
      ax3.hist(d[:,6], bins=50, density=True, alpha=0.5, label="deltan")
      ax3.legend()
      plt.pause(0.010)
    return r, delta, deltan, EG, residuals
  
  def idEG(self, delta, r, laps, d):
    t = d[-1,0] - d[0,0]
    if delta < 0.0:
      laps = -laps
      r = -r
    x = (2.0 * np.pi * laps + utils.subtractAngles(d[-1,3], d[0,3])) * r
    v = x / t
    EG = (delta * r - self.p.l) / v**2
    print("idEG t=", t, " x=", x, " v=", v, " EG=", EG, " Ackermann r=", self.p.l / np.tan(delta))
    return EG

  def idStiffness(self, delta, r, laps, d):
    # calculate coefficients for linear regression
    # psi_k - psi_km1
    if delta < 0.0:
      laps = -laps
      r = -r
    #psi = np.linspace(utils.subtractAngles(d[0,3], 0), 2.0 * np.pi * laps + utils.subtractAngles(d[-1,3], d[0,3]), d.shape[0])
    psi = d[:,3]
    sindiff = np.diff(np.sin(psi))
    cosdiff = np.diff(np.cos(psi))
    psidiff = np.mod(np.diff(psi) + np.pi, 2.0 * np.pi) - np.pi
    s1diff = np.diff(d[:,1])
    s2diff = np.diff(d[:,2])
    tdiff = np.diff(d[:,0])
    A = np.block([[ sindiff, -cosdiff ], [ cosdiff, sindiff ]]).T
    b = np.hstack([ s1diff * psidiff / tdiff, s2diff * psidiff / tdiff ]).T
    x = np.linalg.lstsq(A, b, rcond=None)[0]
    vc1 = x[0]
    vc2 = x[1]
    v = np.sqrt(vc1**2 + vc2**2)
    beta = np.arctan2(vc2, vc1)
    kappa = 1.0 / r
    EG = (delta / kappa - self.p.l) / v**2
    B = (self.p.lr - beta / kappa) / v**2
    cf = self.p.m * self.p.lr / (self.p.l * (B + EG))
    cr = self.p.m * self.p.lf / (self.p.l * B)
    vdiff = np.sqrt(s1diff**2 + s2diff**2) / tdiff
    print("idStiffness min(vdiff)=", np.min(vdiff), " max(vdiff)=", np.max(vdiff))
    print("x=", x)
    print("delta=", delta * 180.0 / np.pi, " vc1=", vc1, " vc2=", vc2, " v=", v, " beta=", beta * 180.0 / np.pi, " kappa=", kappa)
    print("EG=", EG, "B=", B)
    print("cf=", cf, " cr=", cr)
    plt.figure()
    plt.plot(d[:,1], d[:,2], '.', label="s1s2")
    plt.figure()
    plt.subplot(3, 1, 1)
    plt.plot(d[:,0], d[:,1], label="s1")
    plt.legend()
    plt.subplot(3, 1, 2)
    plt.plot(d[:,0], d[:,2], label="s2")
    plt.legend()
    plt.subplot(3, 1, 3)
    plt.plot(d[:,0], d[:,3], label="psi")
    plt.legend()
    plt.figure()
    plt.subplot(4, 1, 1)
    plt.plot(d[1:,0], s1diff, label="s1diff")
    plt.legend()
    plt.subplot(4, 1, 2)
    plt.plot(d[1:,0], s2diff, label="s2diff")
    plt.legend()
    plt.subplot(4, 1, 3)
    plt.plot(d[1:,0], psidiff, label="psidiff")
    plt.legend()
    plt.subplot(4, 1, 4)
    plt.plot(d[1:,0], tdiff, label="tdiff")
    plt.legend()
