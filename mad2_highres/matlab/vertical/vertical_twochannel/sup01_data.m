%%
%% Mini-Auto-Drive
%%
%% System Parameters sup01
%%
%% Copyright (C) 2017-2022, Frank Traenkle
%%
%% frank.traenkle@hs-heilbronn.de, Hochschule Heilbronn, Germany
%%


%% supervision parameters for each channel 

P_iter_out = 0;
P_ctrMaxLoss = uint8(8);

P_C0.channel = uint8(0);
P_C0.initEn = true;
P_C0.tokenLossCtrMax = uint8(8);
P_C0.ch = uint8(0);
P_C0.sup01.P_max_timout = 122e-3;        % [ms]
P_C0.sup01.P_Tsample = P_task_dt;
P_C0.sup01.P_health = 30000;
P_C0.sup01.P_health_step = 1;

P_C1.channel = uint8(1);
P_C1.initEn = false;
P_C1.tokenLossCtrMax = uint8(8);
P_C1.ch = uint8(1);
P_C1.sup01.P_max_timout = 122e-3;        % [ms]
P_C1.sup01.P_Tsample = P_task_dt;
P_C1.sup01.P_health = 70000;
P_C1.sup01.P_health_step = 1;