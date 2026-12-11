function [ x, k, psi, s1, s2 ] = clothoid(v, xe)
l = 99e-3; % wheel base [ m ]
ddmax = deg2rad(22) / 50e-3;  % maximum steering angular rate [ 7.68 rad/s ]
dd = ddmax; % actual steering angular rate [ rad/s ]
a = dd / (v*l); % a = kd / v = dd / (v*l) [ 1/m ]
x = 0:0.005:xe;
k = a*x - 2*a*(x-0.25*xe).*(x>=0.25*xe) + 2*a*(x-0.75*xe).*(x>=0.75*xe);
psi = 0.5*a*x.^2 - a*(x-0.25*xe).^2 .* (x>=0.25*xe) + a*(x-0.75*xe).^2 .* (x>=0.75*xe);
s1 = cumtrapz(x, cos(psi));
s2 = cumtrapz(x, sin(psi));
end