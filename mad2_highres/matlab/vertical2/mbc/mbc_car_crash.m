function crash = mbc_car_crash(x1, x2, P_p_c1, P_p_c2, P_p_rear_1)
% crash = mbc_car_crash(x1, x2, P_p_c1, P_p_c2, P_p_rear_1)
% detects pairwise crashes by using separating axis theorem
%   x1 - [ s1 ; s2 ; psi ] of ego car #1
%   x2 - [ s1 ; s2 ; psi ] of car #2
%   P_p_c1 - car length
%   P_p_c2 - car width
%   P_p_rear_1 - distance of rear bumper to rear axle center
%
% MODBAS CAR mbc
% Copyright (C) 2025, Frank Traenkle

% car #2 corners are in car #1 rectangle
crash1 = mbc_car_crash_partial(x1, x2, P_p_c1, P_p_c2, P_p_rear_1);
% car #1 corners are in car #2 rectangle
crash2 = mbc_car_crash_partial(x2, x1, P_p_c1, P_p_c2, P_p_rear_1);
crash = crash1 && crash2;
end

    