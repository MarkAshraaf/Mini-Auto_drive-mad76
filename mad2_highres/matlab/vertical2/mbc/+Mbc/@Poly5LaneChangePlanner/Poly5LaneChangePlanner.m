%#codegen

classdef Poly5LaneChangePlanner < handle
    % MODBAS mbrt
    % polynomial planner for lane change
    % Copyright (C) 2021, Frank Traenkle, frank.traenkle@hs-heilbronn.de
    
    properties (Access = private, Constant)
        dxStarts = linspace(single(2), single(0), 8); % distance between the start of the lane change and the actual position
        dxEnds = linspace(single(0.75), single(0.75), 1); % distance between the start and the end of the lane change
        safetyMargin = single(10e-3); % safety margin [ m ]
        vref = single(1.0); % speed of trajectory [ m/s ]
        dxt = 0.05; % sampling time [s]
%          dxStarts = single(0.2);
%          dxEnds = single(0.5);
     end
        
    properties (Access = private)
        nPaths = int32(0);
        currentPath = int32(0);
        paths
        track
        grid
        obsgrid
        P_p_c_1
    end
    
    methods (Access = public)
        function self = Poly5LaneChangePlanner(ds, track, P_p_rear_1, P_p_c_1, P_p_c_2) 
            self.track = track;
            self.P_p_c_1 = P_p_c_1;
            self.grid = Mbc.Grid(ds, single(track.size), P_p_rear_1, P_p_c_1 + self.safetyMargin, P_p_c_2 + self.safetyMargin); % instance of the occupany grid
            self.grid.path(track.left.breakslen, track.left.points, track.left.coefs, true); % creates the left lane
            self.grid.path(track.right.breakslen, track.right.points, track.right.coefs, true); % creates the right lane
            self.grid.storeStatic(); 
            wds = 0.75;
            self.obsgrid = Mbc.ObsGrid([[-wds, wds]; [-wds, wds]], self.grid);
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

        function [ points, coefs, valid, foreignPoses, newPath ] = plan(self, carid, poses, laneid0, laneide, kappaLimit, lookbackLength, maneuvertime, oneLaneChange)
            % te = xe/ve

            if nargin < 8
                maneuvertime = 0;
                oneLaneChange = false;
            elseif nargin < 9
                oneLaneChange = false;
            end
        
            if poses(carid+1).v == single(0.0)
                te = single(1.0);
            else
                te = Mbc.Poly5PathPlanner.x(end)/poses(carid+1).v;
            end
            valid = false;
            self.grid.updateDynamic(carid, poses);

            % display grid at current car position
            figure(double(carid)+2); self.grid.plot();
            self.obsgrid.update(poses(carid+1));
            figure(double(carid)+4); self.obsgrid.plot();
            
            pose = poses(carid+1); % pose of self car
            % predict poses of foreign car
            t = 0:self.dxt:te;
            % define struct for foreignPoses
            fPs = zeros(2,length(t),"single");
            fPpsi = zeros(2,length(t),"single");
            for i=1:length(fPs)
                fPs(:,i) = poses(carid+1).s;
                fPpsi(i) = poses(carid+1).psi;
            end
            foreignPoses = struct('t', t, 's', fPs, 'psi', fPpsi);
            for i = 1:length(poses)
                if i ~= carid+1
                    if oneLaneChange
                        foreignPoses = self.predictForeignCar(poses(i), laneide, te, maneuvertime);
                    else
                        foreignPoses = self.predictForeignCar(poses(i), laneid0, te, maneuvertime);
                    end
                end
            end
            % check if current path is still valid 
            if self.currentPath >= 2
                % only if currentPath is not the default lane
                % when car is on default lane then always replan
                [ kappaMax, kappaValid,  gridValid ] = self.paths{self.currentPath}.validate(kappaLimit, poses(carid+1).v, foreignPoses);
                [ points, coefs ] = self.paths{self.currentPath}.getPp();
                xpose = mbc_spline_get_nearest(length(points), points, coefs, false, pose.s) - lookbackLength;
                if kappaValid && gridValid && xpose + 0.4 >= self.dxStarts(self.currentPath-1) && xpose + 0.8 <= points(1,end)
                    % reuse current path
                    valid = true;
                    newPath = false;
                    return;
                end
            end
            % when not reusing oldPath set newPath to true so maneuvertime
            % is set to 0 in Simunlink
            newPath = true;
            % nearest point on current lane
            xpose = mbc_spline_get_nearest(self.track.lanes(laneid0+1).breakslen, ...
                self.track.lanes(laneid0+1).points, self.track.lanes(laneid0+1).coefs, ...
                self.track.lanes(laneid0+1).periodic, pose.s) - lookbackLength;
            i = int32(1);
            self.paths{1}.planNoLaneChange(laneid0, self.track, xpose);
            [ points, coefs ] = self.paths{1}.getPp(); % current lane is emergency maneuver
            for dx0 = self.dxStarts % plans the lane change 
                % increase the distance between start and end of lane change for higher velocities
                xe = single(0);
                dxm = single(0.1);
                for k = 1:length(poses)
                    if k ~= carid+1
                        if poses(k).v >= single(0.4) || poses(k).s(1) > single(1.1)
                            xe = linspace(single(1.25), single(1.25),1); 
                        else
                            xe = self.dxEnds;
                        end
                        if poses(carid+1).v > poses(k).v && poses(k).v ~= 0
                            t = (3*self.P_p_c_1)/(poses(carid+1).v-poses(k).v);
                            dxm = t * poses(carid+1).v;
%                             dxm = single(0.5);
                        end
                    end
                end
                
                for dxe = xe
                    i = i + 1;
                    self.paths{i}.plan([ laneid0, laneide, laneid0 ], [ dx0, dxe, dxm, dxe ], self.track, xpose, oneLaneChange);
                end    
            end 
  
            % validate planned paths
            if oneLaneChange
                validateOrder = self.nPaths:-1:int32(1);
            else
                validateOrder=int32(1):self.nPaths;
            end
            for ii=int32(1):self.nPaths
                i = validateOrder(ii);
%                     plot(pps(1,:), pps(2,:), 'r.');
%                     col = 0.3 + double(i) * 0.7 / double(self.nPaths);
%                     plot(pps(1,:), pps(2,:), 'Color', [ col 0.5*col 0 ], 'LineWidth', 1.5);
                [ kappaMax, kappaValid,  gridValid ] = self.paths{i}.validate(kappaLimit, poses(carid+1).v, foreignPoses);
%                 kappaMax
                % if carid == 0
                %     col = 'c';
                %     if kappaValid == false
                %         col = 'y';
                %     end
                %     if gridValid == false
                %         col = 'r';
                %     end
                %     [ points, coefs ] = self.paths{i}.getPp(); 
                %     plot(points(2,:), points(3,:), col);
                % end
                if kappaValid == true && gridValid == true
                    self.currentPath = i;
                    [ points, coefs ] = self.paths{i}.getPp();               
                    valid = true;
                     break;
                end    
            end          
        end
    end

    %  prediction of the foreign position
    methods (Access = private)
        function poses = predictForeignCar(self, startPose, laneid0, te, startTime)
            % calculates the arc length of the nearest point on the spline
            startX = mbc_spline_get_nearest(self.track.lanes(laneid0+1).breakslen, ...
                self.track.lanes(laneid0+1).points, self.track.lanes(laneid0+1).coefs, ...
                self.track.lanes(laneid0+1).periodic, startPose.s); 
            % tf = te
            startTime = floor(startTime*(1/self.dxt))*self.dxt;

            
            % sampling time of the foreign car
            if startTime == 0
                t1 = [];
            else
                t1 = 0:self.dxt:startTime-self.dxt;
            end
            if rem(te,self.dxt)
                t2 = startTime:self.dxt:te+self.dxt;
            else
                t2 = startTime:self.dxt:te;
            end 
            t = zeros(1,length(t1)+length(t2), "single");
            t(:) = [t1,t2];
            
            % set position to current Pose until the current time is
            % reached
            y1 = zeros(2,length(t1),"single");
            y1(1,:) = startPose.s(1);
            y1(2,:) = startPose.s(2);
            psi1 = zeros(1,length(t1),"single");
            psi1(:) = startPose.psi;

            x = startX + startPose.v .* t2; % calculates the arc length of the foreign car
            [ y2, yd2 ] = mbc_ppval(self.track.lanes(laneid0+1).breakslen, ...
                self.track.lanes(laneid0+1).points(1,:), self.track.lanes(laneid0+1).coefs, x); % interpolates the spline
            y = zeros(2,length(t), "single");
            y(:) = [y1,y2];
            psi2 = atan2(yd2(2,:), yd2(1,:));
            psi = [psi1, psi2];
            poses = struct('t', t, 's', y, 'psi', psi); % store the related data of the foreign car
        end
    end
end