function grd = mbc_grid_fix(track, dx, ds, s1max, s2max)
%#codegen
%
% grd = mbc_grid_fix(track, dx, ds, s1max, s2max)
% track is MAD track created by mbc_track_create
% dx is step size to sample track left and right curb paths
% ds is step size to sample cartesian grid
% s1max is horizontal track size
% s2max is vertical track size
% grd is binary occupancy containing left and right curbs without obstacles

% MODBAS CAR mbc
% Copyright (c) 2020, Frank Traenkle

x = track.right.points(1,1):dx:track.right.points(1,end);
s = [ mbc_ppval(track.right.pp, x), mbc_ppval(track.left.pp, x) ];
size = [ ceil(s2max / ds), ceil(s1max / ds) ];
grd = zeros(size);
grd(sub2ind(size, ceil(s(2,:) / ds), ceil(s(1,:) / ds))) = 1;
end