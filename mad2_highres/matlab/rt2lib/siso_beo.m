%**************************************************************************
%* siso_beo                                                               *
%*---------                                                               *
%*   Beobachter Entwurf für SISO-Systeme                                  *
%*                                                                        *
%*   Aufruf:   [ABeo, BBeo, l] = siso_beo(A, b, cm_t)                     *
%*                                                                        *
%*          Inputs:  A     nichtlineare Systemmatrix                      *
%*                   b     nichtlinearer Eingangsvektor                   *
%*                   cm_t  nichtlinearer Messgangsvektor                  *
%*                                                                        *
%*          Output:  l = siso_polvorgabe(A', cm_t')'  Beobachtervektor    *
%*                                                                        *
%*                                                     (C) K. Wolfmüller  *
%**************************************************************************
function [l] = siso_beo(A, cm_t)

% Beobachterentwurf
%------------------
l = siso_polvorgabe(A', cm_t')';                % Beobachtervektor

%==============  E N D E  =================================================