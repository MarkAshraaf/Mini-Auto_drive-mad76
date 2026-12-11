%%
%% Mini-Auto-Drive
%%
%% Nick Behr
%%


%% safe driving corridor for mad
tic

% size of the track
axis([0 2.7 0 1.8]);

% safety distances in meters
safety1 = 0.01; % safety1 has to be the smaller distance
safety2 = 0.02;

% midrearaxlepositions[xpositions,ypositions,angle] for obstacle vehicles
vehiclepositions = [1.2 , 0.8;....
                    0.8 , 1.1;....
                    0.8 , 3]; 

% accuracyparameter, needed for the correct precision
accuracy = track.center.points(1,end)/(safety1/2);

% % maxlateralacceleration in g
% maxg = 1;

occMatrix = makeoccupancygrid2safetys(a1total,a2total,accuracy,track,safety1,safety2,vehiclepositions,P_p_rearaxle_1,P_p_frontaxle_1,P_p_c_1,P_p_c_2,P_p_rear_1);

crash = checkoccupancy(occMatrix,track,accuracy,safety1,P_p_c_1,P_p_c_2,P_p_rearaxle_1,P_p_frontaxle_1,P_p_rear_1,a2total);

toc

%% functions
%% makeoccupancygrid creates two matrices for 2 safety distances and occupies the spots which are occupied
function occMatrix2safetys=makeoccupancygrid2safetys(a1total,a2total,accuracy,track,safety1,safety2,vehiclepositions,P_p_rearaxle_1,P_p_frontaxle_1,P_p_c_1,P_p_c_2,P_p_rear_1)
% create occupancy map for safety1
map1 = occupancyMap(a1total,a2total,1000);
% create occupancy map for safety2
map2 = occupancyMap(a1total,a2total,1000);

% occupies the roadsides in the needed resolution
 x=0:(track.center.points(1,end)/accuracy):track.center.points(1,end);
    ppvalright = transpose(ppval(track.right.pp,x));
    ppvalleft = transpose(ppval(track.left.pp,x));
    setOccupancy(map1,[ppvalright(:,1) ppvalright(:,2)],1);
    setOccupancy(map1,[ppvalleft(:,1) ppvalleft(:,2)],1);
    setOccupancy(map2,[ppvalright(:,1) ppvalright(:,2)],1);
    setOccupancy(map2,[ppvalleft(:,1) ppvalleft(:,2)],1);


% occupies the obstacle vehicles
[map1,map2] = vehicleobstacles(map1,map2,safety1,vehiclepositions,P_p_rearaxle_1,P_p_frontaxle_1,P_p_c_1,P_p_c_2,P_p_rear_1);

% applies the safety distances to the map
inflate(map1,safety1);
inflate(map2,safety2);
% creates 1 matrix outof 2 maps
mat1 = occupancyMatrix(map1);
mat2 = occupancyMatrix(map2);
occMatrix2safetys = int8((mat1+mat2)*5);

end
%% checkoccupancy checks if the vehicle dimensions dont collide with the given safety distance or an obstacle
% if the first variable of crash is 1 the safety1 is not fulfilled, if the
% second variable is 1 safety2 is not fulfilled, 0 means no collision
function crash = checkoccupancy(occMatrix,track,accuracy,safety1,P_p_c_1,P_p_c_2,P_p_rearaxle_1,P_p_frontaxle_1,P_p_rear_1,a2total)
crash = zeros(1,2);

rearaxletofront = P_p_rearaxle_1+P_p_frontaxle_1+(P_p_c_1+P_p_rear_1-(P_p_rearaxle_1+P_p_frontaxle_1));

% checking where the outside points of the vehicle are and if they collide
% with the needed safety distance
for x=0:(track.optim.points(1,end)/accuracy):track.optim.points(1,end)
  
  % calculating the corner points of the vehicle in the needed resolution  
  tangentialvectoroptim = ppval(track.optim.ppd,x);
  rearaxleposition = ppval(track.optim.pp,x);
  localpsi = atan2(tangentialvectoroptim(2),tangentialvectoroptim(1));
  rotationmatrix = [cos(localpsi) -sin(localpsi);sin(localpsi) cos(localpsi)];
  pointfrontleft = rotationmatrix*[rearaxletofront;P_p_c_2/2]+rearaxleposition;
  pointfrontright = rotationmatrix*[rearaxletofront;-P_p_c_2/2]+rearaxleposition;
  pointbackright = rotationmatrix*[P_p_rear_1;-P_p_c_2/2]+rearaxleposition;
  pointbackleft = rotationmatrix*[P_p_rear_1;P_p_c_2/2]+rearaxleposition;

  % checking the interpolated points of the frontside of the vehicle
  frontxpoints = linspace(pointfrontleft(1),pointfrontright(1),norm(pointfrontleft-pointfrontright)/safety1);
  frontypoints = linspace(pointfrontleft(2),pointfrontright(2),norm(pointfrontleft-pointfrontright)/safety1);
  faultfront = occMatrix(sub2ind(size(occMatrix),int64((a2total*1000)-(frontypoints*1000)),int64((frontxpoints*1000))));
  frontsafety1marker = ismember(10,faultfront);
  frontsafety2marker = ismember(7,faultfront);
  
  % checking the interpolated points of the rightside of the vehicle
  rightxpoints = linspace(pointfrontright(1),pointbackright(1),norm(pointfrontright-pointbackright)/safety1);
  rightypoints = linspace(pointfrontright(2),pointbackright(2),norm(pointfrontright-pointbackright)/safety1);
  faultright = occMatrix( sub2ind(size(occMatrix),int64((a2total*1000)-(rightypoints*1000)),int64((rightxpoints*1000))));
  rightsafety1marker = ismember(10,faultright);
  rightsafety2marker = ismember(7,faultright);
  % checking the interpolated points of the backside of the vehicle
  backxpoints = linspace(pointbackright(1),pointbackleft(1),norm(pointbackright-pointbackleft)/safety1);
  backypoints = linspace(pointbackright(2),pointbackleft(2),norm(pointbackright-pointbackleft)/safety1);
  faultback = occMatrix( sub2ind(size(occMatrix),int64((a2total*1000)-(backypoints*1000)),int64((backxpoints*1000))));
  backsafety1marker = ismember(10,faultback);
  backsafety2marker = ismember(7,faultback);

  % checking the interpolated points of the leftside of the vehicle  
  leftxpoints = linspace(pointbackleft(1),pointfrontleft(1),norm(pointbackleft-pointfrontleft)/safety1);
  leftypoints = linspace(pointbackleft(2),pointfrontleft(2),norm(pointbackleft-pointfrontleft)/safety1);
  faultleft = occMatrix( sub2ind(size(occMatrix),int64((a2total*1000)-(leftypoints*1000)),int64((leftxpoints*1000))));
  leftsafety1marker = ismember(10,faultleft);
  leftsafety2marker = ismember(7,faultleft);

  % safes the result into the variable crash
  if(leftsafety1marker==1||backsafety1marker==1||rightsafety1marker==1||frontsafety1marker==1)
      % disp("crash10")
      crash(1) = crash(1)+1;
  end
  if(leftsafety2marker==1||backsafety2marker==1||rightsafety2marker==1||frontsafety2marker==1)
      % disp("crash7")
     crash(2) = crash(2)+1;
  end
   
    
 

      
end
end

%% vehicleobstacles occupies the spots where a given vehicle is standing



function [map1,map2] = vehicleobstacles(map1,map2,safety1,vehiclepositions,P_p_rearaxle_1,P_p_frontaxle_1,P_p_c_1,P_p_c_2,P_p_rear_1)
rearaxletofront = P_p_rearaxle_1+P_p_frontaxle_1+(P_p_c_1+P_p_rear_1-(P_p_rearaxle_1+P_p_frontaxle_1));
for j=1:size(vehiclepositions,2) 
    
    
    % calculating corner points
    rotationmatrix = [cos(vehiclepositions(3,j)) -sin(vehiclepositions(3,j));sin(vehiclepositions(3,j)) cos(vehiclepositions(3,j))];
    pointfrontleft = rotationmatrix*[rearaxletofront;+P_p_c_2/2]+[vehiclepositions(1,j);vehiclepositions(2,j)];
    pointfrontright = rotationmatrix*[rearaxletofront;-P_p_c_2/2]+[vehiclepositions(1,j);vehiclepositions(2,j)];
    pointbackright = rotationmatrix*[P_p_rear_1;-P_p_c_2/2]+[vehiclepositions(1,j);vehiclepositions(2,j)];
    pointbackleft = rotationmatrix*[P_p_rear_1;+P_p_c_2/2]+[vehiclepositions(1,j);vehiclepositions(2,j)];
    
    % interpolating side points of the vehicle and setting the occupancy
    % for the 2 safety distances
    xpointsfront = transpose(linspace(pointfrontleft(1),pointfrontright(1),norm(pointfrontleft-pointfrontright)/safety1));
    ypointsfront = transpose(linspace(pointfrontleft(2),pointfrontright(2),norm(pointfrontleft-pointfrontright)/safety1));
    
    setOccupancy(map1,[xpointsfront ypointsfront],1);
    setOccupancy(map2,[xpointsfront ypointsfront],1);
    
    xpointsright = transpose(linspace(pointfrontright(1),pointbackright(1),norm(pointfrontright-pointbackright)/safety1));
    ypointsright = transpose(linspace(pointfrontright(2),pointbackright(2),norm(pointfrontright-pointbackright)/safety1));
    
    setOccupancy(map1,[xpointsright ypointsright],1);
    setOccupancy(map2,[xpointsright ypointsright],1);
    
    xpointsback = transpose(linspace(pointbackright(1),pointbackleft(1),norm(pointbackright-pointbackleft)/safety1));
    ypointsback = transpose(linspace(pointbackright(2),pointbackleft(2),norm(pointbackright-pointbackleft)/safety1));
    
    setOccupancy(map1,[xpointsback ypointsback],1);
    setOccupancy(map2,[xpointsback ypointsback],1);
    
    xpointsleft = transpose(linspace(pointbackleft(1),pointfrontleft(1),norm(pointbackleft-pointfrontleft)/safety1));
    ypointsleft = transpose(linspace(pointbackleft(2),pointfrontleft(2),norm(pointbackleft-pointfrontleft)/safety1));
    
    setOccupancy(map1,[xpointsleft ypointsleft],1);
    setOccupancy(map2,[xpointsleft ypointsleft],1);
    
end
end

% 
%  function maxspeed=mbc_grid_inertial_lateral_acceleration(maxg,track)
% csv = 54000;
% csh = 59000;
% for i=0:(track.center.points(1,end)/accuracy):track.center.points(1,end)
%     point = ppval(track.optim.ppdd,i);
%     radius = 1/sqrt(point(1)^2+point(2)^2);
%     maxspeed = sqrt((maxg/9.81)*radius);
%  %ist imu = schwerpunkt??
% 
%     steeringangle = (P_p_l/radius)+(P_p_m*(maxspeed^2)*P_p_frontaxle_1)/(radius*P_p_l*csv)-(P_p_l*(maxspeed^2)*P_p_frontaxle_1)/(radius*P_p_l*csh);
%     disp(steeringangle)
% 
% 
% end
%  end
