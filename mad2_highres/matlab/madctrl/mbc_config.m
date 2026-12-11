function config = mbc_config()
% config = mbc_config() returns config data for MODBAS CAR.
%   config - struct containing config data
%
% MODBAS CAR mbc
% Copyright (c) 2015, Frank Traenkle
config.track.debug = 0;
config.track.color = 'k';
config.track.centercolor = 'w';
config.track.centerwidth = 1;
config.track.centerstyle = '--';
config.track.bgcolor = zeros(1, 3);
config.track.bordercolor = 'w';
config.track.borderwidth = 2;
config.track.borderstyle = '-';
config.figure.bgcolor = 0.3 * ones(1, 3);
config.car.colors = { 'y', 'r', 'b', 'g' };
config.carwheel.color = 'g';
config.carwheel.w = 0.02;
config.carwheel.l = 0.1;
config.carvelocity.color = 'w';
config.refvelocity.color = 'c';
config.ir.color = 'r';
config.cartrace.size = 0.02;
config.cartrace.color = [ 1 1 1 ];
config.cartrace.length = 40;
config.cartrace.dt = 20e-3;
config.carerror.color = 'w';
config.obstacle.color = 'w';
end