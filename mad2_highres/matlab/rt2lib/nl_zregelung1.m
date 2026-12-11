%**************************************************************************
%*  [v, R, r] = nl_zregelung1(f_NL, g_NL, x, u, y, w, ctrl)               *
%*---------------------------------------------------------               *
%*                                                                        *
%*   Polvorgabe - Zustandsregler mit Vorfilter für NL-MIMO-Systeme        *
%*       Methode: Vollständige Modale Synthese                            *
%*                                                                        *
%*   Aufruf:   [v, R, r] = nl_zregelung(f_NL, g_NL, x, u, y, w, ctrl)     *
%*                                                                        *
%*      Inputs:  f_NL  nichtlinearer Funktionenvektor der Zstandsdgln     *
%*               g_NL  nichtlinearer Funktionenvektor der Ausgangsgln     *
%*               x     symbolischer Zustandsvektor                        *
%*               u     symbolischer Eingangsvektor                        *
%*               y     symbolischer Ausgangsvektor                        *
%*               w     symbolischer Führungsvektor                        *
%*               ctrl  Ausgabesteuerung:   0 => Keine Output-Files !      *
%*                                         1 => Output Files              *
%*                                                                        *
%*      Output:  v = nl_uSt    symbolische Vorfilterfunktion              *
%*               R    symbolische Zustandsreglermatrix                    *
%*               r(x,w) = v(w,t) - R(xBw,t)*(x(t)-xBw)  NL-Reglerfunktion *
%*                                                                        *
%*      Files:   create_matfkt('nl_zreg_fkt', r)                          *
%*               matlabFunction(r, 'File', 'nl_zreg_matfkt')              *
%*               matlabFunctionBlock('nl_zregler/nl_zregler', r)          *
%*                                                                        *
%*                                                     (C) K. Wolfmüller  *
%**************************************************************************
function [v, R, r] = nl_zregelung1(f, g, x, u, y, w, ctrl)

% Methode der Vollstaendigen Modalen Synthese
%--------------------------------------------
A = sym([]);
B = sym([]);

fsize = size(f);
usize = size(u);
wsize = size(w);
n = fsize(1);       % Systemordnung
p = usize(1);       % Anzahl der Eingänge
q = wsize(1);       % Anzahl der Ausgänge

% Linearisierung um Zustandstrajektorie
%---------------------------------------
for i=1:n
    for j=1:n
        A(i,j)= diff(f(i),x(j));
    end
    for j=1:p
        B(i,j)=diff(f(i), u(j));
    end
end

for i=1:q
    for j=1:n
        C(i,j)= diff(g(i),x(j));
    end
    for j=1:p
        D(i,j)=diff(g(i), u(j));
    end
end

% Vorfilter
%======================================
% NL-Vorsteuereung
%-----------------------------
% Stationäre Ruhelage: NL_Modell
%-------------------------------
[xB, uB] = nl_statb(f, g, x, u, y);
xBw = subs(xB, y, w);            % Stationärer Betriebspunkt

% NL-Steuerung
%--------------
uSt = subs(uB, y, w);            % NL-Steuerungsfunktion
v = uSt

% Zustandsregler durch Polvorgabe
%======================================
% Vollständige Modale Synthese
%-----------------------------
R = nl_place(A, B)               % Zustandsreglermatrix
R = subs(R, x, xBw)              % Zustandsreglermatrix (Betriebspunkt)


% NL-Reglerfunktion
r = v - R*(x-xBw)                % NL-Reglerfunktion

% Ergebnisausgabe
%----------------
fprintf('Reglerentwurf  OK !!!\n');
if ctrl ~= 0
   if ~exist('nl_zregler')
       new_system('nl_zregler');
   end
   open_system('nl_zregler');
   matlabFunctionBlock('nl_zregler/nl_zregler', r);   
   create_matfkt('nl_zreg_fkt', r);
   matlabFunction(r, 'File', 'nl_zreg_matfkt');
end

%=======   E N D E  -  Programm   =========================================
