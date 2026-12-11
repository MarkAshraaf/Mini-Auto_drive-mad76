%#codegen

classdef Grid < handle
    % MODBAS mbrt
    % occupancy grid
    % Copyright (C) 2022, Frank Traenkle, frank.traenkle@hs-heilbronn.de
    
    properties (Access = public)
        ds % discretization step size [ m ]
    end
        
    properties (Access = private)
        size % size (x0, x1, y0, y1) [ m ]
        offset % offset of x0 and y0 from origin [ m ]
        sizeQ % size (width, height) [ grid elements ]
        grid % static + dynamic grid
        staticGrid % static grid
        P_p_rear_1 % position of rear end of car [ m ]
        P_p_c_1 % length of car [ m ]
        P_p_c_2 % width of car [ m ]
    end
    
    methods (Access = public)
        function self = Grid(ds, size, P_p_rear_1, P_p_c_1, P_p_c_2)
            % Constructor
            if length(size) > 2
                offset = [size(1); size(3)];
            else
                size = [ 0, size(1), 0, size(2)];
                offset = [0; 0];
            end
            self.ds = ds;
            self.size = size;
            self.offset = offset;
            self.sizeQ = uint32(ceil([(size(2)-size(1)), (size(4)-size(3))] / ds));
            self.grid = zeros(self.sizeQ(2), self.sizeQ(1), 'uint8');
            self.P_p_rear_1 = P_p_rear_1;
            self.P_p_c_1 = P_p_c_1;
            self.P_p_c_2 = P_p_c_2;
        end
        
        function storeStatic(self)
            self.staticGrid = self.grid;
        end
        
        function updateDynamic(self, carid, poses)
            % Update all cars except car with carid
            self.grid = self.staticGrid;
            for i = 1:length(poses)
                if i ~= carid+1
                    car(self, poses(i).s, poses(i).psi, true);
                end
            end
        end
        
        function empty = path(self, breakslen, points, coefs, set)
            x = single(points(1,1)):self.ds*single(0.25):single(points(1,breakslen));
            s = mbc_ppval(breakslen, points(1,:), coefs, x);
            empty = true;
            for i=1:length(s)
                empty = empty & self.pixel(s(:,i), set);
            end
        end
        
        function empty = rect(self, s0, ds1, ds2, set)
            ds1len = norm(ds1);
            ds1norm = ds1 / ds1len;
            ds2len = norm(ds2);
            ds2norm = ds2 / ds2len;
            empty = true;
            for v1 = single(0):single(0.5)*self.ds:ds1len
                for v2 = single(0):single(0.5)*self.ds:ds2len
                    s = s0 + v1*ds1norm + v2*ds2norm;
                    empty = empty & self.pixel(s, set);
                end
            end            
        end
        
        function empty = car(self, s, psi, set)
            ds1 = [ cos(psi) ; sin(psi) ];
            ds2 = [ -ds1(2) ; ds1(1) ];
            s0 = s + self.P_p_rear_1*ds1 - self.P_p_c_2*single(0.5)*ds2;
            empty = self.rect(s0, self.P_p_c_1 * ds1, self.P_p_c_2 * ds2, set);
        end
        
        function [empty, outofbounds] = pixel(self, s, set)
            q = self.v2q(s);
            empty = false;
            outofbounds = true;
            if q(1) >= 1 && q(1) <= self.sizeQ(1) && q(2) >= 1 && q(2) <= self.sizeQ(2)
                outofbounds = false;
                empty = (self.grid(q(2), q(1)) == uint8(0));
                if set == true
                    self.grid(q(2), q(1)) = uint8(1);
                end
            end
        end
        
        function q = v2q(self, v)
            q = int32((v - self.offset) / self.ds + 0.5);
        end
        
        function v = q2v(self, q)
            v = (single(q) - single(0.5)) * self.ds;
        end
        
        function plot(self)
            imshow(flip(self.grid), [0 1], 'InitialMagnification', 'fit'); axis equal;
        end

        function [ kappaMax, kappaValid, gridValid ] = validate(self, manPoints, manCoefs, x, xEndValidate, kappaLimit)
            [ r, rd, rdd ] = mbc_ppval(length(manPoints), manPoints(1,:), manCoefs, x);                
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
            for i = 1:2:length(x) % sample with 10cm
                if x(i) > xEndValidate
                    break;
                end
                gridValid = gridValid & self.car(r(:,i), psi(i), false);
            end
        end

    end
end