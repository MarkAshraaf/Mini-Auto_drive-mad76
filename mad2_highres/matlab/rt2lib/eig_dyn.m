%**************************************************************************
%*  [V, eigw] = eig_dyn(f, x)                                             *
%*---------------------------                                             *
%*  Zustand abhängige Eigenwerte aus Modell-Dgl    x'=f(x,u,t)            *
%*                        - Linarisierung mit Jakobi-Matrizen A = df/dx   *
%*                                                                        *
%*   Aufruf:   [V, eigw] = eig_dyn(f, x)                                  *
%*                                                                        *
%*      Inputs:  f     nichtlinearer Funktionenvektor der Zstandsdgln     *
%*               x     symbolische Zustandsvektor                         *
%*                                                                        *
%*      Output:  V     symbolische Eigenvektoren                          *
%*               eigw  symbolische Eigenwerte                             *
%*                                                     (C) K. Wolfmüller  *
%**************************************************************************
function  [V, eigw] = eig_dyn(f, x)

% codegen
n=length(x);
for i=1:n
    for j=1:n
        A(i,j)= diff(f(i),x(j));
    end
end

[V, eigw_mat] = eig(A);
eigw = sym(zeros(n,1));
for i=1:n
   eigw(i,1) = eigw_mat(i,i);
end


%*********  E N D E - Funktion  *******************************************