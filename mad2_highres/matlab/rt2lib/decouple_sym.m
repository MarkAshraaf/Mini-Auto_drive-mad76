%**************************************************************************
%*  [D_St, delta] = decouple_sym(f_NL, g_NL, x, u)                        *
%*------------------------------------------------                        *
%*   Prüfung der Entkoppebarkeit, Bestimmung der Differenzordnungen delta *
%*                                                                        *
%*      Aufruf:   [D_St, delta] = decouple_sym(f_NL, g_NL, x, u)          *
%*                                                                        *
%*      Inputs:  f_NL  nichtlinearer Funktionenvektor der Zstandsdgln     *
%*               g_NL  nichtlinearer Funktionenvektor der Ausgangsgln     *
%*               x  symbolische Zustandsvektor                            *
%*               u  symbolische Eingangsvektor                            *
%*               w  symbolische Führungssvektor                           *
%*                                                                        *
%*      Output:  D_St(x)   Entkoppelbarkeitsmatrix                        *
%*               delta     Vektor der Differenzordnungen                  *
%*                                                                        *
%*                                                     (C) K. Wolfmüller  *
%**************************************************************************
function [D_St, delta] = decouple_sym(f_NL, g_NL, x, u)

%---------------------------------
% Nichtlineares Modell analysieren
%---------------------------------
%%

n=length(f_NL);             % Systemordnung
p=length(u);                % Anzahl der Eingänge
q=p;                        % Anzahl der Ausgänge
u0 = zeros(p,1);

%%
%---------------------------------------------
% Differenzordnung und Entkoppelbarkeitsmatrix
%---------------------------------------------

c_St = g_NL;
for i=1:q
    for j=1:p
        D_St(i,j)=diff(g_NL(i), u(j));
    end
end
D_St;

%%
delta=zeros(q, 1);

for i=1:q
    DiffopA=g_NL(i);
    for j=1:n
       if D_St(i,:) == 0
          for jj=1:n
              ddx(1,jj)=[diff(DiffopA,x(jj))];
          end
          mdiffopA(i,j)=DiffopA;   % Speicherung für m* Berechnung
          DiffopA = ddx*f_NL;
          c_St(i,1)=DiffopA;       % c*T(i) Bestimmung
          for jj=1:p
            D_St(i,jj)=[diff(c_St(i,1), u(jj))];
          end
          if D_St(i,:) ~= 0
            delta(i,1) = j;
            break
          end
       end
     end
end


% Meldung, ob das System entkoppelbar ist 
%----------------------------------------
if det(D_St) ~= 0
     fprintf('System entkoppelbar !!!\n');
else
     fprintf('System nicht entkoppelbar !!!\n');
     u = 0;
     return
end

%----------  E N D E - Programm--------------------------------------------
