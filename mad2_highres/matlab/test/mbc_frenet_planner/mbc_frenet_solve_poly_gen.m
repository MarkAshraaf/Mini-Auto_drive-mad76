clear variables;

p0 = sym('p0', [ 3 , 1 ]);
p1 = sym('p1', [ 3 , 1 ]);
t1 = sym('t1');
c = mbc_frenet_solve_poly(p0, p1, t1);

matlabFunction(c, 'File', 'mbc_frenet_solve_poly_direct', ...
    'Vars', { p0, p1, t1 }, ...
    'Comment', '#codegen');