%%
%% Deploy Agent
%%

%% Analyze agent
% analyzeNetworkForCodegen(actorNet)
% analyzeNetworkForCodegen(criticNet)


%% Generate Simulink / MATLAB wrappers
generatePolicyBlock(P_c_agent, MATFileName="c11_sl_agent.mat"); % -> Simulink
% generatePolicyFunction(P_c_agent); % -> evaluatePoliy.m
% 
% %% Plain C
% cfg = coder.config('mex');
% cfg.TargetLang = 'C';
% cfg.DeepLearningConfig = coder.DeepLearningConfig('none'); 
% argstr = '{ones(225,1)}';
% codegen('-config','cfg','evaluatePolicy','-args',argstr,'-report');

%% CUDA C++
% cfg = coder.gpuConfig('mex');
% cfg.TargetLang = 'C++';
% %cfg.DeepLearningConfig = coder.DeepLearningConfig('cudnn');
% cfg.DeepLearningConfig = coder.DeepLearningConfig('tensorrt');
% argstr = '{ones(225,1)}';
% codegen('-config','cfg','evaluatePolicy','-args',argstr,'-report');
