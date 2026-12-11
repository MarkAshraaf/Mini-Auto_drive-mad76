dubConnObj = dubinsConnection;
% goalPose = [1.1783 0.25 2.5709e-6];
% startPose = [0.3007 0.47 -1.5272];
goalPose = [0.8688 0.25 1.6597e-04];
startPose = [0.3 0.8 -pi/2];
% dubConnObj = dubinsConnection('DisabledPathTypes',{'RLR'},{'RSL'},{'RSR'} );
% dubConnObj = dubinsConnection('DisabledPathTypes',{'RLR'});
% dubConnObj = dubinsConnection('DisabledPathTypes',{'RSR'});
% dubConnObj = dubinsConnection('DisabledPathTypes',{'RSL'});
dubConnObj.MinTurningRadius = 0.4;
[pathSegObj, pathCosts] = connect(dubConnObj,startPose,goalPose);
show(pathSegObj{1})
len = pathSegObj{1}.Length;
poses=interpolate(pathSegObj{1},0:0.02:len);
