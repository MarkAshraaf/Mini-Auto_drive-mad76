function y = e6_make_psi_continuous(x)
lap = 0;
y = zeros(1, length(x));
for i=1:length(x)
    if i>1
        if x(i) - x(i-1) > pi
            lap = lap - 1;
        elseif x(i) - x(i-1) < -pi
            lap = lap + 1
        end
    end
    y(i) = x(i) + 2*pi*lap;
end