%**************************************************************************
%*  [QS, n_rank] = ctrb_sym(A, B)                                         *
%*-------------------------------                                         *
%*                                                                        *
%*  Symbolische Steuerbarkeitsmatrix QS                                   *
%*                                                                        *
%*   Aufruf:   [QS, n_rank] = ctrb_sym(A, B)                              *
%*                                                                        *
%*          Inputs:  A(n,n)  symbolische Systemmatrix                     *
%*                   B(n,p)  symbolische Eingangsmatrix                   *
%*                                                                        *
%*          Outputs: QS      symbolische Steuerbarkeitsmatrix             *
%*                   n_rank  Rang von QS                                  *
%*                                                       (C) Wolfmüller   *
%**************************************************************************
function [QS, n_rank] = ctrb_sym(A, B)
% Codegen

% Vorbereitung der lokalen Parameter
%-----------------------------------
Asize = size(A);
n = Asize(1);       % Systemordnung  n
Bsize = size(B);
p = Bsize(2);

%%
QS = B;
for i=2:n
    QSh = A^(i-1)*B;
    QS = [QS, QSh];
end
% size(QS)
n_rank = rank(QS);
if n_rank == n
    fprintf('Steuerbarkeit  OK !!!\n');
else
    fprintf('System nicht steuerbar !!!\n');
end


%==============  E N D E  =================================================