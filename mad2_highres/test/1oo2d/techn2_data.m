%% Data file for techn2channels.slx

P_C0.channel = uint8(0);
P_C0.Ts = 1e-3; % sensor sampling time
P_C0.Ts_std = 0.1e-3; % standard deviation of jitter

P_C1.channel = uint8(1);
P_C1.Ts = 2e-3; % sensor sampling time
P_C1.Ts_std = 0.1e-3; % standard deviation of jitter

P_Ts = min(P_C0.Ts, P_C1.Ts) * 0.1;

clear elems;
elems(1) = Simulink.BusElement;
elems(1).Name = 'ctr';
elems(1).DataType = 'uint32';
elems(2) = Simulink.BusElement;
elems(2).Name = 'channel';
elems(2).DataType = 'uint8';
elems(3) = Simulink.BusElement;
elems(3).Name = 'time';
elems(3).DataType = 'single';
OUTPUTMSG = Simulink.Bus;
OUTPUTMSG.Elements = elems;
OUTPUTMSG.DataScope = 'Exported';
OUTPUTMSG.HeaderFile = 'OutputMsg';

clear elems;
elems(1) = Simulink.BusElement;
elems(1).Name = 'ctr';
elems(1).DataType = 'uint32';
elems(2) = Simulink.BusElement;
elems(2).Name = 'channel';
elems(2).DataType = 'uint8';
TOKENMSG = Simulink.Bus;
TOKENMSG.Elements = elems;

clear elems;
elems(1) = Simulink.BusElement;
elems(1).Name = 'ctr';
elems(1).DataType = 'uint32';
elems(2) = Simulink.BusElement;
elems(2).Name = 'channel';
elems(2).DataType = 'uint8';
elems(3) = Simulink.BusElement;
elems(3).Name = 'time';
elems(4) = Simulink.BusElement;
elems(4).Name = 'hself';
elems(4).DataType = 'boolean';
elems(5) = Simulink.BusElement;
elems(5).Name = 'hother';
elems(5).DataType = 'boolean';
HEALTHMSG = Simulink.Bus;
HEALTHMSG.Elements = elems;
