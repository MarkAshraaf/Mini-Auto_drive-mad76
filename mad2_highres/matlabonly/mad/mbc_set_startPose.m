function startPose = mbc_set_startPose()
%UNTITLED3 Summary of this function goes here
% %   Detailed explanation goes here
% ManeuverSwitch = evalin('base', 'out.ManeuverSwitch.Data');
% VehicleRouteSwitch = evalin('base', 'out.vehicleRouteSwitch');
% scenario_struct = evalin('base', 'scenario_struct');
% 
% if ManeuverSwitch == 1
%     if VehicleRouteSwitch == 1
%         startPose = [scenario_struct.waypoints.inner(1,1),...
%                      scenario_struct.waypoints.inner(1,2),...
%                      scenario_struct.headings_deg.inner(1)];
%     else
%         startPose = [scenario_struct.waypoints.outer(1,1),...
%                      scenario_struct.waypoints.outer(1,2),...
%                      scenario_struct.headings_deg.outer(1)];
%     end
% else
%     startPose = routePlan.StartPose(1, :);
% 
% 
% end
routePlan = evalin('base', 'routePlan');
startPose = routePlan.StartPose(1, :);

end