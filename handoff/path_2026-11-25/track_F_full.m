% track_F_full.m  -  Track F: same as track E (4 turns, width 18 cm, floor 2.10 x 1.55 m),
%                    new pairing: sopt every 2 cm on the centre line, sl/sr straight across (+-9 cm).
% ONE file that does everything: builds the track, writes trackparams_F.yaml, and checks it.
% Save it in your MATLAB folder and press Run (F5).
% Needs the Automated Driving Toolbox.
% Units in the table: 1 = 1 cm (the x100 trick). Driving direction: clockwise.
clear; close all
TRACKNAME = 'Track F: 4 turns, width 18 cm, floor 2.10 x 1.55 m';
YAMLNAME  = 'trackparams_F.yaml';
WIDTH_CM  = 18;
FLOOR     = [2.10 1.55];          % floor size in metres

%% ---- 1) centre-line points: x [cm], y [cm], heading [deg] ----
PTS = [ ...
     54.0   129.6     0.0
     63.9   129.6     0.0
     73.9   129.6     0.0
     83.8   129.6     0.0
     93.8   129.6     0.0
    103.7   129.6     0.0
    113.6   129.6     0.0
    123.6   129.6     0.0
    133.5   129.6     0.0
    143.5   129.6     0.0
    153.4   129.6     0.0
    163.3   129.4    -3.1
    173.1   127.9   -17.1
    181.8   123.2   -39.4
    188.1   115.6   -62.2
    191.0   106.1   -81.5
    191.6    96.2   -89.7
    191.6    86.3   -90.0
    191.6    76.3   -90.0
    191.6    66.4   -90.0
    191.6    56.4   -90.0
    191.6    46.5   -90.0
    190.6    36.7  -109.9
    184.7    28.8  -143.4
    175.5    25.5  -176.9
    166.0    27.8   149.6
    159.3    35.0   116.1
    157.6    44.6    90.0
    157.6    54.6    90.0
    157.6    64.5    90.0
    157.6    74.5    90.1
    155.2    84.0   120.1
    148.1    90.7   153.6
    138.4    92.3  -172.9
    129.5    88.4  -139.4
    124.2    80.1  -105.9
    123.5    70.2   -90.0
    123.5    60.3   -90.0
    123.5    50.3   -90.0
    123.4    40.4   -96.9
    119.4    31.4  -130.4
    111.2    26.1  -163.9
    101.4    26.2   162.6
     93.3    31.7   129.1
     89.6    40.8    95.6
     89.5    50.7    90.0
     89.5    60.7    90.0
     89.5    70.6    90.0
     88.7    80.5   107.2
     83.2    88.6   140.7
     74.2    92.4   174.2
     64.6    90.5  -152.3
     57.6    83.6  -118.8
     55.4    74.1   -90.0
     55.4    64.1   -90.0
     55.4    54.2   -90.0
     55.4    44.2   -90.0
     53.5    34.6  -117.5
     46.7    27.6  -151.0
     37.1    25.4  -180.0
     27.5    27.4   152.2
     20.5    34.3   118.7
     18.4    43.9    90.0
     18.4    53.8    90.0
     18.4    63.8    90.0
     18.4    73.7    90.0
     18.4    83.7    90.0
     18.4    93.6    90.0
     18.7   103.5    84.7
     20.8   113.2    68.2
     26.2   121.5    45.4
     34.4   127.0    22.6
     44.1   129.2     5.7
     54.0   129.6     0.0
];
scenario = drivingScenario;
road(scenario, PTS(:,1:2), WIDTH_CM, 'Heading', PTS(:,3));

%% ---- 2) curbs in metres (keep only x and y), outer = longer one ----
rb = roadBoundaries(scenario);
A = rb{1}(:,1:2)/100;  B = rb{2}(:,1:2)/100;
len  = @(P) sum(vecnorm(diff(P),2,2));
area = @(P) 0.5*sum(P(1:end-1,1).*P(2:end,2) - P(2:end,1).*P(1:end-1,2));
if len(A) > len(B), outer = A; inner = B; else, outer = B; inner = A; end

%% ---- 3) driving direction must be CLOCKWISE (like today's MAD track) ----
if area(outer) > 0, outer = flipud(outer); end      % > 0 means anticlockwise

%% ---- 4) centre line: move the outer curb half a width inwards ----
s  = [0; cumsum(vecnorm(diff(outer),2,2))];
[s, iu] = unique(s);  outer = outer(iu,:);
si = (0:0.005:s(end))';                                  % fine steps, 5 mm
O  = [interp1(s,outer(:,1),si), interp1(s,outer(:,2),si)];
T  = [gradient(O(:,1)), gradient(O(:,2))];  T = T ./ vecnorm(T,2,2);
half = WIDTH_CM/200;                                     % 0.09 m
C  = O + half*[T(:,2), -T(:,1)];                         % clockwise: inside = car's right

%% ---- 5) sopt: one point every 2 cm on the centre line, sl/sr = centre +- 9 cm ----
sc = [0; cumsum(vecnorm(diff(C),2,2))];
[sc, iu] = unique(sc);  C = C(iu,:);
n  = round(sc(end)/0.02);
si = linspace(0, sc(end), n+1)';                         % exactly even steps
sopt = [interp1(sc,C(:,1),si,'pchip'), interp1(sc,C(:,2),si,'pchip')];
sopt(end,:) = sopt(1,:);                                 % close the loop exactly
T  = [gradient(sopt(:,1)), gradient(sopt(:,2))];
T(1,:) = sopt(2,:) - sopt(end-1,:);  T(end,:) = T(1,:);  % direction at the joint
T  = T ./ vecnorm(T,2,2);
Nr = [T(:,2), -T(:,1)];                                  % unit vector to the car's right
sl = sopt - half*Nr;                                     % car's left curb
sr = sopt + half*Nr;                                     % car's right curb

%% ---- 6) write the yaml file (same format as mbmadvisionaruco/data/trackparams.yaml) ----
% The file is written in the SAME folder as this .m file. Order: sl, sr, sopt.
writeYaml(YAMLNAME, TRACKNAME, sl, sr, sopt);   % <-- put % at the start of this line if you do NOT want a new yaml file

%% ---- 7) checks: numbers ----
w = vecnorm(sl - sr, 2, 2);
fprintf('Points: sl %d, sr %d, sopt %d  (must be equal)\n', size(sl,1), size(sr,1), size(sopt,1))
fprintf('Area of sopt: %.3f m^2  (negative = clockwise)\n', area(sopt))
fprintf('Length sl %.2f m, sr %.2f m, sopt %.2f m  (sl longer)\n', len(sl), len(sr), len(sopt))
fprintf('Width: min %.1f cm, max %.1f cm  (should be about %d cm)\n', 100*min(w), 100*max(w), WIDTH_CM)
fprintf('First = last point: %d  (1 = loop closed)\n', isequal(sl(1,:), sl(end,:)))
st = @(P) 100*vecnorm(diff(P),2,2);
fprintf('Steps [cm]: sopt %.2f-%.2f, sl %.2f-%.2f, sr %.2f-%.2f  (sopt should be 2.00)\n', ...
    min(st(sopt)), max(st(sopt)), min(st(sl)), max(st(sl)), min(st(sr)), max(st(sr)))
fprintf('Track inside floor: x %.3f..%.3f m, y %.3f..%.3f m (floor %.2f x %.2f m)\n', ...
        min([sl(:,1);sr(:,1)]), max([sl(:,1);sr(:,1)]), min([sl(:,2);sr(:,2)]), max([sl(:,2);sr(:,2)]), FLOOR(1), FLOOR(2))

%% ---- 8) checks: picture ----
figure; hold on; axis equal; grid on
rectangle('Position', [0 0 FLOOR(1) FLOOR(2)])                                   % floor
rectangle('Position', [FLOOR(1)/2-2.228/2 FLOOR(2)/2-1.664/2 2.228 1.664], ...
          'EdgeColor', 'm', 'LineStyle', '--')                                   % camera view at 2.55 m
h1 = plot(sl(:,1), sl(:,2), 'r', 'LineWidth', 1.5);
h2 = plot(sr(:,1), sr(:,2), 'b', 'LineWidth', 1.5);
h3 = plot(sopt(:,1), sopt(:,2), 'g--');
for i = 1:10:size(sl,1)
    plot([sl(i,1) sr(i,1)], [sl(i,2) sr(i,2)], 'k')                              % ladder rungs
end
plot(sopt(1,1), sopt(1,2), 'ko', 'MarkerFaceColor', 'g', 'MarkerSize', 8)        % start
quiver(sopt(1,1), sopt(1,2), sopt(6,1)-sopt(1,1), sopt(6,2)-sopt(1,2), 0, 'k', 'LineWidth', 2, 'MaxHeadSize', 2)
legend([h1 h2 h3], 'sl (car''s left)', 'sr (car''s right)', 'sopt')
xlabel('x [m]'); ylabel('y [m]')
title({TRACKNAME, 'Check: rungs straight across, arrow clockwise, red always on the car''s left (magenta = camera view at 2.55 m)'})

%% ---- 9) optional: open in the Driving Scenario Designer to edit with the mouse ----
drivingScenarioDesigner(scenario)     % remove the % at the start to use it


%% ---- local function (must stay at the end of the file) ----
function writeYaml(YAMLNAME, TRACKNAME, sl, sr, sopt)
    folder = fileparts(mfilename('fullpath'));           % folder of this .m file
    if isempty(folder), folder = pwd; end
    fname = fullfile(folder, YAMLNAME);
    f = fopen(fname,'w');
    fprintf(f, '# %s, generated by %s.m\n', TRACKNAME, mfilename);
    fprintf(f, '/mad/track:\n  ros__parameters:\n');
    names = {'sl1','sl2','sr1','sr2','sopt1','sopt2'};
    data  = {sl(:,1), sl(:,2), sr(:,1), sr(:,2), sopt(:,1), sopt(:,2)};
    for k = 1:6
        fprintf(f, '    %s:\n', names{k});
        fprintf(f, '    - %.6f\n', data{k});
    end
    fclose(f);
    fprintf('\nWritten %s: %d points per curve\n', fname, size(sl,1));
end
