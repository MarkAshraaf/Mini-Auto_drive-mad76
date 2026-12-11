%#codegen

classdef ObsGrid < handle
    % MODBAS mbrt
    % occupancy grid in car grid for observation
    % Copyright (C) 2024, Frank Traenkle, frank.traenkle@hs-heilbronn.de
    

    properties (Access = public)
        worldgrid % grid in world coordinates
        grid % local windowed grid including fill
        gridOrig % local windowed grid with no fill        
    end

    properties (Access = private)
        window % window in car coordinates [ m ]
        sizeQ % observation grid size [ grid elements ]
        fillStart
    end

    methods (Static, Access = public)
        function sizeQ = getGridSize(P_grid_window, P_grid_ds)
            sizeQ = uint32(ceil((P_grid_window(:,2)-P_grid_window(:,1)) / P_grid_ds));
        end
    end

    methods (Access = public)
        function self = ObsGrid(P_grid_window, arg, P_p_rear_1, P_p_c_1, P_p_c_2, P_grid_safetymargin, P_grid_ds)
            if nargin > 2
                % arg is track
                self.worldgrid = Mbc.Grid(P_grid_ds, single(arg.size), ...
                    P_p_rear_1, P_p_c_1 + P_grid_safetymargin, P_p_c_2 + P_grid_safetymargin);
                self.worldgrid.path(arg.left.breakslen, arg.left.points, arg.left.coefs, true); % creates the left lane
                self.worldgrid.path(arg.right.breakslen, arg.right.points, arg.right.coefs, true); % creates the right lane
                self.worldgrid.storeStatic(); 
            else
                % arg is worldgrid
                self.worldgrid = arg;
            end
            self.window = P_grid_window;
            self.sizeQ = self.getGridSize(P_grid_window, self.worldgrid.ds);
            self.grid = zeros(self.sizeQ(2), self.sizeQ(1), 'logical');
            
            self.fillStart = [ 1, floor(self.sizeQ(2)+1)/2 ];
            self.gridOrig = zeros(self.sizeQ(2), self.sizeQ(1), 'logical');
        end

        function update(self, pose)
            ds1 = [ cos(pose.psi) ; sin(pose.psi) ];
            ds2 = [ -ds1(2) ; ds1(1) ];
            v0 = pose.s + [ ds1, ds2 ] * self.window(:,1); 
            for q1 = 1:self.sizeQ(1)
                for q2 = 1:self.sizeQ(2)
                    v1 = v0 + self.worldgrid.ds * [ ds1, ds2 ] * [ single(q1) - 0.75 ; single(q2) - 0.75 ];
                    v2 = v0 + self.worldgrid.ds * [ ds1, ds2 ] * [ single(q1) - 0.25 ; single(q2) - 0.25 ];                    
                    [empty1, outofbounds1] = self.worldgrid.pixel(v1, false);
                    [empty2, outofbounds2] = self.worldgrid.pixel(v2, false);
                    self.grid(q2, q1) = ((empty1 == false) && (outofbounds1 == false)) ||...
                        ((empty2 == false) && (outofbounds2 == false));
                    % self.gridOrig(q2, q1) = self.grid(q2, q1);
                end
            end
            
            % self.fill(self.fillStart);            
            % for q1 = 1:self.sizeQ(1)
            %    for q2 = 1:self.sizeQ(2)
            %        self.grid(q2, q1) = self.gridOrig(q2, q1) | ~self.grid(q2, q1);
            %    end
            % end

            % filledgrid = imfill(g, [ 8 1 ], 4);
            % self.grid = g | ~filledgrid;
        end

        %% non recursive fill: recursive calls simulated by stacks
        function fill(self, s)
            stack1 = s(1);
            stack2 = s(2);
            stackidx = 1;
            while stackidx <= length(stack1)
                s1 = stack1(stackidx);
                s2 = stack2(stackidx);
                stackidx = stackidx + 1;
                if self.grid(s2, s1) == false
                    for i = s1:-1:1
                        if self.grid(s2, i) == true
                            break;
                        end
                        self.grid(s2, i) = true;
                        if s2 > 1
                            stack1(end+1) = i;
                            stack2(end+1) = s2 - 1;
                        end
                        if s2 < self.sizeQ(2)
                            stack1(end+1) = i;
                            stack2(end+1) = s2 + 1;
                        end
                    end
                    for i = (s1+1):1:self.sizeQ(1)
                        if self.grid(s2, i) == true
                            break;
                        end
                        self.grid(s2, i) = true;
                        if s2 > 1
                            stack1(end+1) = i;
                            stack2(end+1) = s2 - 1;
                        end
                        if s2 < self.sizeQ(2)
                            stack1(end+1) = i;
                            stack2(end+1) = s2 + 1;
                        end
                    end        
                end
            end
        end

        %% recursive fill, starting at coordinates s
        % function fill(self, s)
        %     if self.grid(s(2), s(1)) == true
        %         return;
        %     end
        %     for i = s(1):-1:1
        %         if self.grid(s(2), i) == true
        %             break;
        %         end
        %         self.grid(s(2), i) = true;
        %         if s(2) > 1
        %             self.fill([ i ; s(2)-1 ]);
        %         end
        %         if s(2) < self.sizeQ(2)
        %             self.fill([ i ; s(2)+1 ]);
        %         end
        %     end
        %     for i = (s(1)+1):1:self.sizeQ(1)
        %         if self.grid(s(2), i) == true
        %             break;
        %         end
        %         self.grid(s(2), i) = true;
        %         if s(2) > 1
        %             self.fill([ i ; s(2)-1 ]);
        %         end
        %         if s(2) < self.sizeQ(2)
        %             self.fill([ i ; s(2)+1 ]);
        %         end
        %     end
        % end

        function plot(self)
            imshow(flip(self.grid), [0 1], 'InitialMagnification', 'fit'); axis equal;
        end        
    end
end