function [ maneuver, traj, flag ] = mbc_localplan_frenet(pose, route, max_breakslen, vInit, track, ManeuverTypePathFollow)
%#codegen


persistent map stateValidator sp;

if isempty(map)
    map = Mbc.Map(track);
    stateValidator = validatorOccupancyMap;
    stateValidator.Map = map.om;
end
if isempty(sp)
    planpose = [ pose.s1 ; pose.s2 ];
    sp = map.track.center;
else
    x = mbc_spline_get_nearest(sp.breakslen, sp.points, sp.coefs, sp.periodic, [ pose.s1; pose.s2 ]);          
    [ planpose, ~, ~, ~ ] = mbc_ppval(sp.breakslen, sp.points(1,:), sp.coefs, x);
end
[ sc, ~, kappa ] = map.update(route, planpose);
dx = 0.1;

time = route.xref / ((vInit + route.vmax)/2);

dt = 0.3 * time;
delta_t = time + dt;
resolution = delta_t / (max_breakslen - 1);

refpath = referencePathFrenet(sc', 0.005);
% trajectoryOptimalFrenet.m:430,431 buggy: commented out!!!
planner = trajectoryOptimalFrenet(refpath, stateValidator, 'CostFunction', @(states) (sum(states(:,5)) / states(end,7))); %@(states) ((states(:,4)' * states(:,4)) / states(end,7))); %, @(states) (sum(states(:,5)) / states(end,7))); % max avg. speed
initFrenetState = cart2frenet(planner, [ pose.s1, pose.s2, pose.psi, kappa, vInit, 0 ]);
initFrenetState(3) = 0; % d2s/dt2 = 0
planner.TerminalStates.Longitudinal = route.xref; % (route.xref-dx):dx:(route.xref+dx);
planner.TerminalStates.Lateral = -track.width*0.25:dx:track.width*0.25;
planner.TerminalStates.Time = time-dt : 0.1*dt : time+dt; % delta_t; %delta_t; %0.1 : 0.01 : time; %delta_t; % time-dt : 0.1*dt : time+dt;
planner.TerminalStates.Speed = route.vmax;
planner.TerminalStates.Acceleration = 0; 
planner.FeasibilityParameters.MaxAcceleration = 100; %10; %0.1; %0.3; % [ m/s^2 ]
planner.FeasibilityParameters.MaxCurvature = 3.8045; % P_p_delta_max/P_p_l [ 1/m ]
%planner.TimeResolution = 20e-3; % [ s ]
planner.TimeResolution = resolution;
planner.NumSegments = 2; % to pull out into the reference route again
planner.DeviationOffset =  0.0;
traj = [];
flag = 1; % flag if feasible trajectory exists (0 yes, 1 no)
if stateValidator.isStateValid([ pose.s1, pose.s2, pose.psi ])
    [ traj, index, cost, flag] = plan(planner, initFrenetState);
end
% figure(3); show(map.om); hold on;
% figure(3); show(planner,'Trajectory','all');
if ~isempty(traj)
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
end
maneuver = struct(...
    'vmax', route.vmax, ...
    'type', ManeuverTypePathFollow, ...
    'xManeuverEnd', route.xref, ...
    'lapCount', uint32(0), ...
    'disableLaneMonitor', false, ...
    'isnew', true, ...
    'breakslen', sp.breakslen, ...
    'points', sp.points, ...
    'coefs', sp.coefs, ...
    'segments', sp.segments, ...
    'periodic', sp.periodic);

traj = single(traj);
end