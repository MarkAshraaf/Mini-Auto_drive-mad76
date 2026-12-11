import numpy as np, cv2, cv2.aruco as A, time
exec(open('sweep.py').read().split("V={")[0])
full=A.custom_dictionary(8,3)
car=A.Dictionary_create(4,3) ; car.bytesList=full.bytesList[:4].copy(); car.maxCorrectionBits=1
V={'D (live now)':(full,P()),
   'D + car dict, 1-bit corr':(car,P(errorCorrectionRate=1.0)),
   'D + car dict, 1-bit, borderErr .5':(car,P(errorCorrectionRate=1.0,maxErroneousBitsInBorderRate=0.5)),
   'D + car dict, NO corr (check)':(car,P(errorCorrectionRate=0.0))}
res={k:[0,0,0.0] for k in V}; byid={k:{} for k in V}
for r in per:
    i,x,y=int(r['i']),int(r['x']),int(r['y']); f=frame(i)
    crop=np.ascontiguousarray(f[max(y-HALF,0):y+HALF,max(x-HALF,0):x+HALF]); img=cv2.resize(crop,None,fx=2,fy=2)
    for k,(dd,p) in V.items():
        t=time.perf_counter(); c,ids,_=A.detectMarkers(img,dd,parameters=p); res[k][2]+=time.perf_counter()-t
        ids=[] if ids is None else list(ids.ravel())
        res[k][0]+=0 in ids; res[k][1]+=sum(j!=0 for j in ids)
        for j in ids:
            if j!=0: byid[k][j]=byid[k].get(j,0)+1
n=len(per)
for k,(f_,w,t) in res.items(): print(f'{k:36s} found {100*f_/n:5.1f} %  wrong IDs {w:3d} {byid[k]}  {1000*t/n:4.2f} ms/ROI')
