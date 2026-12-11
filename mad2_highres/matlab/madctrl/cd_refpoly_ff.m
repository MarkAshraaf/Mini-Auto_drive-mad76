function cff = cd_refpoly_ff(c, k, T, Tt, kr, Ti)
% cff = cd_refpoly_ff(c, k, T, Tt, kr, Ti)
% generates polynomial for offline feed-forward control signal
% from quintal polynomial with coefficients c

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

cd1 = [ 0, polyder(c) ];
cd2 = [ 0, 0, polyder(cd1) ];
cd3 = [ 0, 0, 0, polyder(cd2) ];
%cd4 = [ 0, 0, 0, 0, polyder(cd3) ];
cff = ...
    Ti*T*Tt / (kr*k) * cd3 + ...
    Ti*(T+Tt) / (kr*k) * cd2 + ...
    Ti * (1 + 1/(kr*k)) * cd1 + ...
    c;
end