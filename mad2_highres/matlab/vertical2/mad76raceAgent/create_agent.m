function agent = create_agent(obsInfo, actInfo, device, dt, numbatchsize, params)
%% Set parameters
defaults = struct( ...
    'DiscountFactor', 0.99, ...
    'ActorLearnRate', 1e-4, ...
    'CriticLearnRate', 1e-3, ...
    'Nodes1', 2024, ...
    'Nodes2', 1024, ...
    'Nodes3', 512 ...
    );
if nargin == 5
    params = defaults;
else
    % Get the field names from the input struct
    fields = fieldnames(defaults);
    
    % Loop through each field in the defaults
    for i = 1:numel(fields)
        field = fields{i};
        
        % Check if the field exists in the params struct and is not empty
        if ~isfield(params, field) || isempty(params.(field))
            % Set the field to the default value if it's empty or missing
            params.(field) = defaults.(field);
        end
    end
end

%% Agent
nodes1 = params.Nodes1;
nodes2 = params.Nodes2;
nodes3 = params.Nodes3;

gridPath = [
    featureInputLayer(obsInfo.Dimension(1), Normalization="none", Name="obs")
    % fullyConnectedLayer(obsInfo.Dimension(1))
    % reluLayer
    concatenationLayer(1, 2, Name="add")
    fullyConnectedLayer(nodes1)
    reluLayer
    fullyConnectedLayer(nodes2)
    reluLayer
    fullyConnectedLayer(nodes3)
    reluLayer
    fullyConnectedLayer(1)
    ];
actPath = [
    featureInputLayer(actInfo.Dimension(1), Name="action")
    ];
criticNet = dlnetwork;
criticNet = addLayers(criticNet, gridPath);
criticNet = addLayers(criticNet, actPath);
criticNet = connectLayers(criticNet, "action", "add/in2");

% figure(10); plot(criticNet);

critic1 = rlQValueFunction(initialize(criticNet), ...
    obsInfo, actInfo,...
    ObservationInputNames={"obs"}, ...
    ActionInputNames={"action"});
critic2 = rlQValueFunction(initialize(criticNet), ...
    obsInfo, actInfo,...
    ObservationInputNames={"obs"}, ...
    ActionInputNames={"action"});

commonPath = [
    featureInputLayer(obsInfo.Dimension(1), Normalization="none", Name="obs")
    fullyConnectedLayer(obsInfo.Dimension(1)); %, Bias=-0.5*ones(obsInfo.Dimension(1), 1), BiasLearnRateFactor=0)
    tanhLayer
    fullyConnectedLayer(nodes1)
    tanhLayer
    fullyConnectedLayer(nodes2)
    tanhLayer(Name="commonPath")
    ];
meanPath = [
    fullyConnectedLayer(nodes3,Name="meanFC")
    tanhLayer
    fullyConnectedLayer(actInfo.Dimension(1),Name="actionMean")
    ];
stdPath = [
    fullyConnectedLayer(actInfo.Dimension(1),Name="stdFC")
    reluLayer
    softplusLayer(Name="actionStd")
    ];
actorNet = dlnetwork;
actorNet = addLayers(actorNet,commonPath);
actorNet = addLayers(actorNet,meanPath);
actorNet = addLayers(actorNet,stdPath);
actorNet = connectLayers(actorNet,"commonPath","meanFC/in");
actorNet = connectLayers(actorNet,"commonPath","stdFC/in");

% figure(11); plot(actorNet);

actor = rlContinuousGaussianActor(actorNet, obsInfo, actInfo, ...
    ObservationInputNames="obs", ...
    ActionMeanOutputNames="actionMean", ...
    ActionStandardDeviationOutputNames="actionStd");
actor.UseDevice = device;

agentOpts = rlSACAgentOptions( ...
    SampleTime=dt, ...
    TargetSmoothFactor=10e-3, ...    
    ExperienceBufferLength=1e6, ...
    ResetExperienceBufferBeforeTraining=true,...
    MiniBatchSize=numbatchsize, ...
    NumWarmStartSteps=numbatchsize*4, ...
    DiscountFactor=params.DiscountFactor, ...
    NumStepsToLookAhead=16);

agentOpts.ActorOptimizerOptions.Algorithm = "adam";
agentOpts.ActorOptimizerOptions.LearnRate = params.ActorLearnRate;
agentOpts.ActorOptimizerOptions.GradientThreshold = Inf;

for ct = 1:2
    agentOpts.CriticOptimizerOptions(ct).Algorithm = "adam";
    agentOpts.CriticOptimizerOptions(ct).LearnRate = params.CriticLearnRate;
    agentOpts.CriticOptimizerOptions(ct).GradientThreshold = Inf;
end

agent = rlSACAgent(actor,[critic1,critic2],agentOpts);

end
