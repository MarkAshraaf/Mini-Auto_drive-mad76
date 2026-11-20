import cv2, numpy as np, time, sys
S=sys.argv[1]; cv2.setNumThreads(2)
d = cv2.aruco.custom_dictionary(8, 3)
p = cv2.aruco.DetectorParameters_create()
p.markerBorderBits=1; p.cornerRefinementMethod=cv2.aruco.CORNER_REFINE_CONTOUR
p.cornerRefinementMaxIterations=30; p.cornerRefinementMinAccuracy=0.01; p.polygonalApproxAccuracyRate=0.05
def t(f,n=40):
    f(); ts=[]
    for _ in range(n):
        a=time.perf_counter(); f(); ts.append((time.perf_counter()-a)*1e3)
    return np.median(ts)
for res in ("800x600","1456x1088"):
    g=cv2.imread(f"{S}/newlens_f4_{res}.png",0); H,W=g.shape
    c,ids,_=cv2.aruco.detectMarkers(g,d,parameters=p)
    full=t(lambda: cv2.aruco.detectMarkers(g,d,parameters=p),20)
    side=np.mean([np.linalg.norm(cc[0][0]-cc[0][1]) for cc in c])
    print(f"== {res}: full image {full:.1f} ms, marker side ~{side:.0f} px")
    for f in (3,5,8):
        half=int(side*f/2)
        rois=[]
        for cc in c:
            cx,cy=cc[0].mean(0).astype(int)
            x0,y0=max(cx-half,0),max(cy-half,0); rois.append(g[y0:min(cy+half,H), x0:min(cx+half,W)])
        found=sum(1 for r in rois if (lambda r: (cv2.aruco.detectMarkers(r,d,parameters=p)[1] is not None))(r))
        one=t(lambda: cv2.aruco.detectMarkers(rois[0],d,parameters=p))
        four=t(lambda: [cv2.aruco.detectMarkers(r,d,parameters=p) for r in rois])
        print(f"  ROI {f}x marker (~{2*half}x{2*half} px): 1 ROI {one:.2f} ms, 4 ROIs {four:.2f} ms, markers found {found}/4")
