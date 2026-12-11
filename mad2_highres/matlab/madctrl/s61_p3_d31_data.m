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

%% Car and Belt Configuration
p_mad_car;

%% Solver Settings
P_dt = 20e-3; % Sample time of controller
P_sim_dt = 2e-3; % sample time of simulation
P_display_dt = 40e-3; % Sample time of display

%% Speed Controller
Tm = 1000e-3; % [ s ]
phir = 65 * pi/180;
wd = pi / Tm;
P_cv_Ti = tan(-pi/2 + atan(wd*P_p_T) + wd*P_p_Tt + phir) / wd;
P_cv_kp = P_cv_Ti*wd/P_p_k * sqrt((1 + (wd*P_p_T)^2) / (1 + (wd*P_cv_Ti)^2));
P_cv_Td = 0;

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
P_width = 0.25 * a2; % track width [ m ]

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

% Create Race Track
% track = mbc_track_create(a1boundary + P_width, a2boundary + 0.5 * P_width, 0);
% track = mbc_straight_create(track, a1 - 2 * P_width, P_width);
% track = mbc_circle_create(track, 0.5 * P_width, pi, P_width);
% track = mbc_straight_create(track, a1 - 3 * P_width, P_width);
% track = mbc_circle_create(track, 0.5 * P_width, -pi, P_width);
% track = mbc_straight_create(track, a1 - 3 * P_width, P_width);
% track = mbc_circle_create(track, 0.5 * P_width, pi, P_width);
% track = mbc_straight_create(track, a1 - 2 * P_width, P_width);
% track = mbc_circle_create(track, 0.5 * P_width, 0.5 * pi, P_width);
% track = mbc_straight_create(track, a2 - 2 * P_width, P_width);
% track = mbc_circle_create(track, 0.5 * P_width, 0.5 * pi, P_width);
% track = mbc_track_display(track, 0.1, [ 0 a1total 0 a2total ]);
% path = track.center;


%% Create Buga Track
width = P_width; % track width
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
% track = mbc_obstacle_create(track, 1.5, 0.5 * width, P_p_c_2, P_p_c_1);
% track = mbc_obstacle_create(track, 2, 0, P_p_c_2, P_p_c_1);

%% discretize and display track
track = mbc_track_display(track, 0.1, [ 0 a1total 0 a2total ]);
path = track.center;


%% Optimal Path Planning
% track = mbc_track_optim_shortest(track, P_p_c_1, P_p_c_2);
track = mbc_track_optim_curvature3(track, 0, P_p_c_2, P_p_l, P_p_delta_max);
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

%% Planner

 
addpath('..\test\hybridastar_planner\')
addpath('..\realtime_pacer\')

sample_time_planner = 0.1; %every x s the subsystem Planner is executed

P_planner.inflate = 0.02; % radius around occupied position
P_planner.StateBounds =[ 0 a1total; 0 a2total; -pi pi ];
P_planner.dx = 0.02;
P_planner.MotionPrimitiveLength = 0.1; % [ m ]
P_planner.MinTurningRadius = P_p_l / tan(P_p_delta_max);
P_planner.NumMotionPrimitives = 15;
P_planner.ReverseCost = 1e12;
P_planner.ForwardCost = 1;
P_planner.DirectionSwitchingCost = 1e12;
P_planner.InterpolationDistance = 0.05; % interpolation step size of output path [ m ]
P_planner.AnalyticExpansionInterval = 500; % search tree size
P_planner.AnalyticPathSegments = 1;
P_planner.planning_distance = P_w_breakslen/3;
P_planner.ValidationDistance = 0.01;

track_left = track.left.points;
track_right = track.right.points;
P_og_grid = mbc_grid_fix(track, P_planner.dx/2, P_planner.dx, a1total, a2total);

%% auxiliary function to create clothoid-based corner curve
function track = create_corner_curve(track, width, a)
track = mbc_clothoid_create(track, a, pi / 4, width, 0);
track = mbc_clothoid_create(track, a, pi / 4, width, 1);
end


