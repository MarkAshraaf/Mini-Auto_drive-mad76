function config = mbc_config()
% config = mbc_config() returns config data for MODBAS CAR.
%   config - struct containing config data
%
% MODBAS CAR mbc
% Copyright (c) 2015, Frank Traenkle
config.track.debug = 0;
config.figure.bgcolor = 'w';
config.track.color = 'k';
config.track.centercolor = 'k--';
config.track.centerwidth = 1;
config.track.centerstyle = '--';
config.track.bgcolor = 'w';
config.track.bordercolor = 'w';
config.track.borderwidth = 2;
config.track.borderstyle = '-';
config.track.rightcurbcolor = 'k';
config.track.leftcurbcolor = 'k';
config.track.ideallinecolor = config.figure.bgcolor;
config.track.lanecolor = config.figure.bgcolor;
config.car.colors = { [1 1 1], [1 1 1], [1 1 1], [1 1 1] };
config.carwheel.color = 'k';
config.carwheel.w = 0.001;
config.carwheel.l = 0.03;
config.carvelocity.color = 'w';
config.refvelocity.color = 'r';
config.ir.color = 'r';
config.cartrace.size = 0.003;
config.cartrace.color = [ 1 1 1 1 ];
config.cartrace.length = 100;
config.cartrace.dt = 25e-3;
config.carerror.color = 'w';
config.obstacle.color = 'w';
end