%**************************************************************************
% Modell - Linarisierung                                                  *
%    x'=f(x,u,t)   ==>  x' = A[n,n] x + B[n,p] u                          *
%    y =g(x,u,t)   ==>  y  = C[q,n] x + D[q,p] u                          *
%**************************************************************************
function  [A, B, C, D] = nl2lin(f, g, x, u, y)
% codegen
n=length(x);
p=length(u)
q=length(g)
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

%*********  E N D E - Funktion  *******************************************