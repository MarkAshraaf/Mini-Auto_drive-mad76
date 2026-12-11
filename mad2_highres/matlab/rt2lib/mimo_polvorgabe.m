%**************************************************************************
%* [R] = mimo_polvorgabe(A, B)                                            *
%*----------------------------                                            *
%*                                                                        *
%*   Polvorgabe - Zustandsregler für MIM-Modelle                          *
%*          Methode: Vollständige Modale Synthese                         *
%*                  ( ! Keine Mehrfachpole zulässig )                     *
%*                                                                        *
%*   Aufruf:   [R] = mimo_polvorgabe(A, B)                                *
%*                                                                        *
%*      Input:   A(n,n)   symbolische Systemmatrix                        *
%*               B(n,p)   symbolische Eingangsmatrix                      *
%*                                                                        *
%*      Output:  R(x,w) NL-Reglermatrix                                   *
%*                                                        (C) Wolfmüller  *
%**************************************************************************
function [R] = mimo_polvorgabe(A, B)

Asize = size(A);
Bsize = size(B);
n = Asize(1);       % Systemordnung  n
p = Bsize(2);       % Anzahl der Eingänge

P = sym([]);        % Polvektor  P(p1; p2, ..., pn)
V_vektoren = sym([]);

for i=1:n
    P(i,1) = sym(strcat('p',num2str(i)));
end

if p == 1
    P_vektoren = ones(1, n);
else
    P_vektoren = randn(p, n);
end

% Reglersynthese Vollständige modale Synthese
%--------------------------------------------
for i=1:n
    V_vektoren(:,i) = inv(A-P(i).*eye(n))*B*P_vektoren(:,i);
end
V_vektoren

R = P_vektoren*inv(V_vektoren)

% Ergebnisausgabe
%----------------
fprintf('Eigenwerte\n')
Eig = eig(A-B*R)
if Eig == P
    fprintf('Reglerentwurf  OK !!!\n');
else
    fprintf('Reglerenwurf  fehlgeschlagen !!!\n');
end
%=======   E N D E  -  Programm   =========================================
