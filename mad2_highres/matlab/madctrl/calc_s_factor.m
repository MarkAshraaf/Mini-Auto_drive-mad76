function [s_factor] = calc_s_factor(left_bound, right_bound)


s_factor = zeros(2,1);
if left_bound(1) > right_bound(1)
    s_factor(2) = -1;
elseif left_bound(1) < right_bound(1)
    s_factor(2) = 1;
else
    s_factor(2) = 0;
end
if left_bound(2) > right_bound(2)
    s_factor(1) = 1;
elseif left_bound(2) < right_bound(2)
    s_factor(1) = -1;
else
    s_factor(1) = 0;
end

end

