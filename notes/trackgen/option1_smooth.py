# Option 1: current MAD76 mat layout, smoothed, scaled into 2.70 x 1.80 m with a fixed track width
import numpy as np, yaml, matplotlib; matplotlib.use('Agg'); import matplotlib.pyplot as plt
from scipy.interpolate import splprep, splev
W,H,m,HALF=2.70,1.80,0.05,0.15
d=yaml.safe_load(open('/home/maaziz/src/mad2/mad_ws/src/mbmadvisionaruco/data/trackparams.yaml'))['/mad/track']['ros__parameters']
sl=np.c_[d['sl1'],d['sl2']][:-1]; sr=np.c_[d['sr1'],d['sr2']][:-1]
def fit(q,s):
    return splprep([q[:,0],q[:,1]],s=s,per=True)[0]
def ev(tck,n,der=0):
    return np.column_stack(splev(np.linspace(0,1,n,endpoint=False),tck,der=der))
L=ev(fit(sl,1e-4),3000); R=ev(fit(sr,1e-4),3000)
idx=[np.argmin(np.linalg.norm(R-p,axis=1)) for p in L]; C=((L+R[idx])/2)[::6]
best=None
for s in [1e-5,3e-5,1e-4,3e-4,1e-3,2e-3,4e-3,8e-3]:
    tck=fit(C,s); P=ev(tck,4000); d1=ev(tck,4000,1); d2=ev(tck,4000,2)
    lo=P.min(0);hi=P.max(0);k=min((W-2*m-2*HALF)/(hi-lo)[0],(H-2*m-2*HALF)/(hi-lo)[1])
    kap=np.abs(d1[:,0]*d2[:,1]-d1[:,1]*d2[:,0])/np.linalg.norm(d1,axis=1)**3
    rmin=k/kap.max(); print(f"s={s:g}: scale {k:.2f}, min radius {rmin*100:.0f} cm")
    if s==1e-4: best=(s,tck,P,d1,k)
s,tck,P,d1,k=best
lo=P.min(0);hi=P.max(0); P=(P-(lo+hi)/2)*k+np.array([W,H])/2
t=d1/np.linalg.norm(d1,axis=1)[:,None]; n=np.c_[-t[:,1],t[:,0]]
Lft=P+HALF*n; Rgt=P-HALF*n
lap=np.sum(np.linalg.norm(np.diff(np.r_[P,P[:1]],axis=0),axis=1))
np.savetxt('trackgen/track_mat_scaled_30cm.csv',np.c_[P,Lft,Rgt],delimiter=',',header='c1,c2,l1,l2,r1,r2',comments='')
print(f"chosen s {s}, scale {k:.2f}, lap {lap:.2f} m")
a=np.loadtxt('trackgen/track_mad24_lane30cm.csv',delimiter=',',skiprows=1)
r2=a[a[:,0]==0][:,1:]; l2=a[a[:,0]==1][:,1:]; c2=a[a[:,0]==0.5][:,1:]; L2=np.sum(np.linalg.norm(np.diff(c2,axis=0),axis=1))
area=lambda q:0.5*abs(np.dot(q[:,0],np.roll(q[:,1],1))-np.dot(q[:,1],np.roll(q[:,0],1)))
o,i=(Lft,Rgt) if area(Lft)>area(Rgt) else (Rgt,Lft)
fig,ax=plt.subplots(1,2,figsize=(14,5.4))
def road(A,o,i,c):
    cl=lambda q:np.r_[q,q[:1]]
    A.fill(cl(o)[:,0],cl(o)[:,1],color='#dde6f2',lw=0,zorder=0); A.fill(cl(i)[:,0],cl(i)[:,1],color='white',lw=0,zorder=0)
    A.plot(cl(o)[:,0],cl(o)[:,1],lw=1.8,color='#2a78d6',label='track edges'); A.plot(cl(i)[:,0],cl(i)[:,1],lw=1.8,color='#2a78d6')
    A.plot(cl(c)[:,0],cl(c)[:,1],'--',lw=1,color='gray',label='centre line')
road(ax[0],o,i,P); road(ax[1],r2,l2,c2)
for A,(cx,cy) in zip(ax,[(1.15,0.05),(1.0,0.55)]):
    A.add_patch(plt.Rectangle((0,0),W,H,fill=False,ls='--',lw=0.8,color='k'))
    A.add_patch(plt.Rectangle((cx,cy),0.073,0.029,color='black',zorder=3)); A.text(cx+0.1,cy-0.003,'1:64 car (~73 x 29 mm)',fontsize=8)
    A.set_aspect('equal'); A.set_xlim(-0.05,2.75); A.set_ylim(-0.05,1.85); A.set_xlabel('s1 [m]'); A.set_ylabel('s2 [m]'); A.legend(fontsize=8,loc='upper right')
ax[0].set_title(f'Option 1: current Turbo Racing mat layout, scaled x{k:.2f}\ntrack width 30 cm, lap {lap:.1f} m (centre line)')
ax[1].set_title(f'Option 2: MAD24 track (mbmadtrack)\ntrack width 30 cm, lap {L2:.1f} m (centre line)')
fig.suptitle('Track options for the projected floor track 2.70 x 1.80 m (dashed frame), new 1:64 cars',fontsize=11)
fig.tight_layout(); fig.savefig('figures/track_options_1to64.png',dpi=130)
