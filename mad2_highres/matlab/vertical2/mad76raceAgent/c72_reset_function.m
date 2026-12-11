function in = c72_reset_function(in, stage)
% in = c71_reset_function(in, stage)
% reset simulink environment
%   stage - 1: place ego car randomly near centerline
%         - 2: place ego car randomly near centerline AND
%              place 1 standing foreign car randomly on track 
%         - 3: place ego car randomly near centerline AND
%              place 1-3 standing foreign cars randomly on track 
%         - 4: place ego car randomly near centerline AND
%              place 1 foreign car randomly on track AND
%              let the foreign car follow a random lane
%         - 5: place ego car randomly near centerline AND
%              place 1-3 foreign cars randomly on track AND
%              let the foreign cars follow a lane
%

P_track = evalin('base', 'P_track');
track = evalin('base', 'track');
P_car_display = evalin('base', 'P_car_display');
% if trackId == 0
%     trackId = randi(numel(P_tracks));
% end
% P_track = P_tracks(trackId);
if P_car_display
    mbc_trackpi_display(track);
    mbc_car_display(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, true); % reset car0
    mbc_car_display(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, true); % reset car1
    mbc_car_display(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, true); % reset car2
    mbc_car_display(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, true); % reset car3
end
% Stage 1: no foreign vehicles
len = P_track.center.points(1, P_track.center.breakslen);
% if stage < 4
%     reverse = randi(2)-1;
% else 
%     reverse = 0;
% end
reverse = 0;
% Car0 (Ego-Car)
x0 = rand() * len;
[ s0, sd0, ~ ] = mbc_ppval(P_track.center.breakslen, P_track.center.points(1,:), P_track.center.coefs, x0);
% s0 = s0 + rand(2,1) * 0.04;
psi0 = atan2(sd0(2), sd0(1)) + randn(1,1) * 2 * pi / 180 + reverse * pi;
in = setVariable(in, 'P_p_xvec0', double([rand() * 0.3 ; s0(1) ; s0(2) ; psi0; 0 ; 0 ; 0]));
if stage >= 2
    % Stage 2: one standing foreign vehicle
    P_width = evalin('base', 'P_width');
    P_p_c_2 = evalin('base', 'P_p_c_2');
    % Car1
    x1 = x0 + len * (0.2 + 0.2 * rand());
    [ s1, sd1, ~ ] = mbc_ppval(P_track.center.breakslen, P_track.center.points(1,:), P_track.center.coefs, x1);
    psi1 = atan2(sd1(2), sd1(1)) + reverse * pi;
    ds1 = (randi(2)-1.5) * (1+rand()) * (P_width/2 - 2 * P_p_c_2);
    s1(1) = s1(1) - sin(psi1) * ds1;
    s1(2) = s1(2) + cos(psi1) * ds1;
    in = setVariable(in, 'P_p_xvec1', double([0; s1(1) ; s1(2) ; psi1; 0 ; 0 ; 0]));
    p = rand();
    if stage == 3 || stage == 5
        % Stage 3 and 5: add more vehicles
        %   20% probability for one foreign vehicle
        %   30% probability for two foreign vehicles
        %   50% probability for three foreign vehicles
        % Car2
        if p > 0.4
            x2 = x0 + len * (0.45 + 0.2 * rand());
            [ s2, sd2, ~ ] = mbc_ppval(P_track.center.breakslen, P_track.center.points(1,:), P_track.center.coefs, x2);
            psi2 = atan2(sd2(2), sd2(1)) + reverse * pi;
            ds2 = (randi(2)-1.5) * (1+rand()) * (P_width/2 - 2 * P_p_c_2);
            s2(1) = s2(1) - sin(psi2) * ds2;
            s2(2) = s2(2) + cos(psi2) * ds2;
            in = setVariable(in, 'P_p_xvec2', double([0; s2(1) ; s2(2) ; psi2; 0 ; 0 ; 0]));
        end
        % Car3
        if p > 0.8
            x3 = x0 + len * (0.7 + 0.2 * rand());
            [ s3, sd3, ~ ] = mbc_ppval(P_track.center.breakslen, P_track.center.points(1,:), P_track.center.coefs, x3);
            psi3 = atan2(sd3(2), sd3(1)) + reverse * pi;
            ds3 = (randi(2)-1.5) * (1+rand()) * (P_width/2 - 2 * P_p_c_2);
            s3(1) = s3(1) - sin(psi3) * ds3;
            s3(2) = s3(2) + cos(psi3) * ds3;
            in = setVariable(in, 'P_p_xvec3', double([0; s3(1) ; s3(2) ; psi3; 0 ; 0 ; 0]));
        end
    end
    if stage >= 4
        % Stage 4: let Car1 follow a lane
        v_car1 = rand() * 0.4 + 0.1;
        if rand() > 0.8
            v_car1 = 0;
        end
        in = setVariable(in, 'P_v_car1', v_car1);
        in = setVariable(in, 'P_lane_car1', randi(5)-1);
    end
    if stage == 5
        % Stage 5: let three cars follow a seperate lane each
        v_car2 = rand() * 0.4 + 0.1;
        v_car3 = rand() * 0.4 + 0.1;
        if v_car1 == 0 || p <= 0.4
            v_car2 = 0;
        end
        if v_car1 == 0 || p <= 0.8
            v_car3 = 0;
        end
        % Car1
        in = setVariable(in, 'P_lane_car1', randi(5)-1);
        % Car2
        in = setVariable(in, 'P_v_car2', v_car2);
        in = setVariable(in, 'P_lane_car2', randi(5)-1);
        % Car 3
        in = setVariable(in, 'P_v_car3', v_car3);
        in = setVariable(in, 'P_lane_car3', randi(5)-1);
    end
    in = setVariable(in, 'P_enable_enemy', boolean(1));
end
in = setVariable(in, 'P_reverse', boolean(reverse));

end
