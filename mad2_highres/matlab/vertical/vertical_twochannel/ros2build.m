% MODBAS mbrt
% ros2build builds list of models
% Copyright (C) 2021, Frank Traenkle, frank.traenkle@hs-heilbronn.de

s01_data;

%P_sim_dt = 2e-3;
P_task_dt = P_dt;
P_acc_xmin_halt = 0.03;

P_C0.sup01.P_health = 500;
P_C1.sup01.P_health = 800;
P_C0.sup01.P_Tsample = P_task_dt;
P_C1.sup01.P_Tsample = P_task_dt;

VariantCom = VARIANT_COM_TYPE.ROS2;

%models = { 'p01_car0_ft', 'p02_car0_ft', 'c01_car0_ft', 'c02_car0_ft', 'sup01_car0', 'sup02_car0', 'gate0', 'gate1' } %, 'v01_ft', 'l01_ft', 'l02_ft' };
models = { 'gate0' };

for i = 1:length(models)
    model = models{i};
    disp([ 'slbuild(' model ')' ]);
    slbuild(model);
end

copy_codegen_models(models);