%**************************************************************************
%*  [xB, uB] = nl_statb(f, g, x, u, y)                                    *
%*------------------------------------                                    *
%*                                                                        *
%* Stationäre Zustand der NL-Zustandsgleichungen                          *
%*    0  = f(xB, uB) ==>  xB(yB)  Stat. Betriebspunkt der Zustandsgrößen  *
%*    yB = g(xB, uB)      uB(yB)  Stat. Betriebspunkt des Eingangsgrößen  *
%*                                                                        *
%*   Aufruf:   [xB, uB] = nl_statb(f, g, x, u, y)                         *
%*                                                                        *
%*      Inputs:  f     nichtlinearer Funktionenvektor der Zstandsdgln     *
%*               g     nichtlinearer Funktionenvektor der Ausgangsgln     *
%*               x     symbolische Zustandsvektor                         *
%*               u     symbolische Eingangsvektor                         *
%*               y     symbolische Ausgangsvektor                         *
%*                                                                        *
%*      Output:  xB    symbolische stat. Zustandsbetriebspunkt            *
%*               uB    symbolische stat. Eingangsgröße                    *
%*                                                     (C) K. Wolfmüller  *
%**************************************************************************
function  [xB, uB] = nl_statb(f, g, x, u, y)
% codegen
n=length(x);
p=length(u);
q=length(y);

% Erstellung des symbolischen Lösungsvektors
%-------------------------------------------
lvek=sym([]);
for i=1:n
    lvek(i)=x(i);
end
for i=1:p
    lvek(n+i)=u(i);
end

% Stat. Gleichungssystem
%-----------------------
Stat_glgn_sys = sym([f == 0; y == g]);

%Stat. Lösung des Gleichungssystems
%----------------------------------
stat_lsg  = solve(Stat_glgn_sys, lvek);
stat_lsg = struct2cell(stat_lsg); % Umwandlung Struktur --> symb. Cellarray
for i=1:n
    xB(i,1)=stat_lsg{i}(1);
end
for i=1:p
    uB(i,1)=stat_lsg{n+i}(1);
end
%*********  E N D E - Funktion  *******************************************