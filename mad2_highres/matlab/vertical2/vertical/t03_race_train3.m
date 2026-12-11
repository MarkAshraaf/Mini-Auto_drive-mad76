%%
%% Mini-Auto-Drive
%%
%% Race track for training - 3
%%
%% Copyright (C) 2024, Mattis Tom Ritter
%%
%% mritter@stud.hs-heilbronn.de, Hochschule Heilbronn, Germany
%%

a1total = 2.7; % total surface width [ m ]
a2total = 1.8; % total surface height [ m ]
a1boundary = 0.05; % margin [ m ]
a2boundary = 0.05; % margin [ m ]
a1 = a1total - 2 * a1boundary; % total surface width [ m ]
a2 = a2total - 2 * a2boundary; % total surface height [ m ]
P_width = 450e-3; % track P_width [ m ]
clothoidA = 1.5;


track = mbc_track_create(a1boundary  + P_width, a2boundary + 0.5 * P_width, 0, [ a1total , a2total ]);
track = mbc_straight_create(track, a1 - P_width - 1.35, P_width);
track = mbc_clothoid_create(track, clothoidA, 3 * pi/2, P_width, 0);
track = mbc_circle_create(track, 0.6 * P_width, -3*pi/4, P_width);
track = mbc_straight_create(track, 0.8, P_width);
track = mbc_circle_create(track, 0.5 * P_width, pi/4, P_width);
s1 = track.points{end}.s1;
track = mbc_straight_create(track, s1 - P_width - a1boundary, P_width);
track = mbc_circle_create(track, 0.5 * P_width, pi/2, P_width);
s2 = track.points{end}.s2;
track = mbc_straight_create(track, s2 - P_width - a2boundary, P_width);
track = mbc_circle_create(track, 0.5 * P_width, pi/2, P_width);

track = mbc_track_display(track, 0.1, [ 0 a1total 0 a2total ]);