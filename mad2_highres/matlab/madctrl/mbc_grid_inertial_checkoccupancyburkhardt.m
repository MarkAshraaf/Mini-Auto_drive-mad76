%% checkoccupancy checks if the vehicle dimensions dont collide with the given safety distance or an obstacle
% if the first variable of crash is 1 the safety1 is not fulfilled, if
% their is a second safety distance, the second variable is 1. This means
% safety distance 2 is not fulfilled, 0 means no collision.
function crash = mbc_grid_inertial_checkoccupancyburkhardt(grd, s1_array, s2_array, psi_array, ds, a2total, safety, P_p_c_1, P_p_c_2, P_p_rearaxle_1, P_p_frontaxle_1, P_p_rear_1)
%#codegen
%
% crash = checkoccupancy(track,a2total,dx,P_p_c_1,P_p_c_2,P_p_rearaxle_1,P_p_frontaxle_1,P_p_rear_1)
% grd is an occupancy map
% track is MAD track created by mbc_track_create
% ds is the resolution of the grid (normally 0.001 is used whichmeans 1000^2
% cells per squaremeter)
% a2total is the vertical track size [ m ] (needed because to get Matrix coordinates from cartesian
% safety ([ m ]) is the smaller or only safety distance of the occupancy grid, which is needed for the correct step size of the vehicle sides
% P_p_c_1 is the length of the car [ m ]
% P_p_c_2 is the width of the car [ m ]
% P_p_rearaxle_1 is the distance between IMU and rear axle [ m ]
% P_p_frontaxle_1 is the distance between IMU and front axle[ m ]
% P_p_rear_1 is the position of rear end of car [ m ]

% MODBAS CAR mbc
% Copyright (c) 2020, Nick Behr

crash = zeros(1 , 2);

%accuracy = track.center.points(1 , end) / (safety / 2);

% distance from rear 
rearaxletofront = P_p_rearaxle_1 + P_p_frontaxle_1 + (P_p_c_1 + P_p_rear_1 - (P_p_rearaxle_1 + P_p_frontaxle_1));

% checking where the outside points of the vehicle are and if they collide
% with the needed safety distance
%for x = 0  :  (track.optim.points(1 , end) / accuracy)  :  track.optim.points(1 , end)
 for x = 1 : length(s1_array)
  % calculating the corner points of the vehicle in the needed resolution  
  %tangentialvectoroptim = mbc_ppval(track.optim.ppd , x);
  
  %rearaxleposition = mbc_ppval(track.optim.pp , x);
  rearaxleposition = [s1_array(x);s2_array(x)];
      
  %localpsi = atan2(tangentialvectoroptim(2) , tangentialvectoroptim(1));
   localpsi = psi_array(x);
  rotationmatrix = [cos(localpsi) -sin(localpsi);sin(localpsi) cos(localpsi)];
  
  pointfrontleft = rotationmatrix * [rearaxletofront ; P_p_c_2/2] + rearaxleposition;
  pointfrontright = rotationmatrix * [rearaxletofront ; -P_p_c_2/2] + rearaxleposition;
  pointbackright = rotationmatrix * [P_p_rear_1 ; -P_p_c_2/2] + rearaxleposition;
  pointbackleft = rotationmatrix * [P_p_rear_1 ; P_p_c_2/2] + rearaxleposition;
  
  % checking the interpolated points of the frontside of the vehicle
  frontxpoints = linspace(pointfrontleft(1) , pointfrontright(1) , norm(pointfrontleft - pointfrontright) / safety);
  frontypoints = linspace(pointfrontleft(2) , pointfrontright(2) , norm(pointfrontleft - pointfrontright) / safety);
  faultfront = grd(sub2ind(size(grd) , int64((a2total / ds) - (frontypoints / ds)) , int64((frontxpoints / ds))));
  frontsafety1marker = ismember(2 , faultfront);
  frontsafety2marker = ismember(1 , faultfront);
  
  % checking the interpolated points of the rightside of the vehicle
  rightxpoints = linspace(pointfrontright(1) , pointbackright(1) , norm(pointfrontright  -pointbackright) / safety);
  rightypoints = linspace(pointfrontright(2) , pointbackright(2) , norm(pointfrontright - pointbackright) / safety);
  faultright = grd( sub2ind(size(grd) , int64((a2total / ds) - (rightypoints / ds)) , int64((rightxpoints / ds))));
  rightsafety1marker = ismember(2 , faultright);
  rightsafety2marker = ismember(1 , faultright);
  % checking the interpolated points of the backside of the vehicle
  backxpoints = linspace(pointbackright(1) , pointbackleft(1) , norm(pointbackright - pointbackleft) / safety);
  backypoints = linspace(pointbackright(2) , pointbackleft(2) , norm(pointbackright - pointbackleft) / safety);
  faultback = grd( sub2ind(size(grd) , int64((a2total / ds) - (backypoints / ds)) , int64((backxpoints / ds))));
  backsafety1marker = ismember(2 , faultback);
  backsafety2marker = ismember(1 , faultback);

  % checking the interpolated points of the leftside of the vehicle  
  leftxpoints = linspace(pointbackleft(1) , pointfrontleft(1) , norm(pointbackleft - pointfrontleft) / safety);
  leftypoints = linspace(pointbackleft(2) , pointfrontleft(2) , norm(pointbackleft - pointfrontleft) / safety);
  faultleft = grd( sub2ind(size(grd) , int64((a2total / ds) - (leftypoints / ds)) , int64((leftxpoints / ds))));
  leftsafety1marker = ismember(2 , faultleft);
  leftsafety2marker = ismember(1 , faultleft);

  % safes the result into the variable crash
  if(leftsafety1marker == 1 || backsafety1marker == 1 || rightsafety1marker == 1 || frontsafety1marker == 1)
     
      crash(2) = 1;
      
  end
  
  if(leftsafety2marker == 1 || backsafety2marker == 1 || rightsafety2marker == 1 || frontsafety2marker == 1)
      
     crash(1) = 1;
     
  end
  
    
 

      
end
end
