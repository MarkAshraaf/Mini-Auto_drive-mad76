%%
%% Mini-Auto-Drive
%%
%% SAC Path Optimization c37
%%
%% Copyright (C) 2017-2025, Frank Traenkle
%%
%% frank.traenkle@hs-heilbronn.de, Hochschule Heilbronn, Germany
%%

%% Read in system data
%s31_data;
s71_data;

%% Modify Vehicle Dynamics Parameters
% deactivate deadtimes
P_p_uTt = 0;
P_p_output_Tt = 0;
P_p_Tt = 0;
% deactivate deadzone
P_p_un_friction_neg = 0;
P_p_un_friction_pos = 0;
% deactivate camera noise
P_p_sstd = 0; % [ m ];
P_p_psistd = deg2rad(0); % [ rad ];

%% Set default reference speed
P_c_vref = single(0.1);
P_c_pedals = single(0.1);
%% No 180° track rotate
P_reverse = false;
%% max. ey deviation
P_c_ey_crash = single(0.95);

%% Switch on / off training
P_c_train = true;
P_c_parallel = false;
P_car_display = true;
device = "gpu";

%% Lateral Agent Data
P_cy_file = ['c37_delta_path_sac_agent'];

%% Episode config
numbatchsize = 32;
numepisodesteps = 512;

P_tend = numepisodesteps * P_dt; % [ s ]


%% Agent
% wxnorm
obsInfo = rlNumericSpec([4 1], ...
    'LowerLimit', single([ -1 ; -1 ; -1 ; -1 ]), ...
    'UpperLimit', single([ 1 ; 1 ; 1 ; 1 ]), ...
    'DataType', 'single');
obsInfo.Name = "observations";

% u, delta
actInfo = rlNumericSpec([1 1], ...
    'LowerLimit', single([ -1.1]), ...
    'UpperLimit', single([ 1.1]), ...
    'DataType', 'single');
actInfo.Name = "actions";

mdl = "s37_sig_rl_delta_path";
blk = mdl + "/Car0/Motion Control No ACC/Control/Agent/RL Agent";
env = rlSimulinkEnv(mdl, blk, obsInfo, actInfo);
env.ResetFcn = @c37_reset_function;

obsPath = [
    featureInputLayer(obsInfo.Dimension(1), Normalization="none", Name="obs")
    %fullyConnectedLayer(nodes)
    concatenationLayer(1, 2, Name="add")
    fullyConnectedLayer(512)
    reluLayer
    fullyConnectedLayer(256)
    reluLayer
    fullyConnectedLayer(128)
    reluLayer
    fullyConnectedLayer(1)
    ];
actPath = [
    featureInputLayer(actInfo.Dimension(1), Normalization="none", Name="action")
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
    ActionInputNames={"action"});
critic1.UseDevice = device;
critic2 = rlQValueFunction(initialize(criticNet), ...
    obsInfo, actInfo,...
    ObservationInputNames={"obs"}, ...
    ActionInputNames={"action"});
critic2.UseDevice = device;

commonPath = [
    featureInputLayer(obsInfo.Dimension(1), Normalization="none", Name="obs")
    fullyConnectedLayer(512)
    tanhLayer
    fullyConnectedLayer(256)
    tanhLayer(Name="commonPath")
    ];
meanPath = [
    fullyConnectedLayer(128, Name="meanFC")
    tanhLayer
    fullyConnectedLayer(actInfo.Dimension(1), Name="actionMean")
];
stdPath = [    
    fullyConnectedLayer(128, Name="stdFC")
    tanhLayer
    fullyConnectedLayer(actInfo.Dimension(1))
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
    TargetSmoothFactor=100e-3, ...    
    ExperienceBufferLength=1e6, ...
    ResetExperienceBufferBeforeTraining=true,...
    MiniBatchSize=numbatchsize, ...
    NumWarmStartSteps=numbatchsize*2, ...
    NumStepsToLookAhead=24, ...
    DiscountFactor=0.9995);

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
    MaxEpisodes=10000, ...
    MaxStepsPerEpisode=numepisodesteps, ...
    ScoreAveragingWindowLength=50, ...
    Plots="training-progress", ...
    SimulationStorageType="file",...
    StopTrainingCriteria="EvaluationStatistic", ...
    StopTrainingValue=1000, ...
    UseParallel=P_c_parallel);
if P_c_parallel
    trainOpts.ParallelizationOptions.Mode = "async";
end

%% Train
if P_c_train
    evaluator = rlEvaluator(EvaluationFrequency=25,NumEpisodes=5);
    trainingStats = train(P_c_agent, env, trainOpts, Evaluator=evaluator);
    save(P_cy_file, 'P_c_agent');
else
    load(P_cy_file);
    P_c_agent.UseExplorationPolicy = false;
end
