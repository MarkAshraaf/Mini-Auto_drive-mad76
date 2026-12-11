%%
%% Mini-Auto-Drive MAD76
%%
%% Train SAC for steering and pedals
%%
%% Copyright (C) 2024, Frank Traenkle and Mattis Ritter
%%
%% frank.traenkle@hs-heilbronn.de, Hochschule Heilbronn, Germany
%% mritter@stud.hs-heilbronn.de, Hochschule Heilbronn, Germany
%%
clear all;

%% System data
s72_data;

%% Episode config
numbatchsize = 64;
numepisodesteps = 4 * numbatchsize;

%% Agent file
P_c_file = 'c71_agent_260312.mat';

%% Switch on / off training
P_c_train = true;
P_grid_display = false;
P_car_display = false;
P_reverse = false;

%% Deactivate latencies
P_p_uTt = 0;
P_p_delta_Tt = 0;
P_p_output_Tt = 0;
P_cy_delta_Tt = 0;
Tt = 0;
P_p_Tt = 0;

device = "gpu";

if P_c_train
    P_c_deploy = false;
end

if P_c_train
    %% Agent
    obsInfo = rlNumericSpec([ P_grid_size + 5, 1 ], 'LowerLimit', single(-1), 'UpperLimit', single(1), 'DataType', 'single');
    obsInfo.Name = "observations";
    
    actInfo = rlNumericSpec([2 1], 'LowerLimit', single([P_pedals_min; P_steering_min]),...
        'UpperLimit', single([P_pedals_max; P_steering_max]), 'DataType', 'single');
    actInfo.Name = "actions";
    
    mdl = "s72_sig_rl";
    blk = mdl + "/Car0/Motion Control Lateral Agent/Lateral Control/Variant Subsystem/RL Agent/RL Agent";
    env = rlSimulinkEnv(mdl, blk, obsInfo, actInfo);
    
    P_c_agent = create_agent(obsInfo, actInfo, device, P_dt, numbatchsize);
    
    trainOpts = rlTrainingOptions(...
        MaxEpisodes=1500, ...
        MaxStepsPerEpisode=128, ...
        ScoreAveragingWindowLength=100, ...
        Plots="training-progress", ...
        SimulationStorageType="file", ...
        StopTrainingCriteria="None", ...
        StopTrainingValue="None", ...
        UseParallel=false);
    % trainOpts.ParallelizationOptions.Mode = "async";
    % trainOpts.SaveAgentCriteria = "EpisodeReward";
    % trainOpts.SaveAgentValue = 100;
    
    evaluator = rlEvaluator(EvaluationFrequency=50,NumEpisodes=3);
    %% Training
    % Stage 1: Optimize lap times
    stage = 1;
    env.ResetFcn = @(in)c72_reset_function(in, stage);
    trainResults1 = train(P_c_agent, env, trainOpts, "Evaluator", evaluator);
    % % Stage 2: Overtake standing opponent car
    % stage = 2;
    % P_c_ccrash = -20; %
    % env.ResetFcn = @(in)c72_reset_function(in, stage);
    % trainOpts.MaxEpisodes = 300;
    % trainOpts.StopTrainingCriteria = "AverageSteps";
    % trainOpts.StopTrainingValue = 125;
    % trainResults2 = train(P_c_agent, env, trainOpts, "Evaluator", evaluator);
    % Stage 3: Overtake three standing opponent car
    stage = 3;
    env.ResetFcn = @(in)c72_reset_function(in, stage);
    trainOpts.MaxEpisodes = 1000;
    % trainOpts.StopTrainingCriteria = "AverageSteps";
    % trainOpts.StopTrainingValue = 126;
    trainResults3 = train(P_c_agent, env, trainOpts, "Evaluator", evaluator);
    % % Stage 4: Overtake one car with v = [0.2, 0.4] that is following 
    % % a lane (center, right or left)
    % stage = 4;
    % env.ResetFcn = @(in)c72_reset_function(in, stage);
    % trainOpts.MaxEpisodes = 500;
    % trainOpts.MaxStepsPerEpisode = 256;
    % trainOpts.StopTrainingCriteria = "AverageSteps";
    % trainOpts.StopTrainingValue = 252;
    % trainResults4 = train(P_c_agent, env, trainOpts, "Evaluator", evaluator);
    % % Stage 5: Overtake one car with v = [0.2, 0.4] that is following 
    % a lane (center, right or left)
    stage = 5;
    env.ResetFcn = @(in)c72_reset_function(in, stage);
    trainOpts.MaxEpisodes = 2500;
    trainOpts.MaxStepsPerEpisode = 300;
    % trainOpts.StopTrainingCriteria = "AverageSteps";
    % trainOpts.StopTrainingValue = 292;
    trainResults5 = train(P_c_agent, env, trainOpts, "Evaluator", evaluator);

    save(P_c_file, 'P_c_agent'); % Save agent to file
%% Simulation
else    
    load(P_c_file, 'P_c_agent'); % Load agent from file
    obsInfo = P_c_agent.ObservationInfo;
    obsInfo.Name = "observations";
    actInfo = P_c_agent.ActionInfo;
    actInfo.Name = "actions"; 
    mdl = "s72_sig_rl";
    blk = mdl + "/Car0/Motion Control Lateral Agent/Lateral Control/Variant Subsystem/RL Agent/RL Agent";
    env = rlSimulinkEnv(mdl, blk, obsInfo, actInfo);
    
    P_c_agent.UseExplorationPolicy = false;
    simOptions = rlSimulationOptions(MaxSteps=500);
    simOptions.NumSimulations = 1;
    stage = 5;
    env.ResetFcn = @(in)c72_reset_function(in, stage);
    experience = sim(P_c_agent, env, simOptions);
end