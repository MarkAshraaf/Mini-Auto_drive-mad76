
function grdwindow = mbc_grid_inertial_grd_window(center_pose, ds, grd, a1total, a2total, windowx, windowy)
% old header function grdwindow = mbc_grid_inertial_grd_window(track, ds, grd, windowx, windowy)

%#codegen
%
% grdwindow = mbc_grid_inertial_grd_window(track, x, ds, grd, windowx, windowy)
% center_pose (center_pose = [ wx; wpsi; ws1; ws2; wkappa ];) is a vector
% which brings the posititon Info of the vehicle (used to fit in Simulink
% Model)
% ds is the resolution of the grid (normally 0.001 is used whichmeans 1000^2
% cells per squaremeter)
% grd is the grid which should be Rotated and cutted
% a1total is the horizontal track size [ m ]
% a2total is the vertical track size [ m ]
% windowx is the x size of the windowed grid [ m ]
% windowy is the y size of the windowed grid [ m ]


% MODBAS CAR mbc
% Copyright (c) 2020, Nick Behr

% center_pose = [ wx; wpsi; ws1; ws2; wkappa ];

% Values for the angle and rearaxleposition

rearaxleposition = [center_pose(3) ; center_pose(4)];

localpsi = -center_pose(2); %localpsi = -center_pose(2);

% Values for the angle and rearaxleposition old


%tangentialvectorcenter = mbc_ppval(track.center.ppd , x);


%rearaxleposition = mbc_ppval(track.center.pp , x);





% filling matrix to cut window
% boundary = max(windowx , windowy); %changed cause error could happen but
%now much longer time needed

boundary = round(max(a2total , a1total)- min(a1total , a2total) + max(windowx , windowy));

newgrd = zeros(uint64(size(grd , 1) + boundary * 2 / ds) ,uint64(size(grd , 2) + boundary * 2 / ds));

newgrd(boundary / ds + 1  :  boundary / ds + size(grd , 1) , boundary / ds + 1  :  boundary / ds + size(grd , 2)) = grd;


% adjusting rearaxleposition 
rearaxleposition(1) = rearaxleposition(1) + boundary;
rearaxleposition(2) = rearaxleposition(2) + boundary;

% middle point where the map gets rotated around
middlepoint = [size(newgrd , 2) * 0.5 * ds ; size(newgrd , 1) * 0.5 * ds];


% vector from vehiclepoint to middlepoint
vectorvehiclepointtomiddlepoint = rearaxleposition - middlepoint;

% calculating rotationsmatrix old

 %localpsi = -atan2(tangentialvectorcenter(2), tangentialvectorcenter(1));

rotationmatrix = [cos(localpsi) -sin(localpsi); sin(localpsi) cos(localpsi)];

% new rearaxleposition in rotated grid
newvehiclepoint = (rotationmatrix * vectorvehiclepointtomiddlepoint + middlepoint);

% radiant to degree
localpsi = localpsi * 180 / pi;

if localpsi < 0
    localpsi = localpsi + 360;
end

% rotating grid
rotatedgrid = imrotate(newgrd, localpsi, 'crop');

% new rotated and cutted grid with 
grdwindow = rotatedgrid(uint64(size(newgrd , 1) - (newvehiclepoint(2) + windowy / 2) / ds + boundary) + 1  : uint64(size(newgrd, 1) - (newvehiclepoint(2) - windowy / 2) / ds + boundary), uint64(newvehiclepoint(1) / ds + boundary) + 1  :  uint64(newvehiclepoint(1) / ds + boundary + windowx / ds));

% imshow is not supported for code-generation! (DB 21.09.2020)
% imshow(grdwindow);

end