%%
%% Mini-Auto-Drive
%%
%% System Parameters
%%
%% Copyright (C) 2017, 2018, H. Mekiedjie, N. Heining, Frank Traenkle
%%
%% frank.traenkle@hs-heilbronn.de, Hochschule Heilbronn, Germany
%%


%% Clear workspace
clear all;

%% Global Variables
global P_dt P_display_dt;

%% Add lib path
addpath('../../madctrl/');
addpath('../../realtime_pacer/');

%% Car and Belt Configuration
p_mad_car;

%% Sample Times
P_dt = 20e-3; % sample time of controller
P_sim_dt = 2e-3; % sample time of simulation
P_display_dt = 40e-3; % sample time of display

%% Speed Controller
%% TODO

%% Lateral Controller
%% TODO

%% Set point speed
P_cw_v = 1; % vehicle speed [ m/s ]

%% Create Race Track
s1 = 3.000 - 0.033; % total surface width [ m ]
s2 = 2.070 - 0.033; % total surface height [ m ]
width = 0.25 * s2; % track width [ m ]

track = mbc_track_create(width, 0.5 * width, 0);
track = mbc_straight_create(track, s1 - 2 * width, width);
track = mbc_circle_create(track, 0.5 * width, pi, width);
track = mbc_straight_create(track, s1 - 3 * width, 0.5);
track = mbc_circle_create(track, 0.5 * width, -pi, width);
track = mbc_straight_create(track, s1 - 3 * width, width);
track = mbc_circle_create(track, 0.5 * width, pi, width);
track = mbc_straight_create(track, s1 - 2 * width, 0.5);
track = mbc_circle_create(track, 0.5 * width, 0.5 * pi, width);
track = mbc_straight_create(track, s2 - 2 * width, 0.5);
track = mbc_circle_create(track, 0.5 * width, 0.5 * pi, width);
track = mbc_track_display(track, 0.01, [ 0 s1 0 s2 ]);
path = track.center;

%% Workspace variables for reference track generation in Simulink
P_w_points = path.points(:,1:end-1);
P_w_ppbreaks = path.pp.breaks;
P_w_ppcoefs = path.pp.coefs;
P_w_ppdcoefs = path.ppd.coefs;
P_w_ppddcoefs = path.ppdd.coefs;

% Init car display
mbc_car_display(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);

kfz_s7_7_par;
