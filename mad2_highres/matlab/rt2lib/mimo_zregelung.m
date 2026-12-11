%**************************************************************************
%*  [V, R]  = mimo_zregelung(A, B, C, D)                                  *
%*--------------------------------------                                  *
%*   Zustandsreglerenwurf mit Povorgabe für MIMO_Systeme                  *
%*     Methode: Vollständige Modale Synthese                              *
%*              ==> Keine Mehrfach-Pole zulässig !!!                      *
%*                                                                        *
%*   Aufruf:   [V, R]  = mimo_zregelung(A, B, C, D)                       *
%*                                                                        *
%*          Inputs:  A(n,n)  Systemmatrix                                 *
%*                   B(n,p)  Eingangsmatrix                               *
%*                   C(q,n)  Ausgangsmatrix                               *
%*                   D(q,p)  Durchgansmatrix                              *
%*                                                                        *
%*          Output:  V  Vorfilter                                         *
%*                   R  Reglermatrix                                      *
%*                                                                        *
%*                                                     (C) K. Wolfmüller  *
%**************************************************************************
function [V, R]  = mimo_zregelung(A, B, C, D)

np = size(B);
n = np(1);
p = np(2);
V_vektoren = sym([]);

P = sym([]);        % Polvektor  P(p1; p2, ..., pn)
for i=1:n
    P(i,1) = sym(strcat('p',num2str(i)));
end



% Vollständige Modale Synthese
%-----------------------------
if p == 1
    P_vektoren = ones(1,n);
else
    P_vektoren = rand(p,n)
end

for i=1:n
    V_vektoren(:,i) = inv(A-P(i).*eye(n))*B*P_vektoren(:,i);
end
V_vektoren

R = P_vektoren*inv(V_vektoren)
V = inv((C-D*R)*inv(B*R-A)*B+D)

% Ergebnisausgabe
%----------------
fprintf('Eigenwerte\n')
Eig = eig(A-B*R)
if Eig == P
    fprintf('Reglerentwurf  OK !!!\n');
else
    fprintf('Reglerenwurf  fehlgeschlagen !!!\n');
end

%==============  E N D E  =================================================
