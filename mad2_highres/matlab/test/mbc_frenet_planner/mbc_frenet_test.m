clear variables;

addpath ../../madctrl;

%% Colors
plotColors = { 'c-x', 'm-x' };

%% Track
trackSize = [ 20; 5 ]; % track size [ m ]
track = mbc_track_create(0, 0, 0);
track = mbc_straight_create(track, trackSize(1), trackSize(2));
track = mbc_track_display(track, 0.1, [ 0 trackSize(1) -trackSize(2) trackSize(2) ]);
path = track.center;

%% Plan
for iter = 1:100
    h = [ 0 , 0 , 0 , 0 ]; % plot handles
    s0 = [ 0; -trackSize(2) * 0.25 ];
    s1 = [ trackSize(1); trackSize(2) * (-0.25 + (randi(2, 1) - 1) * 0.5) ];
    v0 = [ 15; 0 ];
    v1 = [ 15; 0 ];
    t1 = (s1(1) - s0(1)) / ((v0(1) + v1(1)) * 0.5);
    % v0 = [ 0; 0 ];
    % v1 = [ 0; 0 ];
    % t1 = 5;        
    for i=1:2
        s1(2) = s1(2) + (rand() - 0.5) * 0.3;
        coefs = mbc_frenet_plan(s0, v0, s1, v1, t1);

        %% Discretize
        dt = 0.1;
        t = 0:dt:t1;
        s = [ polyval(coefs(1, :), t)' , ...
            polyval(coefs(2, :), t)' ];
        v = [ polyval(polyder(coefs(1, :)), t)' , ...
            polyval(polyder(coefs(2, :)), t)' ];

        %% Fault Injection
        r = rand();
        if abs(r - 0.5) > 0.25
            k = randi(length(t), 1);
            s(k, 2) = s(k, 2) + (r - 0.5);
            h(i+2) = plot(s(k,1), s(k,2), 'yd', 'LineWidth', 2);
        end

        %% Plot
        h(i) = plot(s(:,1), s(:,2), plotColors{i}, 'LineWidth', 1);
    end
    pause(1);
    h(h==0) = [];
    delete(h);
end

% figure(2); clf;
% subplot(2, 1, 1); plot(t, s(:,1), 'b', t, s(:,2), 'g'); grid on; xlabel('t'); ylabel('s'); legend('s1', 's2');
% subplot(2, 1, 2); plot(t, v(:,1), 'b', t, v(:,2), 'g'); grid on; xlabel('t'); ylabel('v'); legend('v1', 'v2');