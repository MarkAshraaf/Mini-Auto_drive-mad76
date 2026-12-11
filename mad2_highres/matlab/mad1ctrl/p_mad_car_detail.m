%%
%% Detailed derivation of longitudinal dynamics
%%

clear variables;

%% motor data identified by Thierer / Heining
R = 0.8; % [ V/A ]
L = 266e-6; % [ V*s / A ]
cn = 7140; % [ 1 / (min*V) ]
cm = 1 / (2*pi*cn/60); % [ N*m / A ]
umax = 4 * 0.6; % [ V ]
r = 24.5e-3 / 2; % [ m ]
m = 174e-3; % [ kg ]

k = 2.51; % [ m/s ] = 8dB
T = 316e-3; % [ s ] log10(1/T) = 0.5

ug = r*umax / (cm*k);
mtot = T * cm^2*ug^2 / (R*r^2);
Jr = r^2 * (mtot - m);

%% appoximate motor data
R = 1;
L = 316e-6;
cm = 0.001;
r = 12e-3;
ug = 12;
mtot = 3.16;
umax = 2.51;
T = R*r^2*mtot/(cm^2*ug^2);
k = r*umax/(cm*ug);
Jm = 3.35e-9; % [ kg*m^2 ]

T2 = sqrt(L*Jm)/cm;
T1 = R*Jm/cm^2;
D = T1 / (2*T2);