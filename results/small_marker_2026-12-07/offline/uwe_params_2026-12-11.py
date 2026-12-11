import numpy as np, cv2, cv2.aruco as A, time
exec(open('sweep.py').read().split("V={")[0])
full=A.custom_dictionary(8,3)
car=A.Dictionary_create(4,3); car.bytesList=full.bytesList[:4].copy(); car.maxCorrectionBits=1
R=dict(errorCorrectionRate=1.0)
V={'LIVE NOW: zoom x2, car dict, rate 1.0':(2,car,P(**R)),
   'zoom x2, car dict, rate 0.8':(2,car,P(errorCorrectionRate=0.8)),
   'zoom x2 + minMarkerPerimeterRate 0.01':(2,car,P(minMarkerPerimeterRate=0.01,**R)),
   'zoom x2 + minDistanceToBorder 0':(2,car,P(minDistanceToBorder=0,**R)),
   'zoom x2 + CORNER_REFINE_SUBPIX':(2,car,P(cornerRefinementMethod=A.CORNER_REFINE_SUBPIX,**R)),
   'zoom OFF, car dict, rate 1.0':(1,car,P(**R)),
   'zoom OFF + minMarkerPerimeterRate 0.01':(1,car,P(minMarkerPerimeterRate=0.01,**R)),
   'zoom OFF + minPerimRate 0.005':(1,car,P(minMarkerPerimeterRate=0.005,**R)),
   'zoom OFF + minDistanceToBorder 0':(1,car,P(minDistanceToBorder=0,**R))}
res={k:[0,0,0.0] for k in V}; cand={k:0 for k in V}
for r in per:
    i,x,y=int(r['i']),int(r['x']),int(r['y']); f=frame(i)
    crop=np.ascontiguousarray(f[max(y-HALF,0):y+HALF,max(x-HALF,0):x+HALF])
    for k,(s,dd,p) in V.items():
        img=crop if s==1 else cv2.resize(crop,None,fx=s,fy=s)
        t=time.perf_counter(); c,ids,rej=A.detectMarkers(img,dd,parameters=p); res[k][2]+=time.perf_counter()-t
        ids=[] if ids is None else list(ids.ravel())
        res[k][0]+=0 in ids; res[k][1]+=sum(j!=0 for j in ids); cand[k]+=(len(ids)+len(rej))>0
n=len(per); print(f'{n} ROI crops (car 0, track G, 21 mm, recorded 2026-12-07)')
for k,(f_,w,t) in res.items(): print(f'{k:40s} found {100*f_/n:5.1f} %  square found {100*cand[k]/n:5.1f} %  wrong IDs {w:3d}  {1000*t/n:4.2f} ms/ROI')
