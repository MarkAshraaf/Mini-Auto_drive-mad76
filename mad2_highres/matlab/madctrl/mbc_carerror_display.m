function ret = mbc_carerror_display(s1, s2, P11, P12, P21, P22)
persistent axes;

figure(1);

if isempty(axes)
    axes = [ line([ -0.1 0.1 ], [ 0 0 ], 'Color', 'w'), ...
        line([ 0 0 ], [ -0.1 0.1 ], 'Color', 'w') ];
end

s = [ s1, s1; s2, s2 ];
P = [ P11, P12; P21, P22 ];
[ v, e ] = eig(P);
s1 = s - v * e;
s2 = s + v * e;
for i = 1:2,
    set(axes(i), 'XData', [ s1(1,i); s2(1,i) ], ...
        'YData', [ s1(2,i); s2(2,i) ] );
end

ret = [ e(1,1); e(2,2) ];
end