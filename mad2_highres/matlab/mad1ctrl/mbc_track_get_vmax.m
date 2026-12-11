function [v_act, v_pred, time] = mbc_track_get_vmax(points, ppbreaks, ppcoefs, ...
    ppddcoefs, path_dx, axMin, axMax, ayMax, vMax, v, s1, s2, stop, stop_pos)
%#codegen
%[v_act, v_pred, time] = mbc_track_get_vmax(ppbreaks, ppcoefs, ...
%                       ppddcoefs, path_dx, axMin, axMax, ayMax, vMax, ...
%                       v, x, stop, stop_pos) calculates the reference 
%                       signal for maximum speed profile.
%
% Inputs:
%   ppbreaks - spline breaks common to ppcoefs, ppdcoefs, ppddcoefs.
%   ppcoefs - piecewise polynomial coefficients of path
%   ppddcoefs - piecewise polynomial coefficients of its second derivative
%               (normal vector)
%   path_dx - step size of the arc length
%   axMin - constant vehicle deceleration (negative) [m/s²]
%   axMax - constant vehicle acceleration (positive) [m/s²]
%   ayMax - maximum lateral acceleration [m/s²]
%   vMax - upper limit of vehicle speed [m/s]
%   v - current vehicle speed [m/s]
%   s1 - x-coordinate of current car position [m]
%   s1 - y-coordinate of current car position [m]
%   stop - true if vehicle shoud stop, false if not
%   stop_pos - position in arc length where the vehicle should stop [m]
%
% Outputs:
%   v_act - current value for vehicle reference speed [m/s]
%   v_pred - vector with 1 x (lookahead/path_dx+1) elements [m/s] for the
%           calculated speed depending on location wx with step size 
%           between every element of path_dx.
%   time - vector of same length than v_pred with depending time stamp to
%          every element of v_pred.
%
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

  
    lookahead = 2;
    kappaGrenz = 0.2;
    
    vmax_ref = zeros(1,lookahead/path_dx+1);
    time = zeros(1,lookahead/path_dx+1);
    wkappa = zeros(1,lookahead/path_dx+1);
    
    x = mbc_spline_get_nearest(points, [s1; s2]);

    % calculate vmax reference with kappa
    for cnt = 1:lookahead/path_dx+1
        wx_vref = x + (cnt-1)*path_dx;
        [~, widx] = mbc_ppval(ppbreaks, ppcoefs, wx_vref);
        wsddv = mbc_ppval(ppbreaks, ppddcoefs, wx_vref, widx);
        wkappa(cnt) = abs(sqrt(wsddv(1) * wsddv(1) + wsddv(2) * wsddv(2)));
        
        if wkappa(cnt) < kappaGrenz
            vmax_ref(cnt) = vMax;
        else
            vmax_ref(cnt) = sqrt(ayMax/wkappa(cnt));
            if vmax_ref(cnt) > vMax
                vmax_ref(cnt) = vMax;
            end
        end
        
        if stop
            if x < stop_pos || x < stop_pos + 0.2
                if wx_vref >= stop_pos
                    vmax_ref(cnt) = 0;
                end
            end
        end
            
    end

    

    % calculate vmax reference according to maximum deceleration
    for i = 2:length(vmax_ref)
        j = i;
        while vmax_ref(j) < vmax_ref(j-1)
            vprev = sqrt((vmax_ref(j)*vmax_ref(j)) + 2*(-path_dx)*axMin);
            if vprev < vmax_ref(j-1)
                vmax_ref(j-1) = vprev;
            end
            
            if j < 3
                break
            else
                j = j - 1;
            end
        end
        
    end
    
    % calculate vmax reference according to maximum acceleration
    
    if v < vmax_ref(1)
        vprev = sqrt(2*axMax*path_dx + v^2);
        if vprev < vmax_ref(1)
            vmax_ref(1) = vprev;
        end
    end
    
    for i = 2:length(vmax_ref)
        if vmax_ref(i-1) < vmax_ref(i)
            vprev = sqrt(2*axMax*path_dx + vmax_ref(i-1)^2);
            if vprev < vmax_ref(i)
                vmax_ref(i) = vprev;
            end
        end
    end
    
    % calculate time dependent speed profile
    time(1) = 0;
    for i = 2:length(vmax_ref)
        v_mean = (vmax_ref(i-1) + vmax_ref(i))/2;
        dt = path_dx/v_mean;
        time(i) = time(i-1) + dt;
    end
       
    % get first
    v_act = vmax_ref(1);
    v_pred = vmax_ref;
    
end