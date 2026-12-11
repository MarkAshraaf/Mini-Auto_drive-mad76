%**************************************************************************
%* [dr_w, r, dw_Beo, z_Beo, g_NL_Beo, f_NL_Beo, f_NL_zBeo] = ...          *
%*                    nl_piz_beo_ekreg(f_NL, g_NL, g_NLm, x, u, w)        *
%*----------------------------------------------------------------        *
%*  Nichtlineare Entkopplungsregelung mit Störgrößenunterdrückung und     *
%*                Beobachter                                              *
%*                                                                        *
%*  Aufruf: [dr_w, r, dw_Beo, z_Beo, g_NL_Beo, f_NL_Beo, f_NL_zBeo] = ... *
%*                          nl_piz_beo_ekreg(f_NL, g_NL, g_NLm, x, u, w)  *
%*                                                                        *
%*      Inputs:  f_NL  nichtlinearer Funktionenvektor der Zstandsdgln     *
%*               g_NL  nichtlinearer Funktionenvektor der Ausgangsgln     *
%*               g_NLm nichtlinearer Funktionenvektor der Messgln         *
%*               x  symbolische Zustandsvektor                            *
%*               u  symbolische Eingangsvektor                            *
%*               w  symbolische Führungssvektor                           *
%*                                                                        *
%*      Output:  d_rw(x,w)  Korrektur der NL-Reglerfunktion (Störung)     *
%*               r(x,w)     NL-Reglerfunktion ohne Störunterdrückung      *
%*                    ==> rges = r + dr_w = r + D_Stinv*lambda*dw_Beo     *
%*               dw_Beo     Führungsgrößen Korrektur                      *
%*               z_Beo      Schätzwert Störung                            *
%*               g_NL_Beo   Schätzwert Messgrößen (Beobachterausgang)     *
%*               f_NL_Beo   Zustandsdifferenzialgleichung (Beobachter)    *
%*               f_NL_zBeo  Zustandsdifferenzialgleichung (zBeobachter)   *
%*                                                                        *
%*      Files:   zgl_pireg_e(i).m   e_PI-Schätzmodell i-tes Untersystem   *
%*                   . . .                                                *
%*               zgl_pireg_ges.m    e_PI-Schätzmodell Gesamtsystem        *
%*               zgl_beo(i).m       Beo_I-Schätzmodell i-tes Untersystem  *
%*                   . . .                                                *
%*               zgl_beo_ges.m      Beo_I-Schätzmodell Gesamtsystem       *
%*               zgl_xref_ireg(i).m xref_I-Schätzmodell i-tes Untersystem *
%*                   . . .                                                *
%*               zgl_xref_ireg.m    xref_I-Schätzmodell Gesamtsystem      *
%*                                                                        *
%*               nl_Asym_Csym.m     Symbolische System/Messmatrix A, C    *
%*               nl_Asym_Csym_matfkt.m  Symbol. System/Messmatrix A, C    *
%*               nl_zgl_beo.m           f_NL_Beo, g_NL_Beo x-Beobachter   *
%*               nl_zgl_beo_matfkt.m    f_NL_Beo, g_NL_Beo x-Beobachter   *
%*               nl_ekreg_fkt.m         NL-Entkopplungsregler             *
%*               nl_ekreg_fkt_matfkt.m  NL-Entkopplungsregler Matlab_Func *
%*               nl_ekreg_zbeo_fkt.m    Dynamischer NL-z_Ek-Regler        *
%*               nl_ekreg_zbeo_matfkt.m Dynamischer NL-z_Ek-Regler Matl-F *
%*                                                                        *
%*                                                     (C) K. Wolfmüller  *
%**************************************************************************
function [dr_w, r, dw_Beo, z_Beo, g_NL_Beo, f_NL_Beo, f_NL_zBeo] = ...
                               nl_piz_beo_ekreg(f_NL, g_NL, g_NLm, x, u, w)
                              
%---------------------------------
% Nichtlineares Modell analysieren
%---------------------------------
%%

n=length(f_NL);             % Systemordnung
p=length(u);                % Anzahl der Eingänge
q=length(g_NL);             % Anzahl der Ausgänge
qm=length(g_NLm);           % Anzahl der Messgrößen
u0 = zeros(p,1);

y=sym([]);
uB=sym([]);
e=sym([]);
z_ctrl=sym([]);

for i=1:p
    uB(i,1)=sym(strcat('uB',num2str(i)));
    e(i,1)=sym(strcat('e',num2str(i)));
    w_reg(i,1)=sym(strcat('w',num2str(i),'_reg'));    
end

nges=0;
for i=1:q
    y(i,1)=sym(strcat('y_',num2str(i)));
end
for i=1:qm
    ym(i,1)=sym(strcat('ym_',num2str(i)));
end
y
ym

%%
%---------------------------------------------
% Differenzordnung und Entkoppelbarkeitsmatrix
%---------------------------------------------
syscount=1;

c_St = g_NL;
for i=1:q
    for j=1:p
        D_St(i,j)=diff(c_St(i,1), u(j));
    end
end

%%
delta=zeros(q, 1);

for i=1:q
    DiffopA=c_St(i,1);
    for j=1:n
       if D_St(i,:) == 0
          for jj=1:n
              ddx(1,jj)=[diff(DiffopA,x(jj))];
          end
          mdiffopA(i,j)=DiffopA;   % Speicherung für m* Berechnung
          DiffopA = ddx*f_NL;
          c_St(i,1)=DiffopA;       % c*T(i) Bestimmung
          for jj=1:p
            D_St(i,jj)=[diff(c_St(i,1), u(jj))];
            if D_St(i,jj) ~= 0
                delta(i,1) = j;
            end
          end
          if delta(i,1) ~= 0
            break
          end
       end
     end
end

% Meldung, ob das System entkoppelbar ist 
%----------------------------------------
if det(D_St) ~= 0
     fprintf('System entkoppelbar !!!\n');
else
     fprintf('System nicht entkoppelbar !!!\n');
     u = 0;
     return
end

delta
nges=0;
for i=1:q
    nges = nges+delta(i)+1;
end

nges
fges=sym(zeros(nges,0))
c_St
c_St = subs(c_St, u, u0)
D_St
D_Stinv=inv(D_St)


%%
%-------------
% m* berechnen
%-------------

m_St=sym(zeros(q,1));             % Variable deklarieren

% delta_i-tes Untersystem
%------------------------
  for i=1:q           % Berechnung m*
     if delta(i) == 0
         mue(i)=sym('0');
         continue;
     end     
     
     Ag =sym(zeros(delta(i)+1, delta(i)+1))
     bg = sym(zeros(delta(i)+1, 1))
     cg = sym(zeros(1, delta(i)+1))
     dg=sym('0')
     Pmat=sym(zeros(delta(i)))
     clear Pmat Pvek P PI P0 PB PRef l
     for j=1:delta(i)
         Pmat(j,j) = sym(strcat('p',num2str(i),num2str(j)));
         Pvek(j,1) = sym(strcat('p',num2str(i),num2str(j)))
         P(j,1) = sym(strcat('p',num2str(j)))
         PI(j,1) = sym(strcat('pI',num2str(i),num2str(j)))
         P0(j,1) = sym('0')
         PB(j,1) = sym(strcat('pB',num2str(i),num2str(j)))
         PRef(j,1) = sym(strcat('PRef',num2str(i),num2str(j)))        
     end
     Pvek(j+1,1) = sym(strcat('p',num2str(i),'_PI'))
     PI(j+1,1) = sym(strcat('P',num2str(i),'_Izreg'))
     P(j+1,1) = sym(strcat('p',num2str(j+1)))
     P0(j+1,1) = sym(strcat('p',num2str(i),'_I'))
     PB(j+1,1) = sym(strcat('pI',num2str(i),num2str(j+1)))
     
     Pkoeff = charpoly(Pmat)
         
     for k=1:delta(i)                                     % Berechnung m*
         m_St(i)=m_St(i)+Pkoeff(delta(i)+2-k)*mdiffopA(i,k);
     end;
     mue(i)=Pkoeff(delta(i)+1);
    
     % Systemmatrix A_RNF in Regelungsnormalform des i-ten Untersystems
     %-------------------------------------------------------------------
     for k = 1:delta(i)-1
        Ag(k,k+1) = sym('1');
     end
     bg(delta(i),1) = Pkoeff(delta(i)+1);
     cg(1,1) = sym('1');
     for j = 1:delta(i)
        Ag(delta(i),j) = -Pkoeff(delta(i)+2-j);
     end
     Ag(delta(i)+1,:) = -cg;
     Ag
     bg
     cg
     cm=cg(1:delta(i))

     eig(Ag)
     
     % I-Zustandsregler-Entwurf für i-tes Untersystem
     %-----------------------------------------------
     Qs=ctrb_sym(Ag, bg)
     RI = siso_polvorgabe(Ag, bg)
     subs(RI, P, Pvek)
     subs(RI, P, P0)
     RI = subs(RI, P, PI)
     inv(bg*RI - Ag)
     V_I = cg*inv(bg*RI - Ag)*bg
     Eigenwerte_Ag = eig(Ag-bg*RI)
     Eigenwerte_Ag = subs(Eigenwerte_Ag, P, Pvek)
     
     clear x_ref;
     for j=1:delta(i)
        x_ref(j,1)=sym(strcat('x', num2str(i), '_Ref_', num2str(j)));       
     end
     x_ref(j+1,1)=sym(strcat('x', num2str(i), '_Ref_', num2str(j+1)))
     % x_ref(delta(i)+1,1)=sym(strcat('x_ref_', num2str(i), 'e'))

     u_Ref = [w(i); y(i)]
     Bg=sym(zeros(delta(i)+1,2))
     Bg(:,1)=bg
     Bg(delta(i)+1,2) = sym('1')
     f_Ref = Ag*x_ref+Bg*u_Ref
     g_Ref(i,1) = x_ref(1)
     y_Ref = g_Ref(i,1)
     z_Ref(i,1) = f_Ref(delta(i)+1)
     yz =  z_Ref(i,1)
     f_Ref_ges(syscount:syscount+delta(i),1) = f_Ref
     
     ux = RI*x_ref
     subs(ux, P, Pvek)
     dw_Ref(i,1) = RI(delta(i)+1)*x_ref(delta(i)+1)
     %dw_Ref(i,1) = subs(dw_Ref(i,1), P, Pvek)
     dw = dw_Ref(i,1)
     create_matfkt(strcat('zgl_xref_ireg', num2str(i)), f_Ref, y_Ref, yz, dw);
     matlabFunction(f_Ref, y_Ref, yz, dw, 'File', strcat('zgl_xref_ireg', num2str(i),'_matfkt'));
     
     % PI-Zustandsregler
     %-----------------------------
     A=Ag(1:delta(i),1:delta(i))
     B= bg(1:delta(i))
     C=cg(1:delta(i))
     D=sym('0')
     
     f = A*x_ref(1:delta(i))+B*e(i)
     g_ges(i,1) = -x_ref(1)
     y_e = g_ges(i,1)
    
     [RPIx, RPIp, RPIi] = siso_pi_zregelung(A, B, C, D)
     f(delta(i)+1,1) = RPIi*e(i)
     f = subs(f, P, PI)
     uxPI= RPIx*x_ref(1:delta(i))
     uxPI = subs(uxPI, P, PI)
     upPI = RPIp*e(i)
     upPI = subs(upPI, P, PI)
     uiPI = x_ref(delta(i)+1)
     uiPI = subs(uiPI, P, PI)
     uPIZ(i,1) = upPI+uiPI-uxPI
     dw_PI = uPIZ(i,1)
 
     syscount
     f_ges(syscount:syscount+delta(i),1) = f
     
     matlabFunction(f, y_e, uxPI, upPI, uiPI, dw_PI, 'File', strcat('zgl_pireg_e', num2str(i),'_matfkt'));
     create_matfkt(strcat('zgl_pireg_e', num2str(i)), f, y_e, uxPI, upPI, uiPI, dw_PI);
     %--------------------------------------------------------------
     
     % Beobacher-Entwurf für i-tes Untersystem
     clear x_dach;
     for j=1:delta(i)
        x_dach(j,1)=sym(strcat('x_', num2str(i), '_dach_', num2str(j)));       
     end
     x_dach(j+1,1)=sym(strcat('x_', num2str(i), '_dach_', num2str(j+1)))
     
     [QB,n_rank] = obsv_sym(A, C)
     l = (siso_polvorgabe(A', C'))'
     l = subs(l, P(1:delta(i)), PB(1:delta(i)))     
     
     % Beobachter Zustandsraum-Modell des i-ten Untersystems
     uB(i) = w(i)
     g_Beo(i,1) = cg*x_dach     
     f_Beo = (Ag - [l;0]*cg)*x_dach +...
             [Bg(:,1), [l; 1]]*[uB(i);y(i)]
     f_Beo_ges(syscount:syscount+delta(i),1) = f_Beo
     z_Beo(i,1) = f_Beo(delta(i)+1)
     z_dach = z_Beo(i,1)
     dw_Beo(i,1) = RI(delta(i)+1)*x_dach(delta(i)+1)
     dw_Beo(i,1) = subs(dw_Beo(i,1), P, PB)
     dw_dach = dw_Beo(i,1)
     y_dach = g_Beo(i,1)
     matlabFunction(f_Beo, y_dach, z_dach, dw_dach, 'File', strcat('zgl_beo', num2str(i), '_matfkt'));
     create_matfkt(strcat('zgl_beo', num2str(i)), f_Beo, y_dach, z_dach, dw_dach);        
 
    syscount = syscount+delta(i)+1;    
  end

matlabFunction(f_Ref_ges, g_Ref, z_Ref, dw_Ref, 'File', strcat('zgl_xref_ireg', '_matfkt'));
create_matfkt(strcat('zgl_xref_ireg'), f_Ref_ges, g_Ref, z_Ref, dw_Ref);  
matlabFunction(f_Beo_ges, g_Beo, z_Beo, dw_Beo, 'File', strcat('zgl_beo_ges', '_matfkt'));
create_matfkt(strcat('zgl_beo_ges'), f_Beo_ges, g_Beo, z_Beo, dw_Beo);
matlabFunction(f_ges, g_ges, uPIZ, 'File', strcat('zgl_pireg_ges', '_matfkt'));
create_matfkt(strcat('zgl_pireg_ges'), f_ges, g_ges, uPIZ);  

%% Beobachtersynthese
%=====================
% Linearisiertes Modell
%----------------------
[Asym, Bsym, Csym, Dsym] = nl2lin(f_NL, g_NLm, x, u)      % Allgemein
Asym = subs(Asym, u, u0)
Csym = subs(Csym, u, u0)
%  Beobachtbarkeit
%--------------------
[Beomat, n] = obsv_sym(Asym, Csym)
 
%% Beobachter
% Beobachter (numerisch)
matlabFunction(Asym, Csym, 'File', 'nl_Asym_Csym_matfkt')
create_matfkt('nl_Asym_Csym', Asym, Csym)   % Nichtlineares Modell

for j=1:n
    uL(j,1)=sym(strcat('uL', num2str(j))); % Beobachter L-Eingangsgröße 
    xB(j,1)=sym(strcat('xB_', num2str(j))); % Beobachter L-Eingangsgröße 
end
uL 

% Beobachterfunktion (numerisch) mit vollständigen modalen Synthese
%L = nl_place_sym(Asym', Csym')';
%uL = L*(y - g_NLm);

f_NL_Beo = f_NL + uL
f_NL_Beo = subs(f_NL_Beo, x, xB)
g_NL_Beo = g_NLm
g_NL_Beo = subs(g_NL_Beo, x, xB)

matlabFunction(f_NL_Beo, g_NL_Beo, 'File', 'nl_zgl_beo_matfkt')
create_matfkt('nl_zgl_beo', f_NL_Beo, g_NL_Beo);

%% Erweiterter Störgrößen-Beobachter der Untersysteme
f_NL_zBeo = [f_Beo_ges]            % Störgrößen-Beobachter

%--------------------------------------------------------------------------

m_St

%%
%----------------
% lamda berechnen
%----------------

% Variable deklarieren 
lambda=sym(eye(q));

for i=1:p           % Berechnung lambda 
    lambda(i,i)=mue(i);
end

lambda

%%
%-----------------------
% NL-Entkopplungs-Regler
%-----------------------

u_x = -D_Stinv*(c_St+m_St);
u_w = D_Stinv*lambda*w;
r = u_w + u_x                             % NL-Reglerfunkion

% Matlab-function Speicherung
%-----------------------------
matlabFunction(r, 'File', 'nl_ekreg_matfkt');
create_matfkt('nl_ekreg_fkt', r);


% NL-Entkopplungsregler mit NL-Störgrößenbeobachter
%--------------------------------------------------
dr_w = D_Stinv*lambda*dw_Beo
nl_ekreg_zbeo_matfkt = matlabFunction(dr_w, r, dw_Beo, z_Beo, g_NL_Beo,...
                      f_NL_Beo, f_NL_zBeo, 'File', 'nl_ekreg_zbeo_matfkt');
create_matfkt('nl_ekreg_zbeo_fkt', dr_w, r, dw_Beo, z_Beo, g_NL_Beo,...
                                                      f_NL_Beo, f_NL_zBeo);

%----------  E N D E - Programm--------------------------------------------