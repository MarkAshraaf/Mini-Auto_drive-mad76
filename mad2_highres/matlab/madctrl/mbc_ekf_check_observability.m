function mbc_ekf_check_observability(fc, hc, xc, uc, cargs)
%% This function checks if the observer model defined by fc and hc is
%% observable at the defined state 
%% Michael Knörzer 17.01.2021

% fc: System matrix (symbolic function) 
% hc: Output matrix (symbolic function)
% xc: State vector (symbolic array) 
% uc: Input vector (symbolic array) 
% cargs: args of continuous time model

n = length(xc);
Ac = jacobian(fc, xc);
Acarr = Ac(cargs{:});
Cc = jacobian(hc, xc);
Ccarr = Cc(cargs{:}); 
Sb = Ccarr; 

for i = 1:(n-1) 
    % Sb is a symbolic array 
    Sb=[Sb;Ccarr*Acarr^(i)]; 
end

% Sb is converted to a symbolic function
Sb([xc ; uc]) = simplify(Sb);  

%% Definition of states 
x = zeros(n,1); 
u = zeros(length(uc),1); 

if rank(Sb(x(1), x(2), x(3), x(4), x(5), x(6), u(1), u(2))) < n
    disp('For defined state, continuous observer model is not observable!'); 
else
    disp('Observer model is observable at defined state!'); 
end

end
