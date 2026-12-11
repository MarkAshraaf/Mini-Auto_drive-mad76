
function grd = mbc_grid_inertial_makeoccupancygrid2(track, a1total, a2total, ds, safety1, safety2)
%#codegen
%
% grd=mbc_grid_inertial_makeoccupancygrid2safetys(track,a1total,a2total,ds,safety1,safety2)
% track is MAD track created by mbc_track_create
% a1total is the horizontal track size [ m ]
% a2total is the vertical track size [ m ]
% ds is the resolution of the grid (normally 0.001 is used whichmeans 1000^2 cells per squaremeter)
% safety1 is the smaller safety distance [ m ]
% safety2 is the larger safety distance [ m ]
% grd is a occupancy map containing left and right curbs without obstacles with 0 for non occupied spaces, 1 for occupied spaces with the larger safety distance and 2 for occupied spaces with the smaller safety distance

% MODBAS CAR mbc
% Copyright (c) 2020, Nick Behr

% dx is the calculated step size parameter so the left and right curb paths will be continious
dx = track.center.points(1, end) / (safety1 / 2);
% create occupancy map for safety1
map1 = occupancyMap(a1total, a2total, 1/ds);
% create occupancy map for safety2
map2 = occupancyMap(a1total, a2total, 1/ds);

% occupies the roadsides in the needed resolution
x=0:(track.center.points(1, end) / dx)  :  track.center.points(1, end);
ppvalright = transpose(ppval(track.right.pp, x)); %ppval was used because mbc_ppval had a bug which led to the last Element being 0
ppvalleft = transpose(ppval(track.left.pp, x));

setOccupancy(map1 , [ppvalright(: , 1) ppvalright(: , 2)] , 1);
setOccupancy(map1 , [ppvalleft(: , 1) ppvalleft(: , 2)] , 1);
setOccupancy(map2 , [ppvalright(: , 1) ppvalright(: , 2)] , 1);
setOccupancy(map2 , [ppvalleft(: , 1) ppvalleft(: , 2)] , 1);

% applies the safety distances to the map
inflate(map1 , safety1);
inflate(map2 , safety2);
% creates 1 matrix outof 2 maps
mat1 = occupancyMatrix(map1);
mat2 = occupancyMatrix(map2);
grd = int8(((mat1 + mat2) * 2 - 2));

end