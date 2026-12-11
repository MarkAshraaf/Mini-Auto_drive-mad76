% MODBAS mbrt
% ros2build builds list of models
% Copyright (C) 2021, Frank Traenkle, frank.traenkle@hs-heilbronn.de

s01_data;

%P_sim_dt = 2e-3;
P_task_dt = P_dt;
P_acc_xmin_halt = 0.03;

VariantCom = VARIANT_COM_TYPE.ROS2;

%models = { 'c01_car0', 'c01_car1', 'p01_car0', 'p01_car1', 'v01', 'l01' };
models = { 'c11_car0' };

for i = 1:length(models)
    model = models{i};
    disp([ 'slbuild(' model ')' ]);
    slbuild(model);
end

copy_codegen_models(models);