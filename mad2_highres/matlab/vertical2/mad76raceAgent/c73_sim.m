%%
%% Mini-Auto-Drive MAD76
%%
%% Train SAC for steering and pedals
%%
%% Copyright (C) 2024, Frank Traenkle and Mattis Ritter
%%
%% frank.traenkle@hs-heilbronn.de, Hochschule Heilbronn, Germany
%% mritter@stud.hs-heilbronn.de, Hochschule Heilbronn, Germany
%%
clear all;

%% System data
s72_data;

% P_display_dt = P_dt;
% P_p_sstd = 0;
% P_p_psistd = 0;

%% Switch on / off training
P_c_train = false;
P_grid_display = false;
P_car_display = true;
P_reverse = false;
P_enable_enemy = false;

device = "gpu";

%% Parameters for iterative planner
P_downsample = 5;
P_n = 10;
P_nm1 = 5;
P_n_x = 20;

%% Random start
cars = 3;
% Stage 1: no foreign vehicles
len = P_track.center.points(1, P_track.center.breakslen);
% Car0 (Ego-Car)
x0 = rand() * len;
[ s0, sd0, ~ ] = mbc_ppval(P_track.center.breakslen, P_track.center.points(1,:), P_track.center.coefs, x0);
s0 = s0 + rand(2,1) * 0.04;
psi0 = atan2(sd0(2), sd0(1)) + randn(1,1) * 2 * pi / 180;
P_p_xvec0 = double([rand() * 0.5 ; s0(1) ; s0(2) ; psi0; 0 ; 0 ; 0]);

if cars >= 1
    % Stage 2: one standing foreign vehicle
    P_enable_enemy = true;
    % Car1
    x1 = x0 + len * (0.1 + 0.0 * rand());
    [ s1, sd1, ~ ] = mbc_ppval(P_track.center.breakslen, P_track.center.points(1,:), P_track.center.coefs, x1);
    psi1 = atan2(sd1(2), sd1(1));
    ds1 = (randi(2)-1.5) * (1+rand()) * (P_width/2 - 2 * P_p_c_2);
    s1(1) = s1(1) - sin(psi1) * ds1;
    s1(2) = s1(2) + cos(psi1) * ds1;
    P_p_xvec1 = double([0; s1(1) ; s1(2) ; psi1; 0 ; 0 ; 0]);
    P_v_car1 = 0.3 + rand()*0.1;
    if cars >= 2
        % Car2
        x2 = x0 + len * (0.45 + 0.2 * rand());
        [ s2, sd2, ~ ] = mbc_ppval(P_track.center.breakslen, P_track.center.points(1,:), P_track.center.coefs, x2);
        psi2 = atan2(sd2(2), sd2(1));
        ds2 = (randi(2)-1.5) * (1+rand()) * (P_width/2 - 2 * P_p_c_2);
        s2(1) = s2(1) - sin(psi2) * ds2;
        s2(2) = s2(2) + cos(psi2) * ds2;
        P_p_xvec2 = double([0; s2(1) ; s2(2) ; psi2; 0 ; 0 ; 0]);
        P_v_car2 = P_v_car1;
        if cars == 3
            x3 = x0 + len * (0.7 + 0.2 * rand());
            [ s3, sd3, ~ ] = mbc_ppval(P_track.center.breakslen, P_track.center.points(1,:), P_track.center.coefs, x3);
            psi3 = atan2(sd3(2), sd3(1));
            ds3 = (randi(2)-1.5) * (1+rand()) * (P_width/2 - 2 * P_p_c_2);
            s3(1) = s3(1) - sin(psi3) * ds3;
            s3(2) = s3(2) + cos(psi3) * ds3;
            P_p_xvec3 = double([0; s3(1) ; s3(2) ; psi3; 0 ; 0 ; 0]);
            P_v_car3 = P_v_car1;
        end
    end
end

% Compute initial s0 vector
P_s0_nm1 = zeros(P_nm1, 2);
for i = 1:P_nm1
    P_s0_nm1(P_nm1-i+1, :) = [s0(1) - (i+1) * 0.01 * cos(psi0), s0(2) - (i+1) * 0.01 * sin(psi0)];
end


