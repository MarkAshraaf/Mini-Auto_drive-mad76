%**************************************************************************
% File-Name: rt2obsv.m                                                    *
%                                                                         *
%            Beobachtbarkeitsmatrix                      (C) Wolfmüller   *
%**************************************************************************
function [QB,n_rank] = rt2obsv(A, C)
% Codegen

% Vorbereitung der lokalen Parameter
%-----------------------------------
Asize = size(A);
n = Asize(1);       % Systemordnung  n
Csize = size(C);
q = Csize(2);


%%
QB = C;
for i=2:n
    QBh = C*A^(i-1);
    QB = [QB; QBh];
end
n_rank = rank(QB);
if n_rank == n
    fprintf('Beobachtbarkeit  OK !!!\n');
else
    fprintf('System nicht beobachtbar !!!\n');
end


%==============  E N D E  =================================================