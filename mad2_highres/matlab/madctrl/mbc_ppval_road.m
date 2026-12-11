function y = mbc_ppval_road(ppbreaks, ppcoefs, x, pidx)
%#codegen
% y = mbc_ppval(ppbreaks, ppcoefs, x, pidx) embedded version of ppval.
% Used in Simulink code generated for the car.
%
% See also ppval.
%
% MODBAS CAR mbc
% Copyright (c) 2015, Frank Traenkle

c = zeros(2,4,'single');
[row,col]=size(ppcoefs);

if nargin < 4
    pidx = mbc_binsearch(ppbreaks, x);
end
%c = ppcoefs((2*pidx-1):(2*pidx), :);
c(1,1:col) = ppcoefs((2*pidx-1),1:col);
c(2,1:col) = ppcoefs((2*pidx),  1:col);

dx = x - ppbreaks(pidx);
y = c(:,1);
%for cidx = 2:length(c)
for cidx = 2:col
    y = y * dx + c(:,cidx);
end
end