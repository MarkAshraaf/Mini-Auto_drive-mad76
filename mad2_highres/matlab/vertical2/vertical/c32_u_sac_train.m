%%
%% Mini-Auto-Drive
%%
%% SAC Speed Control c32
%%
%% Copyright (C) 2017-2025, Frank Traenkle
%%
%% frank.traenkle@hs-heilbronn.de, Hochschule Heilbronn, Germany
%%

%% Read in system data
s71_data;

%% Switch on / off training
P_c_train = false;
P_car_display = false;
device = "gpu";

%% Default target speed
P_c_vref = 0.2;

%% Agent Data
P_c_file = 'c32_u_sac_agent';

%% Episode config
numbatchsize = 32;
numepisodesteps = 128;

P_tend = numepisodesteps * P_dt; % [ s ]
P_c_eint_k = 1; % scaling integral error%
P_c_eint_max = P_c_eint_k * P_p_k; % saturating integral error
P_c_reward_action_gain = 0;
if P_p_Tt > 0
    P_c_reward_action_gain = 0; %-0.2;
end


%% Agent
obsInfo = rlNumericSpec([3 1], ...
    'LowerLimit', single([0 ; -P_p_k ; -P_c_eint_max ]), ...
    'UpperLimit', single([P_p_k ; P_p_k ; P_c_eint_max  ]), ...
    'DataType', 'single');
obsInfo.Name = "observations";

actInfo = rlNumericSpec([1 1], 'LowerLimit', single(-0.5), 'UpperLimit', single(1.5), 'DataType', 'single');
actInfo.Name = "actions";

mdl = "s31_sig_rl_u";
blk = mdl + "/Car0/Motion Control Pi/Controller/RL Agent";
env = rlSimulinkEnv(mdl, blk, obsInfo, actInfo);
env.ResetFcn = @c31_reset_function;

nodes = 128;

obsPath = [
    featureInputLayer(obsInfo.Dimension(1), Normalization="none", Name="obs")
    %fullyConnectedLayer(nodes)
    concatenationLayer(1, 2, Name="add")
    fullyConnectedLayer(nodes)
    reluLayer
    fullyConnectedLayer(nodes)
    reluLayer
    fullyConnectedLayer(1)
    ];
actPath = [
    featureInputLayer(1, Normalization="none", Name="action")
    %fullyConnectedLayer(nodes, Name="act")
    ];
criticNet = dlnetwork;
criticNet = addLayers(criticNet, obsPath);
criticNet = addLayers(criticNet, actPath);
criticNet = connectLayers(criticNet, "action", "add/in2");
%figure(10); plot(criticNet);

critic1 = rlQValueFunction(initialize(criticNet), ...
    obsInfo, actInfo,...
    ObservationInputNames={"obs"}, ...
    ActionInputNames={"action"}, ...
    UseDevice=device);
critic2 = rlQValueFunction(initialize(criticNet), ...
    obsInfo, actInfo,...
    ObservationInputNames={"obs"}, ...
    ActionInputNames={"action"}, ...
    UseDevice=device);

commonPath = [
    featureInputLayer(obsInfo.Dimension(1), Normalization="none", Name="obs")
    ];
meanPath = [
    fullyConnectedLayer(1, Weights=[1 1 1], Name="meanFC") % Weights=[1 1 1], Bias=0, BiasLearnRateFactor=0,
    scalingLayer(Scale=1, Bias=0, Name="actionMean")    
];
stdPath = [    
    fullyConnectedLayer(nodes, Name="stdFC")
    tanhLayer
    fullyConnectedLayer(nodes)
    tanhLayer
    fullyConnectedLayer(actInfo.Dimension(1))
    softplusLayer(Name="actionStd")
    ];

actorNet = dlnetwork;
actorNet = addLayers(actorNet,commonPath);
actorNet = addLayers(actorNet,meanPath);
actorNet = addLayers(actorNet,stdPath);
actorNet = connectLayers(actorNet,"obs","meanFC/in");
actorNet = connectLayers(actorNet,"obs","stdFC/in");

actor = rlContinuousGaussianActor(actorNet, obsInfo, actInfo, ...
    ObservationInputNames="obs", ...
    ActionMeanOutputNames="actionMean", ...
    ActionStandardDeviationOutputNames="actionStd");
actor.UseDevice = device;

agentOpts = rlSACAgentOptions( ...
    SampleTime=P_dt, ...
    TargetSmoothFactor=100e-3, ...    
    ExperienceBufferLength=1e6, ...
    ResetExperienceBufferBeforeTraining=true,...
    MiniBatchSize=numbatchsize, ...
    NumWarmStartSteps=numbatchsize*2, ...
    DiscountFactor=0.98, ...
    NumStepsToLookAhead=4);

agentOpts.ActorOptimizerOptions.Algorithm = "adam";
agentOpts.ActorOptimizerOptions.LearnRate = 1e-4;
agentOpts.ActorOptimizerOptions.GradientThreshold = Inf;

for ct = 1:2
    agentOpts.CriticOptimizerOptions(ct).Algorithm = "adam";
    agentOpts.CriticOptimizerOptions(ct).LearnRate = 1e-3;
    agentOpts.CriticOptimizerOptions(ct).GradientThreshold = Inf;
end

P_c_agent = rlSACAgent(actor,[critic1,critic2],agentOpts);

trainOpts = rlTrainingOptions(...
    MaxEpisodes=1000, ...
    MaxStepsPerEpisode=numepisodesteps, ...
    ScoreAveragingWindowLength=50, ...
    Plots="training-progress", ...
    SimulationStorageType="file",...
    StopTrainingCriteria="EvaluationStatistic", ...
    StopTrainingValue=-3, ...
    UseParallel=false);
%trainOpts.ParallelizationOptions.Mode = "async";

%% Train
if P_c_train
    evaluator = rlEvaluator(EvaluationFrequency=25,NumEpisodes=5);
    trainingStats = train(P_c_agent, env, trainOpts, Evaluator=evaluator);
    save(P_c_file, 'P_c_agent');
else
    load(P_c_file);
    P_c_agent.UseExplorationPolicy = false;
end