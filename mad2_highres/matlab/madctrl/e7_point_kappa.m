%%
%% Mini-Auto-Drive
%%
%% Extended Kalman-Filter Design
%%
%% Copyright (C) 2021, Frank Traenkle
%%
%% frank.traenkle@hs-heilbronn.de, Hochschule Heilbronn, Germany
%%

clear variables;
p_mad_car; 

% parameters
Ts = sym('Ts', 'real'); % sampling time [ s ]
param = [ Ts ];

% x = [ s1 s2 psi v a kappa ]
nc = 6;
mc = 2;
pc = 2; % number of outputs
nTt = 2; % output deadtime delays
x = sym('x', [ nc, 1 ], 'real');
xm = sym('xm', [ nc, 1 ], 'real');
% u = [ un deltan ]
u = sym('u', [ mc, 1 ], 'real');

% Continuous-Time
% \dot{x} = f(x, u)
% y = h(x, u)
fc([ x ; u ]) = [ ...
    x(4) * cos(x(3)) ; ...                  % x(1) = pos. s1 [ m ]
    x(4) * sin(x(3)) ; ...                  % x(2) = pos. s2 [ m ]
    x(4) * (tan(P_p_delta_max*u(2)) / P_p_l + x(6)) ; ...      % x(3) = velocity angle gamma [ rad ]
    (-x(4) + 0.8*P_p_k*u(1)) / (0.7*P_p_T) + x(5) ; ...     % x(4) = speed [ m/s ]
    0 ; ...                                 % x(5) = acceleration [ m/s^2 ]
    0 ];                                    % x(6) = curvature [ 1/m ]
hc([ x ; u ]) = [ ...
    x(1) ; ...
    x(2)
    ];
Gc = [ ...
    0 0 ; ...
    0 0 ; ...
    0 0 ; ...
    0 0 ; ...
    1 0 ; ...
    0 1 ...
    ];

% Backward Differences
[ fd1, hd1, A1, B1, C1, G1 ] = mbc_ekf_design(...
    fc, hc, Gc, x, xm, u, pc, param, nTt, ...
    'e7bd');


