%%
%% Identify MAD76 steering
%%

clearvars;

%% parameters
P_dt = 25e-3; % sampling time [ s ]

%% read in ROS2 data
% Car 0.0 (home orange)
dat = readtable('idlateral.csv');
dat = dat(dat.Var2 >= 0.0 & dat.Var2 <= 110.0, :);

%% measurement data
t = dat.Var1; % time [ s ]
s1 = dat.Var2; % s1 pos [ m ]
s2 = dat.Var3; % s2 pos [ m ]
psi = dat.Var4; % yaw angle [ rad ]
u = dat.Var5; % steering signal [ 1 ]

difft = diff(t);
disp([ 'min(dt)=' num2str(min(difft)) ' max(dt)=' num2str(max(difft))]);

%% plot measurement
figure(1); clf;
subplot(2, 1, 1);
plot(t, u, t, psi); legend('u', 'psi'); grid on;
subplot(2, 1, 2);
plot(s1, s2); grid on;

%% delay compensation
d = 4; % constant delay Tt = 100ms
u = u(1:(end-d)); % u must have same size as measurements
s1 = s1((1+d):end); % shift measurements to left by Tt
s2 = s2((1+d):end);
psi = psi((1+d):end);

%% identify model
z = iddata([ s1, s2, psi], u, P_dt);
sys = idnlgrey('idlateral_nl_model', [ 3, 1, 4 ], [ 0.1; 1; 0.1 ], [ s1(1); s2(1); psi(1); 0 ], 0);  % create model

%% estimate parameters
optEst = nlgreyestOptions('Display','on');
sys_est = nlgreyest(z, sys, optEst);

%% display results
present(sys_est);

%% speed
v = sys_est.Parameters(1);
%% poly coeffs of u
k = [ fliplr([sys_est.Parameters(2).Value]) , 0 ];
%% u bias
T = sys_est.Parameters(3);

%% plot u characteristics
uplot = linspace(-1, 1, 100);
delta = rad2deg(polyval(k, uplot)); % resulting steering angle
figure(2); clf; plot(uplot, delta); xlabel('u'); ylabel('delta / deg'); grid on;

% %% calculate saturation limits
% kder = polyder(k);
% udeadsat = roots(kder);
% usat = udeadsat + sign(udeadsat) * umin + ubias;
% vsat = polyval(k, udeadsat);
% hold on;
% plot(usat, udeadsat, 'rx', usat, vsat, 'bx');
% legend('vsat/m/s', 'udeadzone', ...
%     [num2str(usat(1)) ',' num2str(usat(2)) ], ...
%     [num2str(vsat(1)) ',' num2str(vsat(2)) ]);
