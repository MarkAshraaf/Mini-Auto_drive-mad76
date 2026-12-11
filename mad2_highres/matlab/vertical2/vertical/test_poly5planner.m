% testfile of the planner
s01_data; % system parameters
planner = Mbc.Poly5LaneChangePlanner(single(0.02), P_track, single(P_p_rear_1), single(P_p_c_1), single(P_p_c_2));
poses = P_caroutputsext;
% data of the ego car
poses(1).s = single([ 1.2; 1.65 ]);
poses(1).psi = single(pi);
poses(1).v = single(0.6);
% data of the foreign car
poses(2).s = single([ 1.3 ; 0.15 ]);
poses(2).psi = single(0);
poses(2).v = single(0.2);
[ points, coefs, valid, foreignPoses ] = planner.plan(uint8(0), poses, uint8(0), uint8(1), single(5.2217), 2*P_p_l,0.0, false);
% plot of the lane change maneuver
for l = 1:length(points(1,:))
    figure(1);
    if l > 1
        delete(h);
    end
    if poses(1).v == single(0.0)
        t = single(1.0);
    else
        t = (points(1,l)-points(1,1)) / poses(1).v; % time of the driving maneuver
    end
    foreignIdx = find(foreignPoses.t >= t, 1); % returns the position and the yaw angle the current time
    h = plot(points(2,l), points(3,l), 'ro', foreignPoses.s(1,foreignIdx), foreignPoses.s(2,foreignIdx), 'co', 'LineWidth', 10);
    pause(0.1);
end
figure(1);
plot(points(2,:), points(3,:), 'r', foreignPoses.s(1,:), foreignPoses.s(2,:), 'c', 'MarkerSize', 5);

