function [ dx , y] = idspeed_nl_model(t, x, u, k1, k2, k3, T, ubias, umin, varargin)
u = u - ubias;
u = (u > umin) .* (u - umin) + (u < -umin) .* (u + umin);
dx = (-x + k1*u + k2*u.^2 + k3*u.^3) / T;
y = x;
end