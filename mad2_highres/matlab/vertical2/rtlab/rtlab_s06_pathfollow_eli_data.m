%% Übung 3: Bahnfolgeregelung Ellipse, Uwe Ingelfinger

addpath('../vertical/');        % Add MAD76 path
s06_data;                       % Init all
P_p_xvec0   = P_p_xvec0(1:4);   % Reduce initial value vector

%% Track: Ellipse
% Origin (s1,s2) lower left marker 
track_s1_max = single(0.8);     % Tracksize between markers markers         
track_s2_max = single(0.45);

% Ellipse
P_tr_r1     = track_s1_max*0.35;
P_tr_r2     = track_s2_max*0.5;
P_tr_center = [track_s1_max/2-0.025, track_s2_max/2];

% Calc ellipse points
track_psi   = 0:0.1:2*pi;
track_s1    = P_tr_center(1) + P_tr_r1*cos(track_psi);
track_s2    = P_tr_center(2) + P_tr_r2*sin(track_psi);

% Draw track
line([track_s1, track_s1(1)], [track_s2, track_s2(1)], 'Color', 'b', 'LineWidth', 2);

%% Speed control: Longitudinal PI-controller: PI-controler parameters
% Design: Dynamic Compensation, Dominant Pole Cancellation 
phir= 64.5/180*pi;   
P_cv_kp     = single((pi/2-phir)*P_p_T/(P_p_Tt*P_p_k));
                            % Proportional gain             [s/m]
P_cv_Ti     = single(P_p_T);% Integral time constant        [s]
P_cv_Td     = single(0);    % Derivative time constant      [s]

%% Path Following Control r_r
% Lateral PD-controller 
P_csr2_Tw   = single(0.45/2);
P_csr2_Td   = single(2*P_csr2_Tw);
P_csr2_kp0  = single(P_p_l*P_p_deltan_max/(P_p_delta_max*P_csr2_Tw^2));

%% Target value
wv          = 0.3;