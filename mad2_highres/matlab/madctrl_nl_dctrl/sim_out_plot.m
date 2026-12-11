figure(1);
subplot(3,1,1), plot(logsout.find('w').Values.ws1.Time, logsout.find('w').Values.ws1.Data, logsout.find('s1').Values.Time, logsout.find('s1').Values.Data); grid on;
title('Geschwindigkeit v = 0.3 m/s')
legend('ws1', 's1', 'Location', 'northwest')
legend('boxoff')
% v = 1.8 m/s
% axis([0 6 0 3.6])
% v = 1 m/s
% axis([0 9.25 0 3.6])
% v = 0.3 m/s
axis([0 26.9 0 3.85])

subplot(3,1,2), plot(logsout.find('w').Values.ws2.Time, logsout.find('w').Values.ws2.Data, logsout.find('s2').Values.Time, logsout.find('s2').Values.Data); grid on
legend('ws2', 's2', 'Location', 'northwest')
legend('boxoff')
% v = 1.8 m/s
% axis([0 6 0 2])
% v = 1 m/s
% axis([0 9.25 0 2])
% v = 0.3 m/s
axis([0 26.9 0 2])

subplot(3,1,3), plot(logsout.find('vmax').Values.Time, logsout.find('vmax').Values.Data, logsout.find('x').Values.Time, logsout.find('x').Values.Data(:,1)); grid on
legend('vmax', 'v', 'Location', 'northwest')
legend('boxoff')
% v = 1.8 m/s
%axis([0 6 0 2.5])
% v = 1 m/s
% axis([0 9.25 0 1.25])
% v = 0.3 m/S
axis([0 26.9 0 0.48])

figure(2);
plot(logsout.find('w').Values.ws1.Data,logsout.find('w').Values.ws2.Data, logsout.find('s1').Values.Data, logsout.find('s2').Values.Data); grid on
title('Darstellung der Wegpunkte als Fahrbahn')
legend('Sollposition', 'Istposition')
legend('boxoff')
axis([0 3 0 1.9])

figure(3);
plot(logsout.find('w').Values.ws1.Time, logsout.find('w').Values.ws1.Data); grid on
title('Darstellung der Sollposition über nichlinearen Entkopplungsregler') 
legend('vmax = 1 m/s')

figure(4);
plot(logsout.find('vmax').Values.Time, logsout.find('vmax').Values.Data); grid on
title('Sollgeschwindigkeit vmax')
axis([0 8.5 0 1.2])