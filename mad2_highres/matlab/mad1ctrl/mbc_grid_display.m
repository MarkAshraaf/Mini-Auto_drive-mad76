function mbc_grid_display(g)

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


siz = size(g.p);
for i = 1:siz(1) % rows
    for j = 1:siz(2) % cols
        patch([ g.s(i,j) g.s(i,j+1) g.s(i+1,j+1) g.s(i+1,j) ], ...
            [ g.s(siz(1)+1+i,j) g.s(siz(1)+1+i,j+1) g.s(siz(1)+1+i+1,j+1) g.s(siz(1)+1+i+1,j) ], ...
            [ g.p(i,j) 0 0]);
    end
end
end