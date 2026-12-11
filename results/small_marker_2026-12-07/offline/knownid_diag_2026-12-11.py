import numpy as np, cv2, cv2.aruco as A
exec(open('/tmp/claude-1004/s/891017565132/scratchpad/knownid.py').read().split("xy=np.array")[0])
xy=np.array([[r['x'],r['y']] for r in per],float); lastang=None; size=56
for k,r in enumerate(per):
    i,x,y=int(r['i']),int(r['x']),int(r['y']); f=frame(i)
    x0,y0=max(x-HALF,0),max(y-HALF,0); img=cv2.resize(np.ascontiguousarray(f[y0:y+HALF,x0:x+HALF]),None,fx=S,fy=S)
    c,ids,rej=A.detectMarkers(img,car,parameters=PR); ids=[] if ids is None else list(ids.ravel())
    if 0 in ids: cc=c[ids.index(0)].reshape(4,2); lastang=ang(cc); size=np.sum(np.hypot(*(np.roll(cc,-1,0)-cc).T))/S; continue
    true=(xy[k]-[x0,y0])*S; pred=((2*xy[k-1]-xy[k-2])-[x0,y0])*S
    near=[(np.hypot(*(rr.reshape(4,2).mean(0)-true))/S,rr.reshape(4,2)) for rr in rej]
    near.sort(key=lambda t:t[0])
    if not near or near[0][0]>8: print(f'k={k:3d}: NO square near the car (nearest {near[0][0] if near else -1:.0f} px, {len(rej)} rejected)'); continue
    d0,cc=near[0]; per_=np.sum(np.hypot(*(np.roll(cc,-1,0)-cc).T))/S; out=[]
    for j in range(4):
        q=np.roll(cc,-j,0); b=bits(img,q); bd=b[0].sum()+b[4].sum()+b[1:4,0].sum()+b[1:4,4].sum()
        d=[int(np.sum(b[1:4,1:4]!=CODE[m])) for m in range(4)]
        da=abs((ang(q)-lastang+180)%360-180) if lastang is not None else -1
        out.append(f'rot{j}: ang {da:3.0f} border {bd} d {d}')
    print(f'k={k:3d}: square {d0:.1f} px from true, pred err {np.hypot(*(pred-true))/S:.1f} px, size {per_/size:.2f}x | '+' | '.join(o for o in out if int(o.split("ang")[1].split()[0])<=30 or lastang is None))
