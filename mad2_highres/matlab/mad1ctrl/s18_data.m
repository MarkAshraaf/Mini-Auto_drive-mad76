%%
%% Mini-Auto-Drive
%%
%% Overall Data
%%
%% Copyright (C) 2017, 2018, H. Mekiedjie, N. Heining, Frank Traenkle
%%
%% frank.traenkle@hs-heilbronn.de, Hochschule Heilbronn, Germany
%%

%% Clear workspace
clear all;

%% Global Variables
global P_dt P_sim_dt P_display_dt P_p_delta_max;

%% Solver Settings
P_dt = 20e-3; % Sample time of simulation
P_sim_dt = 2e-3; % Sample time of simulation
P_display_dt = 40e-3; % Sample time of display

%% Car Dynamics Data
p_mad_car;

%% Driving Software Data
d11_data;

%% Reference Speed
P_cw_vmin = 0.2; % min. speed pulse [ m/s ]
P_cw_vmax = 1.5; % max. speed pulse [ m/s ]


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

%% discretize and display track
track = mbc_track_display(track, 0.1, [ 0 a1total 0 a2total ]);
path = track.center;

%% Workspace variables for reference track generation in Simulink
% P_w_points = path.points(:,1:end-1);
% P_w_ppbreaks = path.pp.breaks;
% P_w_ppcoefs = path.pp.coefs;
% P_w_ppdcoefs = path.ppd.coefs;
% P_w_ppddcoefs = path.ppdd.coefs;

%% Workspace variables for reference track generation in Simulink
P_w_breakslen = uint32(length(path.points));
P_w_points = zeros(SPLINE.Elements(2).Dimensions); 
P_w_points(:,1:length(path.points)) = path.points;
P_w_coefs = zeros(SPLINE.Elements(3).Dimensions);
P_w_coefs(1:length(path.pp.coefs),:) = path.pp.coefs;
P_w_segments = uint32(zeros(SPLINE.Elements(4).Dimensions)); 

%% Init car display (carid 0)
mbc_car_display(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
%% Init car display (carid 1)
mbc_car_display(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1);

%% auxiliary function to create clothoid-based corner curve
function track = create_corner_curve(track, width, a)
track = mbc_clothoid_create(track, a, pi / 4, width, 0);
track = mbc_clothoid_create(track, a, pi / 4, width, 1);
end