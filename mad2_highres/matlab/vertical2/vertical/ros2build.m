% MODBAS mbrt
% ros2build builds list of models
% Copyright (C) 2021, Frank Traenkle, frank.traenkle@hs-heilbronn.de

s07_data;

VariantCom = VARIANT_COM_TYPE.ROS2;

models = { 'c07_car0' };

for i = 1:length(models)
    model = models{i};
    disp([ 'slbuild(' model ')' ]);
    slbuild(model);
end

copy_codegen_models(models);