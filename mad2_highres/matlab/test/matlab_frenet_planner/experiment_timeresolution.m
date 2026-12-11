%% Analyze the impact of `TimeResolution` parameter

% load path, and init-frenet-state
experiment_prepare;

result_dir = './results';

mkdir(result_dir);

time_resolutions = [0.01, 0.1, 0.3];

f = figure('Position', [10 10 1500, 400]);

for i=1:length(time_resolutions)
    
    tr = time_resolutions(i);

    planner.TerminalStates.Longitudinal = [0.7, 1.0, 1.5];%[0.5, 1, 1.5];
    planner.TerminalStates.Lateral = [-0.2, -0.1, 0, 0.1, 0.2];
    planner.TerminalStates.Speed = v_ref;
    planner.TerminalStates.Acceleration = 0;
    planner.TerminalStates.Time = [1];
    planner.FeasibilityParameters.MaxAcceleration = 10*2.5; % longitudinal acc. [ m/s^2 ]
    planner.FeasibilityParameters.MaxCurvature = tan(P_p_delta_max)/P_p_l;
    planner.TimeResolution = tr; % [ s ]
    % initFrenetState = zeros(1, 6);
    % initFrenetState(1) = 0; % pos [ m ]
    % initFrenetState(2) = v; % v [ m/s ]
    % initFrenetState(4) = d; % ey [ m ]
    planner.NumSegments = 1; %2
    [ traj, idx, cost, flag ] = plan(planner, initFrenetState);

    subplot(1, length(time_resolutions), i);
    show(map);
    hold on
    show(planner,'Trajectory','all');
    xlim([1.25, 3]);
    ylim([0, 1]);
    
    title(sprintf('planner.TimeResolution = %.2fs', tr));
end

fig_fn = fullfile(result_dir, 'TimeResolution.png');
    
saveas(f, fig_fn);
    