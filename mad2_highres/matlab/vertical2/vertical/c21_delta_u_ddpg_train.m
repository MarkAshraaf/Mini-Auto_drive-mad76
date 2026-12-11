%%
%% Mini-Auto-Drive
%%
%% Train DDPG for steering and pedals
%%
%% Copyright (C) 2024, Frank Traenkle
%%
%% frank.traenkle@hs-heilbronn.de, Hochschule Heilbronn, Germany
%%

%% System date
s01_data;

%% Episode config
numbatchsize = 64;
numepisodesteps = 4 * numbatchsize;

%% Agent file
P_c_file = 'c21_agent.mat';

%% Switch on / off training
P_c_train = true;
P_grid_display = false;
P_car_display = true;
P_reverse = false;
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

actInfo = rlNumericSpec([2 1], 'LowerLimit', single(0), 'UpperLimit', single(1), 'DataType', 'single');
actInfo.Name = "actions";

mdl = "s21_sig_rl_delta_u";
blk = mdl + "/Car0/Motion Control Lateral Agent/Lateral Control/Variant Subsystem/RL Agent/RL Agent";
env = rlSimulinkEnv(mdl, blk, obsInfo, actInfo);
env.ResetFcn = @c11_reset_function;

%features = 8;
nodes = 1024;
nodes2 = 512;
nodes3 = 256;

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
    fullyConnectedLayer(nodes2)
    reluLayer
    fullyConnectedLayer(nodes3)
    reluLayer
    fullyConnectedLayer(1)
    ];
actPath = [
    featureInputLayer(actInfo.Dimension(1), Name="action")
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
    fullyConnectedLayer(nodes2)
    tanhLayer
    fullyConnectedLayer(actInfo.Dimension(1), Bias=0.5*ones(actInfo.Dimension(1),1))
    clippedReluLayer(1)
    %scalingLayer(Scale=[ 0.8 ; 2 ], Bias=[ 0.2 ; -1])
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
    TargetSmoothFactor=20e-3,...
    ExperienceBufferLength=10000,...
    ResetExperienceBufferBeforeTraining=true,...
    DiscountFactor=0.99,...
    MiniBatchSize=numbatchsize,...
    NumStepsToLookAhead=1);

% agentOpts.NoiseOptions = rl.option.GaussianActionNoise;
% agentOpts.NoiseOptions.StandardDeviation = 0.2;
agentOpts.NoiseOptions = rl.option.OrnsteinUhlenbeckActionNoise;
agentOpts.NoiseOptions.StandardDeviation = 0.5;
agentOpts.NoiseOptions.StandardDeviationDecayRate = 1e-4;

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