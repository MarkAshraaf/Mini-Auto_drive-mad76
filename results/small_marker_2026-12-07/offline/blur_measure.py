#!/usr/bin/env python3
"""Measure motion blur of car 0's marker in raw Y frames (2026-12-09). Read only.
Usage: python3 blur_measure.py <rawdir> [exposure_us=3500]
Detects car 0 (ROI tracking, x2 + small windows + car dictionary = live G4 settings), speed from the marker
centre in px over the camera stamps, edge width (10-90 %) of the 4 outer marker edges at their midpoints.
Motion blur estimate = widest edge - narrowest edge (edges along the motion stay sharp); edge width = step / max gradient over +-2.5 px."""
import sys, numpy as np, cv2, cv2.aruco as A
D=sys.argv[1]; EXP=float(sys.argv[2]) if len(sys.argv)>2 else 3500.0
W,H,STEP=1456,1088,1472; K=W*H//STEP
N=int(open(f'{D}/info.txt').read().split()[1])
mm=np.memmap(f'{D}/frames.u8',dtype=np.uint8,mode='r').reshape(-1,H,W)
def frame(i): return mm[i].ravel()[:K*STEP].reshape(K,STEP)[:,:W]
st=np.genfromtxt(f'{D}/stamps.csv',delimiter=',',names=True)['cam'][:N]
full=A.custom_dictionary(8,3); car=A.Dictionary_create(4,3); car.bytesList=full.bytesList[:4].copy(); car.maxCorrectionBits=1
p=A.DetectorParameters_create(); p.cornerRefinementMethod=A.CORNER_REFINE_CONTOUR; p.cornerRefinementMaxIterations=30
p.cornerRefinementMinAccuracy=0.01; p.polygonalApproxAccuracyRate=0.05; p.perspectiveRemoveIgnoredMarginPerCell=0.3
p.adaptiveThreshWinSizeMin=3; p.adaptiveThreshWinSizeMax=15; p.adaptiveThreshWinSizeStep=4; p.errorCorrectionRate=1.0
def det(img,x0,y0,sc=2):
    s=cv2.resize(img,None,fx=sc,fy=sc,interpolation=cv2.INTER_LINEAR)
    c,ids,_=A.detectMarkers(s,car,parameters=p)
    if ids is None: return None
    for cc,i in zip(c,ids.ravel()):
        if i==0: return cc.reshape(4,2)/sc+(0.5/sc-0.5)+[x0,y0]
    return None
def edge_width(img,a,b,out):
    # short profile (+-2.5 px) through the midpoint of edge a-b, perpendicular to it;
    # edge width = intensity step / steepest gradient [px] (a sharp step gives ~1 px, blur makes it wider)
    m=(a+b)/2; e=(b-a)/np.linalg.norm(b-a); nrm=np.array([e[1],-e[0]])
    s=np.arange(-2.5,2.51,0.125); pts=(m+np.outer(s,nrm)).astype(np.float32)
    prof=cv2.remap(img,pts[:,0].reshape(1,-1),pts[:,1].reshape(1,-1),cv2.INTER_LINEAR).ravel()
    step=prof.max()-prof.min()
    if step<30: return np.nan
    g=np.abs(np.gradient(prof,0.125)).max()
    return step/g
pos=[None]*N; cor=[None]*N; last=None
for i in range(N):
    f=frame(i)
    if last is None: x0,y0,x1,y1=0,0,W,K
    else: x0,y0=max(int(last[0])-150,0),max(int(last[1])-150,0); x1,y1=min(int(last[0])+150,W),min(int(last[1])+150,K)
    c=det(np.ascontiguousarray(f[y0:y1,x0:x1]),x0,y0, 1 if last is None else 2)
    if c is None and last is not None: c=None
    if c is not None: cor[i]=c; pos[i]=c.mean(0); last=pos[i]
    elif last is not None and i>0 and pos[i-1] is None and (i<2 or pos[i-2] is None): last=None
rows=[]
for i in range(1,N-1):
    if cor[i] is None or pos[i-1] is None or pos[i+1] is None: continue
    v=np.linalg.norm(pos[i+1]-pos[i-1])/(st[i+1]-st[i-1])          # px/s
    f=frame(i).astype(np.float32); c=cor[i]; ctr=c.mean(0)
    w=[edge_width(f,c[k],c[(k+1)%4],ctr) for k in range(4)]
    if np.any(np.isnan(w)): continue
    side=np.mean([np.linalg.norm(c[k]-c[(k+1)%4]) for k in range(4)])
    rows.append((i,v,v*EXP*1e-6,max(w)-min(w),max(w),min(w),side))
R=np.array(rows); found=sum(c is not None for c in cor)
np.savetxt(f'{D}/blur_per_frame.csv',R,delimiter=',',fmt='%.3f',header='i,speed_px_s,blur_calc_px,blur_meas_px,edge_max_px,edge_min_px,marker_side_px',comments='')
pxm=R[:,6].mean()/0.021
L=[f'{D}: {N} frames, car 0 found {found} ({100*found/N:.1f} %), exposure {EXP:.0f} us, marker side {R[:,6].mean():.1f} px (= {pxm:.0f} px/m)']
for lo,hi in [(0,0.1),(0.1,0.3),(0.3,0.45),(0.45,0.6),(0.6,0.8),(0.8,2)]:
    m=(R[:,1]/pxm>=lo)&(R[:,1]/pxm<hi)
    if m.sum()>=5: L.append(f'  v {lo:.2f}-{hi:.2f} m/s: n {m.sum():4d}  blur calc {R[m,2].mean():.2f} px  measured (widest-narrowest edge) {R[m,3].mean():.2f} px  sharpest edge {R[m,5].mean():.2f} px')
open(f'{D}/blur_results.txt','w').write('\n'.join(L)+'\n'); print('\n'.join(L))
