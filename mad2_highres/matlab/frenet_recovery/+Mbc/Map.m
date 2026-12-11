classdef Map < handle
    properties (Access = public)
        track % MAD track
        om % occupancy map        
    end
    
    properties (Constant, Access = private)
        ds = 0.02;       % grid scale
    end
    
    methods (Access = public)
        function obj = Map(track)
            obj.track = track;
            obj.om = binaryOccupancyMap(track.size(1), track.size(2), 1 / obj.ds);
        end
       
        function [ sc, psi, kappa ] = update(obj, route, pose)
            x0 = mbc_spline_get_nearest(obj.track.center.breakslen, obj.track.center.points, obj.track.center.coefs, obj.track.center.periodic, pose);
            x = x0:(0.5*obj.ds):(x0+1.5*route.xref);
            [ sc, sd, sdd, ~ ] = mbc_ppval(obj.track.center.breakslen, obj.track.center.points(1,:), obj.track.center.coefs, x);
            psi = atan2(sd(2,2), sd(1,2));
            kappa = sqrt(sdd(1,2)*sdd(1,2)+sdd(2,2)*sdd(2,2));
            sr = mbc_ppval(obj.track.right.breakslen, obj.track.right.points(1,:), obj.track.right.coefs, x);
            setOccupancy(obj.om, [sr(1, :)' sr(2, :)'], ones(length(sr(1, :)), 1));
            sl = mbc_ppval(obj.track.left.breakslen, obj.track.left.points(1,:), obj.track.left.coefs, x);
            setOccupancy(obj.om, [sl(1, :)' sl(2, :)'], ones(length(sl(1, :)), 1));
%             bar2 = (0:0.001:0.25)';
%             bar1 = ones(length(bar2), 1);
%             setOccupancy(obj.om, [ bar1, bar2 ], ones(length(bar1), 1));
            % inflate(obj.om, 1.5*obj.ds);            
            %obj.og = getOccupancy(obj.om);
        end
    end
end