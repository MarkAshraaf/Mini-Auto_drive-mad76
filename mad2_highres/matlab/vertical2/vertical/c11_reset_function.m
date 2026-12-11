function in = c11_reset_function(in, stage, trackId)
% in = c11_reset_function(in, stage, trackId)
% reset simulink environment
%   stage - 1: place ego car randomly near centerline
%         - 2: place ego car randomly near centerline AND
%              place opponent car randomly on track 
%   trackId - 0: random track
%           - 1-6: given track
%

P_tracks = evalin('base', 'P_tracks');
tracks = evalin('base', 'tracks');
P_car_display = evalin('base', 'P_car_display');
if trackId == 0
    trackId = randi(numel(P_tracks));
end
P_track = P_tracks(trackId);
if P_car_display
    mbc_track_display(tracks(trackId).track, 0.1, [ 0 tracks(trackId).a1 0 tracks(trackId).a2 ]);
    mbc_car_display(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, true); % reset car0
    mbc_car_display(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, true); % reset car1
end
len = P_track.center.points(1, P_track.center.breakslen);
reverse = randi(2)-1;
x1 = rand() * len;
[ s1, sd1, sdd1 ] = mbc_ppval(P_track.center.breakslen, P_track.center.points(1,:), P_track.center.coefs, x1);
s1 = s1 + rand(2,1) * 0.1;
psi1 = atan2(sd1(2), sd1(1)) + randn(1,1) * 2 * pi / 180 + reverse * pi;

if stage == 2
    % Stage 2: standing foreign vehicle
    P_grid_safetymargin = evalin('base', 'P_grid_safetymargin');
    P_p_c_2 = evalin('base', 'P_p_c_2');
    x2 = x1 + len * (0.25 + 0.5 * rand());
    [ s2, sd2, sdd2 ] = mbc_ppval(P_track.center.breakslen, P_track.center.points(1,:), P_track.center.coefs, x2);
    psi2 = atan2(sd2(2), sd2(1)) + reverse * pi;
    % displacement orthogonal to centerline
    while true
        r = 2*rand(1,1) - 1;
        if r < -0.7 || r > 0.7 % ensure distance to centerline
            break;
        end
    end
    ds = r * (tracks(trackId).width - P_p_c_2)/2;
    % ds = (2*rand(1,1) - 1) * (tracks(trackId).width - P_grid_safetymargin - P_p_c_2)/2;
    s2(1) = s2(1) - sin(psi2) * ds;
    s2(2) = s2(2) + cos(psi2) * ds;
    in = setVariable(in, 'P_p_xvec1', double([0; s2(1) ; s2(2) ; psi2; 0 ; 0 ; 0]));
    in = setVariable(in, 'P_enable_enemy', boolean(1));
end

% in = setVariable(in, 'track', tracks(trackId).track);
in = setVariable(in, 'P_track', P_track);
in = setVariable(in, 'P_reverse', boolean(reverse));
in = setVariable(in, 'P_p_xvec0', double([rand(1,1) * 1.8 ; s1(1) ; s1(2) ; psi1; 0 ; 0 ; 0]));

end
