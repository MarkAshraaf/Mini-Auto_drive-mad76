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
%% Leading car detection
P_lead_eymax_car = 100e-3; % approx. car width [ m ]
P_lead_eymax = 150e-3; % wider lane to detect driving vehicles at an early stage [ m ]
P_lead_vmin = 0.1; % speed to decide if vehicle is standing or driving [ m/s ]

%% Adaptive Cruise Control
P_acc_xactive = 1.4; % ACC forward activation distance (in addition to dmin) [ m ]
P_acc_xon = 0.1; % ACC forward following mode hysteresis [ m ]
P_acc_amax_accel = 4.0; %7.8; % max. vehicle acceleration ¨[ m/s² ]
P_acc_amin_brake = 4.5; %2.0 ; % min. vehicle deceleration [ m/s² ]
P_acc_amax_brake = 5.5; %4.5; % min. vehicle deceleration [ m/s² ]
P_acc_xmin_anycase = P_p_c_1 + 10e-3; % min. distance in any case [ m ] 

P_acc_emerg_decel = 1.4; %Emergency stop deceleration [m/s²]
P_acc_emerg_reactT = 0.4; %Time to reach velocity vmax[s]