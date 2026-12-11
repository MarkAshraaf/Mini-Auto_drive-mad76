function track = mbc_clothoid_create(track, a, rad, w, opening)
% track = mbc_circle_create(track, r, rad, w) adds a circular arc 
% as a new segment to track
% 
%   track - existing track created by mbc_track_create.
%           The return value track contains the original track plus
%           the new segment.
%   a - clothoid parameter [ m ]
%   rad - differenz angle between point 0 and 1 [ rad ]
%   w - track width [ m ]
%   if opening = 1 - openin clothoids
%
%   If rad > 0 then mbc_circle_create creates a left turn.
%   If rad < 0 then mbc_circle_create creates a right turn.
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


cnt = mbc_track_get_cnt(track);
p = track.points{cnt+1};
psi = p.psi + rad;


if opening == 1
    % mit x = xe
    xx = (abs(rad) *2/a)^0.5; 
    xe = xx;
    s21 = p.s1 + integral(@(x)(cos(-a/2 * x.^2 + a * xe *x + p.psi)),0,xx);
    s22 = p.s2 + integral(@(x)(sin(-a/2 * x.^2 +  a * xe *x + p.psi)),0,xx);
else
    xx = (abs(rad) *2/a)^0.5;
    xe = xx;
    s21 = p.s1 + integral(@(x)(cos(a/2 * x.^2 + p.psi)),0,xx);
    s22 = p.s2 + integral(@(x)(sin(a/2 * x.^2 + p.psi)),0,xx);
end
    kappa = a * xx; % Krümmung

track.points{cnt+2} = ...
    struct('s1', s21, ...
    's2', s22, ...
    'psi', psi, ...
    'x', p.x + xx,...
    'kappa' , kappa);
track.tracks{cnt+1} = struct('type', 'clothoid', ...
    'a', a, 'opening', opening, 'w', w, 'xe' , xe);


end