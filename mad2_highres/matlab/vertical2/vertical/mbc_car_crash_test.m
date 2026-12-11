%%
%% Mini-Auto-Drive
%%
%% mbc_car_crash test
%%
%% Copyright (C) 2017-2025, Frank Traenkle
%%
%% frank.traenkle@hs-heilbronn.de, Hochschule Heilbronn, Germany
%%

%% Add Path MODBAS CAR MATLAB Lib
addpath('../mbc');

clear all;

%% Simulink Model Data Files
d71_data;
t71_mad76_small;

while true
    % x1 = [ 0.5000    0.2000    3.0773 ]';
    % x2 = [ 0.4946    0.2146    4.4571 ]';
    x1 = [ 0.5 ; 0.2 ; rand*2*pi ];
    x2 = [ x1(1) + (2*rand-1)*0.05 ; x1(2) + (2*rand-1)*0.05 ; rand*2*pi ];
    
    %% Car displays
    mbc_car_display(0, x1(1), x1(2), x1(3), 0, 0, 0, 0, 0, 0, 0, 0);
    mbc_car_display(0, x2(1), x2(2), x2(3), 0, 0, 0, 0, 0, 0, 0, 1);
    crash = mbc_car_crash(x1, x2, P_p_c_1, P_p_c_2, P_p_rear_1)
    pause;
end

