%**************************************************************************
%*  [Rx, Rp, Ri] = mimo_pi_zregelung(A, B, C, D)                          *
%*----------------------------------------------                          *
%*   Polvorgabe - PI-Zustandsregler für MIMO-Modelle                      *
%*       ==> Modellerweiterung um zusätzliche Zustandsdgl. x_e' = w-y     *
%*       Methode: Vollständige Modale Synthese                            *
%*                                                                        *
%*   Aufruf:   [Rx, Rp, Ri] = mimo_pi_zregelung(A, B, C, D)               *
%*                                                                        *
%*          Inputs:  A(n,n)  symbolische Systemmatrix                     *
%*                   B(n,p)  symbolische Eingangsmatrix                   *
%*                   C(q,n)  symbolische Ausgangsmatrix                   *
%*                   D(q,p)  symbolische Durchgansmatrix                  *
%*                                                                        *
%*          Output:  Rx      Zustandsreglermatrix                         *
%*                   Rp      P-Matrix PI-Regler                           *
%*                   Ri      I-Matrix PI-Regler                           *
%*                                                                        *
%*                                                     (C) K. Wolfmüller  *
%**************************************************************************
function [Rx, Rp, Ri] = mimo_pi_zregelung(A, B, C, D)
% Codegen

% Vorbereitung der lokalen Parameter
%-----------------------------------
Asize = size(A);
Bsize = size(B);
Csize = size(C);
n = Asize(1);       % Systemordnung  n
p = Bsize(2);       % Anzahl der Eingänge
q = Csize(1);       % Anzahl der Ausgänge

x = sym([]);        % Zustandsvektor  x(n+1)
r = sym([]);        % Reglervektor rT(r1, r2, ..., r_n+1) symb.Komponenten
R = sym([]);        % Reglermatrix R(p,n+q)
Rx = sym([]);       % Reglermatrix Rx(p,n) für Zustandsrückführung
P = sym([]);        % Polvektor  p(p1; p2, ..., p_n+q)

AI = [A, zeros(n, q); -C, zeros(q, q)];
BI= [B;zeros(q,p)];    

%%
for i=1:n+q
    x(i,1) = sym(strcat('x',num2str(i)));
    P(i,1) = sym(strcat('p',num2str(i)));
end
V_vektoren = sym([]);
if p == 1
    P_vektoren = ones(1,n+q)
else
    P_vektoren = randn(p,n+q)
end

%%
% Polvorgabe - Entwurf: Vollständige modale Synthese
%---------------------------------------------------
for i = 1:n+q
    V_vektoren(:,i) = inv(AI-P(i).*sym(eye(n+q)))*BI*P_vektoren(:,i);
end
V_vektoren

R = P_vektoren*inv(V_vektoren)         % NL-Reglermatrix R(x)
%R = P_vektoren/V_vektoren

R_Dach = R(:,1:n);
Ri = -R(:,(n+1):(n+q));
Rp = -inv((C*inv(A)*B+D));
Rx = R_Dach-Rp*C;

% Ergebnisausgabe
%----------------
fprintf('Eigenwerte\n')
Eig = eig(AI-BI*R)           % Pole des geschlossenen Systems

if Eig == P
    fprintf('Reglerentwurf  OK !!!\n');
else
    fprintf('Reglerenwurf  fehlgeschlagen !!!\n');
end

%==============  E N D E  =================================================