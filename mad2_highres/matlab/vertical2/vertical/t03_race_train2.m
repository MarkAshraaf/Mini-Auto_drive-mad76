%%
%% Mini-Auto-Drive
%%
%% Race track for training - 2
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
P_width = 425e-3; % track P_width [ m ]
clothoidA = 9;

track = mbc_track_create(0, 0, -pi/2, [ a1total , a2total ]); % dummy track
track = create_corner_curve(track, P_width, clothoidA, 1); % dummy corner
cornerSize = track.points{end}.s1;
track = mbc_track_create(0, 0, 0, [ a1total , a2total ]); % dummy track
track = create_chicane(track, P_width, 0.6 * P_width, 0.6 * pi, 1);
chicaneLength = track.points{end}.s1;

track = mbc_track_create(a1boundary + cornerSize + P_width/2, a2boundary + 0.5 * P_width, 0, [ a1total , a2total ]);
track = mbc_straight_create(track, a1 - 2 * cornerSize - P_width, P_width);
track = create_corner_curve(track, P_width, clothoidA, 1);
track = mbc_straight_create(track, a2 - 2* cornerSize - P_width, P_width);
track = create_corner_curve(track, P_width, clothoidA, 1);
track = mbc_straight_create(track, (a1 - 2 * cornerSize - P_width - chicaneLength)/2, P_width);
track = create_chicane(track, P_width, 0.6 * P_width, 0.6 * pi, 1);
track = mbc_straight_create(track, (a1 - 2 * cornerSize - P_width - chicaneLength)/2, P_width);
track = create_corner_curve(track, P_width, clothoidA, 1);
track = mbc_straight_create(track, a2 - 2* cornerSize - P_width, P_width);
track = create_corner_curve(track, P_width, clothoidA, 1);

track = mbc_track_display(track, 0.1, [ 0 a1total 0 a2total ]);

%% auxiliary function to create clothoid-based corner curve
function track = create_corner_curve(track, width, a, turn)
track = mbc_clothoid_create(track, a, turn * pi / 4, width, 0);
track = mbc_clothoid_create(track, a, turn * pi / 4, width, 1);
end

function track = create_chicane(track, width, r, rad, turn)
track = mbc_circle_create(track, r, turn*rad, width);
track = mbc_circle_create(track, r, -2*turn*rad, width);
track = mbc_circle_create(track, r, turn*rad, width);
end