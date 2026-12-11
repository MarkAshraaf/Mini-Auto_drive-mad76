%%
%%
% turn off a Simulink warning, which occurs at every start of the model
warning('off','Simulink:blocks:MATLABFcnIncompleteSimState');
%% Mini-Auto-Drive
%%
%% Timm Burkhardt
%% tburkhar@stud.hs-heilbronn.de, Hochschule Heilbronn, Germany
%%
clear all;

%% Load required data
s40_data;

global P_p_delta_max

%% Parameter
% Agent options
UseDoubleDQN = true;
TargetUpdateMethod = "smoothing";
TargetSmoothFactor = 1e-3;
ExperienceBufferLength = 1e6;
SaveExperienceBufferWithAgent = true;
DiscountFactor = 0.99;
Ta = 0.022; % SampleTime in [s]
MiniBatchSize = 64;
EpsilonDecay = 1e-4;
EpsilonMin = 1e-4;
% Training options
maxepisodes = 2500; % number of episodes
maxsteps = 200; % max number of steps in each episode 
stopTrainingValue = 100;
verbose = true;
plots = 'training-progress';
stopTrainingCriteria = 'AverageReward';
scoreAveragingWindowLength = 250;
% Settings for Training or Inference
doTraining = 1; % 1 = Training, 2 = Inference save or load training
resumeTraining = false; % false = train a new agent, true = load and train that agent
% window
w_1 = 35; % window length horizontal
w_2 = 35; % window length vertical
% inference
counter_pass = 0; 
counter_fail = 0;
inferenz_runs = 35; % number of runs 
s_total_vec = zeros(2,1);
clear_plot = 0; % 0 = delete spline after run, 1 = show all splines
%% Environment 

%open the model
mdl = 's40_p2_d1_dqn';
% open_system(mdl);
agentblk = [mdl '/d1/RL Agent'];

%% Creating obsBus
obsBus = Simulink.Bus();
obs(1) = Simulink.BusElement;
obs(1).Name = 'windowed_grid';
obs(1).Dimensions = [w_1 w_2];
obs(1).DimensionsMode = 'Variable';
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

windowed_grid_size = obs(1).Dimensions;

%% Create Environment Interface
% create obsInfo
obsInfo = bus2RLSpec('obsBus','Model',mdl);

% create action info
actInfo = rlFiniteSetSpec((ceil(-P_p_delta_max * 180 / pi):1:floor(P_p_delta_max * 180 / pi))*pi/180); 

actInfo.Name = 'steering';

env = rlSimulinkEnv(mdl, agentblk, obsInfo, actInfo);

env.ResetFcn = @(in)localResetFcn(in);

%% Critic Network

lgraph = layerGraph();

layers = [
    imageInputLayer(obsInfo(1).Dimension,'Normalization', 'none', 'Name', obsInfo(1).Name)
    convolution2dLayer([10 10], 4, "Name", "windowed_grid_conv1", "Stride", [5 5], 'Padding', [0 0 0 0])
    reluLayer("Name","windowed_grid_relu")
    maxPooling2dLayer([2 2],'Name','pool1')
    fullyConnectedLayer(400,"Name","windowed_grid_fc1")
    reluLayer("Name","windowed_grid_relu1")
    fullyConnectedLayer(256,"Name","windowed_grid_fc2")
    ];
lgraph = addLayers(lgraph,layers);

layers = [
    imageInputLayer(obsInfo(2).Dimension,'Normalization','none','Name',obsInfo(2).Name)
    fullyConnectedLayer(256,"Name","s1_windowed_fc2")
    ];
lgraph = addLayers(lgraph,layers);

layers = [
    imageInputLayer(obsInfo(3).Dimension,'Normalization','none','Name',obsInfo(3).Name)
    fullyConnectedLayer(256,"Name","s2_windowed_fc2")
    ];
lgraph = addLayers(lgraph,layers);

layers = [
    imageInputLayer(obsInfo(4).Dimension,'Normalization','none','Name',obsInfo(4).Name)
    fullyConnectedLayer(256,"Name","psi_windowed_fc2")
    ];
lgraph = addLayers(lgraph,layers);

layers = [
    imageInputLayer([1 1 1],"Normalization","none","Name","steering")
    fullyConnectedLayer(256,"Name","steering_fc1")
    ];
lgraph = addLayers(lgraph,layers);

layers = [
    concatenationLayer(1, 5, 'Name', 'concate_1')
    reluLayer("Name","relu")
    fullyConnectedLayer(1,"Name","output")
    ];

lgraph = addLayers(lgraph,layers);

lgraph = connectLayers(lgraph,"windowed_grid_fc2", "concate_1/in1");
lgraph = connectLayers(lgraph,"s1_windowed_fc2", "concate_1/in2");
lgraph = connectLayers(lgraph,"s2_windowed_fc2", "concate_1/in3");
lgraph = connectLayers(lgraph,"psi_windowed_fc2", "concate_1/in4");
lgraph = connectLayers(lgraph,"steering_fc1", "concate_1/in5");

% analyzeNetwork(lgraph);

criticOptions = rlRepresentationOptions('LearnRate',1e-03,...
                                        'GradientThreshold' , 1,...
                                        'UseDevice',"cpu");

critic = rlQValueRepresentation(lgraph,obsInfo,actInfo,...
    'Observation',{'windowed_grid','s1_windowed','s2_windowed','psi_windowed'},'Action',{'steering'},criticOptions);  

%% Create Agent

% agent options
agentDQNOptions = rlDQNAgentOptions(...
'UseDoubleDQN', UseDoubleDQN,...    
'TargetUpdateMethod', TargetUpdateMethod,...
'TargetSmoothFactor', TargetSmoothFactor,... 
'ExperienceBufferLength', ExperienceBufferLength,...
'SaveExperienceBufferWithAgent', SaveExperienceBufferWithAgent,... 
'DiscountFactor', DiscountFactor,...
'SampleTime', Ta,...
'MiniBatchSize', MiniBatchSize);

agentDQNOptions.EpsilonGreedyExploration.EpsilonDecay = EpsilonDecay;
agentDQNOptions.EpsilonGreedyExploration.EpsilonMin = EpsilonMin; 


agent = rlDQNAgent(critic,agentDQNOptions);
    


%% Training

if doTraining == 1
    % Training  
    
    if resumeTraining
         % keep the experience from the previous session --> requires to
         % save xp-buffer in agent options!
        agentDQNOptions.ResetExperienceBufferBeforeTraining = ~(resumeTraining);
        load('200918_DQN_agent_straight.mat','agent');
    end
    
   
trainOpts = rlTrainingOptions(...
    'MaxEpisodes', maxepisodes,...
    'MaxStepsPerEpisode', maxsteps,...
    'Verbose', verbose,...
    'Plots', plots,...
    'StopTrainingCriteria', stopTrainingCriteria,...
    'StopTrainingValue', stopTrainingValue,...
    'ScoreAveragingWindowLength', scoreAveragingWindowLength);

 trainingStats = train(agent,env,trainOpts);
   
 save('200918_DQN_agent_straight.mat', 'agent');
 save('200918_DQN_trainingStats_straight.mat', 'trainingStats');

 % simulation 
 simOptions = rlSimulationOptions('MaxSteps',maxsteps);
 experience = sim(env,agent,simOptions);
 %  figure;
 %  plot(experience.Observation.s1_windowed);
 %  hold on;
 %  plot(experience.Observation.s2_windowed)
 %  legend('s1_{windowed}','s2_{windowed}');
 %  title('Windowed Position over Time');
 %  ylabel('Position')

    
 elseif doTraining == 2
    % load straight
    load('DQN_agent_straight.mat', 'agent');
    
    % load corner
    % load('DQN_agent_corner.mat')
  
    % plot init for deleting
    h = plot(0,0, 'xr' , 'linewidth' , 3);
    
   % runs
   for i = 1:1:inferenz_runs 
    
    % deleting driving lane
     delete(h);
    % simulation
     simOptions = rlSimulationOptions('MaxSteps',maxsteps);
     experience = sim(env,agent,simOptions);
   
     T_w = [ cos(wpsi_tmp) -sin(wpsi_tmp)
             sin(wpsi_tmp)  cos(wpsi_tmp)];

     len = length(experience.Observation.s1_windowed.Data);    
     s_total = zeros(2,len);       
     for k =  1:1:len
        s_total_vec = [P_p_s10;P_p_s20] + T_w * [experience.Observation.s1_windowed.Data(1,1,k);experience.Observation.s2_windowed.Data(1,1,k)];
        s_total(1,k) = s_total_vec(1);
        s_total(2,k) = s_total_vec(2);
     end
           
     s1_array = s_total(1,:);
     s2_array = s_total(2,:);
     % creating spline of driving lane
     xx = P_p_s10:0.0001:s_total(1,end);
     pp = spline(s1_array(3:end), s2_array(3:end), xx);
     if clear_plot == 1
        h = plot(s1_array(3:end), s2_array(3:end), xx, pp, 'linewidth', 2);grid on;
     else
        plot(s1_array(3:end), s2_array(3:end), xx, pp, 'linewidth', 2);grid on;
     end
     % pause that the spline is visible for a short time
     pause(1); % in [s]
    
     % checking pass or fail with the highest reward --> have to know the highest reward
     if sum(experience.Reward.Data) >= 5.80 
        counter_pass = counter_pass + 1;
      else
        counter_fail = counter_fail + 1;
         fprintf('total_counter: %g, fail!! %g \n',inferenz_runs);
         fprintf('s: (%g,%g), fail!! %g \n', s_total(1,1:end), s_total(2,1:end));
     end
     fprintf('total_counter: %g, counter_pass: %g, counter_fail: %g \n',inferenz_runs, counter_pass, counter_fail);
   end    
end


%% Local Function
function in = localResetFcn(in)
% reset
global width rndm_psi_upper rndm_psi_lower P_p_s20
% randomize initial orientation s2 position for width = 0.3 m  
in = setVariable(in,'P_p_xkinvec0(3)', P_p_s20 - width/4 + 0.15 * rand);
% randomize initial orientation
% in = setVariable(in,'P_p_xkinvec0(4)', rndm_psi_lower + (rndm_psi_upper - rndm_psi_lower).*rand(1,1));
end







