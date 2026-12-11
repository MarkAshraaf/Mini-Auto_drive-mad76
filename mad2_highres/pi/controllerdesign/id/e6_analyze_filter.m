%%
%% Mini-Auto-Drive
%%
%% Extended Kalman-Filter e6: high-pass filter measurement noise
%%
%% Copyright (C) 2019-2024, Frank Traenkle
%%
%% frank.traenkle@hs-heilbronn.de, Hochschule Heilbronn, Germany
%%

%% e6_analyze_filter.m

%% read in simulation results
function standarddev = e6_analyze_filter(t, x, name, dt)

%% DT1 filter
% s = tf('s');
% Td = 22e-3; % [ s ]
% Gc = Td * s / (Td * s + 1);
% Gd = c2d(Gc, P_dt, 'tustin');
% psif = filter(Gd.Numerator{1}, Gd.Denominator{1}, psi);

%% Butterworth highpass
nyquistfreq = 1 / (2 * dt);
cutofffreq = 1 / (10 * dt);
[ b, a ] = butter(9, cutofffreq / nyquistfreq, 'high');
xf = filter(b, a, x);
standarddev = std(xf(50:end));

%% Display
figure(Name=name); clf; plot(t, x, t, xf); grid on; legend(name, 'filtered');
end