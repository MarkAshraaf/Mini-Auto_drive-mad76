function sarr = mbc_spline_get_pylons_egoframe(breakslen, splinepoints, cs, pylonslen, s, psi)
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
%       center line)
%   pylonslen number of pylons in the future
%
% MODBAS CAR mbc
% Copyright (c) 2026, Frank Traenkle

sarr = mbc_spline_get_pylons(breakslen, splinepoints, cs, pylonslen);
cpsi = cos(psi);
spsi = sin(psi);
Rci = [ cpsi , spsi ; -spsi , cpsi ];
sarr = Rci * (sarr - s);
end