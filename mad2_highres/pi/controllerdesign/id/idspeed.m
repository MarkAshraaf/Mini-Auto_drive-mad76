%%
%% Identifiy nonlinear MAD76 speed dynamics
%%

clearvars;

%% parameters
P_dt = 25e-3; % sampling time [ s ]

%% read in ROS2 data
dat = readtable('idspeed_00.csv');
dat = dat(dat.Var2 >= 0.0 & dat.Var2 <= 110.0, :);
ubias = [ 0.04 -0.035 ]; % bias input
%Carid 0: k=3.4317 T=0.12182 Tt=0.1

% dat = readtable('idspeed_fast.csv');
% dat = dat(dat.Var2 >= 0.0 & dat.Var2 <= 80.0, :);
% ubias = [ 0.02 -0.02 ]; % bias input

% dat = readtable('idspeed_other_rc.csv');
% dat = dat(dat.Var2 >= 45.0 & dat.Var2 <= 160.0, :);
% ubias = 0.05; % bias input
% k=1.7483 T=0.11683 Tt=0.1

% dat = readtable('idspeed_trim.csv');
% dat = dat(dat.Var2 >= 0.0 & dat.Var2 <= 65.0, :);
% ubias = 0.01;
% % k=1.1872 T=0.12091 Tt=0.1

t = dat.Var2;
u = dat.Var3;
v = dat.Var4;
s1 = dat.Var5;

difft = diff(t);
disp([ 'min(dt)=' num2str(min(difft)) ' max(dt)=' num2str(max(difft))]);

%% plot measurement
figure(1); clf;
subplot(2, 1, 1);
plot(t, u, t, v); legend('u', 'x'); grid on;
subplot(2, 1, 2);
plot(t, u, t, s1); legend('u', 's1'); grid on;

%% identify model
u = (u > ubias(1)) .* (u - ubias(1)) + (u < ubias(2)) .* (u - ubias(2));
P_d = iddata(v, u, P_dt);
G = tfest(P_d, 1, 0, NaN);
G
disp([ 'k=' num2str(dcgain(G)) ' T=' num2str(1/G.Denominator(2)) ' Tt=' num2str(G.IODelay) ]);

%% analyze model
figure(2);
compare(P_d, G);
grid on;