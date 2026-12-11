%%
%% Mini-Auto-Drive
%%
%% Extended Kalman-Filter e5 data
%%
%% Copyright (C) 2019, Frank Traenkle
%%
%% frank.traenkle@hs-heilbronn.de, Hochschule Heilbronn, Germany
%%


%% initial conditions and parameters
P_e_n = 6 + 4;
P_e_x0 = zeros(P_e_n, 1);
P_e_x0(3) = pi;
P_e_P0 = eye(P_e_n, P_e_n);
P_e_param = P_dt;
P_e_v_z = [0; 0];
P_e_r_z = [0; 0];

%% stochastic input noise
adot_std = 10; % standard deviation of da(t)/dt [ m/s^3 ]
kappadot_std = 10; % standard deviation of dkappa(t)/dt [ 1/(m*s) ]
P_e_Qz = diag([ adot_std^2 , kappadot_std^2 ]);

%% output noise
s1_std = 3e-3; % standard deviation of s1 [ m ]
s2_std = s1_std; % standard deviation of s2 [ m ]
psi_std = deg2rad(1); % standard deviation of psi [ rad ]
P_e_R =  diag([ s1_std^2 , s2_std^2 ]); % ,  psi_std^2]);
P_e_sigma_z = [ s1_std^2 , s2_std^2 ]; 

%% enable closed loop testing 
P_p_ekf_ena_closedloop = true; 
