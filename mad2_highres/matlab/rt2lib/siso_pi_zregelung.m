%**************************************************************************
%*  [r_x, Rp, Ri] = siso_pi_zregelung(A, b, ct, d)                        *
%*------------------------------------------------                        *
%*   Polvorgabe - PI-Zustandsregler für SISO-Modelle                      *
%*       ==> Modellerweiterung um zusätzliche Zustandsdgl. x_e' = w-y     *
%*       Methode: Koeff.-Vergleich char. Polynom                          *
%*                                                                        *
%*   Aufruf:   [r_x, Rp, Ri] = siso_pi_zregelung(A, b, ct, d)             *
%*                                                                        *
%*          Inputs:  A(n,n)  symbolische Systemmatrix                     *
%*                   b(n,1)  symbolische Eingangsvektor                   *
%*                   ct(1,n) symbolische Ausgangvektor                    *
%*                   d(1,1)  symbolischer Durchgangskoeffizient           *
%*                                                                        *
%*          Output:  r_x     Zustandsregelvektor                          *
%*                   Rp      P-Anteil PI-Regler                           *
%*                   Ri      I-Anteil PI-Regler                           *
%*                                                                        *
%*                                                     (C) K. Wolfmüller  *
%**************************************************************************
function [r_x, Rp, Ri] = siso_pi_zregelung(A, b, ct, d)
% Codegen

% Vorbereitung der lokalen Parameter
%-----------------------------------
Asize = size(A);
Bsize = size(b);
n = Asize(1);       % Systemordnung  n
p = Bsize(2);       % Anzahl der Eingänge

x = sym([]);        % Zustandsvektor  x(n+1)
r = sym([]);        % Reglervektor rT(r1, r2, ..., r_n+1) symb.Komponenten
R = sym([]);        % Reglermatrix R(p,n+1)
Rx = sym([]);       % Reglermatrix Rx(p,n) für Zustandsrückführung
P = sym([]);        % Polvektor  p(p1; p2, ..., p_n+1)
Alam = sym(eye(n+1));
Ag = sym([]);

AI = A;
for i=1:n
    AI(i,n+1) = 0;
    AI(n+1,i) = -ct(i);
end
AI(n+1,n+1) = 0;
BI = [b;zeros(1,p)];
    

%%
for i=1:n+1
    x(i,1) = sym(strcat('x',num2str(i)));
    P(i,1) = sym(strcat('p',num2str(i)));
    r(i) = sym(strcat('r',num2str(i)));
    Alam(i,i) = P(i);
end

%%
% Polvorgabe - Entwurf
%---------------------
Plam = charpoly(Alam);      % vorgegebenes char. Polynom
Ag = AI - BI*r;             % Systemmatrix des geschl. Systems
charpol = charpoly(Ag);     % char. Polynom des geschl. Systems
glsys = (charpol==Plam);    % Erstellung des Gleichungssystems
glsys = glsys(2:n+2);       % Gleichungssystem des Koeffizientenvergleichs
Rgl = solve(glsys,r);       % Lösung für Reglerkoeffizienten R(i)
Rgl = struct2cell(Rgl);     % Umwandlung Struktur --> symb. Cellarray
for i = 1:n+1
    R(i) = Rgl{i};          % Symbolische Reglermatrix
end

R

R_Dach = R(1:n);
Ri = -R(n+1);
Rp = -inv((ct*inv(A)*b + d));
r_x = R_Dach - Rp*ct;

% Ergebnisausgabe
%----------------
fprintf('Eigenwerte\n')
Eig = eig(AI - BI*R);           % Pole des geschlossenen Systems

if Eig == P
    fprintf('Reglerentwurf  OK !!!\n');
else
    fprintf('Reglerenwurf  fehlgeschlagen !!!\n');
end

%==============  E N D E  =================================================