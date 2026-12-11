import numpy as np, cv2, cv2.aruco as A, itertools
exec(open('sweep.py').read().split("V={")[0])
full=A.custom_dictionary(8,3)
def car(b): d=A.Dictionary_create(4,3); d.bytesList=full.bytesList[:4].copy(); d.maxCorrectionBits=b; return d
# how many of all 512 possible 3x3 bit patterns would be accepted as a car
bits=lambda i:[full.getBitsFromByteList(full.bytesList[i:i+1],3)]
B=[full.getBitsFromByteList(full.bytesList[i:i+1],3) for i in range(8)]
rots=lambda m:[np.rot90(m,k) for k in range(4)]
for t in (1,2):
    acc=0
    for v in itertools.product([0,1],repeat=9):
        m=np.array(v,np.uint8).reshape(3,3)
        acc+=any(np.sum(m!=r)<=t for i in range(4) for r in rots(B[i]))
    print(f'{t}-bit correction: {acc} of 512 random bit patterns accepted as a car ({100*acc/512:.0f} %)')
for i in range(4,8):
    print(f'frame marker {i}: min distance to cars 0-3 =',min(np.sum(B[i]!=r) for j in range(4) for r in rots(B[j])))
V={'car dict, 1 bit (live)':car(1),'car dict, 2 bits':car(2)}
res={k:[0,0] for k in V}
for r in per:
    i,x,y=int(r['i']),int(r['x']),int(r['y']); f=frame(i)
    img=cv2.resize(np.ascontiguousarray(f[max(y-HALF,0):y+HALF,max(x-HALF,0):x+HALF]),None,fx=2,fy=2)
    for k,d in V.items():
        c,ids,_=A.detectMarkers(img,d,parameters=P(errorCorrectionRate=1.0)); ids=[] if ids is None else list(ids.ravel())
        res[k][0]+=0 in ids; res[k][1]+=sum(j!=0 for j in ids)
for k,(f_,w) in res.items(): print(f'{k:24s} car 0 found {100*f_/len(per):5.1f} %  wrong IDs {w}')
