% Analyse Simulation

figure;

% vr
subplot(2,1,1); plot(logsout.find('vr').Values.Time, squeeze(logsout.find('vr').Values.Data)); 
grid on; xlabel('t /s'); ylabel('v_r in m/s');

% psi 
subplot(2,1,2); plot(logsout.find('psi').Values.Time, squeeze(logsout.find('psi').Values.Data)); 
grid on; xlabel('t /s'); ylabel('\psi in rad');

% sr1, sr2
figure; plot(squeeze(logsout.find('sr1').Values.Data), squeeze(logsout.find('sr2').Values.Data)); 
grid on; xlabel('s_{r1} /m'); ylabel('s_{r2} /m'); axis equal;

% r_r
figure; subplot(3,1,1); plot(logsout.find('r_r').Values.Time, squeeze(logsout.find('r_r').Values.Data)); 
grid on; xlabel('t /s'); ylabel('r_r in m');

% psi
subplot(3,1,2); plot(logsout.find('psi').Values.Time, squeeze(logsout.find('psi').Values.Data)); 
grid on; xlabel('t /s'); ylabel('\psi in rad');

% dpsi
subplot(3,1,3); plot(logsout.find('dpsi').Values.Time, squeeze(logsout.find('dpsi').Values.Data)); 
grid on; xlabel('t /s'); ylabel('d\psi/dt in rad/s');