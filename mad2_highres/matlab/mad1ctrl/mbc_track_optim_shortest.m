function track = mbc_track_optim_shortest(track, carlength, carwidth)
% track = mbc_track_optim_shortest(track) gets shortest path
%   on track
%   track - the track
%   carlength - the car length [ m ]
%   carwidth - the car width [ m ]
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

x = track.right.points(1, :);
sr = track.right.points(2:3, :);
sl = track.left.points(2:3, :);
d = sl - sr; % vector from right to left border
w = sqrt(d(1,:).^2 + d(2,:).^2); % vector length (track width)
dn = d ./ [ w; w ]; % normalized vector from right to left border
n = length(d) - 1; % n+1 waypoints, algorithm is zero-based whereas
                   % MATLAB vectors are one-based

%% avoid ostacles
oidx = 1;
w1 = zeros(1, n+1);
w2 = w;
for xidx = 1:(n+1)
    if (oidx <= length(track.obstacles) && ...
            x(xidx) >= track.obstacles{oidx}.x - carlength * 0.5)
        if (x(xidx) <= track.obstacles{oidx}.x + track.obstacles{oidx}.l ...
                + carlength * 0.5)
            if (track.obstacles{oidx}.w1 < w(xidx) * 0.5)
                % obstacle is on the right side of the road
               % pass it on the right if obstacle
                if(track.obstacles{oidx}.w1 > carwidth && carwidth >(w(xidx)-(track.obstacles{oidx}.w1 + track.obstacles{oidx}.w))) %new
                    w2(xidx) = track.obstacles{oidx}.w1;
                else
                     % pass it on the left
                    w1(xidx) = track.obstacles{oidx}.w1 + track.obstacles{oidx}.w;
                end
            else
                % obstacle is on the left side of the road
                % pass it on the right
                w2(xidx) = track.obstacles{oidx}.w1;
            end
        else
            % We are after the obstable. look for the next one.
            oidx = oidx + 1;
        end
    end
end

sl = sr + [ w2 - carwidth * 0.5; w2 - carwidth * 0.5 ] .* dn;
sr = sr + [ w1 + carwidth * 0.5; w1 + carwidth * 0.5 ] .* dn;
d = sl - sr;
dr = sr(:,2:end) - sr(:,1:end-1);
%%
H = zeros(n+1, n+1);
H(1,1) = d(1,1)^2 + d(2,1)^2;
for k=1:n
    H(k+1,k+1) = 2 * (d(1,k+1)^2 + d(2,k+1)^2);
    H(k,k+1) = -d(1,k)*d(1,k+1)-d(2,k)*d(2,k+1);
    H(k+1,k) = H(k,k+1);
end
H(n+1,n+1) = (d(1,n+1)^2 + d(2,n+1)^2); % override last element
H = 2 * H; % parameter modified for quadprog

f = zeros(n+1, 1);
f(1) = 2 * (-dr(1,1)*d(1,1) - dr(2,1)*d(2,1));
for k=1:n-1
    f(k+1) = 2 * ((dr(1,k)-dr(1,k+1))*d(1,k+1) + ...
        (dr(2,k)-dr(2,k+1))*d(2,k+1));
end
f(n+1) = 2 * (dr(1,n) * d(1,n+1) + dr(2,n) * d(2,n+1));

if track.periodic
    % We have a circular track.
    % For circular tracks set a(1) == a(end);
    Aeq = zeros(1, n+1);
    Aeq(1) = 1;
    Aeq(n+1) = -1;
    beq = 0;
else
    Aeq = [];
    beq = [];
end

% lower and upper bounds
lb = 0.2 * ones(n+1, 1);
ub = 0.8 * ones(n+1, 1);

% initial values == center line
a = ones(n+1, 1) * 0.5;

% optimize
opts = optimoptions('quadprog', ...
    'Algorithm', 'interior-point-convex', ...
    'Display', 'iter');
a = quadprog(H, f, [], [], Aeq, beq, lb, ub, a, opts);

s = sr + [ a' .* d(1,:); a' .* d(2,:) ];
x = zeros(1, n+1);
for idx = 2:n+1
    x(idx) = x(idx-1) + sqrt(dot(s(:,idx) - s(:,idx-1), s(:,idx) - s(:,idx-1)));
end
points = [ x; s ];

if track.periodic
    % We have a circular track.
    % Ensure last point equals to first point.
    points =  [ points(:, 1:end-1) [ points(1, end); points(2:3, 1) ] ];
end

if track.periodic && exist('csape', 'file')
    pp = csape(points(1, :), points(2:3, :), 'periodic');
else
    pp = spline(points(1, :), points(2:3, :));
end
track.optim = struct('pp', pp, 'ppd', fnder(pp, 1), 'ppdd', fnder(pp, 2), ...
    'points', points);
end