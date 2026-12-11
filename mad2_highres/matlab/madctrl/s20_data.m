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

%% Car and Belt Configuration
p_mad_car;

%% Solver Settings
P_dt = 22e-3; % Sample time of controller
P_sim_dt = 2e-3; % sample time of simulation
P_display_dt = 44e-3; % Sample time of display

%% MPC Speed Controller
P_p_Tt_total = P_p_uTt + P_p_output_Tt; % total deadtime [s]
P_p_Ts_mpc = P_dt; % Sample time of mpc controller [s]

A = -1/P_p_T;  
B = P_p_k/P_p_T;
C = 1;
D = 0;

Q = 1;      % Output Variable Weight (Matrix) 
R = 1;      % Manipulated Variable Weight (Matrix)
Qp = 5.35;  % Terminal Output Weight (Matrix) 

plant = ss(A,B,C,D,'InputDelay',P_p_Tt_total);

P_p_p_mpc = 10; % prediction horizon [1]
P_p_m_mpc = 2; % control horizon [1]

mpcobj = mpc(plant,P_p_Ts_mpc,P_p_p_mpc,P_p_m_mpc);      % Create MPC object 

mpcobj.ManipulatedVariables.Min = -1;   % Lower control limit
mpcobj.ManipulatedVariables.Max = 1;    % Upper control limit

mpcobj.Weights.OV = Q;          % Output Variable weight up to the p-1th prediction step
mpcobj.Weights.MV = R;          % Manipulated Variable weight up to the p-2th prediction step
mpcobj.Weights.MVRate = 1e-5;   % Manipulated Variable rate weight
% (Set MVrate weight to 0.25-0.3 if you want to achieve control without
% overshoot)
mpcobj.Model.Nominal.U = 0;     % Initial condition for the Manipulated Variable
mpcobj.Model.Nominal.Y = 0;     % Initial condition for the Output Variable

mpcobj.Weights.ECR = 1e-5;      % Weight for Constraint violation (not desired here)

Y = struct('Weight',Qp);    % Terminal Output Variable weight at the last prediction step
U = struct('Weight',R);     % Terminal Manipulated Variable weight at the p-1th predicition step
setterminal(mpcobj,Y,U);

% %% MPC Speed Controller
% P_p_Tt_total = P_p_uTt + P_p_output_Tt; % total deadtime [s]
% P_p_Ts_mpc = 20e-3; % Sample time of mpc controller [s]
% 
% % Define horizons
% P_p_p_max = 1000; % Maximum prediction horizon [1]
% P_p_p_mpc = 100; % prediction horizon [1]
% P_p_m_mpc = 20; % control horizon [1]
% 
% % Define constraints
% umin = P_p_un_min; % minimum motor input signal [1]
% umax = P_p_un_max; % maximum motor input signal [1]
% 
% vmax = 0.8;     % Maximum velocity constraint (soft)
% vmaxECR = 1;    % Constraint softening
% 
% % Define weights
% wu = zeros(P_p_p_mpc,1); % input weight [1]
% wdu = 1; % input increment weight [1]
% wy = zeros(P_p_p_mpc,1); % velocity output weight [1]
% ws = zeros(P_p_p_mpc,1); % distance output weight [1]
% 
% % Define initial conditions
% u0 = 0; % initial input condition un(0) [1]
% y0 = 0; % initial output condition vr(0) [m/s]
% s0 = 0; % initial output condition s(0) [m]
% 
% % Define plant (PT1Tt plant augmented with state s for distance)

% A = [-1/P_p_T 0 ; 1 0];
% B = [P_p_k/P_p_T ; 0];
% C = [1 0 ; 0 1];
% D = 0;
% plantmodel = ss(A,B,C,D,'InputDelay',P_p_Tt_total);
% 
% % Create MPC object
% old_status = mpcverbosity('off');
% mpcobj = mpc(plantmodel,P_p_Ts_mpc); 
% mpcobj.Model.Plant = setmpcsignals(mpcobj.Model.Plant,'MV',1,'MO',[1 2]);
% 
% % Specify mpc parameters
% mpcobj.PredictionHorizon = P_p_p_mpc; 
% mpcobj.ControlHorizon = P_p_m_mpc;  
% mpcobj.Model.Nominal.U = u0;
% mpcobj.Model.Nominal.Y = [y0 s0];
% mpcobj.MV.Min = umin;
% mpcobj.MV.Max = umax;
% mpcobj.OV(1).Max = vmax;
% mpcobj.OV(1).MaxECR = vmaxECR;
% mpcobj.Weights.MV = wu;
% mpcobj.Weights.MVRate = wdu;
% mpcobj.Weights.OV = [wy ws];
% mpcobj.Weights.ECR = 1e5;


%% Old Pi Speed Controller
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
%track = mbc_track_optim_shortest(track, P_p_c_1, P_p_c_2);
% track = mbc_track_optim_curvature3(track, 0, P_p_c_2, P_p_l, P_p_delta_max);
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

% Grid
% grd = mbc_grid(track, 0, 2, 0.04, 0.02);
% % siz = size(grd.edgeS);
% %scatter(reshape(grid.edgeS(1:siz(1)/2,:), [1, siz(1)/2*siz(2)]), reshape(grid.s(siz(1)/2+1:end,:), [1, siz(1)/2*siz(2)]), 'rx');
% mbc_grid_display(grd);
% [ pat, graph ] = mbc_grid_dijkstra_shortest(grd);
% figure(2);
% p = plot(graph);
% layout(p, 'force3');
% view(3);
% mbc_grid_path_display(grd, pat);

%% auxiliary function to create clothoid-based corner curve
function track = create_corner_curve(track, width, a)
track = mbc_clothoid_create(track, a, pi / 4, width, 0);
track = mbc_clothoid_create(track, a, pi / 4, width, 1);
end