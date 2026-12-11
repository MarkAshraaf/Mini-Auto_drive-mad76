
function [grd] = mbc_grid_inertial_makeoccupancygrid_filled(track, a1total, a2total, ds, safety, trackwidth)
%#codegen
%
% grd=mbc_grid_inertial_makeoccupancygrid_filled(track,a1total,a2total,ds,safety)
% revised version of mbc_grid_inertial_makeoccupancygrid of N.Behr where
% the whole track is filled instead of only the right % left spline
% track is MAD track created by mbc_track_create
% a1total is the horizontal track size [ m ]
% a2total is the vertical track size [ m ]
% ds is the resolution of the grid (normally 0.001 is used whichmeans 1000^2
% cells per squaremeter)
% safety is the safety distance [ m ]
% trackwidth is the width of the track [ m ]
% grd is a occupancy map containing left and right curbs without obstacles with 0 for non occupied spaces, 1 for occupied spaces 

% MODBAS CAR mbc
% Copyright (c) 2021, David Brust

% dx is the calculated step size parameter so the left and right curb paths will be continious
dx = track.center.points(1 , end) / (safety / 2);

% create occupancy map for safety
map = binaryOccupancyMap(a1total, a2total, 1 / ds);
% setOccupancy(map , [0.2212 0.3103] , 1); % delete comments
% setOccupancy(map , [1.5758 0.15] , 1);
% setOccupancy(map , [0.9737 1.65] , 1);

% occupies the roadsides in the needed resolution
x=0:(track.center.points(1 , end) / dx)  :  track.center.points(1 , end);

% CHANGE 11.01.2021 DB: subtract ds/2 to make sure that the actual path is
% in the middle of the grid
ppvalright = transpose(ppval(track.right.pp , x) - ds/2);
ppvalleft = transpose(ppval(track.left.pp , x) - ds/2);
% ppvalright = transpose(ppval(track.right.pp , x)); %ppval was used because mbc_ppval had a bug which led to the last Element being 0
% ppvalleft = transpose(ppval(track.left.pp , x));

% center spline
ppvalcenter = transpose(ppval(track.center.pp , x) - ds/2);
setOccupancy(map , [ppvalcenter(: , 1) ppvalcenter(: , 2)] , 1);

% inflate center spline
inflate(map, (trackwidth/2)-safety);

% setOccupancy(map , [ppvalright(: , 1) ppvalright(: , 2)] , 1);
% setOccupancy(map , [ppvalleft(: , 1) ppvalleft(: , 2)] , 1);

% creates matrix 
grd = occupancyMatrix(map);

% invert matrix (1: occupied, 0: not occupied --> track should be not occupied!)
grd = ~grd;

end