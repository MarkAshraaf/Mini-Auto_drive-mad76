%%
%% MAD76
%%
%% Small track (100x50 cm)
%%
%% Copyright (C) 2017-2025, Frank Traenkle
%%
%% frank.traenkle@hs-heilbronn.de, Hochschule Heilbronn, Germany
%%

%% retrieve ROS2 params for curbs
clearvars;

p = ros2param('/mad/track');
sl1 = p.get('sl1');
sl2 = p.get('sl2');
sr1 = p.get('sr1');
sr2 = p.get('sr2');
save('t71_mad76_params', 'sl1', 'sl2', 'sr1', 'sr2');