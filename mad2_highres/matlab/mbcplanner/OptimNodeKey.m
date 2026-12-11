classdef OptimNodeKey < handle
    properties (Constant, Access = private)
        ds = 0.02; % sampling step size
        s1vMin = 0;
        s1vMax = 3;
        s1qMin = 0;
        s1qMax = OptimNodeKey.s1vMax / OptimNodeKey.ds; % in discret
        s2vMin = 0;
        s2vMax = 2;
        s2qMin = 0;
        s2qMax = OptimNodeKey.s2vMax / OptimNodeKey.ds;
        psivMin = -pi;
        psivMax = pi;
        psiqMin = 0;
        psiqMax = 720;
        dpsi = (OptimNodeKey.psivMax - OptimNodeKey.psivMin) / (OptimNodeKey.psiqMax - OptimNodeKey.psiqMin);
    end
    
    properties (Access = public)
        sRaw % integer position vector
        psiRaw % integer yaw angle
        sRawID % for hash with higher resolution
    end
    
    methods (Static, Access = private)
         % convert real physical v to raw integer q
        function q = v2q(v, vmin, vmax, qmin, qmax)
            q = uint16((v - vmin) / (vmax - vmin) * (qmax - qmin) + qmin);
        end
        
        function v = q2v(q, vmin, vmax, qmin, qmax)
            v = (double(q) - qmin) / (qmax - qmin) * (vmax - vmin) + vmin;
        end
        
        function q = s12q(s1)
            q = OptimNodeKey.v2q(s1, OptimNodeKey.s1vMin, OptimNodeKey.s1vMax, OptimNodeKey.s1qMin, OptimNodeKey.s1qMax);
        end
        
        function q = s22q(s2)
            q = OptimNodeKey.v2q(s2, OptimNodeKey.s2vMin, OptimNodeKey.s2vMax, OptimNodeKey.s2qMin, OptimNodeKey.s2qMax);
        end
        
        function q = psi2q(psi)
            q = OptimNodeKey.v2q(psi, OptimNodeKey.psivMin, OptimNodeKey.psivMax, OptimNodeKey.psiqMin, OptimNodeKey.psiqMax);
        end
        % for hash with higher resolution
        function q = s12qID(s1)
            q = OptimNodeKey.v2q(s1, OptimNodeKey.s1vMin, OptimNodeKey.s1vMax, OptimNodeKey.s1qMin, OptimNodeKey.s1qMax*5);
        end
        
        function q = s22qID(s2)
            q = OptimNodeKey.v2q(s2, OptimNodeKey.s2vMin, OptimNodeKey.s2vMax, OptimNodeKey.s2qMin, OptimNodeKey.s2qMax*5);
        end
        
    end
    
    methods (Access = public)
        function obj = OptimNodeKey(s1, s2, psi)
            obj.sRaw = [ OptimNodeKey.s12q(s1) ; OptimNodeKey.s22q(s2) ];
            obj.psiRaw = OptimNodeKey.psi2q(psi);
            obj.sRawID = [ OptimNodeKey.s12qID(s1) ; OptimNodeKey.s22qID(s2) ];
        end
        
        function h = hash(obj)
            h = (uint32(obj.sRawID(1)) * (OptimNodeKey.s1qMax+1) + uint32(obj.sRawID(2))) * (OptimNodeKey.s2qMax+1);
%             h = (uint32(obj.sRaw(1)) * (OptimNodeKey.s1qMax+1) + uint32(obj.sRaw(2))) * (OptimNodeKey.s2qMax+1);
%             h = (uint32(obj.sRaw(1)) * (OptimNodeKey.s1qMax+1) + uint32(obj.sRaw(2))) * (OptimNodeKey.psiqMax+1) + uint32(obj.psiRaw);
            % Anfangszustand
        end
        
        function s1 = s1(obj)
            s1 = OptimNodeKey.q2v(obj.sRaw(1), 0, 3, 0, 150);
        end
        
        function s2 = s2(obj)
            s2 = OptimNodeKey.q2v(obj.sRaw(2), 0, 2, 0, 100);
        end
        
        function psi = psi(obj)
            psi = OptimNodeKey.q2v(obj.psiRaw, -pi, pi, 0, 720);
        end
    end
end