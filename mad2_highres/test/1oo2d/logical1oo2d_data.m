%% Discrete-Time PT2
%% Simulink parameters

clear variables;

% continuous-time PT2
k = 1; % gain
T0 = 100e-3; % period [ s ]
T = T0 / (2*pi); % time constant [ s ]
D = 0; % damping [ 1 ]
Ac = [ 0      , 1      ; ...
       -1/T^2 , -2*D/T ];
Bc = [ 0 ; k/T^2 ];
Cc = [ 1 , 0 ];
S = ss(Ac, Bc, Cc, 0);

% channel 0 function
P_C0.Ts = 1e-3; % [ s ]
P_C0.channel = 0;
Sk = c2d(S, P_C0.Ts, 'tustin'); % bilinear transformation
P_C0.fn.Ak = Sk.A;
P_C0.fn.Bk = Sk.B;
P_C0.fn.Ck = Sk.C;

% channel 0 degradation
P_C0.deg.normal = 1;
P_C0.deg.degraded = 0.5;
P_C0.deg.step = (P_C0.deg.normal - P_C0.deg.degraded) * P_C0.Ts / T0; % degradation ramp in 1 period

% channel 0 self-superversion
P_C0.self.ymin = -0.1 * k;
P_C0.self.ymax = 2.1 * k;

% channel 1 function
P_C1.Ts = 4e-3; % [ s ]
P_C1.channel = 1;
Sk = c2d(S, P_C1.Ts, 'zoh'); % zero-order hold
P_C1.fn.Ak = Sk.A;
P_C1.fn.Bk = Sk.B;
P_C1.fn.Ck = Sk.C;

% channel 1 degradation
P_C1.deg.normal = 1;
P_C1.deg.degraded = 0.5;
P_C1.deg.step = (P_C1.deg.normal - P_C1.deg.degraded) * P_C1.Ts / T0; % degradation ramp in 1 period

% channel 1 self-superversion
P_C1.self.ymin = -0.1 * k;
P_C1.self.ymax = 2.1 * k;

% cross-supervision
P_cross.Ts = P_C0.Ts;
P_cross.emax = 0.5*k;
P_cross.emin = -P_cross.emax; 

% switch
P_switch.Ts = P_C0.Ts;