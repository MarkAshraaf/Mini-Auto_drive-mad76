function grd = mbc_grid_frenet_set_obstacle(grd, x1, y1, x2, y2)
%#codegen
%
% MODBAS CAR mbc
% Copyright (c) 2020, Frank Traenkle

i1 = max(floor(x1 / grd.dx) + 1, 1);
i2 = min(ceil(x2 / grd.dx) + 1, length(grd.x));
j1 = max(floor(y1 / grd.dy) + 1, 1);
j2 = min(ceil(y2 / grd.dy) + 1, length(grd.y));
grd.p(j1:j2,i1:i2) = 1;
end