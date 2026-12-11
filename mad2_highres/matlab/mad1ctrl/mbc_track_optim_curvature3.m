function track = mbc_track_optim_curvature3(track, carlength, carwidth, wheelbase, deltamax)
% track = mbc_track_optim_curvature2(track) gets path with smallest
% curvature on track
%
% * discretization solely based on grid fields
% * no use of splines
% * with constraint for minimal curvature
%
%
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

x = track.center.points(1, :);
sr = track.right.points(2:3, :);
srd = ppval(track.right.ppd, x);
srdd = ppval(track.right.ppdd, x);
sl = track.left.points(2:3, :);
sld = ppval(track.left.ppd, x);
sldd = ppval(track.left.ppdd, x);
d = sl - sr; % vector from right to left border
w = sqrt(d(1,:).^2 + d(2,:).^2); % vector length (track width)
dn = d ./ [ w; w ]; % normalized vector from right to left border
n = length(d); % n waypoints with s(n) = s(1) in case of circular track

%% avoid curb
%sl = sr + [ (w - carwidth * 0.5) .* dn(1,:) ; (w - carwidth * 0.5) .* dn(2,:) ];
%sr = sr + [ carwidth * 0.5 * dn(1,:)  ; carwidth * 0.5 * dn(2,:) ];
%d = sl - sr;

% quadratic problem
Qquad = zeros(n-1, n-1);
fquad = zeros(n-1, 1);
Hquad = cell(n-1,1);
kquad = cell(n-1,1);
dquad = cell(n-1,1);
kappamax = tan(deltamax) / wheelbase;
for k = 1:n-1
    km2 = k - 2;
    if km2 < 1
        km2 = km2 + n - 1;
    end
    km1 = k - 1;
    if km1 < 1
        km1 = km1 + n - 1;
    end
    kp1 = k + 1;
    if kp1 > n - 1
        kp1 = kp1 - n + 1;
    end
    kp2 = k + 2;
    if kp2 > n - 1
        kp2 = kp2 - n + 1;
    end
    Qquad(k,km2) = d(1,km2)*d(1,k) + d(2,km2)*d(2,k);
    Qquad(k,km1) = -4 * (d(1,km1)*d(1,k) + d(2,km1)*d(2,k));
    Qquad(k,k)   = 6 * (d(1,k)*d(1,k) + d(2,k)*d(2,k));
    Qquad(k,kp1) = -4 * (d(1,kp1)*d(1,k) + d(2,kp1)*d(2,k));
    Qquad(k,kp2) = d(1,kp2)*d(1,k) + d(2,kp2)*d(2,k);
    fquad(k) = d(1,k)*(2*sr(1,km2)-8*sr(1,km1)+12*sr(1,k)-8*sr(1,kp1)+2*sr(1,kp2)) + ...
           d(2,k)*(2*sr(2,km2)-8*sr(2,km1)+12*sr(2,k)-8*sr(2,kp1)+2*sr(2,kp2));
    h = x(k+1)-x(k);
    h2 = h^2;
    Hquad{k} = zeros(n-1,n-1);
    kquad{k} = zeros(n-1,1);
    dquad{k} = -kappamax^2;
    for j = 1:2
        arow = zeros(1, n-1);
        arow(km1) = (sl(j,k) - sr(j,k)) / h2;
        arow(k) = -2*(sl(j,k) - sr(j,k)) / h2 - 2*(sld(j,k) - srd(j,k)) / h + (sldd(j,k) - srdd(j,k));
        arow(kp1) = (sl(j,k) - sr(j,k)) / h2 + 2*(sld(j,k) - srd(j,k)) / h;
        b = srdd(j,k);
        Hquad{k} = Hquad{k} + arow'*arow;
        kquad{k} = kquad{k} + 2*b*arow';
        dquad{k} = dquad{k} + b*b;
    end
    % adapt to quadprog
    Hquad{k} = 2 * Hquad{k}; 
end

% adapt to quadprog
Qquad = 2 * Qquad;

% lower and upper bounds
lb = 0.3 * ones(n-1, 1);
ub = 0.7 * ones(n-1, 1);

% initial values == center line
a = ones(n-1, 1) * 0;

% optimize
fun = @(x) quadobj(x, Qquad, fquad);
constr = @(x) quadconstr(x, Hquad, kquad, dquad);
opts = optimoptions(@fmincon, ...
    'Display', 'iter', ...
    'Algorithm', 'interior-point', ...
    'SpecifyObjectiveGradient', true, ...
    'SpecifyConstraintGradient', true, ...
    'HessianFcn', @(x,lambda) quadhess(x, lambda, Qquad, Hquad));
% opts = optimoptions(@fmincon, ...
%     'Display', 'iter', ...
%     'Algorithm', 'interior-point', ...
%     'SpecifyObjectiveGradient', true);
% constr = [];
a = fmincon(fun, a, [], [], [], [], lb, ub, constr, ...
    opts);

% for periodic tracks
a = [ a ; a(1) ];
s = sr + [ a' .* d(1,:); a' .* d(2,:) ];
x = zeros(1, n);
for idx = 2:n
    x(idx) = x(idx-1) + sqrt(dot(s(:,idx) - s(:,idx-1), s(:,idx) - s(:,idx-1)));
end
points = [ x; s ];

% create spline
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

function [ y, grady ] = quadobj(x, Q, f)
y = 0.5 * x' * Q * x + f' * x;
if nargout > 1
    grady = Q * x + f;
end
end

function [ y, yeq, grady, gradyeq ] = quadconstr(x, H, k, d)
jj = length(H); % jj is the number of inequality constraints
y = zeros(1,jj);
for i = 1:jj
    y(i) = 0.5*x'*H{i}*x + k{i}'*x + d{i};
end
yeq = [];
if nargout > 2
    grady = zeros(length(x),jj);
    for i = 1:jj
        grady(:,i) = H{i}*x + k{i};
    end
    gradyeq = [];
end
end

function hess = quadhess(x,lambda,Q,H)
hess = Q;
jj = length(H); % jj is the number of inequality constraints
for i = 1:jj
    hess = hess + lambda.ineqnonlin(i)*H{i};
end
end