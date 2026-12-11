function costmap = helperSLCreateCostmap()
% helperSLCreateCostmap create a costmap for a parking lot.

% Copyright 2017-2018 The MathWorks, Inc.

% Load occupancy maps corresponding to 3 layers - obstacles, road
% markings, and used spots.
%mapLayers.StationaryObstacles = imread('stationary.bmp');
%mapLayers.RoadMarkings        = imread('MadBahn.bmp');
%mapLayers.ParkedCars          = imread('parked_cars.bmp');

%mapLayers.RoadMarkings        = imread('occupancy_map2');
%mapLayers.RoadMarkings        = imread('square_track_2.bmp');
%mapLayers.RoadMarkings        = imread('occupancy_map.bmp');



% Combine map layers struct into a single vehicleCostmap.
combinedMap = imread('occupancy_map2.bmp');
%  ... + mapLayers.StationaryObstacles + mapLayers.ParkedCars;
combinedMap = im2single(combinedMap);
combinedMap = combinedMap(:, :, 1);
res = 0.1; % meters
costmap = vehicleCostmap(combinedMap, 'CellSize', res);
costmap.CollisionChecker.NumCircles = 2;
end