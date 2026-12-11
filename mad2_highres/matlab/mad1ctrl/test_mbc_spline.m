%%
%% Test mbc_spline_get_reference
%%

clear variables;

%% Create Oval
a1 = 3.000 - 0.033; % total surface width [ m ]
a2 = 2.070 - 0.033; % total surface height [ m ]
width = 0.25 * a2; % track width [ m ]

track = mbc_track_create(width, 0.5 * width, 0);
track = mbc_straight_create(track, a1 - 2 * width, width);
track = mbc_circle_create(track, 0.5 * width, 0.5 * pi, width);
track = mbc_straight_create(track, a2 - 2 * width, 0.5);
track = mbc_circle_create(track, 0.5 * width, 0.5 * pi, width);
track = mbc_straight_create(track, a1 - 2 * width, width);
track = mbc_circle_create(track, 0.5 * width, 0.5 * pi, width);
track = mbc_straight_create(track, a2 - 2 * width, 0.5);
track = mbc_circle_create(track, 0.5 * width, 0.5 * pi, width);
track = mbc_track_display(track, 0.2, [ 0 a1 0 a2 ]);
path = track.center;

%% Create Circle
% a1 = 3.000 - 0.033; % total surface width [ m ]
% a2 = 2.070 - 0.033; % total surface height [ m ]
% width = 0.25 * a2; % track width [ m ]
% radius = 0.5 * (a2 - width);
% 
% track = mbc_track_create(0.5 * a1, 0.5 * width, 0);
% for i=1:4
%     track = mbc_circle_create(track, radius, 0.5 * pi, width);
% end
% track = mbc_track_display(track, 0.1, [ 0 a1 0 a2 ]);
% path = track.center;



P_max_breakslen = 256;
P_w_breakslen = uint32(length(path.points));
P_w_points = zeros(3, P_max_breakslen); 
P_w_points(:,1:length(path.points)) = path.points;
P_w_coefs = zeros(P_max_breakslen*2, 4);
P_w_coefs(1:length(path.pp.coefs),:) = path.pp.coefs;
P_w_segments = uint32(zeros(1, P_max_breakslen));

%% Simulation of circular drive
% parameters
sc = [ 0.5 * a1; 0.5 * a2 ]; % center [ m ]
r = 1; % radius [ m ]
dx = 0.01; % step size [ cm ]
Tt = 0; % lookahead time [ s ]
vref = 0; % car speeed [ m/s ]

% stimulation
xe = 2*pi;
x = 0:dx:xe;
phi = x / r;
s = sc + r * [ 1.5 * cos(phi) ; sin(phi) ];
plot(s(1,:), s(2,:), 'g.');

% simulation
w = zeros(5, length(x));
imin1 = zeros(1, length(x));
for i=1:length(x)
    [ w(:,i), imin1(i) ] = mbc_spline_get_reference(s(:,i), P_w_breakslen, P_w_points, P_w_coefs, ...
        true, vref, Tt);
end
plot(w(3,:), w(4,:), 'r.');

% analysis
figure(2);
clf;
plot(x, s, '.');
grid on;
hold on;
plot(x, w, '.');
xlabel('x / m');
legend('s1', 's2', 'wx', 'wpsi', 'ws1', 'ws2', 'wkappa');