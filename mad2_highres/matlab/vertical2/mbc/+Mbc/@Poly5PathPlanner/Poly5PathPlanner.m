%#codegen

classdef Poly5PathPlanner < handle
    % MODBAS mbrt
    % polynomial path planner (w.r.t. arc length)
    % Copyright (C) 2021, Frank Traenkle, frank.traenkle@hs-heilbronn.de
    
    properties (Access = public, Constant)
        x = single(0:0.05:6); % sampling points [ m ]
        vref = single(1.0); % speed of trajectory [ m/s ]
    end
    
    properties (Access = private)
        xEndValidate = single(0); % valid length of the trajectory
        points
        coefs
        grid
    end
    
    methods (Access = public)
        function self = Poly5PathPlanner(grid)
            self.grid = grid;
            self.points = zeros(3, length(self.x), 'single');
            self.coefs = zeros(2*(length(self.x)-1), 4, 'single');
        end
        
        function planNoLaneChange(self, laneid, track, xpose)
            self.xEndValidate = self.x(end); 
            pps = mbc_ppval(track.lanes(laneid+1).breakslen, track.lanes(laneid+1).points(1,:), track.lanes(laneid+1).coefs, ...
                self.x + xpose);
            pp = spline(self.x, pps);
            self.points = [ self.x ; pps ];
            len = length(self.x);
            if ndims(pp.coefs) == 3
                self.coefs(1:2:2*(len-1),:) = pp.coefs(1,:,:);
                self.coefs(2:2:2*(len-1),:) = pp.coefs(2,:,:);
            else
                self.coefs(1:2*(len-1),:) = pp.coefs;
            end            
        end
        
        function plan(self, laneidArr, dxArr, track, xpose, oneLaneChange)

            self.xEndValidate = self.x(end); 
            traj = Mbc.Poly5TrajPlanner; 
            % initialize waypoints
            pps = zeros(2, length(self.x), 'single');
            % beginning waypoints of initial lane
            idxs = self.x <= dxArr(1);
            xlane0 = self.x(idxs);
            slane0 = mbc_ppval(track.lanes(laneidArr(1)+1).breakslen, track.lanes(laneidArr(1)+1).points(1,:), track.lanes(laneidArr(1)+1).coefs, ...
                xlane0 + xpose);
            pps(:,idxs) = slane0;
            % plan trajectory based on boundary conditions
            x0 = xpose + dxArr(1);
            xreal0 = dxArr(1);
            

            % plan lane change 1
            laneArridx = 1;
            [ s0, sd0, sdd0 ] = mbc_ppval(track.lanes(laneidArr(laneArridx)+1).breakslen, track.lanes(laneidArr(laneArridx)+1).points(1,:), track.lanes(laneidArr(laneArridx)+1).coefs, x0);
            [ se, sde, sdde ] = mbc_ppval(track.lanes(laneidArr(laneArridx+1)+1).breakslen, track.lanes(laneidArr(laneArridx+1)+1).points(1,:), track.lanes(laneidArr(laneArridx+1)+1).coefs, x0+dxArr(laneArridx+1));
            dxtraje = traj.plan(s0, sd0, sdd0, se, sde, sdde, self.vref);
            % intermediate waypoints of lane change
            idxs = self.x > xreal0 & self.x <= xreal0 + dxtraje;
            xtraj = self.x(idxs);
            straj = traj.val(xtraj - xreal0);
            pps(:,idxs) = straj;

            % next starting arc length
            x0 = x0 + dxArr(laneArridx+1);
            xreal0 = xreal0 + dxtraje;
            
            if oneLaneChange == false
                % plan path on left lane
                idxs = self.x > xreal0 & self.x <= xreal0 + dxArr(3);
                xlanem = self.x(idxs) - xreal0 + x0;
                if length(xlanem) > 0
                            
                    slanem = mbc_ppval(track.lanes(laneidArr(2)+1).breakslen, track.lanes(laneidArr(2)+1).points(1,:), track.lanes(laneidArr(2)+1).coefs, ...
                        xlanem);
                    pps(:,idxs) = slanem;
        
                    % next starting arc length
                    dxm = xlanem(end) - xlanem(1);
                    x0 = x0 + dxm;
                    xreal0 = xreal0 + dxm;
        
                    % plan lane change 2
                    laneArridx = 2;
                    [ s0, sd0, sdd0 ] = mbc_ppval(track.lanes(laneidArr(laneArridx)+1).breakslen, track.lanes(laneidArr(laneArridx)+1).points(1,:), track.lanes(laneidArr(laneArridx)+1).coefs, x0);
                    [ se, sde, sdde ] = mbc_ppval(track.lanes(laneidArr(laneArridx+1)+1).breakslen, track.lanes(laneidArr(laneArridx+1)+1).points(1,:), track.lanes(laneidArr(laneArridx+1)+1).coefs, x0+dxArr(laneArridx+2));
                    dxtraje = traj.plan(s0, sd0, sdd0, se, sde, sdde, self.vref);
                    % intermediate waypoints of lane change
                    idxs = self.x > xreal0 & self.x <= xreal0 + dxtraje;
        
        
                        
        
                    xtraj = self.x(idxs);
                    straj = traj.val(xtraj - xreal0);
                    pps(:,idxs) = straj;
        
                    % next starting arc length
                    x0 = x0 + dxArr(laneArridx+2);
                    xreal0 = xreal0 + dxtraje;
                end
            end

%             for i=1:(length(laneidArr)-1)
%                 [ s0, sd0, sdd0 ] = mbc_ppval(track.lanes(laneidArr(i)+1).breakslen, track.lanes(laneidArr(i)+1).points(1,:), track.lanes(laneidArr(i)+1).coefs, x0);
%                 [ se, sde, sdde ] = mbc_ppval(track.lanes(laneidArr(i+1)+1).breakslen, track.lanes(laneidArr(i+1)+1).points(1,:), track.lanes(laneidArr(i+1)+1).coefs, x0+dxArr(i+1));
%                 dxtraje = traj.plan(s0, sd0, sdd0, se, sde, sdde, self.vref);
%                 % intermediate waypoints of lane change
%                 idxs = self.x > xreal0 & self.x <= xreal0 + dxtraje;
%                 xtraj = self.x(idxs);
%                 straj = traj.val(xtraj - xreal0);
%                 pps(:,idxs) = straj;
%                 % next starting arc length
%                 x0 = x0 + dxArr(i+1);
%                 xreal0 = xreal0 + dxtraje;
%             end

    
            % final waypoints of target lane
            idxs = self.x > xreal0;
            xlanee = self.x(idxs) - xreal0 + x0;
            if ~isempty(xlanee)
                if oneLaneChange == true
                    laneArridx = 2;
                else
                    laneArridx = 3;
                end

                slanee = mbc_ppval(track.lanes(laneidArr(laneArridx)+1).breakslen, track.lanes(laneidArr(laneArridx)+1).points(1,:), track.lanes(laneidArr(laneArridx)+1).coefs, ...
                    xlanee);
                pps(:,idxs) = slanee;
            end

            % interpolate by spline
            pp = spline(self.x, pps);
            self.points = [ self.x ; pps ];
            len = length(self.x);
            if ndims(pp.coefs) == 3
                self.coefs(1:2:2*(len-1),:) = pp.coefs(1,:,:);
                self.coefs(2:2:2*(len-1),:) = pp.coefs(2,:,:);
            else
                self.coefs(1:2*(len-1),:) = pp.coefs;
            end 
        end
        
        function [ kappaMax, kappaValid, gridValid ] = validate(self, kappaLimit, selfV, foreignPoses) 
            [ r, rd, rdd ] = mbc_ppval(length(self.points), self.points(1,:), self.coefs, self.x);              
            psi = atan2(rd(2,:), rd(1,:)); 
            v = sqrt(rd(1,:).^2 + rd(2,:).^2); 
            a = (rd(1,:).*rdd(1,:)+ rd(2,:).*rdd(2,:)) ./ v;
            adivv = a ./ v;
            vsquared = v.^2;
            sdd = [ (rdd(1,:) - rd(1,:) .* adivv) ./ vsquared ; (rdd(2,:) - rd(2,:) .* adivv) ./ vsquared ]; 
            kappa = sqrt(sdd(1,:).^2 + sdd(2,:).^2); 
            kappaMax = max(kappa);
            kappaValid = kappaMax <= kappaLimit;
            gridValid = true;
            for i = 1:2:length(self.x) % sample with 10cm
                if self.x(i) > self.xEndValidate
                    break;
                end
                if selfV == single(0.0)
                    t = single(1.0);
                else
                    t = (self.x(i)-self.x(1)) / selfV; % time of the driving maneuver
                end
                foreignIdx = find(foreignPoses.t >= t, 1); % returns the position and the yaw angle the current time
                foreignPose = struct('s', foreignPoses.s(:,foreignIdx), 'psi', foreignPoses.psi(foreignIdx)); % stores the data of the foreign car at the time of foreignIdx
                self.grid.updateDynamic(1, foreignPose); % return the information that there is a foreign car besides the ego car
                gridValid = gridValid & self.grid.car(r(:,i), psi(i), false); 
                % plot of the occupancy grid 
                % figure(2); clf; self.grid.plot();
            end
        end
        
        % returns the waypoints and coefficients of the trajectory
        function [ points, coefs ] = getPp(self)
            points = self.points;
            coefs = self.coefs;
        end
        
        function plot(self)
            self.traj.plot();
        end
    end
end