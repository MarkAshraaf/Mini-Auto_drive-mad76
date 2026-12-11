%% track_E_mbc.m - track E shape built with the MBC library (Traenkle 8.5)
clear; close all
addpath('D:\GIU\thesies\mbc');

%% Road surface (floor the ceiling camera sees, same margins as track E)
a1total = 2.10;     % total surface width  [ m ]
a2total = 1.55;     % total surface height [ m ]
a1boundary = 0.094; % margin left/right [ m ]
a2boundary = 0.164; % margin bottom/top [ m ]
width = 0.18;       % track width [ m ]
Rc   = 0.25;        % radius of the 2 top corners (centre line) [ m ]
Lmid = 0.32;        % straight between two hairpins [ m ]
dx   = 0.02;        % point spacing [ m ]

%% Geometry (centre line) - everything follows from the floor
xR = a1total - a1boundary - width/2;   % right vertical center line
xL = a1boundary + width/2;             % left vertical center line
Rh = (xR - xL) / 10;                   % 5 hairpins fill the width(total width brtween the 2 centerlines divided by the number of hairpins {5*2})
yT = a2total - a2boundary - width/2;   % top straight
yB = a2boundary + width/2 + Rh;        % centre height of the bottom hairpins
Ltop  = xR - xL - 2*Rc;                % top straight
Lside = yT - Rc - yB;                  % first and last vertical straight

%% Build the track (clockwise)
% ---------------------------------------------------------------------------
% mbc_track_create(s1, s2, psi, size)
%   s1   : x of the start point on the CENTRE line [m]
%   s2   : y of the start point on the CENTRE line [m]
%   psi  : start heading [rad], 0 = driving along +s1 (to the right),
%          pi/2 = up, pi = left, -pi/2 = down
%   size : floor rectangle [s1min s1max s2min s2max] [m], used for the plot
%   returns an empty track struct holding only the start point
%
% mbc_straight_create(track, xe, w)
%   track: the track built so far (the new piece is added at its end)
%   xe   : length of the straight [m], driven in the current heading
%   w    : track width, curb to curb [m]
%   returns the track with one more segment
%
% mbc_circle_create(track, r, rad, w)
%   track: the track built so far
%   r    : radius of the arc, measured on the CENTRE line [m]
%   rad  : angle to turn [rad]. Sign = direction:
%          rad > 0 -> LEFT turn (anticlockwise)
%          rad < 0 -> RIGHT turn (clockwise)
%          pi/2 = quarter circle (90 deg), pi = half circle (180 deg, hairpin)
%   w    : track width [m]
%   returns the track with one more segment
%
% mbc_track_display(track, dx)
%   track: the finished list of segments
%   dx   : point spacing along the centre line [m]
%   checks if the loop is closed (1 mm), creates the points of the
%   right curb, centre, left curb and lanes, and draws the figure
% ---------------------------------------------------------------------------

% start: left end of the top straight, heading right (psi = 0)
track = mbc_track_create(xL + Rc, yT, 0, [0 a1total 0 a2total]);

track = mbc_straight_create(track, Ltop, width);        % top straight, drive right
track = mbc_circle_create(track, Rc, -0.5*pi, width);   % top right corner: right turn 90 deg, now heading down
track = mbc_straight_create(track, Lside, width);       % right side straight, drive down
track = mbc_circle_create(track, Rh, -pi, width);       % hairpin 1 (bottom): right turn 180 deg, now heading up
track = mbc_straight_create(track, Lmid, width);        % drive up
track = mbc_circle_create(track, Rh,  pi, width);       % hairpin 2 (top of finger): LEFT turn 180 deg, now heading down
track = mbc_straight_create(track, Lmid, width);        % drive down
track = mbc_circle_create(track, Rh, -pi, width);       % hairpin 3 (bottom): right turn 180 deg, now heading up
track = mbc_straight_create(track, Lmid, width);        % drive up
track = mbc_circle_create(track, Rh,  pi, width);       % hairpin 4 (top of finger): LEFT turn 180 deg, now heading down
track = mbc_straight_create(track, Lmid, width);        % drive down
track = mbc_circle_create(track, Rh, -pi, width);       % hairpin 5 (bottom): right turn 180 deg, now heading up
track = mbc_straight_create(track, Lside, width);       % left side straight, drive up
track = mbc_circle_create(track, Rc, -0.5*pi, width);   % top left corner: right turn 90 deg, back at the start heading right

% turn the segments into points every dx and plot
track = mbc_track_display(track, dx);

%% Checks
fprintf('Loop closed (periodic): %d\n', track.periodic);
fprintf('Rh = %.4f m, Ltop = %.3f m, Lside = %.3f m\n', Rh, Ltop, Lside);
fprintf('Lap (centre line): %.3f m, points: %d\n', track.points{end}.x, size(track.center.points,2));

%% Write trackparams yaml (sl = left curb, sr = right curb, sopt = centre line)
sl = track.left.points(2:3,:);  sr = track.right.points(2:3,:);  sopt = track.center.points(2:3,:);
f = fopen('final_trackParm.yaml', 'w');
fprintf(f, '/mad/track:\n  ros__parameters:\n');
names = {'sl','sr','sopt'};  data = {sl, sr, sopt};
for k = 1:3
    for i = 1:2
        fprintf(f, '    %s%d:\n', names{k}, i);
        fprintf(f, '    - %.4f\n', data{k}(i,:));
    end
end
fclose(f);
disp('Written final_trackParm.yaml');