% Mini-Auto-Drive
%
% System Parameters
%
% Copyright (c) 2020 Frank Traenkle
% http://www.modbas.de
%
% This file is part of Mini-Auto-Drive.
%
% Mini-Auto-Drive is free software: you can redistribute it and/or modify
% it under the terms of the GNU General Public License as published by
% the Free Software Foundation, either version 3 of the License, or
% (at your option) any later version.
%
% Mini-Auto-Drive is distributed in the hope that it will be useful,
% but WITHOUT ANY WARRANTY; without even the implied warranty of
% MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
% GNU General Public License for more details.
%
% You should have received a copy of the GNU General Public License
% along with Mini-Auto-Drive.  If not, see <http://www.gnu.org/licenses/>.


%% Add Current Path and Subfolders to Matlab 
currentPath = pwd;
addpath(genpath(append(currentPath,'\01_mbc')));
addpath(genpath(append(currentPath,'\02_helper_function')));
addpath(genpath(append(currentPath,'\03_model_references')));
addpath(genpath(append(currentPath,'\04_driving_scenario')));
addpath(genpath(append(currentPath,'\acc')));


%% Create Empty Scruct Object
scenario_struct = struct(   'track_parameter', cell(1), ...
                            'scenario', cell(1), ...
                            'waypoints', cell(1), ...
                            'headings_deg', cell(1), ...
                            'headings_rad', cell(1));

%% Create Race Track with driving Scenario Disgner

%scenario_struct.track_parameter.p_width:           track width in relation 1:24 [ m ]
%scenario_struct.track_parameter.scale_factor:     


route= 'CreateBugaTrack';
count_Lanes=2;

% Pameter definition 
scenario_struct.track_parameter = struct(   'p_width' , 0.25,...
                                            'scale_factor' , 24, ...
                                            'p_width_ds' , 0, ...
                                            'parkingLot_Space',0, ...
                                            'route',route, ...
                                            'count_Lanes',count_Lanes);
scenario_struct.track_parameter.p_width_ds = scenario_struct.track_parameter.p_width * scenario_struct.track_parameter.scale_factor;
scenario_struct.track_parameter.parkingLot_Space = 0.55*scenario_struct.track_parameter.scale_factor;

scale_multiply = 2;


% Creating drivingScenario object
scenario = drivingScenario ();
scenario_struct.scenario = struct( 'roadCenters',0,...
                                    'headings',0);
scenario_struct.waypoints = struct( 'inner',0,...
                                    'outer',0);
scenario_struct.headings_deg = struct( 'inner',0,...
                                    'outer',0);
scenario_struct.headings_rad = struct( 'inner',0,...
                                    'outer',0);




%% Select Track
% Track options 
% route = "CreateOval"
% route = "CreateRaceTrack"
% route = "CreateBugaTrack" 
% route = "CreateLaborTrack"


switch route
    case {"CreateOval", "CreateRaceTrack"}
        scenario_struct = mbc_driving_scenario_center_point_creater(scenario_struct);
    case {"CreateBugaTrack", "CreateLaborTrack"}
        % Creating Junction and Parkingslot like Mini-Auto-Drive
        % Creating roadCenters and headings

        scenario_struct = mbc_driving_scenario_center_point_creator(scenario_struct);
        scenario_struct.scenario.headings(end)=NaN;
        
        scenario = mbc_driving_scenario_create_junction(scenario, ...
                                                        [scenario_struct.scenario.roadCenters(4,1) scenario_struct.scenario.roadCenters(5,2) 0], ...
                                                        scenario_struct.track_parameter.p_width_ds, ...
                                                        0, ...
                                                        scenario_struct.track_parameter.scale_factor);
        scenario = mbc_driving_scenario_create_junction(scenario, ...
                                                        [scenario_struct.scenario.roadCenters(4,1)+scenario_struct.track_parameter.parkingLot_Space,scenario_struct.scenario.roadCenters(5,2) 0], ...
                                                        scenario_struct.track_parameter.p_width_ds, ...
                                                        0, ...
                                                        scenario_struct.track_parameter.scale_factor);
        scenario = mbc_driving_scenario_create_junction(scenario, ...
                                                        [scenario_struct.scenario.roadCenters(4,1)+scenario_struct.track_parameter.parkingLot_Space*2,scenario_struct.scenario.roadCenters(5,2) 0], ...
                                                        scenario_struct.track_parameter.p_width_ds, ...
                                                        0, ...
                                                        scenario_struct.track_parameter.scale_factor);
        
        scenario = mbc_driving_scenario_create_junction(scenario, ...
                                                        [scenario_struct.scenario.roadCenters(10,1), scenario_struct.scenario.roadCenters(11,2) 0], ...
                                                        scenario_struct.track_parameter.p_width_ds, ...
                                                        scenario_struct.scenario.headings(10,:), ...
                                                        scenario_struct.track_parameter.scale_factor);

        scenario = mbc_driving_scenario_create_junction(scenario, ...
                                                        [scenario_struct.scenario.roadCenters(10,1)-scenario_struct.track_parameter.parkingLot_Space, scenario_struct.scenario.roadCenters(11,2) 0], ...
                                                        scenario_struct.track_parameter.p_width_ds, ...
                                                        scenario_struct.scenario.headings(10,:), ...
                                                        scenario_struct.track_parameter.scale_factor);
        scenario = mbc_driving_scenario_create_junction(scenario, ...
                                                        [scenario_struct.scenario.roadCenters(10,1)-scenario_struct.track_parameter.parkingLot_Space*2, scenario_struct.scenario.roadCenters(11,2) 0], ...
                                                        scenario_struct.track_parameter.p_width_ds, ...
                                                        scenario_struct.scenario.headings(10,:), ...
                                                        scenario_struct.track_parameter.scale_factor);
    case "CreatedByDrivingScenarioDisgnerApp"

        [scenario, veh] = ds00_TestStrecke_v2();

        vehicle_struct = helperCreateReferencePath(scenario);

        scenario_struct.waypoints.inner = vehicle_struct.paths.waypoints{:,1};
        scenario_struct.waypoints.outer = vehicle_struct.paths.waypoints{:,end};
        scenario_struct.headings_deg.inner=vehicle_struct.paths.angles_deg{:,1}(:,3);
        scenario_struct.headings_deg.outer=vehicle_struct.paths.angles_deg{:,end}(:,3);


end

%% Create Road Segment Oval
switch count_Lanes
    case 1
        laneSpecification = lanespec(1, 'Width', scenario_struct.track_parameter.p_width_ds );
        road(scenario,scenario_struct.scenario.roadCenters,'Heading', scenario_struct.scenario.headings,'Lanes', laneSpecification, 'Name', 'Oval');
        % Creating waypoints inner and outer path
        scenario_struct = mbc_driving_scenario_center_point_creater(scenario_struct );
        scenario_struct = mbc_driving_scenario_center_point_creater(scenario_struct );
    case 2
        laneSpecification = lanespec(2, 'Width', scenario_struct.track_parameter.p_width_ds );
        road(scenario,scenario_struct.scenario.roadCenters,'Heading', scenario_struct.scenario.headings,'Lanes', laneSpecification, 'Name', 'Oval');
        % Creating waypoints inner and outer path
        [scenario_struct.waypoints.inner, ~ , scenario_struct.headings_deg.inner,scenario_struct.headings_rad.inner]= mbc_driving_scenario_center_point_creator_waypoins(scenario_struct.track_parameter.p_width,...
                                                                                                            scenario_struct.track_parameter.scale_factor, ...
                                                                                                            (0.8/scale_multiply), ...
                                                                                                            scenario_struct.track_parameter.route, ...
                                                                                                            "innen");
        [scenario_struct.waypoints.outer, ~ , scenario_struct.headings_deg.outer,scenario_struct.headings_rad.outer] = mbc_driving_scenario_center_point_creator_waypoins(scenario_struct.track_parameter.p_width,...
                                                                                                            scenario_struct.track_parameter.scale_factor, ...
                                                                                                            (0.8/scale_multiply), ...
                                                                                                            scenario_struct.track_parameter.route, ...
                                                                                                            "außen");
end


%% conversion driving_scenario to occupancy map
occupancy_map = mbc_driving_scenario_create_occupancy_map(scenario);






