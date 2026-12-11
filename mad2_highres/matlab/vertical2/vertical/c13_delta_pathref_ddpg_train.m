%%
%% Mini-Auto-Drive
%%
%% Train DDPG for steering, use center line
%%
%% Copyright (C) 2024, Frank Traenkle
%%
%% frank.traenkle@hs-heilbronn.de, Hochschule Heilbronn, Germany
%%

%% System date
s01_data;

%% Episode config
numbatchsize = 64;
numepisodesteps = 16 * numbatchsize;

%% Agent file
P_c_file = 'c13_agent.mat';

%% Switch on / off training
P_c_train = false;
P_grid_display = false;
P_car_display = true;
P_reverse = false;
device = "gpu";

if P_c_train
    P_c_deploy = false;
end

%% Agent
obsInfo = rlNumericSpec([ P_grid_sizeQ(2)*P_grid_sizeQ(1) + 2 , 1 ], 'LowerLimit', single(0), 'UpperLimit', single(1), 'DataType', 'single');
obsInfo.Name = "observations";

actInfo = rlNumericSpec([1 1], 'LowerLimit', single(-1), 'UpperLimit', single(1), 'DataType', 'single');
actInfo.Name = "actions";

mdl = "s13_sig_rl_delta_pathref";
blk = mdl + "/Car0/Motion Control Lateral Agent/Lateral Control/Variant Subsystem/RL Agent/RL Agent";
env = rlSimulinkEnv(mdl, blk, obsInfo, actInfo);
env.ResetFcn = @c11_reset_function;

%features = 8;
nodes = 256;

%convLayer = convolution2dLayer(3, features, Stride=1, Padding=3);    

gridPath = [
    %imageInputLayer(obsInfo.Dimension, Normalization="none", Name="obs")
    featureInputLayer(obsInfo.Dimension(1), Normalization="none", Name="obs")
    %convLayer
    %reluLayer
    fullyConnectedLayer(obsInfo.Dimension(1))
    reluLayer
    fullyConnectedLayer(nodes)
    additionLayer(2, Name="add")
    reluLayer
    fullyConnectedLayer(64)
    reluLayer
    fullyConnectedLayer(1)
    ];
actPath = [
    featureInputLayer(1, Name="action")
    fullyConnectedLayer(nodes, Name="act")
    ];
criticNet = layerGraph(gridPath);
criticNet = addLayers(criticNet, actPath);
criticNet = connectLayers(criticNet, "act", "add/in2");
criticNet = dlnetwork(criticNet);
%figure(10); plot(criticNet);
critic = rlQValueFunction(criticNet, ...
    obsInfo, actInfo,...
    ObservationInputNames={"obs"}, ...
    ActionInputNames={"action"});

actorNet = [
    %imageInputLayer(obsInfo.Dimension, Normalization="none", Name="obs")
    featureInputLayer(obsInfo.Dimension(1), Normalization="none", Name="obs")
    %convLayer
    fullyConnectedLayer(obsInfo.Dimension(1))
    tanhLayer
    fullyConnectedLayer(nodes)
    tanhLayer
    fullyConnectedLayer(1, Bias=0.5)
    clippedReluLayer(1)
    scalingLayer(Scale=2, Bias=-1)
    ];
actorNet = dlnetwork(actorNet);
actor = rlContinuousDeterministicActor(actorNet, ...
    obsInfo,actInfo, ...
    ObservationInputNames={"obs"});
actor.UseDevice = device;

criticOpts = rlOptimizerOptions( ...
    LearnRate=1e-3, ...
    GradientThreshold=inf);
actorOpts = rlOptimizerOptions( ...
    LearnRate=1e-4, ...
    GradientThreshold=Inf);

agentOpts = rlDDPGAgentOptions(...
    SampleTime=P_dt,...
    TargetSmoothFactor=300e-3,...
    ExperienceBufferLength=10000,...
    ResetExperienceBufferBeforeTraining=true,...
    DiscountFactor=0.999,...
    MiniBatchSize=numbatchsize,...
    NumStepsToLookAhead=1);

% agentOpts.NoiseOptions = rl.option.GaussianActionNoise;
% agentOpts.NoiseOptions.StandardDeviation = 0.2;
agentOpts.NoiseOptions = rl.option.OrnsteinUhlenbeckActionNoise;
agentOpts.NoiseOptions.StandardDeviation = 0.1;
agentOpts.NoiseOptions.StandardDeviationDecayRate = 1e-6;

agentOpts.CriticOptimizerOptions = criticOpts;
agentOpts.ActorOptimizerOptions = actorOpts;

P_c_agent = rlDDPGAgent(actor, critic, agentOpts);

trainOpts = rlTrainingOptions(...
    MaxEpisodes=5000,...
    MaxStepsPerEpisode=numepisodesteps,...
    ScoreAveragingWindowLength=20,...
    Plots="training-progress",...
    StopTrainingCriteria="AverageReward",...
    StopTrainingValue=0.92*numepisodesteps,...
    UseParallel=false);
%trainOpts.ParallelizationOptions.Mode = "async";

% 
if P_c_train
    trainingStats = train(P_c_agent, env, trainOpts);
    save(P_c_file, 'P_c_agent');
else
    load(P_c_file, 'P_c_agent');
end