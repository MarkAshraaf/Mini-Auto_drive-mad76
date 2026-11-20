# Record vision output while cars drive: python3 record_run.py <label> [seconds] [outdir]
# Waits until a car has moved > 3 cm, then records <seconds>.
# Saves <label>_detections.csv, <label>_diagnostics.txt, <label>_summary.txt, <label>_track.png
import sys, os, time, rclpy, numpy as np
from rclpy.node import Node
from rclpy.qos import qos_profile_sensor_data
from mbmadmsgs.msg import CarOutputsList
from diagnostic_msgs.msg import DiagnosticArray

label = sys.argv[1]
T = float(sys.argv[2]) if len(sys.argv) > 2 else 60.0
out = sys.argv[3] if len(sys.argv) > 3 else os.path.expanduser('~/src/mad-thesis/results/runs')
os.makedirs(out, exist_ok=True)
VMAX_PLAUSIBLE = 1.5  # m/s; faster jumps between frames count as false positions
START_MOVE = 0.03     # m; recording starts when any car moved this far

rclpy.init(); n = Node('record_run')
msgs = []   # (t, [(carid, s1, s2, psi)])
diag = [None]
n.create_subscription(CarOutputsList, '/mad/vision/caroutputs',
    lambda m: msgs.append((time.monotonic(), [(c.carid, c.s[0], c.s[1], c.psi) for c in m.list])),
    qos_profile_sensor_data)
n.create_subscription(DiagnosticArray, '/mad/vision/diagnostics', lambda m: diag.__setitem__(0, m), 10)

print("waiting for vision messages ...", flush=True)
while not msgs: rclpy.spin_once(n, timeout_sec=0.1)
print("vision messages received, waiting for a car to move ...", flush=True)
start = {}
moved = False
while not moved:
    rclpy.spin_once(n, timeout_sec=0.1)
    for _, l in msgs:
        for c in l:
            p0 = start.setdefault(c[0], (c[1], c[2]))
            if np.hypot(c[1] - p0[0], c[2] - p0[1]) > START_MOVE: moved = True
    msgs.clear()
t0 = time.monotonic()
print(f"car moving - recording {T:.0f} s", flush=True)
while time.monotonic() - t0 < T: rclpy.spin_once(n, timeout_sec=0.1)

summary = []
def p(*a):
    print(*a, flush=True); summary.append(' '.join(str(x) for x in a))
N = len(msgs)
p(f"run {label}: {N} vision messages in {T:.0f} s = {N/T:.1f} msg/s")
with open(f"{out}/{label}_detections.csv", 'w') as f:
    f.write("t,carid,s1,s2,psi\n")
    for t, l in msgs:
        for c in l: f.write(f"{t-t0:.4f},{c[0]},{c[1]:.5f},{c[2]:.5f},{c[3]:.5f}\n")
ids = sorted({c[0] for _, l in msgs for c in l})
tracks = {}
for cid in ids:
    seen = [any(c[0] == cid for c in l) for _, l in msgs]
    det = sum(seen)
    gap = cur = 0
    for s in seen:
        cur = 0 if s else cur + 1; gap = max(gap, cur)
    a = np.array([(t, c[1], c[2]) for t, l in msgs for c in l if c[0] == cid]); tracks[cid] = a
    jumps = 0; dist = 0.0
    if len(a) > 1:
        d = np.linalg.norm(np.diff(a[:, 1:], axis=0), axis=1); v = d / np.maximum(np.diff(a[:, 0]), 1e-3)
        jumps = int((v > VMAX_PLAUSIBLE).sum()); dist = d[v <= VMAX_PLAUSIBLE].sum()
    multi = sum(1 for _, l in msgs if sum(c[0] == cid for c in l) > 1)
    p(f"  car {cid}: detected in {det}/{N} frames ({100*det/max(N,1):.1f} %), longest gap {gap} frames "
      f"({gap*25} ms), jumps >{VMAX_PLAUSIBLE} m/s: {jumps}, duplicate-ID frames: {multi}, distance {dist:.2f} m")
if not ids: p("  no car detected")
with open(f"{out}/{label}_diagnostics.txt", 'w') as f:
    if diag[0] is None: f.write("no diagnostics received\n")
    else:
        for st in diag[0].status:
            f.write(f"[{st.level}] {st.name}: {st.message}\n")
            for kv in st.values: f.write(f"    {kv.key} = {kv.value}\n")
p(f"  diagnostics: {'saved' if diag[0] else 'NOT received'}")
open(f"{out}/{label}_summary.txt", 'w').write('\n'.join(summary) + '\n')
try:
    import matplotlib; matplotlib.use('Agg'); import matplotlib.pyplot as plt
    fig, ax = plt.subplots(figsize=(8, 5))
    for cid, a in tracks.items(): ax.plot(a[:, 1], a[:, 2], '.', ms=2, label=f"car {cid}")
    ax.plot([0, .8, .8, 0, 0], [0, 0, .45, .45, 0], 'k--', lw=0.8, label='frame markers')
    ax.set_aspect('equal'); ax.set_xlabel('s1 [m]'); ax.set_ylabel('s2 [m]'); ax.legend(fontsize=7)
    ax.set_title(f"{label}: detected positions ({T:.0f} s)")
    fig.savefig(f"{out}/{label}_track.png", dpi=120, bbox_inches='tight')
except Exception as e: p(f"  plot failed: {e}")
print(f"saved to {out}/", flush=True)
