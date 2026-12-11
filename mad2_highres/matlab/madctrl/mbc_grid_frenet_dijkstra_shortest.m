function [ pat, graph ] = mbc_grid_frenet_dijkstra_shortest(grd, carlength, carwidth)
% Optimize shortest path by Dijkstra
%   
% MODBAS CAR mbc
% Copyright (c) 2020, Frank Traenkle

graph = mbc_grid_frenet_graph(grd, inf);
siz = size(grd.p);
pat = shortestpath(graph, sub2ind(siz, floor(siz(1)/2), 1), ...
    sub2ind(siz, floor(siz(1)/2), siz(2)), ...
    'Method', 'positive'); % 'positive' is Dijkstra
end