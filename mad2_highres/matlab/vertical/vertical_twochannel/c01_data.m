%%
%% Mini-Auto-Drive
%%
%% Motion Controller c01
%%
%% Copyright (C) 2017-2022, Frank Traenkle
%%
%% frank.traenkle@hs-heilbronn.de, Hochschule Heilbronn, Germany
%%

%% Speed Controller
Tm = 1000e-3; % [ s ]
phir = 65 * pi/180;
wd = pi / Tm;
P_cv_Ti = tan(-pi/2 + atan(wd*P_p_T) + wd*P_p_Tt + phir) / wd;
P_cv_kr = P_cv_Ti*wd/P_p_k * sqrt((1 + (wd*P_p_T)^2) / (1 + (wd*P_cv_Ti)^2));
P_cv_Td = 0;

%% Parking Position Controller
P_cx_k = 1; % [ m/s / m ]

%% Lateral Controller
Tw = 300e-3; % [ s ]
P_cy_kpsi = 2 * P_p_l / Tw;
P_cy_ky = P_p_l / Tw^2;
P_cy_v_min = 0.2; % minimum speed for state control [ m/s ]
P_cy_delta_Tt = P_p_Tt + P_dt; % lookahead time [ s ]

%% Set point speed
P_cw_v = 1; % vehicle speed [ m/s ]

%% Savitzy-Golay Filter
sgpoints = -6:0;
sgorder = 2;
P_vfilter = fliplr(sgsdf(sgpoints, sgorder, 1, 0, 0)) / P_dt; % 7th order

%Init States
P_vfilter1 = [0.0 0.0 0.0 0.0 0.0 0.0 0.0] / P_dt ;         
P_vfilter2 = [1.0 -1.0 0.0 0.0 0.0 0.0 0.0] / P_dt;         
P_vfilter3 = [0.5 0.0 -0.5 0.0 0.0 0.0 0.0] / P_dt;
P_vfilter4 = [1.0500   -0.6500   -0.8500    0.450 0.0 0.0 0.0] / P_dt;
P_vfilter5 = [0.771428571428572  -0.185714285714286  -0.571428571428573  -0.385714285714287   0.371428571428572 0.0 0.0] / P_dt;
P_vfilter6 = [0.589285714285715  -0.003571428571429  -0.328571428571429  -0.385714285714287  -0.175000000000000   0.303571428571430 0.0] / P_dt;

%% Leading car detection
P_lead_eymax_car = 100e-3; % approx. car width [ m ]
P_lead_eymax = 150e-3; % wider lane to detect driving vehicles at an early stage [ m ]
P_lead_vmin = 0.1; % speed to decide if vehicle is standing or driving [ m/s ]
P_lead_overtake_dist = 0.9; % min. distance for activation of overtaking maneuver
P_lead_overtake_xmin = 0.28; % min. distance to allow overtaking maneuver after front collision avoidance [ m ]

%% Adaptive Cruise Control
P_acc_xactive = 1.0; % ACC forward activation distance (in addition to dmin) [ m ]
P_acc_xon = 0.1; % ACC forward following mode hysteresis [ m ]
P_acc_amax_accel = 4.0; %7.8; % max. vehicle acceleration ¨[ m/s² ]
P_acc_amin_brake = 4.5; %2.0 ; % min. vehicle deceleration [ m/s² ]
P_acc_amax_brake = 5.5; %4.5; % min. vehicle deceleration [ m/s² ]
P_acc_xmin_anycase = P_p_c_1 + 10e-3; % min. distance in any case [ m ]
P_acc_xmin_emerg_dist = 1.2; % min. distance for activating front collision avoidance [ m ]
P_acc_xmin_accdeac = 1.5; % min. ACC deactivation distance to lead vehicle [ m ]
P_acc_xmin_halt = 0.11; % min. distance to stop the car [ m ]
P_acc_von = 0.15; % ACC velocity treshold for following mode [ m ]

P_acc_emerg_decel = 3.0; % Emergency stop deceleration [m/s²]
P_acc_emerg_reactT = 0.35; % Time to reach velocity vmax[s]

P_cc_xactive = 1.7; % min. distance to activate cruise control after halt [ m ]

P_emerg_xmin = 0.8; % min distance to active front collision avoidance [ m ]

%% motion control parameters for two channel

P_C0.c01.cp1 = uint64(31);
P_C0.c01.cp2 = uint64(32);
P_C0.c01.cp3 = uint64(33);

P_C1.c01.cp1 = uint64(131);
P_C1.c01.cp2 = uint64(132);
P_C1.c01.cp3 = uint64(133);