% Zeitmessung Pod Restart

clear all
d = readtable('carinputs.csv');

counter = d.Var9;
s = d.Var10;
ns = d.Var11;


for i= 1:length(s)
    if isnan(s(i))
        s(i) = 0;
    end
    if isnan(ns(i))
        ns(i) = 0;
    end
    t = rostime(s(i), ns(i));
    %time(i) = t.Sec + 10^-9 *t.Nsec;
    time(i) = datetime(t.Sec + 10^-9 * t.Nsec, 'ConvertFrom', 'posixtime');
    
    % Starttime of restarted Pod
    if counter(i) == 1
        Pod_Starttime = time(i)
    end
end

% Deletiontime of old Pod
[maxvalue,maxindex] = max(counter);
Pod_Deletiontime = time(maxindex)

% time difference old Pod Deletion and new Pod Start
[minvalue,minindex] = min(counter);
time_diff = time(maxindex) - time(minindex)


stem(time, counter)
title('default delete grace-period=30s')   % Titel an Art des Deletes anpassen 
ylabel('sequence counter')
xlabel('time')