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
% clear all;
clearvars -except trackType

%% Global Variables
global trackType path path_left path_right ds P_p_s10 P_p_s20 P_p_psi0 P_dt P_display_dt width hit_counter_targetstraight allocating_var ws1_tmp ws2_tmp wpsi_tmp allocating_var_window last_left_point last_right_point s1_targetstraight_tmp s2_targetstraight_tmp

% initialize global variables
hit_counter_targetstraight = 0;

allocating_var = 0;
allocating_var_window = 0;

ws1_tmp = 0;
ws2_tmp = 0;
wpsi_tmp = 0;

last_right_point = [0;0];
last_left_point = [0;0];

% number of points (targetstraight)
numberPoints = 20;

s1_targetstraight_tmp = zeros(1,numberPoints);
s2_targetstraight_tmp = zeros(1,numberPoints);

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
a1total = 2.8; % total surface width [ m ] 2.7, 3.3
a2total = 2.8; % total surface height [ m ] 1.8, 3.3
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
% width = 400e-3; % track width
% clothoidA = 8; % clothoid parameter
% cornerSize = 527.5e-3; % corner size
% track = mbc_track_create(a1boundary + 0.5 * width, 0.5 * a2total, -pi/2);
% % first vertical segment
% track = mbc_straight_create(track, 0.5 * a2 - cornerSize - 0.5 * width, width);
% % corner
% track = create_corner_curve(track, width, clothoidA, pi/4);
% % horizontal segment
% track = mbc_straight_create(track, a1 - 2 * cornerSize - width, width);
% % corner
% track = create_corner_curve(track, width, clothoidA, pi/4);
% % vertical segment
% track = mbc_straight_create(track, a2 - 2 * cornerSize - width, width);
% % corner
% track = create_corner_curve(track, width, clothoidA, pi/4);
% % horizontal segment
% track = mbc_straight_create(track, a1 - 2 * cornerSize - width, width);
% % corner
% track = create_corner_curve(track, width, clothoidA, pi/4);
% % last vertical segment
% track = mbc_straight_create(track, 0.5 * a2 - cornerSize - 0.5 * width, width);


%% Buga Track v2
% width = 400e-3; % track width
% clothoidA = 3; % clothoid parameter
% cornerSize = 527.5e-3; % corner size
% track = mbc_track_create(a1boundary + 0.5 * width, 0.5 * a2total, -pi/2);
% % first vertical segment
% track = mbc_straight_create(track, 0.1 * (0.5 * a2 - cornerSize - 0.5 * width), width);
% % corner
% track = create_corner_curve(track, width, clothoidA, pi/4);
% % horizontal segment
% track = mbc_straight_create(track, 0.6 * (a1 - 2 * cornerSize - width), width);
% % corner
% track = create_corner_curve(track, width, clothoidA, pi/4);
% % vertical segment
% track = mbc_straight_create(track, 0.1 * (a2 - 2 * cornerSize - width), width);
% % corner
% track = create_corner_curve(track, width, clothoidA, pi/4);
% % horizontal segment
% track = mbc_straight_create(track, 0.6 * (a1 - 2 * cornerSize - width), width);
% % corner
% track = create_corner_curve(track, width, clothoidA, pi/4);
% % last vertical segment
% track = mbc_straight_create(track, 0.1 * (0.5 * a2 - cornerSize - 0.5 * width), width);

%% Track selection
if trackType == 0
    % Create Straight
    width = 300e-3; % track width
    clothoidA = 8; % clothoid parameter
    % track = mbc_track_create(a1boundary + 0.5 * width, 0.5 * a2total, 0);
    track = mbc_track_create(1.0, 0.5, 0);
    track = mbc_straight_create(track, 1.0, width);
    % track = create_corner_curve(track, width, clothoidA);
    
elseif trackType == 1
    % Test Track
    width = 400e-3; % track width
    clothoidA = 5; % clothoid parameter

%     clothoidA = 8; % clothoid parameter buga

    cornerSize = 527.5e-3; % corner size

    track = mbc_track_create(a1boundary + 0.5 * width, a2total, -pi/2);
    % straight
    track = mbc_straight_create(track, 0.7, width);
    % left turn
    track = create_corner_curve(track, width, clothoidA, pi/4);
    % straight
    track = mbc_straight_create(track, 0.5, width); %0.5
%     track = mbc_straight_create(track, 0.5, width);
    % right turn
    track = create_corner_curve(track, width, clothoidA, -pi/4);
    % straight
    track = mbc_straight_create(track, 0.7, width); %1.2
%     track = mbc_straight_create(track, 1.2, width);


elseif trackType == 2 || trackType == 3
    % Test Track Oval (clockwise - right)
    a1total = 3.3;
    a2total = 3.3;
    width = 400e-3; % track width
    clothoidA = 3; % clothoid parameter
    cornerSize = 527.5e-3; % corner size

    track = mbc_track_create(a1boundary + 0.5 * width, a2boundary + 0.5*width + 1.1115, pi/2);
    % straight
    track = mbc_straight_create(track, 0.7, width);
    % left turn
    track = create_corner_curve(track, width, clothoidA, -pi/4);
    % straight
    track = mbc_straight_create(track, 0.7, width);
    % left turn
    track = create_corner_curve(track, width, clothoidA, -pi/4);
    % straight
    track = mbc_straight_create(track, 0.7, width);
    % left turn
    track = create_corner_curve(track, width, clothoidA, -pi/4);
    % straight
    track = mbc_straight_create(track, 0.7, width);
    % left turn
    track = create_corner_curve(track, width, clothoidA, -pi/4);

elseif trackType == 4 || trackType == 5
    % Test Track Oval (counter clockwise - left)
    a1total = 3.3;
    a2total = 3.3;
    width = 400e-3; % track width
    clothoidA = 3; % clothoid parameter
    cornerSize = 527.5e-3; % corner size

    track = mbc_track_create(a1boundary + 0.5 * width, a2boundary + 0.5*width + 1.8115, -pi/2);
    % straight
    track = mbc_straight_create(track, 0.7, width);
    % left turn
    track = create_corner_curve(track, width, clothoidA, pi/4);
    % straight
    track = mbc_straight_create(track, 0.7, width);
    % left turn
    track = create_corner_curve(track, width, clothoidA, pi/4);
    % straight
    track = mbc_straight_create(track, 0.7, width);
    % left turn
    track = create_corner_curve(track, width, clothoidA, pi/4);
    % straight
    track = mbc_straight_create(track, 0.7, width);
    % left turn
    track = create_corner_curve(track, width, clothoidA, pi/4);
elseif trackType == 6
    % BuGa Oval
    width = 400e-3; % track width
    clothoidA = 8; % clothoid parameter
    cornerSize = 527.5e-3; % corner size
    
    a1total = 2.7; % total surface width [ m ] 2.7
    a2total = 1.8; % total surface height [ m ] 1.8
    a1boundary = 0.05; % margin [ m ]
    a2boundary = 0.05; % margin [ m ]
    a1 = a1total - 2 * a1boundary; % total surface width [ m ]
    a2 = a2total - 2 * a2boundary; % total surface height [ m ]

    track = mbc_track_create(a1boundary + 0.5 * width, 0.5 * a2total, -pi/2);
    % first vertical segment
    track = mbc_straight_create(track, 0.5 * a2 - cornerSize - 0.5 * width, width);
    % corner
    track = create_corner_curve(track, width, clothoidA, pi/4);
    % horizontal segment
    track = mbc_straight_create(track, a1 - 2 * cornerSize - width, width);
    % corner
    track = create_corner_curve(track, width, clothoidA, pi/4);
    % vertical segment
    track = mbc_straight_create(track, a2 - 2 * cornerSize - width, width);
    % corner
    track = create_corner_curve(track, width, clothoidA, pi/4);
    % horizontal segment
    track = mbc_straight_create(track, a1 - 2 * cornerSize - width, width);
    % corner
    track = create_corner_curve(track, width, clothoidA, pi/4);
    % last vertical segment
    track = mbc_straight_create(track, 0.5 * a2 - cornerSize - 0.5 * width, width);
elseif trackType == 7
    % BuGa Oval with larger clothoids
    width = 400e-3; % track width
%     clothoidBuga = 8; % clothoid parameter
    
    % Test Track
    clothoidTrain = 5; % clothoid parameter
    
    a1total = 2.7; % total surface width [ m ] 2.7
    a2total = 1.8; % total surface height [ m ] 1.8
    a1boundary = 0.05; % margin [ m ]
    a2boundary = 0.05; % margin [ m ]
    a1 = a1total - 2 * a1boundary; % total surface width [ m ]
    a2 = a2total - 2 * a2boundary; % total surface height [ m ]
    
    track = mbc_track_create(a1boundary + 0.5 * width, 0.5 * a2total, -pi/2);
    % straight
%     track = mbc_straight_create(track, 0.1, width);
    % left turn
    track = create_corner_curve(track, width, clothoidTrain, pi/4);
    % straight
    track = mbc_straight_create(track, 0.865, width);
    % left turn
    track = create_corner_curve(track, width, clothoidTrain, pi/4);
    % straight
%     track = mbc_straight_create(track, 0.1, width);
    % left turn
    track = create_corner_curve(track, width, clothoidTrain, pi/4);
    % straight
    track = mbc_straight_create(track, 0.865, width);
    % left turn
    track = create_corner_curve(track, width, clothoidTrain, pi/4);
    % straight
%     track = mbc_straight_create(track, 0.1, width);
elseif trackType == 8
    % BuGa Oval with larger clothoids
    width = 400e-3; % track width
%     clothoidBuga = 8; % clothoid parameter
    
    % Test Track
    clothoidTrain = 5; % clothoid parameter
    
    a1total = 2.7; % total surface width [ m ] 2.7
    a2total = 1.8; % total surface height [ m ] 1.8
    a1boundary = 0.05; % margin [ m ]
    a2boundary = 0.05; % margin [ m ]
    a1 = a1total - 2 * a1boundary; % total surface width [ m ]
    a2 = a2total - 2 * a2boundary; % total surface height [ m ]
    
    track = mbc_track_create(a1boundary + 0.5 * width, 0.5 * a2total, pi/2);
    % straight
%     track = mbc_straight_create(track, 0.1, width);
    % left turn
    track = create_corner_curve(track, width, clothoidTrain, -pi/4);
    % straight
    track = mbc_straight_create(track, 0.865, width);
    % left turn
    track = create_corner_curve(track, width, clothoidTrain, -pi/4);
    % straight
%     track = mbc_straight_create(track, 0.1, width);
    % left turn
    track = create_corner_curve(track, width, clothoidTrain, -pi/4);
    % straight
    track = mbc_straight_create(track, 0.865, width);
    % left turn
    track = create_corner_curve(track, width, clothoidTrain, -pi/4);
    % straight
%     track = mbc_straight_create(track, 0.1, width);
end


%% Obstacles
%track = mbc_obstacle_create(track, 1.5, 0.5 * width, P_p_c_2, P_p_c_1);
%track = mbc_obstacle_create(track, 2, 0, P_p_c_2, P_p_c_1);

%% discretize and display track
track = mbc_track_display(track, 0.01, [ 0 a1total 0 a2total ]);
path = track.center;

%% create grid and display it
% grd = mbc_grid(track,0,2,0.02,0.02);
% mbc_grid_display(grd);

ds = 0.02/2;
safety = 0.02;
grd = mbc_grid_inertial_makeoccupancygrid(track, a1total, a2total, ds, safety);

ds_highRes = 0.002;

grd_highRes = mbc_grid_inertial_makeoccupancygrid(track, a1total, a2total, ds_highRes, safety);

grd = double(grd);
grd_highRes = double(grd_highRes);

%% Optimal Path Planning
%track = mbc_track_optim_shortest(track, P_p_c_1, P_p_c_2);
% track = mbc_track_optim_curvature3(track, 0, P_p_c_2, P_p_l, P_p_delta_max);
% plot(track.optim.points(2,:), track.optim.points(3,:), 'Color', 'c', 'Marker', 'o');
% path = track.optim;

%% Workspace variables for reference track generation in Simulink
P_w_breakslen = uint32(length(path.points));
P_w_breakslen_double = double(length(path.points));
P_w_points = zeros(SPLINE.Elements(2).Dimensions); 
P_w_points(:,1:length(path.points)) = path.points;
P_w_coefs = zeros(SPLINE.Elements(3).Dimensions);
P_w_coefs(1:length(path.pp.coefs),:) = path.pp.coefs;
P_w_segments = uint32(zeros(SPLINE.Elements(4).Dimensions)); 

% left spline
path_left = track.left;
P_w_points_spline_left(:,1:length(path_left.points)) = path_left.points;

% right spline
path_right = track.right;
P_w_points_spline_right(:,1:length(path_right.points)) = path_right.points;

% center spline
path_center = track.center;
P_w_points_spline_center(:,1:length(path_center.points)) = path_center.points;

% Init car display
mbc_car_display(0, P_p_s10, P_p_s20, P_p_psi0, 0, 0, 0, 0, 0, 0, 0);

%% auxiliary function to create clothoid-based corner curve
function track = create_corner_curve(track, width, a, angle)
track = mbc_clothoid_create(track, a, angle, width, 0);
track = mbc_clothoid_create(track, a, angle, width, 1);
end