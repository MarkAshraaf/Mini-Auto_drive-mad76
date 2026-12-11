function policy = mbc_policy_prune_std(policy)

% get the actor and sample time
actor = policy.getActor();
ts = policy.SampleTime;
% get the network from the actor
net = getModel(actor);
% prune the STD branch from net (fictional API, this may be do-able with deepNetworkDesigner as well)
net = pruneSTDBranch(net);
% create the deterministic actor
actor = rlContinuousDeterministicActor(net, actor.ObservationInfo, actor.ActionInfo);
% create the deterministic policy
policy =  rlDeterministicActorPolicy(actor);
policy.SampleTime = ts;

end
