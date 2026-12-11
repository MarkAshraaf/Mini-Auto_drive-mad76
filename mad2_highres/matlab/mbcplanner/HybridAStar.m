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
P_dt = 22e-3; % Sample time of controller
P_sim_dt = 2e-3; % sample time of simulation
P_display_dt = 40e-3; % Sample time of display

%% Speed Controller
Tm = 1000e-3; % [ s ]
phir = 65 * pi/180;
wd = pi / Tm;
P_cv_Ti = tan(-pi/2 + atan(wd*P_p_T) + wd*P_p_Tt + phir) / wd;
P_cv_kr = P_cv_Ti*wd/P_p_k * sqrt((1 + (wd*P_p_T)^2) / (1 + (wd*P_cv_Ti)^2));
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

%% Savitzy-Golay Filter
sgpoints = -6:0;
sgorder = 2;
P_vfilter = fliplr(sgsdf(sgpoints, sgorder, 1, 0, 0)) / P_dt; % 7th order

%Init States
P_vfilter1 = [0.0 0.0 0.0 0.0 0.0 0.0 0.0] / P_dt ;         
P_vfilter2 = [1.0 -1.0 0.0 0.0 0.0 0.0 0.0] / P_dt;         
P_vfilter3 = [0.5 0.0 -0.5 0.0 0.0 0.0 0.0] / P_dt;
P_vfilter4 = [1.0500   -0.6500   -0.8500    0.450 0.0 0.0 0.0] / P_dt;
P_vfilter5 = [0.771428571428572  -0.185714285714286  -0.571428571428573  -0.385714285714287   0.371428571428572 0.0 0.0] / P_dt;
P_vfilter6 = [0.589285714285715  -0.003571428571429  -0.328571428571429  -0.385714285714287  -0.175000000000000   0.303571428571430 0.0] / P_dt;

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
P_track.size = track.size;
P_track.width = width;
P_track.right = convert2simulink(track.right, track.periodic);
P_track.left = convert2simulink(track.left, track.periodic);
P_track.center = convert2simulink(track.center, track.periodic);

%% Workspace variables for reference track generation in Simulink
P_w_breakslen = uint32(length(path.points));
P_w_points = zeros(SPLINE.Elements(2).Dimensions); 
P_w_points(:,1:length(path.points)) = path.points;
P_w_coefs = zeros(SPLINE.Elements(3).Dimensions);
P_w_coefs(1:length(path.pp.coefs),:) = path.pp.coefs;
P_w_segments = uint32(zeros(SPLINE.Elements(4).Dimensions));

%% Init car display (carid 0)
mbc_car_display(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
% Init car display (carid 1)
mbc_car_display(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1);
% Init car display (carid 2)
mbc_car_display(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2);

%% Obstacles
% track = mbc_obstacle_create(track, 1.5, 0.5 * width, P_p_c_2, P_p_c_1);
% track = mbc_obstacle_create(track, 2, 0, P_p_c_2, P_p_c_1);
%% Occupancy grid bus & setup

% see Grid.hpp implementation
P_og_resolution = 0.02; % [m/cell]

grid_width = 3/P_og_resolution;
grid_height = 2/P_og_resolution;

clear elems;
elems(1) = Simulink.BusElement;
elems(1).Name = 'resolution';
elems(2) = Simulink.BusElement;
elems(2).Name = 'grid';
elems(2).Dimensions = [ grid_height  grid_width];
elems(2).DataType = 'boolean';
OCCUPANCYGRID = Simulink.Bus;
OCCUPANCYGRID.Elements = elems;

occupancy_grid = zeros(grid_height, grid_width);
occmap = binaryOccupancyMap(occupancy_grid, 1/P_og_resolution);

% get the left and right parts of the track and create occupancy map
x_end = track.center.points(1, end);
x = 0:0.01:x_end;
sr = mbc_ppval(track.right.pp, x);
sl = mbc_ppval(track.left.pp, x);

% set obstacle
setOccupancy(occmap, [sr(1, :)' sr(2, :)'], ones(length(sr(1, :)), 1));
setOccupancy(occmap, [sl(1, :)' sl(2, :)'], ones(length(sr(1, :)), 1));
% setOccupancy(occmap, [1.8 0.25], 1);
% setOccupancy(occmap, [1.8 0.24], 1);
% y_start = 1.5;
% setOccupancy(occmap, [1.5 y_start+0.20], 1);
% setOccupancy(occmap, [1.5 y_start+0.15], 1);
% setOccupancy(occmap, [1.5 y_start+0.10], 1);
%setOccupancy(occmap, [1.5 y_start+0.05], 1);
%setOccupancy(occmap, [1.5 y_start], 1);
inflate(occmap, 0.03);

show(occmap)

P_og_grid = getOccupancy(occmap);

%% hybrid A* algorithm
% get track data for calculation of the goal
% center
% % case: test
grid_test= Grid(P_og_grid,P_track,1.2,0.3,0.8,-pi/2);
% arguments: Grid(occu,track,xFore,s1Start,s2Start,psiStart)
tHybrid2 = OptimAStar(grid_test,5,5000);
% input: grid, setKeyType, setValueType
tHybrid2.plan();
assert(tHybrid2.pathFound,'path not found');
[n_points,tS]= getPath(tHybrid2);
plot(tS(1:n_points,1),tS(1:n_points,2),'bx-');
plot([tHybrid2.grid.slGoal(1) tHybrid2.grid.srGoal(1)],...
    [tHybrid2.grid.slGoal(2) tHybrid2.grid.srGoal(2)],'bx-');


% % case: start point at bottom right
% grid_test= Grid(P_og_grid,P_track,1,2,0.22,pi/4);
% % arguments: Grid(occu,track,xFore,s1Start,s2Start,psiStart)
% tHybrid2 = OptimAStar(grid_test,5,5000);
% % input: grid, setKeyType, setValueType
% tHybrid2.plan();
% assert(tHybrid2.pathFound,'path not found');
% [n_points,tS]= getPath(tHybrid2);
% plot(tS(1:n_points,1),tS(1:n_points,2),'bx-');
% plot([tHybrid2.grid.slGoal(1) tHybrid2.grid.srGoal(1)],...
%     [tHybrid2.grid.slGoal(2) tHybrid2.grid.srGoal(2)],'bx-');
% 
% % case: start point at up right
% grid_test= Grid(P_og_grid,P_track, 1,2.5,1.26,3*pi/4);
% tHybrid2 = OptimAStar(grid_test,5,5000);
% % input: grid, setKeyType, setValueType
% tHybrid2.plan();
% assert(tHybrid2.pathFound,'path not found');
% [n_points,tS]= getPath(tHybrid2);
% plot(tS(1:n_points,1),tS(1:n_points,2),'bx-');
% plot([tHybrid2.grid.slGoal(1) tHybrid2.grid.srGoal(1)],...
%     [tHybrid2.grid.slGoal(2) tHybrid2.grid.srGoal(2)],'bx-');
% 
% % case: start point at up left
% 
% grid_test= Grid(P_og_grid,P_track,1.05,1,1.6,-pi);
% tHybrid2 = OptimAStar(grid_test,5,5000);
% % input: grid, setKeyType, setValueType
% tHybrid2.plan();
% assert(tHybrid2.pathFound,'path not found');
% [n_points,tS]= getPath(tHybrid2);
% plot(tS(1:n_points,1),tS(1:n_points,2),'bx-');
% plot([tHybrid2.grid.slGoal(1) tHybrid2.grid.srGoal(1)],...
%     [tHybrid2.grid.slGoal(2) tHybrid2.grid.srGoal(2)],'bx-');
% 
% % case: start point at bottom left
% grid_test= Grid(P_og_grid,P_track, 1.05,0.4,0.6,-pi/2);
% tHybrid2 = OptimAStar(grid_test,5,5000);
% % input: grid, setKeyType, setValueType
% tHybrid2.plan();
% assert(tHybrid2.pathFound,'path not found');
% [n_points,tS]= getPath(tHybrid2);
% plot(tS(1:n_points,1),tS(1:n_points,2),'bx-');
% plot([tHybrid2.grid.slGoal(1) tHybrid2.grid.srGoal(1)],...
%     [tHybrid2.grid.slGoal(2) tHybrid2.grid.srGoal(2)],'bx-');
% 
% % case: compare with bottom right 
% grid_test= Grid(P_og_grid,P_track, 0.99,2,0.22,pi/4);
% tHybrid2 = OptimAStar(grid_test,5,5000);
% % input: grid, setKeyType, setValueType
% tHybrid2.plan();
% assert(tHybrid2.pathFound,'path not found');
% [n_points,tS]= getPath(tHybrid2);
% plot(tS(1:n_points,1),tS(1:n_points,2),'bx-');
% plot([tHybrid2.grid.slGoal(1) tHybrid2.grid.srGoal(1)],...
%     [tHybrid2.grid.slGoal(2) tHybrid2.grid.srGoal(2)],'bx-');

%% Debug section
% 'set' in OptimAStar should be as "public"
% 
% 
% for OptimAStar4, to be finished
% isClosed = false;
% valuesSet = tHybrid2.container.nodes;
% for iii = 1:length(valuesSet)
%     isClosed = valuesSet(iii).isClosed;
%     if (~isClosed)
%         %open list in green
%         plot(valuesSet(iii).s(1),valuesSet(iii).s(2),'go-');
%     else
%         plot(valuesSet(iii).s(1),valuesSet(iii).s(2),'rx-')
%     end
%     
% end


% isClosed = false;
% valuesSet = tHybrid2.container.nodes;
% for iii = 1:length(valuesSet)
%     isClosed = valuesSet(iii).isClosed;
%     if (~isClosed)
%         %open list in green
%         plot(valuesSet(iii).s(1),valuesSet(iii).s(2),'go-');
%     else
%         plot(valuesSet(iii).s(1),valuesSet(iii).s(2),'rx-')
%     end
%     
% end
% 
% isClosed = false;
% valuesSet = tHybrid2.set.values;
% for iii = 1:length(tHybrid2.set)
%     isClosed = valuesSet{iii}.isClosed;
%     if (~isClosed)
%         %open list in green
%         plot(valuesSet{iii}.s(1),valuesSet{iii}.s(2),'go-');
%     else
%         plot(valuesSet{iii}.s(1),valuesSet{iii}.s(2),'rx-')
%     end
%     
% end
% % 
% % 
% temp1 = values(obj.set);
% len = length(temp1);
% nodekey = [];
% prev = [];
% isclosed = [];
% s1Raw = [];
% s2Raw = [];
% s1 = [];
% s2 = [];
% fValue = [];
% gValue = [];
% hValue = [];
% nodeMatrix = [];
%  
% for ct = 1:length(temp1)
%     nodekey = double([nodekey;temp1{ct}.key.hash()]);
%     prev  = [prev;temp1{ct}.prevKey];
%     isclosed  = [isclosed;temp1{ct}.isClosed];
%     s1Raw =  double([s1Raw;temp1{ct}.key.sRaw(1)]);
%     s2Raw =  double([s2Raw;temp1{ct}.key.sRaw(2)]);
%     s1 =  [s1;temp1{ct}.s(1)];
%     s2 =  [s2;temp1{ct}.s(2)];
%     fValue  = [fValue; temp1{ct}.getAStarF()];
%     gValue  = [gValue; temp1{ct}.getAStarG()];
%     hValue = [hValue; temp1{ct}.getAStarH()];
% end
%  
% nodeMatrix = [nodekey isclosed s1Raw s2Raw s1 s2 fValue gValue hValue];
% 
% 
% 
% prevkey = [];
% for cter = 1:len-1
%     prevkey = double([prevkey;prev(cter,1).hash()]);
% end

% 
%% Local Planner variables
% planner configuration
% P_planner_config = struct('long_min', 1.5, 'long_max', 2, 'long_step', 0.1, ...
%     'lat_min', -P_width/2, 'lat_max', P_width/2, 'lat_step', 0.05, ...
%     'time_min', 1.0, 'time_max', 2.0, 'time_step', 0.1, ...
%     'DeviationOffset', -0.01, 'MaxAcceleration', 3.5, 'TimeResolution', 0.03, ...
%     'NumSegments', 2, 'MaxCurvature', tan(P_p_delta_max)/P_p_l);
% % Init car display
% mbc_car_display(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);

%% auxiliary function to create clothoid-based corner curve
function track = create_corner_curve(track, width, a, turn)
track = mbc_clothoid_create(track, a, turn * pi / 4, width, 0);
track = mbc_clothoid_create(track, a, turn * pi / 4, width, 1);
end

%% auxiliary function to create clothoid-based corner curve
function data = convert2simulink(path, periodic)
global SPLINE;
data.breakslen = uint32(length(path.points));
data.points = zeros(SPLINE.Elements(2).Dimensions); 
data.points(:,1:length(path.points)) = path.points;
data.coefs = zeros(SPLINE.Elements(3).Dimensions);
data.coefs(1:length(path.pp.coefs),:) = path.pp.coefs;
data.segments = uint32(zeros(SPLINE.Elements(4).Dimensions));
data.periodic = periodic;
% new added
data.breaks = zeros(1,length(path.points));
data.breaks(1,:)= path.points(1,:);
end
