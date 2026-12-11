function [wkappa, x, ref, ey, ws1, ws2, wpsi]  = mbc_spline_get_reference_time( s1, s2, ...
    Tt, v_pred, t_pred, v, wx, points, ppbreaks, ppcoefs, ppdcoefs, ppddcoefs)
%#codegen
% [wkappa, ex, ey, epsi]  = mbc_spline_get_reference(s1, s2, psi, t, ...
%       vr, ppsize, ppbreaks, ppcoefs, ppdcoefs, ppddcoefs)
%       calculates the errors and the desired curvature.
%
% Inputs:
%   s1 - current car position: x-coordinate [m]
%   s2 - current car position: y-coordinate [m]
%   Tt - dead time [s]
%   v_pred - reference vehicle speed vector [m/s]
%   t_pred - time stamps for each element in v_pred [s]
%   wx - current reference arc length [m]
%   points - interpolation points on spline. 3 x n matrix
%            points(1,:) is the discrete arc length
%            points(2,:) are the x-coordinates (s1)
%            points(3,:) are the y-coordinates (s2)
%   ppbreaks - spline breaks common to ppcoefs, ppdcoefs, ppddcoefs.
%   ppcoefs - piecewise polynomial coefficients of path
%   ppdcoefs - piecewise polynomial coefficients of its first derivative
%              (tangential vector)
%   ppddcoefs - piecewise polynomial coefficients of its second derivative
%               (normal vector)
%
% Outputs:
%   wkappa - desired curvature [1/m]
%   x - current arc length of vehicle position [m]
%   ref - reference matrix for x and ey. 20 x 2 matrix
%   ey - y-error [m]
%   ws1 - reference signal for x-position [m]
%   ws2 - reference signal for y-position [m]
%   wpsi - reference signal for orientation angle [rad]
%
% See also mbc_ppval, mbc_binsearch, mbc_spline_get_nearest.
%
% MODBAS CAR mbc
% Copyright (c) 2020 Frank Traenkle
% http://www.modbas.de
%
% This file is part of Mini-Auto-Drive.
%
% Mini-Auto-Drive is free software: you can redistribute it and/or modify
% it under the terms of the GNU General Public License as published by
% the Free Software Foundation, either version 3 of the License, or
% (at your option) any later version.
%
% Mini-Auto-Drive is distributed in the hope that it will be useful,
% but WITHOUT ANY WARRANTY; without even the implied warranty of
% MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
% GNU General Public License for more details.
%
% You should have received a copy of the GNU General Public License
% along with Mini-Auto-Drive.  If not, see <http://www.gnu.org/licenses/>.

%% Calculate ex, ey and epsi between current and reference vehicle position
wx_ref = wx;

if(wx>ppbreaks(end))
    nx = floor(wx/ppbreaks(end));
    wx_ref = wx - nx*ppbreaks(end);
end
pidx = mbc_binsearch(ppbreaks, wx_ref);
wsv = mbc_ppval(ppbreaks, ppcoefs, wx_ref, pidx);
ws1 = wsv(1);
ws2 = wsv(2);
wsdv = mbc_ppval(ppbreaks, ppdcoefs, wx_ref, pidx);
wpsi = atan2(wsdv(2), wsdv(1));
wsddv = mbc_ppval(ppbreaks, ppddcoefs, wx_ref, pidx);
wkappa_act = sqrt(wsddv(1) * wsddv(1) + wsddv(2) * wsddv(2));
wkappasign = wsdv(1) * wsddv(2) - wsddv(1) * wsdv(2);
if wkappasign < 0
    wkappa_act = -wkappa_act;
end

%% Calculate kappa with dead time
wx_Tt = wx + (v_pred(1)*Tt);
if(wx_Tt>ppbreaks(end))
    nx = floor(wx_Tt/ppbreaks(end));
    wx_Tt = wx_Tt - nx*ppbreaks(end);
end
pidx = mbc_binsearch(ppbreaks, wx_Tt);
wsdv = mbc_ppval(ppbreaks, ppdcoefs, wx_Tt, pidx);
wsddv = mbc_ppval(ppbreaks, ppddcoefs, wx_Tt, pidx);
wkappa_Tt = sqrt(wsddv(1) * wsddv(1) + wsddv(2) * wsddv(2));
wkappasign = wsdv(1) * wsddv(2) - wsddv(1) * wsdv(2);
if wkappasign < 0
    wkappa_Tt = -wkappa_Tt;
end

%% Compare curvature
% if abs(wkappa_Tt) > abs(wkappa_act)
%     wkappa = wkappa_Tt;
% else
%     wkappa = wkappa_act;
% end
wkappa = wkappa_Tt;

%% Output position
x = mbc_spline_get_nearest(points, [s1; s2]);

ref = zeros(20,2);
ref(1,1) = wx;

for i = 1:19
    if v >= 0
        [~, idx] = min(abs(t_pred-(i*0.02)));
        ref(i+1,1) = ref(i,1) + v_pred(idx)*0.02;
    else
        ref(i+1,1) = ref(i,1) + v*0.02;
    end
end

se = [s1-ws1; s2-ws2];
ey = [-sin(wpsi) cos(wpsi)]*se;


end
