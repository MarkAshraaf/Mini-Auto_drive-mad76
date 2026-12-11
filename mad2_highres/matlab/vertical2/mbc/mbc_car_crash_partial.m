function crash = mbc_car_crash_partial(x1, x2, P_p_c1, P_p_c2, P_p_rear_1)
% crash = mbc_car_crash_partial(x1, x2, P_p_c1, P_p_c2, P_p_rear_1)
% detects one part of crash by using separating axis theorem
% (if corners of car #2 are in rectangle of car #1)
%   x1 - [ s1 ; s2 ; psi ] of ego car #1
%   x2 - [ s1 ; s2 ; psi ] of car #2
%   P_p_c1 - car length
%   P_p_c2 - car width
%   P_p_rear_1 - distance of rear bumper to rear axle center
%
% MODBAS CAR mbc
% Copyright (C) 2025, Frank Traenkle

% ego car #1
cpsi = cos(x1(3));
spsi = sin(x1(3));
Rci = [ cpsi , spsi ; -spsi , cpsi ]; % rotation from world to car #1 frame
xc1i = [ ... % car center in fixed frame
    x1(1) + (P_p_rear_1 + 0.5 * P_p_c1) * cpsi ; ...
    x1(2) + (P_p_rear_1 + 0.5 * P_p_c1) * spsi ...
    ];

% car #2 corners in car #1 frame
corners2 = Rci * (mbc_car_crash_corners(x2, P_p_c1, P_p_c2, P_p_rear_1) - xc1i);
crash = ~(min(corners2(1,:)) > P_p_c1*0.5 || max(corners2(1,:)) < -P_p_c1*0.5 ...
    || min(corners2(2,:)) > P_p_c2*0.5 || max(corners2(2,:)) < -P_p_c2*0.5);
end

    