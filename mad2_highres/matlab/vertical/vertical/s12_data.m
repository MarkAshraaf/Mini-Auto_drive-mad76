%%
%% Mini-Auto-Drive
%%
%% System Parameters s01 for vertical architecture
%%
%% Copyright (C) 2017-2022, Frank Traenkle
%%
%% frank.traenkle@hs-heilbronn.de, Hochschule Heilbronn, Germany
%%

%% Add Path MODBAS CAR MATLAB Lib
addpath('../mbc');

%% Clear Workspace

if exist('mot','var')
    clearvars -except mot P_p_colour0 P_p_colour1 k P_car_cnt;
else 
    clear all;
    mot = 0;
end

%% Global Variables
%global P_dt P_display_dt;

%% Solver Settings
P_dt = 22e-3; % Sample time of controller
P_display_dt = 44e-3; % Sample time of display
P_task_dt = 100e-6; % sampling time of planner and simulation (required for time simulation)
P_sim_dt = P_task_dt; % sample time of simulation

%% Simulink Model Data Files
i12_data;
d12_data;
c01_data;
p01_data;
sup01_data;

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

path = track.lanes(1);

%% Workspace variables for reference track generation in Simulink
P_w_breakslen = uint32(length(path.points));
P_w_points = zeros(SPLINE.Elements(2).Dimensions); 
%P_w_points(:,1:length(path.points)) = path.points;
P_w_points(:,1:64) = path.points;
P_w_coefs = zeros(SPLINE.Elements(3).Dimensions);
P_w_coefs(1:length(path.pp.coefs),:) = path.pp.coefs;
P_w_segments = uint32(zeros(SPLINE.Elements(4).Dimensions));

%% Init car display (carid 0)
mbc_car_display(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
% Init car display (carid 1)
mbc_car_display(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1);
% Init car display (carid 2)
mbc_car_display(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2);


%% data for runtime simulation
%P_runtime_frenet = load('timediff_cpu0_mad3.mat');
P_runtime_poly = load('timediff_polyPlanner_mad3.mat');
P_commtime = load('timediff_comm_mad3.mat');

P_runtime_data = P_runtime_poly.timediff_planner(1:920); % P_runtime_frenet.timediff; %
P_commtime_data = P_commtime.timediff_comm(1:920);

%% particle filter
particle_Filter_data;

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