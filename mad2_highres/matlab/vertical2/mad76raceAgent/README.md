# Soft Actor-Critic-Agents for Prediction-Based Planning in Competitive Robot Car Racing
To train SAC agents run:
- c72_sac_train.m

with model
- s72_sig_rl.slx
> Dynamic model needs to be updated!
---------------------
For inference in iterative planner run:
- s73_sac_iterative_planner.slx

adjust parameter in:
- c73_sim.m
---------------------
Code generation with:
- c73_car0.slx
> Set P_car_cnt = 2; in c72_data_agent.m

## Overview:
Agent architecture:
- create_agent.m
- blockAgentData_250130.mat # weights

Data files:
- s72_data.m
- c72_data_agent.m

Reset function:
- c72_reset_function.m

Train agent:
- c72_sac_train.m
- s72_sig_rl.slx

Itertaive planner
- c73_sim.m
- s73_sac_iterative_planner.slx
- c73_car0.slx # for codegeneration