%% Print all planned trajectories

% load path, and init-frenet-state
experiment_prepare;

result_dir = './results';

mkdir(result_dir);

%f = figure('Position', [10 10 1500, 400]);
planner.TerminalStates.Longitudinal = [1.0, 1.5];
planner.TerminalStates.Lateral = [-0.2, -0.1, 0, 0.1, 0.2];
planner.TerminalStates.Time = [1, 1.5];
planner.TerminalStates.Speed = 1.0;
planner.TerminalStates.Acceleration = 0;
planner.FeasibilityParameters.MaxAcceleration = 2.5; % longitudinal acc. [ m/s^2 ]
planner.FeasibilityParameters.MaxCurvature = tan(P_p_delta_max)/P_p_l;
planner.TimeResolution = 0.01; % [ s ]
% initFrenetState = zeros(1, 6);
% initFrenetState(1) = 0; % pos [ m ]
% initFrenetState(2) = v; % v [ m/s ]
% initFrenetState(4) = d; % ey [ m ]
planner.NumSegments = 1; %2
[ traj, idx, cost, flag ] = plan(planner, initFrenetState);

f = figure;
show(map);
hold on
show(planner,'Trajectory','all');
title('Trajectory set');
xlim([1.25, 3]);
ylim([0, 1]);

fig_fn = fullfile(result_dir, 'trajectory-set.png');
    
saveas(f, fig_fn);