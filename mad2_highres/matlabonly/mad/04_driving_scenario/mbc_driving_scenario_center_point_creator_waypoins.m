function [waypoints,roadCenters,headings,rad] = mbc_driving_scenario_center_point_creator_waypoins(P_width,scale_factor,center_point_offset,route,path)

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


%P_width = width;

if nargin == 5
    if path == "innen"
        tempW = (-width/2);
    elseif path == "außen"
        tempW = (width/2);
    else
        tempW=0;
    end
else
    tempW=0;
end



switch route
    case "CreateOval"
        %% Create Oval 
        track = mbc_track_create(a1boundary + width, a2boundary + 0.5 * width, 0,width,path, route);
        track = mbc_straight_create(track, a1 - 2 * width, width,path);
        track = mbc_circle_create(track, 0.5 * width, 0.5 * pi, width);
        track = mbc_straight_create(track, a2 - 2 * width, width,path);
        track = mbc_circle_create(track, 0.5 * width, 0.5 * pi, width);
        track = mbc_straight_create(track, a1 - 2 * width+tempW, width,path);
        track = mbc_circle_create(track, 0.5 * width, 0.5 * pi, width);
        track = mbc_straight_create(track, a2 - 2 * width, width,path);
        track = mbc_circle_create(track, 0.5 * width, 0.5 * pi, width);

    case "CreateRaceTrack"
        %% Create Race Track
        track = mbc_track_create(a1boundary + width, a2boundary + 0.5 * width, 0,width,path, route);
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
%     case "CreateBugaTrack"
%         %% Create Buga Track
%         track = mbc_track_create(a1boundary + 0.5 * P_width /2*center_point_offset   , 0.5 * a2total, -pi/2,width,path);
%         % first vertical segment
%         track = mbc_straight_create(track, 0.5 * a2 - cornerSize - 0.5 * P_width/2*center_point_offset, P_width,path);
%         % corner
%         track = create_corner_curve(track, P_width, clothoidA);
%         % horizontal segment
%         track = mbc_straight_create(track, a1 - 2 * cornerSize - P_width*center_point_offset, P_width,path);
%         % corner
%         track = create_corner_curve(track, P_width, clothoidA);
%         % vertical segment
%         track = mbc_straight_create(track, a2 - 2 * cornerSize - P_width*center_point_offset, P_width,path);
%         % corner
%         track = create_corner_curve(track, P_width, clothoidA);
%         % horizontal segment
%         track = mbc_straight_create(track, a1 - 2 * cornerSize - P_width*center_point_offset, P_width,path);
%         % corner
%         track = create_corner_curve(track, P_width, clothoidA);
%         % last vertical segment
%         track = mbc_straight_create(track, 0.5 * a2 - cornerSize - 0.5 * P_width*center_point_offset, P_width,path);

    case "CreateBugaTrack"
        %% Create Buga Track
        track = mbc_track_create(a1boundary + 0.5 * P_width    , 0.5 * a2total, -pi/2, width, path, route);
        % first vertical segment
        if nargin == 5
            if path == "innen"
                track = mbc_straight_create(track, 0.5 * a2 - cornerSize - 0.5 * P_width, P_width, path);
            elseif path == "außen"
                track = mbc_straight_create(track, 0.5 * a2 - cornerSize - 0.5 * P_width, P_width/2, path);
            end
        end
        % corner
        track = create_corner_curve(track, P_width, clothoidA);
        % horizontal segment
        track = mbc_straight_create(track, (a1) - 2 * cornerSize - P_width, P_width,path);
        % corner
        track = create_corner_curve(track, P_width, clothoidA);
        % vertical segment
        track = mbc_straight_create(track, a2 - 2 * cornerSize - P_width, P_width,path);
        % corner
        track = create_corner_curve(track, P_width, clothoidA);
        % horizontal segment
        track = mbc_straight_create(track, (a1) - 2 * cornerSize - P_width, P_width,path);
        % corner
        track = create_corner_curve(track, P_width, clothoidA);
        % last vertical segment
        track = mbc_straight_create(track, 0.5 * a2 - cornerSize - 0.5 * P_width, P_width,path);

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
roadCenters = [transpose(1:size(track.points,2)) transpose(1:size(track.points,2)) transpose(1:size(track.points,2))];
headings = [transpose(1:size(track.points,2)-1)]; 
rad = [transpose(1:size(track.points,2)-1)]; 

for x=1:size(track.points,2)-1
    roadCenters (x,:) = [track.points{x}.s1 track.points{x}.s2 0] * scale_factor;
    deg_temp = rad2deg(track.points{x}.psi);
    if deg_temp<0
        headings (x) = 360-abs(deg_temp);
    else
        headings (x) = (deg_temp);
    end
    rad (x) = [(track.points{x}.psi)];
end

%% creating 9 roands from roadCenters
%a=0;
waypoints = [roadCenters(1:end-1,1:2) headings(1:end)];


%waypoints = roadCenters;
% while a<9
%     waypoints = [waypoints;roadCenters(1:end-1,1:2)];
%     a=a+1;
% end

end