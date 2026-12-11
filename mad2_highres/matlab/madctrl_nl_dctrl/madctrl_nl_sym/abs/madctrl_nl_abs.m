%**************************************************************************
% File-Name: madctrl_nl_abs.m                                             *
%                                                                         *
%           Symbolisches Kfz-Modell absolutes Koordinatensystem           *
%           (Labormodell)                                                 *
%                                                        (C) Wolfmüller   *
%**************************************************************************

clear all;
clc
%% Projekt:  Parameter
%=====================
global projekt projektlib

projekt = 'madctrl_nl_abs'
projektlib = strcat(projekt,'_lib')
if ~exist(projektlib)
    new_system(projektlib); open_system(projektlib);
    save_system(projektlib, projektlib)
else
    open_system(projektlib);
end

%%
% Fahrzeug: Modell Parameter Vereinbarung (symbolisch)
%=====================================================
syms f_NL g_NL x u y w ym
syms x1 x2 x3 x4 x5 x6 x7 u1 u2
syms delta delta_m delta_b m T k l_r l_f v beta omega J r l
syms B_f B_r C_f C_r D_f D_r T_delta xd
syms P_p_frontaxle_1 P_p_rearaxle_1 P_p_Df P_p_Dr P_p_Cf P_p_Cr
syms P_p_Bf P_p_Br P_p_k P_p_T P_p_m P_p_J P_p_l TN_s1 TN_s2 TN_psi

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
    Ff = P_p_Bf * P_p_Cf * P_p_Df * alphaf;
    Fr = P_p_Br * P_p_Cr * P_p_Dr * alphar; 
%     Ff = P_p_Df * sin(P_p_Cf * atan(P_p_Bf * alphaf));
%     Fr = P_p_Dr * sin(P_p_Cr * atan(P_p_Br * alphar));    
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


%% NL-Zustandsdgln
%----------------------------------------------------------------------
% f7_NL(1,1) =  vc1'
% f7_NL(2,1) =  s1'
% f7_NL(3,1) =  s2'
% f7_NL(4,1) =  psi'
% f7_NL(5,1) =  psi'' = omega'
% f7_NL(6,1) =  vc2'
% f7_NL(7,1) =  x' = vc1    
f7_NL = [ vc1d; s1d; s2d; psid; psidd; vc2d; xd ];
    
% Modell für vc1 < Vc1_min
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

%% NL-Ausgangsglg
%----------------------------------------------------------------------
% Ausgangsfunktionen: Regelgrößen (absolut)
g_NL = [x(2); x(3)];

% Ausgangsfunktionen: Regelgrößen (relativ)
syms P0_1 P0_2 P1_1 P1_2 P2_1 P2_2 P3 vu vn vn0 vd0 rP3
P0 = [P0_1 P0_2 0];     % Punkt P0(s1(N),s2(N)) Ortspunkt Führungsgerade
P1 = [P1_1 P1_2 0];     % Punkt P1(s1(N-1),s2(N-1)) Führungsgerade 1.Punkt
P2 = [P2_1 P2_2 0];     % Punkt P2(s1(N+1),s2(N+1)) Führungsgerade 2.Punkt
P3 = [x(2) x(3) 0];     % Fahrzeugposition P3(s1, s2)

vu = P2-P1;             % Richtungsvektor
vn = [-vu(2) vu(1) 0];  % Normalenvektor
vn0 = vn/norm(vn);      % normierter Normalenvektor  
vd0 = dot(P0, vn0);     % Normalen-Geradenabstand (Sollwert) zum Ursprung
rP3 = dot(P3, vn0);     % Istwert zum Ursprung
dr = vd0 - rP3;         % Abweichung: Sollwert - Istwert
vc1 = x1;

g_NL_rel = [vc1; dr]; % Ausgangsfunktionen: Regelgrößen (rel. System)

g_NLm = [x(2); x(3); x(4)]; % Messfunktionen:     Messgrößen

% Zustandsgleichungen
%--------------------
f7_NL
f7_NL_vmin
g_NL
g_NL_rel
g_NLm

%% Generierung MATLAB Funktionen (Zustandsgleichungen)
matlabFunction(f7_NL, g_NL, 'File', 'nl_kfz7_zgl_matfkt')
matlabFunction(f7_NL_vmin, 'File', 'nl_kfz7_zdgl_vmin_matfkt')
create_matfkt('nl_kfz7_zgl', f7_NL, g_NL)
create_matfkt('nl_kfz7_zdgl_min', f7_NL_vmin)
matlabFunctionBlock(strcat(projektlib,'/nl_kfz7_zgl'), f7_NL, g_NL)

%%
% Linearisiertes Modell (Jakobi-Matrizen: Asym(x(t), u(t), Bsym(x(t), u(t))
%                                         Csym(x(t), u(t), Dsym(x(t), u(t))
%--------------------------------------------------------------------------
[Asym, Bsym, Csym, Dsym] = nl2lin(f7_NL(1:6), g_NL, x(1:6), u)
[Amin, Bmin, Cmin, Dmin] = nl2lin(f7_NL_vmin(1:6), g_NL, x(1:6), u)
%[Arel, Brel, Crel, Drel] = nl2lin(f7_NL(1:6), g_NL_rel, x(1:6), u)
Asym = subs(Asym, u, [zeros(2,1)])
Amin = subs(Amin, u, [zeros(2,1)])
matlabFunctionBlock(strcat(projektlib,'/Asym0'), Asym)
create_matfkt('Asym', Asym)
%Arel = subs(Arel, u, [zeros(2,1)])
%create_matfkt('Arel', Arel)
create_matfkt('Amin', Amin)
matlabFunction(Amin, 'File', 'Amin_matfkt')
%%

% Modellparameter
%----------------
r =abs(sqrt(P_p_l^2/tan(delta^2)+P_p_rearaxle_1^2));
v = sqrt(x(1)^2+x(6)^2)
beta = acos(x(1)/v)
F_rx = P_p_m*(-x(1)/P_p_T+P_p_k/P_p_T*u(1))
% F_f = P_p_Df * sin(P_p_Cf * atan(P_p_Bf * alphaf));
% F_r = P_p_Dr * sin(P_p_Cr * atan(P_p_Br * alphar)); 
F_f = P_p_Bf * P_p_Cf * P_p_Df * alphaf
F_r = P_p_Br * P_p_Cr * P_p_Dr * alphar
F_z = P_p_m*x(1)^2/r
F_rS = (F_f*P_p_frontaxle_1+F_r*P_p_rearaxle_1)/(P_p_rearaxle_1+P_p_frontaxle_1)
F_fStat = P_p_rearaxle_1/((P_p_frontaxle_1+P_p_rearaxle_1)*cos(delta))*x(5)*P_p_m*v*cos(beta)
F_rSTat = P_p_frontaxle_1/(P_p_frontaxle_1+P_p_rearaxle_1)*x(5)*P_p_m*v*cos(beta)

%%  Generierung MATLAB Funktionen (Fahrzustand Fahrzeug)
create_matfkt('radius', r)                       % Kurvenradius
create_matfkt('lenkwi_radius', delta, r)         % Lenkwinkel, Kurvenradius
create_matfkt('f_z', F_z, F_rS)                  % Zentrifugalkraft
create_matfkt('beta', v, beta)                   


%% Analyse
%==========================================================================
% Steuerbarkeit
%--------------
[Q_St, n_St] = ctrb_sym(Asym, Bsym)         % Prüfung der Steuerbarkeit
%[Q_St_rel, n_St_rel] = ctrb_sym(Arel, Brel) % Prüfung der Steuerbarkeit

%%
% Beobachtbarkeit
%----------------
f_NL_Beo = f7_NL(1:6)
[A_Bsym, B_Bsym, C_Bsym, D_Bsym] = nl2lin(f_NL_Beo, g_NLm, x(1:6), u)
[Q_Beo, n_Beo] =obsv_sym(A_Bsym, C_Bsym)   % Prüfung der Beobachtbarkeit

%% Reglersynthese
%=================
% NL-Entkopplungszustandsregler (Modell_1: abs. Koordinaten)
%-----------------------------------------------------------
r_nl = nl_entkopplung(f7_NL(1:6), g_NL, x(1:6), u, w)   
r_nl = subs(r_nl,[u1, u2],[0, 0])           % Reglerbetriebspunkt u=[0;0]
matlabFunctionBlock(strcat(projektlib,'/nl_ekreg'), r_nl);
create_matfkt('nl_ekreg', r_nl);
%%
% Entkopplungsregler mit Störgrößenunterdrückung
r_nlz = nl_piz_ekreg(f7_NL(1:6), g_NL, x(1:6), u, w)
r_nlz = subs(r_nlz,[u1, u2],[0, 0])         % Reglerbetriebspunkt u=[0;0]
create_matfkt('nl_ekregz', r_nlz);

%%
% NL-Entkopplungsregler (Modell_2: rel. Koordinaten)
%-----------------------------------------
%r_nl_rel = nl_entkopplung(f7_NL(1:6), g_NL_rel, x(1:6), u, w) 
%r_nl_rel = subs(r_nl_rel,[u1, u2],[0, 0])   % Reglerbetriebspunkt u=[0;0]
%matlabFunctionBlock(strcat(projektlib,'/nl_ekreg_rel'), r_nl_rel);
%create_matfkt('nl_ekreg_rel', r_nl_rel)
%%
% Entkopplungsregler mit Störgrößenunterdrückung
%r_nlz_rel = nl_piz_ekreg(f7_NL(1:6), g_NL_rel, x(1:6), u, w)
%r_nlz_rel = subs(r_nlz_rel,[u1, u2],[0, 0]) % Reglerbetriebspunkt u=[0;0]
%create_matfkt('nl_ekregz_rel', r_nlz_rel);


%% Dynamik des geschlossenen Regelsystems (Modell_1)
%---------------------------------------------------
f6_NL = subs(f7_NL(1:6), u, r_nl)
[Ag_sym, Bg_sym, Cg_sym, Dg_sym] = nl2lin(f6_NL, g_NL, x(1:6), w)
create_matfkt('Ag_sym', Ag_sym)

%% Dynamischer Gleichgewichtszustand des geschlosenen Regelsystems
%-----------------------------------------------------------------
% Geradeausfahrt mit vc1 = 1m/s in x1-Richtung im Nullpunkt:
% ==> x1=0, x2=0, psi=0, psi'=0, vc2=0
x10 = [vc1; 0; 0; 0; 0; 0]
x10 = [sym('vc1');sym(zeros(5,1))]

fg_NL = subs(f7_NL(1:6), u, r_nl)    % NL-DGL geschlossener RK
fg_NL = subs(fg_NL, x(1:6), x10)     % NL-DGL am Dynam. Betriebspunkt
fg_NL = subs(fg_NL, w, [w(1);0])     % NL-DGL in x-Richtung

% w1-Führungsgrößen Vorlauf auf der Zeitachse
TVw1 = solve(fg_NL(1)==0, sym('w1')) % TVw1 als stat_Lsg der 1.NL-DGL == 0
create_matfkt('TVw1', TVw1)          % TVw1 Matlab-Fcn

% Geradeausfahrt mit vc1 = 1m/s in x2-Richtung im Nullpunkt:
% ==> x1=0, x2=0, psi=pi/2, psi'=0, vc2=0
x20 = [vc1; 0; 0; pi/2; 0; 0]
x20 = [sym('vc1');sym(zeros(5,1))]
x20(4) = pi/2
fg_NL = subs(f7_NL(1:6), u, r_nl)    % NL-DGL geschlossener RK
fg_NL = subs(fg_NL, x(1:6), x20)     % NL-DGL am Dynam. Betriebspunkt
fg_NL = subs(fg_NL, w, [0;w(2)])     % NL-DGL in x-Richtung

% w2-Führungsgrößen Vorlauf auf der Zeitachse
TVw2 = solve(fg_NL(1)==0, sym('w2')) % TVw2 als stat_Lsg der 1.NL-DGL == 0
create_matfkt('TVw2', TVw2)          % TVw2 Matlab-Fcn


%% Beobachtersynthese
%=====================
%% Beobachter mit s_1, s_2, Gierwinkel psi als Messfunktion
uL = [sym('uL1'); sym('uL2'); sym('uL3'); sym('uL4');...
     sym('uL5'); sym('uL6')]                 % Beobachter L-Eingangsgröße
f_NL_Beo = f7_NL(1:6) + uL
matlabFunction(f_NL_Beo, g_NLm, 'File', 'nl_kfz6_beo3_matfkt')
create_matfkt('nl_kfz6_beo3', f_NL_Beo, g_NLm)
matlabFunctionBlock(strcat(projektlib,'/nl_kfz6_beo3'), f_NL_Beo, g_NLm);

%% Beobachterentwurf
% L = mimo_polvorgabe_sym(A_Bsym', C_Bsym')'

%% NL-Dynamischer Entkopplungsregler
f_NL = f7_NL(1:6)
% absolutes Koordinatensystem
%----------------------------
[dr_w, r_zekreg, dw_Beo, z_Beo, g_NL_Beo, f_NL_Beo, f_NL_zBeo] = ...
                          nl_piz_beo_ekreg(f_NL, g_NL, g_NLm, x(1:6), u, w)
matlabFunctionBlock(strcat(projektlib,'/nl_ekreg_zbeo'), ...
             dr_w, r_zekreg, dw_Beo, z_Beo, g_NL_Beo, f_NL_Beo, f_NL_zBeo);
%%                          
% relatives Koordinatensystem
%----------------------------
%[dr_w_rel, r_zekreg_rel, dw_Beo, z_Beo, g_NL_Beo, f_NL_Beo, f_NL_zBeo] = ...
%                      nl_piz_beo_ekreg(f_NL, g_NL_rel, g_NLm, x(1:6), u, w)
%matlabFunctionBlock(strcat(projektlib,'/nl_ekreg_zbeo_rel'), ...
%     dr_w_rel, r_zekreg_rel, dw_Beo, z_Beo, g_NL_Beo, f_NL_Beo, f_NL_zBeo);                         
%%
matlabFunction(Asym, C_Bsym, 'File', 'nl_kfz6_beo3_AC_matfkt')
create_matfkt('nl_kfz6_beo3_AC', Asym, C_Bsym)
matlabFunctionBlock(strcat(projektlib,'/nl_kfz6_beo3_AC'), Asym, C_Bsym);

%% Zustands-Rekonstruktionsfilter: NL-Reales Differenzierfilter 3.Ordnung
%========================================================================
uF = [sym('uF1'); sym('uF2'); sym('uF3')];           % Eingangsgröße
xF = [sym('xF1'); sym('xF2'); sym('xF3')];           % Zustandsgrößengröße
% Zustandsdifferenzialgleichungen
%--------------------------------
f_F = [(uF(1)-xF(1))/TN_s1; (uF(2)-xF(2))/TN_s2 ; (uF(3)-xF(3))/TN_psi]
% Ausgangsgleihungen
%-------------------
g_F =[sqrt(((uF(1)-xF(1))/TN_s1)^2+((uF(2)-xF(2))/TN_s2)^2); uF(1); ...
    uF(2); uF(3); (uF(3)-xF(3))/TN_psi; (uF(3)-xF(3))/TN_psi* ...
    P_p_rearaxle_1^2/P_p_l]

create_matfkt('nl_zr_filter', g_F, f_F);
matlabFunction(g_F, f_F, 'File', 'nl_zr_filter_matfkt')
matlabFunctionBlock(strcat(projektlib,'/nl_zr_filter'), g_F, f_F);

fprintf('Reglerentwurf ==> ENDE')
%=======   E N D E  -  Programm   =========================================
