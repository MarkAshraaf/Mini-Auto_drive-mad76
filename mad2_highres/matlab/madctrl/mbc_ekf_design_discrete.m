%%
%% Mini-Auto-Drive
%%
%% Extended Kalman-Filter Design
%%
%% Copyright (C) 2017, Frank Traenkle
%%
%% frank.traenkle@hs-heilbronn.de, Hochschule Heilbronn, Germany
%%

function [ fd, Ad, Bd, Cd, Gd ] = ...
    mbc_ekf_design_discrete(fd, hd, Gc, x, xm, u, param, ...
    filename)
%% generates MATLAB code for discrete EKF model

Ts = sym('Ts', 'real');
n = size(x, 1);

% substitute x by xm
sol = solve(x == fd, x);
fdarr = sym('fdarr', [ n 1 ], 'real');
fields = fieldnames(sol);
for i = 1:length(fields)
    fdarr(i) = sol.(fields{i});
end
fd([xm ; u ]) = simplify(fdarr);

% Linear LTI
Ad = jacobian(fd, xm);
Bd = jacobian(fd, u);
Cd = jacobian(hd, x);
Gd = simplify(Ad * Ts * Gc);

%% Generate C code
% ccode(Ad, 'File', [ filename '_code_Ad.h' ]);
% ccode(Bd, 'File', [ filename '_code_Bd.h' ]);
% ccode(Cd, 'File', [ filename '_code_Cd.h' ]);
% ccode(Gd, 'File', [ filename '_code_Gd.h' ]);
% ccode(fd, 'File', [ filename '_code_fd.h' ]);
% ccode(hd, 'File', [ filename '_code_hd.h' ]);

%% Generate MATLAB code
matlabFunction(Ad, Bd, Cd, Gd, 'File', [ filename '_linsys' ], ...
    'Vars', { x, xm, u, param }, ...
    'Comment', '#codegen');
matlabFunction(fd, 'File', [ filename '_nonlinsys_f' ], ...
    'Vars', { xm, u, param }, ...
    'Comment', '#codegen');
matlabFunction(hd, 'File', [ filename '_nonlinsys_h' ], ...
    'Vars', { x, u, param }, ...
    'Comment', '#codegen');
end