function sarr = mbc_spline_get_pylons(breakslen, splinepoints, cs, pylonslen)
%#codegen
% sarr = mbc_spline_get_pylons(breakslen, splinepoints, s, pylonslen)
% returns an array of pylon positions in the future closest to s
%
%   breakslen - number of spline points
%   splinepoints - interpolation points on spline. 3 x n matrix.
%                  splinepoints(1,:) are the arc lengths.
%                  splinepoints(2,:) are the x-positions
%                  splinepoints(3,:) are the y-positions
%   cs - point vector with x position and y position (typically point on
%        center line)
%   pylonslen - number of pylons in the future
%
% MODBAS CAR mbc
% Copyright (c) 2026, Frank Traenkle

n = int32(breakslen);

%% Find the smallest distance
dmin = inf('single');
imin1 = int32(0);

d = zeros(1, breakslen, 'single');
for i = 1:n
    i0 = mod(i-1, n) + 1;
    d(i0) = (splinepoints(2, i0) - cs(1)) ^ 2 + (splinepoints(3, i0) - cs(2)) ^ 2;
    if d(i0) < dmin
        dmin = d(i0);
        imin1 = i0;
    end
end

%iarr = mod((imin1:(imin1+pylonslen-1)) - 1, (n-1)) + 1;
sarr = zeros(2, pylonslen, 'single');
for i = 1:pylonslen
    ipylon = mod(imin1 + i - 2, (n-1)) + 1;
    sarr(:, i) = splinepoints(2:3, ipylon);
end
end