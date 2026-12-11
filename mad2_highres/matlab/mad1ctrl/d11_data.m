%%
%% Mini-Auto-Drive
%%
%% Driving Software Data
%%
%% Copyright (C) 2017, 2018, H. Mekiedjie, N. Heining, Frank Traenkle
%%
%% frank.traenkle@hs-heilbronn.de, Hochschule Heilbronn, Germany
%%

%% Main Control
%% Number of iterations after which located cars are forgotten
P_cars_time_forget = uint8(20); % 20 frames = 400 ms (after 20 lost frames car is assumed to be removed from track)
P_cars_locating_ok = uint8(5); % 5 frames = 100 ms (after 5 lost frames car location fault is detected)
%% Speed threshold to detect that EKF is ready (to leave locating state)
P_e_veps = 0.1; % [ m/s ]

%% Speed Filter: Savitzky-Golay
sgpoints = -6:0;
sgorder = 2;
P_vfilter = fliplr(sgsdf(sgpoints, sgorder, 1, 0, 0)) / P_dt;

%% Speed Controller
Tm = 1000e-3; % [ s ]
phir = 65 * pi/180;
wd = pi / Tm;
Tt = P_p_Tt;
P_cv_Ti = tan(-pi/2 + atan(wd*P_p_T) + wd*Tt + phir) / wd;
P_cv_kp = P_cv_Ti*wd/P_p_k * sqrt((1 + (wd*P_p_T)^2) / (1 + (wd*P_cv_Ti)^2));
P_cv_Td = 0;
% Tw = 400e-3; % [ s ]
% P_cv_Ti = P_p_T;
% P_cv_Td = 0;
% P_cv_kp = P_cv_Ti / (Tw * P_p_k);
P_cv_v_eps = 0.07; % [ m/s ]
P_cv_v_cnt = 10;

%% Control Signal Deadzone Compensation
P_cv_un_friction_pos = 0.02; % dead zone
P_cv_un_friction_neg = -P_p_un_friction_pos; % dead zone
P_cv_un_eps = P_cv_un_friction_pos; % set u to zero inside this range


%% Lateral Controller
Tw = 300e-3; % [ s ]
P_cy_kpsi = 2 * P_p_l / Tw;
P_cy_ky = P_p_l / Tw^2;
P_cy_v_min = 0.25; % minimum speed for state control [ m/s ]
P_cy_delta_Tt = 100e-3; % lookahead time for feedforward control [ s ]
P_cy_delta_Tt_fb = 0e-3; % lookahead time for feedback control [ s ]

%% Leading car detection
P_lead_eymax_car = 100e-3; % approx. car width [ m ]
P_lead_eymax = 150e-3; % wider lane to detect driving vehicles at an early stage [ m ]
P_lead_vmin = 0.1; % speed to decide if vehicle is standing or driving [ m/s ]

%% Lane leaving detection
P_lane_epsimax = 0/180*pi; % max. yaw angle deviation [ rad ]
P_lane_eymax = 250e-3; % max. lateral deviation [ m ]

%% Parking
P_cp_vslow = 0.1;       % speed for parking [ m/s ]
P_cp_distramp = 1.6;     % distance from parking stop where speed is ramped down [ m ]
P_cp_distslow = 0.4;     % distance from parking stop where speed is set to P_cp_vslow [ m ]
P_cp_vslow_reverse = 0.15; % speed for reverse parking [ m/s ]
P_cp_distposctrl = 0.060; % distance from parking stop where position control is activated [ m ]
P_cp_diststop = 0.003;   % distance from parking stop where maneuver end is reached [ m ]
P_cp_eystop = 0.005;   % distance from parking stop where maneuver end is reached [ m ]
P_cp_distactive = 0.1; % distance from parking stop where car is assumed to be inside of parking (circuit drive) [ m ]
P_cp_distreverse = 0.060; % driving distance for parking iteration [ m ]
P_cp_ctrltimeout = 1000; % timeout duration to initiate parking iteration [ ticks ]
P_cp_corrtimeout = 1500; % timeout duration to initiate parking iteration [ ticks ]
P_cp_kp = 3; % P controller gain [ m/s / m ]

%% Adaptive Cruise Control
P_acc_xactive = 1.4; % ACC forward activation distance (in addition to dmin) [ m ]
P_acc_xon = 0.1; % ACC forward following mode hysteresis [ m ]
P_acc_amax_accel = 4.0; %7.8; % max. vehicle acceleration ¨[ m/s² ]
P_acc_amin_accel = 3.0; % min. vehicle acceleration ¨[ m/s² ]
P_acc_amin_brake = 4.5; %2.0 ; % min. vehicle deceleration [ m/s² ]
P_acc_amax_brake = 5.5; %4.5; % min. vehicle deceleration [ m/s² ]
P_acc_xmin_reverse = 0.08; % min. distance by reverse driving to leading car [m]
P_acc_xmin_anycase = P_p_c_1 + 10e-3; % min. distance in any case [ m ]
P_acc_debouncing_limit = 3.0; %5.0; % amount of steps for ACC debouncing 
P_acc_Tt = P_p_Tt + P_acc_debouncing_limit * P_dt; % combined dead time for the ACC (incl. time delay through ACC debouncing counter)