%**************************************************************************
%*  [uSt, xBw] = nl_ctrl(f_NL, g_NL, x, u, y, w)                          *
%*----------------------------------------------                          *
%*                                                                        *
%*   NL-Steuerung für NL-MIMO-Modelle                                     *
%*       Methode: Lösung des Gleichungssystems                            *
%*                Stationäre Rulage  0 = f_NL                             *
%*                                   y = g_NL                             *
%*                                                                        *
%*   Aufruf:   [uSt, xBw] = nl_ctrl(f_NL, g_NL, x, u, y, w)               *
%*                                                                        *
%*      Inputs:  f_NL  nichtlinearer Funktionenvektor der Zstandsdgln     *
%*               g_NL  nichtlinearer Funktionenvektor der Ausgangsgln     *
%*               x     symbolische Zustandsvektor                         *
%*               u     symbolische Eingangsvektor                         *
%*               y     symbolische Ausgangsvektor                         *
%*               w     symbolische Führungsvektor                         *
%*                                                                        *
%*      Output:  uSt   NL-Steuerungsfunktion                              *
%*               xBw   Stationärer Betriebspunkt                          *
%*                                                                        *
%*      Files:   matlabFunctionBlock('nl_ctrl/nl_ctrl', uSt, xBw)         *
%*               create_matfkt('nl_ctrl_fkt', uSt, xBw)                   *
%*               matlabFunction(uSt, xBw, 'File', 'nl_ctrl_matfkt')       *
%*                                                                        *
%*                                                     (C) K. Wolfmüller  *
%**************************************************************************
function [uSt, xBw] = nl_ctrl(f_NL, g_NL, x, u, y, w)

% Stationäre Ruhelage: NL_Modell
%-------------------------------
[xB, uB] = nl_statb(f_NL, g_NL, x, u, y);
xBw = subs(xB, y, w);            % Stationärer Betriebspunkt

% NL-Steuerung
%--------------
uSt = subs(uB, y, w);            % NL-Steuerungsfunktion

% Ergebnisausgabe
%----------------
if ~exist('nl_ctrl_blk')
    new_system('nl_ctrl_blk');
end
open_system('nl_ctrl_blk');
matlabFunctionBlock('nl_ctrl_blk/nl_ctrl_blk', uSt, xBw);
create_matfkt('nl_ctrl_fkt', uSt, xBw);
matfcn = matlabFunction(uSt, xBw, 'File', 'nl_ctrl_matfkt')

%=======   E N D E  -  Programm   =========================================
