%#codegen

classdef Poly5LaneChangePlanner < handle
    % MODBAS mbrt
    % polynomial planner for lane change
    % Copyright (C) 2021, Frank Traenkle, frank.traenkle@hs-heilbronn.de
    
    properties (Access = private, Constant)
        dxStarts = linspace(single(2), single(0), 8);
        dxEnds = linspace(single(0.75), single(0.75), 1);
        safetyMargin = single(10e-3); % safety margin [ m ]
%          dxStarts = single(0.2);
%          dxEnds = single(0.5);
     end
        
    
    properties (Access = private)
        nPaths = int32(0);
        currentPath = int32(0);
        paths
        track
        grid
    end
    
    methods (Access = public)
        function self = Poly5LaneChangePlanner(ds, track, P_p_rear_1, P_p_c_1, P_p_c_2)
            self.track = track;
            self.grid = Mbc.Grid(ds, single(track.size), P_p_rear_1, P_p_c_1 + self.safetyMargin, P_p_c_2 + self.safetyMargin);
            self.grid.path(track.left.breakslen, track.left.points, track.left.coefs, true);
            self.grid.path(track.right.breakslen, track.right.points, track.right.coefs, true);
            self.grid.storeStatic();
            self.nPaths = int32(length(self.dxStarts)*length(self.dxEnds)) + 1;
            self.paths = { ...
                    Mbc.Poly5PathPlanner(self.grid), ...
                    Mbc.Poly5PathPlanner(self.grid), ...
                    Mbc.Poly5PathPlanner(self.grid), ...
                    Mbc.Poly5PathPlanner(self.grid), ...
                    Mbc.Poly5PathPlanner(self.grid), ...
                    Mbc.Poly5PathPlanner(self.grid), ...
                    Mbc.Poly5PathPlanner(self.grid), ...
                    Mbc.Poly5PathPlanner(self.grid), ...
                    Mbc.Poly5PathPlanner(self.grid) ...
                    };
            assert(length(self.paths) == self.nPaths);
        end
        
        function [ points, coefs, valid ] = plan(self, carid, poses, laneid0, laneide, kappaLimit, lookbackLength)
            valid = false;
            self.grid.updateDynamic(carid, poses);
            pose = poses(carid+1); % pose of self car
            % check if current path is still valid
            if self.currentPath >= 2
                % only if currentPath is not the default lane
                % when car is on default lane then always replan
                [ kappaMax, kappaValid,  gridValid ] = self.paths{self.currentPath}.validate(kappaLimit);
                [ points, coefs ] = self.paths{self.currentPath}.getPp();
                xpose = mbc_spline_get_nearest(length(points), points, coefs, false, pose.s) - lookbackLength;
                if kappaValid && gridValid && xpose + 0.4 >= self.dxStarts(self.currentPath-1) && xpose + 0.8 <= points(1,end)
                    % reuse current path
                    valid = true;
                    return;
                end
            end
            % nearest point on current lane
            xpose = mbc_spline_get_nearest(self.track.lanes(laneid0+1).breakslen, ...
                self.track.lanes(laneid0+1).points, self.track.lanes(laneid0+1).coefs, ...
                self.track.lanes(laneid0+1).periodic, pose.s) - lookbackLength;
            i = int32(1);
            self.paths{1}.planNoLaneChange(laneid0, self.track, xpose);
            [ points, coefs ] = self.paths{1}.getPp(); % current lane is emergency maneuver
            for dx0 = self.dxStarts
                for dxe = self.dxEnds
                    i = i + 1;
                    self.paths{i}.plan([ laneid0, laneide, laneid0 ], [ dx0, dxe, dxe ], self.track, xpose);
                end
            end
            for i=1:self.nPaths
%                     plot(pps(1,:), pps(2,:), 'r.');
%                     col = 0.3 + double(i) * 0.7 / double(self.nPaths);
%                     plot(pps(1,:), pps(2,:), 'Color', [ col 0.5*col 0 ], 'LineWidth', 1.5);
                [ kappaMax, kappaValid,  gridValid ] = self.paths{i}.validate(kappaLimit);
%                 kappaMax
%                 col = 'c';
%                 if kappaValid == false
%                     col = 'y';
%                 end
%                 if gridValid == false
%                     col = 'r';
%                 end
%                 [ points, coefs ] = self.paths{i}.getPp();  
%                 plot(points(2,:), points(3,:), col);    
                if kappaValid == true && gridValid == true
                    self.currentPath = i;
                    [ points, coefs ] = self.paths{i}.getPp();                
                    valid = true;
                    break;
                end                
            end
        end
    end
end