function scenario_struct = mbc_driving_scenario_center_point_creator(scenario_struct)

%% 
% [waypoints,roadCenters,headings] = mbc_driving_scenario_center_point_creater(P_width,scale_factor,center_point_offset)
%
% P_width                --  track P_width [ m ] -- Scale 1:24
% scale_factor           --  set scale of track
% center_point_offset    --  Displacement of the center points 
%
% function return 
%
% waypoints             --  waypoint for vehicle 
% roadCenters           --  road centers necessary for track creation
% headings              --  angle to road centers


P_width=scenario_struct.track_parameter.p_width_ds;
scale_factor=scenario_struct.track_parameter.scale_factor;
center_point_offset=0;
route=scenario_struct.track_parameter.route;


%% Road Surface
a1total = 2.7; % total surface width [ m ]
a2total = 1.8; % total surface height [ m ]
a1boundary = 0.05; % margin [ m ]
a2boundary = 0.05; % margin [ m ]
a1 = a1total - 2 * a1boundary; % total surface width [ m ]
a2 = a2total - 2 * a2boundary; % total surface height [ m ]
width = 0.25 * a2; % track width [ m ]
clothoidA = 8; % clothoid parameter
cornerSize = 527.5e-3; % corner size



switch route
    case "CreateOval"
        %% Create Oval 
        track = mbc_track_create(a1boundary + width, a2boundary + 0.5 * width, 0,width);
        track = mbc_straight_create(track, a1 - 2 * width, width);
        track = mbc_circle_create(track, 0.5 * width, 0.5 * pi, width);
        track = mbc_straight_create(track, a2 - 2 * width, width);
        track = mbc_circle_create(track, 0.5 * width, 0.5 * pi, width);
        track = mbc_straight_create(track, a1 - 2 * width, width);
        track = mbc_circle_create(track, 0.5 * width, 0.5 * pi, width);
        track = mbc_straight_create(track, a2 - 2 * width, width);
        track = mbc_circle_create(track, 0.5 * width, 0.5 * pi, width);

    case "CreateRaceTrack"
        %% Create Race Track
        track = mbc_track_create(a1boundary + width, a2boundary + 0.5 * width, 0);
        track = mbc_straight_create(track, a1 - 2 * width, width);
        track = mbc_circle_create(track, 0.5 * width, pi, width);
        track = mbc_straight_create(track, a1 - 3 * width, width);
        track = mbc_circle_create(track, 0.5 * width, -pi, width);
        track = mbc_straight_create(track, a1 - 3 * width, width);
        track = mbc_circle_create(track, 0.5 * width, pi, width);
        track = mbc_straight_create(track, a1 - 2 * width, width);
        track = mbc_circle_create(track, 0.5 * width, 0.5 * pi, width);
        track = mbc_straight_create(track, a2 - 2 * width, width);
        track = mbc_circle_create(track, 0.5 * width, 0.5 * pi, width);
    case "CreateBugaTrack"
        %% Create Buga Track
        track = mbc_track_create(a1boundary + 0.5 * P_width /2*center_point_offset   , 0.5 * a2total, -pi/2);
        % first vertical segment
        track = mbc_straight_create(track, 0.5 * a2 - cornerSize - 0.5 * P_width/2*center_point_offset, P_width);
        % corner
        track = create_corner_curve(track, P_width, clothoidA);
        % horizontal segment
        track = mbc_straight_create(track, (a1) - 2 * cornerSize - P_width*center_point_offset, P_width);
        % corner
        track = create_corner_curve(track, P_width, clothoidA);
        % vertical segment
        track = mbc_straight_create(track, a2 - 2 * cornerSize - P_width*center_point_offset, P_width);
        % corner
        track = create_corner_curve(track, P_width, clothoidA);
        % horizontal segment
        track = mbc_straight_create(track, (a1) - 2 * cornerSize - P_width*center_point_offset, P_width);
        % corner
        track = create_corner_curve(track, P_width, clothoidA);
        % last vertical segment
        track = mbc_straight_create(track, 0.5 * a2 - cornerSize - 0.5 * P_width*center_point_offset, P_width);

    case "CreateLaborTrack"
        %% using mbc function to create road centers and angles

        track = mbc_track_create(0.15+P_width/2*center_point_offset, 0.9, -pi/2);
        track = mbc_straight_create(track, 0.5-P_width/2*center_point_offset, P_width);
        
        track = mbc_clothoid_create(track, 8, pi/4, P_width, 0);
        track = mbc_clothoid_create(track, 8, pi/4, P_width, 1);
        
        track = mbc_straight_create(track, 0.8-P_width*center_point_offset, P_width);
        
        track = mbc_clothoid_create(track, 8, pi/4, P_width, 0);
        track = mbc_clothoid_create(track, 8, pi/4, P_width, 1);
        
        track = mbc_straight_create(track, 0.5-P_width*center_point_offset, P_width);
        
        track = mbc_clothoid_create(track, 8, pi/4, P_width, 0);
        track = mbc_clothoid_create(track, 8, pi/4, P_width, 1);
        
        track = mbc_straight_create(track, 0.8-P_width*center_point_offset, P_width);
        
        track = mbc_clothoid_create(track, 8, pi/4, P_width, 0);
        track = mbc_clothoid_create(track, 8, pi/4, P_width, 1);

end


%% auxiliary function to create clothoid-based corner curve
function track = create_corner_curve(track, width, a)
    track = mbc_clothoid_create(track, a, pi / 4, width, 0);
    track = mbc_clothoid_create(track, a, pi / 4, width, 1);
end

%% conversion of track.poins to roadCenters
roadCenters = [transpose(1:size(track.points,2)) transpose(1:size(track.points,2)) transpose(1:size(track.points,2)) ];
headings = [transpose(1:size(track.points,2))]; 

for x=1:size(track.points,2)
    roadCenters (x,:) = [track.points{x}.s1 track.points{x}.s2 0] * scale_factor;
    deg_temp = rad2deg(track.points{x}.psi);
    if deg_temp<0
        headings (x) = 360-abs(deg_temp);
    else
        headings (x) = (deg_temp);
    end
end

%% creating 9 roands from roadCenters
scenario_struct.scenario.roadCenters = roadCenters;
scenario_struct.scenario.headings = headings;

end