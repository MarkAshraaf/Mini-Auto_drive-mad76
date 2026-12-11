%#codegen

classdef Poly5TrajPlanner < handle
    % MODBAS mbrt
    % polynomial trajectory planner
    % Copyright (C) 2021, Frank Traenkle, frank.traenkle@hs-heilbronn.de
    
    properties (Access = private, Constant)
        nsteps = 20; % number of sampling steps
    end
    
    properties (Access = private)
        c = zeros(2, 6, 'single');
        cd = zeros(2, 5, 'single');
        cdd = zeros(2, 4, 'single');
        xe = single(0);
        te = single(0);
        vref = single(0);
    end
    
    methods (Access = public)
        function xe = plan(self, s0, sd0, sdd0, se, sde, sdde, vref)
            self.vref = vref;
            % estimate arc length
            self.te = norm(se - s0) / vref;
            self.planPolys(s0, sd0, sdd0, se, sde, sdde, self.te);
            t = linspace(single(0), single(self.te), self.nsteps);
            %v = sqrt(myPolyval(self, self.cd(1,:), t).^2 + myPolyval(self, self.cd(1,:), t).^2);
            v = sqrt(polyval(self.cd(1,:), t).^2 + polyval(self.cd(2,:), t).^2);
            self.xe = trapz(t, v); % integrate v
            % recompute polys with more precise estimated arc length
            self.te = self.xe / self.vref;
            self.planPolys(s0, sd0, sdd0, se, sde, sdde, self.te);
            % compute waypoints
            t = linspace(single(0), single(self.te), self.nsteps);
            v = sqrt(polyval(self.cd(1,:), t).^2 + polyval(self.cd(2,:), t).^2);
            self.xe = trapz(t, v);
            xe = self.xe;
        end
        
        function s = val(self, x)
            t = x / self.vref;
            s = [ polyval(self.c(1,:), t) ; polyval(self.c(2,:), t) ];
        end
        
        function plot(self)
            t = linspace(single(0), single(self.te), self.nsteps);
            plot(polyval(self.c(1,:), t), polyval(self.c(2,:), t), 'c.');
        end
    end
    
    methods (Access = private)
        function planPolys(self, s0, sd0, sdd0, se, sde, sdde, te)
            self.c = [ ...
                -(12*s0 - 12*se + 6*sd0*te + 6*sde*te + sdd0*te^2 - sdde*te^2)/(2*te^5), ...
                (30*s0 - 30*se + 16*sd0*te + 14*sde*te + 3*sdd0*te^2 - 2*sdde*te^2)/(2*te^4), ...
                -(20*s0 - 20*se + 12*sd0*te + 8*sde*te + 3*sdd0*te^2 - sdde*te^2)/(2*te^3), ...
                sdd0/2, ...
                sd0, ...
                s0 ...
            ];
            self.cd = [ myPolyder(self, self.c(1,:)) ; myPolyder(self, self.c(2,:)) ];
            self.cdd = [ myPolyder(self, self.cd(1,:)) ; myPolyder(self, self.cd(2,:)) ];
        end
        
        function cd = myPolyder(self, c)
            n = length(c);
            cd = ((n-1):-1:1) .* c(1:end-1);
        end
    end
end