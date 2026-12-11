function [A, Bmv] = statefcnJacobian(x, u)

%% State function specified as Jacobian matrix
% dx(1) = 0.9327*x(1)+0.09062*x(2)+0.07819*x(3);
% dx(2) = x(3);
% dx(3) = x(4);
% dx(4) = x(5);
% dx(5) = x(6);
% dx(6) = u;

A = zeros(6,6);
A(1,1) = 0.9327;
A(1,2) = 0.09062;
A(1,3) = 0.07819;
A(2,3) = 1;
A(3,4) = 1;
A(4,5) = 1;
A(5,6) = 1;

Bmv = zeros(6,1);
Bmv(6,1) = 1;
    
end