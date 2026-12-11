#!/usr/bin/env python3
"""Record the delays of /mad/vision/caroutputs on the receiving Pi (two-RPi setup).
Read only. Usage: python3 record_netdelay.py <label> [seconds=75] [outdir]
Per message: receive time (this Pi), camera time, vision publish time (checkpoints of the
vision node on the camera Pi). Needs NTP-synced clocks on both Pis.
  camera->vision publish = cp[last vision] - cp[0]          (on the camera Pi)
  network               = receive time - cp[last vision]    (camera Pi -> this Pi, incl. clock offset)
  camera->receive        = receive time - cp[0]
"""
import os, sys, time, statistics as st
import rclpy
from rclpy.qos import qos_profile_sensor_data
from mbmadmsgs.msg import CarOutputsList

label = sys.argv[1]
T = float(sys.argv[2]) if len(sys.argv) > 2 else 75.0
out = sys.argv[3] if len(sys.argv) > 3 else os.path.expanduser('~/src/mad-thesis/results/runs')
os.makedirs(out, exist_ok=True)

rclpy.init()
n = rclpy.create_node('record_netdelay')
rows = []

def tsec(t):
    return t.sec + t.nanosec * 1e-9

def cb(m):
    now = n.get_clock().now().nanoseconds * 1e-9
    cps = [c for c in m.cpseq.cpseq if c.nodename]
    if not cps:
        return
    t0 = tsec(cps[0].time)
    tv = max(tsec(c.time) for c in cps)
    rows.append((now, t0, tv, cps[0].seqctr, len(m.list)))

n.create_subscription(CarOutputsList, '/mad/vision/caroutputs', cb, qos_profile_sensor_data)
print(f'recording network delay for {T:.0f} s ...', flush=True)
t_end = time.time() + T
while time.time() < t_end:
    rclpy.spin_once(n, timeout_sec=0.05)

fn = f'{out}/{label}_netdelay.csv'
with open(fn, 'w') as f:
    f.write('recv,cam,vispub,seq,ncars\n')
    for r in rows:
        f.write(f'{r[0]:.6f},{r[1]:.6f},{r[2]:.6f},{r[3]},{r[4]}\n')

if rows:
    cv = [1000 * (r[2] - r[1]) for r in rows]
    net = [1000 * (r[0] - r[2]) for r in rows]
    tot = [1000 * (r[0] - r[1]) for r in rows]
    dur = rows[-1][0] - rows[0][0]
    seqs = [r[3] for r in rows]
    missing = sum(max(0, b - a - 1) for a, b in zip(seqs, seqs[1:]))
    gaps = [1000 * (b[0] - a[0]) for a, b in zip(rows, rows[1:])]
    def s(x):
        x = sorted(x)
        return f'avg {st.mean(x):.1f}  median {x[len(x)//2]:.1f}  p95 {x[int(0.95*len(x))]:.1f}  max {x[-1]:.1f} ms'
    lines = [f'messages {len(rows)} in {dur:.1f} s = {len(rows)/dur:.1f} msg/s, seq gaps (not received/published) {missing}',
             f'camera -> vision publish : {s(cv)}',
             f'network (vision -> here) : {s(net)}',
             f'camera -> received here  : {s(tot)}',
             f'time between messages    : {s(gaps)}, pauses > 100 ms: {sum(g > 100 for g in gaps)}']
    open(f'{out}/{label}_netdelay_summary.txt', 'w').write('\n'.join(lines) + '\n')
    print('\n'.join(lines))
print('saved', fn, flush=True)
