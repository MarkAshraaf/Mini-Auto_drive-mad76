%%
%% Mini-Auto-Drive
%%
%% SAC Race with 3 opponents s48*.slx^
%% delay compensation with delayed actions in obs
%% + pylons
%%
%% Copyright (C) 2017-2026, Frank Traenkle
%%
%% frank.traenkle@hs-heilbronn.de, Hochschule Heilbronn, Germany
%%

%% Read in system data
%s31_data;
s71_data;

%% Disable input delays
%P_p(1).Tt = 0;

%% This file
file = 'c48';

%% Switch on / off training
P_c_train = false;

for cur=3 % curriculum stage
disp(['cur=' num2str(cur) ' started']);

P_c_deploy0 = true;
P_c_train_continue = (cur > 1);
P_c_reset_experience_buffer = ~P_c_train_continue;
P_c_parallel = true;
P_car_display = ~P_c_train;
P_c_moverand = true;

if P_c_train && P_c_parallel
    P_car_display = false;
end
if P_c_train
    P_c_moverand = false;
end
P_c_workers = 8;
P_c_trackcrash_reward = single(-2);
P_c_leadcrash_reward = single(-2);
P_c_steering_reward = single(1e-2);
P_c_lookahead = 6;
P_c_pylonslen = 20;

P_c_moverand_maxlaneid = 4;
switch cur
    case 1        
        P_c_locate_problist = single([ 1 ; 0 ; 0 ; 0 ]);
        P_c_stoptrainingvalue = 155;        
        P_c_parallel_mode = "async";
    case 2
        P_c_locate_problist = single([ 1 ; 1 ; 0 ; 0 ]);
        P_c_stoptrainingvalue = 120;
        P_c_parallel_mode = "async";
    case 3
        P_c_locate_problist = single([ 1 ; 1 ; 1 ; 1 ]);
        P_c_stoptrainingvalue = 115;
        P_c_parallel_mode = "async";
end

device = "gpu";

%% Agent Data
P_cy_file = [ file '_race_agent' ];
P_cy_policyfile = [ file '_race_agent_policy.mat' ];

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
%P_p_sstd = 0; % [ m ];
%P_p_psistd = deg2rad(0); % [ rad ];

%% Set default reference speed for randomization
P_c_vref1 = single(0);
P_c_laneid1 = uint8(1);
P_c_vref2 = single(0);
P_c_laneid2 = uint8(1);
P_c_vref3 = single(0.13);
P_c_laneid3 = uint8(1);
P_c_moverand_dt = 3;
if P_c_train
    P_c_moverand_vmin = 0;
    P_c_moverand_vmax = 0.7;
else
    P_c_moverand_vmin = 0.2;
    P_c_moverand_vmax = 0.35;
end

%% Vehicle size for crash detection
P_c_c_1 = 70e-3; %60e-3;
P_c_c_2 = 40e-3; %32e-3;
P_c_rear_1 = P_p_rear_1 + P_p_c_1 - P_c_c_1;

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
P_c_lead_range = single(0.3); % [ m ]
P_c_lead_range_min = -(P_c_c_1 + 5e-3); % [ m ]


%% Set Control signal limits
P_c_un_max = single(0.22);
P_c_deltan_max = single(0.93);

%% Check if only deployed
if P_c_deploy0 == false
    %% Close figure when in parallel
    if P_car_display == false
        try
            close(1);
        catch
        end
    end

    %% Episode config
    numbatchsize = 32;
    numepisodesteps = 192;
    
    P_tend = numepisodesteps * P_dt; % [ s ]
    
    %% Agent
    obslen = 4 * P_c_pylonslen + 3 + 4 * P_obs_cnt + floor(P_p(1).Tt / P_dt)*2; % pylons + egoobs + leadsobs + delayed actions
    obsInfo = rlNumericSpec([obslen 1], ...
        'LowerLimit', single(-1 * ones(obslen, 1)), ...
        'UpperLimit', single(1 * ones(obslen, 1)), ...
        'DataType', 'single');
    obsInfo.Name = "observations";
    
    % u, delta
    actInfo = rlNumericSpec([2 1], ...
        'LowerLimit', single([ -1 ; -1 ]), ...
        'UpperLimit', single([ 1 ; 1 ]), ...
        'DataType', 'single');
    actInfo.Name = "actions";
    
    mdl = "c";
    blk = mdl + "/Car0/Motion Control Pi Act Delay SAC/Control/Agent/Agent/RL Agent";
    env = rlSimulinkEnv(mdl, blk, obsInfo, actInfo);
    env.ResetFcn = @c41_reset_function;
    
    obsPath = [
        featureInputLayer(obsInfo.Dimension(1), Normalization="none", Name="obs")
        %fullyConnectedLayer(nodes)
        concatenationLayer(1, 2, Name="add")
        fullyConnectedLayer(256)
        reluLayer
        fullyConnectedLayer(256)
        reluLayer
        fullyConnectedLayer(128)
        reluLayer
        fullyConnectedLayer(64)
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
        fullyConnectedLayer(256)
        reluLayer(Name="commonPath")
        ];
    meanPath = [
        fullyConnectedLayer(256, Name="meanFC")
        reluLayer
        fullyConnectedLayer(128)
        tanhLayer
        fullyConnectedLayer(64)
        tanhLayer
        fullyConnectedLayer(actInfo.Dimension(1), Name="actionMean")
    ];
    stdPath = [    
        fullyConnectedLayer(256, Name="stdFC")
        reluLayer
        fullyConnectedLayer(128)
        reluLayer
        fullyConnectedLayer(64)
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
        TargetSmoothFactor=100e-3, ...    
        ExperienceBufferLength=1e5, ...
        ResetExperienceBufferBeforeTraining=P_c_reset_experience_buffer,...
        MiniBatchSize=numbatchsize, ...
        NumWarmStartSteps=numbatchsize*2, ...
        NumStepsToLookAhead=P_c_lookahead, ... %12, ...
        DiscountFactor=0.99);
    
    agentOpts.ActorOptimizerOptions.Algorithm = "adam";
    agentOpts.ActorOptimizerOptions.LearnRate = 1e-4;
    agentOpts.ActorOptimizerOptions.GradientThreshold = Inf;
    
    for ct = 1:2
        agentOpts.CriticOptimizerOptions(ct).Algorithm = "adam";
        agentOpts.CriticOptimizerOptions(ct).LearnRate = 5e-4;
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
        trainOpts.ParallelizationOptions.Mode = P_c_parallel_mode;
    end

    %% Video for episode run
    config = mbc_config();
    if P_car_display && config.figure.video
        videowriter2 = VideoWriter([ file '_video_cur' num2str(cur) '.avi' ]);
        videowriter2.FrameRate = 1/P_display_dt;
        open(videowriter2);
    end
    
    %% Train   
    if P_c_train
        %% Video
        if P_car_display
            % mbc_trackpi_display(track);
            % for i=1:P_car_cnt
            %     mbc_car_display(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, i-1, true); % reset car
            % end
            %% video for episode end (c41_reset_function.m)
            videowriter = VideoWriter([ file '_video_end_cur' num2str(cur) '.avi' ]);
            videowriter.FrameRate = 10;
            open(videowriter);            
        end

        if P_c_train_continue
            load(P_cy_file);
        end    
        set_param(mdl, 'EnablePacing', 'off'); % disable Simulink packing
        evaluator = rlEvaluator(EvaluationFrequency=128,NumEpisodes=32);
        save_system(mdl);
        trainingStats = train(P_c_agent, env, trainOpts, Evaluator=evaluator);
        if P_car_display
            close(videowriter);
        end
        save([ file '_stats_cur' num2str(cur) ], 'trainingStats');
        save(P_cy_file, 'P_c_agent');
        save([ P_cy_file '_cur' num2str(cur) ], 'P_c_agent'); % duplicate
        delete(P_cy_policyfile);
        generatePolicyBlock(P_c_agent, MATFileName=P_cy_policyfile);
    else
        load(P_cy_file);
        P_c_agent.UseExplorationPolicy = false;
    end
end

end
