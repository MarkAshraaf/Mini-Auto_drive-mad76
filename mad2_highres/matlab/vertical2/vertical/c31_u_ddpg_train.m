%%
%% Mini-Auto-Drive
%%
%% DDPG Speed Control c31
%%
%% Copyright (C) 2017-2025, Frank Traenkle
%%
%% frank.traenkle@hs-heilbronn.de, Hochschule Heilbronn, Germany
%%

%% Read in system data
s71_data;
P_p_Tt = 0; % set input delay to 0
P_p_uTt = P_p_Tt;
P_p_delta_Tt = P_p_Tt;

%% Switch on / off training
P_c_train = false;
P_car_display = true;
device = "gpu";

%% Default target speed
P_c_vref = 0.2;

%% Agent Data
P_c_file = 'c31_u_ddpg_agent';

%% Episode Config
numbatchsize = 64;
numepisodesteps = 128;

P_tend = numepisodesteps * P_dt; % [ s ]
P_c_eint_k = 1; % scaling integral error%
P_c_eint_max = P_c_eint_k * P_p_k; % saturating integral error
P_c_reward_action_gain = 0;
if P_p_Tt > 0
    P_c_reward_action_gain = -0.2;
end
% 
%% Agent
obsInfo = rlNumericSpec([3 1], ...
    'LowerLimit', single([ 0 ; -P_p_k ; -P_c_eint_max ]), ...
    'UpperLimit', single([ P_p_k ; P_p_k ; P_c_eint_max  ]), ...
    'DataType', 'single');
obsInfo.Name = "observations";

actInfo = rlNumericSpec([1 1], 'LowerLimit', single(0), 'UpperLimit', single(1), 'DataType', 'single');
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
critic = rlQValueFunction(criticNet, ...
    obsInfo, actInfo,...
    ObservationInputNames={"obs"}, ...
    ActionInputNames={"action"});

actorNet = [
    featureInputLayer(obsInfo.Dimension(1), Normalization="none", Name="obs")
    % fullyConnectedLayer(nodes)
    % reluLayer
    fullyConnectedLayer(1, Weights=[1 1 1])
    clippedReluLayer(1)
    %tanhLayer
    %scalingLayer(Scale=1, Bias=0.5) % resulting range = [-0.5 ... 1.5]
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
    GradientThreshold=inf);

agentOpts = rlDDPGAgentOptions(...
    SampleTime=P_dt,...
    TargetSmoothFactor=100e-3,...
    ExperienceBufferLength=1e6,...
    ResetExperienceBufferBeforeTraining=true,...
    DiscountFactor=0.99,...
    MiniBatchSize=numbatchsize,...
    NumStepsToLookAhead=1);

% agentOpts.NoiseOptions = rl.option.GaussianActionNoise;
% agentOpts.NoiseOptions.StandardDeviation = 0.05;
% agentOpts.NoiseOptions.StandardDeviationMin = 0.001;
agentOpts.NoiseOptions = rl.option.OrnsteinUhlenbeckActionNoise;
agentOpts.NoiseOptions.StandardDeviation = 0.05;
%agentOpts.NoiseOptions.StandardDeviationMin = 0.001;
agentOpts.NoiseOptions.StandardDeviationDecayRate = 1e-5;

agentOpts.CriticOptimizerOptions = criticOpts;
agentOpts.ActorOptimizerOptions = actorOpts;

P_c_agent = rlDDPGAgent(actor, critic, agentOpts);

trainOpts = rlTrainingOptions(...
    MaxEpisodes=1000,...
    MaxStepsPerEpisode=numepisodesteps,...
    ScoreAveragingWindowLength=50,...
    Plots="training-progress",...
    StopTrainingCriteria="AverageReward",...
    StopTrainingValue=-3,...
    UseParallel=false);

%% Train
if P_c_train
    trainingStats = train(P_c_agent, env, trainOpts);
    save(P_c_file, 'P_c_agent');
else
    load(P_c_file);
end
