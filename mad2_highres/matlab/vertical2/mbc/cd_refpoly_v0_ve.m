function [te, c] = cd_refpoly_v0_ve(x0, xd, v0, ve, te)
% generates quintal polynomial with nonzero BCs for speed
% x0 - start position [ m ]
% xd - driving distance [ m ]
% v0 - start speed [ m/s ]
% ve - end speed [ m/s ]
% te - end time [ s ]

% MODBAS CAR mbc
% Copyright (c) 2020-25 Frank Traenkle
% frank.traenkle@hs-heilbronn.de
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

if v0 ~= 0 || ve ~= 0
    te = (5*abs(xd))/(2*v0 + 3*ve);
else
    te = abs(xd) / 0.1;
end

c = [ ...
    -(3*(te*v0 - 2*xd + te*ve))/te^5 ...
    (8*te*v0 - 15*xd + 7*te*ve)/te^4 ...
-(2*(3*te*v0 - 5*xd + 2*te*ve))/te^3 ...
                                   0 ...
                                  v0 ...
                                  x0 ...
                                  ];
end