clear variables;

% rosbag record /mad/carinputs /mad/caroutputsext

bag = rosbag('2024-01-09-11-04-22.bag');

bagsel = select(bag, 'Topic', '/mad/caroutputsext');
outputs = readMessages(bagsel);
tv = [ cellfun(@(m) double(m.Header.Stamp.Sec)+1e-9*double(m.Header.Stamp.Nsec), outputs) cellfun(@(m) double(m.V), outputs) ];

bagsel = select(bag, 'Topic', '/mad/carinputs');
inputs = readMessages(bagsel);
tp = [ cellfun(@(m) double(m.Header.Stamp.Sec)+1e-9*double(m.Header.Stamp.Nsec), inputs) cellfun(@(m) double(m.Pedals), inputs) ];

Ts = 20e-3;
t = tv(2,1):Ts:tv(end,1);

v = interp1(tv(:,1), tv(:,2), t, 'linear');
p = interp1(tp(:,1), tp(:,2), t, 'linear');

t = t - t(1);

figure(1); clf;
plot(t, v, t, p); 
grid on;
legend('v', 'pedals');

k = 2.41; % [ m/s ]
T = 316e-3; % [ s ]
Tt = 50e-3; % [ s ]
sys = idtf(k, [ T , 1 ], 'IOdelay', Tt);
sys.Structure.IODelay.Minimum = 50e-3;
sys.Structure.IODelay.Maximum = 300e-3;
sys.Structure.IODelay.Free = true;
data = iddata(v', p', Ts);
sysest = tfest(data, sys);
par = getpvec(sysest);
sysest
par

figure(2); clf; compare(data, sysest); grid on;
