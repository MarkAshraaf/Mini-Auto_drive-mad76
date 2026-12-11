%%
%% Mini-Auto-Drive
%%
%% SAC Race with 3 opponents c44*.slx
%% Multiple independent observation inputs
%%
%% Copyright (C) 2017-2025, Frank Traenkle
%%
%% frank.traenkle@hs-heilbronn.de, Hochschule Heilbronn, Germany
%%

%% Read in system data
%s31_data;
s71_data;

%% Switch on / off training
P_c_deploy0 = false;
P_c_train = true;
P_c_train_continue = false;
P_c_moverand = true;
%P_c_locate_problist = single([ 1 ; 0 ; 0 ; 0 ]);
%P_c_locate_problist = single([ 1 ; 1 ; 0 ; 0 ]);
P_c_locate_problist = single([ 1 ; 1 ; 1 ; 1 ]);
P_c_parallel = true;
P_car_display = true;
P_c_stoptrainingvalue = 100;
P_c_workers = 8;

if P_c_train
    P_c_moverand = false;
end

if P_c_train && P_c_parallel
    P_car_display = false;
end

device = "gpu";

%% Agent Data
P_cy_file = 'c44_race_agent';
P_cy_policyfile = 'c44_race_agent_policy.mat';

%% Number of observed cars
P_obs_cnt = 2;

%% Modify Vehicle Dynamics Parameters
% deactivate deadtimes
% P_p_uTt = 0;
% P_p_output_Tt = 0;
% P_p_Tt = 0; 
P_cy_delta_Tt = P_p_Tt;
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
P_c_moverand_maxlaneid = 5; % ideal line is twice as likely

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
P_c_lead_range = single(0.2); % [ m ]
%% spline range for detection nearest point
P_c_spline_range = int32(10);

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
    numbatchsize = 32;
    numepisodesteps = 128;
    
    P_tend = numepisodesteps * P_dt; % [ s ]
    
    %% Agent
    obslen = 5 + 4 * P_obs_cnt;
    obsInfo = [ rlNumericSpec([obslen 1], ...
        'LowerLimit', single(-1 * ones(obslen, 1)), ...
        'UpperLimit', single(1 * ones(obslen, 1)), ...
        'DataType', 'single'), ...
        rlNumericSpec([1 1]) ];
    obsInfo(1).Name = "observations";
    obsInfo(2).Name = "observations2";
    
    % u, delta
    actInfo = rlNumericSpec([2 1], ...
        'LowerLimit', single([ 0.0 ; -1.1]), ...
        'UpperLimit', single([ 1.1 ; 1.1]), ...
        'DataType', 'single');
    actInfo.Name = "actions";
    
    mdl = "s44_sig_rl_race_multiobs";
    blk = mdl + "/Car0/Motion Control Pi Obs SAC/Control/Agent/Agent/RL Agent";
    env = rlSimulinkEnv(mdl, blk, obsInfo, actInfo);
    env.ResetFcn = @c41_reset_function;
    
    obsPath1 = [
        featureInputLayer(obsInfo(1).Dimension(1), Normalization="none", Name="obs1")
        %fullyConnectedLayer(nodes)
        concatenationLayer(1, 2, Name="concatact")
        fullyConnectedLayer(32)
        reluLayer
        fullyConnectedLayer(64)
        reluLayer
        fullyConnectedLayer(128)
        reluLayer
        fullyConnectedLayer(128)
        reluLayer
        fullyConnectedLayer(64)
        concatenationLayer(1, 2, Name="concatobs2")
        reluLayer
        fullyConnectedLayer(1)
        ];
    obsPath2 = [
        featureInputLayer(obsInfo(2).Dimension(1), Normalization="none", Name="obs2")
        ];
    actPath = [
        featureInputLayer(actInfo.Dimension(1), Normalization="none", Name="action")
        %fullyConnectedLayer(nodes, Name="act")
        ];
    criticNet = dlnetwork;
    criticNet = addLayers(criticNet, obsPath1);
    criticNet = addLayers(criticNet, obsPath2);
    criticNet = addLayers(criticNet, actPath);
    criticNet = connectLayers(criticNet, "action", "concatact/in2");
    criticNet = connectLayers(criticNet, "obs2", "concatobs2/in2");
    %figure(10); plot(criticNet);
    
    critic1 = rlQValueFunction(initialize(criticNet), ...
        obsInfo, actInfo,...
        ObservationInputNames={"obs1", "obs2"}, ...
        ActionInputNames={"action"});
    critic1.UseDevice = device;
    critic2 = rlQValueFunction(initialize(criticNet), ...
        obsInfo, actInfo,...
        ObservationInputNames={"obs1", "obs2"}, ...
        ActionInputNames={"action"});
    critic2.UseDevice = device;
    
    obsPath1 = [
        featureInputLayer(obsInfo(1).Dimension(1), Normalization="none", Name="obs1")
        fullyConnectedLayer(256)
        tanhLayer
        fullyConnectedLayer(512)
        tanhLayer(Name="obsPath1")
        ];
    obsPath2 = [
        featureInputLayer(obsInfo(2).Dimension(1), Normalization="none", Name="obs2")
        ];
    commonPath = [
        concatenationLayer(1, 2, Name="common")
        ];
    meanPath = [
        fullyConnectedLayer(128, Name="meanFC")
        tanhLayer
        fullyConnectedLayer(actInfo.Dimension(1), Name="actionMean")
    ];
    stdPath = [    
        fullyConnectedLayer(128, Name="stdFC")
        tanhLayer
        fullyConnectedLayer(128)
        tanhLayer
        fullyConnectedLayer(actInfo.Dimension(1))
        softplusLayer(Name="actionStd")
        ];
    
    actorNet = dlnetwork;
    actorNet = addLayers(actorNet,obsPath1);
    actorNet = addLayers(actorNet,obsPath2);
    actorNet = addLayers(actorNet,commonPath);
    actorNet = addLayers(actorNet,meanPath);
    actorNet = addLayers(actorNet,stdPath);
    actorNet = connectLayers(actorNet,"obsPath1","common/in1");
    actorNet = connectLayers(actorNet,"obs2","common/in2");
    actorNet = connectLayers(actorNet,"common","meanFC/in");
    actorNet = connectLayers(actorNet,"common","stdFC/in");
    
    actor = rlContinuousGaussianActor(actorNet, obsInfo, actInfo, ...
        ObservationInputNames={"obs1", "obs2"}, ...
        ActionMeanOutputNames="actionMean", ...
        ActionStandardDeviationOutputNames="actionStd");
    actor.UseDevice = device;
    
    agentOpts = rlSACAgentOptions( ...
        SampleTime=P_dt, ...
        TargetSmoothFactor=100e-3, ...    
        ExperienceBufferLength=1e5, ...
        ResetExperienceBufferBeforeTraining=true,...
        MiniBatchSize=numbatchsize, ...
        NumWarmStartSteps=numbatchsize*2, ...
        NumStepsToLookAhead=12, ...
        DiscountFactor=0.992);
    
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
        evaluator = rlEvaluator(EvaluationFrequency=P_c_workers*4,NumEpisodes=P_c_workers);
        trainingStats = train(P_c_agent, env, trainOpts, Evaluator=evaluator);
        save(P_cy_file, 'P_c_agent');
        delete(P_cy_policyfile);
        generatePolicyBlock(P_c_agent, MATFileName=P_cy_policyfile);
    else
        load(P_cy_file);
        P_c_agent.UseExplorationPolicy = false;
    end
end