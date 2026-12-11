
%**************************************************************************
% File-Name: Kfz_s7_7_oval_par.m                                          *
%            Magnetfeld Labormodell Parameter                             *
%                                                         (C) Wolfmüller  *
%**************************************************************************

%%
%###########
% Parameter
%###########

% Führungsgrößen
%----------------
v0 = 1;             % Geschwindigkeit für Daten-Generator
vmax = v0;          % Sollgeschwindigkeit
dr0 = 0;            % Sollabstand von Sollspur

%load P_w_points;   % Referenzline einlesen
                    % P_w_points(1,:) --> Zeitvektor
                    % P_w_points(2,:) --> s1(t)  x-Achse (absolut)
                    % P_w_points(3,:) --> s2(t)  y-Achse (absolut)

% Datenvektoren der Fahrspur laden
%---------------------------------
load my_s_oval;
%load my_s_oval10;
%my_s_oval = my_s_oval10;
s1_data = my_s_oval.s1;
s2_data = my_s_oval.s2;
z_s1_data = my_s_oval.z_s1;
z_s2_data = my_s_oval.z_s2;
z_dr_data = my_s_oval.z_dr;
z_dv_data = my_s_oval.z_dv;

N_data = length(s1_data);     % Index-Variable Ringpuffer für Führungsgröße
                              %                            N[1..length(s1)]
% Simulationszeit für einen kompletten Zyklus
Tsim = my_s_oval.time(length(my_s_oval.time));

plot(s1_data,s2_data);
disp('mean ds');
ds=sqrt(diff(s1_data).^2+diff(s2_data).^2);
mean(ds)


                  % Sample time of simulation
%P_dt = 2e-3;
 P_p_uTt=0;
 P_p_delta_Tt=0;
% P_p_uTt=60e-3;
% P_p_delta_Tt=60e-3;

%% Ctrl - Variables
%-------------------
ctrl_dir = uint8(0);       % Drive Direction:
%                                       0 -> Counterclockwise (default)
%                                       1 -> Clockwise
                   
ctrl_zy = uint8(0);        % Disturbance at Output y:
%                                                0 -> OFF (default)
%                                                1 -> ON
                   
ctrl_zctrl = uint8(0);     % Disturbance Rejection:
%                                                0 -> OFF (default)
%                                                1 -> ON zy-Rejection
%                                                2 -> ON e-Rejection                   
                   
ctrl_x = uint8(2);         % State Space Vektor select:
%                                               1 -> Diff. Filter (default)
%                                               2 -> NL-Observer
%                                               3 -> NL-Predictor
                   
ctrl_type = uint8(0);      % Contoller Type:
%                                               0 -> abs. Control (default)
%                                               1 -> rel. Control
 
P_Drive = CarInputsCmdHalt;
%P_Drive = CarInputsCmdForward;
%CarInputsCmdForward = uint8(0); % Car/Model state:
%                                               0 -> Reset
%                                               1 -> Drive (default)
%                                               2 -> Active Stop



%ManeuverTypeCharge = uint8(2); 
%ManeuverTypeHalt = uint8(0); 
%ManeuverTypePark = uint8(1); 
%ManeuverTypePathFollow = uint8(3);

%load MANEUVER
%load SPLINE
%load CAROUTPUTS
%load CARINPUTS
%%
% Systemparameter
%----------------
n = 6;             % Systemordnung
p = 2;             % Anzahl der Eingänge
q = 2;             % Anzahl der Ausgänge

l_r = 49e-3;       % Vorderachsabstand  /[m]
l_f = 50e-3;       % Hinterachsabstand  /[m]
l = 99e-3;         % Radstand  / [m]

m = P_p_m;         % Masse  /[kg]
J = P_p_J;         % Massenträgheitsmoment  /[kg m^2]
Tt = P_p_uTt; %-> fehlerhaft, aber nicht genutzt 40e-3;        % Totzeit  /[s]
T = P_p_T;% -> fehlerhaft aber nicht genutzt  800e-3;        % Zeitkonstante Längsgeschwindigkeit  /[s]
k = P_p_k;          % Verstärkungsfaktor Längsbewegung  /[m/s]

% Reifenparameter
B_f = P_p_Bf;
B_r = P_p_Br;
C_f = P_p_Cf;
C_r = P_p_Cr;
D_f = P_p_Df;
D_r = P_p_Dr;

uTt = 0;                           % Totzeit Motor Stellgröße /[ms]
P_p_un_friction_neg = 0;           % Start Totzone Motor Stellgröße
P_p_un_friction_pos = 0;           % Ende Totzone Motor Stellgröße
delta_Tt = P_p_uTt*1e3; %0;                      % Totzeit Lenkwinkel Stellgröße /[ms]
delta_max = P_p_delta_max/pi*180;  % Lenkwinkelbegrenzung
camera_Tt = 0;                     % Totzeit Camera Signale /[ms]


% Lenkwinkelparameter
%--------------------
% delta = delta_b + delta_m * u(2)     Lenkwinkekgleichung
delta_b = 0.64*pi/180;    % Lenkwinkelkonstante
delta_b = 0;
delta_m = 38*pi/180;      % Lenkwinkelgradient  
T_delta = 50e-3;          % Zeitkonstante Lenkwinkel /[s]
%T_delta = 50e-3/2;

% Festlegung des Betriebspunktes  (Ruhelage)
%--------------------------------------------
yB(1)=0;
yB(2)=0;

% Regler Parameter (absolut Regelung)
%------------------------------------
% Pole  1.Untersystem 2.Ordnung:  s1 - Position
p11 = -20;
p12 = -20;
p1_I = -3;

% Pole  2.Untersystem 2.Ordnung:  s2 - Position
p21 = -20;
p22 = -20;
p2_I = -3;

% Regler Parameter (relativ Regelung)
%------------------------------------
% Pol  1.Untersystem 1.Ordnung:  Geschwindigkeit v
p1_r = -20;


% Pole  2.Untersystem 2.Ordnung:  dr - Abweichung von Sollspur
p21_r = -20;
p22_r = -20;

% Beobachter Parameter
%----------------------
% Beobachter Pole  1.Untersystem:  s1^ - Position
k_Beo = 1.0;
pB11 = k_Beo*p11;
pB12 = k_Beo*p12;
% Beobachter Pole  2.Untersystem:  s2^ - Position
pB21 = k_Beo*p21;
pB22 = k_Beo*p22;

% Beobachter Parameter
%---------------------
% NL-Beobachter Pole
P_Beo =[p11; p12-1; p21-2; p22-3; p11-4; p11-5];

% Differenzierfilter Parameter
%---------------------------------
TN_s1 = 50e-3;
TN_s2 = TN_s1;
TN_psi = TN_s1;

%%% Simulationsparameter
%-----------------------
% Anfangszustände
% Fahrtrichtung gegen Uhrzeigersinn: Gearwinkel psi(0) = -pi/2
%x0_0=[1; s1_data(1); s2_data(1); -pi/2; 0; 0; 0]; % Anfangszustand x(0) = x0
x0_0=[1; s1_data(1); s2_data(1); -pi/2; 0; 0; 0]; % Anfangszustand x(0) = x0
x0_0_Beo = x0_0(1:6);
x0_0_Diff = x0_0(2:4);
P_p_xvec0 = x0_0;

% Fahrtrichtung im Uhrzeigersinn: Gearwinkel psi(0) = +pi/2
%x0_1=[1; s1_data(1); s2_data(1); pi/2; 0; 0; 0]; % Anfangszustand x(0) = x0
x0_1=[1; s1_data(1); s2_data(1); pi/2; 0; 0; 0]; % Anfangszustand x(0) = x0
x0_1_Beo = x0_1(1:6);
x0_1_Diff = x0_1(2:4);

x0 = x0_0;
xvec0 = x0_0;
if ctrl_dir == 1
    x0 = x0_1;
    xvec0 = x0_1;
end

x0_Diff = [0; 0; 0];

xmax=[1.6; 3; 1.9; inf; 5; 1; inf];    % max. Zustandsvektor
xmin=[-1; 0; 0; -inf; -5; -1; 0];      % min. Zustandsvektor
xmax_Beo = xmax(1:6);                  % max. Schätzvektor      
xmin_Beo = xmin(1:6);                  % min. Schätzvektor 
xmax_Diff = xmax(1:6);                 % max. Zustand ZR-Filter 
xmin_Diff = xmin(1:6);                 % min. Zustand ZR-Filter 
umax(1) = 1.0;                         % pos. max. Geschwindigkeit
umax(2) = 1.0;                         % pos. max. Lenkwinkel
umin(1) = -1.0;                        % neg. max. Geschwindigkeit
umin(2) = -1.0;                        % neg. max. Lenkwinkel

v_min = 0.15;                          % min Geschwindigkeit
    
% **********  E N D E  ****************************************************