function grid = mbc_grid(ppright, ppleft, x0, x1, dx, dy)
%#codegen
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

x = x0:dx:x1;
sr = mbc_ppval(ppright, x);
sl = mbc_ppval(ppleft, x);
width = norm(sl(:,1) - sr(:,1));
y = 0:dy:width;
grid = struct('p', zeros(length(y)-1, length(x)-1), ...
    'x', x, ...
    'y', y, ...
    's', kron(sr, ones(length(y), 1)) + kron(sl - sr, y') / width ...
    );
end