%%
%% Mini-Auto-Drive
%%
%% Extended Kalman-Filter e6 data
%%
%% Copyright (C) 2019-2021, Frank Traenkle
%%
%% frank.traenkle@hs-heilbronn.de, Hochschule Heilbronn, Germany
%%

%% initial conditions and parameters
P_e_n = 5;
P_e_x0 = zeros(P_e_n, 1);
P_e_P0 = eye(P_e_n, P_e_n);
P_e_param = [ P_dt, 1, P_p_T, P_p_delta_max / P_p_deltan_max, P_p_l ];

%% stochastic input noise
un_std = 0.01;
deltan_std = 0.01;
P_e_Qu = diag([ un_std^2 , deltan_std^2 ]);

%% output noise
s1_std = 0.1e-3; % standard deviation of s1 [ m ]
s2_std = s1_std; % standard deviation of s2 [ m ]
psi_std = deg2rad(1); % standard deviation of psi [ rad ]
P_e_R =  diag([ s1_std^2 , s2_std^2 , psi_std^2]);