function track = mbc_clothoid_create(track, a, rad, w, opening)
% track = mbc_clothoid_create(track, a, rad, w, opening) adds a clothoid 
% as a new segment to track
% 
%   track - existing track created by mbc_track_create.
%           The return value track contains the original track plus
%           the new segment.
%   a - clothoid parameter [ 1/m^2 ]
%   rad - arc length [ rad ]
%   w - track width [ m ]
%   opening - opening clothoid if 1, closing clothoid otherwise
%
%   If rad > 0 then mbc_clothoid_create creates a left turn.
%   If rad < 0 then mbc_clothoid_create creates a right turn.
%
% MODBAS CAR mbc
% Copyright (c) 2015, Frank Traenkle

if nargin < 5
    opening = 0; % default opening
end

cnt = mbc_track_get_cnt(track);
p = track.points{cnt+1};

psie = p.psi + rad; % end angle
xe = sqrt(2 / a * abs(rad)); % path length
a = sign(rad) * a;
if opening == 1
    s1e = p.s1 + integral(@(x) (cos(-a/2*x.*x + a*xe*x + p.psi)), 0, xe);
    s2e = p.s2 + integral(@(x) (sin(-a/2*x.*x + a*xe*x + p.psi)), 0, xe);    
else
    s1e = p.s1 + integral(@(x) (cos(a/2*x.*x + p.psi)), 0, xe);
    s2e = p.s2 + integral(@(x) (sin(a/2*x.*x + p.psi)), 0, xe);
end
track.points{cnt+2} = ...
    struct('s1', s1e, ...
    's2', s2e, ...
    'psi', psie, ...
    'x', p.x + abs(xe));
track.tracks{cnt+1} = struct('type', 'clothoid', ...
    'a', a, 'xe', xe, 'w', w, 'opening', opening);
end