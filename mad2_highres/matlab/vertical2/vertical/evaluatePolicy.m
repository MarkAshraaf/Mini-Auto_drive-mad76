function action1 = evaluatePolicy(observation1)
%#codegen

% Reinforcement Learning Toolbox
% Generated on: 24-Feb-2025 06:57:15

persistent policy;
if isempty(policy)
	policy = coder.loadRLPolicy("c35_sac_agent_policy1.mat");
end
% evaluate the policy
action1 = getAction(policy,observation1);