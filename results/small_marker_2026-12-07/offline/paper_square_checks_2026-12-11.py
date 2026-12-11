import sys; sys.argv=['x','10','1']
src=open('/tmp/claude-1004/s/891017565132/scratchpad/paper.py').read()
exec(src.split("strict=rec=wrong")[0])
# wrong-place detail
lastang=None; size=52.0
for k,r in enumerate(per):
    i,x,y=int(r['i']),int(r['x']),int(r['y']); f=frame(i); x0,y0=max(x-HALF,0),max(y-HALF,0)
    img=cv2.resize(np.ascontiguousarray(f[y0:y+HALF,x0:x+HALF]),None,fx=S,fy=S)
    c,ids,rej=A.detectMarkers(img,car,parameters=PR); ids=[] if ids is None else list(ids.ravel())
    if 0 in ids: cc=c[ids.index(0)].reshape(4,2); lastang=ang(cc); size=perim(cc)/S; continue
    pred=((2*xy[k-1]-xy[k-2]) if k>=2 else xy[k])-[x0,y0]; b=viapaper(img,rej,pred*S,size,lastang)
    if b:
        e=np.hypot(*(b[1]-(xy[k]-[x0,y0])))
        if e>5: print(f'  k={k}: recovered {e:.1f} px from the interpolated position; neighbours hit? {[(j, int(per[j]["D_x2__small_windows"])) for j in (k-1,k+1)]}, step between neighbours {np.hypot(*(xy[k+1]-xy[k-1])):.1f} px')
# frame-marker ghost check
f=frame(int(per[0]['i'])); c,ids,_=A.detectMarkers(np.ascontiguousarray(f),full,parameters=P())
for j,cc in sorted({int(j):cc.reshape(4,2) for j,cc in zip(ids.ravel(),c) if j>=4}.items()):
    cen=cc.mean(0); acc=0
    for r in per[::5]:
        g=frame(int(r['i'])); x,y=int(cen[0]),int(cen[1]); x0,y0=max(x-HALF,0),max(y-HALF,0)
        img=cv2.resize(np.ascontiguousarray(g[y0:y+HALF,x0:x+HALF]),None,fx=S,fy=S)
        _,_,rej=A.detectMarkers(img,car,parameters=PR); acc+=viapaper(img,rej,(cen-[x0,y0])*S,52.0,None) is not None
    print(f'  frame marker {j}: paper method accepts car 0 in {acc} of {len(per[::5])} frames')
