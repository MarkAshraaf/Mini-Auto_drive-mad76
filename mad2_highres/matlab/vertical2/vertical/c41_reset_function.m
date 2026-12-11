function in = c41_reset_function(in)
P_track = evalin('base', 'P_track');
P_car_cnt = evalin('base', 'P_car_cnt');
P_car_display = evalin('base', 'P_car_display');
P_c_train_continue = evalin('base', 'P_c_train_continue');
P_c_moverand_maxlaneid = evalin('base', 'P_c_moverand_maxlaneid');
P_c_c_1 = evalin('base', 'P_c_c_1');
P_c_c_2 = evalin('base', 'P_c_c_2');
P_c_rear_1 = evalin('base', 'P_c_rear_1');
if P_car_display
    try
        videowriter = evalin('base', 'videowriter');        
        h = figure(1);
        frame = getframe(h);
        writeVideo(videowriter, frame);
    catch
    end
    track = evalin('base', 'track');
    if track.type == 24
        mbc_track_display(track, 0.1);
    else
        mbc_trackpi_display(track);
    end
    for i=1:P_car_cnt
        mbc_car_display(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, i-1, true); % reset car
    end
end
len = P_track.center.points(1, P_track.center.breakslen);
x0 = 0;
xvec0 = [ 0; 0; 0];
for i=0:(P_car_cnt-1)
    if i == 0 % ego car
        x0 = rand() * len;
        [ s, sd, ~ ] = mbc_ppval(P_track.center.breakslen, P_track.center.points(1,:), P_track.center.coefs, x0);
        s = s + (2 * rand(2,1) - 1) * 0.065;
        psi = atan2(sd(2), sd(1)) + 5 * rand * pi / 180;
        xvec0 = [ s ; psi ];
        v0 = 0.5 * rand;
        vref = 0;
    else
        for j=1:40 % randomize for no initial crash
            distToEgoCar = 100e-3; % [ m ]
            if i == 1 % car 1 is closer to ego car
                x = mod(x0 + rand() * 200e-3 + distToEgoCar, len);        
            else
                x = mod(x0 + rand() * (len - 2 * distToEgoCar) + distToEgoCar, len);        
            end
            [ s, sd, ~ ] = mbc_ppval(P_track.center.breakslen, P_track.center.points(1,:), P_track.center.coefs, x);
            s = s + (2 * rand(2,1) - 1) * 0.065;
            if i ==1 && rand < 0.1 % every 10th time set car to standstill with arbitrary yaw angle
                psi = (2 * rand - 1) * pi;
                v0 = 0;
                % if rand < 0.5 % every 2nd time car keeps in standstill
                %     vref = 0;
                % else
                %     vref = 0.1 * rand; % trend to lower speeds
                % end
                vref = 0;
            else    
                psi = atan2(sd(2), sd(1)) + 5 * rand * pi / 180;
                v0 = 0.5 * rand;
                prob = rand;
                if prob < 0.5 % speed range of car0
                    vref = 0.2 + 0.07 * rand;
                elseif prob < 0.8 % trend to higher speeds
                    vref = 0.27 + 0.15 * rand;
                else % complete speed range
                    vref = 0.05 + 0.5 * rand;
                end
            end
            if ~mbc_car_crash([ s ; psi], xvec0, P_c_c_1, P_c_c_2, P_c_rear_1)
                break;
            end
        end
    end
    in = setVariable(in, [ 'P_p_xvec' num2str(i) ], double([v0; s(1) ; s(2) ; psi; 0 ; 0 ; 0]));
    in = setVariable(in, [ 'P_c_vref' num2str(i) ], single(vref));
    in = setVariable(in, [ 'P_c_laneid' num2str(i) ], uint8(randi(P_c_moverand_maxlaneid)));
end
% if rand < 0.1
%     % in 10% of the case remove all opponents, so that training does not forget
%     % the idealline
%     in = setVariable(in, 'P_c_locate_problist', single([1;0;0;0]));
% end    
end

