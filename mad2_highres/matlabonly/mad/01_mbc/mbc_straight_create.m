function track = mbc_straight_create(track, xe, w,path)
% track = mbc_straight_create(track, xe, w) adds a straight line 
% as a new segment to track
% 
%   track - existing track created by mbc_track_create.
%           The return value track contains the original track plus
%           the new segment.
%   xe - arc length of straight line [ m ]
%   w - track width [ m ]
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

cnt = mbc_track_get_cnt(track);
p = track.points{cnt+1};

if nargin == 4

    p_psi_deg = rad2deg(p.psi);
    if p_psi_deg <0
        if p_psi_deg <-271
            psi_temp = p_psi_deg/2;
        elseif p_psi_deg <-181
            psi_temp =p_psi_deg + 2*90;
        elseif p_psi_deg <-91
            psi_temp =p_psi_deg + 90;
        else
            psi_temp = p_psi_deg;
        
        end
        psi_temp = abs(psi_temp );
    else
        if p_psi_deg >271
            psi_temp = p_psi_deg/2;
        elseif p_psi_deg >181
            psi_temp =p_psi_deg - 2*90;
        elseif p_psi_deg >91
            psi_temp =p_psi_deg - 90;
        else
            psi_temp = abs(p_psi_deg);
        
        end
    end
    if rad2deg(track.points{1}.psi) <0
        if path == "innen"
            if psi_temp == 0
                xeSx = xe + w/8;
                xeSy = xe;
            elseif psi_temp == 90
                xeSx = xe + w/8; % wieder auf 2 stellen
                xeSy = xe + w/8;
            end
        elseif path == "außen"
            if psi_temp == 0
                xeSx = xe + w*1.9;
                xeSy = xe;
            elseif psi_temp == 90
                xeSx = xe + w*1.9;
                xeSy = xe + w*1.9;
            end
        end
        
    else

        if path == "innen"
            if psi_temp == 0
                xeSx = xe - w/4;
                xeSy = xe;
            elseif psi_temp == 90
                xeSx = xe;
                xeSy = xe - w/2;
            end
        elseif path == "außen"
            if psi_temp == 0
                xeSx = xe + w/4;
                xeSy = xe;
            elseif psi_temp == 90
                xeSx = xe;
                xeSy = xe + w/2;
            end
        end
    end

else
    xeSx = xe;
    xeSy = xe;
end

track.points{cnt+2} = ...
    struct('s1', p.s1 + xeSx * cos(p.psi), ...
    's2', p.s2 + xeSy * sin(p.psi), ...
    'psi', p.psi, ...
    'x', p.x + xe);
track.tracks{cnt+1} = struct('type', 'straight', ...
    'xe', xe, 'w', w);
end