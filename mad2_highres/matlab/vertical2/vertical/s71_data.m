%%
%% Mini-Auto-Drive
%%
%% System Parameters s07 for vertical architecture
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
P_dt = 25e-3; % Sampling time of controller and planner
P_display_dt = 50e-3; % Sampling time of display
P_task_dt = 2500e-6; % Task sampling time (required for time simulation)
P_sim_dt = P_task_dt; % Sampling time of simulation
 
%% Simulink Model Data Files
i01_data;
d71_data;
c71_data;
e6_data;
%e8_data;
%c71_data_agent;
%t02_race;
t71_mad76_small;

%% Location
P_c_locate_problist = ones(P_car_cnt, 1, 'single'); % observer all cars
P_vfilter = single([ 0.0 0.0  ; 
                    1.0 -1.0 ...
                   ] / P_dt);
%% spline range for detection nearest point
P_c_spline_range = int32(10);

%% Simulink data for track
P_track.size = single(track.size);
P_track.right = convert2simulink(track.right, track.periodic);
P_track.left = convert2simulink(track.left, track.periodic);
P_track.center = convert2simulink(track.center, track.periodic);
P_track.lanes = [ ...
    convert2simulink(track.lanes(1), track.periodic), ...
    convert2simulink(track.lanes(2), track.periodic) ...
    ];
P_track.opt = convert2simulink(track.opt, track.periodic);

% s = [ 0.2; 0.2 ];
% srightpylons = mbc_spline_get_pylons(P_track.right.breakslen, P_track.right.points, s, 20);
% sleftpylons = mbc_spline_get_pylons(P_track.left.breakslen, P_track.left.points, s, 20);
% plot(s(1), s(2), 'rx');
% plot(srightpylons(1,:), srightpylons(2,:), 'cx');
% plot(sleftpylons(1,:), sleftpylons(2,:), 'cx');

%% Init car displays
for i=0:(P_car_cnt-1)
    x0 = evalin('base', [ 'P_p_xvec' num2str(i) ]);
    mbc_car_display(0, x0(2), x0(3), x0(4), 0, 0, 0, 0, 0, 0, 0, i);
end

%% auxiliary function to Simulink track data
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
end
