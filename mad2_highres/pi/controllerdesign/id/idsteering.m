%%
%% Identify MAD76 steering dynamics
%%

clearvars;

%% parameters
P_dt = 25e-3; % sampling time [ s ]
P_p_l = 32.5e-3; % wheel base [ m ]
P_p_delta = 22.0; % 19.5; % max steering angle [ ° ]

%% read in ROS2 data
dat = readtable('idlateral.csv');

t = dat.Var1;
s1 = dat.Var2;
s2 = dat.Var3;
psi = dat.Var4;
delta = dat.Var5;

difft = diff(t);
disp([ 'min(dt)=' num2str(min(difft)) ' max(dt)=' num2str(max(difft))]);

%% plot measurement
figure(1); clf;
subplot(2, 1, 1);
plot(t, delta, t, psi); legend('delta', 'psi'); grid on;
subplot(2, 1, 2);
plot(t, delta, t, [ 0 ; diff(psi) / P_dt ] ); legend('delta', 'psidot'); grid on;

%% identify model
P_d = iddata(psi, delta, P_dt);
G = tfest(P_d, 1, 0, NaN);
G
disp([ 'plaus k = ' num2str(0.16 / P_p_l * tand(P_p_delta)) ]);


%% analyze model
figure(2);
compare(P_d, G);
grid on;