% This script provides to plot the DeadlineMonitoring results piped
% from topic /mad/car0/Diagnostics The specific runtime, that is scoped,
% is the runtime the MPC needs to calculate an optimal control value 
% Deadline Monitor CarCtrlStart -> CarCtrPublish

% Author: Andrej Leber

%clearvars; 
clc; clear dt times runtime
%s21_data;

filename = '~/diagnostics.txt';
FID = fopen(filename);
data = textscan(FID,'%s');
fclose(FID);
content = string(data{:});
wcet = string.empty;

for i=1:length(content)
    if strcmp(content(i),"CpDeadlineMon") && strcmp(content(i+1),"7->8") && strcmp(content(i+2),"status")
        match = content(i+6);
        wcet = [wcet match];
    end
end

for i=1:length(wcet)
    times = regexp(wcet,'\d.\d*','Match');
    runtime(i) = sscanf(times{i},'%f');
end

runtime = runtime * 1e3; % Convert seconds to microseconds
n = length(runtime);

f1 = figure;
clf;
set(f1,'Position',[500 300 650 500]);

plot(1:n,runtime,'LineWidth',1.25,'color','black');
%hold on;
%plot(1:n,ones(1,n)*mean(runtime),'LineWidth',1.25,'LineStyle','--','color','blue');
grid on;
mpc_information = ['MPC-Parameter:  p = ', num2str(P_mpc_p), ' ;  m = ', num2str(P_mpc_m)];
title(["Deadline Monitoring: CarCtrlStart -> CarCtrlPublish", mpc_information]);
xlim([1 n]);
%ylim([min(runtime) max(runtime)+1000]);
xlabel("Aktueller Messpunkt");
%ylabel(['MPC-Parameter: mit p = ', num2str(P_mpc_p), ' und m = ', num2str(P_mpc_m)]);
legend("Worst case execution time [ms]");

filename = 'wcet_cc1.mat';
m = matfile(filename,'Writable',true);
new_row_of_values = [P_mpc_p max(runtime)];
if isprop(m,'wcet_cc1')
    s = size(m,'wcet_cc1');
    m.wcet_cc1(s(1)+1,:) = new_row_of_values;
else
    m.wcet_cc1 = new_row_of_values;
end


