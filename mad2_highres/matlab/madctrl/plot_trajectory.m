function ret = plot_trajectory(breakslen, points, num_points)
%PLOT_TRAJECTORY Plot planned local trajectory to the main simulation window.
%   Function called from simulink to planned local trajectory to the simulation
% window.
ret = 0;
breakslen = int16(breakslen);

persistent trajectory_patch

points = reshape(points, [3, num_points]);
x_array = points(2, 1:breakslen);
y_array = points(3, 1:breakslen);
y_array(end) = NaN;

if isempty(trajectory_patch)
    trajectory_patch = patch(x_array, y_array, 'magenta', 'EdgeColor', 'magenta');
else
    set(trajectory_patch, 'XData', x_array);
    set(trajectory_patch, 'YData', y_array);
end
end

