function mbc_grid_path_display(g, pat)
% MODBAS CAR mbc
% Copyright (c) 2020, Frank Traenkle

figure(1);
psiz = size(g.p);
ssiz = size(g.s);
[ i,j ] = ind2sub(psiz, pat);
line(g.s(sub2ind(ssiz, i, j)), g.s(sub2ind(ssiz, i+psiz(1), j)), 'Color', 'y');
% for i = 1:siz(1) % rows
%     for j = 1:siz(2) % cols
%         patch([ g.sedge(i+1,j) g.sedge(i+1,j+1) g.sedge(i,j+1) g.sedge(i,j) ], ...
%             [ g.sedge(siz(1)+1+i+1,j) g.sedge(siz(1)+1+i+1,j+1) g.sedge(siz(1)+1+i,j+1) g.sedge(siz(1)+1+i,j) ], ...
%             [ g.p(i,j) 0 0], 'FaceAlpha', 0.5);
%         plot(g.s(i,j), g.s(siz(1)+i, j), 'r.');
%     end
% end
end