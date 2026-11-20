import cv2, numpy as np, time, sys
S=sys.argv[1]
d = cv2.aruco.custom_dictionary(8, 3)
def P(**kw):
    p = cv2.aruco.DetectorParameters_create()
    p.markerBorderBits=1; p.cornerRefinementMethod=cv2.aruco.CORNER_REFINE_CONTOUR
    p.cornerRefinementMaxIterations=30; p.cornerRefinementMinAccuracy=0.01; p.polygonalApproxAccuracyRate=0.05
    for k,v in kw.items(): setattr(p,k,v)
    return p
g=cv2.imread(S+"/newlens_f4_1456x1088.png",0)
def t(f,n=20):
    f(); ts=[]
    for _ in range(n):
        a=time.perf_counter(); f(); ts.append((time.perf_counter()-a)*1e3)
    return np.median(ts)
for th in (1,2,3):
    cv2.setNumThreads(th); p=P()
    print(f"threads={th}: detect gray 1456x1088 {t(lambda: cv2.aruco.detectMarkers(g,d,parameters=p)):.1f} ms")
cv2.setNumThreads(2)
p=P(adaptiveThreshWinSizeMax=13)
c,ids,_=cv2.aruco.detectMarkers(g,d,parameters=p)
print(f"threads=2, fewer threshold windows (3..13): {t(lambda: cv2.aruco.detectMarkers(g,d,parameters=p)):.1f} ms, found {sorted(ids.ravel().tolist()) if ids is not None else []}")
