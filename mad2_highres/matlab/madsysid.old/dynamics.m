function [xvecd,y] = dynamics(t,xvec, u, P_p_Br, P_p_Bf, P_p_Cr, P_p_Cf, P_p_Dr, P_p_Df, ...
    P_p_rearaxle_1, P_p_frontaxle_1, P_p_m, P_p_J, P_p_k, P_p_T, P_p_v_min, P_p_l, ...
    P_p_un_max, P_p_un_min, P_p_delta_max, P_p_delta_min, varargin)
%#codegen

%% Input limitation
% Pedals
if u(1) > P_p_un_max
    u(1) = P_p_un_max;
elseif u(1) < P_p_un_min
    u(1) = P_p_un_min;
end

% Steering
u(2) = u(2) * P_p_delta_max;
if u(2) > P_p_delta_max
    u(2) = P_p_delta_max;
elseif u(2) < P_p_delta_min
    u(2) = P_p_delta_min;
end

%% State equations
vc1 = xvec(1);
psi = xvec(4);
psid = xvec(5);
vc2 = xvec(6);

if abs(vc1) > P_p_v_min % avoid model singularity at zero speed
    %% bicycle model with Magic Tire
    spsi = sin(psi);
    cpsi = cos(psi);
    sdelta = sin(u(2));
    cdelta = cos(u(2));
    
    % wheel slip angles
    alphaf = -atan2(vc2 + P_p_frontaxle_1 * psid, vc1) + u(2);
    alphar = -atan2(vc2 - P_p_rearaxle_1 * psid, vc1);
    % wheel forces
    Ff = P_p_Df * sin(P_p_Cf * atan(P_p_Bf * alphaf));
    Fr = P_p_Dr * sin(P_p_Cr * atan(P_p_Br * alphar));    
    % logitudinal dynamics (momentum balance)
    vc1d = (-Ff * sdelta + P_p_m * vc2 * psid) / P_p_m ...
            - vc1/P_p_T + P_p_k/P_p_T * u(1);
    % kinematics
    s1d = vc1 * cpsi - vc2 * spsi;
    s2d = vc1 * spsi + vc2 * cpsi;
    % rotational dynamics (moment of momentum balance)
    psidd = (Ff * P_p_frontaxle_1 * cdelta - Fr * P_p_rearaxle_1) / P_p_J;
    % lateral dynamics (momentum balance)
    vc2d = (Ff * cdelta + Fr - P_p_m * vc1 * psid)/P_p_m;
    % driven arc length of rear axle center
    xd = vc1;
else % near zero speed
    %% longitudinal dynamics of rear axle
    a = P_p_rearaxle_1;
    l = P_p_l;
    spsi = sin(psi);
    cpsi = cos(psi);
    tdelta = tan(u(2));
    vc2 = a/l * vc1 * tdelta;
    vc1d = (-vc1 + P_p_k * u(1)) / P_p_T; % -(a^2+P_p_J/P_p-m)/l^2*vc1*tdelta*deltad
    s1d = vc1 * cpsi - vc2 * spsi;
    s2d = vc1 * spsi + vc2 * cpsi;
    psid = vc1 / l * tdelta;
    psidd = 0; % vc1d / l * tdelta + vc1/l * deltad * (1 + tdelta*delta)
    vc2d = 0 ; % a * psidd;
    xd = vc1;
end

xvecd = [ vc1d; s1d; s2d; psid; psidd; vc2d; xd ];

%% Output equations

s1 = xvec(2);
s2 = xvec(3);

sr1 = s1 - P_p_rearaxle_1 * cpsi;
sr2 = s2 - P_p_rearaxle_1 * spsi;
psi = xvec(4);
vr = vc1;
x = xvec(7);

y = [sr1;                   % Erste kartesische Koordinate des Hinterachsmittelpunkts [m]
     sr2;                   % Zweite kartesische Koordinate des Hinterachsmittelpunkts [m]
     psi;                   % Gierwinkel [rad]
     vr;                    % Absolute Geschwindigkeit der Hinterachse [m/s]
     x;];                   % Gefahrene Bogenlänge [m]  - kann nicht in ROS berechnet werden

end


