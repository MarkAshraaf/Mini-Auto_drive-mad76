%%
%% Mini-Auto-Drive
%%
%% Extended Kalman-Filter Design
%%
%% Copyright (C) 2017, Frank Traenkle
%%
%% frank.traenkle@hs-heilbronn.de, Hochschule Heilbronn, Germany
%%

function [ fd, hd, Ad, Bd, Cd, Gd ] = ...
    mbc_ekf_design(fc, hc, Gc, xc, xmc, u, pc, param, nTt, ...
    filename)
%% mbc_ekf_design discretizes fc function vector by 
%% backward differences

% get sizes
nc = length(xc);
mc = length(u);
Gc_size = size(Gc);
zc = Gc_size(2);

% args of continuous time model
cmargs = num2cell([xmc ; u]);
cargs = num2cell([xc ; u]);

% check observability 
%mbc_ekf_check_observability(fc, hc, xc, u, cargs);

% full model including dead time
n = nc + pc*nTt;
x = sym('x', [ n 1 ]);
xm = sym('xm', [ n 1 ]);

% backward differences
Ts = sym('Ts', 'real');
sol = solve(xc == xmc + Ts * fc, xc);
fdarr = sym('fdarr', [ n 1 ], 'real');
fields = fieldnames(sol);
for i = 1:length(fields)
    fdarr(i) = sol.(fields{i});
end

% dead time
hdarr = sym('hdarr', [ pc 1 ], 'real');
hcmarr = hc(cmargs{:}); % convert symfun to sym array
if nTt > 0
    for i = 1:pc
        fdarr(nc+i) = hcmarr(i);
        hdarr(i) = x(nc+(nTt-1)*pc+i);
    end
    for j = 1:nTt-1
        for i = 1:pc
            fdarr(nc+j*pc+i) = xm(nc+(j-1)*pc+i);
        end
    end
    Gc = [ Gc ; zeros(nTt*pc, zc) ];
else
    hdarr = hc(cargs{:});
end
fd([xm ; u ]) = simplify(fdarr);
hd([x ; u ]) = simplify(hdarr);

% Discrete-Time LTI (backward differences)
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