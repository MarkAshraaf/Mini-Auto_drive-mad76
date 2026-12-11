%%
%% Mini-Auto-Drive MAD76
%%
%% Analyze speed characteristics
%%
%% Copyright (C) 2017-2026, Frank Traenkle
%%
%% frank.traenkle@hs-heilbronn.de, Hochschule Heilbronn, Germany
%%

P_p = P_p(1);
u = linspace(P_p.un_min, P_p.un_max);
us = (u < -P_p.karr(1)) .* (u+P_p.karr(1)) + (u > P_p.karr(1)) .* (u-P_p.karr(1));
v = polyval([fliplr(P_p.karr(2:4)) 0 ], us);
figure(2); clf;
plot(u, us);
hold on;
plot(u, v); 
xlabel('u'); ylabel('v / m/s'); grid on;