%%
%% Mini-Auto-Drive
%%
%% Parameters p11 for lateral control agent
%%
%% Copyright (C) 2024, Frank Traenkle
%%
%% frank.traenkle@hs-heilbronn.de, Hochschule Heilbronn, Germany
%%

%% System date
s01_data;

%% Episode config
numbatchsize = 64;
numepisodesteps = 3 * numbatchsize;


%% Switch on / off training
P_c_train = false;
P_grid_display = true;
device = "gpu";

%% Agent
numObservations = P_grid_size;
obsInfo = rlNumericSpec([numObservations 1], 'LowerLimit', uint8(0), 'UpperLimit', uint8(1), 'DataType', 'uint8');
obsInfo.Name = "observations";

discreteSteerAngles = single(-1 : 0.05 : 1);
actInfo = rlFiniteSetSpec(num2cell(discreteSteerAngles));
actInfo.Name = "actions";
numActions = numel(actInfo.Elements);

mdl = "s11_sig_rl_delta";
blk = mdl + "/Car0/Motion Control Lateral Agent/Lateral Control/RL Agent";
env = rlSimulinkEnv(mdl, blk, obsInfo, actInfo);
env.ResetFcn = @c11_reset_function;

nodes = numObservations;

criticNet = [
    featureInputLayer(numObservations)
    fullyConnectedLayer(numObservations)
    reluLayer
    fullyConnectedLayer(nodes)
    reluLayer
    fullyConnectedLayer(1)
    ];
criticNet = dlnetwork(criticNet);
summary(criticNet)
critic = rlValueFunction(criticNet, obsInfo);
critic.UseDevice = device;

actorNet = [
    featureInputLayer(numObservations)
    fullyConnectedLayer(numObservations)
    tanhLayer
    fullyConnectedLayer(nodes)
    tanhLayer
    fullyConnectedLayer(numActions)
    softmaxLayer
    ];
actorNet = dlnetwork(actorNet);
summary(actorNet)
actor = rlDiscreteCategoricalActor(actorNet,obsInfo,actInfo);
actor.UseDevice = device;

criticOptions = rlOptimizerOptions( ...
    LearnRate=5e-4, ...
    GradientThreshold=1);
actorOptions = rlOptimizerOptions( ...
    LearnRate=5e-4, ...
    GradientThreshold=1);

agentOpts = rlPPOAgentOptions(...
    SampleTime=P_dt,...
    ActorOptimizerOptions=actorOptions,...
    CriticOptimizerOptions=criticOptions,...
    ExperienceHorizon=numbatchsize*12,... %200,... % ???
    ClipFactor=0.2,... 
    EntropyLossWeight=0.0,...
    MiniBatchSize=numbatchsize,...
    NumEpoch=10,...
    AdvantageEstimateMethod="gae",...
    GAEFactor=0.95,...
    DiscountFactor=0.995);

P_c_agent = rlPPOAgent(actor, critic, agentOpts);

trainOpts = rlTrainingOptions(...
    MaxEpisodes=10000,...
    MaxStepsPerEpisode=numepisodesteps,...
    ScoreAveragingWindowLength=50,...
    Plots="training-progress",...
    StopTrainingCriteria="AverageReward",...
    StopTrainingValue=0.9*numepisodesteps,...
    UseParallel=false);


if P_c_train
    trainingStats = train(P_c_agent, env, trainOpts);
    save(P_c_file, 'P_c_agent');
else
    load(P_c_file, 'P_c_agent');
end
