function [ maneuver, traj, pp ] = mbc_localplan_frenet(carid, poselist, route, track, ManeuverTypePathFollow, ManeuverTypeHalt, P_p_rear_1, P_p_c_1, P_p_c_2)
%#codegen
persistent stateValidator sp notValidCtr;

ds = 0.02;       % grid scale [ m ]
    
pose = poselist(carid+1);
pp = [];

if isempty(stateValidator)
    notValidCtr = 0;
    stateValidator = validatorOccupancyMap;
    stateValidator.Map = binaryOccupancyMap(track.size(1), track.size(2), 1 / ds);
    for i = 1:length(poselist)
        if i ~= carid+1
            otherpose = poselist(i);
            setOccupancy(stateValidator.Map, ...
                [ otherpose.s1 + P_p_rear_1 - 0.5*P_p_c_1 , otherpose.s2 - 1.25 * P_p_c_2 ], ones(ceil(2*P_p_c_2 / ds), ceil(2*P_p_c_1 / ds)));
        end
    end
end
planpose = [ pose.s1 ; pose.s2 ; pose.psi ; 0 ];
if isempty(sp)
    sp = track.center; % fallback spline
else
    x = mbc_spline_get_nearest(sp.breakslen, sp.points, sp.coefs, sp.periodic, [ pose.s1; pose.s2 ]);          
    [ s, sd, sdd, ~ ] = mbc_ppval(sp.breakslen, sp.points(1,:), sp.coefs, x);
    planpose(4) = sign(sd(1)*sdd(2) - sdd(1)*sd(2)) * sqrt(sdd(1)*sdd(1) + sdd(2)*sdd(2)); 
end
sc = updateMap(stateValidator.Map, track, route, planpose(1:2), ds);
dx = track.width*0.2;
time = route.xref / route.vmax;
refpath = referencePathFrenet(sc', 'DiscretizationDistance', 1);
% trajectoryOptimalFrenet.m:430,431 buggy: commented out!!!
planner = trajectoryOptimalFrenet(refpath, stateValidator, 'CostFunction', @(states) (costFunction(refpath, states)));
% @(states) ((states(end,2) >= refpath.Waypoints(end,2) - 0.02) * 10));
%     @(states) ((subsref(cart2frenet(states(end)), struct('type', '()', 'subs', {4})) < 0) * 10)); % @(states) ((states(:,4)' * states(:,4)) / states(end,7))); %, @(states) (sum(states(:,5)) / states(end,7))); % max avg. speed
initFrenetState = cart2frenet(planner, [ planpose(1), planpose(2), planpose(3), planpose(4), route.vmax, 0 ]);
initFrenetState(3) = 0; % d2s/dt2 = 0
planner.TerminalStates.Longitudinal = route.xref; % (route.xref-dx):dx:(route.xref+dx);
planner.TerminalStates.Lateral = [ -dx, dx ]; % left or right lane
planner.TerminalStates.Time = time; %(time-dt):0.5*dt:(time+dt);
planner.TerminalStates.Speed = route.vmax;
planner.TerminalStates.Acceleration = 0; 
planner.FeasibilityParameters.MaxAcceleration = 100; %10; %0.1; %0.3; % [ m/s^2 ]
planner.FeasibilityParameters.MaxCurvature = 3.8; % 3.9952; % tan(P_p_delta_max)/P_p_l [ 1/m ]
planner.TimeResolution = 22e-3; % [ s ]
planner.NumSegments = 2;
planner.DeviationOffset = 0;
traj = [];
maneuverType = ManeuverTypePathFollow;
vmax = route.vmax;
if stateValidator.isStateValid([ planpose(1), planpose(2), planpose(3) ])
    [ traj, index, cost, flag ] = plan(planner, initFrenetState);
end
% figure(3); show(stateValidator.Map); hold on;
% figure(3); show(planner,'Trajectory','all'); hold off;
if isempty(traj)
    notValidCtr = notValidCtr + 1;
    if notValidCtr >= 5
        maneuverType = ManeuverTypeHalt;
        vmax = 0;
    end
else
    len = uint32(size(traj, 1));
    x = cumtrapz(traj(:,7)', traj(:,5)');
    pp = spline(x, traj(:,1:2)');
    sp.breakslen = len;
    sp.points(:,1:len) = [ x; traj(:,1:2)' ];
    if ndims(pp.coefs) == 3
        sp.coefs(1:2:2*(len-1),:) = pp.coefs(1,:,:);
        sp.coefs(2:2:2*(len-1),:) = pp.coefs(2,:,:);
    else
        sp.coefs(1:2*(len-1),:) = pp.coefs;
    end
    sp.periodic = false;
    notValidCtr = 0;
end
maneuver = struct(...
    'vmax', vmax, ...
    'type', maneuverType, ...
    'xManeuverEnd', route.xref, ...
    'lapCount', uint32(0), ...
    'disableLaneMonitor', false, ...
    'isnew', true, ...
    'breakslen', sp.breakslen, ...
    'points', sp.points, ...
    'coefs', sp.coefs, ...
    'segments', sp.segments, ...
    'periodic', sp.periodic);
end

function sc = updateMap(map, track, route, pose, ds)
    x0 = mbc_spline_get_nearest(track.center.breakslen, track.center.points, track.center.coefs, track.center.periodic, pose);
    x = x0:(0.5*ds):(x0+1.2*route.xref);
    sc = mbc_ppval(track.center.breakslen, track.center.points(1,:), track.center.coefs, x);
    sr = mbc_ppval(track.right.breakslen, track.right.points(1,:), track.right.coefs, x);
    setOccupancy(map, [sr(1, :)' sr(2, :)'], ones(length(sr(1, :)), 1));
    sl = mbc_ppval(track.left.breakslen, track.left.points(1,:), track.left.coefs, x);
    setOccupancy(map, [sl(1, :)' sl(2, :)'], ones(length(sl(1, :)), 1));
end

function cost = costFunction(refPath, trajCartStates)
cost = 0;
states = trajCartStates(end, 1:6);
if any(states ~= 1)
    % workaround bug in testing cost function in
    % trajectoryOptimalFrenet:1136
    frenetState = global2frenet(refPath, trajCartStates(end, 1:6));
    cost = (frenetState(4) >= 0) * 10;
end
end