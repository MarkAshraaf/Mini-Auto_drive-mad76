%% Übung 2: Geschwindigkeitsregelung, Uwe Ingelfinger

addpath('../vertical/');        % Add MAD76 path
s06_data;                       % Init all
P_p_xvec0   = P_p_xvec0(1:4);   % Reduce initial value vector

%% Speed control: Longitudinal PI-controller: PI-controler parameters
% Design: Dynamic Compensation, Dominant Pole Cancellation 
phir= 64.5/180*pi;   
P_cv_kp         = single((pi/2-phir)*P_p_T/(P_p_Tt*P_p_k));
                                % Proportional gain             [s/m]
P_cv_Ti         = single(P_p_T);% Integral time constant        [s]
P_cv_Td         = single(0);    % Derivative time constant      [s]

%% Check model with static equations driving a circle
deltan_s   = -0.5*P_p_deltan_max;
wv         = 0.4;

% Steady state of vr, dpsi and radius (no windup case)
vr_s        = wv;
dpsi_s      = vr_s/P_p_l*tan(P_p_delta_max*deltan_s/P_p_deltan_max);
r_s         = abs(vr_s/dpsi_s);