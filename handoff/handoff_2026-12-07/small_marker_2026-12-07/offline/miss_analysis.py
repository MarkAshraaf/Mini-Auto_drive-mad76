import sys, csv, numpy as np, yaml, matplotlib; matplotlib.use('Agg'); import matplotlib.pyplot as plt
lab=sys.argv[1]; trk=sys.argv[2]
rows=list(csv.DictReader(open(f'{lab}_vis.csv')))
# one row per message; found = carid '0'
fr=[]
for r in rows:
    f = r['carid']=='0'
    fr.append((float(r['t']), f, float(r['s1']) if f else np.nan, float(r['s2']) if f else np.nan))
fr=np.array(fr,float); t=fr[:,0]; f=fr[:,1]>0; s=fr[:,2:4]
# moving part: after first motion
fi=np.where(f)[0]
d=np.r_[0,np.hypot(*np.diff(s[fi],axis=0).T)]; dt=np.r_[1,np.diff(t[fi])]; v=d/np.maximum(dt,1e-3)
mov=fi[np.argmax(v>0.05)] if (v>0.05).any() else 0
print(f'frames total {len(t)}, from motion start {len(t)-mov}; found overall {f.mean()*100:.1f} %, while driving {f[mov:].mean()*100:.1f} %')
# interpolate positions of missed frames
S=np.c_[np.interp(t,t[fi],s[fi,0]),np.interp(t,t[fi],s[fi,1])]
V=np.r_[0,np.hypot(*np.diff(S,axis=0).T)/np.maximum(np.diff(t),1e-3)]
Vs=np.convolve(V,np.ones(9)/9,'same')
for lo,hi in [(0,0.02),(0.02,0.1),(0.1,0.2),(0.2,0.3),(0.3,1)]:
    m=(Vs>=lo)&(Vs<hi); m[:mov]=False
    if m.sum()>20: print(f'speed {lo:.2f}-{hi:.2f} m/s: frames {m.sum():5d}, found {f[m].mean()*100:5.1f} %')
# gaps
g=[];i=mov
while i<len(f):
    if not f[i]:
        j=i
        while j<len(f) and not f[j]: j+=1
        g.append((i,j-i)); i=j
    else: i+=1
g.sort(key=lambda x:-x[1])
print('longest gaps (frames, start pos, end pos):')
for i,n in g[:8]:
    a=S[max(i-1,0)]; b=S[min(i+n,len(S)-1)]; print(f'  {n:4d} frames ({n*25/1000:.2f} s) from ({a[0]:.2f},{a[1]:.2f}) to ({b[0]:.2f},{b[1]:.2f}) at t={t[i]:.1f}s')
# position bins
Y=yaml.safe_load(open(trk))['/mad/track']['ros__parameters']
fig,ax=plt.subplots(figsize=(11,8))
for k,c in (('sl','0.6'),('sr','0.6')): ax.plot(Y[k+'1'],Y[k+'2'],c=c,lw=1)
ax.plot(Y['sopt1'],Y['sopt2'],'--',c='0.8',lw=.8)
ax.scatter(S[mov:][f[mov:],0],S[mov:][f[mov:],1],s=4,c='tab:green',label='found')
ax.scatter(S[mov:][~f[mov:],0],S[mov:][~f[mov:],1],s=8,c='tab:red',label='missed (interpolated position)')
for x,y,l in [(0.10,0.11,'4'),(2.00,0.11,'7'),(2.00,1.44,'5'),(0.10,1.44,'6')]: ax.plot(x,y,'ks'); ax.text(x+.02,y+.02,l)
ax.set_aspect('equal'); ax.legend(loc='upper center'); ax.set_xlabel('s1 [m]'); ax.set_ylabel('s2 [m]')
ax.set_title(f'{lab}: car 0, found {f[mov:].mean()*100:.1f} % while driving (measured)')
fig.savefig(f'{lab}_missmap.png',dpi=110,bbox_inches='tight'); print('saved',f'{lab}_missmap.png')
