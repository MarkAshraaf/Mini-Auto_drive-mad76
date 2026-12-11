function mbc_grid_frenet_display(g)

% MODBAS CAR mbc
% Copyright (c) 2020, Frank Traenkle

siz = size(g.p);
for i = 1:siz(1) % rows
    for j = 1:siz(2) % cols
        patch([ g.sedge(i+1,j) g.sedge(i+1,j+1) g.sedge(i,j+1) g.sedge(i,j) ], ...
            [ g.sedge(siz(1)+1+i+1,j) g.sedge(siz(1)+1+i+1,j+1) g.sedge(siz(1)+1+i,j+1) g.sedge(siz(1)+1+i,j) ], ...
            [ g.p(i,j) 0 0], 'FaceAlpha', 0.8);
        plot(g.s(i,j), g.s(siz(1)+i, j), 'r.');
    end
end
end