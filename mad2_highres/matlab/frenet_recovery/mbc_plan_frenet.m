function [breakslen, traj_out, flag] = ...
    mbc_plan_frenet( v_ref, reference_path, vehicle_state, og, delta_steering, trig_stop, trig_degr,...
    P_planner_config, P_p_l)
% MBC_PLAN_FRENET  Given current vehicle pose, reference path (i.e. global path) and occupancy
% grid calculate an jerk optimal local path as a spline.
%
% Args:
%   reference_path (SPLINE-Bus): reference path, i.e. center line
%   vehicle_state (CAROUTPUTSEXT-Bus): vehicle pose
%   vehicle_state (CARINPUTS-Bus): vehicle inputs (incl. steering angle)
%   og (OCCUPANCYGRID-Bus): current occupancy grid
%   vref (double): reference velocity
%   maneuver_type_in, xManeuverEnd_in: maneuver configuration (see MANEUVER-Bus definition)
%   P_planner_config (struct): frenet-planner configuration
%   P_p_delta_max (double): max steering angle
%   P_p_l (double): length of the vehicle (front to rear axle distance)
%#codegen

    
    %% Read vehicle state
    s1 = vehicle_state.s1;
    s2 = vehicle_state.s2;
    v = vehicle_state.v;
    psi = vehicle_state.psi;
    
    traj_out = zeros(100,7);

    %% Define states (for failure mode)
    persistent prev_breakslen; %prev_points prev_coefs prev_segments;

    %% velocity handling
    if v < 0
        v = 0.0;
    end
    
    if(trig_degr)
        v_ref = v_ref/2;
    end
    
    %% falls trig_stop true Fzg zum Stillstand bringen
    if (trig_stop)
        v_ref = 0;   
    end
    
    %% Extract global route coordinates and features
    center_line_pts = reference_path.points(1:3, 1:reference_path.breakslen);
    route_length = center_line_pts(1, end);
    is_periodic = reference_path.periodic;
    max_planning_distance = P_planner_config.long_max;
    refPath = center_line_pts(2:3, 1:end-1)';
    
    %% Read occupancy grid
    map = binaryOccupancyMap(og);
    stateValidator = validatorOccupancyMap;
    stateValidator.Map = map;
    
    %% Instantiate planner algo
    planner = trajectoryOptimalFrenet(refPath, stateValidator);
 
    %%if (counter == 0 || counter == 10)
        
        %% Fill initial state
        %kappa = tan(delta_steering)/P_p_l;
        a = 0; % assumption, velocity-controller is in steady-state, dv/dt = 0
        kappa = 0;
        initFrenetState = cart2frenet(planner, [s1, s2, psi, kappa, v, a]);

        % in order to avoid small negative values (noise from locate-node)
        if v < 0.01
            initFrenetState(end) = 0;
        end

        %% Expand path in case course is periodic
        s_current = initFrenetState(1);
        if ((s_current > (route_length - max_planning_distance - 0.5)) && is_periodic)
            % recalculate `refPath` in case near the end of periodic path
            [~, s_current_index] = min(abs(s_current - center_line_pts(1, :)));
            refPath = center_line_pts(2:3, s_current_index-1:end-1)';
            refPath = [refPath ; center_line_pts(2:3, 1:s_current_index-2)'];
            planner = trajectoryOptimalFrenet(refPath, stateValidator);
            initFrenetState = cart2frenet(planner, [s1, s2, psi, kappa, v, a]);
        end

        %% Configuration

        % longitudinal
        long_step = P_planner_config.long_step;
        long_min = P_planner_config.long_min;
        long_max = P_planner_config.long_max;
        planner.TerminalStates.Longitudinal = ...
            long_min:long_step:long_max;

        % lateral
        lat_step = P_planner_config.lat_step;
        lat_min = P_planner_config.lat_min;
        lat_max = P_planner_config.lat_max;
        planner.TerminalStates.Lateral = lat_min:lat_step:lat_max;

        % temporal
        time_step = P_planner_config.time_step;
        time_min = P_planner_config.time_min;
        time_max = P_planner_config.time_max;
        planner.TerminalStates.Time = time_min:time_step:time_max;

        planner.TerminalStates.Speed = v_ref;
        planner.TerminalStates.Acceleration = 0;

        planner.FeasibilityParameters.MaxAcceleration = P_planner_config.MaxAcceleration; % acc. [ m/s^2 ]
        planner.FeasibilityParameters.MaxCurvature = P_planner_config.MaxCurvature; % [ 1/m ]
        planner.TimeResolution = P_planner_config.TimeResolution; % [ s ]
        planner.NumSegments = P_planner_config.NumSegments; % to pull out into the reference route again
        planner.DeviationOffset =  P_planner_config.DeviationOffset;

        %% Plan step
        % bei Trigger hier einsetzen, ist das möglich?
        [ traj, ~, ~, flag] = plan(planner, initFrenetState);
        % flag an 4. Stelle

        %%counter = counter + 1;
        
    %%end    
   
    
    %P_max_breakslen = 968;
    %coefs = zeros(2*P_max_breakslen, 4);
    %points = zeros(3, P_max_breakslen);
    %segments = uint32(zeros(1, P_max_breakslen));
    
    %%if (trig_recompute)
       %%[ traj, ~, ~, flag] = plan(planner, initFrenetState);
       %%counter = 0;
        % Idee:
        % evtl. Planner erneut konfigurieren über P_planner_config_alt1
        % erneut plan ausführen:
        % [ traj, ~, ~, flag] = plan(planner, initFrenetState);
        % bei flag = 0, planner auf ursprüngliche Konfiguration
        % zurücksetzen
        % Alt.: while flag=1 Konfiguration abändern und countern, nach
        % gewisser Zeit/Anz. Versuchen Not-Halt
    %%end
 
    if ~isempty(traj)
        %% fit a spline to calculated trajectory (we will ignore time)
        n_points_traj = size(traj, 1);
        
        traj_t = traj(:,7);
        traj_v = traj(:,5);
        
        % calculate arc length based on time and velocity
        path_vector = cumtrapz(traj_t, traj_v);
        
        traj_cartesian_coords = traj(:, 1:2)';
        
        pp = spline(path_vector(:, 1), traj_cartesian_coords);

        pts = zeros(3, n_points_traj);
        pts(1, :) = path_vector;
        pts(2:3, :) = traj_cartesian_coords;

        %% fill spline message
        breakslen = uint32(n_points_traj);
        traj_out(1:breakslen, :) = traj;
        
%         num_spline_segments = size(pp.coefs, 2);
%         
%         coefs(1:2:2*num_spline_segments,:) = pp.coefs(1, :, :);
%         coefs(2:2:2*num_spline_segments,:) = pp.coefs(2, :, :);
% 
%         points(:,1:n_points_traj) = pts;
        
        %type = maneuver_type_in;
        %xManeuverEnd = xManeuverEnd_in;
        
        % save planned trajectory
        prev_breakslen = breakslen;
        %prev_coefs = coefs;
        %prev_points = points;
        %prev_segments = segments;
    else
        if isempty(prev_breakslen)
            % in case we cannot plan in the first iteration
            prev_breakslen = uint32(10);
            %prev_coefs = zeros(2*P_max_breakslen, 4);
            %prev_points = zeros(3, P_max_breakslen);
            %prev_segments = uint32(zeros(1, P_max_breakslen));
        end
        
        % In case planner couldn't plan, output previosly planned
        % trajectory with type=PARK and stop in the end of the trajectory
        breakslen = prev_breakslen;
        %coefs = prev_coefs;
        %points = prev_points;
        %segments = prev_segments;
        
        %type = uint8(0); % 1 := parking
        %xManeuverEnd = prev_points(1,end);
    end
    
    
end
