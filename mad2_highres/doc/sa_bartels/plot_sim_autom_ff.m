%% 
%% Extended feedforward controller
%%
%% Mini-Auto-Drive
%%
%% Loop to plot simulation with different car velocities
%%
%% SS2023

close all;
clear legendtxt;
load("sim_erg_ff.mat")

% create new folder for saving plot figures
flag_savetodir = 0; % if flag_savetodir is set to value 1 then plots are saved
if flag_savetodir == 1
directory = 'C:\Users\lenab\OneDrive - stud.hs-heilbronn.de\Hochschule\Studienarbeit\Figures\';
foldername = [directory , char(datetime('now', 'Format','yyyy-MM-dd-HH-mm')), 'ClothParam=', num2str(sim_log.param.clothoidparam), '\'];
mkdir(foldername);
end

maxWerte = zeros(size(sim_log.param.P_vmax_array,2) ,2); % preset matrix for max values of differences

%% Loop for plotting control deviations with different values for v_max
for P_vmax_count = 1:size(sim_log.param.P_vmax_array,2)
    
    % difference between values of control deviations
    d_ey = sim_log.sim_erg.ext(P_vmax_count).get('ey').Values.Data - sim_log.sim_erg.atan(P_vmax_count).get('ey').Values.Data;
    [d_ey_max, index_ey] = max(abs(d_ey));
    d_epsi = sim_log.sim_erg.ext(P_vmax_count).get('epsi').Values.Data - sim_log.sim_erg.atan(P_vmax_count).get('epsi').Values.Data;
    [d_epsi_max, index_epsi] = max(abs(d_epsi));
    maxWerte(P_vmax_count, 1) = d_ey_max;
    maxWerte(P_vmax_count, 2) = d_epsi_max;
    f = figure('Name', ['Geschwindigkeit = ', num2str(sim_log.param.P_vmax_array(P_vmax_count)), ': e_y'], 'NumberTitle','off');
    
    % plot control deviations, plot difference between control deviations 
    subplot(3,1,1) % plot ey
    hold on;
    ylabel('$e_{y}\: \textrm{in m}$', 'Interpreter', 'latex', 'Fontsize', 14);
    axis([0 sim_log.param.sim_time -0.1 0.05]);
    plot(sim_log.sim_erg.ext(P_vmax_count).get('ey').Values.Time, sim_log.sim_erg.ext(P_vmax_count).get('ey').Values.Data)
    plot(sim_log.sim_erg.atan(P_vmax_count).get('ey').Values.Time, sim_log.sim_erg.atan(P_vmax_count).get('ey').Values.Data)
    plot(sim_log.sim_erg.atan(P_vmax_count).get('ey').Values.Time, d_ey)
    plot(sim_log.sim_erg.atan(P_vmax_count).get('ey').Values.Time(index_ey), d_ey_max, 'ro')
    hold off;
    title(['$v_{max} =\: $', num2str(sim_log.param.P_vmax_array(P_vmax_count)), '$\: \frac{m}{s}$'], 'Interpreter','latex', 'FontSize', 16)
    lgd1 = legend('$e_{y,\textrm{ext}}$', '$e_{y,\textrm{atan}}$', '$\textrm{diff}_{e_y}$', ['$d_\textrm{max} =\:$', num2str(d_ey_max)]);
    lgd1.Interpreter = 'latex';
    lgd1.Location = 'best';
    grid on;

    subplot(3,1,2) % plot delta_unsat
    hold on;
    ylabel('$\delta \: \textrm{in rad}$', 'Interpreter', 'latex', 'Fontsize', 14);
    axis([0 sim_log.param.sim_time -0.1 1]);
    plot(sim_log.sim_erg.ext(P_vmax_count).get('delta_unsat').Values.Time, sim_log.sim_erg.ext(P_vmax_count).get('delta_unsat').Values.Data)
    plot(sim_log.sim_erg.ext(P_vmax_count).get('deltan').Values.Time, sim_log.sim_erg.ext(P_vmax_count).get('deltan').Values.Data)
    yline(sim_log.param.delta_max); % plot value deltan is saturated to
    hold off;
    lgd3 = legend('$\delta_{\textrm{unsat}}$', '$\delta_{n}$');
    lgd3.Interpreter = 'latex';
    lgd3.Location = 'best';
    grid on;


    subplot(3,1,3) % plot psi
    hold on;
    xlabel('t in s', 'Interpreter', 'latex', 'Fontsize', 14);
    ylabel('$\psi \: \textrm{in rad}$', 'Interpreter', 'latex', 'Fontsize', 14);
    axis([0 sim_log.param.sim_time -1 16]);
    plot(sim_log.sim_erg.ext(P_vmax_count).get('psi').Values.Time, sim_log.sim_erg.ext(P_vmax_count).get('psi').Values.Data)
    hold off;
    grid on;

    % save plot figures to folder in directory
    if flag_savetodir == 1
    savename = [num2str(P_vmax_count), 'e_y',' Geschwindigkeit = ', num2str(sim_log.param.P_vmax_array(P_vmax_count))];
    savenamerep = replace(savename, '.' , ',');
    saveas(gcf,  [foldername savenamerep], 'pdf');
    end

    f1 = figure('Name', ['Geschwindigkeit = ', num2str(sim_log.param.P_vmax_array(P_vmax_count)), ': e_psi'], 'NumberTitle','off');
    
    subplot(3,1,1) % plot epsi
    hold on;
    ylabel('$e_{\psi}\: \textrm{in rad}$', 'Interpreter', 'latex', 'Fontsize', 14);
    axis([0 sim_log.param.sim_time -0.06 0.17]);
    plot(sim_log.sim_erg.ext(P_vmax_count).get('epsi').Values.Time, sim_log.sim_erg.ext(P_vmax_count).get('epsi').Values.Data)
    plot(sim_log.sim_erg.atan(P_vmax_count).get('epsi').Values.Time, sim_log.sim_erg.atan(P_vmax_count).get('epsi').Values.Data)
    plot(sim_log.sim_erg.atan(P_vmax_count).get('epsi').Values.Time, d_epsi)
    plot(sim_log.sim_erg.atan(P_vmax_count).get('epsi').Values.Time(index_epsi), d_epsi_max, 'ro')
    hold off;
    title(['$v_{max} =\: $', num2str(sim_log.param.P_vmax_array(P_vmax_count)), '$\: \frac{m}{s}$'], 'Interpreter','latex', 'FontSize', 16)
    lgd2 = legend('$e_{\psi ,\textrm{ext}}$', '$e_{\psi ,\textrm{atan}}$', '$\textrm{diff}_{e_\psi}$', ['$d_\textrm{max} =\:$', num2str(d_epsi_max)]);
    lgd2.Interpreter = 'latex';
    lgd2.Location = 'best';
    grid on;

    subplot(3,1,2) % plot delta_unsat
    hold on;
    ylabel('$\delta \: \textrm{in rad}$', 'Interpreter', 'latex', 'Fontsize', 14);
    axis([0 sim_log.param.sim_time -0.1 1]);
    plot(sim_log.sim_erg.ext(P_vmax_count).get('delta_unsat').Values.Time, sim_log.sim_erg.ext(P_vmax_count).get('delta_unsat').Values.Data)
    plot(sim_log.sim_erg.ext(P_vmax_count).get('deltan').Values.Time, sim_log.sim_erg.ext(P_vmax_count).get('deltan').Values.Data)
    yline(sim_log.param.delta_max); % plot value deltan is saturated to   
    hold off;
    lgd3 = legend('$\delta_{\textrm{unsat}}$', '$\delta_{n}$');
    lgd3.Interpreter = 'latex';
    lgd3.Location = 'best';
    grid on;


    subplot(3,1,3) % plot psi
    hold on;
    xlabel('t in s', 'Interpreter', 'latex', 'Fontsize', 14);
    ylabel('$\psi \: \textrm{in rad}$', 'Interpreter', 'latex', 'Fontsize', 14);
    axis([0 sim_log.param.sim_time -1 16]);
    plot(sim_log.sim_erg.ext(P_vmax_count).get('psi').Values.Time, sim_log.sim_erg.ext(P_vmax_count).get('psi').Values.Data)
    hold off;
    grid on;

    
    % save plot figures to folder in directory
    if flag_savetodir == 1
    savename = [num2str(P_vmax_count),'e_psi', ' Geschwindigkeit = ', num2str(sim_log.param.P_vmax_array(P_vmax_count))];
    savenamerep = replace(savename, '.' , ',');
    saveas(gcf,  [foldername savenamerep], 'pdf');
    end 
end

%% Plot maximum difference of control deviation dependent on v_max
f_diff = figure('Name', 'Maximale Differenz der Regelabweichungen','NumberTitle', 'off');

subplot(2,1,1)
fp_ey = fit(sim_log.param.P_vmax_array', maxWerte(:, 1), 'poly2');
plot(fp_ey, sim_log.param.P_vmax_array', maxWerte(:, 1));
ylabel('$\textrm{diff}_{e_y}$', 'Interpreter', 'latex', 'Fontsize', 14);
xlabel('$v_{max}\: \textrm{in} \: \frac{m}{s}$', 'Interpreter', 'latex', 'Fontsize', 14);
title('$\textrm{Maximale Differenz der Regelabweichungen}$' ,'$\textrm{in Abhaengigkeit von} \: v_{max}$', 'Interpreter','latex', 'FontSize', 16)
legend( 'actual values','values of fitted curve', 'Location','best')
grid on;

subplot(2,1,2)
fp_epsi = fit(sim_log.param.P_vmax_array', maxWerte(:, 2), 'poly2');
plot(fp_epsi, sim_log.param.P_vmax_array', maxWerte(:, 2));
legend( 'actual values','values of fitted curve', 'Location','best')
ylabel('$\textrm{diff}_{e_\psi}$', 'Interpreter', 'latex', 'Fontsize', 14);
xlabel('$v_{max}\: \textrm{in} \: \frac{m}{s}$', 'Interpreter', 'latex', 'Fontsize', 14);
grid on;

if flag_savetodir == 1
saveas(gcf,  [foldername ,'MaxValDiff'], 'pdf');
end 