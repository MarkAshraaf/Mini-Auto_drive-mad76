classdef Grid < handle
    properties (Constant, Access = private)
        ds = 0.02;       % grid scale
        dx = 0.03
        dpsiMax = 4;
        rmin = Grid.dx/ (Grid.dpsiMax/180*pi) % max curvature        
    end
    
    properties (Access = public)
        % following parameters updated with calling "getGoalGrid"
        trackP
        srl = [0;0];     % normalized difference vector
        nrl = [0;0];     % norm vector
        srlAbs = 0;        
    end
    
    
    properties (Access = public)
        occuGrid % occupancy grid
        xFore; % arc length increment
        sStart; % coordinate of start
        keyStart % key of start
        slGoal = [0;0];  % left curb of goal
        srGoal = [0;0];  % right curb of goal
        scGoal = [0;0];  % center of goal line
        distDubins = 0;
    end
    
    methods (Access = public)
        function obj = Grid(og,Ptrack, xForward, s1Start, s2Start, psiStart)
            obj.occuGrid = og;
            obj.trackP = Ptrack;
            obj.xFore = xForward;
            obj.keyStart = OptimNodeKey(s1Start, s2Start, psiStart);
            obj.sStart = [s1Start; s2Start];
            
        end
         
        function dist = distCenterline(obj, s)
            srs = s - obj.srGoal;
            srsAbs = dot(srs,obj.srl);
            if (srsAbs < 0)     % right curb point is cloest
                srDiff = obj.srGoal - s;
                dist = norm(srDiff);
            elseif (srsAbs > obj.srlAbs)    % left curb point is closest
                slDiff = obj.slGoal - s;
                dist = norm(slDiff);
            else    % goal line is closest
                dist = dot(srs,obj.nrl);
%                  dist = abs(dot(srs,obj.nrl));

            end
        end

        % get the goal vector [s1;s2] on left and right track
        function f = getGoalGrid(obj)
                 [arcLen,~] = mbc_spline_get_nearest(obj.trackP.center.breakslen,...
                     obj.trackP.center.points, obj.trackP.center.coefs, ...
                     obj.trackP.center.periodic, obj.sStart);
                 % get the arc legnth of goal on center line
                 arcLen = arcLen + obj.xFore;
                 [obj.slGoal,~,~,~] = mbc_ppval(obj.trackP.left,mod(arcLen,obj.trackP.left.breaks(1,end)));
                 [obj.srGoal,~,~,~] = mbc_ppval(obj.trackP.right,mod(arcLen,obj.trackP.right.breaks(1,end)));
                 % difference vector
                 obj.srl = obj.slGoal - obj.srGoal;
                 % norm of difference vector
                 obj.srlAbs = norm(obj.srl);
                 % normalized difference vector
                 obj.srl = obj.srl/obj.srlAbs;
                 % normal vector
                 obj.nrl(1) = - obj.srl(2);
                 obj.nrl(2) = obj.srl(1);
                 obj.scGoal = (obj.slGoal + obj.srGoal)/2;                               
               f = true;              
        end


        function dist = shortestDistance2Goal(obj, s)
            srs = s - obj.srGoal;
            srsAbs = dot(srs,obj.srl);
            if (srsAbs < 0)     % right curb point is cloest
                dist = obj.distDubins;
            elseif (srsAbs > obj.srlAbs)    % left curb point is closest
                dist = obj.distDubins;
            else    % goal line is closest
                dist = dot(srs,obj.nrl);
             end
                                  
        end
        
        function valid = getDistance_dubins(obj, sa, psia)
            % Solve
            % [ sin(psic) , -cos(psic) ] * [ smc1 ; smc2 ] == r
            %
            % Solution from Wolfram Alpha
            %
            valid = false;
            r = Grid.rmin;
            sc = obj.scGoal;
            sm = sa + r * [ -sin(psia) ; cos(psia) ]; % center point M of circular path
            smc = sc - sm; % vector from M to C
            % Ansatz: smc is orthogonal to smb
            % [ sin(psic) , -cos(psic) ] * [ smc1 ; smc2 ] == r
            a = smc(1);
            b = smc(2);
            if a^2 + b^2 >= r^2
            % circular path required
                if b ~= r
                    psic = 2 * atan2(-a + sqrt(a^2 + b^2 - r^2), b - r);
                else
                    psic = 2 * atan2(b, a);
                end
            % rotation angle of circular path
                dpsi = mod(psic - psia, 2*pi);
                if r < 0 % left turn
                    dpsi = dpsi - 2 * pi;
                end
                sb = sm - r * [ -sin(psic) ; cos(psic) ];
                valid = true;
            else
            % no circular path possible because smallest turning radius is too large
            dpsi = 0;
            sb = sa;
            sac = sc - sa;
            psic = atan2(sac(2), sac(1));
                if abs(psic - psia) <= eps
                % orientation of sac matches to start orientation
                valid = true;
                end
            end
            xab = dpsi * r;
            xbc = norm(sc - sb);
            obj.distDubins = xab + xbc;
            
        end
        
        function dist = getDistance_dubins2(obj, sa, psia)
            % call MATLAB embedded function of Dubins path
            % direction of nrl opposite to driving direction
            startPose = [sa(1) sa(2) psia];
            goalPose = [obj.scGoal(1) obj.scGoal(2) atan2(-obj.nrl(2),obj.nrl(1))];
            dubConnObj = dubinsConnection;
            dubConnObj.MinTurningRadius = Grid.rmin;
            [~, dist] = connect(dubConnObj,startPose,goalPose);                       
        end
              
    end
  
    
end