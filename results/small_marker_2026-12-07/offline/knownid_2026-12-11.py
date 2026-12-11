# Offline test "read with the known ID" (2026-12-11). Live pipeline D + car dict 1-bit; for frames where car 0 is
# NOT read, look at the rejected squares and accept one only if: centre within GATE px of the prediction (from the
# 2 previous frames), size within +-30 % of car 0's size, marker angle within 30 deg of the last strict reading,
# bits <= MAXBITS from car 0's code and strictly closer to car 0 than to cars 1-3, border cells black.
import numpy as np, cv2, cv2.aruco as A, sys
exec(open('sweep.py').read().split("V={")[0])
full=A.custom_dictionary(8,3)
car=A.Dictionary_create(4,3); car.bytesList=full.bytesList[:4].copy(); car.maxCorrectionBits=1
PR=P(errorCorrectionRate=1.0); S=2.0
CODE=[full.getBitsFromByteList(full.bytesList[i:i+1],3) for i in range(8)]
GATE=float(sys.argv[1]) if len(sys.argv)>1 else 10.0; MAXBITS=int(sys.argv[2]) if len(sys.argv)>2 else 2
def bits(img,c):
    n=4; w=5*n; M=cv2.getPerspectiveTransform(c.astype(np.float32),np.float32([[0,0],[w-1,0],[w-1,w-1],[0,w-1]]))
    q=cv2.warpPerspective(img,M,(w,w),flags=cv2.INTER_NEAREST)
    _,b=cv2.threshold(q,0,255,cv2.THRESH_BINARY+cv2.THRESH_OTSU)
    m=int(0.3*n); out=np.zeros((5,5),np.uint8)
    for y in range(5):
        for x in range(5):
            cell=b[y*n+m:(y+1)*n-m,x*n+m:(x+1)*n-m]; out[y,x]=cell.mean()>127
    return out
def ang(c): d=c[1]-c[0]; return np.degrees(np.arctan2(d[1],d[0]))
def known(img,rej,pred,size,lastang,exclude=()):
    best=None
    for r in rej:
        c=r.reshape(4,2); cen=c.mean(0)
        if np.hypot(*(cen-pred))>GATE*S: continue
        per=np.sum(np.hypot(*(np.roll(c,-1,0)-c).T))/S
        if not (0.7*size<per<1.3*size): continue
        if any(np.hypot(*(cen/S-e))<20 for e in exclude): continue
        for j in range(4):
            cc=np.roll(c,-j,0)
            if lastang is not None and abs((ang(cc)-lastang+180)%360-180)>30: continue
            b=bits(img,cc)
            if b[0].sum()+b[4].sum()+b[1:4,0].sum()+b[1:4,4].sum()>2: continue   # border must be black
            inner=b[1:4,1:4]; d=[np.sum(inner!=CODE[k]) for k in range(4)]
            if d[0]<=MAXBITS and all(d[0]<d[k] for k in (1,2,3)):
                if best is None or d[0]<best[0]: best=(d[0],cen/S)
    return best
xy=np.array([[r['x'],r['y']] for r in per],float); n=len(per)
strict=rec=recwrong=0; lastang=None; size=56.0; dist=[]
for k,r in enumerate(per):
    i,x,y=int(r['i']),int(r['x']),int(r['y']); f=frame(i)
    x0,y0=max(x-HALF,0),max(y-HALF,0); img=cv2.resize(np.ascontiguousarray(f[y0:y+HALF,x0:x+HALF]),None,fx=S,fy=S)
    c,ids,rej=A.detectMarkers(img,car,parameters=PR); ids=[] if ids is None else list(ids.ravel())
    if 0 in ids:
        strict+=1; cc=c[ids.index(0)].reshape(4,2); lastang=ang(cc); size=np.sum(np.hypot(*(np.roll(cc,-1,0)-cc).T))/S; continue
    pred=(2*xy[k-1]-xy[k-2] if k>=2 else xy[k])-[x0,y0]
    b=known(img,rej,pred*S,size,lastang)
    if b:
        rec+=1; e=np.hypot(*(b[1]-(xy[k]-[x0,y0]))); dist.append(e); recwrong+=e>5
miss=n-strict
print(f'GATE {GATE:.0f} px, max {MAXBITS} bits | frames {n}: strict {strict} ({100*strict/n:.1f} %), missed {miss}')
print(f'  known-ID recovered {rec} of {miss} misses -> total {100*(strict+rec)/n:.1f} %; recovered but >5 px from true position: {recwrong}; mean error {np.mean(dist) if dist else 0:.1f} px')
# ghost check 1: crops of the track where car 0 is NOT (position from 150 frames later/earlier, > 150 px away)
fa=tot=0
for k,r in enumerate(per):
    k2=(k+150)%n; x,y=int(xy[k2,0]),int(xy[k2,1])
    if np.hypot(*(xy[k2]-xy[k]))<150: continue
    f=frame(int(r['i'])); x0,y0=max(x-HALF,0),max(y-HALF,0)
    img=cv2.resize(np.ascontiguousarray(f[y0:y+HALF,x0:x+HALF]),None,fx=S,fy=S)
    c,ids,rej=A.detectMarkers(img,car,parameters=PR); tot+=1
    fa+=known(img,rej,(xy[k2]-[x0,y0])*S,size,None) is not None
print(f'  ghost check, empty track crops (no car 0): {fa} false accepts in {tot} crops')
# ghost check 2: crops centred on the frame markers, without and with the frame-marker exclusion
f=frame(int(per[0]['i'])); c,ids,_=A.detectMarkers(np.ascontiguousarray(f),full,parameters=P())
fm={int(j):cc.reshape(4,2) for j,cc in zip(ids.ravel(),c) if j>=4}
for j,cc in sorted(fm.items()):
    cen=cc.mean(0); acc=[0,0]
    for r in per[::5]:
        g=frame(int(r['i'])); x,y=int(cen[0]),int(cen[1]); x0,y0=max(x-HALF,0),max(y-HALF,0)
        img=cv2.resize(np.ascontiguousarray(g[y0:y+HALF,x0:x+HALF]),None,fx=S,fy=S)
        _,_,rej=A.detectMarkers(img,car,parameters=PR)
        acc[0]+=known(img,rej,(cen-[x0,y0])*S,size,None) is not None
        acc[1]+=known(img,rej,(cen-[x0,y0])*S,size,None,exclude=[cen-[x0,y0]]) is not None
    per_=np.sum(np.hypot(*(np.roll(cc,-1,0)-cc).T))
    print(f'  frame marker {j} (perimeter {per_:.0f} px vs car {size:.0f}): accepted as car 0 in {acc[0]} of {len(per[::5])} frames, with exclusion {acc[1]}')
