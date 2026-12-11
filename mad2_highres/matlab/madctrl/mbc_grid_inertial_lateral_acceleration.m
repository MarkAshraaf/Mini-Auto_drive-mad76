%%
function [maxspeed , steeringpossible]=mbc_grid_inertial_lateral_acceleration(maxg, P_p_delta_max, track, safety, P_p_frontaxle_1, P_p_m, P_p_l)
 
 
 % maxspeed in [m/s]
 % P_p_delta_max: steeringangle in [rad]
 
csv = 54000;

csh = 59000;

counter=1;

accuracy = track.optim.points(1 , end) / (safety / 2);

for i = 0 : (track.optim.points(1 , end) / accuracy) : track.optim.points(1 , end)
    
    maxspeed(counter,2)=i;
    
    steeringpossible(counter,2)=i;
    
    point = ppval(track.optim.ppdd , i);
    
    radius = 1 / sqrt(point(1)^2 + point(2)^2);
    
    speed = sqrt((maxg / 9.81) * radius);
    
    maxspeed(counter,1)=speed;
    
    steeringangle = (P_p_l / radius) + (P_p_m * (speed^2) * P_p_frontaxle_1) / (radius * P_p_l * csv) - (P_p_l * (speed^2) * P_p_frontaxle_1) / (radius * P_p_l * csh);
    
    if steeringangle > P_p_delta_max
        
        steering = 0;
        
    else
    
        steering = 1;
    end

    steeringpossible(counter,1)= steering;
    
    counter = counter+1;
    
 %% Ausgabe der maximalen Geschwindigkeit in Vektor mit 

end
end