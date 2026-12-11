%%
%% Read in LTTNG trace 
%%
close all
clear variables

file = 'lttng_measurement_comm.csv';
nBins = 300;

opts = detectImportOptions(file);
for col = opts.VariableNames
    type = 'uint64';
    if startsWith(col, 'uint32')
        type = 'uint32';
    end
    opts = setvartype(opts, col, type);
end

f = readtable(file, opts);

%% Trigger of Model 'subpub'

cpId1 = 0;

data_cpId1 = f(f.cpId == cpId1, :);

data_timestamp1 = data_cpId1.timestamp;
data_timemstamp1_cnt = length(data_timestamp1);
data_trigger1 = zeros([1 data_timemstamp1_cnt-1]);

iterations1 = data_cpId1.uint32_0;

for k = 1:1:data_timemstamp1_cnt-1
    diff_trigger1 = iterations1(k+1) - iterations1(k);
    if diff_trigger1 == 1
        data_trigger1(k) = data_timestamp1(k+1) - data_timestamp1(k);
    end
end

data_trigger1 = double(nonzeros(data_trigger1)) * 1e-6;

figure(1); clf;
h = histogram(data_trigger1, nBins);
grid on;
[n_tirgger, ~] = histcounts(data_trigger1, nBins);
title(['n = ' num2str(sum(n_tirgger)) ' min = ' num2str(min(data_trigger1)) ' max = ' num2str(max(data_trigger1)) ' avg = ' num2str(mean(data_trigger1))]);
xlabel('TMP 1 [ms] - Triggerung Model subpub');
ylabel('Quantity of measurement');

%% Communication time of ROS2-messages

cpId1 = 0;
cpId2 = 1;

data_cpId1 = f(f.cpId == cpId1, :);
data_cpId2 = f(f.cpId == cpId2, :);

data_timestamp1 = data_cpId1.timestamp;
data_timemstamp1_cnt = length(data_timestamp1);
data_trigger1 = zeros([1 data_timemstamp1_cnt-1]);

iterations1 = data_cpId1.uint32_0;

data_timestamp2 = data_cpId2.timestamp;
data_timemstamp2_cnt = length(data_timestamp2);
data_trigger2 = zeros([1 data_timemstamp2_cnt-1]);

iterations2 = data_cpId2.uint32_0;

matchingIterations = intersect(iterations1, iterations2);

iterations1NotIterations2 = setdiff(iterations1, iterations2);
if ~isempty(iterations1NotIterations2)
    warning(['missing iterations in TMP ' num2str(cpId2)]);
    disp(iterations1NotIterations2');
end

iterations2NotIterations1 = setdiff(iterations2, iterations1);
if ~isempty(iterations2NotIterations1)
    warning(['missing iterations in TMP ' num2str(cpId1)]);
    disp(iterations2NotIterations1');
end

matchingIters = matchingIterations;

data_filter1 = data_cpId1(ismember(iterations1, matchingIterations), :);
data_filter2 = data_cpId2(ismember(iterations2, matchingIterations), :);

[~, data_pos1] = intersect(data_filter1.uint32_0, data_filter2.uint32_0);
[~, data_pos2] = intersect(data_filter2.uint32_0, data_filter1.uint32_0);

data_filter_timestamp1 = data_filter1(data_pos1, :).timestamp;
data_filter_timestamp2 = data_filter2(data_pos2, :).timestamp;

time_diff = double(data_filter_timestamp2 - data_filter_timestamp1)*1e-6;

figure(2); clf;
histogram(time_diff, nBins);
grid on;
[n_tirgger, ~] = histcounts(time_diff, nBins);
title(['n = ' num2str(sum(n_tirgger)) ' min = ' num2str(min(time_diff)) ' max = ' num2str(max(time_diff)) ' avg = ' num2str(mean(time_diff))]);
xlabel('TMP 2 - TMP 1 [ms] - Communication-Time');
ylabel('Quantity of measurement');