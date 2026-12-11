%%
%% Analyze MAD76 speed measurements
%%

clearvars;

%% parameters
P_dt = 25e-3; % sampling time [ s ]

%% read in ROS2 data
% Car 0.0 (home orange)
dat = readtable('idspeed_00.csv');
dat = dat(dat.Var2 >= 0.0 & dat.Var2 <= 110.0, :);
% k=3.4317 T=0.12182 Tt=0.1
% k=[5.0457, 1.9713, -82.1110] T=0.117 ubias=-0.0013 umin=0.0439

% Car 1.0 (home yellow)
% dat = readtable('idspeed_10.csv');
% dat = dat(dat.Var2 >= 0.0 & dat.Var2 <= 130.0, :);
% k=3.4317 T=0.12182 Tt=0.1
% k=[4.1476    0.6845  -50.3300] T=0.129 ubias=0.0025 umin=0.0458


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

%% measurement data
t = dat.Var2; % time [ s ]
u = dat.Var3; % remote control signal input for motor [ -1...1 ]
v = dat.Var4; % speed [ m/s ]
s1 = dat.Var5; % x coordinate [ m ]

difft = diff(t);
disp([ 'min(dt)=' num2str(min(difft)) ' max(dt)=' num2str(max(difft))]);

%% plot measurement
figure(1); clf;
subplot(2, 1, 1);
plot(t, u, t, v); legend('u', 'v'); grid on;
subplot(2, 1, 2);
plot(t, u, t, s1); legend('u', 's1'); grid on;

%% deadzone compensation
%u = (u > ubias(1)) .* (u - ubias(1)) + (u < ubias(2)) .* (u - ubias(2));

%% delay compensation
d = 5; % constant delay Tt = 100ms
u = u(1:(end-d)); % u must have same size as v
v = v((1+d):end); % shift speed to left by Tt

%% identify model
z = iddata(v, u, P_dt);
sys = idnlgrey('idspeed_nl_model', [ 1 1 1 ], [ 3; 1; 1; 0.1; 0; 0 ], [], 0);  % create model

%% estimate parameters
optEst = nlgreyestOptions('Display','on');
sys_est = nlgreyest(z, sys, optEst);

%% display results
present(sys_est);

%% poly coeffs of u
k = [ fliplr([sys_est.Parameters(1:3).Value]) , 0 ];
%% u bias
ubias = sys_est.Parameters(5).Value;
%% u deadzone
umin = sys_est.Parameters(6).Value;

%% plot u characteristics
u = linspace(-0.3, 0.3, 100);
udeadzone = u;% - ubias;
udeadzone = (udeadzone > umin) .* (udeadzone - umin) + (udeadzone < -umin) .* (udeadzone + umin);
vsat = polyval(k, udeadzone); % resulting steady speed
figure(2); clf; plot(u, vsat, u, udeadzone); xlabel('u'); grid on;

%% calculate saturation limits
kder = polyder(k);
udeadsat = roots(kder);
usat = udeadsat + sign(udeadsat) * umin + ubias;
vsat = polyval(k, udeadsat);
hold on;
plot(usat, udeadsat, 'rx', usat, vsat, 'bx');
legend('vsat/m/s', 'udeadzone', ...
    [num2str(usat(1)) ',' num2str(usat(2)) ], ...
    [num2str(vsat(1)) ',' num2str(vsat(2)) ]);
