%%
%% Mini-Auto-Drive
%%
%% Extended Kalman-Filter e6 data
%%
%% Copyright (C) 2019-2021, Frank Traenkle
%%
%% frank.traenkle@hs-heilbronn.de, Hochschule Heilbronn, Germany
%%

%% e6_data.m
clearvars;

%% vehicle dynamics
d71_data;

P_dt = 25e-3; % sampling time 

%% initial conditions and parameters
P_e_n = 5;
P_e_x0 = single(zeros(P_e_n, 1));
P_e_P0 = single(eye(P_e_n, P_e_n));
P_e_param = single([ P_dt, P_p_k, P_p_T, P_p_delta_max / P_p_deltan_max, P_p_l ]);

%% stochastic input noise
un_std = 0.01;
deltan_std = 0.01;
P_e_Qz = diag([ un_std^2 , deltan_std^2 ]);

%% output noise
s1_std = 0.1e-3; % standard deviation of s1 [ m ]
s2_std = s1_std; % standard deviation of s2 [ m ]
psi_std = deg2rad(1); % standard deviation of psi [ rad ]
P_e_R =  diag([ s1_std^2 , s2_std^2 , psi_std^2]);

%% measurement data
% dat = readtable('idspeed_00.csv');
% t = (0:P_dt:((length(dat.Var3)-1) * P_dt))';
% u = [ t, dat.Var3 , zeros(length(dat.Var3), 1) ];
% z = [ t, dat.Var5, dat.Var6, dat.Var7 ];
% v = [ t, dat.Var4 ];

d = readtable('carobs_0_3.csv');
t = (0:P_dt:((length(d.Var47)-1) * P_dt))';
u = [ t, d.Var57, d.Var58 ];
z = [ t, d.Var43, d.Var44, d.Var45 ];
v = [ t, d.Var47 ];

%% PID-Simulation
T1 = P_dt;
s = tf('s');
G = s / (T1*s + 1);
Gz = c2d(G, P_dt, 'tustin');