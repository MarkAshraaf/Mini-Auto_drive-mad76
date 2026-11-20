import cv2, numpy as np, time, sys
S=sys.argv[1]
cv2.setNumThreads(2)
d = cv2.aruco.custom_dictionary(8, 3)
p = cv2.aruco.DetectorParameters_create()
p.markerBorderBits=1; p.cornerRefinementMethod=cv2.aruco.CORNER_REFINE_CONTOUR
p.cornerRefinementMaxIterations=30; p.cornerRefinementMinAccuracy=0.01; p.polygonalApproxAccuracyRate=0.05
K8=np.array([[1100.59,0,396.56],[0,1106.40,300.84],[0,0,1]]); D=np.array([-0.6756,1.0742,0.00015,-0.00686,-1.4658])
def t(f,n=60):
    f(); ts=[]
    for _ in range(n):
        a=time.perf_counter(); f(); ts.append((time.perf_counter()-a)*1e3)
    return np.median(ts)
for name,img,scale in [("800x600",S+"/newlens_f4_800x600.png",1.0),("1456x1088",S+"/newlens_f4_1456x1088.png",1456/800)]:
    bgr=cv2.imread(img); h,w=bgr.shape[:2]
    rgba=cv2.cvtColor(bgr,cv2.COLOR_BGR2RGBA)
    gray=cv2.cvtColor(bgr,cv2.COLOR_BGR2GRAY)
    K=K8.copy(); K[:2]*=scale
    out=(int(w*1.075),int(h*1.075))
    m1,m2=cv2.initUndistortRectifyMap(K,D,None,K,out,cv2.CV_16SC2)
    und=cv2.remap(bgr,m1,m2,cv2.INTER_LINEAR)
    c,ids,_=cv2.aruco.detectMarkers(bgr,d,parameters=p)
    pts=np.concatenate(c).reshape(-1,1,2) if c else np.zeros((20,1,2),np.float32)
    r={}
    r["rgba->bgr (cv_bridge)"]=t(lambda: cv2.cvtColor(rgba,cv2.COLOR_RGBA2BGR))
    r["copy raw rgba (memcpy)"]=t(lambda: rgba.copy())
    r["remap colour (full undistort)"]=t(lambda: cv2.remap(bgr,m1,m2,cv2.INTER_LINEAR))
    r["remap gray (full undistort)"]=t(lambda: cv2.remap(gray,m1,m2,cv2.INTER_LINEAR))
    r["detect on undistorted colour"]=t(lambda: cv2.aruco.detectMarkers(und,d,parameters=p),30)
    r["detect on raw colour"]=t(lambda: cv2.aruco.detectMarkers(bgr,d,parameters=p),30)
    r["detect on raw gray"]=t(lambda: cv2.aruco.detectMarkers(gray,d,parameters=p),30)
    r["undistortPoints (corners only)"]=t(lambda: cv2.undistortPoints(pts,K,D,P=K))
    print(f"== {name}: markers found {0 if ids is None else len(ids)} {[] if ids is None else ids.ravel().tolist()}, rgba {rgba.nbytes/1e6:.1f} MB")
    for k,v in r.items(): print(f"  {k:34s} {v:7.2f} ms")
