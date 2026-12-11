import numpy as np, cv2, cv2.aruco as A, time
exec(open('sweep.py').read().split("V={")[0])
full=A.custom_dictionary(8,3)
car=A.Dictionary_create(4,3); car.bytesList=full.bytesList[:4].copy(); car.maxCorrectionBits=1
V={'LIVE: car dict, minMarkerDistanceRate 0.05 (default)':(car,P(errorCorrectionRate=1.0)),
   'car dict, minMarkerDistanceRate 0.02':(car,P(errorCorrectionRate=1.0,minMarkerDistanceRate=0.02)),
   'car dict, minMarkerDistanceRate 0.01':(car,P(errorCorrectionRate=1.0,minMarkerDistanceRate=0.01)),
   'car dict, minMarkerDistanceRate 0.001':(car,P(errorCorrectionRate=1.0,minMarkerDistanceRate=0.001)),
   'full dict, NO correction, minMarkerDistanceRate 0.01':(full,P(minMarkerDistanceRate=0.01))}
res={k:[0,0,0.0] for k in V}
for r in per:
    i,x,y=int(r['i']),int(r['x']),int(r['y']); f=frame(i)
    img=cv2.resize(np.ascontiguousarray(f[max(y-HALF,0):y+HALF,max(x-HALF,0):x+HALF]),None,fx=2,fy=2)
    for k,(d,p) in V.items():
        t=time.perf_counter(); c,ids,_=A.detectMarkers(img,d,parameters=p); res[k][2]+=time.perf_counter()-t
        ids=[] if ids is None else list(ids.ravel()); res[k][0]+=0 in ids; res[k][1]+=sum(j!=0 for j in ids)
n=len(per)
for k,(f_,w,t) in res.items(): print(f'{k:55s} found {100*f_/n:5.1f} %  wrong IDs {w:3d}  {1000*t/n:4.2f} ms/ROI')
