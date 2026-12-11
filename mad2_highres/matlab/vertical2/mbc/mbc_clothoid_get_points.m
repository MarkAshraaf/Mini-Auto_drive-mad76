function points = mbc_clothoid_get_points(track, idx, xstart, dx, alpha)
% points = mbc_clothoid_get_points(track, idx, xstart, dx, alpha)
% computes the accurate line points on the track segment.
%
%   track - track object
%   idx - the index of the track segment
%   xstart - the arc length of the segment start positon [ m ]
%   dx - the arc distance of two neighbor points [ m ]
%   alpha - the line position on the road [ 0 ; 1 ]
%   points - the points as a 3 x n matrix
%
%   points(1, :) is the arc length at each point
%   points(2, :) is the s1 position
%   points(3, :) is the s2 position
%
%   If alpha == 0 then the right line points are generated.
%   If alpha == 0.5 then the center line points are generated.
%   If alpha == 1 then the left line points are generated.
%
% MODBAS CAR mbc
% Copyright (c) 2015, Frank Traenkle
if nargin < 4
    alpha = 0.5; % return center line points
end
p = track.points{idx};
t = track.tracks{idx};

idx_list = 0:floor((abs(t.xe) - (xstart - p.x) + mbc_cmp_eps)/dx);
x_list = (xstart - p.x) + dx * idx_list;
points = zeros(3, length(idx_list));
points(1,:) = p.x + x_list;
for idx = idx_list+1
    if t.opening == 1
        psi = -t.a/2*x_list(idx)^2 + t.a*t.xe*x_list(idx) + p.psi;
        points(2,idx) = p.s1 +  ...
            integral(@(x) (cos(-t.a/2*x.*x + t.a*t.xe*x + p.psi)), 0, x_list(idx)) + ...
            (alpha - 0.5) * t.w * cos(psi + pi/2);
        points(3,idx) = p.s2 + ...
            integral(@(x) (sin(-t.a/2*x.*x + t.a*t.xe*x  + p.psi)), 0, x_list(idx)) + ...
            (alpha - 0.5) * t.w * sin(psi + pi/2);    
    else
        psi = t.a / 2 * x_list(idx)^2 + p.psi;
        points(2,idx) = p.s1 + ...
            integral(@(x) (cos(t.a/2*x.*x + p.psi)), 0, x_list(idx)) + ...
            (alpha - 0.5) * t.w * cos(psi + pi/2);
        points(3,idx) = p.s2 + ...
            integral(@(x) (sin(t.a/2*x.*x + p.psi)), 0, x_list(idx)) + ...
            (alpha - 0.5) * t.w * sin(psi + pi/2);
    end % if
end % for
end % function