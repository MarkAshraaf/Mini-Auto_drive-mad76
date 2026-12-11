function [occupancyMap] = mbc_driving_scenario_create_occupancy_map(scenario)

%%
% Author:       Roman Ulrich
% Date:         20.07.2022
% Description:  This function is based on the Matlab example 
%               (CreateEgoCentricOccupancyMapUsingBinaryOccupancyMapExample) 
%               created by MathWorks (Copyright 2019 The MathWorks, Inc.)
%               function is transferred a driving scenario object in to OccupancyMap. 

%% Inputs
% drivingScenario - traffic scenario with roads and actors 

%% Output
% occupancyMap - 


%% Extract map size from the scenario 
puffer_faktor = 1; % Offset factor for buffer in the map size
scenario_size= [0 3000 0 0; 0 3000 0 0]; % size scenario [ max min disctence for x ; max min disctence for y ]
temp_max_x_flag = 0;
temp_min_x_flag = 0;
temp_max_y_flag = 0;
temp_min_y_flag = 0;
for x = 1:size(scenario.roadBoundaries,2)
    % Extract x size 
    if max(scenario.roadBoundaries{x}(:,1))+puffer_faktor > scenario_size(1,1)
        scenario_size(1,1) = max(scenario.roadBoundaries{x}(:,1))+puffer_faktor;
        temp_max_x_flag = 1;
    end
    if min(scenario.roadBoundaries{x}(:,1)) < scenario_size(1,2)
        scenario_size(1,2) = min(scenario.roadBoundaries{x}(:,1));
        temp_min_x_flag = 1;
    end
    if temp_max_x_flag && temp_min_x_flag == 1 
        scenario_size(1,3) = scenario_size(1,1) + (scenario_size(1,2));
        scenario_size(1,4) = scenario_size(1,1) + abs(scenario_size(1,2));
        temp_max_x_flag = 0;
        temp_min_x_flag = 0;
    end
    % Extract y size 
    if max(scenario.roadBoundaries{x}(:,2))+puffer_faktor > scenario_size(2,1)
        scenario_size(2,1) = max(scenario.roadBoundaries{x}(:,2))+puffer_faktor;
        temp_max_y_flag = 1;
    end
    if min(scenario.roadBoundaries{x}(:,2)) < scenario_size(2,2)
        scenario_size(2,2) = min(scenario.roadBoundaries{x}(:,2));
        temp_min_y_flag = 1;
    end
    if temp_max_y_flag && temp_min_y_flag == 1 
        scenario_size(2,3) = scenario_size(2,1) + (scenario_size(2,2));
        scenario_size(2,4) = scenario_size(2,1) + abs(scenario_size(2,2));
        temp_max_y_flag = 0;
        temp_min_y_flag = 0;
    end
end
scenario_size = round(scenario_size);
%% Create empty binaryOccupancyMap 
% Set the cost map to one and move the center to scenario 
max_size = max(max(scenario_size))+puffer_faktor;
occupancyMap = binaryOccupancyMap(max_size*1, max_size*1, 2);
setOccupancy(occupancyMap,ones(max_size*2, max_size*2));
occupancyMap.GridOriginInLocal = [-abs(min(scenario_size(:,2))-puffer_faktor),-max(scenario_size(2,2),12)];


%% Extract roadBoundaries from Szenario
rbs = roadBoundaries(scenario);
numCells = numel(rbs);
numRbElements = 0;
for i = 1:numCells
    numRbElements = numRbElements + size(rbs{i},1);
end
        
rbEgo = NaN(numRbElements+numCells-1, 3);
prevElement = 1;
for i = 1:numCells
    [numElements,d] = size(rbs{i});
    nextElement = prevElement + numElements;
    rbEgo(prevElement:nextElement-1,1:d) = rbs{i};
    prevElement = nextElement + 1;
end
roadBorders=[];
for index =1:length(rbEgo)
    boundary = rbEgo(index,:);
    roadBorders = [roadBorders; boundary(:, [1, 2])];
end


%% This step is to find the road boundaries which are fall inside egoMap
% bounds and discards which are not fall inside
    if ~isempty(roadBorders)
        % Find bounds of egoMap
        [s1_Points, s2_Points] = meshgrid(0:0.5:(max_size));
        s1_Points = (s1_Points(:) + occupancyMap.XWorldLimits(1))';
        s2_Points = (s2_Points(:) + occupancyMap.YWorldLimits(1))';
        % Using inpolygon function will get the points inside road
        % boundaries
        % This will form the road region
        in = inpolygon(s1_Points, s2_Points, ...
                       roadBorders(:, 1),roadBorders(:, 2));

        % Find unoccupied space using egoMap bounds
        unoccupiedSpace = [s1_Points(in)', s2_Points(in)'];            
        unoccupiedSpace = unoccupiedSpace(unoccupiedSpace(:, 1) < ...
            occupancyMap.XWorldLimits(2) & ...
            unoccupiedSpace(:, 1) > occupancyMap.XWorldLimits(1) & ...
            unoccupiedSpace(:, 2) < occupancyMap.YWorldLimits(2) & ...
            unoccupiedSpace(:, 2) > occupancyMap.YWorldLimits(1), :);
    end

%% Set the occupancy of free space to 0
if ~isempty(unoccupiedSpace)
    setOccupancy(occupancyMap, unoccupiedSpace, 0);
end

end