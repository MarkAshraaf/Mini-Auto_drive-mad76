classdef OptimNode < handle
    properties (Access = public)
        s
        key
    end
    
    properties (Access = public) 
        sumDist = 0;
        sumKappa = 0;
        grid;   
    end
    
    properties (Constant, Access = private)
        dx = 0.03 
        ds = 0.02;
        s1vMin = 0;
        s1vMax = 3;
        s2vMin = 0;
        s2vMax = 2;
        s2qMax = OptimNode.s2vMax / OptimNode.ds;
        psivMin = -pi;
        psivMax = pi;
        psiqMin = 0;
        psiqMax = 720;
        dpsi = (OptimNode.psivMax - OptimNode.psivMin) ...
            / (OptimNode.psiqMax - OptimNode.psiqMin)*2;
        dpsiMax = 4; 
        dpsiIncre = 0.5 
        dpsiSize = 1 + 2 * OptimNode.dpsiMax/ OptimNode.dpsiIncre;        
    end
    properties(Access = private)

    end
    
    methods (Access = public)
        function obj = OptimNode(grid, s, psi)
            obj.s = s;
            obj.key = OptimNodeKey(s(1), s(2), psi);
            obj.grid = grid;
        end
    end
    
    methods (Access = public)
        function [success, nextNode, nextNodeID] = integrateForward(obj, dpsi)                  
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
                nextNode = OptimNode(obj.grid, n_s, n_psi);
                nextNodeID = nextNode.key.hash;
                nextNode.sumDist = obj.sumDist + obj.dx;
                nextNode.sumKappa = obj.sumKappa + abs(dpsi)/OptimNode.dx;
                success = ~(obj.grid.occuGrid(OptimNode.s2qMax-nextNode.key.sRaw(2)+1,...
                    nextNode.key.sRaw(1)));
                
        end
        
        
        function f = isGoalReached(obj)
            f = (obj.grid.distCenterline(obj.s)<= 0.75 * OptimNode.ds);
        end
        
        function f = getAStarG(obj)
               factorKappa = 1e-3;
              f = obj.sumDist + factorKappa * obj.sumKappa;
        end
        
        function f = getAStarH(obj)
                obj.grid.getDistance_dubins(obj.s, obj.key.psi);
                f = obj.grid.shortestDistance2Goal(obj.s);
        end
        
        function f = getdpsiList(obj)
            f = OptimNode.dpsiList(obj.dpsiSize);
                       
        end     
        
    end
    
    methods(Static, Access=public)
        function f = dpsiList(len)
            f= zeros(1,len);
              for i = 1: (len-1)/2
                  f(2*i) =  i * OptimNode.dpsi;
                  f(2*i+1) = - i * OptimNode.dpsi;                
              end            
        end
       
    end
        
        
end