%%
%% Mini-Auto-Drive
%%
%% Analyze DNN params
%%
%% Copyright (C) 2017-2025, Frank Traenkle
%%
%% frank.traenkle@hs-heilbronn.de, Hochschule Heilbronn, Germany
%%

%% Read in system data

p = P_c_agent.getLearnableParameters().Actor;
weights = p(1:2:end);
w = weights{1}';
figure(2); clf; image(abs(w), 'CDataMapping', 'scaled'); colorbar;

