%%
%% Mini-Auto-Drive MAD76
%%
%% nonlinear MAD76 model with EG=0
%% Tt=100ms, poly3-model of input in s71*.slx
%%
%% Extended Kalman-Filter Design
%%
%% Copyright (C) 2017-2026, Frank Traenkle
%%
%% frank.traenkle@hs-heilbronn.de, Hochschule Heilbronn, Germany
%%

clear variables;
addpath ../mbc;

% parameters
Ts = sym('Ts', 'real'); % sampling time [ s ] 
ku = sym('ku', 'real'); % longitudinal gain [ m/s ]
T = sym('T', 'real'); % longitudinal time constant [ s ]
kdelta = sym('kdelta', 'real'); % steering gain [ rad ]
l = sym('l', 'real'); % wheel base [ m ]
param = [ Ts, ku, T, kdelta, l ];

% x = [ v s1 s2 psi aerr ]
nc = 5;
mc = 2;
pc = 3; % number of outputs
x = sym('x', [ nc, 1 ], 'real');
xm = sym('xm', [ nc, 1 ], 'real');
% u = [  ]
u = sym('u', [ mc, 1 ], 'real');

% Continuous-Time
% \dot{x} = f(x, u)
% y = h(x, u)
fc([ x ; u ]) = [ ...
    ((ku + x(5))*u(1) - x(1)) / T ; ...
    x(1) * cos(x(4)) ; ...
    x(1) * sin(x(4)) ; ...
    x(1) * tan(kdelta*u(2)) / l ; ... 
    0 ];
hc([ x ; u ]) = [ ...
    x(2) ; ...
    x(3) ; ...
    x(4) ...
    ];
Gc = [ ...
    1 0 ; ...
    0 0 ; ...
    0 0 ; ...
    0 1 ; ...
    0 0 ...
    ];

% Backward Differences
[ fd1, hd1, A1, B1, C1, G1 ] = mbc_ekf_design(...
    fc, hc, Gc, x, xm, u, pc, param, 0, ...
    'e8');
