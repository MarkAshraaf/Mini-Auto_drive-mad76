function C = outputfcnJacobian(x, u)

%% Output function specified as Jacobian matrix
% C = x(1);

C = zeros(1,6);
C(1,1) = 1;
    
end