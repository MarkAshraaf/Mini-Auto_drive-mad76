function y = e6_nonlinsys_output(x, u, param)
%#codegen
y = [ ...
    x(1) ; ... % s1
    x(2) ; ... % s2
    x(3); ...  % psi
    x(4) ... % v
    ];
end