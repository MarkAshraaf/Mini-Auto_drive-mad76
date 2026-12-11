function [scenario] = mbc_driving_scenario_create_junction (scenario,road_center,road_width,psi,scale_factor)

%% 
% [scenario] = mbc_driving_scenario_create_junction (scenario,road_center,road_width,curent_angel,Scale_Faktor)
%
% scenario               --  
% scale_factor           --  set scale of track
% road_center            --  set road center where junction should start
%                            [s1,s2 , s3]
% road_width             --  
% current_angel          --  current angel

%% Pameter definition

r =0.4*scale_factor; 
parkLength = 0.38 * scale_factor; 
FaktorparkWith = 0.15*scale_factor;
xe = deg2rad(75) * parkLength; % path length
vehicle_length = 6 ;% [m]

%% Add Y-Junction as GroupObject and return scenario

rg = driving.scenario.RoadGroup('Name','Parkingslot-Junction');

% Add the first Junction segment

s1_straight_start   = road_center(1)-FaktorparkWith*1.1*sign(sin(psi+1));
s1_straight_end     = road_center(1)+FaktorparkWith*sign(sin(psi+1))*0.4;

headings = [ psi;
             psi];

s1_Parkingslot_start = s1_straight_start+sign(xe) * r * cos(deg2rad(headings(end)) + deg2rad(45));
s2_Parkingslot_start = road_center(2)+sign(xe) * r * sin(deg2rad(headings(end)) + deg2rad(45));
roadCenterParkSlot = [ s1_straight_start  road_center(2) 0;
                       s1_Parkingslot_start   s2_Parkingslot_start 0];

headings=[psi;psi+75];
road(rg,roadCenterParkSlot,road_width,'Name','JunctionParkingslot','Heading', headings);

%% Add the second road segment 

road_center = [ s1_straight_start   road_center(2)      0;
                s1_straight_end     road_center(2)      0];

headings    = [ psi;
               psi];

road(rg,road_center,road_width,'Name','JunctionStraight','Heading', headings);


%% Add Parkingplace like Mini-Auto-Drive to scenario
road_center = [ s1_Parkingslot_start,...
                s2_Parkingslot_start,...
                0;...

                s1_Parkingslot_start+(parkLength-vehicle_length)*cos(deg2rad(psi+75)),...
                s2_Parkingslot_start+(parkLength-vehicle_length)*sin(deg2rad(psi+75)),...
                0;...

                s1_Parkingslot_start+parkLength*cos(deg2rad(psi+75)),...
                s2_Parkingslot_start+parkLength*sin(deg2rad(psi+75)),...
                0];

headings = [    psi+75;
                psi+75;
                psi+75];

road(rg,road_center,road_width,'Name','Parkingslot','Heading', headings);

%% Merge GroupObject with scenario 

roadGroup(scenario,rg);
end