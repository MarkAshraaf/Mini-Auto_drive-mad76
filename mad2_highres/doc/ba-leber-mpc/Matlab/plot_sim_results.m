clearvars; clc;

cc = input("Für welchen Corner Case wollen Sie die Simulationsergebnisse plotten?\n");

if cc == 1
    clf;
    load('~/mad2/matlab/madctrl/mpc_sim_results_cc1.mat');
    un = cc1(2,:);
    vr = cc1(5,:);
    tsim = 20; 
    n = round(tsim/0.022);
    start = find(un>1e-4,1);
    un = un(start:start+n);
    vr = vr(start:start+n);
    t = linspace(0,tsim,length(un));
    f1 = figure(1);
    set(f1,'Position',[500,300,650,400]);
    plot(t,un,'LineWidth',1);
    grid on;
    xlabel("Simulationszeit t [s]");
    ylabel("Stellsignal u_n [1]");
    ylim([0 1])
    title("SiL-Test Corner-Case 1");
    f2 = figure(2);
    set(f2,'Position',[500,300,650,400]);
    plot(t,vr,'LineWidth',1);
    grid on;
    xlabel("Simulationszeit t [s]");
    ylabel("Fahrzeuggeschwindigkeit v_r [m/s]");
    title("SiL-Test Corner-Case 1");
elseif cc == 2
    clf;
    load('~/mad2/matlab/madctrl/mpc_sim_results_cc2.mat');
    un = cc2(2,:);
    vr = cc2(5,:);
    tsim = 30; 
    n = round(tsim/0.022);
    start = find(un>1e-4,1);
    un = un(start:start+n);
    vr = vr(start:start+n);
    t = linspace(0,tsim,length(un));
    f1 = figure(1);
    set(f1,'Position',[500,300,650,400]);
    plot(t,un,'LineWidth',1);
    grid on;
    xlabel("Simulationszeit t [s]");
    ylabel("Stellsignal u_n [1]");
    ylim([0 0.3])
    title("SiL-Test Corner-Case 2");
    f2 = figure(2);
    set(f2,'Position',[500,300,650,400]);
    plot(t,vr,'LineWidth',1);
    grid on;
    xlabel("Simulationszeit t [s]");
    ylabel("Fahrzeuggeschwindigkeit v_r [m/s]");
    ylim([0 0.12]);
    title("SiL-Test Corner-Case 2");
elseif cc == 3
    clf;
    load('~/mad2/matlab/madctrl/mpc_sim_results_cc3.mat');
    un = cc3(2,:);
    vr = cc3(5,:);
    xr = cc3(4,:);
    tsim = 3; 
    n = round(tsim/0.022);
    start = find(un>1e-4,1);
    un = un(start:start+n);
    vr = vr(start:start+n);
    xr = xr(start:start+n);
    t = linspace(0,tsim,length(un));
    f1 = figure(1);
    set(f1,'Position',[500,300,650,400]);
    plot(t,un,'LineWidth',1);
    grid on;
    xlabel("Simulationszeit t [s]");
    ylabel("Stellsignal u_n [1]");
    %ylim([0 0.3]);
    title("SiL-Test Corner-Case 3");
    f2 = figure(2);
    set(f2,'Position',[500,300,650,400]);
    plot(t,vr,'LineWidth',1);
    grid on;
    xlabel("Simulationszeit t [s]");
    ylabel("Fahrzeuggeschwindigkeit v_r [m/s]");
    %ylim([0 0.12]);
    title("SiL-Test Corner-Case 3");
    f3 = figure(3);
    set(f3,'Position',[500,300,650,400]);
    plot(t,xr,'LineWidth',1);
    grid on;
    xlabel("Simulationszeit t [s]");
    ylabel("Gefahrene Bogenlänge x [m]");
    %ylim([0 0.12]);
    title("SiL-Test Corner-Case 3");
elseif cc == 4
    load('~/mad2/matlab/madctrl/nmpc_sim_results.mat');
    t = cc1(1,:);
    un = cc1(2,:);
    vr = cc1(5,:);
    xr = cc1(4,:);
    f1 = figure;
    set(f1,'Position',[500 300 650 900]);
    subplot(3,1,1);
    plot(t,un,'LineWidth',1);
    grid on;
    xlabel("time t [s]");
    ylabel("Control signal u_n [1]");
    title("Simulation results - Corner case 3");
    subplot(3,1,2);
    plot(t,vr,'LineWidth',1);
    grid on;
    xlabel("time t [s]");
    ylabel("Car speed v_r [m/s]");
    subplot(3,1,3);
    plot(t,xr,'LineWidth',1);
    grid on;
    xlabel("time t [s]");
    ylabel("Distance x_r [m]");
    return;
else 
    fprintf("Falsche Eingabe, bitte erneut versuchen!\n");
end



