function grd = mbc_grid_frenet(track, x0, x1, dx, dy)
%#codegen
%
% MODBAS CAR mbc
% Copyright (c) 2020, Frank Traenkle

x = x0:dx:x1;
sr = mbc_ppval(track.right.pp, x);
sl = mbc_ppval(track.left.pp, x);
sd = mbc_ppval(track.center.ppd, x);
width = norm(sl(:,1) - sr(:,1));
y = 0:dy:width;

% grid struct
grd = struct('dx', dx, ...
    'dy', dy, ...
    'p', zeros(length(y), length(x)), ...
    'x', x, ...
    'y', y, ...
    'psi', atan2(sd(2,:), sd(1,:)), ...
    's', kron(sr, ones(length(y), 1)) + kron(sl - sr, y') / width, ...
    'sedge', zeros(length(y) * 2 + 2, length(x) + 1) ...
    );
% center points
grd.sedge(2:length(y),2:end-1) = 0.5 * (grd.s(1:length(y)-1,1:end-1) + grd.s(2:length(y),2:end));
grd.sedge(length(y)+3:end-1,2:end-1) = 0.5 * (grd.s(length(y)+1:end-1,1:end-1) + grd.s(length(y)+2:end,2:end));
% first row
grd.sedge(1,2:end-1) = 2 * grd.sedge(2,2:end-1) - grd.sedge(3,2:end-1);
grd.sedge(length(y)+2,2:end-1) = 2 * grd.sedge(length(y)+3,2:end-1) - grd.sedge(length(y)+4,2:end-1);
% last row
grd.sedge(length(y)+1,2:end-1) = 2 * grd.sedge(length(y),2:end-1) - grd.sedge(length(y)-1,2:end-1);
grd.sedge(2*length(y)+2,2:end-1) = 2 * grd.sedge(2*length(y)+1,2:end-1) - grd.sedge(2*length(y),2:end-1);
% first col
grd.sedge(:,1) = 2 * grd.sedge(:,2) - grd.sedge(:,3);
% last col
grd.sedge(:,end) = 2 * grd.sedge(:,end-1) - grd.sedge(:,end-2);

% curbs are occupied
grd.p(1,:) = 1;
grd.p(end,:) = 1;
end