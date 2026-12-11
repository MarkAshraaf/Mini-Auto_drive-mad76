# "read through the paper square": in a miss, take the white paper square around the marker (found reliably),
# shrink it by the measured marker/paper ratio to get the marker corners, read the bits, known-ID check.
import numpy as np, cv2, cv2.aruco as A
exec(open('/tmp/claude-1004/s/891017565132/scratchpad/knownid.py').read().split("xy=np.array")[0])
def perim(c): return np.sum(np.hypot(*(np.roll(c,-1,0)-c).T))
xy=np.array([[r['x'],r['y']] for r in per],float); n=len(per)
# 1) measure the ratio marker/paper in hit frames
ratios=[]
for k,r in enumerate(per[::3]):
    i,x,y=int(r['i']),int(r['x']),int(r['y']); f=frame(i)
    img=cv2.resize(np.ascontiguousarray(f[max(y-HALF,0):y+HALF,max(x-HALF,0):x+HALF]),None,fx=S,fy=S)
    c,ids,rej=A.detectMarkers(img,car,parameters=PR); ids=[] if ids is None else list(ids.ravel())
    if 0 not in ids: continue
    m=c[ids.index(0)].reshape(4,2); pm=perim(m)
    for rr in rej:
        q=rr.reshape(4,2)
        if np.hypot(*(q.mean(0)-m.mean(0)))<4 and 1.4<perim(q)/pm<1.9: ratios.append(pm/perim(q))
RATIO=float(np.median(ratios)); print(f'marker/paper ratio: median {RATIO:.3f} (n={len(ratios)}, p5 {np.percentile(ratios,5):.3f} p95 {np.percentile(ratios,95):.3f})')
def viapaper(img,rej,pred,size,lastang):
    best=None
    for rr in rej:
        q=rr.reshape(4,2); cen=q.mean(0)
        if np.hypot(*(cen-pred))>GATE*S: continue
        if not (1.35*size<perim(q)/S<1.95*size): continue
        m=cen+(q-cen)*RATIO
        for j in range(4):
            cc=np.roll(m,-j,0)
            if lastang is not None and abs((ang(cc)-lastang+180)%360-180)>30: continue
            b=bits(img,cc)
            if b[0].sum()+b[4].sum()+b[1:4,0].sum()+b[1:4,4].sum()>3: continue
            d=[np.sum(b[1:4,1:4]!=CODE[k]) for k in range(4)]
            if d[0]<=MAXBITS and all(d[0]<d[k] for k in (1,2,3)):
                if best is None or d[0]<best[0]: best=(d[0],cen/S)
    return best
strict=rec=wrong=agree=hitcheck=0; lastang=None; size=52.0
for k,r in enumerate(per):
    i,x,y=int(r['i']),int(r['x']),int(r['y']); f=frame(i); x0,y0=max(x-HALF,0),max(y-HALF,0)
    img=cv2.resize(np.ascontiguousarray(f[y0:y+HALF,x0:x+HALF]),None,fx=S,fy=S)
    c,ids,rej=A.detectMarkers(img,car,parameters=PR); ids=[] if ids is None else list(ids.ravel())
    pred=((2*xy[k-1]-xy[k-2]) if k>=2 else xy[k])-[x0,y0]
    if 0 in ids:
        strict+=1
        if k%3==0: hitcheck+=1; agree+=viapaper(img,rej,pred*S,size,lastang) is not None
        cc=c[ids.index(0)].reshape(4,2); lastang=ang(cc); size=perim(cc)/S; continue
    b=viapaper(img,rej,pred*S,size,lastang)
    if b: rec+=1; wrong+=np.hypot(*(b[1]-(xy[k]-[x0,y0])))>5
miss=n-strict
print(f'GATE {GATE:.0f}px max {MAXBITS} bits: strict {100*strict/n:.1f} %, misses {miss}; via paper recovered {rec} -> total {100*(strict+rec)/n:.1f} %, wrong place {wrong}')
print(f'  sanity on hit frames: paper method also reads car 0 in {agree} of {hitcheck}')
fa=tot=0
for k,r in enumerate(per):
    k2=(k+150)%n
    if np.hypot(*(xy[k2]-xy[k]))<150: continue
    x,y=int(xy[k2,0]),int(xy[k2,1]); f=frame(int(r['i'])); x0,y0=max(x-HALF,0),max(y-HALF,0)
    img=cv2.resize(np.ascontiguousarray(f[y0:y+HALF,x0:x+HALF]),None,fx=S,fy=S)
    _,_,rej=A.detectMarkers(img,car,parameters=PR); tot+=1; fa+=viapaper(img,rej,(xy[k2]-[x0,y0])*S,size,None) is not None
print(f'  ghost check empty track: {fa} false accepts in {tot} crops')
