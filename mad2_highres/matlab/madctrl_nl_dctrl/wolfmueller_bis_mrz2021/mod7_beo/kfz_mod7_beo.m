%**************************************************************************
% File-Name: kfz_mod7_beo.m                                               *
%                                                                         *
%           Symbolisches Kfz-Modell (Labormodell)                         *
%                                                        (C) Wolfmüller   *
%**************************************************************************

clear all;
clc
%%
% Parameter
%============

syms f_NL g_NL x u y w ym                      % Symbol. Parameter
syms x1 x2 x3 x4 x5 x6 x7 u1 u2
syms delta delta_m delta_b m T k l_r l_f v beta omega J r l
syms B_f B_r C_f C_r D_f D_r T_delta xd
syms P_p_frontaxle_1 P_p_rearaxle_1 P_p_Df P_p_Dr P_p_Cf P_p_Cr
syms P_p_Bf P_p_Br P_p_k P_p_T P_p_m P_p_J P_p_l

x=[sym('x1'); sym('x2'); sym('x3');...
   sym('x4'); sym('x5'); sym('x6'); sym('x7')]; % Zustandsvektor
u=[sym('u1'); sym('u2')];                       % Eingangsgröße
y=[sym('y1'); sym('y2')];                       % Ausgangsgröße
w=[sym('w1'); sym('w2')];                       % Ausgangsgröße
n=length(x);                                    % Systemordnung
p=length(u);                                    % Anzahl der Eingänge
q=length(y);                                    % Anzahl der Ausgänge
yB=[sym('yB1'); sym('yB2')];                    % Ausgangsbetriebspunkt
ym=[sym('ym1'); sym('ym2'); 'ym3'];             % Ausgangsbetriebspunkt

%% Modellbildung
% Nichtlineares Zustandsraum-Modell
%==================================
% NL-Zustandsdgl    x'= f_NL(x,u,t)
% NL-Ausgangsglg    y = g_NL(x,u,t)
% x1=vc1, x2=s_1, x3=s_2, x4=psi, x5=omega, x6=vc2, x7=x
% y1=s1, y2=s2
%-------------------------------------------------------------

vc1 = x(1);
psi = x(4);
psid = x(5);
vc2 = x(6);
delta = u(2);

%% Modell für vc1 > Vc1_min
    spsi = sin(psi);
    cpsi = cos(psi);
    sdelta = sin(delta);
    cdelta = cos(delta);
%%    
    % wheel slip angles
    alphaf = -atan2(vc2 + P_p_frontaxle_1 * psid, vc1) + delta;
    alphar = -atan2(vc2 - P_p_rearaxle_1 * psid, vc1);
    % wheel forces
    Ff = P_p_Df * sin(P_p_Cf * atan(P_p_Bf * alphaf));
    Fr = P_p_Dr * sin(P_p_Cr * atan(P_p_Br * alphar));    
    % logitudinal dynamics (momentum balance)
    vc1d = (-Ff * sdelta + P_p_m * vc2 * psid) / P_p_m ...
            - vc1/P_p_T + P_p_k/P_p_T * u(1);
    % kinematics
    s1d = vc1 * cpsi - vc2 * spsi;
    s2d = vc1 * spsi + vc2 * cpsi;
    % rotational dynamics (moment of momentum balance)
    psidd = (Ff * P_p_frontaxle_1 * cdelta - Fr * P_p_rearaxle_1) / P_p_J;
    % lateral dynamics (momentum balance)
    vc2d = (Ff * cdelta + Fr - P_p_m * vc1 * psid)/P_p_m;
    % driven arc length of rear axle center
    xd = vc1;

f7_NL = [ vc1d; s1d; s2d; psid; psidd; vc2d; xd ];
    
%% Modell für vc1 < Vc1_min
    a = P_p_rearaxle_1;
    l = P_p_l;
    spsi = sin(psi);
    cpsi = cos(psi);
    tdelta = tan(delta);
    vc2 = a/l * vc1 * tdelta;
    vc1d = (-vc1 + P_p_k * u(1)) / P_p_T;
    s1d = vc1 * cpsi - vc2 * spsi;
    s2d = vc1 * spsi + vc2 * cpsi;
    psid = vc1 / l * tdelta;
    psidd = 0;
    vc2d = 0 ;
    xd = vc1;
    
f7_NL_vmin = [ vc1d; s1d; s2d; psid; psidd; vc2d; xd ];

%----------------------------------------------------------------------  
% NL-Zustandsdgln
%----------------------------------------------------------------------
% f7_NL(1,1) =  vc1'
% f7_NL(2,1) =  s1'
% f7_NL(3,1) =  s2'
% f7_NL(4,1) =  psi'
% f7_NL(5,1) =  psi'' = omega'
% f7_NL(6,1) =  vc2'
% f7_NL(7,1) =  x' = vc1


%%
% NL-Ausgangsglg
%----------------------------------------------------------------------
syms P0_1 P0_2 P1_1 P1_2 P2_1 P2_2 P3 vu vn vn0 vd0 rP3

P0 = [P0_1 P0_2 0];     % Punkt P1(s1(N-1),s2(N-1)) Ortspunkt Führungsgerade
P1 = [P1_1 P1_2 0];     % Punkt P1(s1(N-1),s2(N-1)) Führungsgerade 1.Punkt
P2 = [P2_1 P2_2 0];     % Punkt P2(s1(N+1),s2(N+1)) Führungsgerade 2.Punkt
P3 = [x(2) x(3) 0];     % Fahrzeugposition P3(s1, s2)

vu = P2-P1;             % Richtungsvektor
vn = [-vu(2) vu(1) 0];  % Normalenvektor
vn0 = vn/norm(vn);      % normierter Normalenvektor  
vd0 = dot(P0, vn0);     % Normalen-Geradenabstand (Sollwert) zum Ursprung
rP3 = dot(P3, vn0);     % Istwert Ursprung
dr = vd0 - rP3;         % Abweichung: Sollwert - Istwert
vc1 = x1;

g_NL = [x(2); x(3)];         % Ausgangsfunktionen: Regelgrößen
g_NL_rel = [vc1; dr];        % Ausgangsfunktionen: Regelgrößen (rel. System)
g_NLm = [x(2); x(3); x(4)];  % Messfunktionen:     Messgrößen
f7_NL
f7_NL_vmin
g_NL_rel
g_NLm

%%
matlabFunction(f7_NL, 'File', 'NL_Kfz7_Zdgl')
matlabFunction(f7_NL_vmin, 'File', 'NL_Kfz7_Zdgl_vmin')
create_matfkt('NL_Kfz7_Zdgl_matfkt', f7_NL)
create_matfkt('NL_Kfz7_Zdgl_min_matfkt', f7_NL_vmin)

%%
% Modellparameter
%----------------
r =abs(sqrt(P_p_l^2/tan(delta^2)+P_p_rearaxle_1^2));
v = sqrt(x(1)^2+x(6)^2)
beta = acos(x(1)/v)
F_rx = P_p_m*(-x(1)/P_p_T+P_p_k/P_p_T*u(1))
F_f = P_p_Df*sin(P_p_Cf*atan(P_p_Bf*alphaf))
F_r = P_p_Dr*sin(P_p_Cr*atan(P_p_Br*alphar))
F_z = P_p_m*x(1)^2/r
F_rS = (F_f*P_p_frontaxle_1+F_r*P_p_rearaxle_1)/(P_p_rearaxle_1+P_p_frontaxle_1)
F_fStat = P_p_rearaxle_1/((P_p_frontaxle_1+P_p_rearaxle_1)*cos(delta))*x(5)*P_p_m*v*cos(beta)
F_rSTat = P_p_frontaxle_1/(P_p_frontaxle_1+P_p_rearaxle_1)*x(5)*P_p_m*v*cos(beta)

%%
create_matfkt('Radius', r)                       % Kurvenradius
create_matfkt('Lenkwi_Radius', delta, r)         % Lenkwinkel, Kurvenradius
create_matfkt('F_z', F_z, F_rS)                  % Zentrifugalkraft
create_matfkt('beta', v, beta)                   

%%
% Linearisiertes Modell (Jakobi-Matrizen: Asym(x(t), u(t), Bsym(x(t), u(t))
%                                         Csym(x(t), u(t), Dsym(x(t), u(t))
%--------------------------------------------------------------------------
[Asym, Bsym, Csym, Dsym] = nl2lin(f7_NL(1:6), g_NL, x(1:6), u, y)
[Arel, Brel, Crel, Drel] = nl2lin(f7_NL(1:6), g_NL_rel, x(1:6), u, y)

%%
% Beobachtermodell
%-----------------
%% Beobachter mit s_1, s_2, Gierwinkel psi als Messfunktion
uL = [sym('uL1'); sym('uL2'); sym('uL3'); sym('uL4');...
     sym('uL5'); sym('uL6')]                 % Beobachter L-Eingangsgröße
f_NL_Beo = f7_NL(1:6) + uL
matlabFunction(f_NL_Beo, g_NLm, 'File', 'NL_Kfz6_Beo3_matfkt')

% Beobachtermodell: Jakobi-Matrizen
%-----------------------------------
[A_Bsym, B_Bsym, C_Bsym, D_Bsym] = nl2lin(f_NL_Beo, g_NLm, x(1:6), u, ym)


%% Analyse
%==============
% Beobachtbarkeitbarkeit
%-----------------------
[Q_Beo, n_Beo] = rt2obsv(A_Bsym, C_Bsym)       % Beobachtbarkeit

%% Beobachtersynthese
%=====================
% Beobachterentwurf
L = nl_place_sym(Asym', Csym')';

%=======   E N D E  -  Programm   =========================================
