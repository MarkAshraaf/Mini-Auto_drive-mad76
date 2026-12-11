import numpy as np, cv2, cv2.aruco as A, time
D='/home/maaziz/src/mad-thesis/results/raw/G_21mm_1207'
W,H,STEP=1456,1088,1472; K=W*H//STEP; HALF=96
mm=np.memmap(f'{D}/frames.u8',dtype=np.uint8,mode='r').reshape(-1,H,W)
def frame(i): return mm[i].ravel()[:K*STEP].reshape(K,STEP)[:,:W]
per=np.genfromtxt(f'{D}/offline_per_frame.csv',delimiter=',',names=True)
dic=A.custom_dictionary(8,3)
def P(**kw):
    p=A.DetectorParameters_create()
    p.cornerRefinementMethod=A.CORNER_REFINE_CONTOUR; p.cornerRefinementMaxIterations=30; p.cornerRefinementMinAccuracy=0.01
    p.polygonalApproxAccuracyRate=0.05; p.perspectiveRemoveIgnoredMarginPerCell=0.3
    p.adaptiveThreshWinSizeMin=3; p.adaptiveThreshWinSizeMax=15; p.adaptiveThreshWinSizeStep=4
    for k,v in kw.items(): setattr(p,k,v)
    return p
V={'D (live now)':(2,P(),cv2.INTER_LINEAR),
 'D + borderErr 0.6':(2,P(maxErroneousBitsInBorderRate=0.6),cv2.INTER_LINEAR),
 'D + borderErr 0.6 + errCorr 1':(2,P(maxErroneousBitsInBorderRate=0.6,errorCorrectionRate=1.0),cv2.INTER_LINEAR),
 'D + borderErr 1.0 + errCorr 1':(2,P(maxErroneousBitsInBorderRate=1.0,errorCorrectionRate=1.0),cv2.INTER_LINEAR),
 'D + borderErr 0.6 + Otsu 2':(2,P(maxErroneousBitsInBorderRate=0.6,minOtsuStdDev=2.0),cv2.INTER_LINEAR),
 'D cubic + borderErr 0.6':(2,P(maxErroneousBitsInBorderRate=0.6),cv2.INTER_CUBIC),
}
res={k:[0,0,0.0] for k in V}
for r in per:
    i,x,y=int(r['i']),int(r['x']),int(r['y']); f=frame(i)
    crop=np.ascontiguousarray(f[max(y-HALF,0):y+HALF,max(x-HALF,0):x+HALF])
    for k,(sc,p,interp) in V.items():
        t=time.perf_counter(); img=cv2.resize(crop,None,fx=sc,fy=sc,interpolation=interp)
        c,ids,_=A.detectMarkers(img,dic,parameters=p); res[k][2]+=time.perf_counter()-t
        ids=[] if ids is None else list(ids.ravel())
        res[k][0]+=0 in ids; res[k][1]+=sum(j!=0 for j in ids)
n=len(per)
for k,(f_,w,t) in res.items(): print(f'{k:32s} found {100*f_/n:5.1f} %  wrong IDs {w:3d}  {1000*t/n:4.2f} ms/ROI')
