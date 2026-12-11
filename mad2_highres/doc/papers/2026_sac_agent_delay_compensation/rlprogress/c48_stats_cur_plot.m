%%
%% Plot RL progress from returns of train calls
%% accumulating curricula
%%

clearvars;
filebase = 'c48_stats_cur';
fieldnames = { 'EpisodeIndex', 'EpisodeReward', 'EpisodeSteps', 'AverageReward', ...
    'TotalAgentSteps', 'EpisodeQ0', 'EvaluationStatistic' };
ncur = 3;
for cur=1:ncur
    filename = [ filebase num2str(cur ) ];
    a = load(filename);
    a = a.trainingStats;
    s = struct();
    for field=fieldnames
        s.(field{1}) = a.(field{1});
    end
    d(cur) = s;    
end

epsidx = 1:length(vertcat(d(:).EpisodeIndex));
epsreturn = vertcat(d(:).EpisodeReward);
%epsreturn = (epsreturn >= 0) .* epsreturn + (epsreturn < 0) .* epsreturn * 0.2;
avgreturn = vertcat(d(:).AverageReward);
q0 = vertcat(d(:).EpisodeQ0);
evalstats = vertcat(d(:).EvaluationStatistic);
evalidx = find(~isnan(evalstats));

fig = figure(1); clf;
plot(epsidx, epsreturn, Color=0.7*ones(1,3));
hold on;
plot(epsidx, avgreturn, 'k');
plot(evalidx, evalstats(evalidx), 'rx');
%plot(epsidx, q0, 'c');
ylim([-120 120]);
grid on;
xlabel('episode'); ylabel('return');
legend('episode return', 'average return', 'evaluation return', Location='SouthEast');
fontsize(gca, 24, 'Points');
%fig.Position(4) = 500;
%print -r600 -dpdf -bestfit c48_stats_cur.pdf
exportgraphics(fig, 'c48_stats_cur.pdf', 'ContentType', 'vector');


