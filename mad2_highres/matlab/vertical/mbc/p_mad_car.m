%%
%% Mini-Auto-Drive
%%
%% Vehicle Dynamics Parameters
%%
%% Copyright (C) 2017, 2018, H. Mekiedjie, N. Heining, Frank Traenkle
%%
%% frank.traenkle@hs-heilbronn.de, Hochschule Heilbronn, Germany
%%

global P_p_frontaxle_1 P_p_rearaxle_1 P_p_rear_1 P_p_c_1 P_p_c_2 P_p_delta_max P_p_psi0 P_p_s10 P_p_s20 P_p_psi1 P_p_s11 P_p_s21

%% Maximum number of cars for ROS receive message processing
P_car_cnt = 2;

%% Geometry
P_p_rearaxle_1 = 49e-3; % distance between IMU and rear axle [ m ]
P_p_frontaxle_1 = 50e-3; % distance between IMU and front axle[ m ]
P_p_rear_1 = -34e-3; % position of rear end of car [ m ]
P_p_c_1 = 167e-3; % length of car [ m ]
P_p_c_2 = 83e-3; % width of car [ m ]

%% Vehicle Parameters
P_p_v_min = 0.15; % speed threshold to switch from dynamics model to
                  % kinematics model to avoid singularities [ m/s ]
P_p_m = 132e-3; % mass [ kg ]
P_p_J = 192e-6; % moment of inertia (yaw) [ kg*m^2 ]

%% Magic Formula Coefficients
P_p_Br = 0.7;
P_p_Cr = 2;
P_p_Dr = 2.5;
P_p_Er = -0.05;
P_p_Bf = 0.7;
P_p_Cf = 2;
P_p_Df = 2;
P_p_Ef = -0.1;

%% Longitudinal Dynamics

% Steady-State Characteristic un -> speed
% umeas = [ -0.4 -0.3 -0.28 -0.25 0 0.2 0.23 0.25 0.3 0.35 0.4 0.45 0.5 0.55 0.6 ];
% vmeas = [ -0.7 -0.3  -0.2     0 0   0  0.2 0.35 0.6  0.9 1.1 1.35 1.5  1.6 1.7 ];
% u1 = -0.25;
% u2 = 0.23;
% v2 = 0.2;
% figure(1), clf;
% plot(umeas, vmeas, 'bx');
% grid on;
% hold on;
% plot(umeas(1:end-1), diff(vmeas), 'mx');
% k = 5;
% v = k * (umeas - u2) + u2;
% plot(umeas, v, 'rx');


% Leerlauf-Deadzone: -0.2 <= u <= 0.2

P_p_k = 2.51; % gain [ m/s ]
P_p_T = 316e-3; % time constant [ s ]
P_p_uTt = 66e-3; % input dead time [ s ] 
P_p_un_max = 1; % maximum motor input signal [ 1 ] 
P_p_un_min = -P_p_un_max; % minimum motor input signal [ 1 ]
P_p_un_slow_max = 0.328; % maximum motor input signal [ 1 ] 
P_p_un_slow_min = -P_p_un_max; % minimum motor input signal [ 1 ]
P_p_un_friction_pos = 0.2; % dead zone
P_p_un_friction_neg = -P_p_un_friction_pos; % dead zone

%% Lateral Dynamics
P_p_delta_max = 21.58/180*pi; % maximum steering angle [ rad ]
P_p_delta_min = -P_p_delta_max; % minimum steering angle [ rad ]
P_p_l = abs(P_p_frontaxle_1 + P_p_rearaxle_1); % wheel base [ m ]
P_p_lr = P_p_rearaxle_1;
P_p_lf = P_p_frontaxle_1;
P_p_delta_Tt = P_p_uTt; % servo dead time [ s ]

%% Computer vision
P_p_output_Tt = 44e-3; % image processing dead time [ s ]
P_p_sstd = 1e-3; % [ m ];
P_p_psistd = deg2rad(1); % [ rad ];
%P_p_vstd = 0.3; % [ m/s ];

%% Total dead time
P_p_Tt = P_p_uTt + P_p_output_Tt;

%% Initial Conditions
P_p_v0 = 0.0;   % speed [ m/s ]
P_p_s10 = 0.6;    % s1 position [ m ] Carid 0, old value: 1.2
P_p_s20 = 0.2;  % s2 position [ m ] Carid 0, old value: 0.15
P_p_psi0 = 0.0; % yaw angle [ rad ]
P_p_s11 = 1.3;  % s1 position [ m ] Carid 1
P_p_s21 = 0.17;  % s2 position [ m ] Carid 1
P_p_psi1 = 0.0; % yaw angle [ rad ]
P_p_s12 = 0.0;  % s1 position [ m ] Carid 2
P_p_s22 = 0.5;  % s2 position [ m ] Carid 2
P_p_psi2 = 0; % yaw angle [ rad ]

% P_p_v0 = 0.0;   % speed [ m/s ]
% P_p_s10 = 1.2;    % s1 position [ m ] Carid 0, old value: 1.2
% P_p_s20 = 0.15;  % s2 position [ m ] Carid 0, old value: 0.15
% P_p_s11 = 0.4;  % s1 position [ m ] Carid 1
% P_p_s21 = 0.3;  % s2 position [ m ] Carid 1
% P_p_s12 = 1.3;  % s1 position [ m ] Carid 2
% P_p_s22 = 0.4;  % s2 position [ m ] Carid 2
% P_p_psi0 = 0; % yaw angle [ rad ]
% P_p_psi1 = 0; % yaw angle [ rad ]
% P_p_psi2 = 0; % yaw angle [ rad ]

% vc1, s1, s2, psi, dpsi/dt, vc2, path length x
P_p_xvec0 = [ P_p_v0; P_p_s10; P_p_s20; P_p_psi0; 0; 0; 0 ];
P_p_xvec1 = [ P_p_v0; P_p_s11; P_p_s21; P_p_psi1; 0; 0; 0 ];
P_p_xvec2 = [ P_p_v0; P_p_s12; P_p_s22; P_p_psi2; 0; 0; 0 ];
% Magic Tire Model (Section 5.5)
% v, s1, s2, psi, dpsi/dt, beta, path length x
P_p_xkinvec0 = [ P_p_v0; P_p_s10; P_p_s20; P_p_psi0; 0 ];
P_p_xkinvec1 = [ P_p_v0; P_p_s11; P_p_s21; P_p_psi1; 0 ];
P_p_xkinvec2 = [ P_p_v0; P_p_s12; P_p_s22; P_p_psi2; 0 ];

%% Bus Objects
clear elems;
elems(1) = Simulink.BusElement;
elems(1).Name = 's1';
elems(1).DataType = 'single';
elems(2) = Simulink.BusElement;
elems(2).Name = 's2';
elems(2).DataType = 'single';
elems(3) = Simulink.BusElement;
elems(3).Name = 'psi';
elems(3).DataType = 'single';
elems(4) = Simulink.BusElement;
elems(4).Name = 'beta';
elems(4).DataType = 'single';
elems(5) = Simulink.BusElement;
elems(5).Name = 'v';
elems(5).DataType = 'single';
elems(6) = Simulink.BusElement;
elems(6).Name = 'x';
elems(6).DataType = 'single';
elems(7) = Simulink.BusElement;
elems(7).Name = 'time';
elems(7).DataType = 'uint8';
CAROUTPUTSEXT = Simulink.Bus;
CAROUTPUTSEXT.Elements = elems;

P_caroutputsext = Simulink.Bus.createMATLABStruct('CAROUTPUTSEXT', [], [1 P_car_cnt]);

clear elems;
elems(1) = Simulink.BusElement;
elems(1).Name = 'cmd';
elems(1).DataType = 'uint8';
CarInputsCmdHalt = uint8(0);
CarInputsCmdForward = uint8(1);
CarInputsCmdReverse = uint8(2);
CarInputsCmdSlow = uint8(3);
CarInputsCmdCharge = uint8(4);
elems(2) = Simulink.BusElement;
elems(2).Name = 'pedals';
elems(2).DataType = 'single';
elems(3) = Simulink.BusElement;
elems(3).Name = 'steering';
elems(3).DataType = 'single';
CARINPUTS = Simulink.Bus;
CARINPUTS.Elements = elems;

clear elems;
elems(1) = Simulink.BusElement;
elems(1).Name = 's1';
elems(1).DataType = 'single';
elems(2) = Simulink.BusElement;
elems(2).Name = 's2';
elems(2).DataType = 'single';
elems(3) = Simulink.BusElement;
elems(3).Name = 'psi';
elems(3).DataType = 'single';
elems(4) = Simulink.BusElement;
elems(4).Name = 'v';
elems(4).DataType = 'single';
CTRLREFERENCE = Simulink.Bus;
CTRLREFERENCE.Elements = elems;

clear elems;
elems(1) = Simulink.BusElement;
elems(1).Name = 's1';
elems(1).DataType = 'single';
elems(2) = Simulink.BusElement;
elems(2).Name = 's2';
elems(2).DataType = 'single';
elems(3) = Simulink.BusElement;
elems(3).Name = 'psi';
elems(3).DataType = 'single';
CAROUTPUTS = Simulink.Bus;
CAROUTPUTS.Elements = elems;

clear elems;
elems(1) = Simulink.BusElement;
elems(1).Name = 'vmax';
elems(1).DataType = 'single';
elems(2) = Simulink.BusElement;
elems(2).Name = 'type';
elems(2).DataType = 'uint8';
ManeuverTypeHalt = uint8(0);
ManeuverTypePark = uint8(1);
ManeuverTypeCharge = uint8(2);
ManeuverTypePathFollow = uint8(3);
elems(3) = Simulink.BusElement;
elems(3).Name = 'xManeuverEnd';
elems(3).DataType = 'single';
elems(4) = Simulink.BusElement;
elems(4).Name = 'lapCount';
elems(4).DataType = 'uint32';
elems(5) = Simulink.BusElement;
elems(5).Name = 'disableLaneMonitor';
elems(5).DataType = 'boolean';
elems(6) = Simulink.BusElement;
elems(6).Name = 'isnew';
elems(6).DataType = 'boolean';
MANEUVER = Simulink.Bus;
MANEUVER.Elements = elems;

clear elems;
elems(1) = Simulink.BusElement;
elems(1).Name = 'state';
elems(1).DataType = 'uint8';
elems(2) = Simulink.BusElement;
elems(2).Name = 'x';
elems(2).DataType = 'single';
elems(3) = Simulink.BusElement;
elems(3).Name = 'segment';
elems(3).DataType = 'int32';
elems(4) = Simulink.BusElement;
elems(4).Name = 'v';
elems(4).DataType = 'single';
elems(5) = Simulink.BusElement;
elems(5).Name = 'batteryLow';
elems(5).DataType = 'boolean';
elems(6) = Simulink.BusElement;
elems(6).Name = 'timeout';
elems(6).DataType = 'boolean';
elems(7) = Simulink.BusElement;
elems(7).Name = 'lap';
elems(7).DataType = 'uint32';
elems(8) = Simulink.BusElement;
elems(8).Name = 'epsi';
elems(7).DataType = 'single';
elems(9) = Simulink.BusElement;
elems(9).Name = 'ex';
elems(9).DataType = 'single';
elems(10) = Simulink.BusElement;
elems(10).Name = 'ey';
elems(10).DataType = 'single';
MANEUVERSTATE = Simulink.Bus;
MANEUVERSTATE.Elements = elems;

% 1 cm track discretization
P_max_breakslen = 200; %968; % 713 % 673;
clear elems;
elems(1) = Simulink.BusElement;
elems(1).Name = 'breakslen';
elems(1).DataType = 'uint32';
elems(2) = Simulink.BusElement;
elems(2).Name = 'points';
elems(2).DataType = 'single';
elems(2).Dimensions = [ 3 P_max_breakslen ];
elems(3) = Simulink.BusElement;
elems(3).Name = 'coefs';
elems(3).DataType = 'single';
elems(3).Dimensions = [ P_max_breakslen*2  4 ];
elems(4) = Simulink.BusElement;
elems(4).Name = 'segments';
elems(4).DataType = 'uint32';
elems(4).Dimensions = [ 1 P_max_breakslen ];
elems(5).Name = 'periodic';
elems(5).DataType = 'boolean';
global SPLINE;
SPLINE = Simulink.Bus;
SPLINE.Elements = elems;

clear elems;
elems(1) = Simulink.BusElement;
elems(1).Name = 'batteryVoltage';
elems(2) = Simulink.BusElement;
elems(2).Name = 'batteryLow';
elems(2).DataType = 'boolean';
elems(3) = Simulink.BusElement;
elems(3).Name = 'err';
elems(3).DataType = 'uint8';
elems(4) = Simulink.BusElement;
elems(4).Name = 'calibFlag';
elems(4).DataType = 'boolean';
elems(5) = Simulink.BusElement;
elems(5).Name = 'state';
elems(5).DataType = 'uint8';
elems(6) = Simulink.BusElement;
elems(6).DataType = 'single';
elems(6).Name = 'motorCurrent';
elems(7) = Simulink.BusElement;
elems(7).Name = 'isnew';
elems(7).DataType = 'boolean';
CARSTATE = Simulink.Bus;
CARSTATE.Elements = elems;

clear elems;
elems(1) = Simulink.BusElement;
elems(1).Name = 'vmax';
elems(1).DataType = 'single';
elems(2) = Simulink.BusElement;
elems(2).Name = 'type';
elems(2).DataType = 'uint8';
ManeuverTypeHalt = uint8(0);
ManeuverTypePark = uint8(1);
ManeuverTypeCharge = uint8(2);
ManeuverTypePathFollow = uint8(3);
elems(3) = Simulink.BusElement;
elems(3).Name = 'xManeuverEnd';
elems(3).DataType = 'single';
elems(4) = Simulink.BusElement;
elems(4).Name = 'lapCount';
elems(4).DataType = 'uint32';
elems(5) = Simulink.BusElement;
elems(5).Name = 'disableLaneMonitor';
elems(5).DataType = 'boolean';
elems(6) = Simulink.BusElement;
elems(6).Name = 'isnew';
elems(6).DataType = 'boolean';
elems(7) = Simulink.BusElement;
elems(7).Name = 'breakslen';
elems(7).DataType = 'uint32';
elems(8) = Simulink.BusElement;
elems(8).Name = 'points';
elems(8).DataType = 'single';
elems(8).Dimensions = [ 3 P_max_breakslen ];
elems(9) = Simulink.BusElement;
elems(9).Name = 'coefs';
elems(9).DataType = 'single';
elems(9).Dimensions = [ P_max_breakslen*2  4 ];
elems(10) = Simulink.BusElement;
elems(10).Name = 'segments';
elems(10).DataType = 'uint32';
elems(10).Dimensions = [ 1 P_max_breakslen ];
elems(11).Name = 'periodic';
elems(11).DataType = 'boolean';
elems(12) = Simulink.BusElement;
elems(12).Name = 'ctr';
elems(12).DataType = 'uint32';
elems(13) = Simulink.BusElement;
elems(13).Name = 'channel';
elems(13).DataType = 'uint8';
elems(14) = Simulink.BusElement;
elems(14).Name = 'time';
elems(14).DataType = 'single';
DRIVEMANEUVER = Simulink.Bus;
DRIVEMANEUVER.Elements = elems;

clear elems;
elems(1) = Simulink.BusElement;
elems(1).Name = 'segments';
elems(1).DataType = 'uint8';
elems(1).Dimensions = [ 1 100 ];
elems(2) = Simulink.BusElement;
elems(2).Name = 'periodic';
elems(2).DataType = 'boolean';
elems(3) = Simulink.BusElement;
elems(3).Name = 'vmax';
elems(3).DataType = 'single';
elems(4) = Simulink.BusElement;
elems(4).Name = 'xref';
elems(4).DataType = 'single';
elems(5) = Simulink.BusElement;
elems(5).Name = 'lapcount';
elems(5).DataType = 'uint32';
DRIVEROUTE = Simulink.Bus;
DRIVEROUTE.Elements = elems;

clear elems;
elems(1) = Simulink.BusElement;
elems(1).Name = 'ws1';
elems(1).DataType = 'single';
elems(2) = Simulink.BusElement;
elems(2).Name = 'ws2';
elems(2).DataType = 'single';
elems(3) = Simulink.BusElement;
elems(3).Name = 'wpsi';
elems(3).DataType = 'single';
elems(4) = Simulink.BusElement;
elems(4).Name = 'vmax';
elems(4).DataType = 'single';
CARREFERENCES = Simulink.Bus;
CARREFERENCES.Elements = elems;

clear elems;
elems(1) = Simulink.BusElement;
elems(1).Name = 'x1';
elems(1).DataType = 'single';
elems(2) = Simulink.BusElement;
elems(2).Name = 'x2';
elems(2).DataType = 'single';
elems(3) = Simulink.BusElement;
elems(3).Name = 'x3';
elems(3).DataType = 'single';
elems(4) = Simulink.BusElement;
elems(4).Name = 'x4';
elems(4).DataType = 'single';
elems(5) = Simulink.BusElement;
elems(5).Name = 'x5';
elems(5).DataType = 'single';
elems(6) = Simulink.BusElement;
elems(6).Name = 'x6';
elems(6).DataType = 'single';
CARSTATES = Simulink.Bus;
CARSTATES.Elements = elems;
