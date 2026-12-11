s7_data;
carid = 0;
% pose.s1 = 0.4;
% pose.s2 = 0.3;
% pose.psi = 0;
pose.s1 = 0.8;
pose.s2 = 0.2;
pose.psi = 0;
% pose.s1 = 2.5;
% pose.s2 = 0.4;
% pose.psi = deg2rad(90);
% pose.s1 = 2.4;
% pose.s2 = 0.4;
% pose.psi = deg2rad(80);
route.vmax = 1.0;
route.xref = 1.2;

otherpose.s1 = P_p_s11;
otherpose.s2 = P_p_s21;
otherpose.psi = P_p_psi1;

poselist = [ pose ; otherpose ];

%[ man, traj ] = mbc_localplan_frenet(pose, route, P_track, ManeuverTypePathFollow);
[ man, traj, pp ] = mbc_localplan_frenet(carid, poselist, route, P_track, ManeuverTypePathFollow, P_p_rear_1, P_p_c_1, P_p_c_2);
figure(1); plot(man.points(2,1:man.breakslen), man.points(3,1:man.breakslen), 'r.');
w  = mbc_spline_get_reference([ 2.2; 0.4 ], man.breakslen, man.points, man.coefs, ...
    man.periodic, 0, 0);
quiver(w(3), w(4), cos(w(2)), sin(w(2)), 'y'); 

if ~isempty(traj)
    vavg = mean(traj(:,5));
    figure(2); clf; plot(traj(:,7), traj(:,5), 'b'); grid on; hold on;
    plot(traj(:,7), ones(length(traj(:,7)), 1) * vavg, 'r');
    legend('v / m/s', 'vavg / m/s');
end
