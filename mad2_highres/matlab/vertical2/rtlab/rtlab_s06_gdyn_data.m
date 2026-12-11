%% Übung 1: Modell Gesamtdynamik, Uwe Ingelfinger

addpath('../vertical/');        % Add MAD76 path
s06_data;                       % Init all
P_p_xvec0   = P_p_xvec0(1:4);   % Reduce initial value vector



%% Check model with static equations driving a circle
un_joyf     = 0.5;
deltan_joyf = 0.5;
un_s        = un_joyf*P_p_un_max;
deltan_s    = -deltan_joyf*P_p_deltan_max;
d0_s        = P_p_kd0 + P_p_kd1*abs(un_s*deltan_s);
d_s         = d0_s*sign(un_s);
if abs(un_s) <= d0_s
    d_s = un_s;
end
% Steady state of vr, dpsi and radius
vr_s        = P_p_k*(un_s-d_s);
dpsi_s      = vr_s/P_p_l*tan(P_p_delta_max*deltan_s/P_p_deltan_max);
r_r_s       = abs(vr_s/dpsi_s);