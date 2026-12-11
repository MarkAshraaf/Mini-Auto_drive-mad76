%**************************************************************************
%*  [Vorf, R_x, r, delta] = lin_entkopplung(A, B, C, )                    *
%*----------------------------------------------------                    *
%*   Lineare Entkopplungsregelung                                         *
%*                                                                        *
%*      Aufruf:   [Vorf, R_x, r, delta] = lin_entkopplung(A, B, C, D)     *
%*                                                                        *
%*      Inputs:  A(n,n)  Systemmatrix                                     *
%*               B(n,p)  Eingangsmatrix                                   *
%*               C(q,n)  Ausgangsmatrix                                   *
%*               D(q,q)  Durchgansmatrix                                  *
%*                                                                        *
%*      Output: Vorf     Vorfiltermatrix                                  *
%*              R_x      Reglermatrix                                     *
%*              r(x,w)   Funktionenvektor der Entkopplungsregelung        *
%*              delta    Differenzordnung                                 *
%*                                                                        *
%*      Files:   matlabFunction(r, 'File', 'lin_ekreg_matfkt')            *
%*               create_matfkt('lin_ekreg_fkt', r)                        *
%*                                                                        *
%*                                                     (C) K. Wolfmüller  *
%**************************************************************************
function [Vorf, R_x, r, delta] = lin_entkopplung(A, B, C, D)
%%
%---------------------------------
% Lineares Modell analysieren
%---------------------------------
%
% Ermittlung der Systemdimensionsgrößen
%--------------------------------------
n = size(A,1); % Systemordnung
p = size(B,2); % Anzahl der Eingänge
q = size(C,1); % Anzahl der Ausgänge

for i=1:n
    x(i,1) = sym(strcat('x',num2str(i)));
end

for i=1:p
    w(i,1) = sym(strcat('w',num2str(i)));
end

%%
%-----------------------------------------
% Differenzordnungen und D_Stern berechnen
%-----------------------------------------

delta=zeros(q, 1);

D_Stern = D;
delta = zeros(q,1);
for k = 1 : q                                   
    for i = 1 : n                               
        for j = 1 : p                           
            if D_Stern(k,j) ~= 0                
            delta(k) = i-1;                     
            break;                              
            end                                 
        end                                     
        if delta(k) == 0                        
            D_Stern(k,:) = C(k,:)*A^(i-1)*B;    
        else                                    
            break;                              
        end
    end
end

%%
%-----------------------
% Bestimmung von C_Stern
%-----------------------

C_Stern = sym(zeros(q,n));
for k=1:q % Zähler für die Zeilen
C_Stern(k,:) = C(k,:)*A^(delta(k)); % Berechunug von C_Stern
end

% Meldung, ob das System entkoppelbar ist 
%----------------------------------------
if det(D_Stern) ~= 0
     fprintf('System entkoppelbar !!!\n');
else
     fprintf('System nicht entkoppelbar !!!\n');
     R_x = NaN;
     Vorf = NaN;
     return
end

delta;
C_Stern;
D_Stern;
D_Stern_inv = inv(D_Stern);


%%
%-------------------------
% % Bestimmung von M_Stern
%-------------------------
M_Stern = sym(zeros(q,n));
for i = 1:q
    Pmat=sym(zeros(delta(i)));
    for j=1:delta(i)
         Pmat(j,j) = sym(strcat('p',num2str(i),num2str(j)));
    end
    Pkoeff = charpoly(Pmat);
     
    for k = 1:delta(i)
        M_Stern(i,:) = M_Stern(i,:) + Pkoeff(delta(i)+2-k)*C(i,:)*A^(k-1);
    end
    mue(i)=Pkoeff(delta(i)+1);
end
M_Stern;

%%
%----------------
% lamda berechnen
%----------------

% Variable deklarieren 
lambda=sym(eye(q));

for i=1:p           % Berechnung lambda 
    lambda(i,i)=mue(i);
end

lambda;

%%
%-----------------------
% Reglermatrix aufstellen
%-----------------------
R_x = D_Stern_inv*(C_Stern+M_Stern);
Vorf = D_Stern_inv*lambda;
r = Vorf*w - R_x*x;

lin_ekreg_matfkt = matlabFunction(r, 'File', 'lin_ekreg_matfkt');
create_matfkt('lin_ekreg_fkt', r);

%----------  E N D E - Programm--------------------------------------------
