%%
%% Reads in lttng trace which has been converted by
%% ./lttng2csv.py ~/lttng-traces/... > lttng_measurement.csv
%%
dbstop if error

clear variables;
close all ;
clear all;

file_twochannel = ['lttng_measurement_twochannel.csv'];
file_channel0 = ['lttng_measurement_channel0.csv'];
file_channel1 = ['lttng_measurement_channel1.csv'];

% number of bins (histogram)
nBins = 100;

opts0 = detectImportOptions(file_channel0);
for col = opts0.VariableNames
    type = 'uint64';
    if startsWith(col, 'uint32')
        type = 'uint32';
    elseif startsWith(col, 'uint8')
        type = 'uint8';
    end
    opts0 = setvartype(opts0, col, type);
end

opts1 = detectImportOptions(file_channel1);
for col = opts1.VariableNames
    type = 'uint64';
    if startsWith(col, 'uint32')
        type = 'uint32';
    elseif startsWith(col, 'uint8')
        type = 'uint8';
    end
    opts1 = setvartype(opts1, col, type);
end

opts2 = detectImportOptions(file_twochannel);
for col = opts2.VariableNames
    type = 'uint64';
    if startsWith(col, 'uint32')
        type = 'uint32';
    elseif startsWith(col, 'uint8')
        type = 'uint8';
    end
    opts2 = setvartype(opts2, col, type);
end

opts3 = detectImportOptions(file_twochannel);
for col = opts3.VariableNames
    type = 'uint64';
    if startsWith(col, 'uint32')
        type = 'uint32';
    elseif startsWith(col, 'uint8')
        type = 'uint8';
    end
    opts3 = setvartype(opts3, col, type);
end

f_ch0 = readtable(file_channel0, opts0);
f_ch1 = readtable(file_channel1,opts1);
f_tc = readtable(file_twochannel, opts2);

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% Planner Runtime %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

cpId1_planner = 121;
cpId2_planner = 122;

d1_planner = f_ch1(f_ch1.cpId == cpId1_planner, :);
d2_planner = f_ch1(f_ch1.cpId == cpId2_planner, :);

iterations1_planner = d1_planner.uint32_0;
iterations2_planner = d2_planner.uint32_0;

matchingIterations_planner = intersect(iterations1_planner, iterations2_planner);

iterations1NotInIterations2_planner = setdiff(iterations1_planner, iterations2_planner);
if ~isempty(iterations1NotInIterations2_planner)
    warning([ 'missing iterations in TMP ' num2str(cpId2_planner) ]);
    disp(iterations1NotInIterations2_planner');
end

iterations2NotInIterations1_planner = setdiff(iterations2_planner, iterations1_planner);
if ~isempty(iterations2NotInIterations1_planner)
    warning([ 'missing iterations in TMP ' num2str(cpId1_planner) ]);
    disp(iterations2NotInIterations1_planner');
end

matchingIters_planner = matchingIterations_planner;
    
% filter double and non existing values
d1_filtered_planner = d1_planner(ismember(iterations1_planner, matchingIterations_planner), :);
d2_filtered_planner = d2_planner(ismember(iterations2_planner, matchingIterations_planner), :);

% position of ctrs in both arrays
[~, d1_pos_planner] = intersect(d1_filtered_planner.uint32_0, d2_filtered_planner.uint32_0);
[~, d2_pos_planner] = intersect(d2_filtered_planner.uint32_0, d1_filtered_planner.uint32_0);

% only use timestamps with ctrs in both arrays
d1_timestamp_planner = d1_filtered_planner(d1_pos_planner,:).timestamp;
d2_timestamp_planner = d2_filtered_planner(d2_pos_planner,:).timestamp;

timediff_planner = double(d2_timestamp_planner - d1_timestamp_planner) * 1e-6; % convert nanoseconds to milliseconds
figure(1); clf; subplot(3,1,1); 
histogram(timediff_planner,nBins,'Normalization','probability'); grid on;
[n_planner, ~] = histcounts(timediff_planner,nBins);

title('Runtime Planner');
subtitle([ 'n = ' num2str(sum(n_planner)) ' min = ' num2str(min(timediff_planner)) ' max = ' num2str(max(timediff_planner)) ' avg = ' num2str(mean(timediff_planner)) ]);
xlabel([ 'TMP' num2str(cpId2_planner) ' - TMP' num2str(cpId1_planner) ' [ms]' ]);
ylabel('Probability [-]');


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% Communication Time Drivemaneuver %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
cpId1_comm = 122;
cpId2_comm = 131;

d1_comm = f_ch1(f_ch1.cpId == cpId1_comm, :);
d2_comm = f_ch1(f_ch1.cpId == cpId2_comm, :);

iterations1_comm = d1_comm.uint32_0;
iterations2_comm = d2_comm.uint32_0;
matchingIterations_comm = intersect(iterations1_comm, iterations2_comm);

iterations1NotInIterations2_comm = setdiff(iterations1_comm, iterations2_comm);
if ~isempty(iterations1NotInIterations2_comm)
    warning([ 'missing iterations in TMP ' num2str(cpId2_comm) ]);
    disp(iterations1NotInIterations2_comm');
end

iterations2NotInIterations1_comm = setdiff(iterations2_comm, iterations1_comm);
if ~isempty(iterations2NotInIterations1_comm)
    warning([ 'missing iterations in TMP ' num2str(cpId1_comm) ]);
    disp(iterations2NotInIterations1_comm');
end

matchingIters_comm = matchingIterations_comm;

% filter double and non existing values
d1_filtered_comm = d1_comm(ismember(iterations1_comm, matchingIterations_comm), :);
d2_filtered_comm = d2_comm(ismember(iterations2_comm, matchingIterations_comm), :);

% position of ctrs in both arrays
[~, d1_pos_comm] = intersect(d1_filtered_comm.uint32_0, d2_filtered_comm.uint32_0);
[~, d2_pos_comm] = intersect(d2_filtered_comm.uint32_0, d1_filtered_comm.uint32_0);

% only use timestamps with ctrs in both arrays
d1_timestamp_comm = d1_filtered_comm(d1_pos_comm,:).timestamp;
d2_timestamp_comm = d2_filtered_comm(d2_pos_comm,:).timestamp;

timediff_comm = double(d2_timestamp_comm - d1_timestamp_comm) * 1e-6; % convert nanoseconds to milliseconds; 

subplot(3,1,2);
histogram(timediff_comm,nBins,'Normalization','probability'); grid on;
[n_comm, ~] = histcounts(timediff_comm,nBins);

title('Communication Time Maneuver (Planner to Motion Control)')
subtitle([ 'n = ' num2str(sum(n_comm)) ' min = ' num2str(min(timediff_comm)) ' max = ' num2str(max(timediff_comm)) ' avg = ' num2str(mean(timediff_comm)) ]);
xlabel([ 'TMP' num2str(cpId2_comm) ' - TMP' num2str(cpId1_comm) ' [ms]' ]);
ylabel('Probability [-]');


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% Motion Control Runtime %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
cpId1_mc = 131;
cpId2_mc = 133;

d1_mc = f_ch1(f_ch1.cpId == cpId1_mc, :);

d2_mc = f_ch1(f_ch1.cpId == cpId2_mc, :);
iterations1_mc = d1_mc.uint32_0;
iterations2_mc = d2_mc.uint32_0;
matchingIterations_mc = intersect(iterations1_mc, iterations2_mc);

iterations1NotInIterations2_mc = setdiff(iterations1_mc, iterations2_mc);
if ~isempty(iterations1NotInIterations2_mc)
    warning([ 'missing iterations in TMP ' num2str(cpId2_mc) ]);
    disp(iterations1NotInIterations2_mc');
end

iterations2NotInIterations1_mc = setdiff(iterations2_mc, iterations1_mc);
if ~isempty(iterations2NotInIterations1_mc)
    warning([ 'missing iterations in TMP ' num2str(cpId1_mc) ]);
    disp(iterations2NotInIterations1_mc');
end

matchingIters_mc = matchingIterations_mc;

% filter double and non existing values
d1_filtered_mc = d1_mc(ismember(iterations1_mc, matchingIterations_mc), :);
d2_filtered_mc = d2_mc(ismember(iterations2_mc, matchingIterations_mc), :);

% position of ctrs in both arrays
[~, d1_pos_mc] = intersect(d1_filtered_mc.uint32_0, d2_filtered_mc.uint32_0);
[~, d2_pos_mc] = intersect(d2_filtered_mc.uint32_0, d1_filtered_mc.uint32_0);

% only use timestamps with ctrs in both arrays
d1_timestamp_mc = d1_filtered_mc(d1_pos_mc,:).timestamp;
d2_timestamp_mc = d2_filtered_mc(d2_pos_mc,:).timestamp;

timediff_mc = double(d2_timestamp_mc - d1_timestamp_mc) * 1e-3; % convert nanoseconds to microseconds; 

subplot(3,1,3); 
histogram(timediff_mc,nBins,'Normalization','probability'); grid on;
[n_mc, ~] = histcounts(timediff_mc,nBins);

title('Runtime Motion Control');
subtitle([ 'n = ' num2str(sum(n_mc)) ' min = ' num2str(min(timediff_mc)) ' max = ' num2str(max(timediff_mc)) ' avg = ' num2str(mean(timediff_mc)) ]);
xlabel([ 'TMP' num2str(cpId2_mc) ' - TMP' num2str(cpId1_mc) ' [µs]' ]);
ylabel('Probability [-]');

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% Gate Runtime %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

cpId1_gate = 41;
cpId2_gate = 42;

d1_gate = f_ch0(f_ch0.cpId == cpId1_gate, :);
d2_gate = f_ch0(f_ch0.cpId == cpId2_gate, :);

iterations1_gate = d1_gate.uint32_0;
iterations2_gate = d2_gate.uint32_0;
matchingIterations_gate = intersect(iterations1_gate, iterations2_gate);

iterations1NotIniterations2_gate = setdiff(iterations1_gate, iterations2_gate);
if ~isempty(iterations1NotIniterations2_gate)
    warning([ 'missing iterations in TMP ' num2str(cpId2_gate) ]);
    disp(iterations1NotIniterations2_gate');
end

% filter double and non existing values
d1_filtered_gate = d1_gate(ismember(iterations1_gate, matchingIterations_gate), :);
d2_filtered_gate = d2_gate(ismember(iterations2_gate, matchingIterations_gate), :);

% position of ctrs in both arrays
[~, d1_pos_gate] = intersect(d1_filtered_gate.uint32_0, d2_filtered_gate.uint32_0);
[~, d2_pos_gate] = intersect(d2_filtered_gate.uint32_0, d1_filtered_gate.uint32_0);

% only use timestamps with ctrs in both arrays
d1_timestamp_gate = d1_filtered_gate(d1_pos_gate,:).timestamp;
d2_timestamp_gate = d2_filtered_gate(d2_pos_gate,:).timestamp;

timediff_gate = double(d2_timestamp_gate - d1_timestamp_gate) * 1e-3; % convert nanoseconds to microseconds; 

figure(2); clf;
subplot(2,1,1);
histogram(timediff_gate, nBins,'Normalization','probability'); grid on;
[n_gate, ~] = histcounts(timediff_gate,nBins);

title('Runtime Gate');
subtitle([ 'n = ' num2str(sum(n_gate)) ' min = ' num2str(min(timediff_gate)) ' max = ' num2str(max(timediff_gate)) ' avg = ' num2str(mean(timediff_gate)) ]);
xlabel([ 'TMP' num2str(cpId2_gate) ' - TMP' num2str(cpId1_gate) ' [µs]' ]);
ylabel('Probability [-]');

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% Gate Commtime %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

cpId1_gate_comm = 42;
cpId2_gate_comm = 141;

d1_gate_comm = f_tc(f_tc.cpId == cpId1_gate_comm, :);
d2_gate_comm = f_tc(f_tc.cpId == cpId2_gate_comm, :);

iterations1_gate_comm = d1_gate_comm.uint32_0;
iterations2_gate_comm = d2_gate_comm.uint32_0;
matchingIterations_gate_comm = intersect(iterations1_gate_comm, iterations2_gate_comm);

iterations1NotIniterations2_gate_comm = setdiff(iterations1_gate_comm, iterations2_gate_comm);
if ~isempty(iterations1NotIniterations2_gate_comm)
    warning([ 'missing iterations in TMP ' num2str(cpId2_gate_comm) ]);
    disp(iterations1NotIniterations2_gate_comm');
end

% filter double and non existing values
d1_filtered_gate_comm = d1_gate_comm(ismember(iterations1_gate_comm, matchingIterations_gate_comm), :);
d2_filtered_gate_comm = d2_gate_comm(ismember(iterations2_gate_comm, matchingIterations_gate_comm), :);

% position of ctrs in both arrays
[~, d1_pos_gate_comm] = intersect(d1_filtered_gate_comm.uint32_0, d2_filtered_gate_comm.uint32_0);
[~, d2_pos_gate_comm] = intersect(d2_filtered_gate_comm.uint32_0, d1_filtered_gate_comm.uint32_0);

% only use timestamps with ctrs in both arrays
d1_timestamp_gate_comm = d1_filtered_gate_comm(d1_pos_gate_comm,:).timestamp;
d2_timestamp_gate_comm = d2_filtered_gate_comm(d2_pos_gate_comm,:).timestamp;

timediff_gate_comm = double(d2_timestamp_gate_comm - d1_timestamp_gate_comm) * 1e-6; % convert from nanosenconds to milliseconds

subplot(2,1,2);
histogram(timediff_gate_comm, nBins,'Normalization','probability'); grid on;
[n_gate_comm, ~] = histcounts(timediff_gate_comm,nBins);

title('Token Communication Time');
subtitle([ 'n = ' num2str(sum(n_gate_comm)) ' min = ' num2str(min(timediff_gate_comm)) ' max = ' num2str(max(timediff_gate_comm)) ' avg = ' num2str(mean(timediff_gate_comm)) ]);
xlabel([ 'TMP' num2str(cpId2_gate_comm) ' - TMP' num2str(cpId1_gate_comm) ' [ms]' ]);
ylabel('Probability [-]');

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%% Jitter Rc Node %%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

cpId_rc = 9;

d_rc = f_tc(f_tc.cpId == cpId_rc, :);

iterations_rc = d_rc.uint32_0;

for k=1:length(iterations_rc)-1
    timediff_rc(k) = (d_rc.timestamp(k+1) - d_rc.timestamp(k)) * 1e-6;
end

figure(3);
histogram(timediff_rc, nBins,'Normalization','probability'); grid on;
[n_rc, ~] = histcounts(timediff_rc,nBins);

title('Jitter RcNode');
subtitle([ 'n = ' num2str(sum(n_rc)) ' min = ' num2str(min(timediff_rc)) ' max = ' num2str(max(timediff_rc)) ' avg = ' num2str(mean(timediff_rc)) ]);
xlabel([ 'TMP' num2str(cpId_rc) ' [ms]' ]);
ylabel('Probability [-]');