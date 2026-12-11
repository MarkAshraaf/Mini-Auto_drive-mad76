function mbc_grid_frenet_path_display(track, traj)
% MODBAS CAR mbc
% Copyright (c) 2020, Frank Traenkle

x = traj(:,1);
y = traj(:,2);
sr = mbc_ppval(track.right.pp, x);
sl = mbc_ppval(track.left.pp, x);
sd = sl - sr;
width = norm(sd(:,1));
s = sr + sd .* y' / width;

figure(1);
line(s(1,:), s(2,:), 'Color', 'y');
end