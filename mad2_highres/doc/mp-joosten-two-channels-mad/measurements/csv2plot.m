% MODBAS mbrt
% csv2plot reads from car0_carinputs, car0_token0

clear all
close all

P_task_dt = 22e-3;
P_gate_dt = 22e-3;

%% Read relevant tables

data_token = readtable("car0_token0.csv");
data_carinputs0 = readtable("car0_carinputs0.csv");
data_carinputs1 = readtable("car0_carinputs1.csv");


%% Plot mutex and faultinjection

mutex = data_token(:,4);
l1 = height(mutex);
time1 = (0:1:l1-1)*2*P_gate_dt;

health0 = data_carinputs0(:,20);
l2 = height(health0);
ratio1 = l1/l2;
time2 = (0:1:l2-1)*P_task_dt;


health1 = data_carinputs1(:,20);
l3 = height(health1);
ratio2 = l1/l3;
time3 = (0:1:l3-1)*P_task_dt;

for k = 1:1:l2
    h = health0{k,1};
    if h == "True"
        h_self0(k) = 1;
    else
        h_self0(k) = 0;
    end
end

for k = 1:1:l3
    h = health1{k,1};
    if h == "True"
        h_self1(k) = 1;
    else
        h_self1(k) = 0;
    end
end

figure(1); clf;
mutex_plot = stairs(time1, mutex{:,1}, 'o', 'LineWidth', 2, 'DisplayName', 'mutex');
title("Channel activity SiL on real system");
xlabel("Time t [s]");
grid on;

yyaxis left;
yticks([0, 1, 2]);
yticklabels({'Channel0 activated', 'Channel1 activated', 'No Channel'});
ylim([-0.02, 2.02])

ax = gca;
ax.YColor = 'b';

yyaxis right;
yticks([0, 1, 2]);
NL="\newline";
yticklabels({"Fault-State of"+NL+"Channel0", "Fault-State of"+NL+"Channel1", ""});
ylim([-0.02,2.02])

xlim manual
hold on

for k = 1:(l1-1)
    if ((mutex.Var4(k) ~= mutex.Var4(k+1)) && (mutex.Var4(k) == 0))
        health_false = stairs(time1(k), 0, 'rx', 'LineWidth', 3);
    elseif ((mutex.Var4(k) ~= mutex.Var4(k+1)) && (mutex.Var4(k) == 1))
        stairs(time1(k), 1, 'rx', 'LineWidth', 3);
    end
end

for k = 1:(l2-1)
    if ((h_self0(k) ~= h_self0(k+1)) && (h_self0(k) == 0))
        health_true = stairs(time2(k), 0, 'gx', 'LineWidth', 3);
    end
end

for k = 1:(l3-1)
    if ((h_self1(k) ~= h_self1(k+1)) && (h_self1(k) == 0))
        stairs(time3(k), 1, 'gx', 'LineWidth', 3);
    end
end

hold off
xlim([0, time1(end)]);

ax = gca;
ax.YColor = 'r';
legend([mutex_plot(1), health_false(1), health_true(1)], {'Activated channel', 'Fault detected', 'Fault free'}, 'Location', 'northeastoutside')
hold off;