
function grd = mbc_grid_inertial_vehicleobstacles(grd, safety, ds, vehiclepositions, P_p_c_1, P_p_c_2, P_p_rear_1)

rearaxletofront = P_p_c_1 + P_p_rear_1;

map = binaryOccupancyMap(size(grd , 2)*ds , size(grd , 1) * ds , 1 / ds);

for j = 1  :  size(vehiclepositions  ,2)     
%#codegen
%
% grd = mbc_grid_inertial_vehicleobstacles(grd,safety,vehiclepositions,P_p_rearaxle_1,P_p_frontaxle_1,P_p_c_1,P_p_c_2,P_p_rear_1)
% grd is an occupancy map
% safety ([ m ]) is the safety distance for the vehicles, which is needed for the correct step size of the vehicle sides
% ds is the resolution of the input occupancy map
% vehiclepositions are the midrearaxlepositions[xpositions;ypositions;angle] for obstacle vehicles
% vehiclepositions = [1.2 , 0.8;....
%                     0.8 , 1.1;....
%                     0.8 , 3]; 
% P_p_c_1 is the length of the car [ m ]
% P_p_c_2 is the width of the car [ m ]

% P_p_rear_1 is the position of rear end of car [ m ]

% MODBAS CAR mbc
% Copyright (c) 2020, Nick Behr
    
    % calculating corner points
    rotationmatrix = [cos(vehiclepositions(3 , j)) -sin(vehiclepositions(3 , j)) ; sin(vehiclepositions(3 , j)) cos(vehiclepositions(3 , j))];
    
    pointfrontleft = rotationmatrix * [rearaxletofront ; P_p_c_2/2] + [vehiclepositions(1 , j) ; vehiclepositions(2 , j)];
    
    pointfrontright = rotationmatrix * [rearaxletofront ; -P_p_c_2/2] + [vehiclepositions(1 , j) ; vehiclepositions(2 , j)];
    
    pointbackright = rotationmatrix * [P_p_rear_1 ; -P_p_c_2/2] + [vehiclepositions(1 , j) ; vehiclepositions(2 , j)];
    
    pointbackleft = rotationmatrix * [P_p_rear_1 ; P_p_c_2/2] + [vehiclepositions(1 , j) ; vehiclepositions(2 , j)];
    
    % number of points width
    pointswidth = P_p_c_2 / safety;

    % number of points length
    pointslength = P_p_c_1 / safety;    
    
    % interpolating side points of the vehicle and setting the occupancy
    % for the 2 safety distances
    xpointsfront = transpose(linspace(pointfrontleft(1) , pointfrontright(1) , pointswidth));
    ypointsfront = transpose(linspace(pointfrontleft(2) , pointfrontright(2) , pointswidth));
    
    setOccupancy(map , [xpointsfront ypointsfront] , 1);
    
    xpointsright = transpose(linspace(pointfrontright(1) , pointbackright(1) , pointslength));
    ypointsright = transpose(linspace(pointfrontright(2) , pointbackright(2) , pointslength));
    
    setOccupancy(map , [xpointsright ypointsright] , 1);
    
    xpointsback = transpose(linspace(pointbackright(1) , pointbackleft(1) , pointswidth));
    ypointsback = transpose(linspace(pointbackright(2) , pointbackleft(2) , pointswidth));
    
    setOccupancy(map , [xpointsback ypointsback] , 1);
   
    xpointsleft = transpose(linspace(pointbackleft(1) , pointfrontleft(1) , pointslength));
    ypointsleft = transpose(linspace(pointbackleft(2) , pointfrontleft(2) , pointslength));
    
    setOccupancy(map , [xpointsleft ypointsleft] , 1);
    
    
    
    
    
   
  
    
end

inflate(map , safety);

grd1 = occupancyMatrix(map);

% combining the input and vehicle positions Grid

grd = grd + grd1; 

end