%%
%% Mini-Auto-Drive
%%
%% Extended Kalman-Filter e6: analyze measurement noise
%%
%% Copyright (C) 2019-2024, Frank Traenkle
%%
%% frank.traenkle@hs-heilbronn.de, Hochschule Heilbronn, Germany
%%

%% e6_analyze.m

%% read in simulation results
t = logsout.getElement('caroutputs').Values.s.Time;
s1 = reshape(logsout.getElement('caroutputs').Values.s.Data(1,1,:), length(t), 1);
s2 = reshape(logsout.getElement('caroutputs').Values.s.Data(2,1,:), length(t), 1);
psi = logsout.getElement('caroutputs').Values.psi.Data;

%% Display
s1std = e6_analyze_filter(t, s1, 's1', P_dt)
s2std = e6_analyze_filter(t, s2, 's2', P_dt)
psistd = e6_analyze_filter(t, psi, 'psi', P_dt)