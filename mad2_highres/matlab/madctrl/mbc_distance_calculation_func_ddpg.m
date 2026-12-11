function distance = mbc_distance_calculation_func_ddpg(pose_location, right_point, left_point, width)
%#codegen
%
% distance = mbc_distance_calculation_func(pose_location, right_point, left_point, width) calculates 
% the shortest distance car to targetstraight
%
% inputs:
%   pose_location - includes car position [ m ]
%   right_point - right point of targetstraight [ m ]
%   left_point - left point of targetstraight [ m ]
%   width - track width [ m ]
%
% output:
%   distance - shortest distance car to targetstraight [ m ]
% 
% MODBAS CAR mbc
% Copyright (c) 2020, Timm Burkhardt

% allocating (CHANGED: 23.11.2020 DB)
pose = [pose_location.s1; pose_location.s2];

% init
n = [0,0]; % normal vector
ortsvektor = right_point; 
richtungsvektor = [0;0];
t = 0; % value for Lotpunktverfahren
h = 0; % value for scalar product
distance_right_check = 0; % distance between lotpoint and right point [ m ]
distance_left_check = 0;  % distance between lotpoint and left point [ m ]
distance = 0;             % distance between car to targetstraight [ m ]
lotpoint = [0;0];

% fprintf('ortsvetor: (%g,%g) \n',ortsvetor(1,1), ortsvetor(2,1));
% plot(ortsvetor(1,1), ortsvetor(2,1), 'bx', 'linewidth', 5);

richtungsvektor = left_point - right_point;
richtungsvektor = [richtungsvektor(1); richtungsvektor(2)];
% fprintf('richtungsvektor: (%g,%g) \n',richtungsvektor(1,1), richtungsvektor(2,1));
% fprintf('car position: (%g,%g) \n',s1, s2);

% calculating normalvector
n(1) = 1;
n(2) = -richtungsvektor(1) * n(1) / richtungsvektor(2);
n = [ n(1); n(2)];

%if isnan(n(1)) || isnan(n(2)) %|| n(1) == Inf || n(2) == Inf
% (CHANGED: 23.11.2020 DB)
if isinf(n(1)) || isinf(n(2))
    n(2) = 1;
    n(1) = -richtungsvektor(2) * n(2) / richtungsvektor(1);
    n = [ n(1); n(2)];
end    

length_n = sqrt( n(1)^2 + n(2)^2 );
% fprintf('n: (%g,%g) \n',n(1,1), n(2,1));
% fprintf('alpha: %g \n', alpha);

h = dot(n,ortsvektor); % scalar product

% Lotpunktverfahren
        
% calculating t for lotpoint
t = ( h - n(1,1) * pose(1,1) - n(2,1) * pose(2,1) )/( n(1,1)^2 + n(2,1)^2 );

% lotpoint
lotpoint = pose + t .* n;
% fprintf('lotpoint: (%g,%g) \n', lotpoint(1,1), lotpoint(2,1));
% plot(lotpoint(1,1), lotpoint(2,1), 'gx', 'linewidth', 5);  
% fprintf('right_point: (%g,%g) \n', right_point(1,1), right_point(2,1));
% fprintf('left_point: (%g,%g) \n', left_point(1,1), left_point(2,1));

distance_right_check = sqrt( (right_point(1,1) - lotpoint(1,1))^2 + (right_point(2,1) - lotpoint(2,1))^2 );
distance_left_check = sqrt( (left_point(1,1) - lotpoint(1,1))^2 + (left_point(2,1) - lotpoint(2,1))^2 );

if distance_right_check <= width && distance_left_check <= width 
%    fprintf('lotpoint on targetstraight \n'); 
   distance = abs( (n(1) * pose(1,1) + n(2) * pose(2,1) - h) / length_n );
else
%     fprintf('lotpoint not on targetstraight \n'); 
      
    if distance_right_check < distance_left_check
        
        distance_right = sqrt( (right_point(1,1) - pose(1,1))^2 + (right_point(2,1) - pose(2,1))^2 );   
%         fprintf('distance car to right_point: %g\n', distance_right);
        distance = distance_right;
    else
        distance_left = sqrt( (left_point(1,1) - pose(1,1))^2 + (left_point(2,1) - pose(2,1))^2 );
%         fprintf('distance car to left_point: %g\n', distance_left);
        distance = distance_left;
    end
   
end

% fprintf('distance car to right_point: %g\n', distance_right);
% fprintf('distance car to left_point: %g\n', distance_left);
% fprintf('distance: %g\n', distance);
   
end











