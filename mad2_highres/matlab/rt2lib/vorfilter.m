%**************************************************************************
%*  [V] = vorfilter(A, B, C, D, R)                                        *
%*--------------------------------                                        *
%*                                                                        *
%*   Vorfilter für Zustandsregler                                         *
%*                                                                        *
%*   Aufruf:   [V] = vorfilter(A, B, C, D, R)                             *
%*                                                                        *
%*          Inputs:  A(n,n)  symbolische Systemmatrix                     *
%*                   B(n,p)  symbolische Eingangsmatrix                   *
%*                   C(q,n)  symbolische Ausgangsmatrix                   *
%*                   D(q,p)  symbolische Durchgansmatrix                  *
%*                   R(p,n)  Zustandsreglermatrix                         *
%*                                                                        *
%*          Output:  V  Vorfilter                                         *
%*                                                     (C) K. Wolfmüller  *
%**************************************************************************
function [V] = vorfilter(A, B, C, D, R)
% Codegen

% Ergebnisausgabe
%----------------
fprintf('Vorfilter   V = inv((C-D*R) * inv(B*R - A) * B + D) :\n');

V = inv((C-D*R) * inv(B*R - A) * B + D);     % Vorfilter

%==============  E N D E  =================================================