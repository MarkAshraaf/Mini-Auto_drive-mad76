 function helperSLVisualizePath(pose_ego, pose_target, steer_ego, steer_target, velocity_target, refPoses, costmapStruct, vehicleDimsStruct, varargin)

%helperSLVisualizePath visualize reference path and vehicle position.

% Copyright 2017-2019 The MathWorks, Inc.

if nargin == 10
    isParkingManeuver = varargin{1};
    parkCostmapSize   = varargin{2};
else
    isParkingManeuver = false;
    parkCostmapSize   = 0;
end

persistent pathPoints vehicleDims costmap vehicleBodyHandle axesHandle isParkingMode...
           vehicleBodyHandle_2 plotPosesFrenet i c r pathplot plotTrajectory clearTrajectory poseBuffer

if isempty(costmap)
    % Initialize vehicle dimensions object
    vehicleDims = vehicleDimensions( ...
        vehicleDimsStruct.Length, ...
        vehicleDimsStruct.Width, ...
        vehicleDimsStruct.Height, ...
        'Wheelbase',        vehicleDimsStruct.Wheelbase, ...
        'RearOverhang',     vehicleDimsStruct.RearOverhang, ...
        'WorldUnits',       char(vehicleDimsStruct.WorldUnits));
    
    ccConfig = inflationCollisionChecker(vehicleDims, 5);
    
    % Initialize vehicleCostmap object
    costmap = vehicleCostmap(costmapStruct.Costs, ...
        'FreeThreshold',     costmapStruct.FreeThreshold, ...
        'OccupiedThreshold', costmapStruct.OccupiedThreshold, ...
        'MapLocation',       costmapStruct.MapExtent([1, 3]), ...
        'CellSize',          costmapStruct.CellSize, ...
        'CollisionChecker',  ccConfig);
end

if isempty(pathPoints)
    pathPoints = zeros(size(refPoses, 1), 2);
end

if isempty(isParkingMode)
    isParkingMode = false;
end

if isempty(axesHandle)
    axesHandle = 0;
end

% Plot smooth path and map
if ~isequal(pathPoints, refPoses(:,1:2))
    % Initialize figure
    if ~any(pathPoints)
        % Plot path
        fh1=figure;
        fh1.Name        = 'Automated Parking Valet';
        fh1.NumberTitle = 'off';
        axesHandle      = axes(fh1);
        plot(costmap, 'Parent', axesHandle, 'Inflation', 'off');
        legend off
        axis tight
        title(axesHandle, 'Global costmap');
        hold(axesHandle, 'on');
        
        axesHandle.XLim = costmap.MapExtent(1:2);
        axesHandle.YLim = costmap.MapExtent(3:4);
    end
    
    % Plot smooth path
    delete(pathplot)
    pathplot = plot(axesHandle, refPoses(:,1), refPoses(:,2),'b--', 'LineWidth', 0.5);

    clearTrajectory = true;

    % Update path points for the new path segment
    pathPoints = refPoses(:,1:2);
end

% Plot trajectory

if clearTrajectory
    poseBuffer = [0 0];
    clearTrajectory = false;
else
end

if isempty(poseBuffer)
    poseBuffer = [pose_ego(1), pose_ego(2)];
else
    poseBuffer(end+1, :) = [pose_ego(1), pose_ego(2)];
end

delete(plotTrajectory)
plotTrajectory = plot(axesHandle, poseBuffer(:, 1), poseBuffer(:, 2), 'r.');
%plot(axesHandle, pose_ego(1), pose_ego(2), 'r.');

%% Plot reference frenet path
posesFrenet = [6 11 315;...
               40 2.5 0;...
               75 10 45;...
               80 26 90;...
               75 44 135;...
               43 51 180;...
               10 46 225;...
               2 27 270;...
               6 11 315];

refFrenetPath = referencePathFrenet([posesFrenet(:, 1), posesFrenet(:, 2), deg2rad(posesFrenet(:, 3))]);
if isempty(plotPosesFrenet)
    plotPosesFrenet = interpolate(refFrenetPath, [1:round(refFrenetPath.PathLength)]);
    %plot(axesHandle, plotPosesFrenet(:, 1), plotPosesFrenet(:, 2), 'g--')
else
end

%% Plot Intersection Area
if isempty(r)
    r = rectangle('Position', [30, 1, 25, 5], 'FaceColor', [1 0 0 0.1], 'EdgeColor',[1 0 0 0.1]);
else
end

%% Plot Horizon

targetPosition = closestPoint(refFrenetPath, pose_target);
arcLen = targetPosition(6);

arcLenEnd = arcLen + velocity_target*10;
if arcLenEnd > refFrenetPath.PathLength
    arcLenEnd = mod(arcLenEnd, refFrenetPath.PathLength);
    plotposes = interpolate(refFrenetPath, [arcLen:refFrenetPath.PathLength]);
    plotposes = [plotposes; interpolate(refFrenetPath, [0:arcLenEnd])];
else
    plotposes = interpolate(refFrenetPath, [arcLen:arcLenEnd]);
end

if isempty(c)
    c = plot(axesHandle, plotposes(:, 1), plotposes(:, 2), 'g', 'LineWidth', 2);
else
    delete(c)
    c = plot(axesHandle, plotposes(:, 1), plotposes(:, 2),'g', 'LineWidth', 2);
end


    
%% Plot ego vehicle
if isempty(vehicleBodyHandle) 
    vehicleBodyHandle = helperPlotVehicle(pose_ego, vehicleDims, steer_ego, 'Parent', axesHandle);
else
    vehicleShapes = helperVehiclePolyshape(pose_ego, vehicleDims, steer_ego);    
    for n = 1 : numel(vehicleBodyHandle)
        vehicleBodyHandle(n).Shape = vehicleShapes(n);
    end
end

% Plot target vehicle
if isempty(vehicleBodyHandle_2) 
    vehicleBodyHandle_2 = helperPlotVehicle(pose_target, vehicleDims, steer_target, 'Parent', axesHandle);
else
    vehicleShapes = helperVehiclePolyshape(pose_target, vehicleDims, steer_target);    
    for n = 1 : numel(vehicleBodyHandle_2)
        vehicleBodyHandle_2(n).Shape = vehicleShapes(n);
    end
end

% Plot the local costmap with the planned parking maneuver path
if isParkingManeuver && ~isParkingMode % Draw once
    isParkingMode   = isParkingManeuver;
    fh2=figure;
    fh2.Name        = 'Parking Maneuver';
    fh2.NumberTitle = 'off';
    localMapAxes    = axes(fh2);
    plot(costmap, 'Parent', localMapAxes, 'Inflation', 'off');
    legend off
    axis tight
    title(localMapAxes, 'Local costmap');
    hold(localMapAxes, 'on');
    
    % Plot smooth path
    plot(localMapAxes, refPoses(:,1), refPoses(:,2),'b', 'LineWidth', 2);
    
    % Plot vehicle
    helperPlotVehicle(pose_ego, vehicleDims, steer_ego, 'Parent', localMapAxes);
    
    localMapAxes.XLim = [pose_ego(1)-parkCostmapSize/2, pose_ego(1)+parkCostmapSize/2];
    localMapAxes.YLim = [pose_ego(2)-parkCostmapSize/2, pose_ego(2)+parkCostmapSize/2];
end

drawnow('limitrate');

end


