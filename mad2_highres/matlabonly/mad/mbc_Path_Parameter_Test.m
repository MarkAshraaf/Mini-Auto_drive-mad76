% condition to execute this skritp is:
% - Costmap is already exist


% Define a start and goal pose as [x,y,theta]
startPose = [23.7668    2.2882   10.5617];   % [meters, meters, degrees]
goalPose  = [20	32	255];



% Create an RRT planner
connDistance  = 5;  % Maximum distance between RRT nodes
minIterations = 1500; 
GoalTolerance      = [0.5, 0.5, 5];
minTurningRadius = 7; 
planner = pathPlannerRRT(costmap, ...
   'ConnectionDistance',connDistance, ...
   'MinIterations', minIterations, ...
   'minTurningRadius', minTurningRadius, ...
   'GoalTolerance', GoalTolerance, ...
   'ConnectionMethod',  'Dubins');
 %  'ConnectionMethod',  'Reeds-Shepp');

% Plan a path
refPath = plan(planner, startPose, goalPose);
[refPoses, directions]       = interpolate(refPath);

% Plot the planner with exploration tree
figure, plot(planner, 'Tree', 'on')