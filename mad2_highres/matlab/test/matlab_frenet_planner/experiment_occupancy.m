% 

% load path, and init-frenet-state
experiment_prepare;

result_dir = './results';

mkdir(result_dir);

time_resolutions = [0.01, 0.1, 0.3];

%f = figure('Position', [10 10 1500, 400]);
planner.TerminalStates.Longitudinal = [1.5, 1.6, 1.7];%[0.5, 1, 1.5];
planner.TerminalStates.Lateral = -0.25:0.05:0.25;
planner.TerminalStates.Speed = v_ref;
planner.TerminalStates.Acceleration = 0;
planner.TerminalStates.Time = 1:0.1:3;
planner.FeasibilityParameters.MaxAcceleration = 2.5; % longitudinal acc. [ m/s^2 ]
planner.FeasibilityParameters.MaxCurvature = tan(P_p_delta_max)/P_p_l;
planner.TimeResolution = 0.05; % [ s ]
% initFrenetState = zeros(1, 6);
% initFrenetState(1) = 0; % pos [ m ]
% initFrenetState(2) = v; % v [ m/s ]
% initFrenetState(4) = d; % ey [ m ]
planner.NumSegments = 2; %2
[ traj, idx, cost, flag ] = plan(planner, initFrenetState);

figure;
show(map);
hold on
show(planner,'Trajectory','all');
xlim([1.25, 3]);
ylim([0, 1]);
    