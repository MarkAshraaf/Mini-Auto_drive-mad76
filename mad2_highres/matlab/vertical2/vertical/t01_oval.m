%%
%% Mini-Auto-Drive
%%
%% Oval BUGA Track with Clothoids
%%
%% Copyright (C) 2017-2024, Frank Traenkle
%%
%% frank.traenkle@hs-heilbronn.de, Hochschule Heilbronn, Germany
%%

a1total = 2.7; % total surface width [ m ]
a2total = 1.8; % total surface height [ m ]
a1boundary = 0.05; % margin [ m ]
a2boundary = 0.05; % margin [ m ]
a1 = a1total - 2 * a1boundary; % total surface width [ m ]
a2 = a2total - 2 * a2boundary; % total surface height [ m ]
P_width = 400e-3; % track width
turn = 1;
clothoidA = 8; % clothoid parameter

% determine corner size
track = mbc_track_create(0, 0, -turn * pi/2, [ 0, a1total, 0, a2total ]); % dummy track
track = create_corner_curve(track, P_width, clothoidA, turn); % dummy corner
cornerSize = track.points{end}.s1;
% real track
track = mbc_track_create(a1boundary + 0.5 * P_width, 0.5 * a2total, -turn * pi/2, [ 0, a1total , 0, a2total ]);
% first vertical segment
track = mbc_straight_create(track, 0.5 * a2 - cornerSize - 0.5 * P_width, P_width);
% corner
track = create_corner_curve(track, P_width, clothoidA, turn);
% horizontal segment
track = mbc_straight_create(track, a1 - 2 * cornerSize - P_width, P_width);
% corner
track = create_corner_curve(track, P_width, clothoidA, turn);
% vertical segment
track = mbc_straight_create(track, a2 - 2 * cornerSize - P_width, P_width);
% corner
track = create_corner_curve(track, P_width, clothoidA, turn);
% horizontal segment
track = mbc_straight_create(track, a1 - 2 * cornerSize - P_width, P_width);
% corner
track = create_corner_curve(track, P_width, clothoidA, turn);
% last vertical segment
track = mbc_straight_create(track, 0.5 * a2 - cornerSize - 0.5 * P_width, P_width);
% display track
track = mbc_track_display(track, 0.1);



%% auxiliary function to create clothoid-based corner curve
function track = create_corner_curve(track, width, a, turn)
track = mbc_clothoid_create(track, a, turn * pi / 4, width, 0);
track = mbc_clothoid_create(track, a, turn * pi / 4, width, 1);
end
