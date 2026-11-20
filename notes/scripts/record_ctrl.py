# Record what the car controllers do: python3 record_ctrl.py <label> [seconds] [outdir]
# Per car: maneuver received?, carinputs rate and values, locate probability.
import sys, os, time, rclpy
from rclpy.node import Node
from rclpy.qos import qos_profile_sensor_data, QoSProfile, ReliabilityPolicy, DurabilityPolicy
from mbmadmsgs.msg import CarInputs, CarObsList, DriveManeuver

label = sys.argv[1]
T = float(sys.argv[2]) if len(sys.argv) > 2 else 60.0
out = sys.argv[3] if len(sys.argv) > 3 else os.path.expanduser('~/src/mad-thesis/results/runs')
os.makedirs(out, exist_ok=True)
rclpy.init(); n = Node('record_ctrl')
inputs = {c: [] for c in range(4)}
maneuvers = {c: [] for c in range(4)}
probs = []
t0 = time.monotonic()
qrel = QoSProfile(depth=1, reliability=ReliabilityPolicy.RELIABLE, durability=DurabilityPolicy.VOLATILE)
for c in range(4):
    n.create_subscription(CarInputs, f'/mad/car{c}/carinputs',
        lambda m, c=c: inputs[c].append((time.monotonic() - t0, m.cmd, m.pedals, m.steering)), qos_profile_sensor_data)
    n.create_subscription(DriveManeuver, f'/mad/car{c}/maneuver',
        lambda m, c=c: maneuvers[c].append(time.monotonic() - t0), qrel)
n.create_subscription(CarObsList, '/mad/locate/carobs',
    lambda m: probs.append((time.monotonic() - t0, [m.list[c].prob if len(m.list) > c else 0.0 for c in range(4)])),
    qos_profile_sensor_data)
print(f"recording controller data {T:.0f} s", flush=True)
while time.monotonic() - t0 < T: rclpy.spin_once(n, timeout_sec=0.1)
lines = [f"run {label}: controller data, {T:.0f} s"]
for c in range(4):
    inp = inputs[c]
    act = [x for x in inp if abs(x[2]) > 1e-3]
    lines.append(f"  car {c}: maneuver received {len(maneuvers[c])}x (first at {maneuvers[c][0]:.1f} s)" if maneuvers[c]
                 else f"  car {c}: maneuver received 0x")
    if inp:
        lines.append(f"         carinputs {len(inp)} msgs ({len(inp)/T:.1f}/s), first {inp[0][0]:.1f} s, last {inp[-1][0]:.1f} s, "
                     f"with pedals != 0: {len(act)}, pedals min/max {min(x[2] for x in inp):.3f}/{max(x[2] for x in inp):.3f}")
    else:
        lines.append("         carinputs 0 msgs")
    pr = [p[1][c] for p in probs]
    if pr:
        lines.append(f"         locate prob = 1 in {sum(1 for v in pr if v >= 1.0)}/{len(pr)} msgs, min {min(pr):.1f}")
open(f"{out}/{label}_ctrl.txt", 'w').write('\n'.join(lines) + '\n')
print('\n'.join(lines), flush=True)
