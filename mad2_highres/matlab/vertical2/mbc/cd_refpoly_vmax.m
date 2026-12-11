function [ c, te ] = cd_refpoly_vmax(vmax, x0, xs)
% [ c, te ] = cd_refpoly_vmax(vmax, xs)
% generates quintal polynomial with maximum speed vmax
% vmax - maximum speed at te/2 [m/s]
% x0 - start position [ m ]
% xs - arc length to drive [ m ]

% MODBAS CAR mbc
% Copyright (c) 2020 Frank Traenkle
% http://www.modbas.de
%10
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

te = 15 * xs / (8 * vmax);
%c = cd_refpoly(te, x0, xs);
c = [ (65536*vmax^5)/(253125*xs^4), -(4096*vmax^4)/(3375*xs^3), (1024*vmax^3)/(675*xs^2), 0, 0, x0];
end