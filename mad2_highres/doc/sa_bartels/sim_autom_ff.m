%% 
%% Extended feedforward controller
%%
%% Mini-Auto-Drive
%%
%% Loop to simulate with different car velocities
%%
%% SS2023

%% Config
close all; clc; clear all;
sim_log.param.model_name = 's7_p3_d1_ff.slx';
sim_log.param.sim_time = 10;
sim_log.param.P_vmax_start = 0.5;
sim_log.param.P_vmax_end = 1.8;
sim_log.param.P_vmax_stepsize = 0.2;
sim_log.param.sim_i_mode = 1;
sim_log.param.P_vmax = sim_log.param.P_vmax_start;
sim_log.param.P_vmax_array = sim_log.param.P_vmax_start:sim_log.param.P_vmax_stepsize:sim_log.param.P_vmax_end;
save("sim_erg_ff.mat", "sim_log");

%% Simulation
for P_vmax_count = 1:size(sim_log.param.P_vmax_array,2)
    sim_log.param.P_vmax_count = P_vmax_count;
    sim_log.param.sim_i_mode = 1;
    save("sim_erg_ff.mat", "sim_log");
    for sim_i_mode = 1:2 
        close all;
        clear all;
        load("sim_erg_ff.mat");
        sim_i_mode = sim_log.param.sim_i_mode;
        P_vmax = sim_log.param.P_vmax_array(sim_log.param.P_vmax_count)
        FF_Mode = sim_i_mode;
        sim(sim_log.param.model_name, sim_log.param.sim_time)
        if FF_Mode == 1
            sim_log.sim_erg.ext(sim_log.param.P_vmax_count) = logsout;
        else
            sim_log.sim_erg.atan(sim_log.param.P_vmax_count) = logsout;
        end
        sim_log.param.sim_i_mode = sim_log.param.sim_i_mode + 1;
        sim_i_mode = sim_i_mode + 1;
        save("sim_erg_ff.mat", "sim_log");
    end
end

sim_log.param.clothoidparam = clothoidA;
sim_log.param.delta_max = P_p_delta_max;
save("sim_erg_ff.mat", "sim_log");
