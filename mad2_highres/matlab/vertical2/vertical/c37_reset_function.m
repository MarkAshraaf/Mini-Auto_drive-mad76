function in = c37_reset_function(in)
P_track = evalin('base', 'P_track');
P_car_display = evalin('base', 'P_car_display');
if P_car_display
    track = evalin('base', 'track');
    if track.type == 24
        mbc_track_display(track, 0.1);
    else
        mbc_trackpi_display(track);
    end
    mbc_car_display(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, true); % reset car0    
end
len = P_track.center.points(1, P_track.center.breakslen);
x1 = rand() * len;
[ s1, sd1, sdd1 ] = mbc_ppval(P_track.center.breakslen, P_track.center.points(1,:), P_track.center.coefs, x1);
psi1 = atan2(sd1(2), sd1(1));
offset = (2 * rand() - 1) * 0.05;
s1 = s1 + offset * [ -sin(psi1) ; cos(psi1) ];

in = setVariable(in, 'P_p_xvec0', double([0.0; s1(1) ; s1(2) ; psi1; 0 ; 0 ; 0]));
in = setVariable(in, 'P_c_vref', 0.05);
end
