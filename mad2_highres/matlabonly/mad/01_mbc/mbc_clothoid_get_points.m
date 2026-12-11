function points = mbc_clothoid_get_points(track, idx, xstart, dx, alpha)
% points = mbc_circle_get_points(track, idx, xstart, dx, alpha)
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
% Copyright (c) 2020 Frank Traenkle
% http://www.modbas.de
%
% This file is part of Mini-Auto-Drive.
%
% Mini-Auto-Drive is free software: you can redistribute it and/or modify
% it under the terms of the GNU General Public License as published by
% the Free Software Foundation, either version 3 of the License, or
% (at your option) any later version.
%
% Mini-Auto-Drive is distributed in the hope that it will be useful,
% but WITHOUT ANY WARRANTY; without even the implied warranty of
% MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
% GNU General Public License for more details.
%
% You should have received a copy of the GNU General Public License
% along with Mini-Auto-Drive.  If not, see <http://www.gnu.org/licenses/>.

if nargin < 4
    alpha = 0.5; % return center line points
end



p = track.points{idx};
p_next = track.points{idx+1};
t = track.tracks{idx};

idx = 0:floor((abs(t.xe) - (xstart - p.x) + mbc_cmp_eps)/dx);


s01 = p.s1;
s02 = p.s2;



 x = (xstart  - p.x) + dx * idx;


s1 = [];
s2 = [];

for i=idx
    if t.opening == 1
        s1(end+1) = s01 + integral(@(u)(cos(-t.a/2 * u.^2 + t.a * t.xe *u + p.psi)),0,x(i+1));
        s2(end+1) = s02 + integral(@(u)(sin(-t.a/2 * u.^2 +  t.a * t.xe *u + p.psi)),0,x(i+1));
    else
        s1(end+1) = s01 + integral(@(u)(cos(t.a/2 * u.^2 + p.psi)),0,x(i+1));
        s2(end+1) = s02 + integral(@(u)(sin(t.a/2 * u.^2 + p.psi)),0,x(i+1));
    end
end


points = [ p.x + x(end) ; ...
s1(end)  + (alpha - 0.5) * t.w * cos(p_next.psi + pi/2); ...
s2(end)  + (alpha - 0.5) * t.w * sin(p_next.psi + pi/2); ];

end