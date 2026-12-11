clear all
clc
clf

% MAD Parameter
Bf = 0.0250; 
Cf = 114.3442; 
Df = 0.8136;
Ef = 0.2;

% MAD Parameter
Br = 0.0014; 
Cr = 16.398; 
Dr = 135.9653;
Er = 0.2;

% Schlupfwinkel 
sideSlipAngle = -1:0.01:1;

% Reifenkräfte 
Ff = Df*sin(Cf*atan(Bf*(1-Ef)*sideSlipAngle) + Ef*atan(Bf*(sideSlipAngle)));
Fvf = Df*sin(Cf*atan(Bf*sideSlipAngle));
Fr = Dr*sin(Cr*atan(Br*(1-Er)*sideSlipAngle) + Er*atan(Br*(sideSlipAngle)));
Fvr = Dr*sin(Cr*atan(Br*sideSlipAngle));

% Approximation
Fra = Br*Cr*Dr*sideSlipAngle - (Br*Br*Br*Cr*Dr*(2+Cr*Cr)*sideSlipAngle.*sideSlipAngle.*sideSlipAngle)/factorial(3);
Ffa = Bf*Cf*Df*sideSlipAngle - (Bf*Bf*Bf*Cf*Df*(2+Cf*Cf)*sideSlipAngle.*sideSlipAngle.*sideSlipAngle)/factorial(3);

% Ausgabe
figure(1); 
plot(sideSlipAngle,Fr); 
hold on; 
plot(sideSlipAngle,Fvr); 
plot(sideSlipAngle,Fra);
hold off;  
legend('Modell nach Pacejka','Vereinfachung','Approximation'); 
grid on;
% axis([-1 1 -1.2 1.2]);
title('Reifenmodell nach Hans B. Pacejka Rear');
xlabel('Schräglaufwinkel \alpha_r [rad]'); 
ylabel('Seitenkraft F [N]');

% Ausgabe
figure(2); 
plot(sideSlipAngle,Ff); 
hold on; 
plot(sideSlipAngle,Fvf);
plot(sideSlipAngle,Ffa);
hold off;  
legend('Modell nach Pacejka','Vereinfachung','Approximation'); 
grid on;
% axis([-1 1 -1.2 1.2]);
title('Reifenmodell nach Hans B. Pacejka Front');
xlabel('Schräglaufwinkel \alpha_f [rad]'); 
ylabel('Seitenkraft F [N]');
