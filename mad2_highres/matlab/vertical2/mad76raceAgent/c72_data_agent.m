%%
%% Mini-Auto-Drive MAD76
%%
%% Parameters p71 for lateral control agent
%%
%% Copyright (C) 2024, Frank Traenkle and Mattis Ritter
%%
%% frank.traenkle@hs-heilbronn.de, Hochschule Heilbronn, Germany
%% mritter@stud.hs-heilbronn.de, Hochschule Heilbronn, Germany
%%

%% Longitudinal controlquit
c71_data;

%% Obs grid config
P_grid_ds = single(0.012); % sampling step size of grid [ m ]
P_grid_lookahead = 21 * P_grid_ds; % lookahead of grid [ m ]
P_grid_window = single([[ -4*P_grid_ds, P_grid_lookahead ] ; [ -9*P_grid_ds, 9*P_grid_ds ] ]); % sampling window relative to rear axle center [ m ]
P_grid_safetymargin = single(1.5e-3); % [ m ]
P_grid_sizeQ = Mbc.ObsGrid.getGridSize(P_grid_window, P_grid_ds);
P_grid_size = P_grid_sizeQ(1)*P_grid_sizeQ(2);

%% Reference speed
P_cw_v = 0.5;

%% RL Agent
P_c_train = false;
P_c_deploy = false;
P_grid_display = false;
P_car_display = true;
P_enable_enemy = false;

%% Reward weights
P_c_ccrash = -20;
P_c_cwxd = single(1);
P_c_csteer = single(0);

%% Action space
P_pedals_max = 0.25;
P_pedals_min = -0.05;
P_pedals_rate_max = (P_pedals_max - P_pedals_min) / 2 / P_dt;
P_pedals_rate_min = -P_pedals_rate_max;
P_steering_max = 1.1;
P_steering_min = -P_steering_max;
P_steering_rate_max = (P_steering_max - P_steering_min) / 5 / P_dt;
P_steering_rate_min = -P_steering_rate_max;

%% Other parameters
P_car_cnt = 4;
P_v_car1 = 0;
P_lane_car1 = 0;
P_v_car2 = 0;
P_lane_car2 = 0;
P_v_car3 = 0;
P_lane_car3 = 0;
P_c_deploy = false;

sac_path1 = load('sac_path1.mat').sac_path;
sac_path1 = convert2simulink(sac_path1, true);
sac_path2 = load('sac_path2.mat').sac_path;
sac_path2 = convert2simulink(sac_path2, true);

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
data.dx = single(path.dx);
end
