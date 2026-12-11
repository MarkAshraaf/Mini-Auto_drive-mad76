%**************************************************************************
%*  r = nl_entkopplung(f_NL, g_NL, x, u, w)                               *
%*-----------------------------------------                               *
%*   Nichtlineare Entkopplungsregelung                                    *
%*                                                                        *
%*      Aufruf:   r = nl_entkopplung(f_NL, g_NL, x, u, w)                 *
%*                                                                        *
%*      Inputs:  f_NL  nichtlinearer Funktionenvektor der Zstandsdgln     *
%*               g_NL  nichtlinearer Funktionenvektor der Ausgangsgln     *
%*               x  symbolische Zustandsvektor                            *
%*               u  symbolische Eingangsvektor                            *
%*               w  symbolische Führungssvektor                           *
%*                                                                        *
%*      Output:  r(x,w)   NL-Funktionenvektor der Entkopplungsregelung    *
%*                                                                        *
%*      Files:   matlabFunction(r, 'File', 'nl_ekreg_matfkt')             *
%*               create_matfkt('nl_ekreg_fkt', r)                         *
%*                                                                        *
%*                                                     (C) K. Wolfmüller  *
%**************************************************************************
function r = nl_entkopplung(f_NL, g_NL, x, u, w)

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
        D_St(i,j)=diff(c_St(i,1), u(j));
    end
end

%%
delta=zeros(q, 1);

for i=1:q
    DiffopA=c_St(i,1);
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
            if D_St(i,jj) ~= 0
                delta(i,1) = j;
            end
          end
          if delta(i,1) ~= 0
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

delta
c_St
c_St = subs(c_St, u, u0)
D_St
D_Stinv=inv(D_St)


%%
%-------------
% m* berechnen
%-------------

m_St=sym(zeros(q,1));             % Variable deklarieren

 for i=1:q           % Berechnung m*
     Pmat=sym(zeros(delta(i)));
     for j=1:delta(i)
         if delta(i) == 0
            break;
         end     
         Pmat(j,j) = sym(strcat('p',num2str(i),num2str(j)));
     end
     if delta(i) > 0
        Pkoeff = charpoly(Pmat);
     end
     
     for k=1:delta(i)
         m_St(i)=m_St(i)+Pkoeff(delta(i)+2-k)*mdiffopA(i,k);
    end;
    mue(i)=Pkoeff(delta(i)+1);
 end
 
m_St


%%
%----------------
% lamda berechnen
%----------------

% Variable deklarieren 
lambda=sym(eye(q));

for i=1:p           % Berechnung lambda 
    lambda(i,i)=mue(i);
end

lambda

%%
%------------
% Regelgesetz
%------------

u_x = -D_Stinv*(c_St+m_St);
u_w = D_Stinv*lambda*w;
r = u_w + u_x         % Regelgesetz

% Matlab-function Speicherung
%-----------------------------
nl_ekreg_matfkt = matlabFunction(r, 'File', 'nl_ekreg_matfkt')
create_matfkt('nl_ekreg_fkt', r);

%----------  E N D E - Programm--------------------------------------------
