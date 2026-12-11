%% Clear workspace
clear all;
close all;
clc

%% Add lib path
tsysid_s7_data;
clf

%% Create model
FileName      = 'dynamics';                                                 % File describing the model structure.

Order         = [5 2 7];                                                    % Model orders [Ny Nu Nx], number of model outputs Ny, number of inputs Nu, number of states Nx.

Parameters    = [P_p_Br; ...                                                % Magic Formula Coefficient Br
                 P_p_Bf; ...                                                % Magic Formula Coefficient Bf
                 P_p_Cr; ...                                                % Magic Formula Coefficient Cr
                 P_p_Cf; ...                                                % Magic Formula Coefficient Cf
                 P_p_Dr; ...                                                % Magic Formula Coefficient Dr
                 P_p_Df; ...                                                % Magic Formula Coefficient Df
                 P_p_rearaxle_1; ...                                        % distance between IMU and rear axle [ m ]
                 P_p_frontaxle_1; ...                                       % distance between IMU and front axle [ m ]
                 P_p_m; ...                                                 % mass [ kg ]
                 P_p_J; ...                                                 % moment of inertia (yaw) [ kg*m^2 ]
                 P_p_k; ...                                                 % gain [ m/s ]
                 P_p_T; ...                                                 % time constant [ s ]
                 P_p_v_min; ...                                             % speed threshold to switch from dynamics model to kinematics model to avoid singularities [ m/s ]
                 P_p_l;...                                                  % wheel base [ m ]
                 P_p_un_max;...                                             % pedals max value
                 P_p_un_min;...                                             % pedals min value
                 P_p_delta_max;...                                          % steering max value
                 P_p_delta_min];                                            % steering min value

% Parameter with random prozentual deviation from real value
% deviationRN = 0.25;                                                         % deviation
% minRN = 1.0 - deviationRN;                                                  %
% maxRN = 1.0 + deviationRN;                                                  %
% nRN = 1;                                                                    % number of random numbers
% 
% Parameters    = [P_p_Br * (minRN+rand(1,nRN)*(maxRN-minRN)); ...            % Magic Formula Coefficient Br
%                  P_p_Bf * (minRN+rand(1,nRN)*(maxRN-minRN)); ...            % Magic Formula Coefficient Bf
%                  P_p_Cr * (minRN+rand(1,nRN)*(maxRN-minRN)); ...            % Magic Formula Coefficient Cr
%                  P_p_Cf * (minRN+rand(1,nRN)*(maxRN-minRN)); ...            % Magic Formula Coefficient Cf
%                  P_p_Dr * (minRN+rand(1,nRN)*(maxRN-minRN)); ...            % Magic Formula Coefficient Dr
%                  P_p_Df * (minRN+rand(1,nRN)*(maxRN-minRN)); ...            % Magic Formula Coefficient Df
%                  P_p_rearaxle_1; ...                                        % distance between IMU and rear axle [ m ]
%                  P_p_frontaxle_1; ...                                       % distance between IMU and front axle [ m ]
%                  P_p_m; ...                                                 % mass [ kg ]
%                  P_p_J; ...                                                 % moment of inertia (yaw) [ kg*m^2 ]
%                  P_p_k; ...                                                 % gain [ m/s ]
%                  P_p_T; ...                                                 % time constant [ s ]
%                  P_p_v_min; ...                                             % speed threshold to switch from dynamics model to kinematics model to avoid singularities [ m/s ]
%                  P_p_l;...                                                  % wheel base [ m ]
%                  P_p_un_max;...                                             % pedals max value
%                  P_p_un_min;...                                             % pedals min value
%                  P_p_delta_max;...                                          % steering max value
%                  P_p_delta_min];                                            % steering min value
             
InitialStates = P_p_xvec4;                                                  % Initial value of initial states.

Ts            = 0;                                                          % Time-continuous system.

nlgrMAD = idnlgrey(FileName, Order, Parameters, InitialStates, Ts, ...      % Create a nonlinear grey-box model.
                'Name', 'mad model', 'TimeUnit', 's');
           
nlgrMAD.Name = 'Grey-Box model';

%% Input Information
nlgrMAD.InputName = {'Normalized control signal for engine';...                                 % u(1).
                     'Normalized steering angle';};                                             % u(2).
                   
nlgrMAD.InputUnit =  {'-'; '-';};

%% Input Delay - not possible for Grey-Box-Modells
% nlgrMAD.InputDelay = P_p_Tt;

%% Output information      
nlgrMAD.OutputName = {'First cartesian coordinate of the rear axis center point';...            % s1
                      'Second cartesian coordinate of the rear axis center point';...           % s2
                      'Yaw angle';...                                                           % psi  
                      'Absolute speed of the rear axle';...                                     % v
                      'Arc length driven';};                                                    % x

nlgrMAD.OutputUnit = {'m'; 'm'; 'rad'; 'm/s'; 'm'};

%% Initialisation
nlgrMAD = setinit(nlgrMAD, 'Name', {'Longitudinal speed of the center of gravity' ...           % x(0)
                                    'First cartesian coordinate of the center of gravity' ...   % x(1)
                                    'Second cartesian coordinate of the center of gravity' ...  % x(2)
                                    'Yaw angle' ...                                             % x(3)
                                    'Yaw rate' ...                                              % x(4)
                                    'Cross speed of the center of gravity' ...                  % x(5)
                                    'Arc length driven'});                                      % x(6)
                              
nlgrMAD = setinit(nlgrMAD, 'Unit', {'m/s'; 'm'; 'm'; 'rad'; 'rad/s'; 'm/s'; 'm'});

% Minimum values for the states
nlgrMAD.InitialStates(1).Minimum = 0;                                                           % x(1)
nlgrMAD.InitialStates(2).Minimum = 0;                                                           % x(2)
nlgrMAD.InitialStates(3).Minimum = 0;                                                           % x(3)
nlgrMAD.InitialStates(4).Minimum = 0;                                                           % x(4)
nlgrMAD.InitialStates(5).Minimum = 0;                                                           % x(5)
nlgrMAD.InitialStates(6).Minimum = 0;                                                           % x(6)
nlgrMAD.InitialStates(7).Minimum = 0;                                                           % x(7)

%% Parameter information
nlgrMAD = setpar(nlgrMAD, 'Name',  {'Magic Formula Coefficient Br';...                                                              % Br
                                    'Magic Formula Coefficient Bf';...                                                              % Bf
                                    'Magic Formula Coefficient Cr';...                                                              % Cr
                                    'Magic Formula Coefficient Cf';...                                                              % Cf
                                    'Magic Formula Coefficient Dr';...                                                              % Dr
                                    'Magic Formula Coefficient Df';...                                                              % Df
                                    'Distance between IMU and rear axle';...                                                        % P_p_rearaxle_1
                                    'Distance between IMU and front axle';...                                                       % P_p_frontaxle_1
                                    'Mass';...                                                                                      % P_p_m
                                    'Moment of inertia (yaw)';...                                                                   % P_p_J
                                    'Gain';...                                                                                      % P_p_k
                                    'Time constant';...                                                                             % P_p_T
                                    'Speed threshold to switch from dynamics model to kinematics model to avoid singularities';...  % P_p_v_min
                                    'Wheelbase';...                                                                                 % P_p_l
                                    'Pedals max value';...                                                                          % P_p_un_max
                                    'Pedals min value';...                                                                          % P_p_un_min
                                    'Steering max value';...                                                                        % P_p_delta_max 
                                    'Steering min value';})                                                                         % P_p_delta_min
                                        
nlgrMAD = setpar(nlgrMAD, 'Unit', {'-'; '-'; '-'; '-'; '-'; '-'; 'm'; 'm'; 'kg'; 'kg*m^2'; 'm/s'; 's'; 'm/s'; 'm'; '-'; '-'; '-'; '-'});

minimum = num2cell(zeros(18, 1));                                                                                                   % parameters > 0!      
minimum{16} = P_p_un_min;
minimum{18} = P_p_delta_min;

nlgrMAD = setpar(nlgrMAD, 'Minimum', minimum); 

maximum = num2cell(200*ones(18, 1));
nlgrMAD = setpar(nlgrMAD, 'Maximum', maximum);

            
%% Parameter
% Parameter to estimate
nlgrMAD.Parameters(1).Fixed = false;                                        % Br
nlgrMAD.Parameters(2).Fixed = false;                                        % Bf
nlgrMAD.Parameters(3).Fixed = false;                                        % Cr
nlgrMAD.Parameters(4).Fixed = false;                                        % Cf
nlgrMAD.Parameters(5).Fixed = false;                                        % Dr
nlgrMAD.Parameters(6).Fixed = false;                                        % Df

% Fixed parameter
nlgrMAD.Parameters(7).Fixed = true;                                         % P_p_rearaxle_1
nlgrMAD.Parameters(8).Fixed = true;                                         % P_p_frontaxle_1
nlgrMAD.Parameters(9).Fixed = true;                                         % P_p_m
nlgrMAD.Parameters(10).Fixed = true;                                        % P_p_J
nlgrMAD.Parameters(11).Fixed = true;                                        % P_p_k
nlgrMAD.Parameters(12).Fixed = true;                                        % P_p_T
nlgrMAD.Parameters(13).Fixed = true;                                        % P_p_v_min
nlgrMAD.Parameters(14).Fixed = true;                                        % P_p_l
nlgrMAD.Parameters(15).Fixed = true;                                        % P_p_un_max
nlgrMAD.Parameters(16).Fixed = true;                                        % P_p_un_min
nlgrMAD.Parameters(17).Fixed = true;                                        % P_p_delta_max
nlgrMAD.Parameters(18).Fixed = true;                                        % P_p_delta_min

%% Solver options
nlgrMAD.SimulationOptions.Solver = 'ode4';                                  % Solver
nlgrMAD.SimulationOptions.FixedStep = P_sim_dt;                             % Stepsize

%% Display model
present(nlgrMAD);

%% Load Input-Output Data
load kreisfahrtRealCCW.mat;

%% Split Input-Output Data
% Input
u1 = data{10}.Values;                                                       % pedals
u2 = data{11}.Values;                                                       % steering

% Output
y1 = data{1}.Values;                                                        % s1
y2 = data{2}.Values;                                                        % s2
y3 = data{3}.Values;                                                        % psi
y4 = data{4}.Values;                                                        % beta
y5 = data{5}.Values;                                                        % v
y6 = data{6}.Values;                                                        % x
y7 = data{7}.Values;                                                        % time

%% Transform Input-Output Data
% Input
u1 = get(u1,'Data');                                                        % pedals
u2 = get(u2,'Data');                                                        % steering

% Input delay
u1Steps = P_p_uTt / P_sim_dt;
u2Steps = P_p_delta_Tt / P_sim_dt;

u1InputDelay = zeros(u1Steps, 1);
u2InputDelay = zeros(u2Steps, 1);

u1 = [u1InputDelay; u1];
u2 = [u2InputDelay; u2];

u1 = u1(1:length(u1)-u1Steps);
u2 = u2(1:length(u2)-u2Steps);

% Output
y1 = get(y1,'Data');                                                        % s1
y2 = get(y2,'Data');                                                        % s2
y3 = get(y3,'Data');                                                        % psi
y4 = get(y4,'Data');                                                        % beta
y5 = get(y5,'Data');                                                        % v
y6 = get(y6,'Data');                                                        % x
y7 = get(y7,'Data');                                                        % time

%% Combinate Input-Output Data
u = [u1 u2];
y = [y1 y2 y3 y5 y6];

z = iddata(y, u, P_sim_dt, 'Name', 'Simulated MAD vehicle model');
z.InputName = nlgrMAD.InputName;
z.InputUnit = nlgrMAD.InputUnit;
z.OutputName = nlgrMAD.OutputName;
z.OutputUnit = nlgrMAD.OutputUnit;
z.Tstart = 0;
z.TimeUnit = 's';

%% Plot Inputs
figure(1);
for i = 1:z.Nu
   subplot(z.Nu, 1, i);
   plot(z.SamplingInstants, z.InputData(:,i));
   grid on;
   title(['Input ' num2str(i) ': ' z.InputName{i}]);
   xlabel('');
   ylabel('Normiertes Stellsignal');
   axis tight;
end
xlabel([z.Domain ' (' z.TimeUnit ')']);

%% Plot Outputs
figure(2);
for i = 1:z.Ny
   subplot(z.Ny, 1, i);
   plot(z.SamplingInstants, z.OutputData(:,i));
   grid on;
   title(['Output ' num2str(i) ': ' z.OutputName{i}]);
   xlabel('');
   axis tight;
end
xlabel([z.Domain ' (' z.TimeUnit ')']);

%% Plot comparisson without estimation
figure(3);
compare(z, nlgrMAD, [], compareOptions('InitialCondition', 'model'));
grid on;

%% Copy model for estimation
nlgrMAD1 = nlgrMAD;

%% Estimate Parameter
opt = nlgreyestOptions;
opt.Display = 'on';

% Regularization
%opt.Regularization.Nominal = 'zero';                                       % Pull parameters towards zero
opt.Regularization.Nominal = 'model';                                       % Pull parameters towards pre-existing values in the initial model.

% Search Method
%opt.SearchMethod = 'gn';                                                   % Subspace Gauss-Newton least squares search
%opt.SearchMethod = 'gna';                                                  % Adaptive subspace Gauss-Newton search
%opt.SearchMethod = 'lm';                                                   % Levenberg-Marquardt least squares search
%opt.SearchMethod = 'grad';                                                 % Steepest descent least squares search
opt.SearchMethod = 'auto';                                                  % Combination of the line search algorithms. 
                                                                            % Each method is tried in sequence at each iteration. 
                                                                            % The first descent direction leading to a reduction in estimation cost is used.
                                                                            % If the Optimatization Toolbox is available, the searchmethod 'auto' selects 'lsqnonlin'
% SearchOptions
opt.SearchOptions.MaxIterations = 50;                                       % Maximum number of iterations
%opt.SearchOptions.FunctionTolerance = 1e-5;                                 % Termination tolerance on the loss function that the software minimizes to determine the estimated parameter values, specified as a positive scalar.
%opt.SearchOptions.StepTolerance = 1e-6;                                     % Termination tolerance on the estimated parameter values, specified as a positive scalar.

nlgrMAD1 = nlgreyest(z, nlgrMAD1, opt);                                     % Estimation

%% Plot comparison between the true and the simulated outputs with estimated model
figure(4);
figure('Name','Auto');
compare(z, nlgrMAD1, [], compareOptions('InitialCondition', 'model'));

%% Display estimated parameter values
% Br
fprintf('Br_start:     %4.4f\n', nlgrMAD.Parameters(1).Value);
fprintf('Br_Heining:   %4.4f\n', P_p_Br);
fprintf('Br_estimated: %4.4f\n', nlgrMAD1.Parameters(1).Value);

% Bf
fprintf('Bf_start:     %4.4f\n', nlgrMAD.Parameters(2).Value);
fprintf('Bf_Heining:   %4.4f\n', P_p_Bf);
fprintf('Bf_estimated: %4.4f\n', nlgrMAD1.Parameters(2).Value);

% Cr
fprintf('Cr_start:     %4.4f\n', nlgrMAD.Parameters(3).Value);
fprintf('Cr_Heining:   %4.4f\n', P_p_Cr);
fprintf('Cr_estimated: %4.4f\n', nlgrMAD1.Parameters(3).Value);

% Cf
fprintf('Cf_start:     %4.4f\n', nlgrMAD.Parameters(4).Value);
fprintf('Cf_Heining:   %4.4f\n', P_p_Cf);
fprintf('Cf_estimated: %4.4f\n', nlgrMAD1.Parameters(4).Value);

% Dr
fprintf('Dr_start:     %4.4f\n', nlgrMAD.Parameters(5).Value);
fprintf('Dr_Heining:   %4.4f\n', P_p_Dr);
fprintf('Dr_estimated: %4.4f\n', nlgrMAD1.Parameters(5).Value);

% Df
fprintf('Df_start:     %4.4f\n', nlgrMAD.Parameters(6).Value);
fprintf('Df_Heining:   %4.4f\n', P_p_Df);
fprintf('Df_estimated: %4.4f\n', nlgrMAD1.Parameters(6).Value);