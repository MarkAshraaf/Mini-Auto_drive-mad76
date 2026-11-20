# Average the reported car position over N messages: python3 measure_pos.py <label> [N]
import sys, rclpy, numpy as np
from rclpy.node import Node
from rclpy.qos import qos_profile_sensor_data
from mbmadmsgs.msg import CarOutputsList
label = sys.argv[1]; N = int(sys.argv[2]) if len(sys.argv) > 2 else 80
rclpy.init(); n = Node('measure_pos'); data = {}; cnt = [0]
def cb(m):
    cnt[0] += 1
    for c in m.list: data.setdefault(c.carid, []).append((c.s[0], c.s[1], c.psi))
n.create_subscription(CarOutputsList, '/mad/vision/caroutputs', cb, qos_profile_sensor_data)
while cnt[0] < N: rclpy.spin_once(n, timeout_sec=1.0)
print(f"[{label}] {cnt[0]} messages")
for cid, v in sorted(data.items()):
    a = np.array(v); med = np.median(a[:,:2], 0)
    out = np.linalg.norm(a[:,:2]-med, axis=1) > 0.01
    for o in a[out]: print(f"  car {cid}: OUTLIER at s1={o[0]*1000:.1f} s2={o[1]*1000:.1f} mm")
    a = a[~out]
    print(f"  car {cid}: detected {len(a)}/{cnt[0]} (+{out.sum()} outliers)  s1={a[:,0].mean()*1000:.1f} mm  s2={a[:,1].mean()*1000:.1f} mm"
          f"  (std {a[:,0].std()*1000:.2f}/{a[:,1].std()*1000:.2f} mm)  psi={np.degrees(a[:,2].mean()):.1f} deg")
if not data: print("  no car detected")
