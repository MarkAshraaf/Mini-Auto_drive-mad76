%%
%% Reads in lttng trace which has been converted by
%% ./lttng2csv.py ~/lttng-traces/mad-session-20211014-100544/ust/uid/1000/64-bit/ > lttng_cpu0_16_17_jetson.csv
%%

clear variables;

file = 'plan5_test01.csv';
cpId1 = 20;
cpId2 = 21;

opts = detectImportOptions(file);
for col = opts.VariableNames
    opts = setvartype(opts, 'timestamp', 'uint64');
    opts = setvartype(opts, 'cpId', 'uint32');
    opts = setvartype(opts, 'seqCtr', 'uint32');
end
       
f = readtable(file, opts);
d1 = f(f.cpId == cpId1, :);
d2 = f(f.cpId == cpId2, :);
iterations1 = d1.seqCtr;
iterations2 = d2.seqCtr;
matchingIterations = intersect(iterations1, iterations2);

iterations1NotInIterations2 = setdiff(iterations1, iterations2);
if ~isempty(iterations1NotInIterations2)
    warning([ 'missing iterations in TMP ' num2str(cpId2) ]);
    disp(iterations1NotInIterations2');
end

iterations2NotInIterations1 = setdiff(iterations2, iterations1);
if ~isempty(iterations2NotInIterations1)
    warning([ 'missing iterations in TMP ' num2str(cpId1) ]);
    disp(iterations2NotInIterations1');
end

timediff = d2(ismember(iterations2, matchingIterations), :).timestamp - d1(ismember(iterations1, matchingIterations), :).timestamp;
timediff = double(timediff) * 1e-6; % convert nanoseconds to milliseconds
timediff(1,:) = [];
figure(3); clf; histogram(timediff, 200); grid on;
title([ 'min=' num2str(min(timediff)) ' max=' num2str(max(timediff)) ' avg=' num2str(mean(timediff)) ' samples=' num2str(length(timediff))]);
xlabel([ 'TMP' num2str(cpId2) '-TMP' num2str(cpId1) ' [ms]' ]);

