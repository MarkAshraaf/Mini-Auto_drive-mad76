%%
%% Mini-Auto-Drive
%%
%% Overall Data
%%
%% Copyright (C) 2017, 2018, H. Mekiedjie, N. Heining, Frank Traenkle
%%
%% frank.traenkle@hs-heilbronn.de, Hochschule Heilbronn, Germany
%%

%% Clear workspace
clear all;

%% Global Variables
global P_dt;

%% Solver Settings
P_dt = 20e-3; % Sample time of simulation

%% Car and Belt Configuration
p_mad_car;

% %% Receive Track from ROS
% try
%     rosinit('localhost');
% catch
% end
% client = rossvcclient('/mad/get_waypoints', 'Timeout', 2);
% req = rosmessage(client);
% req.Dx = 0.1;
% req.Alpha = 0.5;
% req.SegmentSequence = 0;
% resp = call(client, req);
% 
% x = double(resp.Breaks');
% s1 = double(resp.S1');
% s2 = double(resp.S2');
% coefs1 = double(resp.SplineCoefs1');
% coefs2 = double(resp.SplineCoefs2');
% % if exist('csape', 'file')
% %     pp = csape(x, [ s1 ; s2 ], 'periodic');
% % else
% %     pp = spline(x, [ s1 ; s2 ]);
% % end
% % ppd = fnder(pp, 1);
% % ppdd = fnder(pp, 2);
% % 
% % P_w_points = double([ x; s1; s2 ]);
% % P_w_points = P_w_points(:,1:end-1);
% % P_w_ppbreaks = double(pp.breaks);
% % P_w_ppcoefs = double(pp.coefs);
% % P_w_ppdcoefs = double(ppd.coefs);
% % P_w_ppddcoefs = double(ppdd.coefs);
% 
% 
% P_w_points = double([ x; s1; s2 ]);
% P_w_points = P_w_points(:,1:end-1);
% P_w_ppbreaks = x;
% P_w_ppcoefs(1:2:length(coefs1)/2-1,:) = reshape(coefs1, 4, [])';
% P_w_ppcoefs(2:2:length(coefs2)/2,:) = reshape(coefs2, 4, [])';
% P_w_ppdcoefs = [ 3 * P_w_ppcoefs(:,1) , 2 * P_w_ppcoefs(:,2) , P_w_ppcoefs(:,3) ];
% P_w_ppddcoefs = [ 6 * P_w_ppcoefs(:,1) , 2 * P_w_ppcoefs(:,2) ];
% 
% figure(1);
% clf;
% plot(s1, s2, '.');
% axis equal;
% grid on;
% 
% 

%% Diving Software Data
d11_data;
