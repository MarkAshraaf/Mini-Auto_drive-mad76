%%
%% Mini-Auto-Drive
%%
%% Parameters p11 for lateral control agent
%%
%% Copyright (C) 2024, Frank Traenkle
%%
%% frank.traenkle@hs-heilbronn.de, Hochschule Heilbronn, Germany
%%

%% Longitudinal controlquit
c01_data;

%% Obs grid config
P_grid_ds = single(0.05); % sampling step size of grid [m]
P_grid_window = single([[ -0.1, 0.9 ] ; [ -0.375, 0.375 ] ]);
P_grid_safetymargin = single(10e-3); % [ m ]
P_grid_sizeQ = Mbc.ObsGrid.getGridSize(P_grid_window, P_grid_ds);
P_grid_size = P_grid_sizeQ(1)*P_grid_sizeQ(2);

%% Reference speed
P_cw_v = 0.5;

%% RL Agent
P_c_train = false;
P_c_deploy = false;
P_grid_display = false;
P_car_display = true;
