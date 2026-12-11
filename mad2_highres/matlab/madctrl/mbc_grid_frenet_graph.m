function graph = mbc_grid_frenet_graph(grd, distmax)
%#codegen
%
% MODBAS CAR mbc
% Copyright (c) 2020, Frank Traenkle

siz = size(grd.p);
sources = [];
targets = [];
weights = [];
for sj=1:siz(2)-1
    for si=1:siz(1)
        if grd.p(si,sj) == 0
            tj = sj+1;
            for ti=[ si:-1:1 , si+1:1:siz(1) ]
                if grd.p(ti,tj) == 0
                    dist = norm([ grd.s(ti,tj) ; grd.s(ti+siz(1),tj) ] - ...
                        [ grd.s(si,sj) ; grd.s(si+siz(1),sj) ]);
                    if dist <= distmax
                        sources = [ sources, sub2ind(siz, si, sj) ];
                        targets = [ targets, sub2ind(siz, ti, tj) ];
                        weights = [ weights, dist ];
                    end
                end
            end
        end
    end
end
graph = digraph(sources, targets, weights);
end
                