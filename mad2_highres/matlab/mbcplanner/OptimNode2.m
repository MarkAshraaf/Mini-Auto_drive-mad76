classdef OptimNode2 < handle
    properties (Access = public)
        s % real position vector
        key % integer key (OptimNode2Key)
    end
    
    properties (Access = public) 
        
%         prevKey
        sumDist = 0;
        sumKappa = 0;
        grid; % object grid
%         isClosed = false;
        
        
    end
    
    properties (Constant, Access = public)
        dx = 0.03 % 1.5*Grid scale, tbc
        ds = 0.02; % sampling step size
        s1vMin = 0; % in discret
        s1vMax = 3;
        s2vMin = 0;
        s2vMax = 2;
        s2qMax = OptimNode2.s2vMax / OptimNode2.ds; % in discret
        psivMin = -pi;
        psivMax = pi;
        psiqMin = 0;
        psiqMax = 720;
        dpsi = (OptimNode2.psivMax - OptimNode2.psivMin) ...
            / (OptimNode2.psiqMax - OptimNode2.psiqMin)*2;
        % current dpsi 0.5°
        dpsiMax = 4; % max dpsi in degree
        dpsiIncre = 0.5 % incremental dpsi
        dpsiSize = 1 + 2 * OptimNode2.dpsiMax/ OptimNode2.dpsiIncre;
%         scaleKappa = 1e-3;
        

    end
    properties(Access = private)

    end
    
    methods (Access = public)
        function obj = OptimNode2(grid, s, psi)
            % position vector s: 2x1 vector
            obj.s = s;
            obj.key = OptimNodeKey(s(1), s(2), psi);
            obj.grid = grid; % o_grid here is object
        end
    end
    
    methods (Access = public)
        function [success, nextNode, nextNodeID] = integrateForward(obj, dpsi)                  
            % psi of next node in float
            this_psi = obj.key.psi();
            n_psi = mod(this_psi + dpsi, 2*pi); % range [0,2*pi]
            if n_psi > pi
                n_psi = n_psi - 2 * pi; % range [-pi,pi]
            end
            if abs(dpsi) < eps                % straight drive
                n_s = [obj.s(1) + obj.dx * cos(this_psi); ...
                    obj.s(2) + obj.dx * sin(this_psi)];
            else
                % circular drive
                n_s = [obj.s(1) + obj.dx * (sin(n_psi)-sin(this_psi))/dpsi; ...
                    obj.s(2) + obj.dx * (-cos(n_psi)+cos(this_psi))/dpsi];
            end
            % check whether boundary of matrix is not exceeded
%             if (n_s(1)<OptimNode2.s1vMin || n_s(1)>OptimNode2.s1vMax||...
%                     n_s(2)<OptimNode2.s2vMin || n_s(2)>OptimNode2.s2vMax)
%                 success = false;
% %                 nextNode = nan;
%             else
                % tie breaking, add f value of parent node with 0.01
                nextNode = OptimNode2(obj.grid, n_s, n_psi);
                nextNodeID = nextNode.key.hash;
                % grid as 0 set, tbc
%                 nextNode.prevKey = obj.key;
                % g value
%                 nextNodeID = OptimNodeKey(n_s(1),n_s(2),n_psi);
                nextNode.sumDist = obj.sumDist + obj.dx;
                % g value with curvature
                nextNode.sumKappa = obj.sumKappa + abs(dpsi)/OptimNode2.dx;
                % (s1Raw, s2Raw) -> Occupancy matrix (100-s2Raw+1, s1Raw)
                success = ~(obj.grid.occuGrid(OptimNode2.s2qMax-nextNode.key.sRaw(2)+1,...
                    nextNode.key.sRaw(1)));
                % ob möglich, Bewertung ohne Instanzieren
                % call the matrix element: m(s2,s1), attention to the order
                
%             end
                
        end
        
        
        function f = isGoalReached(obj)
            % to be discussed: before calling "getGoalgrid", default value here is true
            % because with initial [0;0] "obj.shortestDistance2Goal(s) = 0"
            % how to prevent this?
            f = (obj.grid.distCenterline(obj.s)<= 0.75 * OptimNode2.ds);
        end
        
        function f = getAStarG(obj)
%               f = obj.sumDist;
            % g value with curvature
               factorKappa = 1e-3;
%               scaleKappa = 0;
              f = obj.sumDist + factorKappa * obj.sumKappa;
        end
        
        function f = getAStarH(obj)
%             nodeCenter = [obj.key.s1;obj.key.s2];
%              f = obj.grid.shortestDistance2Goal(nodeCenter);
%                 f = obj.grid.shortestDistance2Goal(obj.s);

%              f = obj.grid.shortestDistance2Goal3(obj.s); % manhanten distance
%              f = obj.grid.shortestDistance2Goal2(obj.s); % distance to center
%              distance
%               % update dubins distance in grid
                
%                 % aktuell dubins distance
                obj.grid.getDistance_dubins(obj.s, obj.key.psi);
                f = obj.grid.shortestDistance2Goal(obj.s);

% %               % if no check which one is shortest
%                 obj.grid.getDistance_dubins(obj.s, obj.key.psi);
%                 f = obj.grid.distDubins;

% %               % 20211124 tested
%                 f = obj.grid.getDistance_dubins(obj.s, obj.key.psi);
        end
        
%         function f = getAStarF(obj)
%             f = obj.getAStarG() + obj.getAStarH();
%         end
        
        function f = getdpsiList(obj)
            f = OptimNode2.dpsiList(obj.dpsiSize);
                       
        end
        
%         function f = getdpsiList(obj)
%             f= zeros(1,length(obj.dpsiList));
%              for i = 1: (length(obj.dpsiList)-1)/2
%                  f(2*i) =  i * obj.dpsi;
%                  f(2*i+1) = - i * obj.dpsi;                
%              end
%          end

     
        
    end
    methods(Static, Access=public)
        function f = dpsiList(len)
            f= zeros(1,len);
              for i = 1: (len-1)/2
                  f(2*i) =  i * OptimNode2.dpsi;
                  f(2*i+1) = - i * OptimNode2.dpsi;                
              end            
        end
        
        
 

        
    end
    
    
        
end