%% Copyright (C) 2021 Frank Traenkle
%%
%% This file is part of MODBAS MB-RT.
%%
%% MODBAS MB-RT is free software: you can redistribute it and/or modify
%% it under the terms of the GNU Lesser General Public License as published by
%% the Free Software Foundation, either version 3 of the License, or
%% (at your option) any later version.
%%
%% MODBAS MB-RT is distributed in the hope that it will be useful,
%% but WITHOUT ANY WARRANTY; without even the implied warranty of
%% MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
%% GNU Lesser General Public License for more details.
%%
%% You should have received a copy of the GNU Lesser General Public License
%% along with MODBAS MB-RT.  If not, see <http://www.gnu.org/licenses/>.
%%
%% Address: Frank Traenkle, Hochschule Heilbronn,
%%          Max-Planck-Str. 39, D-74081 Heilbronn, Germany
%%          frank.traenkle@hs-heilbronn.de

function blkStruct = slblocks
Browser.Library = 'mbrt_lib';
Browser.Name = 'MODBAS MBRT';
blkStruct.Browser = Browser;
end
