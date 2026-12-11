%%
%% Mini-Auto-Drive
%%
%% SAC Race with 3 opponents s46*.slx
%% delay compensation with delayed actions in obs
%%
%% Copyright (C) 2017-2025, Frank Traenkle
%%
%% frank.traenkle@hs-heilbronn.de, Hochschule Heilbronn, Germany
%%

%% Read in system data
%s31_data;
s71_data;

%% Switch on / off training
P_c_train = false;

cur = 2; % curriculum stage

P_c_deploy0 = false;
P_c_train_continue = (cur > 1);
P_c_moverand = true;
P_c_trackcrash_reward = single(-4);
P_c_leadcrash_reward = single(0);
P_c_lookahead = 6;
switch cur
    case 1        
        P_c_locate_problist = single([ 1 ; 0 ; 0 ; 0 ]);
        P_c_stoptrainingvalue = 105;        
    case 2
        P_c_locate_problist = single([ 1 ; 1 ; 0 ; 0 ]);
        P_c_stoptrainingvalue = 105;
    case 3
        P_c_locate_problist = single([ 1 ; 1 ; 1 ; 1 ]);
        P_c_stoptrainingvalue = 105;
end
P_c_parallel = false;
P_car_display = ~P_c_train;
P_c_workers = 8;

if P_c_train
    P_c_moverand = false;
end

if P_c_train && P_c_parallel
    P_car_display = false;
end

device = "gpu";

%% Agent Data
P_cy_file = 'c46_race_agent';
P_cy_policyfile = 'c46_race_agent_policy.mat';

%% Number of observed cars
P_obs_cnt = 2;

%% Modify Vehicle Dynamics Parameters
% deactivate deadtimes
% P_p_Tt = 0;
% P_p_uTt = P_p_Tt;
% P_p_delta_Tt = P_p_Tt;
% P_cy_delta_Tt = P_p_Tt;
% deactivate deadzone
% P_p_un_friction_neg = 0;
% P_p_un_friction_pos = 0;
% deactivate camera noise
P_p_sstd = 0; % [ m ];
P_p_psistd = deg2rad(0); % [ rad ];

%% Set default reference speed for randomization
P_c_vref1 = single(0);
P_c_laneid1 = uint8(1);
P_c_vref2 = single(0);
P_c_laneid2 = uint8(1);
P_c_vref3 = single(0);
P_c_laneid3 = uint8(1);
P_c_moverand_maxlaneid = 4;
P_c_moverand_dt = 5;

%% Vehicle size for crash detection
P_c_c_1 = 57e-3;
P_c_c_2 = 32e-3;

%%
if P_c_moverand == false
    % move other cars out of the way for ideal line simulation
    xvec0 = [ 0 ; 750e-3 ; 0e-3 ; pi ; 0 ; 0 ; 0 ];
    P_p_xvec1 = xvec0;
    P_p_xvec2 = xvec0;
    P_p_xvec3 = xvec0;
end

%% No 180° track rotate
P_reverse = false;
%% max. ey deviation
P_c_ey_crash = single(0);
P_c_ey_done = single(30e-3);
%% detection range for lead car
P_c_lead_range = single(0.15); % [ m ]


%% Set Control signal limits
P_c_un_max = single(0.3);
P_c_deltan_max = single(0.93);

%% Check if only deployed
if P_c_deploy0 == false
    %% Close figure when in parallel
    if P_car_display == false
        close(1);
    end

    %% Episode config
    numbatchsize = 64;
    numepisodesteps = 128;
    
    P_tend = numepisodesteps * P_dt; % [ s ]
    
    %% Agent
    obslen = 5 + 4 * P_obs_cnt + 3*2; % egoobs + leasobs + delayed actions
    obsInfo = rlNumericSpec([obslen 1], ...
        'LowerLimit', single(-1 * ones(obslen, 1)), ...
        'UpperLimit', single(1 * ones(obslen, 1)), ...
        'DataType', 'single');
    obsInfo.Name = "observations";
    
    % u, delta
    actInfo = rlNumericSpec([2 1], ...
        'LowerLimit', single([ 0.0 ; -1.1]), ...
        'UpperLimit', single([ 1.1 ; 1.1]), ...
        'DataType', 'single');
    actInfo.Name = "actions";
    
    %mdl = "s41_sig_rl_race_sac_only";
    mdl = "s46_sig_rl_race_obsaction";
    blk = mdl + "/Car0/Motion Control Pi Act Delay SAC/Control/Agent/Agent/RL Agent";
    env = rlSimulinkEnv(mdl, blk, obsInfo, actInfo);
    env.ResetFcn = @c41_reset_function;
    
    obsPath = [
        featureInputLayer(obsInfo.Dimension(1), Normalization="none", Name="obs")
        %fullyConnectedLayer(nodes)
        concatenationLayer(1, 2, Name="add")
        fullyConnectedLayer(256)
        reluLayer
        fullyConnectedLayer(128)
        reluLayer
        fullyConnectedLayer(128)
        reluLayer
        fullyConnectedLayer(32)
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
        fullyConnectedLayer(128)
        reluLayer(Name="commonPath")
        ];
    meanPath = [
        fullyConnectedLayer(128, Name="meanFC")
        reluLayer
        fullyConnectedLayer(64)
        reluLayer
        fullyConnectedLayer(32)
        reluLayer
        fullyConnectedLayer(actInfo.Dimension(1), Name="actionMean")
    ];
    stdPath = [    
        fullyConnectedLayer(128, Name="stdFC")
        reluLayer
        fullyConnectedLayer(64)
        reluLayer
        fullyConnectedLayer(32)
        reluLayer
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
        TargetSmoothFactor=10e-3, ...    
        ExperienceBufferLength=1e5, ...
        ResetExperienceBufferBeforeTraining=~P_c_train_continue,...
        MiniBatchSize=numbatchsize, ...
        NumWarmStartSteps=numbatchsize*2, ...
        NumStepsToLookAhead=P_c_lookahead, ... %12, ...
        DiscountFactor=0.99);
    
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
        MaxEpisodes=7000, ...
        MaxStepsPerEpisode=numepisodesteps, ...
        ScoreAveragingWindowLength=50, ...
        Plots="training-progress", ...
        SimulationStorageType="file",...
        StopTrainingCriteria="EvaluationStatistic", ...
        StopTrainingValue=P_c_stoptrainingvalue, ...
        UseParallel=P_c_parallel);
    if P_c_parallel
        trainOpts.ParallelizationOptions.Mode = "async";
    end
    
    %% Train
    if P_c_train
        if P_c_train_continue
            load(P_cy_file);
        end    
        set_param(mdl, 'EnablePacing', 'off'); % disable Simulink packing
        evaluator = rlEvaluator(EvaluationFrequency=128,NumEpisodes=32);
        save_system(mdl);
        trainingStats = train(P_c_agent, env, trainOpts, Evaluator=evaluator);
        save(P_cy_file, 'P_c_agent');
        delete(P_cy_policyfile);
        generatePolicyBlock(P_c_agent, MATFileName=P_cy_policyfile);
    else
        load(P_cy_file);
        P_c_agent.UseExplorationPolicy = false;
    end
end
