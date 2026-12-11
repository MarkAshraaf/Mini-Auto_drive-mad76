% testfile of the planner
s01_data; % system parameters
planner = Mbc.Poly5LaneChangePlanner(single(0.02), P_track, single(P_p_rear_1), single(P_p_c_1), single(P_p_c_2));
poses = P_caroutputsext;
% data of the ego car
poses(1).s = single([ 0.4; 0.4 ]);
poses(1).psi = single(0.0);
poses(1).v = single(1.0);
% data of the foreign car
poses(2).s = single([ 1.0 ; 0.2 ]);
poses(2).psi = single(0.0);
poses(2).v = single(0.7);
[ points, coefs, valid, foreignPoses ] = planner.plan(uint8(0), poses, uint8(0), uint8(1), single(tan(P_p_delta_max) / P_p_l),0);
% plot of the lane change maneuver
for l = 1:length(points(1,:))
    figure(1);
    if l > 1
        delete(h);
    end
    h = plot(points(2,l), points(3,l), 'ro', foreignPoses.s(1,l), foreignPoses.s(2,l), 'co', 'LineWidth', 3);
end
% figure(1);
% plot(points(2,:), points(3,:), 'r.', foreignPoses.s(1,:), foreignPoses.s(2,:), 'c.', 'LineWidth', 3);
% 
