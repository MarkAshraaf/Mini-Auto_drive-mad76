#!/usr/bin/env python3
"""Record the raw camera Y plane (grayscale) to disk for offline ArUco tests. Read only.
Usage (on madp02cam, free core): taskset -c 3 python3 record_raw_y.py <outdir> [delay_s=8] [seconds=20]
Writes frames.u8 (N x H x W uint8 memmap), stamps.csv (index, camera stamp, receive time)."""
import os, sys, time, numpy as np, rclpy
from rclpy.qos import qos_profile_sensor_data
from sensor_msgs.msg import Image
out=sys.argv[1]; delay=float(sys.argv[2]) if len(sys.argv)>2 else 8; T=float(sys.argv[3]) if len(sys.argv)>3 else 20
os.makedirs(out, exist_ok=True)
W,H,NMAX=1456,1088,int(T*45)
mm=np.memmap(f'{out}/frames.u8',dtype=np.uint8,mode='w+',shape=(NMAX,H,W)); st=[]; info={}
rclpy.init(); n=rclpy.create_node('record_raw_y'); t0=time.time()+delay; t1=t0+T
def cb(m):
    now=time.time()
    if now<t0 or now>t1 or len(st)>=NMAX: return
    info.setdefault('enc',(m.encoding,m.width,m.height,m.step))
    mm[len(st)]=np.frombuffer(m.data,np.uint8,count=W*H).reshape(H,W)
    st.append((m.header.stamp.sec+m.header.stamp.nanosec*1e-9,now))
n.create_subscription(Image,'/mad/camera/image_raw',cb,qos_profile_sensor_data)
print(f'waiting {delay:.0f} s, then recording {T:.0f} s ...',flush=True)
while time.time()<t1+0.5: rclpy.spin_once(n,timeout_sec=0.05)
mm.flush()
with open(f'{out}/stamps.csv','w') as f:
    f.write('i,cam,recv\n'); [f.write(f'{i},{a:.6f},{b:.6f}\n') for i,(a,b) in enumerate(st)]
open(f'{out}/info.txt','w').write(f'frames {len(st)} of max {NMAX}, shape {H}x{W}, encoding {info.get("enc")}\n')
c=np.array([a for a,_ in st]); d=np.diff(c)*1000 if len(c)>1 else np.array([0])
print(f'frames {len(st)}, {len(st)/T:.1f}/s, encoding {info.get("enc")}, camera gaps >37 ms: {(d>37).sum()}',flush=True)
