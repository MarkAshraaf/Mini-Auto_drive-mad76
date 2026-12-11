function [ dpsi, sb, xab, xbc, valid ] = shortestpath_dubins(sa, psia, sc, r)
%%
%% Solve
%% [ sin(psic) , -cos(psic) ] * [ smc1 ; smc2 ] == r
%%
%% Solution from Wolfram Alpha
%%

valid = false;
sm = sa + r * [ -sin(psia) ; cos(psia) ]; % center point M of circular path
smc = sc - sm; % vector from M to C
% Ansatz: smc is orthogonal to smb
% [ sin(psic) , -cos(psic) ] * [ smc1 ; smc2 ] == r
a = smc(1);
b = smc(2);
if a^2 + b^2 >= r^2
    % circular path required
    if b ~= r
        psic = 2 * atan2(-a + sqrt(a^2 + b^2 - r^2), b - r);
    else
        psic = 2 * atan2(b, a);
    end
    % rotation angle of circular path
    dpsi = mod(psic - psia, 2*pi);
    if r < 0 % left turn
        dpsi = dpsi - 2 * pi;
    end
    sb = sm - r * [ -sin(psic) ; cos(psic) ];
    valid = true;
else
    % no circular path possible because smallest turning radius is too large
    dpsi = 0;
    sb = sa;
    sac = sc - sa;
    psic = atan2(sac(2), sac(1));
    if abs(psic - psia) <= eps
        % orientation of sac matches to start orientation
        valid = true;
    end
end
xab = dpsi * r;
xbc = norm(sc - sb);
end


