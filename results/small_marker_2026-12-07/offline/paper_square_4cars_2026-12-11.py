# "Read through the paper square" with 4 cars (2026-12-11): car 0 drives, cars 1-3 stand near the lane.
# For every car and frame: ROI around the predicted position, strict reading (live pipeline: x2, small thresh,
# car dict 1 bit). On a miss: paper-square method for THAT car id. Checks for wrong IDs:
#  A) recovered position close to ANOTHER car -> wrong
#  B) cross test: on every strict hit of car j, try to read car t != j there with the paper method (no angle gate) -> must be 0
import numpy as np, cv2, cv2.aruco as A, sys
D=sys.argv[1]; MAXBITS=int(sys.argv[2]) if len(sys.argv)>2 else 1; GATE=10.0; S=2.0; HALF=96
W,H,STEP=1456,1088,1472; K=W*H//STEP
mm=np.memmap(f'{D}/frames.u8',dtype=np.uint8,mode='r').reshape(-1,H,W)
st=np.genfromtxt(f'{D}/stamps.csv',delimiter=',',names=True); N=len(st); T=st['cam']
def frame(i): return mm[i].ravel()[:K*STEP].reshape(K,STEP)[:,:W]
full=A.custom_dictionary(8,3)
car=A.Dictionary_create(4,3); car.bytesList=full.bytesList[:4].copy(); car.maxCorrectionBits=1
def P(**kw):
    p=A.DetectorParameters_create()
    p.cornerRefinementMethod=A.CORNER_REFINE_CONTOUR; p.cornerRefinementMaxIterations=30; p.cornerRefinementMinAccuracy=0.01
    p.polygonalApproxAccuracyRate=0.05; p.perspectiveRemoveIgnoredMarginPerCell=0.3
    p.adaptiveThreshWinSizeMin=3; p.adaptiveThreshWinSizeMax=15; p.adaptiveThreshWinSizeStep=4
    for k,v in kw.items(): setattr(p,k,v)
    return p
PR=P(errorCorrectionRate=1.0); RATIO=0.624
CODE=[full.getBitsFromByteList(full.bytesList[i:i+1],3) for i in range(8)]
def perim(c): return np.sum(np.hypot(*(np.roll(c,-1,0)-c).T))
def ang(c): d=c[1]-c[0]; return np.degrees(np.arctan2(d[1],d[0]))
def bits(img,c):
    n=4; w=5*n; M=cv2.getPerspectiveTransform(c.astype(np.float32),np.float32([[0,0],[w-1,0],[w-1,w-1],[0,w-1]]))
    q=cv2.warpPerspective(img,M,(w,w),flags=cv2.INTER_NEAREST)
    _,b=cv2.threshold(q,0,255,cv2.THRESH_BINARY+cv2.THRESH_OTSU)
    m=int(0.3*n); out=np.zeros((5,5),np.uint8)
    for y in range(5):
        for x in range(5): out[y,x]=b[y*n+m:(y+1)*n-m,x*n+m:(x+1)*n-m].mean()>127
    return out
def viapaper(img,rej,pred,size,lastang,t):
    best=None
    for rr in rej:
        q=rr.reshape(4,2); cen=q.mean(0)
        if np.hypot(*(cen-pred))>GATE*S: continue
        if not (1.35*size<perim(q)/S<1.95*size): continue
        m=cen+(q-cen)*RATIO
        # decode like a real decoder: distance to every car code over ALL 4 rotations
        dmin=[9]*4; cbest=None
        for j in range(4):
            cc=np.roll(m,-j,0); b=bits(img,cc)
            if b[0].sum()+b[4].sum()+b[1:4,0].sum()+b[1:4,4].sum()>3: continue
            for k in range(4):
                d=int(np.sum(b[1:4,1:4]!=CODE[k]))
                if d<dmin[k]: dmin[k]=d; 
                if k==t and d==dmin[k]: cbest=cc
        if cbest is None or dmin[t]>MAXBITS or not all(dmin[t]<dmin[k] for k in range(4) if k!=t): continue
        if lastang is not None and abs((ang(cbest)-lastang+180)%360-180)>30: continue
        if best is None or dmin[t]<best[0]: best=(dmin[t],cen/S)
    return best
def crop(f,x,y):
    x0,y0=int(max(x-HALF,0)),int(max(y-HALF,0))
    return cv2.resize(np.ascontiguousarray(f[y0:int(y)+HALF,x0:int(x)+HALF]),None,fx=S,fy=S),np.array([x0,y0],float)
# init: full-frame search until all 4 cars seen
trk={}
for i in range(min(N,60)):
    img=cv2.resize(np.ascontiguousarray(frame(i)),None,fx=S,fy=S)
    c,ids,_=A.detectMarkers(img,car,parameters=PR)
    if ids is None: continue
    for cc,j in zip(c,ids.ravel()):
        j=int(j)
        if j not in trk: q=cc.reshape(4,2)/S; trk[j]=dict(hist=[(T[i],q.mean(0))],size=perim(q),ang=ang(q*S))
    if len(trk)==4: start=i; break
print('init cars',sorted(trk),'at frame',start)
stat={t:dict(n=0,strict=0,rec=0,wrongpos=0,lost=0) for t in trk}; recs=[]; cross_try=cross_fa=cross_fa2=0; pairs={}; allpos=[]
for i in range(start+1,N):
    f=frame(i); pos_now={}
    for t,tr in trk.items():
        h=tr['hist']
        if T[i]-h[-1][0]>0.3:
            stat[t]['lost']+=1
            if 'full' not in pos_now:
                fi=cv2.resize(np.ascontiguousarray(f),None,fx=S,fy=S); fc,fid,_=A.detectMarkers(fi,car,parameters=PR)
                pos_now['full']={int(j):cc.reshape(4,2)/S for cc,j in zip(fc,fid.ravel())} if fid is not None else {}
            if t in pos_now['full']:
                q=pos_now['full'][t]; tr['hist']=[(T[i],q.mean(0))]; tr['size']=perim(q); tr['ang']=ang(q*S)
            continue
        pred=h[-1][1] if len(h)<2 else h[-1][1]+(h[-1][1]-h[-2][1])*min(T[i]-h[-1][0],0.1)/max(h[-1][0]-h[-2][0],1e-3)
        img,o=crop(f,*pred); stat[t]['n']+=1
        c,ids,rej=A.detectMarkers(img,car,parameters=PR); ids=[] if ids is None else [int(v) for v in ids.ravel()]
        if t in ids:
            q=c[ids.index(t)].reshape(4,2); pos=q.mean(0)/S+o; stat[t]['strict']+=1
            # cross test B: read the other ids at this car with the paper method
            for u in trk:
                if u==t: continue
                cross_try+=1
                if viapaper(img,rej,q.mean(0),perim(q)/S,None,u) is not None: cross_fa+=1; pairs[(t,u)]=pairs.get((t,u),0)+1
                if viapaper(img,rej,q.mean(0),perim(q)/S,trk[u]['ang'],u) is not None: cross_fa2+=1
            tr['hist'].append((T[i],pos)); tr['hist']=tr['hist'][-3:]; tr['size']=perim(q)/S; tr['ang']=ang(q); pos_now[t]=pos; allpos.append((t,pos))
        else:
            b=viapaper(img,rej,(pred-o)*S,tr['size'],tr['ang'],t)
            if b:
                pos=b[1]+o; stat[t]['rec']+=1
                others=[np.hypot(*(pos-trk[u]['hist'][-1][1])) for u in trk if u!=t]
                if min(others)<20: stat[t]['wrongpos']+=1
                recs.append((i,t,pos)); allpos.append((t,pos)); tr['hist'].append((T[i],pos)); tr['hist']=tr['hist'][-3:]
# position check of car 0 recoveries vs. midpoint of strict neighbours is implicit in the track continuing (no loss)
for t in sorted(stat):
    s=stat[t]; n=max(s['n'],1)
    print(f'car {t}: ROI frames {s["n"]}, strict {100*s["strict"]/n:.1f} %, + paper {s["rec"]} -> {100*(s["strict"]+s["rec"])/n:.1f} %, recovered at another car: {s["wrongpos"]}, lost frames {s["lost"]}')
print(f'cross test with the wrong car\'s angle gate (live case): {cross_fa2} in {cross_try}')
print('  false accepts by (real car, read as):',pairs)
print(f'cross test (read a WRONG id at a real car, no angle gate, max {MAXBITS} bits): {cross_fa} false accepts in {cross_try} tries')
# closest approach of car 0 to the standing cars (px; ~0.9 px/mm at the ceiling? reported in px)
p0=np.array([p for t,p in allpos if t==0])
for u in (1,2,3):
    pu=np.array([p for t,p in allpos if t==u]).mean(0); print(f'closest car 0 -> car {u}: {np.hypot(*(p0-pu).T).min():.0f} px')
