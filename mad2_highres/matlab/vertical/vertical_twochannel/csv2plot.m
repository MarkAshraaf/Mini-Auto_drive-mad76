% MODBAS mbrt
% csv2plot reads from caroutputsext.csv and plots relevant data
% Copyright (C) 2022, Mirhad Hasanovic, mhasanov@stud.hs-heilbronn.de

addpath('../failop_singlechannel_ws')

data = readtable("acc_switch.xlsx");

time = data(:,1);
v0 = data(:,2);
v1 = data(:,3);
dist = data(:,4);

figure(1);
plot(time{:,:},v0{:,:},time{:,:},v1{:,:},time{:,:},dist{:,:}, "LineWidth", 1);
axis([1 20 0.2 1.8]);
grid on;

title("abstandgeregelte Fahrt vorwärts");
xlabel("t in [s]");
ylabel("v in [m/s] bzw. Distanz in [m]");
legend("Geschwindigkeit Car0", "Geschwindigkeit Car1", "Distanz Car0 zu Car1");

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% Plots using caroutputs-message
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% car0 = readtable("car0_outputs.csv");
% car1 = readtable("car1_outputs.csv");
% 
% s10 = car0(:,2);
% s20 = car0(:,3);
% 
% s11 = car1(:,2);
% s21 = car1(:,3);

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% Plots using caroutputsext-message
%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

% cars = readtable("caroutputsext.csv");
% 
% s10 = cars(:,24);
% s20 = cars(:,25);
% v0 = cars(:,28);
% 
% s11 = cars(:,34);
% s21 = cars(:,35);
% v1 = cars(:,38);
% 
% figure(1);
% plot(s10{:,:}, s20{:,:}, s11{:,:}, s21{:,:});
% title("Fahrzeugpositionen auf Fahrbahn");
% xlabel("s1");
% ylabel("s2");
% legend("Position Car0", "Position Car1");
% 
% figure(2);
% plot(s10{:,:}, s20{:,:}, 'LineWidth',1);
% title("Fahrzeugpositionen auf Fahrbahn (Car0)");
% xlabel('s1');
% ylabel('s2');

% figure(2);
% plot(s11{:,:}, s21{:,:}, 'LineWidth',1);
% title("Fahrzeugpositionen auf Fahrbahn (Car1)");
% xlabel('s1');
% ylabel('s2');

% figure(1);
% plot(v0{:,:});
% title("Geschwindigkeit Car0");
% xlabel("Abtastzeitpunkt");
% ylabel("v in m/s");
% grid on
% axis([0 2000 0 1.4]);
% 
% figure(2);
% plot(v1{:,:});
% title("Geschwindigkeit Car1");
% xlabel("Abtastzeitpunkt");
% ylabel("v in m/s");
% grid on
% axis([0 2000 0 1.4]);
