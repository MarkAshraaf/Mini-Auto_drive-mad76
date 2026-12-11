%%
%% Mini-Auto-Drive
%%
%% Race track with no clothoids
%%
%% Copyright (C) 2017-2024, Frank Traenkle
%%
%% frank.traenkle@hs-heilbronn.de, Hochschule Heilbronn, Germany
%%

a1total = 2.7; % total surface width [ m ]
a2total = 1.8; % total surface height [ m ]
a2exttotal = 2.6; % complete total height with clothoids
a1boundary = 0.05; % margin [ m ]
a2boundary = 0.05; % margin [ m ]
a1 = a1total - 2 * a1boundary; % total surface width [ m ]
a2 = a2total - 2 * a2boundary; % total surface height [ m ]
P_width = 0.25 * a2; % track P_width [ m ]
clothoidA = 8;
turn = 1;

track = mbc_track_create(0, 0, -turn * pi/2, [ 0, a1total, 0, a2exttotal ]); % dummy track
track = create_corner_curve(track, P_width, clothoidA, turn); % dummy corner
cornerSize = track.points{end}.s1;

track = mbc_track_create(a1boundary + P_width, a2boundary + 0.5 * P_width, 0, [ 0, a1total, 0, a2exttotal ]);
track = mbc_straight_create(track, a1 - 2 * P_width, P_width);
track = mbc_circle_create(track, 0.5 * P_width, pi, P_width);
track = mbc_straight_create(track, a1 - 3 * P_width, P_width);
track = mbc_circle_create(track, 0.5 * P_width, -pi, P_width);
track = mbc_straight_create(track, a1 - 3 * P_width, P_width);
track = mbc_circle_create(track, 0.5 * P_width, pi/2, P_width);
% track = mbc_straight_create(track, a1 - 2 * P_width, P_width);

%% segment form t01_oval.m
track = mbc_straight_create(track, 0.5, P_width);
% corner
track = create_corner_curve(track, P_width, clothoidA, turn);
% horizontal segment
track = mbc_straight_create(track, a1 - 2 * cornerSize - P_width, P_width);
% corner
track = create_corner_curve(track, P_width, clothoidA, turn);
track = mbc_straight_create(track, 0.5, P_width);

%track = mbc_circle_create(track, 0.5 * P_width, 0.5 * pi, P_width);
track = mbc_straight_create(track, a2 - 2 * P_width, P_width);
track = mbc_circle_create(track, 0.5 * P_width, 0.5 * pi, P_width);
track = mbc_track_display(track, 0.1);
a2total = a2exttotal;

%% auxiliary function to create clothoid-based corner curve
function track = create_corner_curve(track, width, a, turn)
track = mbc_clothoid_create(track, a, turn * pi / 4, width, 0);
track = mbc_clothoid_create(track, a, turn * pi / 4, width, 1);
end
