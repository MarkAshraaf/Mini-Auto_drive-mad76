import numpy as np, cv2, cv2.aruco as A
D='/home/maaziz/src/mad-thesis/results/raw/G_21mm_1207'
W,H,STEP=1456,1088,1472; K=W*H//STEP
mm=np.memmap(f'{D}/frames.u8',dtype=np.uint8,mode='r').reshape(-1,H,W)
def frame(i): return mm[i].ravel()[:K*STEP].reshape(K,STEP)[:,:W]
per=np.genfromtxt(f'{D}/offline_per_frame.csv',delimiter=',',names=True)
cols=per.dtype.names; dcol=[c for c in cols if c.startswith('D')][0]
miss=per[per[dcol]==0]; hit=per[per[dcol]==1]
print('D misses',len(miss),'of',len(per))
# position of misses
for name,s in (('miss',miss),('hit',hit)):
    print(name,'y px quartiles',np.percentile(s['y'],[10,50,90]).round(),'x',np.percentile(s['x'],[10,50,90]).round())
# brightness/contrast of a small patch around the marker (+-12 px) for hits vs misses
def stats(s):
    m=[];c=[];sh=[]
    for r in s:
        f=frame(int(r['i'])); x,y=int(r['x']),int(r['y']); p=f[y-12:y+12,x-12:x+12].astype(float)
        m.append(p.mean()); c.append(p.max()-p.min()); sh.append(cv2.Laplacian(p,cv2.CV_64F).var())
    return np.median(m),np.median(c),np.median(sh)
print('hit  patch mean/contrast/sharpness', np.round(stats(hit),1))
print('miss patch mean/contrast/sharpness', np.round(stats(miss),1))
# mosaic of 24 misses and 8 hits, x6 nearest for viewing
tiles=[]
for s,n in ((miss,24),(hit,8)):
    sel=s[np.linspace(0,len(s)-1,n).astype(int)]
    for r in sel:
        f=frame(int(r['i'])); x,y=int(r['x']),int(r['y'])
        p=cv2.resize(f[y-20:y+20,x-20:x+20],None,fx=5,fy=5,interpolation=cv2.INTER_NEAREST)
        p=cv2.cvtColor(p,cv2.COLOR_GRAY2BGR); cv2.putText(p,f"{int(r['i'])} {'MISS' if s is miss else 'hit'}",(3,15),0,0.45,(0,0,255) if s is miss else (0,200,0),1)
        tiles.append(p)
rows=[np.hstack(tiles[k:k+8]) for k in range(0,32,8)]
cv2.imwrite('miss_mosaic.png',np.vstack(rows))
