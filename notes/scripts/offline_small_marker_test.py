#!/usr/bin/env python3
"""Offline test: ArUco detection of car 0 in ROI crops of recorded raw frames, several detector options.
Usage: python3 offline_small_marker_test.py <rawdir> [half=96]   (read only, writes results.txt + csv in rawdir)"""
import sys, time, numpy as np, cv2, cv2.aruco as A
D=sys.argv[1]; HALF=int(sys.argv[2]) if len(sys.argv)>2 else 96
W,H,STEP=1456,1088,1472; K=W*H//STEP
mm=np.memmap(f'{D}/frames.u8',dtype=np.uint8,mode='r').reshape(-1,H,W)
N=int(open(f'{D}/info.txt').read().split()[1])
def frame(i): return mm[i].ravel()[:K*STEP].reshape(K,STEP)[:,:W]
dic=A.custom_dictionary(8,3)
def params(thr=False):
    p=A.DetectorParameters_create()
    p.cornerRefinementMethod=A.CORNER_REFINE_CONTOUR; p.cornerRefinementMaxIterations=30; p.cornerRefinementMinAccuracy=0.01
    p.polygonalApproxAccuracyRate=0.05; p.perspectiveRemoveIgnoredMarginPerCell=0.3
    if thr: p.adaptiveThreshWinSizeMin=3; p.adaptiveThreshWinSizeMax=15; p.adaptiveThreshWinSizeStep=4
    return p
M={'A default (live)':(1,params()),'B upscale x2':(2,params()),'C small thresh windows':(1,params(True)),'D x2 + small windows':(2,params(True)),'E upscale x3':(3,params())}
def det(img,sc,p):
    if sc!=1: img=cv2.resize(img,None,fx=sc,fy=sc,interpolation=cv2.INTER_LINEAR)
    c,ids,_=A.detectMarkers(img,dic,parameters=p)
    if ids is None: return []
    return [(int(i),cc.reshape(4,2).mean(0)/sc) for i,cc in zip(ids.ravel(),c)]
# pass 1: reference track of car 0 (full frame, default + x2)
ref=np.full((N,2),np.nan)
for i in range(N):
    f=frame(i)
    for sc in(1,2):
        r=[c for k,c in det(f,sc,params()) if k==0]
        if r: ref[i]=r[0]; break
ok=~np.isnan(ref[:,0]); idx=np.arange(N)
print(f'reference: car 0 found in full frame (default or x2) in {ok.sum()}/{N} frames',flush=True)
R=np.c_[np.interp(idx,idx[ok],ref[ok,0]),np.interp(idx,idx[ok],ref[ok,1])]
# pass 2: ROI crop around the reference, each method
res={k:{'found':0,'wrong':0,'t':[]} for k in M}; per=[]
for i in range(N):
    f=frame(i); x,y=R[i].astype(int); x0,y0=max(x-HALF,0),max(y-HALF,0); crop=np.ascontiguousarray(f[y0:y+HALF,x0:x+HALF]); row=[i,x,y]
    for k,(sc,p) in M.items():
        t=time.perf_counter(); d=det(crop,sc,p); res[k]['t'].append((time.perf_counter()-t)*1000)
        hit=any(j==0 for j,_ in d); res[k]['found']+=hit; res[k]['wrong']+=sum(j!=0 for j,_ in d); row.append(int(hit))
    per.append(row)
np.savetxt(f'{D}/offline_per_frame.csv',np.array(per),fmt='%d',delimiter=',',header='i,x,y,'+','.join(M),comments='')
lines=[f'{N} frames, ROI crop +-{HALF} px around car 0 (OpenCV {cv2.__version__}, 1 thread of this Pi)']
for k,v in res.items():
    t=np.array(v['t']); lines.append(f'{k:24s} found {100*v["found"]/N:5.1f} %  wrong IDs {v["wrong"]:3d}  time per ROI avg {t.mean():5.2f} ms  p95 {np.percentile(t,95):5.2f} ms')
open(f'{D}/offline_results.txt','w').write('\n'.join(lines)+'\n'); print('\n'.join(lines))
