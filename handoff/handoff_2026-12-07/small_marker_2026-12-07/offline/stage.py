import numpy as np, cv2, cv2.aruco as A
exec(open('sweep.py').read().split("V={")[0])
p=P(); miss=0; rej_near=0; rej_none=0
for r in per:
    i,x,y=int(r['i']),int(r['x']),int(r['y']); f=frame(i)
    x0,y0=max(x-HALF,0),max(y-HALF,0); crop=np.ascontiguousarray(f[y0:y+HALF,x0:x+HALF])
    img=cv2.resize(crop,None,fx=2,fy=2)
    c,ids,rej=A.detectMarkers(img,dic,parameters=p)
    if ids is not None and 0 in ids.ravel(): continue
    miss+=1; cx,cy=2*(x-x0),2*(y-y0)
    near=[q for q in rej if np.hypot(*(q.reshape(4,2).mean(0)-[cx,cy]))<30]
    if near: rej_near+=1
    else: rej_none+=1
print('misses',miss,'| square found but bits not read:',rej_near,'| no square found:',rej_none)
