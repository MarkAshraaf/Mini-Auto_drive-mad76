%% Parameters for Test Harness
clear all;

P_system_dt = 1;
P_frenet_dt = 0.1;
P_ctr_Gate = P_system_dt / P_frenet_dt;

P_enable_function = P_ctr_Gate * P_frenet_dt;
P_debounce = 3;
counter = 1;
cycle_count_ext = 0;
P_sim_dt = 10e-3; % sample time of simulation

%% Pose
clear elems;
elems(1) = Simulink.BusElement;
elems(1).Name = 's1';
elems(1).DataType = 'single';
elems(2) = Simulink.BusElement;
elems(2).Name = 's2';
elems(2).DataType = 'single';
elems(3) = Simulink.BusElement;
elems(3).Name = 'psi';
elems(3).DataType = 'single';
POSEMSG = Simulink.Bus;
POSEMSG.Elements = elems;
POSEMSG.DataScope = 'Exported';
POSEMSG.HeaderFile = 'PoseMsg';