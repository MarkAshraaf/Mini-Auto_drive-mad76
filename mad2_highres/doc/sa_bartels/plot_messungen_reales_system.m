%% Automated plotting of signals in real system
%%
%% Lena Bartels
%%

cnt = 0.5;
nameext = 'messungen-ff-ext-14-6-vmax'; % name of mat-file 
nameold = 'messungen-ff-old-14-6-vmax';
foldername = 'C:\Users\lenab\Documents\git\mad2\doc\sa_bartels\messungen\'; % path of folder where measurements are stored

% load mat-files and save values of signals in struct real
for k = 1:7
    rep = replace(num2str(cnt), '.', '-');
    loadname = [foldername, nameext, rep, '.mat'];
    load(loadname);
    
    real.ext(k).log_delta = log_delta;
    real.ext(k).log_epsi = log_epsi;
    real.ext(k).log_ey = log_ey;
    real.ext(k).log_psi = log_psi;
    
    rep = replace(num2str(cnt), '.', '-');
    loadname = [foldername, nameold, rep, '.mat'];
    load(loadname);
    
    real.atan(k).log_delta = log_delta;
    real.atan(k).log_epsi = log_epsi;
    real.atan(k).log_ey = log_ey;
    real.atan(k).log_psi = log_psi;

    cnt = cnt + 0.2;
end

cnt = 0.5;

% plot signals
for c = 1:7
    
    f1 = figure('Name', ['delta: Geschwindigkeit = ', num2str(cnt)], 'NumberTitle','off');
    hold on;
    plot(real.ext(c).log_delta.time,real.ext(c).log_delta.signals.values)
    plot(real.atan(c).log_delta.time,real.atan(c).log_delta.signals.values)
    hold off;
    legend('ext', 'atan');
    title(['$v_{max} =\: $', num2str(cnt), '$\: \frac{m}{s}$'], 'Interpreter','latex', 'FontSize', 16);
    grid on;
    f2 = figure('Name', ['epsi: Geschwindigkeit = ', num2str(cnt)], 'NumberTitle','off');
    hold on;
    ylabel('$e_{\psi}\: \textrm{in rad}$', 'Interpreter', 'latex', 'Fontsize', 14);
    xlabel('t in s', 'Interpreter', 'latex', 'Fontsize', 14);
    plot(real.ext(c).log_epsi.time,real.ext(c).log_epsi.signals.values)
    plot(real.atan(c).log_epsi.time,real.atan(c).log_epsi.signals.values)
    hold off;
    legend('ext', 'atan');
    title(['$v_{max} =\: $', num2str(cnt), '$\: \frac{m}{s}$'], 'Interpreter','latex', 'FontSize', 16);
    grid on;
    f3 = figure('Name', ['ey: Geschwindigkeit = ', num2str(cnt)], 'NumberTitle','off');
    hold on;
    ylabel('$e_{y}\: \textrm{in m}$', 'Interpreter', 'latex', 'Fontsize', 14);
    xlabel('t in s', 'Interpreter', 'latex', 'Fontsize', 14);
    plot(real.ext(c).log_ey.time,real.ext(c).log_ey.signals.values)
    plot(real.atan(c).log_ey.time,real.atan(c).log_ey.signals.values)
    hold off;
    legend('ext', 'atan');
    title(['$v_{max} =\: $', num2str(cnt), '$\: \frac{m}{s}$'], 'Interpreter','latex', 'FontSize', 16);
    grid on;
    f4 = figure('Name', ['psi: Geschwindigkeit = ', num2str(cnt)], 'NumberTitle','off');
    hold on;
    plot(real.ext(c).log_psi.time,real.ext(c).log_psi.signals.values)
    plot(real.atan(c).log_psi.time,real.atan(c).log_psi.signals.values)
    hold off;
    legend('ext', 'atan');
    title(['$v_{max} =\: $', num2str(cnt), '$\: \frac{m}{s}$'], 'Interpreter','latex', 'FontSize', 16);
    grid on;

    cnt = cnt + 0.2;

end
