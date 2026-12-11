function [ dx , y] = idspeed_nl_s1_model(t, x, u, k1, k2, k3, T, ubias, umin, varargin)
u = u - ubias;
u = (u > umin) .* (u - umin) + (u < -umin) .* (u + umin);
dx(1) = (-x(1) + k1*u + k2*u.^2 + k3*u.^3) / T;
dx(2) = x(1);
y = x(2);
end