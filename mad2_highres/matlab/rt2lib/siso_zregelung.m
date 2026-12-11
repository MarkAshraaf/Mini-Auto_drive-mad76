%**************************************************************************
% siso_zregelung                                                          *
%---------------                                                          *
%*  Zustandsregler Entwurf  (Polvorgabe) für SISO-Systeme                 *
%*                                                                        *
%*   Aufruf:   [V, rt] = siso_zregelung(A, b, ct, d)                      *
%*                                                                        *
%*          Inputs:  A     nichtlineare Systemmatrix                      *
%*                   b     nichtlinearer Eingangsvektor                   *
%*                   ct    nichtlinearer Messgangsvektor                  *
%*                   d    nichtlinearer Durchgangskoeffizient             *
%*                                                                        *
%*          Output:  [rt] = siso_polvorgabe(A, b)    Zustandsregelvektor  *
%*                   [V]  = vorfilter(A, b, ct, d, rt)  Vorfilter         *
%*                                                                        *
%*                                                    (C) K. Wolfmüller   *
%**************************************************************************
function [V, rt] = siso_zregelung(A, b, ct, d)

[rt] = siso_polvorgabe(A, b)                % Regelvektor
[V] = vorfilter(A, b, ct, d, rt)            % Vorfilter

%==============  E N D E  =================================================