%%
%% Mini-Auto-Drive
%%
%% Masterprojekt: "Sichere und optimale Bahnplanung mit Reinforcement-Learning"
%%  
%% 2020-2021, David Brust
%%
%% dbrust@stud.hs-heilbronn.de, Hochschule Heilbronn, Germany


%%
clear all
close all

% turn off a Simulink warning, which occurs at every start of the model
warning('off','Simulink:blocks:MATLABFcnIncompleteSimState');

f1 = figure(1);
movegui(f1,'center');

%% Track-Selection
% select a track: 
%   0 - straight
%   1 - training track (straight, left & right curve)
%   2 - oval clockwise (right curves) upper starting point
%   3 - oval clockwise (right curves) lower starting point
%   4 - oval counter clockwise (left curves) upper starting point
%   5 - oval counter clockwise (left curves) lower starting point
%   6 - BuGa oval
%   7 - BuGa oval (2.7m x 1.8m) with larger clothoids (left)
%   8 - BuGa oval (2.7m x 1.8m) with larger clothoids (right)

% Info:
% - the tracks are configured in s50_data.m (at the bottom)
% - the inference starting position is configured in the localResetFunction at the bottom of this skript
% - the inference stopping conditions are defined in the simulink model subsystem "deviationCalculation"

global trackType

% trackType is used by s50_data.m to create the track
trackType = 2;

%% System-Parameters
s50_data;

% global variables (required for inference calculation of driven path)
global P_p_delta_max rndm_psi_deg grdSize inference_windowing inference_windowing_sampling width

logged_carpos = [];
logged_steering = [];
logged_kappa = [];

% index of random arclength point used as starting position
x_rndm_idx = 1;

Ts = 0.02;   % sample time [s] --> c++ muss 22ms sein (s50_data Änderung vornehmen!! --> P_dt)

%% User-Configuration
% choose if you want to use the GPU to train the neural network
useGPU = false;

% use parallel computing toolbox with several workers (NOT WORKING!)
useParallelComputing = false;

% display the currently windowed grid and coordinates in another figure
display_window = false;

% training options (train / load an agent, start / resume training, inference, use a variance to noise the action signal --> exploration)
doTraining = false;
resumeTraining = false;
useOldBuffer = false;
useVariance = true;
variance = (0.05 * 2 * P_p_delta_max) / sqrt(Ts);
varianceDecay = 1e-6;

% use the simulink profiler to detect optimization possibilities
useProfiler = false;

if doTraining
    % training-episodes
    maxepisodes = 1;
else
    % inference-episodes
    maxepisodes = 1;%15000;%
end

% max number of steps per episode
maxsteps = 500;

% window several times (car should drive the whole track and window after
% crossing the finish line / every X*Ts seconds)
% --> doTraining = false; inference_windowing = false --> episodewise
% inference testing!
inference_windowing = ~doTraining;%false;%
% inference windowing frequency (0 = after reaching the finish line, 1 =
% every 1*Ts seconds, 2 = every 2*Ts seconds, ...)
inference_windowing_sampling = 1;
% determine, which agent will be used in the inference
inference_agent = 'DDPG_agent.mat';

% boolean variables for logging the carposition ('logged_carpos'), steering ('logged_steering'), ...
log_carpos = ~doTraining;   % from caroutputsext
log_steering = false;       % from rl agent
log_kappa = false;          % from reference generator

% variation of the initial psi in [°] (randomization is uniformly distributed)
rndm_psi_deg = 5;

% simulink model
mdl = 's50_p2_d1_ddpg';

% activate simulink-profiler
if useProfiler   
    load_system(mdl);
    set_param(mdl,'Profile','on');
    open_system(mdl);
end

% agent block (simulink model)
agentblk = [mdl '/DDPG pathplanning/Neural Network/RL agent'];

if display_window
    f2=figure(2);
    movegui(f2,'east');
end

%% Neural-Network-Setup
% changing grid size --> obs(1).Dimensions, grid_windowing (edit data & windowX/Y), maybe track length / width
obsBus = Simulink.Bus();
obs(1) = Simulink.BusElement;
obs(1).Name = 'grid_windowed';
obs(1).Dimensions = [(2*width)/ds 0.5/ds];    % window size of [0.5m, 2*width m]
obs(1).DimensionsMode = 'Fixed';
obs(2) = Simulink.BusElement;
obs(2).Name = 's1_windowed';
obs(2).Dimensions = [1 1];
obs(3) = Simulink.BusElement;
obs(3).Name = 's2_windowed';
obs(3).Dimensions = [1 1];
obs(4) = Simulink.BusElement;
obs(4).Name = 'psi_windowed';
obs(4).Dimensions = [1 1];
obsBus.Elements = obs;

grdSize = obs(1).Dimensions;

% number of convolutional filters
numFilters = 4;

numAct = 1;
% --> Fehler: Steering darf nicht auf delta_max skaliert werden! (siehe Zeile darunter)
actInfo = rlNumericSpec([numAct 1], 'LowerLimit', -P_p_delta_max,'UpperLimit', P_p_delta_max);
% actInfo = rlNumericSpec([numAct 1], 'LowerLimit', -1, 'UpperLimit', 1);
actInfo.Name = 'steering';

obsInfo = bus2RLSpec('obsBus','Model',mdl);

env = rlSimulinkEnv(mdl, agentblk, obsInfo, actInfo);

env.ResetFcn = @(in)localResetFcn(in);

if doTraining
    %% Network-Architecture (Critic & Actor)
    % critic
    hiddenLayerSize1 = 400;
    hiddenLayerSize2 = 300;
    
    s1Input = [
        imageInputLayer(obsInfo(2).Dimension,'Normalization','none','Name',obsInfo(2).Name)
        fullyConnectedLayer(1,'Name','fc_s1','BiasLearnRateFactor',0,'Bias',0);
        ];

    s2Input = [
        imageInputLayer(obsInfo(3).Dimension,'Normalization','none','Name',obsInfo(3).Name)
        fullyConnectedLayer(1,'Name','fc_s2','BiasLearnRateFactor',0,'Bias',0);
        ];

    psiInput = [
        imageInputLayer(obsInfo(4).Dimension,'Normalization','none','Name',obsInfo(4).Name);
        fullyConnectedLayer(1,'Name','fc_psi','BiasLearnRateFactor',0,'Bias',0);
        ];


    gridPath = [
        imageInputLayer(obsInfo(1).Dimension,'Normalization','none','Name','grid_windowed');
        convolution2dLayer(8,16,'Name','conv1','Stride',4,'Padding',0);
        reluLayer('Name','reluConv1');
        convolution2dLayer(4,32,'Name','conv2','Stride',2,'Padding',0);
        reluLayer('Name','reluConv2');
        fullyConnectedLayer(256,'Name','fc_grid');
        concatenationLayer(3,4,'Name','cat1');
        fullyConnectedLayer(hiddenLayerSize1,'Name','fc1');
        reluLayer('Name','relu2');
        fullyConnectedLayer(hiddenLayerSize2,'Name','fc2');
        additionLayer(2,'Name','add1');
        reluLayer('Name','relu3');
        fullyConnectedLayer(1,'Name','critic_output');
        ];

    actPath = [
        imageInputLayer([actInfo.Dimension],'Normalization','none','Name','action')
        fullyConnectedLayer(hiddenLayerSize2,'Name','fc_act','BiasLearnRateFactor',0,'Bias',zeros(hiddenLayerSize2,1))
        ];

    criticNetwork = layerGraph(gridPath);
    criticNetwork = addLayers(criticNetwork,s1Input);
    criticNetwork = addLayers(criticNetwork,s2Input);
    criticNetwork = addLayers(criticNetwork,psiInput);
    criticNetwork = addLayers(criticNetwork,actPath);

    criticNetwork = connectLayers(criticNetwork,'fc_s1','cat1/in2');
    criticNetwork = connectLayers(criticNetwork,'fc_s2','cat1/in3');
    criticNetwork = connectLayers(criticNetwork,'fc_psi','cat1/in4');
    criticNetwork = connectLayers(criticNetwork,'fc_act','add1/in2');

%     % plot the critic configuration
%     figure(2);
%     plot(criticNetwork);
%     title('Configuration of the DDPG critic network')

    criticOptions = rlRepresentationOptions('LearnRate',1e-03,'GradientThreshold',1);

    if useGPU
        criticOptions.UseDevice = 'gpu';
    else
        criticOptions.UseDevice = 'cpu';
    end

    critic = rlQValueRepresentation(criticNetwork,obsInfo,actInfo,...
        'Observation',{'grid_windowed','s1_windowed','s2_windowed','psi_windowed'},'Action',{'action'},criticOptions);


    % actor
    gridPathAct = [
        imageInputLayer(obsInfo(1).Dimension,'Normalization','none','Name','grid_windowed');
        convolution2dLayer(8,16,'Name','conv1','Stride',4,'Padding',0);
        reluLayer('Name','reluConv1');
        convolution2dLayer(4,32,'Name','conv2','Stride',2,'Padding',0);
        reluLayer('Name','reluConv2');
        fullyConnectedLayer(256,'Name','fc_grid');
        concatenationLayer(3,4,'Name','cat1');
        fullyConnectedLayer(hiddenLayerSize1,'Name','fc1');
        reluLayer('Name','relu2');
        fullyConnectedLayer(hiddenLayerSize2,'Name','fc2');
        reluLayer('Name','relu3');
        fullyConnectedLayer(1,'Name','fc4');
        tanhLayer('Name','tanh1');
        scalingLayer('Name','steering','Scale',max(actInfo.UpperLimit));
        ];
    
    actorNetwork = layerGraph(gridPathAct);
    actorNetwork = addLayers(actorNetwork,s1Input);
    actorNetwork = addLayers(actorNetwork,s2Input);
    actorNetwork = addLayers(actorNetwork,psiInput);
    
    actorNetwork = connectLayers(actorNetwork,'fc_s1','cat1/in2');
    actorNetwork = connectLayers(actorNetwork,'fc_s2','cat1/in3');
    actorNetwork = connectLayers(actorNetwork,'fc_psi','cat1/in4');

    actorOptions = rlRepresentationOptions('LearnRate',1e-04,'GradientThreshold',1);

    if useGPU
        actorOptions.UseDevice = 'gpu';
    else
        actorOptions.UseDevice = 'cpu';
    end

    actor = rlDeterministicActorRepresentation(actorNetwork,obsInfo,actInfo,'Observation',{'grid_windowed','s1_windowed','s2_windowed','psi_windowed'},'Action',{'steering'},actorOptions);

    % plot the actor configuration
%     figure(3);
%     plot(actorNetwork);
%     title('Configuration of the DDPG actor network')


    %% DDPG-Agent
    agentOptions = rlDDPGAgentOptions(...
        'SampleTime',Ts,...
        'TargetSmoothFactor',1e-3,...
        'ExperienceBufferLength',1e6,...
        'DiscountFactor',0.99,...
        'MiniBatchSize',128,...
        'SaveExperienceBuffer',true);
    
    if useVariance
        agentOptions.NoiseOptions.Variance = variance;
    else
        agentOptions.NoiseOptions.Variance = 0;
    end

    agentOptions.NoiseOptions.VarianceDecayRate = varianceDecay;


    %% Training-Options
    trainingOpts = rlTrainingOptions(...
        'ScoreAveragingWindowLength',250,...
        'MaxEpisodes',maxepisodes,...
        'MaxStepsPerEpisode',maxsteps,...
        'Verbose',true,...
        'Plots','training-progress',...
        'StopTrainingCriteria','EpisodeCount',...
        'StopTrainingValue',maxepisodes,...
        'SaveAgentCriteria','AverageReward',...
        'SaveAgentValue',1000,...
        'SaveAgentDirectory', pwd + "\ddpg_agents");
    
    if useParallelComputing
        % N equals the number of cores of the used computer
%         N = 6;
%         pool = parpool(N-2);
        trainingOpts.UseParallel = true;
        trainingOpts.ParallelizationOptions.Mode = "async";
        trainingOpts.ParallelizationOptions.DataToSendFromWorkers = "experiences";
        trainingOpts.ParallelizationOptions.StepsUntilDataIsSent = 10;
    end

    if resumeTraining
        if useOldBuffer
            % keep the experience from the previous session --> requires to save xp-buffer in agent options!
            agentOptions.ResetExperienceBufferBeforeTraining = ~(resumeTraining);
        end
        load('DDPG_agent.mat','agent');
    else
        agent = rlDDPGAgent(actor,critic,agentOptions);
    end
   %% Training
   % train the agent
   trainingStats = train(agent,env,trainingOpts);
   
   % format the saved agent according to the current date
   currentDate = date;
   filenameAgent = sprintf('ddpg_agent_training_%s.mat',currentDate);
   filenameStats = sprintf('ddpg_stats_training_%s.mat',currentDate);
   save(filenameAgent, 'agent');
   save(filenameStats, 'trainingStats');
   

else
    %% Inference
    % load pretrained agent
    load(inference_agent,'agent')

    simOptions = rlSimulationOptions('MaxSteps',maxsteps);
    
    episodes_inference = maxepisodes;
    exp_fail_counter = 0;
    exp_pass_counter = 0;
    exp_fail_info = struct; 
    exp_pass_info = struct;

    tic;

    for i = 1:episodes_inference
    
        % simulate the agent (inference)
        experience = sim(env,agent,simOptions);
        
        % plotting driven path does not work if the window is created
        % periodicly (each Ts seconds)
        if inference_windowing
            exp_reward = sum(experience.Reward.Data);
        
            % episode counts as passed if the episode reward is greater
            % than 0
            if exp_reward >= 0
                exp_pass_counter = exp_pass_counter + 1;
                exp_string = 'pass';
            else
                exp_fail_counter = exp_fail_counter + 1;
                exp_string = 'fail';
            end
        
            fprintf('Inference Run: %i of %i Result: %s (%f)\n', i, episodes_inference, exp_string, exp_reward);
            
        else
            exp_reward = sum(experience.Reward.Data);

            if exp_reward >= 0
                exp_pass_counter = exp_pass_counter + 1;
                exp_string = 'pass';
                % store datapoints in struct
                exp_pass_info.s1_array{exp_pass_counter,1} = logged_carpos(4:end,1);
                exp_pass_info.s2_array{exp_pass_counter,1} = logged_carpos(4:end,2);
                exp_pass_info.reward{exp_pass_counter,1} = exp_reward;
            else
                exp_fail_counter = exp_fail_counter + 1;
                exp_string = 'fail';
                % store datapoints in struct
                exp_fail_info.s1_array{exp_fail_counter,1} = logged_carpos(4:end,1);
                exp_fail_info.s2_array{exp_fail_counter,1} = logged_carpos(4:end,2);
                exp_fail_info.reward{exp_fail_counter,1} = exp_reward;
            end

            % plot the driven path of the current run
%             h = plot(carpos_array(4:end,1),carpos_array(4:end,2),'linewidth', 2); grid on;

            fprintf('Inference Run: %i of %i Result: %s (%f)\n', i, episodes_inference, exp_string, exp_reward);

            % delete the driven path plot of the current run
%             pause(0.5)
%             delete(h)
    
            logged_carpos = [];
        end
    end
    
    fprintf('-------------------------------------------------------\nSummary Inference: (%i) passed, (%i) failed\n-------------------------------------------------------\n', exp_pass_counter, exp_fail_counter);
    
    toc;
    
    % plot total driven path when windowing
    if log_carpos && inference_windowing
        hold on;
        figure(1)
        plot(logged_carpos(4:end,1),logged_carpos(4:end,2),'linewidth', 2);
    end
end


%% Functions
function in = localResetFcn(in)

global x_rndm trackType width P_p_c_2 P_p_s20 P_p_s10 P_p_s10_new P_p_s20_new P_p_psi0_new path rndm_psi_deg grdSize ds inference_windowing path_left path_right 

% if the track is not a straight, sample using the arclength
if ~trackType == 0
    if inference_windowing
        if trackType == 1
            % test track
            P_p_s10_new = 0.25;
            in = setVariable(in,'P_p_xkinvec0(2)', P_p_s10_new);
            P_p_s20_new = 2.4;
            in = setVariable(in,'P_p_xkinvec0(3)', P_p_s20_new);
            P_p_psi0_new = -90 * pi / 180;
            in = setVariable(in,'P_p_xkinvec0(4)', P_p_psi0_new);
            x_rndm = 0;
            in = setVariable(in,'P_x_rndm', x_rndm);
        elseif trackType == 2
            % test track oval clockwise (right) upper starting point
            P_p_s10_new = 1.5;
            in = setVariable(in,'P_p_xkinvec0(2)', P_p_s10_new);
            P_p_s20_new = 2.923;
            in = setVariable(in,'P_p_xkinvec0(3)', P_p_s20_new);
            P_p_psi0_new = 0 * pi / 180;
            in = setVariable(in,'P_p_xkinvec0(4)', P_p_psi0_new);
            x_rndm = 0;
            in = setVariable(in,'P_x_rndm', x_rndm);
        elseif trackType == 3
            % test track oval clockwise (right) lower starting point
            P_p_s10_new = 1.5;
            in = setVariable(in,'P_p_xkinvec0(2)', P_p_s10_new);
            P_p_s20_new = 0.5;
            in = setVariable(in,'P_p_xkinvec0(3)', P_p_s20_new);
            P_p_psi0_new = -180 * pi / 180;
            in = setVariable(in,'P_p_xkinvec0(4)', P_p_psi0_new);
            x_rndm = 0;
            in = setVariable(in,'P_x_rndm', x_rndm);
        elseif trackType == 4
            % test track oval counter clockwise (left) upper starting point
            P_p_s10_new = 1.5;
            in = setVariable(in,'P_p_xkinvec0(2)', P_p_s10_new);
            P_p_s20_new = 2.923;
            in = setVariable(in,'P_p_xkinvec0(3)', P_p_s20_new);
            P_p_psi0_new = -180 * pi / 180;
            in = setVariable(in,'P_p_xkinvec0(4)', P_p_psi0_new);
            x_rndm = 0;
            in = setVariable(in,'P_x_rndm', x_rndm);
        elseif trackType == 5
            % test track oval counter clockwise (left) lower starting point
            P_p_s10_new = 1.5;
            in = setVariable(in,'P_p_xkinvec0(2)', P_p_s10_new);
            P_p_s20_new = 0.5;
            in = setVariable(in,'P_p_xkinvec0(3)', P_p_s20_new);
            P_p_psi0_new = 0;
            in = setVariable(in,'P_p_xkinvec0(4)', P_p_psi0_new);
            x_rndm = 0;
            in = setVariable(in,'P_x_rndm', x_rndm);
        elseif trackType == 6
            % BuGa oval
            P_p_s10_new = 1.0;
            in = setVariable(in,'P_p_xkinvec0(2)', P_p_s10_new);
            P_p_s20_new = 0.25;
            in = setVariable(in,'P_p_xkinvec0(3)', P_p_s20_new);
            P_p_psi0_new = 0;
            in = setVariable(in,'P_p_xkinvec0(4)', P_p_psi0_new);
            x_rndm = 0;
            in = setVariable(in,'P_x_rndm', x_rndm);
        elseif trackType == 7
            % mixed track
            P_p_s10_new = 1.3;
            in = setVariable(in,'P_p_xkinvec0(2)', P_p_s10_new);
            P_p_s20_new = 0.2327;
            in = setVariable(in,'P_p_xkinvec0(3)', P_p_s20_new);
            P_p_psi0_new = 0 * pi / 180;
            in = setVariable(in,'P_p_xkinvec0(4)', P_p_psi0_new);
            x_rndm = 0;
            in = setVariable(in,'P_x_rndm', x_rndm);
        elseif trackType == 8
            % mixed track
            P_p_s10_new = 1.3;
            in = setVariable(in,'P_p_xkinvec0(2)', P_p_s10_new);
            P_p_s20_new = 0.2327;
            in = setVariable(in,'P_p_xkinvec0(3)', P_p_s20_new);
            P_p_psi0_new = -180 * pi / 180;
            in = setVariable(in,'P_p_xkinvec0(4)', P_p_psi0_new);
            x_rndm = 0;
            in = setVariable(in,'P_x_rndm', x_rndm);
        else
            disp('Track Type Error! (in: test_ddpg_rl_agent.m -> localResetFunction)');
        end
        
    else
        window_size = grdSize(1) * ds;

        % function to randomly sample a situation according to the arclength
        x = path.points(1,:);
        x_min = x(1,10);
        x_max = x(1,end-10) - window_size;

        s1 = path.points(2,:);
        s2 = path.points(3,:);

        % generate a random number between x_min and x_max (uniformly distributed)
        x_rndm = x_min + (x_max - x_min).*rand(1,1);
        in = setVariable(in,'P_x_rndm', x_rndm);


        % interpolate s1 and s2 coordinate using spline method
        s1_interp = interp1(x,s1,x_rndm,'spline');
        s2_interp = interp1(x,s2,x_rndm,'spline');

        % get nearest arc length point
        x_nearest = interp1(x,x,x_rndm,'nearest');
        % get index of nearest point
        idx = find(x == x_nearest);
        
        s1_left = path_left.points(2,idx);
        s2_left = path_left.points(3,idx);
        
        s1_right = path_right.points(2,idx);
        s2_right = path_right.points(3,idx);
        
        
        % number of elements of straight
        num_points_straight = 100;
        s1_linspace = linspace(s1_left, s1_right, num_points_straight);
        s2_linspace = linspace(s2_left, s2_right, num_points_straight);
        
        % limit the upper and lower bound of the straight because of the
        % vehicle width
        theta = 1.25; % if theta = 2 the car will have a distance of P_p_c_2/2 towards the track boundaries (no space in between)
        limit = ceil((P_p_c_2/theta) / (width / num_points_straight));
        
        % random point of linspace straight
        rndm_idx = randi([limit num_points_straight - limit],1,1);
        
        % new s1- / s2-coordinates
        s1_new = s1_linspace(rndm_idx);
        s2_new = s2_linspace(rndm_idx);
        
        % set initial s1- / s2-coordinate
        P_p_s10_new = s1_new;
        in = setVariable(in,'P_p_xkinvec0(2)', P_p_s10_new);
        P_p_s20_new = s2_new;
        in = setVariable(in,'P_p_xkinvec0(3)', P_p_s20_new);
        
        % use the 20th next point to calculate the initial angle (20 cm)
        % get s1- / s2-coordinates of 20th next point
        s1_next = s1(1, idx + 20);
        s2_next = s2(1, idx + 20);
        
        % calculate angle between both points [rad]
        angle = atan2(s2_interp - s2_next, s1_interp - s1_next) - pi;
                
        % use sigmoid functions as boundaries for the max / min angle
        upper_sigmoid = 1 / (1 + exp(-3 * ((rndm_idx/10) - 3)));
        lower_sigmoid = 1 / (1 + exp(-3 * ((rndm_idx/10) - 6))) - 1;
        
        % scaling
        rndm_psi_upper = angle + (rndm_psi_deg * pi/180) * upper_sigmoid;
        rndm_psi_lower = angle + (rndm_psi_deg * pi/180) * lower_sigmoid;
        
        % random uniformly distributed initial yaw angle
        P_p_psi0_new = rndm_psi_lower + (rndm_psi_upper - rndm_psi_lower).*rand(1,1);

        in = setVariable(in,'P_p_xkinvec0(4)', P_p_psi0_new);
    end
    
else
    % randomize initial psi (yaw)
    rndm_psi_upper = rndm_psi_deg * pi/180;
    rndm_psi_lower = -rndm_psi_deg * pi/180;
    P_p_psi0_new = rndm_psi_lower + (rndm_psi_upper - rndm_psi_lower).*rand(1,1);

    in = setVariable(in,'P_p_xkinvec0(4)', P_p_psi0_new);

    P_p_s10_new = P_p_s10;
    in = setVariable(in,'P_p_xkinvec0(2)', P_p_s10_new);
    P_p_s20_new = P_p_s20;
    in = setVariable(in,'P_p_xkinvec0(3)', P_p_s20_new);
    
end


end

