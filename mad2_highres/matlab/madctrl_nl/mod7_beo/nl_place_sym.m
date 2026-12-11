%**************************************************************************
%* nl_place_sym                                                           *
%*---------------                                                         *
%*   Polvorgabe - Zustandsregler für MIMO-Modelle                         *
%*       Methode: Vollständige Modale Synthese                            *
%*                                                                        *
%*   Aufruf:   [R] = nl_place_sym(A, B)                                   *
%*                                                                        *
%*          Inputs:  A  nichtlineare Jakobi-Systemmatrix der Zstandsdgln  *
%*                   B  nichtlineare Jakobi-Eingangsmatrix der Zstdgln    *
%*                                                                        *
%*          Output:  R     NL-Zustandsreglermatrix                        *
%*                                                                        *
%*                                                     (C) K. Wolfmüller  *
%**************************************************************************
function R = nl_place_sym(A, B)

% Methode der Vollstaendigen Modalen Synthese

%A = sym([]);
%B = sym([]);

Asize = size(A);
Bsize = size(B);
n = Asize(1);       % Systemordnung  n
p = Bsize(2);       % Anzahl der Eingänge

%======================================
% Vollständige Modale Synthese
%-----------------------------
P = sym([]);        % Polvektor  P(p1; p2, ..., pn)
x = sym([]);        % Zustandsvektor  x = [x_1; x_2, ..., x_n]
for i=1:n
    P(i,1) = sym(strcat('p',num2str(i)));
    x(i,1) = sym(strcat('x_',num2str(i)));
end
V_vektoren = sym([]);
if p == 1
    P_vektoren = ones(1,n);
else
    P_vektoren = randn(p,n);
end

%%
% Reglersynthese
%------------------------
for i=1:n
    V_vektoren(:,i) = inv(A-P(i).*sym(eye(n)))*B*P_vektoren(:,i);
end
R = P_vektoren*inv(V_vektoren);         % NL-Reglermatrix R(x)

% Ergebnisausgabe
%----------------
%new_system('NL_Zustandsregler'); open_system('NL_Zustandsregler');
%matlabFunctionBlock('NL_Zustandsregler/NL_Zustandsregler', r_x);
%create_matfkt('NL_Zreg_kwmatfkt', r_x);
%matlabFunction(r_x, 'File', 'NL_Zreg_matfkt')

%Ag = A-B*R
%Eig=eig(Ag)            % Pole des geschlossenen Systems
%if Eig == P%    fprintf('Reglerentwurf  OK !!!\n');
%else
%    fprintf('Reglerenwurf  fehlgeschlagen !!!\n');
%end

%=======   E N D E  -  Programm   =========================================
