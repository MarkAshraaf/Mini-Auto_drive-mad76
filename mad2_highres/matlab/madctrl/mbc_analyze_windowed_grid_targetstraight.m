function [hit_targetstraight, center_last_x_of_window, last_left_spline_point , last_right_spline_point, s1_targetstraight, s2_targetstraight] = mbc_analyze_windowed_grid_targetstraight(ws1, ws2, s1, s2, ds, P_w_points_left_spline, P_w_points_right_spline, P_w_points, P_w_breakslen, P_w_coefs, flagWindowed, windowed_grid_size, numberpoints)
%#codegen
%
% distance = mbc_distance_calculation_func(pose_location, right_point, left_point, width) calculates 
% the shortest distance car to targetstraight
%
% inputs:
%   ws1 - from vector center_pose [ m ]
%   ws2 - from vector center_pose [ m ]
%   s1 - car position s1 [ m ]
%   s2 - car position s2 [ m ]
%   ds - grid element size [ m ]
%   P_w_points_left_spline - array includes left spline points [ m ]
%   P_w_points_right_spline - array includes right spline points [ m ]
%   P_w_points - array includes center spline points [ m ]
%   P_w_breakslen  - length  
%   P_w_coefs  - coefs of center spline
%   flagWindowed  - is set when windowed and plots points
%   windowed_grid_size  - defines window grid size
%   numberpoints  - number of points on targetstraight
%
% outputs:
%   hit_targetstraight - 0 = if car is not on targetstraight, 1 = car is on
%                        targetstraight
%   last_center_spline_point - last center point [ m ]
%   last_left_spline_point -  last right point [ m ]
%   last_right_spline_point - last right point [ m ]
%   s1_targetstraight - s1 of targetstraight [ m ]
%   s2_targetstraight - s1 of targetstraight [ m ]
%
%
%
% MODBAS CAR mbc
% Copyright (c) 2020, Timm Burkhardt


%% start position of vehicle
s1_0 = ws1;
s2_0 = ws2;

s1_targetstraight = zeros(1, numberpoints);
s2_targetstraight = zeros(1, numberpoints);

x_add = 10;
% fprintf('start position: (%g,%g) \n', s1_0, s2_0);

% left spline
left_spline_array = P_w_points_left_spline;
left_spline_array_x = left_spline_array(1, 1:end);
left_spline_array_s1 = left_spline_array(2, 1:end);
left_spline_array_s2 = left_spline_array(3, 1:end);

% right spline 
right_spline_array = P_w_points_right_spline;
right_spline_array_x = right_spline_array(1, 1:end);
right_spline_array_s1 = right_spline_array(2, 1:end);
right_spline_array_s2 = right_spline_array(3, 1:end);

% center spline 
center_spline_array = P_w_points;
center_spline_array_x = center_spline_array(1, 1:end);
center_spline_array_s1 = center_spline_array(2, 1:end);
center_spline_array_s2 = center_spline_array(3, 1:end);

% displays arrays
% fprintf('left spline x: \n');
% fprintf('%g, ', left_spline_array_x);
% fprintf('\nright spline x: \n');
% fprintf('%g, ', right_spline_array_x);
% fprintf('\n');
% 
% fprintf('left spline s1: \n');
% fprintf('%g, ', left_spline_array_s1);
% fprintf('\nright spline s1: \n');
% fprintf('%g, ', right_spline_array_s1);
% fprintf('\n');
% 
% fprintf('left spline s2: \n');
% fprintf('%g, ', left_spline_array_s2);
% fprintf('\nright spline s2: \n');
% fprintf('%g, ', right_spline_array_s2);
% fprintf('\n');

breakslen = P_w_breakslen;
splinepoints = P_w_points;
ppcoefs = P_w_coefs;
splineperiodic = 1;
s = [s1_0; s2_0];

% calculating start point
[ x, imin1 ] = mbc_spline_get_nearest(breakslen, splinepoints, ppcoefs, splineperiodic, s);
% fprintf('x: %f \n', x);
% fprintf('x: %f \n', imin1);

% x_ausgabe = sprintf('x: %f \n', x);
% disp(x_ausgabe);
% x_ausgabe1 = sprintf('x: %f \n', imin1);
% disp(x_ausgabe1);

%% calculating first index of right and left spline of window
index_first_point = 0;
for i = 1:1:length(left_spline_array_x)
    
    if left_spline_array_x(i) <= x + (0.05 / x_add) && i == length(left_spline_array_x)
        index_first_point = i;        
    elseif left_spline_array_x(i) <= x + (0.05 / x_add) && left_spline_array_x(i+1) >= x + (0.05 / x_add)
       index_first_point = i;
%        fprintf('index: %g, first_x: %g \n', index_first_point, left_spline_array_x(index_first_point)); 
%        x_ausgabe2 = sprintf('index: %g, first_x: %f \n', index_first_point, left_spline_array_x(index_first_point)); 
%        disp(x_ausgabe2);
       
       break;
    end
end

%% calculating first points of right and left spline at start



first_left_spline_point = [ left_spline_array_s1(index_first_point), left_spline_array_s2(index_first_point)];
first_right_spline_point = [ right_spline_array_s1(index_first_point), right_spline_array_s2(index_first_point)];
% fprintf('start left spline point: \t (%g,%g) \n', first_left_spline_point(1), first_left_spline_point(2));
% x_ausgabe3 = sprintf('start left spline point: \t (%f,%f) \n', first_left_spline_point(1), first_left_spline_point(2));
% disp(x_ausgabe3);
% fprintf('start right spline point: \t (%g,%g) \n', first_right_spline_point(1), first_right_spline_point(2));
% x_ausgabe4 = sprintf('start right spline point: \t (%f,%f) \n', first_right_spline_point(1), first_right_spline_point(2));
% disp(x_ausgabe4);


%% calculating last index of right and left spline at end of window

if x_add == 1
    center_last_x_of_window = center_spline_array_x(index_first_point) + windowed_grid_size(1) * ds; %- 0.01; % 69 cm length of window
else 
    center_last_x_of_window = center_spline_array_x(index_first_point) + windowed_grid_size(1) * ds - 0.01;
end
% ceil aufrunden
% round(1.69,1)


% init
% index_still_over_round = 0;
% index_still_in_round = 0;
index_last_point = 0;

if index_first_point < length(center_spline_array_x) - 70 
    center_last_x_of_window = center_spline_array_x(index_first_point) + windowed_grid_size(1) * ds;%- 0.01; % 69 cm length of window
  
    % calculating index for last point in the window
    
    for i = 1:1:length(left_spline_array_x)

        if left_spline_array_x(i) <= center_last_x_of_window + (0.01 / x_add) && i == length(left_spline_array_x) 
           index_last_point = i;
%            fprintf('index: %g, last_x: %g \n', index_last_point, left_spline_array_x(index_last_point));
%            x_ausgabe5 = sprintf('index: %g, last_x: %f \n', index_last_point, left_spline_array_x(index_last_point));
%            disp(x_ausgabe5);
           break;
        elseif left_spline_array_x(i) <= center_last_x_of_window + (0.01 / x_add) && left_spline_array_x(i+1) >= center_last_x_of_window + (0.01 / x_add)
           index_last_point = i;
%            fprintf('index: %g, last_x: %g \n', index_last_point, left_spline_array_x(index_last_point));
%            x_ausgabe6 = sprintf('index: %g, last_x: %f \n', index_last_point, left_spline_array_x(index_last_point));
%            disp(x_ausgabe6);
           break;
        end
    end

else
    %index of x --> + 70 index
%     index_still_total = 70;
    index_still_over_round = ( center_last_x_of_window - center_spline_array_x(end) ) / 0.01;
%     index_still_over_round = uint8(index_still_over_round);
%     index_still_in_round = index_still_total - index_still_over_round;
%     index_last_point = round(index_still_over_round,0);
     index_last_point = index_still_over_round;
end
    
%% calculating last points of right and left spline at end of window

last_left_spline_point  = [ left_spline_array_s1(index_last_point); left_spline_array_s2(index_last_point)];
last_right_spline_point = [ right_spline_array_s1(index_last_point); right_spline_array_s2(index_last_point)];
% fprintf('last left spline point: \t (%g,%g) \n', last_left_spline_point(1), last_left_spline_point(2));
% x_ausgabe7 = sprintf('last left spline point: \t (%f,%f) \n', last_left_spline_point(1), last_left_spline_point(2));
% disp(x_ausgabe7);
% fprintf('last right spline point: \t (%g,%g) \n', last_right_spline_point(1), last_right_spline_point(2));
% x_ausgabe8 = sprintf('last right spline point: \t (%f,%f) \n', last_right_spline_point(1), last_right_spline_point(2));
% disp(x_ausgabe8);


%% diplay first and last points in plot


if flagWindowed == 1
% % hold on;
% % first points
% plot(center_spline_array_s1(index_first_point), center_spline_array_s2(index_first_point),'bo', 'linewidth', 3);
% plot(first_left_spline_point(1),first_left_spline_point(2),'bo', 'linewidth', 3);
% plot(first_right_spline_point(1),first_right_spline_point(2),'bo', 'linewidth', 3);
% 
% % last points
% plot(center_spline_array_s1(index_last_point), center_spline_array_s2(index_last_point),'ro', 'linewidth', 3);
% plot(last_left_spline_point(1),last_left_spline_point(2),'ro', 'linewidth', 3);
% plot(last_right_spline_point(1),last_right_spline_point(2),'ro', 'linewidth', 3);
end



% last center point
last_center_spline_point = [ center_spline_array_s1(index_last_point), center_spline_array_s2(index_last_point) ];
%% creating target straight

% line([last_left_spline_point(1), last_right_spline_point(1)],[last_left_spline_point(2), last_right_spline_point(2)]);
s1_targetstraight(1,1:end) = linspace(last_left_spline_point(1), last_right_spline_point(1), numberpoints);
s2_targetstraight(1,1:end) = linspace(last_left_spline_point(2), last_right_spline_point(2), numberpoints);


%% plot targetstraight
% if flagWindowed == 1
%     plot(s1_targetstraight, s2_targetstraight, 'yx', 'linewidth', 1);
%     plot(last_left_spline_point(1), last_left_spline_point(2), 'yx', last_right_spline_point(1), last_right_spline_point(2), 'yx', 'linewidth', 2);
% end


%% check targetstraight with vehicleposition
% fprintf('current car position: (%g,%g) \n', s1, s2);
% x_ausgabe9 = sprintf('current car position: (%f,%f) \n', s1, s2);
% disp(x_ausgabe9);

% fprintf('all targetpositions s1: \n');
% x_ausgabe10 = sprintf('all targetpositions s1: \n');
% disp(x_ausgabe10);
% fprintf('%g, ', s1_targetstraight);
% x_ausgabe11 = sprintf('all targetpositions s1: %f, ', s1_targetstraight(1));
% disp(x_ausgabe11);
% fprintf('\nall targetpositions s2: \n');
% x_ausgabe12 = sprintf('\nall targetpositions s2: \n');
% disp(x_ausgabe12);
% fprintf('%g,', s2_targetstraight);
% fprintf('\n', s2_targetstraight);
% x_ausgabe13 = sprintf('all targetpositions s2: %f, ', s2_targetstraight(1));
% disp(x_ausgabe13);


hit_targetstraight = 0;
% for i = 1:1:length(s1_targetstraight)
%     
%     if s1 <= s1_targetstraight(1,i) + 0.02 && s1 >= s1_targetstraight(1,i) - 0.02 && s2 <= s2_targetstraight(1,i) + 0.02 && s2 >= s2_targetstraight(1,i) - 0.02
% %        fprintf('hit_target\n');
%        hit_targetstraight = 1;
%        break;
%     end
% end

 

% fprintf('x: %f \n', x);
% fprintf('x: %f \n', imin1);
% fprintf('index: %g, first_x: %g \n', index_first_point, left_spline_array_x(index_first_point)); 
% fprintf('start left spline point: \t (%g,%g) \n', first_left_spline_point(1), first_left_spline_point(2));
% fprintf('start right spline point: \t (%g,%g) \n', first_right_spline_point(1), first_right_spline_point(2));
% fprintf('index: %g, last_x: %g \n', index_last_point, left_spline_array_x(index_last_point));
% fprintf('index: %g, last_x: %g \n', index_last_point, left_spline_array_x(index_last_point));
% fprintf('last left spline point: \t (%g,%g) \n', last_left_spline_point(1), last_left_spline_point(2));
% fprintf('last right spline point: \t (%g,%g) \n', last_right_spline_point(1), last_right_spline_point(2));
% fprintf('current car position: (%g,%g) \n', s1, s2);
% fprintf('all targetpositions s1: \n');
% fprintf('%g, ', s1_targetstraight);
% fprintf('\nall targetpositions s2: \n');
% fprintf('%g,', s2_targetstraight);
% fprintf('\n', s2_targetstraight);

% fprintf('target: (%g,%g) \n', center_spline_array_s1(index_last_point), center_spline_array_s2(index_last_point));

end

