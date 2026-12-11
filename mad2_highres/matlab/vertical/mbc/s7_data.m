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

%% Call techn2_data
techn2_data;

%% Global Variables
global P_dt P_display_dt;

%% Car and Belt Configuration
p_mad_car;

%% Solver Settings
P_dt = 20e-3; % Sample time of controller
P_sim_dt = 2e-3; % sample time of simulation
P_display_dt = 40e-3; % Sample time of display

%% Speed Controller
% Tm = 1000e-3; % [ s ]
% phir = 65 * pi/180;
% wd = pi / Tm;
% P_cv_Ti = tan(-pi/2 + atan(wd*P_p_T) + wd*P_p_Tt + phir) / wd;
% P_cv_kr = P_cv_Ti*wd/P_p_k * sqrt((1 + (wd*P_p_T)^2) / (1 + (wd*P_cv_Ti)^2));
% P_cv_Td = 0;

%% Parking Position Controller
% P_cx_k = 1; % [ m/s / m ]

%% Lateral Controller
% Tw = 300e-3; % [ s ]
% P_cy_kpsi = 2 * P_p_l / Tw;
% P_cy_ky = P_p_l / Tw^2;
% P_cy_v_min = 0.2; % minimum speed for state control [ m/s ]
% P_cy_delta_Tt = P_p_Tt; % lookahead time [ s ]

%% Set point speed
% P_cw_v = 1; % vehicle speed [ m/s ]

%% Savitzy-Golay Filter
% sgpoints = -6:0;
% sgorder = 2;
% P_vfilter = fliplr(sgsdf(sgpoints, sgorder, 1, 0, 0)) / P_dt; % 7th order
% 
% %Init States
% P_vfilter1 = [0.0 0.0 0.0 0.0 0.0 0.0 0.0] / P_dt ;         
% P_vfilter2 = [1.0 -1.0 0.0 0.0 0.0 0.0 0.0] / P_dt;         
% P_vfilter3 = [0.5 0.0 -0.5 0.0 0.0 0.0 0.0] / P_dt;
% P_vfilter4 = [1.0500   -0.6500   -0.8500    0.450 0.0 0.0 0.0] / P_dt;
% P_vfilter5 = [0.771428571428572  -0.185714285714286  -0.571428571428573  -0.385714285714287   0.371428571428572 0.0 0.0] / P_dt;
% P_vfilter6 = [0.589285714285715  -0.003571428571429  -0.328571428571429  -0.385714285714287  -0.175000000000000   0.303571428571430 0.0] / P_dt;

%% Road Surface
%track = mbc_teamchallenge_track(2);

%% Create Buga Track
a1total = 2.7; % total surface width [ m ]
a2total = 1.8; % total surface height [ m ]
a1boundary = 0.05; % margin [ m ]
a2boundary = 0.05; % margin [ m ]
a1 = a1total - 2 * a1boundary; % total surface width [ m ]
a2 = a2total - 2 * a2boundary; % total surface height [ m ]
width = 400e-3; % track width
turn = 1;
clothoidA = 8; % clothoid parameter
%cornerSize = 527.5e-3; % corner size
% determine corner size

track = mbc_track_create(0, 0, -turn * pi/2, [ a1total , a2total ]); % dummy track
track = create_corner_curve(track, width, clothoidA, turn); % dummy corner
cornerSize = track.points{end}.s1;
% real track
track = mbc_track_create(a1boundary + 0.5 * width, 0.5 * a2total, -turn * pi/2, [ a1total , a2total ]);
% first vertical segment
track = mbc_straight_create(track, 0.5 * a2 - cornerSize - 0.5 * width, width);
% corner
track = create_corner_curve(track, width, clothoidA, turn);
% horizontal segment
track = mbc_straight_create(track, a1 - 2 * cornerSize - width, width);
% corner
track = create_corner_curve(track, width, clothoidA, turn);
% vertical segment
track = mbc_straight_create(track, a2 - 2 * cornerSize - width, width);
% corner
track = create_corner_curve(track, width, clothoidA, turn);
% horizontal segment
track = mbc_straight_create(track, a1 - 2 * cornerSize - width, width);
% corner
track = create_corner_curve(track, width, clothoidA, turn);
% last vertical segment
track = mbc_straight_create(track, 0.5 * a2 - cornerSize - 0.5 * width, width);
% display track
track = mbc_track_display(track, 0.1, [ 0 a1total 0 a2total ]);

%% Path
path = track.center;

%% Optimal Path Planning
% track = mbc_track_optim_shortest(track, P_p_c_1, P_p_c_2);
% track = mbc_track_optim_curvature3(track, 0, P_p_c_2, P_p_l, P_p_delta_max);
% plot(track.optim.points(2,:), track.optim.points(3,:), 'Color', 'c', 'Marker', 'o');
% path = track.optim;

%% Simulink data for track
P_track.size = single(track.size);
P_track.width = single(width);
P_track.right = convert2simulink(track.right, track.periodic);
P_track.left = convert2simulink(track.left, track.periodic);
P_track.center = convert2simulink(track.center, track.periodic);
P_track.lanes = [ ...
    convert2simulink(track.lanes(1), track.periodic), ...
    convert2simulink(track.lanes(2), track.periodic) ...
    ];

%% Workspace variables for reference track generation in Simulink
P_w_breakslen = uint32(length(path.points));
P_w_points = zeros(SPLINE.Elements(2).Dimensions); 
P_w_points(:,1:length(path.points)) = path.points;
P_w_coefs = zeros(SPLINE.Elements(3).Dimensions);
P_w_coefs(1:length(path.pp.coefs),:) = path.pp.coefs;
P_w_segments = uint32(zeros(SPLINE.Elements(4).Dimensions));

%% Init car display (carid 0)
% mbc_car_display(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
% % Init car display (carid 1)
% mbc_car_display(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1);
% % Init car display (carid 2)
% mbc_car_display(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2);

%% Create occupancy grid of track (new function!) --> not required
% ds = 0.02/2;
% safety = 0.02;
% grd = mbc_grid_inertial_makeoccupancygrid_filled(track, a1total, a2total, ds, safety, width);

%% Obstacle
ds = 0.02;
obstacle_s1 = 1.4;
obstacle_s2 = 0.17-0.07;

% obstacle size * ds = obstacle size [ m ]
obstacle_size_s1 = ceil(P_p_c_1 / ds);
obstacle_size_s2 = ceil(P_p_c_2 / ds);

% % only create an obstacle if the coordinates are neither empty nor NaN nor
% % nonzero nor negative
% if ~isempty(obstacle_s1) && ~isempty(obstacle_s2) && any(obstacle_s1) && any(obstacle_s2) && obstacle_s1 > 0 && obstacle_s2 > 0
%     obstacle_s1_begin = uint32((obstacle_s1/ds) - obstacle_size_s1/2);
%     obstacle_s1_end = uint32((obstacle_s1/ds) + obstacle_size_s1/2);
% 
%     obstacle_s2_begin = uint32(size(grd,1) - obstacle_s2/ds - obstacle_size_s2/2);
%     obstacle_s2_end = uint32(size(grd,1) - obstacle_s2/ds + obstacle_size_s2/2);
% 
%     grd(obstacle_s2_begin:obstacle_s2_end, obstacle_s1_begin:obstacle_s1_end) = 1;
% end

%% auxiliary function to create clothoid-based corner curve
function track = create_corner_curve(track, width, a, turn)
track = mbc_clothoid_create(track, a, turn * pi / 4, width, 0);
track = mbc_clothoid_create(track, a, turn * pi / 4, width, 1);
end

%% auxiliary function to create clothoid-based corner curve
function data = convert2simulink(path, periodic)
global SPLINE;
data.breakslen = uint32(length(path.points));
assert(data.breakslen <= SPLINE.Elements(2).Dimensions(2));
data.points = single(zeros(SPLINE.Elements(2).Dimensions)); 
data.points(:,1:length(path.points)) = single(path.points);
data.coefs = single(zeros(SPLINE.Elements(3).Dimensions));
data.coefs(1:length(path.pp.coefs),:) = single(path.pp.coefs);
data.segments = uint32(zeros(SPLINE.Elements(4).Dimensions));
data.periodic = periodic;
data.dx = single(path.dx);
end