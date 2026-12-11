import csv,numpy as np,sys
runs=sys.argv[1:]
A=[]  # per frame: miss, s1,s2,psi,v
for L in runs:
    R=list(csv.DictReader(open(L+'_vis.csv')))
    fr={}
    for r in R:
        if r['s1']=='': fr.setdefault(int(r['seq']),{}); continue
        fr.setdefault(int(r['seq']),{})[int(r['carid'])]=(float(r['t']),float(r['s1']),float(r['s2']),float(r['psi']))
    seqs=sorted(fr); P=[(s,fr[s].get(0)) for s in seqs]
    hit=[(i,p) for i,(s,p) in enumerate(P) if p]
    hi=np.array([i for i,_ in hit]); hp=np.array([p for _,p in hit])
    for i,(s,p) in enumerate(P):
        j=np.searchsorted(hi,i); j0=max(j-1,0); j1=min(j,len(hi)-1)
        q=hp[j0] if p is None else np.array(p)
        # speed from neighbours (~5 hits apart)
        a,b=max(j0-3,0),min(j1+3,len(hi)-1); dt=hp[b][0]-hp[a][0]
        v=np.hypot(hp[b][1]-hp[a][1],hp[b][2]-hp[a][2])/dt if dt>0 else 0
        A.append((p is None,q[1],q[2],q[3],v))
A=np.array(A,float); m=A[:,0]==1
print(f'frames {len(A)}, missed {m.sum()} = {100*m.mean():.1f} %')
ang=np.degrees(np.abs(((A[:,3]+np.pi/4)%(np.pi/2))-np.pi/4))   # 0 = marker axis-aligned, 45 = diagonal
print('by marker angle to the image axes (0 = straight, 45 = diagonal):')
for lo in range(0,45,9):
    k=(ang>=lo)&(ang<lo+9); print(f'  {lo:2d}-{lo+9:2d} deg: {k.sum():5d} frames, missed {100*m[k].mean():5.1f} %')
print('by speed:')
for lo,hi in [(0,.2),(.2,.27),(.27,.32),(.32,.4),(.4,2)]:
    k=(A[:,4]>=lo)&(A[:,4]<hi); print(f'  {lo:.2f}-{hi:.2f} m/s: {k.sum():5d} frames, missed {100*m[k].mean():5.1f} %') if k.sum()>50 else None
print('by place on the track (grid 0.4 m):')
g={}
for x,y,mm in zip(A[:,1],A[:,2],m):
    key=(int(x/0.4),int(y/0.4)); g.setdefault(key,[0,0]); g[key][0]+=1; g[key][1]+=mm
for y in range(3,-1,-1):
    print('  s2 %.1f-%.1f |'%(y*.4,y*.4+.4)+' '.join(f'{100*g[(x,y)][1]/g[(x,y)][0]:5.1f}%' if (x,y) in g and g[(x,y)][0]>40 else '   -  ' for x in range(5)))
print('              '+' '.join(f's1 {x*.4:.1f}' for x in range(5)))
