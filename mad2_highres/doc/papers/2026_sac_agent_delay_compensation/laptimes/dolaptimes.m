%% Laptime analyzes

clearvars;

files = { 'laptimes0.csv', 'laptimes1_025.csv', 'laptimes3.csv' };
laptimes = {};
fig = figure(1); clf;
for i=1:length(files)
    d = readtable(files{i});
    laptimes{i} = d.Var4;
    subplot(1, 3, i);
    histogram(laptimes{i}, 10);
    colormap gray;
    ylim([0, 25]);
    grid on; xlabel('t_l/s'); ylabel('count');
    %fig.Position(4) = 300;
    fontsize(gca, 24, 'Points');
    fprintf('%s %d %f %f\n', files{i}, length(laptimes{i}), min(laptimes{i}), max(laptimes{i}));
end
exportgraphics(fig, 'laptimes.pdf', 'ContentType', 'vector');
