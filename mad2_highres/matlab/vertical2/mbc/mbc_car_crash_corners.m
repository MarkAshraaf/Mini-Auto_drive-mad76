function corners = mbc_car_crash_corners(x, P_p_c1, P_p_c2, P_p_rear_1)
cpsi = cos(x(3));
spsi = sin(x(3));
Ric = [ cpsi , -spsi ; spsi , cpsi ]; % rotation from car to fixed frame
corners = [ ...
    x(1:2) + Ric * [ P_p_rear_1 ; -0.5 * P_p_c2 ] , ... % rear-right
    x(1:2) + Ric * [ P_p_rear_1 + P_p_c1 ; -0.5 * P_p_c2 ] , ... % front-right
    x(1:2) + Ric * [ P_p_rear_1 + P_p_c1 ; 0.5 * P_p_c2 ] , ... % front-left
    x(1:2) + Ric * [ P_p_rear_1 ; 0.5 * P_p_c2 ] ... % rear-left
    ];
end
