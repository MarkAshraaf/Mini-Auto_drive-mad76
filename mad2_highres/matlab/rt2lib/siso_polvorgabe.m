%**************************************************************************
%* [rT] = siso_polvorgabe(A, b)                                           *
%*-----------------------------                                           *
%*                                                                        *
%*   Polvorgabe - Zustandsregler für SISO-Modelle                         *
%*          Methode: Koeff-Vergleich der char. Gleichung                  *
%*                  ( ! Mehrfachpole zulässig )                           *
%*                                                                        *
%*   Aufruf:   [rT] = siso_polvorgabe(A, b)                               *
%*                                                                        *
%*      Input:   A   symbolische Systemmatrix                             *
%*               b   symbolische Eingangsvektor                           *
%*                                                                        *
%*      Output:  rT(x,w) NL-Zustandsreglervektor                          *
%*                                                                        *
%*                                                        (C) Wolfmüller  *
%**************************************************************************
function [rT] = siso_polvorgabe(A, b)
% Codegen

% Vorbereitung der lokalen Parameter
%-----------------------------------
Asize = size(A);
Bsize = size(b);
n = Asize(1);       % Systemordnung  n
p = Bsize(2);       % Anzahl der Eingänge

x = sym([]);        % Zustandsvektor  x(n)
rT = sym([]);       % Regelervektor rT(r1, r2, ..., rn) symb. Komponenten
R = sym([]);        % Reglermatrix R(p,n)
P = sym([]);        % Polvektor  P(p1; p2, ..., pn)
Alam = sym(eye(n));
Ag = sym([]);
%%
for i=1:n
    x(i,1) = sym(strcat('x',num2str(i)));
    P(i,1) = sym(strcat('p',num2str(i)));
    r(i) = sym(strcat('r',num2str(i)));
    Alam(i,i) = P(i);
end

%%
% Polvorgabe - Entwurf
%---------------------
Plam = charpoly(Alam);      % vorgegebenes char. Polynom
Ag = A-b*r;                 % Systemmatrix des geschl. Systems
charpol = charpoly(Ag);     % char. Polynom des geschl. Systems
glsys = (charpol==Plam);    % Erstellung des Gleichungssystems
glsys = glsys(2:n+1);       % Gleichungssystem des Koeffizientenvergleichs
Rgl = solve(glsys,r);       % Lösung für Reglerkoeffizienten R(i)
if isstruct(Rgl)
    Rgl = struct2cell(Rgl);     % Umwandlung Struktur --> symb. Cellarray
    for i = 1:n
        rT(i) = Rgl{i};         % Symbolische Reglermatrix
    end
else
    rT = Rgl;               % Symbolische Reglermatrix    
end


% Ergebnisausgabe
%----------------
fprintf('Eigenwerte\n')
Eig=eig(A-b*rT)            % Pole des geschlossenen Systems
if Eig == P
    fprintf('Reglerentwurf  OK !!!\n');
else
    fprintf('Reglerenwurf  fehlgeschlagen !!!\n');
end

%==============  E N D E  =================================================