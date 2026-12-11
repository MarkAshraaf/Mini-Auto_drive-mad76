%%
%% Test Mbc.Grid class
%%


clearvars;
s01_data;

% worldgrid = Mbc.Grid(P_grid_ds, single(P_track.size), P_p_rear_1, P_p_c_1, P_p_c_2);
% worldgrid.path(P_track.right.breakslen, P_track.right.points, P_track.right.coefs, true); % creates the right lane
% worldgrid.path(P_track.left.breakslen, P_track.left.points, P_track.left.coefs, true); % creates the left lane
% worldgrid.storeStatic(); 
% grid = Mbc.ObsGrid(P_grid_window, worldgrid);

grid = Mbc.ObsGrid(P_grid_window, P_track, P_p_rear_1, P_p_c_1, P_p_c_2, P_grid_safetymargin, P_grid_ds);
pose.s = single([1.3 ; 1.65]);
pose.psi = single(pi);
grid.worldgrid.pixel(pose.s, false)
grid.update(pose);
figure(2); clf; grid.worldgrid.plot();
figure(4); clf; grid.plot();
