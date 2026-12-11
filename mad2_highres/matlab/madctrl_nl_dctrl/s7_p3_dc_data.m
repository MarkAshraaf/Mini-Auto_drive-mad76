%%
%% Mini-Auto-Drive
%%
%% System Parameters
%%
%% Copyright (C) 2017-2020, H. Mekiedjie, N. Heining, Frank Traenkle
%%
%% frank.traenkle@hs-heilbronn.de, Hochschule Heilbronn, Germany
%%


%% Clear workspace
clear all;

%% Global Variables
global P_dt P_display_dt;

%% Add lib path
addpath('../madctrl/');
addpath('../realtime_pacer/');
addpath('../rt2lib/');

%% Car and Belt Configuration
p_mad_car;

%% Solver Settings
P_dt = 22e-3; % Sample time of controller
P_sim_dt = 2e-3; % sample time of simulation
P_display_dt = 40e-3; % Sample time of display

%% Speed Controller
Tm = 1000e-3; % [ s ]
phir = 65 * pi/180;
wd = pi / Tm;
P_cv_Ti = tan(-pi/2 + atan(wd*P_p_T) + wd*P_p_Tt + phir) / wd;
P_cv_kp = P_cv_Ti*wd/P_p_k * sqrt((1 + (wd*P_p_T)^2) / (1 + (wd*P_cv_Ti)^2));
P_cv_Td = 0;
P_p_uTt = 0;
P_p_delta_Tt = 0;

%% Parking Position Controller
P_cx_k = 1; % [ m/s / m ]

%% Lateral Controller
Tw = 300e-3; % [ s ]
P_cy_kpsi = 2 * P_p_l / Tw;
P_cy_ky = P_p_l / Tw^2;
P_cy_v_min = 0.2; % minimum speed for state control [ m/s ]
P_cy_delta_Tt = P_p_Tt; % lookahead time [ s ]

%% Set point speed
P_cw_v = 1; % vehicle speed [ m/s ]

%% Road Surface
a1total = 2.7; % total surface width [ m ]
a2total = 1.8; % total surface height [ m ]
a1boundary = 0.05; % margin [ m ]
a2boundary = 0.05; % margin [ m ]
a1 = a1total - 2 * a1boundary; % total surface width [ m ]
a2 = a2total - 2 * a2boundary; % total surface height [ m ]
width = 0.25 * a2; % track width [ m ]

%% Create Oval 
% track = mbc_track_create(a1boundary + width, a2boundary + 0.5 * width, 0);
% track = mbc_straight_create(track, a1 - 2 * width, width);
% track = mbc_circle_create(track, 0.5 * width, 0.5 * pi, width);
% track = mbc_straight_create(track, a2 - 2 * width, width);
% track = mbc_circle_create(track, 0.5 * width, 0.5 * pi, width);
% track = mbc_straight_create(track, a1 - 2 * width, width);
% track = mbc_circle_create(track, 0.5 * width, 0.5 * pi, width);
% track = mbc_straight_create(track, a2 - 2 * width, width);
% track = mbc_circle_create(track, 0.5 * width, 0.5 * pi, width);
% track = mbc_track_display(track, 0.1, [ 0 a1total 0 a2total ]);
% path = track.center;

%% Create Race Track
% track = mbc_track_create(a1boundary + width, a2boundary + 0.5 * width, 0);
% track = mbc_straight_create(track, a1 - 2 * width, width);
% track = mbc_circle_create(track, 0.5 * width, pi, width);
% track = mbc_straight_create(track, a1 - 3 * width, width);
% track = mbc_circle_create(track, 0.5 * width, -pi, width);
% track = mbc_straight_create(track, a1 - 3 * width, width);
% track = mbc_circle_create(track, 0.5 * width, pi, width);
% track = mbc_straight_create(track, a1 - 2 * width, width);
% track = mbc_circle_create(track, 0.5 * width, 0.5 * pi, width);
% track = mbc_straight_create(track, a2 - 2 * width, width);
% track = mbc_circle_create(track, 0.5 * width, 0.5 * pi, width);
% track = mbc_track_display(track, 0.1, [ 0 a1total 0 a2total ]);
% path = track.center;


%% Create Buga Track
width = 200e-3; % track width
clothoidA = 8; % clothoid parameter
cornerSize = 527.5e-3; % corner size
track = mbc_track_create(a1boundary + 0.5 * width, 0.5 * a2total, -pi/2);
% first vertical segment
track = mbc_straight_create(track, 0.5 * a2 - cornerSize - 0.5 * width, width);
% corner
track = create_corner_curve(track, width, clothoidA);
% horizontal segment
track = mbc_straight_create(track, a1 - 2 * cornerSize - width, width);
% corner
track = create_corner_curve(track, width, clothoidA);
% vertical segment
track = mbc_straight_create(track, a2 - 2 * cornerSize - width, width);
% corner
track = create_corner_curve(track, width, clothoidA);
% horizontal segment
track = mbc_straight_create(track, a1 - 2 * cornerSize - width, width);
% corner
track = create_corner_curve(track, width, clothoidA);
% last vertical segment
track = mbc_straight_create(track, 0.5 * a2 - cornerSize - 0.5 * width, width);

%% Obstacles
%track = mbc_obstacle_create(track, 1.5, 0.5 * width, P_p_c_2, P_p_c_1);
%track = mbc_obstacle_create(track, 2, 0, P_p_c_2, P_p_c_1);

%% discretize and display track
track = mbc_track_display(track, 0.1, [ 0 a1total 0 a2total ]);
path = track.center;
%% Optimal Path Planning
% track = mbc_track_optim_shortest(track, P_p_c_1, P_p_c_2);
%track = mbc_track_optim_curvature3(track, 0, P_p_c_2, P_p_l, P_p_delta_max);
% plot(track.optim.points(2,:), track.optim.points(3,:), 'Color', 'c', 'Marker', 'o');
% path = track.optim;

%% Workspace variables for reference track generation in Simulink
P_w_breakslen = uint32(length(path.points));
P_w_points = zeros(SPLINE.Elements(2).Dimensions); 
P_w_points(:,1:length(path.points)) = path.points;
P_w_coefs = zeros(SPLINE.Elements(3).Dimensions);
P_w_coefs(1:length(path.pp.coefs),:) = path.pp.coefs;
P_w_segments = uint32(zeros(SPLINE.Elements(4).Dimensions));

% Init car display
mbc_car_display(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);


%% Laden von s7_p3_dc_cdtl_param.m
%% Ctrl - Variables

ctrl_dir = uint8(0);       % Drive Direction:
%                                       0 -> Counterclockwise (default)
%                                       1 -> Clockwise

ctrl_zctrl = uint8(0);     % Disturbance Rejection:
%                                                0 -> OFF (default)
%                                                1 -> ON zy-Rejection
%                                                2 -> ON e-Rejection                   
                   
ctrl_type = uint8(0);      % Contoller Type:
%                                               0 -> abs. Control (default)
%                                               1 -> rel. Control

%% Systemparameter

P_p_un_friction_neg = 0;           % Start Totzone Motor Stellgröße
P_p_un_friction_pos = 0;           % Ende Totzone Motor Stellgröße

T_delta = 50e-3;                   % Zeitkonstante Lenkwinkel /[s]

% Pole 1. Untersystem 2. Ordnung: s1 - Position
p11 = -12;
p12 = -12;

% Pole  2.Untersystem 2.Ordnung:  s2 - Position
p21 = -12;
p22 = -12;

% % Pole 1. Untersystem 2. Ordnung: s1 - Position
% p11 = -9;
% p12 = -9;
% 
% % Pole  2.Untersystem 2.Ordnung:  s2 - Position
% p21 = -9;
% p22 = -9;

%% Simulationsparamter 

xmax=[1.6; 3; 1.9; inf; 5; 1; inf];    % max. Zustandsvektor
xmin=[-1; 0; 0; -inf; -5; -1; 0];      % min. Zustandsvektor

%% BUS Objects

clear elems;
elems(1) = Simulink.BusElement;
elems(1).Name = 'ws1';
elems(2) = Simulink.BusElement;
elems(2).Name = 'ws2';
elems(3) = Simulink.BusElement;
elems(3).Name = 'wpsi';
elems(4) = Simulink.BusElement;
elems(4).Name = 'vmax';
CARREFERENCES = Simulink.Bus;
CARREFERENCES.Elements = elems;

clear elems;
elems(1) = Simulink.BusElement;
elems(1).Name = 'x1';
elems(2) = Simulink.BusElement;
elems(2).Name = 'x2';
elems(3) = Simulink.BusElement;
elems(3).Name = 'x3';
elems(4) = Simulink.BusElement;
elems(4).Name = 'x4';
elems(5) = Simulink.BusElement;
elems(5).Name = 'x5';
elems(6) = Simulink.BusElement;
elems(6).Name = 'x6';
CARSTATES = Simulink.Bus;
CARSTATES.Elements = elems;

%% auxiliary function to create clothoid-based corner curve
function track = create_corner_curve(track, width, a)
track = mbc_clothoid_create(track, a, pi / 4, width, 0);
track = mbc_clothoid_create(track, a, pi / 4, width, 1);
end