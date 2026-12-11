%& 
% Simulate Frenet-Planner for several steps and save each iteration step as an image
% into `result_dir`

% load path, and init-frenet-state
experiment_prepare;

result_dir = './results/discontinuous';

mkdir(result_dir);
v_ref = 0.9;
planner.TerminalStates.Longitudinal = P_planning_distance:0.25:P_planning_distance*2;
planner.TerminalStates.Lateral = (-P_width/2):0.1:(P_width/2);
planner.TerminalStates.Speed = v_ref;
planner.TerminalStates.Acceleration = 0;
planner.TerminalStates.Time = 0.5:0.5:2;
planner.FeasibilityParameters.MaxAcceleration = 3; % longitudinal acc. [ m/s^2 ]
planner.FeasibilityParameters.MaxCurvature = tan(P_p_delta_max)/P_p_l;
planner.TimeResolution = 0.05;


planner.NumSegments = 2; %2

T = 0.1;
a = 1.3;

t = 0:T:3;

s1 = P_p_s10;
s2 = P_p_s20;
psi = P_p_psi0;

for i=1:length(t)
    
    initFrenetState = cart2frenet(planner, [s1, s2, psi, 0, 0, a]);
    [ traj, idx, cost, flag ] = plan(planner, initFrenetState);
    
    % drive in s1 direction
    s1 = s1 + 0.5*a*T^2;
    
    f = figure;
    show(map);
    hold on
    show(planner,'Trajectory','all');
    xlim([1.0, 3]);
    ylim([0, 1.5]);
    
    title(sprintf('t=%.2fs', t(i)));
    fig_fn = fullfile(result_dir, sprintf('%.2fs.png', t(i)));
    saveas(f, fig_fn);
    close(f);
end
    