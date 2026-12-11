import rclpy,time,sys,csv,numpy as np,statistics as st
from rclpy.qos import qos_profile_sensor_data as Q
from mbmadmsgs.msg import CarOutputsList,CarOutputsExtList,CarInputs,CtrlReference
from sensor_msgs.msg import CameraInfo
from diagnostic_msgs.msg import DiagnosticArray
lab,T=sys.argv[1],float(sys.argv[2]); out=sys.argv[3]
rclpy.init(); n=rclpy.create_node('fullrec'); D={k:[] for k in('vis','loc','inp','ref','cam')}; diag={}
ts=lambda t:t.sec+t.nanosec*1e-9
def vis(m):
    cp=[c for c in m.cpseq.cpseq if c.nodename]; t=[ts(c.time) for c in cp]
    D['vis'].append((time.time(),t,cp[0].seqctr if cp else -1,[(c.carid,c.s[0],c.s[1],c.psi) for c in m.list]))
n.create_subscription(CarOutputsList,'/mad/vision/caroutputs',vis,Q)
n.create_subscription(CarOutputsExtList,'/mad/locate/caroutputsext',lambda m:D['loc'].append((time.time(),m.list[0].prob,m.list[0].v)) if len(m.list) else None,Q)
n.create_subscription(CarInputs,'/mad/car0/carinputs',lambda m:D['inp'].append((time.time(),m.pedals,m.steering,m.cmd)),Q)
n.create_subscription(CtrlReference,'/mad/car0/ctrlreference',lambda m:D['ref'].append((time.time(),m.s[0],m.s[1],m.psi,m.v,m.kappa)),Q)
n.create_subscription(CameraInfo,'/mad/camera/camera_info',lambda m:D['cam'].append((time.time(),ts(m.header.stamp))),Q)
n.create_subscription(DiagnosticArray,'/mad/vision/diagnostics',lambda m:diag.update({s.name:(s.level,s.message,{k.key:k.value for k in s.values}) for s in m.status}),10)
t=time.time()
while time.time()-t<3: rclpy.spin_once(n,timeout_sec=.05)
for k in D: D[k].clear()
t0=time.time()
while time.time()-t0<T: rclpy.spin_once(n,timeout_sec=.02)
for k in('loc','inp','ref'):
    with open(f'{out}/{lab}_{k}.csv','w') as f: csv.writer(f).writerows([(round(r[0]-t0,4),*r[1:]) for r in D[k]])
with open(f'{out}/{lab}_vis.csv','w') as f:
    w=csv.writer(f); w.writerow(['t','seq','cam','pub','carid','s1','s2','psi'])
    for r in D['vis']:
        for c in (r[3] or [(-1,'','','')]): w.writerow([round(r[0]-t0,4),r[2],r[1][0] if r[1] else '',max(r[1]) if r[1] else '',*c])
def q(x): x=sorted(x); return 'avg %.1f median %.1f p95 %.1f max %.1f'%(st.mean(x),x[len(x)//2],x[int(.95*len(x))],x[-1])
P=[]
def p(*a): s=' '.join(map(str,a)); print(s); P.append(s)
for k in D: p('%s: %d msgs = %.1f /s'%(k,len(D[k]),len(D[k])/T))
if len(D['cam'])>2:
    d=1000*np.diff([c[1] for c in D['cam']]); p('camera frame interval (camera stamps) ms:',q(d),'-> %.2f fps while running; intervals > 37 ms: %d, > 60 ms: %d'%(1000/np.median(d),(d>37).sum(),(d>60).sum()))
V=[v for v in D['vis'] if len(v[1])>=2]
if V:
    p('camera stamp -> vision publish ms:',q([1000*(max(v[1])-v[1][0]) for v in V]))
    for i in range(1,min(len(v[1]) for v in V)): p('   checkpoint %d after camera stamp ms:'%i,q([1000*(v[1][i]-v[1][0]) for v in V]))
    p('camera stamp -> received on madp02 ms (incl. clock offset):',q([1000*(v[0]-v[1][0]) for v in V]))
    d=1000*np.diff([v[0] for v in V]); p('time between vision messages ms:',q(d),'pauses>100 ms: %d'%(d>100).sum())
    sq=[v[2] for v in V]; p('vision frames not received here (seq gaps): %d'%sum(max(0,b-a-1) for a,b in zip(sq,sq[1:])))
    sc=[v[1][0] for v in V]; dc=1000*np.diff(sc); p('camera stamps between processed frames > 37 ms (dropped before vision): %d of %d'%((dc>37).sum(),len(dc)))
    for i in sorted({c[0] for v in V for c in v[3]}):
        f=[any(c[0]==i for c in v[3]) for v in V]; g=mx=0
        for k in f: g=0 if k else g+1; mx=max(mx,g)
        X=np.array([c[1:] for v in V for c in v[3] if c[0]==i]); p('car %d: found %.1f %%, longest gap %d frames, first (%.2f,%.2f) last (%.2f,%.2f), path %.2f m, duplicates %d'%(i,100*np.mean(f),mx,X[0][0],X[0][1],X[-1][0],X[-1][1],np.linalg.norm(np.diff(X[:,:2],axis=0),axis=1).sum(),sum(sum(c[0]==i for c in v[3])>1 for v in V)))
if D['loc']: a=np.array(D['loc']); p('locate prob: mean %.2f, share=1: %.0f %%, share=0: %.0f %%; v median %.2f max %.2f'%(a[:,1].mean(),100*(a[:,1]>.999).mean(),100*(a[:,1]<.001).mean(),np.median(a[:,2]),a[:,2].max()))
if D['inp']: a=np.array(D['inp'],float); p('inputs: pedals min %.2f mean %.2f max %.2f; steering min %.2f mean %.2f max %.2f; cmds %s'%(a[:,1].min(),a[:,1].mean(),a[:,1].max(),a[:,2].min(),a[:,2].mean(),a[:,2].max(),sorted(set(a[:,3]))))
p('maneuver publishers car0: %d'%n.count_publishers('/mad/car0/maneuver'))
for k,v in diag.items(): p('DIAG',k,v)
open(f'{out}/{lab}_full_summary.txt','w').write('\n'.join(P)+'\n')
