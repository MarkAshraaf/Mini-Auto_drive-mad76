function track = mbc_obstacle_create(track, x, w1, w, l)
% track = mbc_obstacle_create(track, x, l, w) creates an rectangular 
% obstacle
% 
%   track - existing track created by mbc_track_create.
%           The return value track contains the original track plus
%           the new obstacle.
%   x - arc length at which obstacle is placed[ m ]
%   w1 - position of right side of obstacle from right border [ m ]
%   w - width of obstacle [ m ]
%   l - length of obstacle [ m ]
%
% MODBAS CAR mbc
% Copyright (c) 2015, Frank Traenkle
cnt = length(track.obstacles);
track.obstacles{cnt+1} = struct('x', x, ...
    'w1', w1, 'l', l,  'w', w);
end