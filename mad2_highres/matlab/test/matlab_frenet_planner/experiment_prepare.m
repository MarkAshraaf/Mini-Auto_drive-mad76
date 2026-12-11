% run prepare script to get the track description
addpath('../../madctrl');
s30_p3_d31_data;

map = binaryOccupancyMap(P_og_grid, 1/P_og_resolution);
stateValidator = validatorOccupancyMap;
stateValidator.Map = map;

refPath = track.center.points(2:3, 1:60)';

v_ref = 1.0;

planner = trajectoryOptimalFrenet(refPath, stateValidator);

initFrenetState = cart2frenet(planner, [1.2, 0.25, 0, 0, 0, 0]);
