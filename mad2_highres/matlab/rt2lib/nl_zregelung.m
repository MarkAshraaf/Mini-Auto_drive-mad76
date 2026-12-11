%**************************************************************************
%*  [V, R, r] = nl_zregelung(f_NL, g_NL, x, u, w)                         *
%*-----------------------------------------------                         *
%*                                                                        *
%*   Polvorgabe - Zustandsregler mit Vorfilter für NL-MIMO-Systeme        *
%*       Methode: Vollständige Modale Synthese                            *
%*                                                                        *
%*   Aufruf:   [V, R, r] = nl_zregelung(f_NL, g_NL, x, u, w)              *
%*                                                                        *
%*      Inputs:  f_NL  nichtlinearer Funktionenvektor der Zstandsdgln     *
%*               g_NL  nichtlinearer Funktionenvektor der Ausgangsgln     *
%*               x     symbolische Zustandsvektor                         *
%*               u     symbolische Eingangsvektor                         *
%*               w     symbolische Führungsvektor                         *
%*                                                                        *
%*      Output:  V    symbolisches Vorfilter                              *
%*               R    symbolische Zustandsreglermatrix                    *
%*               r(x,w) = V(x)*w(t) - R(x)*x(t)  NL-Reglervektorfunktion  *
%*                                                                        *
%*      Files:   create_matfkt('nl_zreg_fkt', r)                          *
%*               matlabFunction(r, 'File', 'nl_zreg_matfkt')              *
%*               matlabFunctionBlock('nl_zregler/nl_zregler', r)          *
%*                                                                        *
%*                                                     (C) K. Wolfmüller  *
%**************************************************************************
function [V, R, r] = nl_zregelung(f, g, x, u, w)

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

%======================================
% Vollständige Modale Synthese
%-----------------------------
P = sym([]);        % Polvektor  P(p1; p2, ..., pn)
for i=1:n
    P(i,1) = sym(strcat('p',num2str(i)));
end
V_vektoren = sym([]);
if p == 1
    P_vektoren = ones(1,n);
else
    P_vektoren = rand(p,n);
end

%%
% Reglersynthese
%------------------------
for i=1:n
    V_vektoren(:,i) = inv(A-P(i).*sym(eye(n)))*B*P_vektoren(:,i)
end

% Reglermatrix
R = P_vektoren*inv(V_vektoren)              % NL-Reglermatrix R(x)

% Vorfilter
V = inv((C-D*R) * inv(B*R - A) * B + D);    % Vorfilter

% NL-Reglerfunktion
r = V*w - R*x                               % NL-Reglerfunktion

% Ergebnisausgabe
%----------------
fprintf('Eigenwerte\n')
Eig = eig(A-B*R)
if Eig == P
    fprintf('Reglerentwurf  OK !!!\n');
     if ~exist('nl_zregler')
       new_system('nl_zregler');
    end
    open_system('nl_zregler');
    matlabFunctionBlock('nl_zregler/nl_zregler', r);   
    create_matfkt('nl_zreg_fkt', r);
    matlabFunction(r, 'File', 'nl_zreg_matfkt');    
else
    fprintf('Reglerenwurf  fehlgeschlagen !!!\n');
end

%=======   E N D E  -  Programm   =========================================
