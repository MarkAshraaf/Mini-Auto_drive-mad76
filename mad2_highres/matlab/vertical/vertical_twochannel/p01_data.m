%%
%% Mini-Auto-Drive
%%
%% Planner and kit1oo2d data
%%
%% Copyright (C) 2017-2022, Frank Traenkle
%%
%% frank.traenkle@hs-heilbronn.de, Hochschule Heilbronn, Germany
%%

% number of variables of element 'params' of fault injection bus
numParams = 5;

% max trajectory size
trajSize = [51, 2]; 

% data type for s1- / s2 coordinates (quantization from single to uint8)
SDT = fixdt(0, 8, 2.7/255, 0);
SDT_Output = 'uint8';
SDT_Slope = single(SDT.Slope); % required for XSUP and visualization

%% channel 0 parameters

P_C0.p01.cp1 = uint64(21);
P_C0.p01.cp2 = uint64(22);

P_C1.p01.cp1 = uint64(121);
P_C1.p01.cp2 = uint64(122);
% P_C0.channel = uint8(0);
% P_C0.Ts = 1e-3; % sensor sampling time [s]
% P_C0.TsStd = 0.1e-3; % standard deviation of jitter [s]
% P_C0.hsTimeout = 600e-3; %3 * P_C0.Ts; % self health message timeout [s]
% P_C0.pose.s1 = single(0.9);
% P_C0.pose.s2 = single(0.2-0.07);
% P_C0.pose.psi = single(0);
% P_C0.cpids = uint8([ 3 , 5 , 16 , 17, 7, 9, 12, 13, 20, 22, 91, 92]);
% P_C0.planner.vmax = single(1.5);
% P_C0.planner.xref = single(1.5);
% P_C0.planner.numsegments = 2;
% 
% %% channel 1 parameters
% P_C1.channel = uint8(1);
% P_C1.Ts = 1e-3; % sensor sampling time [s]
% P_C1.TsStd = 0.1e-3; % standard deviation of jitter [s]
% P_C1.hsTimeout = 600e-3; %3 * P_C1.Ts; % self health message timeout [s]
% P_C1.pose.s1 = single(0.9);
% P_C1.pose.s2 = single(0.2-0.07);
% P_C1.pose.psi = single(0);
% P_C1.cpids = uint8([ 4 , 6 , 18 , 19, 8, 10, 11, 14, 21, 23, 93, 94 ]);
% P_C1.planner.vmax = single(1.2);
% P_C1.planner.xref = single(1.2);
% P_C1.planner.numsegments = 2;
% 
% %% test case and fault injection data
% P_TC.id = 1;
% P_TC.iteration = 1;
% 
% % cmd IDs used in Model for FI using P_TC.c*.cmd
% P_TC.cmdID.faultFree = uint8(0);   % fault free case
% P_TC.cmdID.killCPU = uint8(1);     % cmd for tests "kill of CPU"
% P_TC.cmdID.offsetTraj = uint8(2);  % offset trajectory
% P_TC.cmdID.bitflip = uint8(3);     % bitflip
% P_TC.cmdID.delay = uint8(4);       % delay
% 
% % commands for fault injection
% P_TC.paramsFI.faultFree = zeros(5,1,'single');
% P_TC.paramsFI.offset = single([10; 0.2; -0.2; 0; 0]);   % offset fault injection (10th point +0.2 in s1- and -0.2 in s2-direction)
% P_TC.paramsFI.bitflip = single([31; 10; 2; 0; 0]);      % bitflip fault injection (31st bit of 10th point of the s2-coordinate)
% P_TC.paramsFI.delay = single([0.3 ;0; 0; 0; 0;]);       % delay fault injection (0.3 seconds additional delay added to maneuver message)
% 
% P_TC.c0.hs = true; % self health
% P_TC.c0.hother = true; % channel 1 crosshealth
% P_TC.c0.cmd = uint8(0);
% P_TC.c0.params = single(zeros(numParams, 1));
% 
% P_TC.c1.hs = true; % self health
% P_TC.c1.hother = true; % channel 0 crosshealth
% P_TC.c1.cmd = uint8(0);
% P_TC.c1.params = single(zeros(numParams, 1));