%%
%% Identify MAD76 in high precision
%%

clearvars;

%% parameters
P_dt = 25e-3; % sampling time [ s ]
P_Tt = 100e-3; % action delay [ s ]
d = P_Tt / P_dt;

%% read in ROS2 data
dat = readtable('sim_00_nocurvefriction.csv');
%dat = dat(1:20000,:);

%% measurement data
un = dat.Var3;
deltan = dat.Var4;
s1 = dat.Var5;
s2 = dat.Var6;
psi = dat.Var7;

% difft = diff(t);
% disp([ 'min(dt)=' num2str(min(difft)) ' max(dt)=' num2str(max(difft))]);


%% compensate delay
s1 = s1((d+1):end);
s2 = s2((d+1):end);
psi = psi((d+1):end);
un = un(1:end-d);
deltan = deltan(1:end-d);

%% deadzone compensation
ubias = 0.04;
un = (un > ubias) .* (un - ubias) + (un < -ubias) .* (un + ubias);

%% time axis
t = 0:P_dt:((length(un)-1)*P_dt);

%% identify model
z = iddata([ s1, s2 ], [un, deltan], P_dt);
sys = idnlgrey('idlateral_nl_model', [ 2, 2, 4 ], [ 3.4; 10; deg2rad(22) ], [ 0; s1(1); s2(1); psi(1) ], 0);  % create model

%% estimate parameters
optEst = nlgreyestOptions('Display','on');
optEst.SearchMethod = 'lm';
%optOde = odeset(RelTol=1e-6, AbsTol=1e-8, MaxStep=P_dt, Vectorized="on");
%optEst.OdeOptions = optOde;
%optEst.GradientOptions.GradientType = 'Basic';
sys_est = nlgreyest(z, sys, optEst);

%% display results
present(sys_est);

