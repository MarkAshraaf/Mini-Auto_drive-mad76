import sys; sys.argv=['x','10','1']
exec(open('/tmp/claude-1004/s/891017565132/scratchpad/knownid.py').read().split("xy=np.array")[0])
import matplotlib; matplotlib.use('Agg'); import matplotlib.pyplot as plt
def perim(c): return np.sum(np.hypot(*(np.roll(c,-1,0)-c).T))
RATIO=0.624; xy=np.array([[r['x'],r['y']] for r in per],float); shown=0
fig,ax=plt.subplots(1,3,figsize=(11,3.9))
# panel 1: a hit (black border found), panels 2-3: misses rescued via paper square
for k,r in enumerate(per):
    if k<2: continue
    i,x,y=int(r['i']),int(r['x']),int(r['y']); f=frame(i); x0,y0=max(x-HALF,0),max(y-HALF,0)
    img=cv2.resize(np.ascontiguousarray(f[y0:y+HALF,x0:x+HALF]),None,fx=S,fy=S)
    c,ids,rej=A.detectMarkers(img,car,parameters=PR); ids=[] if ids is None else list(ids.ravel())
    pred=((2*xy[k-1]-xy[k-2]))-[x0,y0]
    cx,cy=(xy[k]-[x0,y0])*S; w=40
    if shown==0 and 0 in ids:
        q=c[ids.index(0)].reshape(4,2); a=ax[0]; a.imshow(img,cmap='gray',vmin=0,vmax=255)
        a.add_patch(plt.Polygon(q,fill=False,ec='lime',lw=2)); a.set_title('Normal case: black border found\n(ArUco reads car 0)',fontsize=9)
        a.set_xlim(cx-w,cx+w); a.set_ylim(cy+w,cy-w); shown=1; continue
    if shown>=1 and 0 not in ids:
        for rr in rej:
            q=rr.reshape(4,2); cen=q.mean(0)
            if np.hypot(*(cen-pred*S))>10*S or not (1.35*52<perim(q)/S<1.95*60): continue
            a=ax[shown]; a.imshow(img,cmap='gray',vmin=0,vmax=255)
            a.add_patch(plt.Polygon(q,fill=False,ec='orange',lw=2)); a.add_patch(plt.Polygon(cen+(q-cen)*RATIO,fill=False,ec='lime',lw=2,ls='--'))
            a.set_title('Miss: border not found (diagonal)\norange = paper square, green = marker (x0.624)',fontsize=9)
            a.set_xlim(cen[0]-w,cen[0]+w); a.set_ylim(cen[1]+w,cen[1]-w); shown+=1; break
    if shown==3: break
for a in ax: a.set_xticks([]); a.set_yticks([])
plt.tight_layout(); plt.savefig('/home/maaziz/src/mad-thesis/reports/fig_2026-12-11/method.png',dpi=150,bbox_inches='tight'); print('ok',shown)
