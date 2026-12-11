function dx = statefcn(x, u)

%% State function 
dx = zeros(6,1);
dx(1) = 0.9327*x(1)+0.09062*x(2)+0.07819*x(3);
dx(2) = x(3);
dx(3) = x(4);
dx(4) = x(5);
dx(5) = x(6);
dx(6) = u;

end