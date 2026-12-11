clear variables;

% rear
% P_p_Br = 0.0014;
% P_p_Cr = 16.398;
% P_p_Dr = 135.9653;
% P_p_Er = 0;
P_p_Br = 0.7;
P_p_Cr = 2;
P_p_Dr = 2.5;
P_p_Er = -0.05;

% front
% P_p_Bf = 0.025;
% P_p_Cf = 114.3442;
% P_p_Df = 0.8136;
% P_p_Ef = 0;
P_p_Bf = 0.7;
P_p_Cf = 2;
P_p_Df = 2;
P_p_Ef = -0.1;

% test
B1 = 0.7;
C1 = 2;
D1 = 2;
E1 = -0.1;

a = linspace(-pi/2, pi/2, 200);
Fr = pac(a, P_p_Br, P_p_Cr, P_p_Dr, P_p_Er);
Ff = pac(a, P_p_Bf, P_p_Cf, P_p_Df, P_p_Ef);
F1 = pac(a, B1, C1, D1, E1);
figure(1); clf; plot(a, Fr, a, Ff, a, F1); grid on; legend('Fr', 'Ff', 'F1');

function F = pac(a, B, C, D, E)
F = D * sin(C * atan(B * (1 - E) * a - E * atan(B * a)));
end