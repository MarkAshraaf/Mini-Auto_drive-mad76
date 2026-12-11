function costmap = helperSLCreateCostmap_R()
% helperSLCreateCostmap create a costmap for a parking lot.

% Copyright 2017-2018 The MathWorks, Inc.

% Load occupancy maps corresponding to 3 layers - obstacles, road
% markings, and used spots.
%mapLayers.StationaryObstacles = imread('stationary.bmp');
%mapLayers.RoadMarkings        = imread('MadBahn.bmp');
%mapLayers.ParkedCars          = imread('parked_cars.bmp');
% 
% mapLayers.RoadMarkings        = imread('square_track_2.bmp');
% %mapLayers.RoadMarkings        = imread('occupancy_map.bmp');
% 
% 
% 
% % Combine map layers struct into a single vehicleCostmap.
% combinedMap = mapLayers.RoadMarkings;
% %  ... + mapLayers.StationaryObstacles + mapLayers.ParkedCars;
% combinedMap = im2single(combinedMap);
% combinedMap = combinedMap(:, :, 1);
occupancy_map = evalin('base', 'occupancy_map');
res = 0.1; % meters
costmap = vehicleCostmap(occupancy_map, 'CellSize', res);
costmap.CollisionChecker.NumCircles = 2;
end