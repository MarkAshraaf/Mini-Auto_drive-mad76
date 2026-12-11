% test shortestpath_dubins

clear variables;
sa = [ 0 ; 0]; % start point [ m ]
psia = pi; % start orientation [ rad ]
r = 0.25; % smallest turning radius [ m ] approx 99mm/tand(22°)
sc = [ 1 ; -0.1 ]; % goal point [ m ]

figure(1), clf;
shortestpath_dubins_r(sa, psia, sc, r);
shortestpath_dubins_r(sa, psia, sc, -r);

function shortestpath_dubins_r(sa, psia, sc, r)
[ dpsi, sb, xab, xbc, valid ] = shortestpath_dubins(sa, psia, sc, r);
x = xab + xbc;
subplot(1, 2, (r < 0) + 1);
title(['valid=' num2str(valid) ' xab=' num2str(xab) ' xbc=' num2str(xbc) ' x=' num2str(x)]);
xlabel('s1 / m');
ylabel('s2 / m');
draw_circle(sa, psia, r, dpsi);
hold on;
grid on;
line([ sb(1) , sc(1) ], [ sb(2) , sc(2) ], 'Color', 'g');
plot(sa(1), sa(2), 'bx');
plot(sb(1), sb(2), 'gx');
plot(sc(1), sc(2), 'rx');
legend('circle', 'straight', 'sa', 'sb', 'sc');
axis equal;
end

function draw_circle(sa, psia, r, dpsi)
sm = sa + r * [ -sin(psia) ; cos(psia) ]; % center point
if dpsi >= 0
    psi = psia:pi/180:(psia+dpsi);
else
    psi = psia:-pi/180:(psia+dpsi);
end
s = sm - r * [ -sin(psi) ; cos(psi) ];
line(s(1,:), s(2,:), 'Color', 'b');
end