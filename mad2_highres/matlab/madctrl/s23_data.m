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

%% MPC controller for cornercase 1: Adherence to driving times
% Description of the cornercase:
% Within this corner case a possibility is shown, to implement an energy-
% optimal control system with the MPC while adhering to previously defined
% schedules.

P_p_Tt = P_p_uTt + P_p_output_Tt; % total time delay of the system [s]

%% Define state space model matrices of longitudinal dynamics (including new state: dx/dt = v)
P_p_A = [-1/P_p_T 0 ; 1 0]; % State matrix
P_p_B = [P_p_k/P_p_T ; 0]; % Input-to-state matrix
P_p_C = [1 0;0 1]; % State-to-output matrix 
P_p_D = 0; % Feedtrough matrix

%% Create state space model including time delay
P_p_plant = ss(P_p_A,P_p_B,P_p_C,P_p_D,'InputDelay',P_p_Tt);

%% Define driving scenario parameters (ds = driving scenario)
P_ds_l = 7.1249; % Center line length of one round [m]
P_ds_xaim = P_ds_l; % Reference value for distance (goal position) [m]
P_ds_Taim = 15; % Time to reach the goal position [s]

%% Create MPC reference signal in structure format
P_mpc_r = struct('time',(0:P_dt:P_ds_Taim)');
N = numel(P_mpc_r.time);
P_mpc_r.signals.values = ones(N,1) * P_ds_xaim * [0 1];

%% Define MPC parameters
P_mpc_Ts = P_dt; % Sample time of the MPC [s]
P_mpc_p = ceil(P_ds_Taim/P_mpc_Ts)+1; % prediction horizon [1]
P_mpc_m = P_mpc_p-ceil(P_p_Tt/P_mpc_Ts); % control horizon [1]
P_mpc_sx1 = 1; % Scale factor for MO(1) [m/s]
P_mpc_sx2 = 10; % Scale factor for MO(2) [m]
P_mpc_su = 1; % Scale factor for MV [1]
P_mpc_x10 = 0; % Initial condition for MO(1) [m/s]
P_mpc_x20 = 0; % Initial condition for MO(2) [m]
P_mpc_u0 = 0; % Initial condition for MV [1]
P_mpc_umin = P_p_un_min; % Lower physical control limit [1]
P_mpc_umax = P_p_un_max; % Upper physical control limit [1]
P_mpc_Q1 = zeros(P_mpc_p,1); % OV(1) weight [1]
P_mpc_Q2 = zeros(P_mpc_p,1); % OV(2) weight [1]
P_mpc_R = ones(P_mpc_p,1); % MV weight [1]
P_mpc_dR = zeros(P_mpc_p,1); % MVRate weight [1]

P_mpc_params = [P_dt P_ds_Taim P_mpc_p]; % additional simulink parameters

%% Create MPC  
mpcverbosity off;
mpcobj = mpc(P_p_plant,P_mpc_Ts,P_mpc_p,P_mpc_m); 
mpcobj.Model.Plant = setmpcsignals(mpcobj.Model.Plant,'MV',1,'MO',[1,2]);
mpcverbosity on;

%% Specify scale factors on MV and OV
mpcobj.ManipulatedVariables.ScaleFactor = P_mpc_su;
mpcobj.OutputVariables(1).ScaleFactor = P_mpc_sx1;
mpcobj.OutputVariables(2).ScaleFactor = P_mpc_sx2;
   
%% Specify initial conditions for MV and OV
mpcobj.Model.Nominal.U = P_mpc_u0; 
mpcobj.Model.Nominal.Y = [P_mpc_x10 P_mpc_x20]; 

%% Specify MPC constraints on MV
mpcobj.ManipulatedVariables.Min = P_mpc_umin; 
mpcobj.ManipulatedVariables.Max = P_mpc_umax; 

%% Specify constraint on MO(1) = vr to not be negative
% mpcobj.OutputVariables(1).Min = 0; % Minimal car speed [m/s]
% mpcobj.OutputVariables(1).MinECR = 0.2; % Constraint violation factor 

%% Specify MPC weights
mpcobj.Weights.ManipulatedVariables = P_mpc_R;
mpcobj.Weights.ManipulatedVariablesRate = P_mpc_dR;
mpcobj.Weights.OutputVariables = [P_mpc_Q1 P_mpc_Q2];

%% MPC Optimization options
% mpcobj.Optimizer.UseSuboptimalSolution = 1;
% mpcobj.Optimizer.ActiveSetOptions.MaxIterations = 3;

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