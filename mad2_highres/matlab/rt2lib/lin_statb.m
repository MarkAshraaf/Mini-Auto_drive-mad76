%**************************************************************************
%*  [xB, uB] = lin_statb(A, B, C, D, x, u, y)                             *
%*-------------------------------------------                             *
%*                                                                        *
%* Stationäre Zustand der Linearen-Zustandsgleichungen                    *
%*   0  = A*x + B*u  ==>  xB(yB)  Stat. Betriebspunkt der Zustandsgrößen  *
%*   yB = C*x + D*u       uB(yB)  Stat. Betriebspunkt des Eingangsgrößen  *
%*                                                                        *
%*   Aufruf:   [xB, uB] = lin_statb(A, B, C, D, x, u, y)                  *
%*                                                                        *
%*      Input:   A     symbolische Systemmatrix                           *
%*               B     symbolische Eingangsmatrix                         *
%*               C     symbolische Ausgangsmatrix                         *
%*               D     symbolische Durchgangsmatrix                       *
%*               x     symbolische Zustandsvektor                         *
%*               u     symbolische Eingangsvektor                         *
%*               y     symbolische Ausgangsvektor                         *
%*                                                                        *
%*      Output: xB     symbolische stat. Zustandsbetriebspunkt            *
%*              uB     symbolische stat. Eingangsgröße                    *
%*                                                     (C) K. Wolfmüller  *
%**************************************************************************
function  [xB, uB] = lin_statb(A, B, C, D, x, u, y)
% codegen
n=length(x);
p=length(u);
q=length(y);

% Erstellung des symbolischen Lösungsvektors
%-------------------------------------------
lvek=sym([]);
for i=1:n
    lvek(i,1)=x(i);
end
for i=1:p
    lvek(n+i,1)=u(i);
end

% Stat. Gleichungssystem
%-----------------------
stat_glgn_sys = sym([0 == A*x+B*u; y == C*x+D*u]);

%Stat. Lösung des Gleichungssystems
%----------------------------------
stat_lsg = solve(stat_glgn_sys, lvek)
stat_lsg = struct2cell(stat_lsg) % Umwandlung Struktur --> symb. Cellarray
for i=1:n
    xB(i,1)=stat_lsg(i,1);
end
for i=1:p
    uB(i,1)=stat_lsg(n+i,1);
end
%*********  E N D E - Funktion  *******************************************