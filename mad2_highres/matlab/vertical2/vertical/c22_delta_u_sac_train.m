%%
%% Mini-Auto-Drive
%%
%% Train SAC for steering and pedals
%%
%% Copyright (C) 2024, Frank Traenkle
%%
%% frank.traenkle@hs-heilbronn.de, Hochschule Heilbronn, Germany
%%

%% System data
s01_data;

%% Episode config
numbatchsize = 64;
numepisodesteps = 4 * numbatchsize;

%% Agent file
P_c_file = 'c22_agent.mat';

%% Switch on / off training
P_c_train = false;
P_grid_display = false;
P_car_display = true;
P_reverse = false;
P_enable_enemy = false;

device = "gpu";

if P_c_train
    P_c_deploy = false;
end

%% Deactivate latencies
P_p_uTt = 0;
P_p_delta_Tt = 0;
P_p_output_Tt = 0;

%% Agent
obsInfo = rlNumericSpec([ P_grid_size + 3, 1 ], 'LowerLimit', single(0), 'UpperLimit', single(1), 'DataType', 'single');
obsInfo.Name = "observations";

actInfo = rlNumericSpec([2 1], 'LowerLimit', single(0), 'UpperLimit', single(1.4), 'DataType', 'single');
actInfo.Name = "actions";

mdl = "s21_sig_rl_delta_u";
blk = mdl + "/Car0/Motion Control Lateral Agent/Lateral Control/Variant Subsystem/RL Agent/RL Agent";
env = rlSimulinkEnv(mdl, blk, obsInfo, actInfo);

%features = 8;
nodes = 1024;
nodes2 = 512;
nodes3 = 256;

gridPath = [
    featureInputLayer(obsInfo.Dimension(1), Normalization="none", Name="obs")
    % fullyConnectedLayer(obsInfo.Dimension(1))
    % reluLayer
    concatenationLayer(1, 2, Name="add")
    fullyConnectedLayer(nodes)
    reluLayer
    fullyConnectedLayer(nodes2)
    reluLayer
    fullyConnectedLayer(nodes3)
    reluLayer
    fullyConnectedLayer(1)
    ];
actPath = [
    featureInputLayer(actInfo.Dimension(1), Name="action")
    ];
criticNet = dlnetwork;
criticNet = addLayers(criticNet, gridPath);
criticNet = addLayers(criticNet, actPath);
criticNet = connectLayers(criticNet, "action", "add/in2");

%figure(10); plot(criticNet);
critic1 = rlQValueFunction(initialize(criticNet), ...
    obsInfo, actInfo,...
    ObservationInputNames={"obs"}, ...
    ActionInputNames={"action"});
critic2 = rlQValueFunction(initialize(criticNet), ...
    obsInfo, actInfo,...
    ObservationInputNames={"obs"}, ...
    ActionInputNames={"action"});

commonPath = [
    featureInputLayer(obsInfo.Dimension(1), Normalization="none", Name="obs")
    fullyConnectedLayer(obsInfo.Dimension(1))
    tanhLayer
    fullyConnectedLayer(nodes)
    tanhLayer
    fullyConnectedLayer(nodes2)
    tanhLayer(Name="commonPath")
    ];
meanPath = [
    fullyConnectedLayer(nodes3,Name="meanFC")
    tanhLayer
    fullyConnectedLayer(actInfo.Dimension(1),Name="actionMean")
    ];
stdPath = [
    fullyConnectedLayer(actInfo.Dimension(1),Name="stdFC")
    reluLayer
    softplusLayer(Name="actionStd")
    ];
actorNet = dlnetwork;
actorNet = addLayers(actorNet,commonPath);
actorNet = addLayers(actorNet,meanPath);
actorNet = addLayers(actorNet,stdPath);
actorNet = connectLayers(actorNet,"commonPath","meanFC/in");
actorNet = connectLayers(actorNet,"commonPath","stdFC/in");

actor = rlContinuousGaussianActor(actorNet, obsInfo, actInfo, ...
    ObservationInputNames="obs", ...
    ActionMeanOutputNames="actionMean", ...
    ActionStandardDeviationOutputNames="actionStd");
actor.UseDevice = device;

agentOpts = rlSACAgentOptions( ...
    SampleTime=P_dt, ...
    TargetSmoothFactor=10e-3, ...    
    ExperienceBufferLength=1e6, ...
    ResetExperienceBufferBeforeTraining=true,...
    MiniBatchSize=numbatchsize, ...
    NumWarmStartSteps=numbatchsize*10, ...
    DiscountFactor=0.95); % 0.99);

agentOpts.ActorOptimizerOptions.Algorithm = "adam";
agentOpts.ActorOptimizerOptions.LearnRate = 1e-3; % 1e-4;
agentOpts.ActorOptimizerOptions.GradientThreshold = Inf;

for ct = 1:2
    agentOpts.CriticOptimizerOptions(ct).Algorithm = "adam";
    agentOpts.CriticOptimizerOptions(ct).LearnRate = 5e-3; % 1e-3;
    agentOpts.CriticOptimizerOptions(ct).GradientThreshold = Inf;
end

P_c_agent = rlSACAgent(actor,[critic1,critic2],agentOpts);

trainOpts = rlTrainingOptions(...
    MaxEpisodes=2000, ...
    MaxStepsPerEpisode=numepisodesteps, ...
    ScoreAveragingWindowLength=100, ...
    Plots="training-progress", ...
    SimulationStorageType="file", ...
    StopTrainingCriteria="AverageReward", ...
    StopTrainingValue=120, ...
    UseParallel=false);
%trainOpts.ParallelizationOptions.Mode = "async";
trainOpts.SaveAgentCriteria = "EpisodeReward";
trainOpts.SaveAgentValue = 175;
% 
evaluator = rlEvaluator(EvaluationFrequency=25,NumEpisodes=5);

%% Training
if P_c_train
    % Stage 1: Optimize lap times
    stage = 1;
    env.ResetFcn = @(in)c11_reset_function(in, stage, 5);
    trainResults1 = train(P_c_agent, env, trainOpts, "Evaluator", evaluator);
    % Stage 2: Overtake standing opponent car
    stage = 2;
    env.ResetFcn = @(in)c11_reset_function(in, stage, 5);
    trainOpts.MaxEpisodes = 1000;
    trainOpts.StopTrainingCriteria = "None";
    trainResults2 = train(P_c_agent, env, trainOpts, "Evaluator", evaluator);
    
    save(P_c_file, 'P_c_agent'); % Save agent to file
else    
    load(P_c_file, 'P_c_agent'); % Load agent from file
    P_c_agent.UseExplorationPolicy = false;
    simOptions = rlSimulationOptions(MaxSteps=150);
    simOptions.NumSimulations = 1;
    stage = 2; 
    env.ResetFcn = @(in)c11_reset_function(in, stage, 5);
    experience = sim(P_c_agent, env, simOptions);
end
