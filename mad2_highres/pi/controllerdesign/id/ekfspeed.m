%%
%% Analyze MAD76 speed measurements
%%

clearvars;

%% parameters
P_dt = 25e-3; % sampling time [ s ]

%% read in ROS2 data
d = readtable('carobs_0_3.csv');

t = d.Var27 + d.Var28 * 1e-9;
t = t - t(1);
s = [ d.Var43 , d.Var44 ];
v = d.Var47;
pedals = d.Var57;
delta = d.Var58;

dt = diff(t);
disp([ 'min(dt)=' num2str(min(dt)) ' max(dt)=' num2str(max(dt))]);

figure(1); histogram(dt); grid on;

figure(2); plot(s(:,1), s(:,2), 'x'); grid on;

% unfiltered derivative
ds = [ 0 , 0 ; diff(s) ];
dsv = sqrt(ds(:,1).^2 + ds(:,2).^2) / P_dt;

figure(3); plot(t, ds(:,1), t, ds(:,2)); grid on; legend('ds'); 

figure(4); 
subplot(3, 1, 1);
plot(t, v, t, dsv); grid on; legend('v', 'dsv');
subplot(3, 1, 2);
plot(t, pedals); grid on; legend('u');
subplot(3, 1, 3);
plot(t, delta); grid on; legend('delta');


