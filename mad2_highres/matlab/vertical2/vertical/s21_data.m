%%
%% Mini-Auto-Drive
%%
%% System Parameters s01 for vertical architecture
%%
%% Copyright (C) 2017-2024, Frank Traenkle
%%
%% frank.traenkle@hs-heilbronn.de, Hochschule Heilbronn, Germany
%%

%% Add Path MODBAS CAR MATLAB Lib
addpath('../mbc');

%% Clear Workspace
clear all;

%% Solver Settings
P_dt = 22e-3; % Sample time of controller and planner
P_display_dt = 44e-3; % Sample time of display
P_task_dt = 2000e-6; % Task sampling time (required for time simulation)
P_sim_dt = P_task_dt; %P_task_dt; % Sampling time of simulation
P_gate_dt = 1e-3; % Sampling time of safety mechanism
 
%% Simulink Model Data Files
i01_data;
d01_data;
%c01_data;
c11_data;
%c21_data;

%% Simulink data for tracks
P_tracks = [];
t02_race;
tracks(1) = struct('track', track, 'a1', a1total, 'a2', a2total, 'width', P_width);
P_tracks = add_tracks(P_tracks, P_width, track);
t03_oval_race;
tracks(2) = struct('track', track, 'a1', a1total, 'a2', a2total, 'width', P_width);
P_tracks = add_tracks(P_tracks, P_width, track);
t03_race_train1;
tracks(3) = struct('track', track, 'a1', a1total, 'a2', a2total, 'width', P_width);
P_tracks = add_tracks(P_tracks, P_width, track);
t03_race_train2;
tracks(4) = struct('track', track, 'a1', a1total, 'a2', a2total, 'width', P_width);
P_tracks = add_tracks(P_tracks, P_width, track);
t03_race_train3;
tracks(5) = struct('track', track, 'a1', a1total, 'a2', a2total, 'width', P_width);
P_tracks = add_tracks(P_tracks, P_width, track);
t03_race_train4;
tracks(6) = struct('track', track, 'a1', a1total, 'a2', a2total, 'width', P_width);
P_tracks = add_tracks(P_tracks, P_width, track);

function tracks = add_tracks(tracks, width, track)
converted_track.size = single(track.size);
converted_track.width = single(width);
converted_track.right = convert2simulink(track.right, track.periodic);
converted_track.left = convert2simulink(track.left, track.periodic);
converted_track.center = convert2simulink(track.center, track.periodic);
converted_track.lanes = [ ...
    convert2simulink(track.lanes(1), track.periodic), ...
    convert2simulink(track.lanes(2), track.periodic) ...
    ];
if isempty(tracks)
    tracks = converted_track;
else
    tracks(end+1) = converted_track;
end
end



%path = track.lanes(1);

%% Savitzky-Golay Filter
P_vfilter = single([0.0 0.0 0.0 0.0 0.0 0.0 0.0 ; ...
                    1.0 -1.0 0.0 0.0 0.0 0.0 0.0 ; ...
                    0.5 0.0 -0.5 0.0 0.0 0.0 0.0 ; ...
                    1.0500   -0.6500   -0.8500    0.450 0.0 0.0 0.0 ; ...
                    0.771428571428572  -0.185714285714286  -0.571428571428573  -0.385714285714287   0.371428571428572 0.0 0.0 ; ...
                    0.589285714285715  -0.003571428571429  -0.328571428571429  -0.385714285714287  -0.175000000000000   0.303571428571430 0.0  ; ...
                    %0.464285714285714   0.071428571428572  -0.178571428571428  -0.285714285714285  -0.250000000000000  -0.071428571428571 0.25 ...
                    1.019841269841301  -0.48412698412700  -0.734126984127009  -0.285714285714292   0.305555555555571 0.484126984127005  -0.305555555555571
                    ] / P_dt);
% fliplr(sgsdf(-6:0, 3, 1, 0)) % last row

%% Init car display (carid 0)
%mbc_car_display(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
% Init car display (carid 1)
%mbc_car_display(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1);
% Init car display (carid 2)
%mbc_car_display(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2);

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