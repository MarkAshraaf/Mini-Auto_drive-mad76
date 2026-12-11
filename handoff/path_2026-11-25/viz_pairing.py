import sys, yaml, numpy as np, matplotlib
matplotlib.use('Agg'); import matplotlib.pyplot as plt
def load(f):
    p=list(yaml.safe_load(open(f)).values())[0]['ros__parameters']
    return lambda n: np.array([p[n+'1'],p[n+'2']]).T
def res(c,N):
    st=np.linalg.norm(np.diff(c,axis=0),axis=1); c=c[np.r_[True,st>1e-6]]
    s=np.r_[0,np.cumsum(np.linalg.norm(np.diff(c,axis=0),axis=1))]
    si=np.linspace(0,s[-1],N); return np.c_[np.interp(si,s,c[:,0]),np.interp(si,s,c[:,1])]
def tang(c):
    t=np.gradient(c,axis=0); t[0]=c[1]-c[-2]; t[-1]=t[0]; return t/np.linalg.norm(t,axis=1)[:,None]
def slide(sl,sr): return np.sum((sr-sl)*tang(sl),axis=1)*100
Q=load(sys.argv[1]); P=load(sys.argv[2])
prof=(Q('sl'),Q('sr'),Q('sopt'))
slE=res(P('sl'),392); srE=res(P('sr'),392)
# straight-across version: centre = sl moved 9 cm to the car's right, every 2 cm
t=tang(res(P('sl'),2000)); C=res(P('sl'),2000)+0.09*np.c_[t[:,1],-t[:,0]]
L=np.sum(np.linalg.norm(np.diff(C,axis=0),axis=1)); so=res(C,int(round(L/0.02))+1); so[-1]=so[0]
tn=tang(so); Nr=np.c_[tn[:,1],-tn[:,0]]; slM=so-0.09*Nr; srM=so+0.09*Nr
cases=[("1) Professor's file (MAD76 mat)",prof[0],prof[1],None),
       ("2) Track E, your idea\n(sl, sr evenly spaced, same count)",slE,srE,None),
       ("3) Track E, my idea\n(sl, sr straight across from sopt)",slM,srM,None)]
fig,ax=plt.subplots(2,3,figsize=(18,11),gridspec_kw={'height_ratios':[1,1.15]})
zooms=[None,(0.05,0.62,0.10,0.55),(0.05,0.62,0.10,0.55)]
# zoom for prof: around its tightest area
a=slide(prof[0],prof[1]); i=np.argmax(abs(a)); cx,cy=prof[0][i]; zooms[0]=(cx-0.2,cx+0.2,cy-0.2,cy+0.2)
for k,(title,sl,sr,_) in enumerate(cases):
    s=slide(sl,sr); w=np.linalg.norm(sl-sr,axis=1)*100
    mid=0.5*(sl+sr)
    for row in (0,1):
        A=ax[row,k]
        step=1 if row==1 else max(1,len(sl)//60)
        for j in range(0,len(sl),step):
            bad=abs(s[j])>5
            A.plot([sl[j,0],sr[j,0]],[sl[j,1],sr[j,1]],color='#d62728' if bad else '#999999',lw=1.2 if bad else 0.7,zorder=1)
        A.plot(sl[:,0],sl[:,1],color='#1f4e9c',lw=2,label='sl (left curb)',zorder=2)
        A.plot(sr[:,0],sr[:,1],color='#e08a00',lw=2,label='sr (right curb)',zorder=2)
        A.plot(mid[:,0],mid[:,1],'--',color='#2ca02c',lw=1.6,label='lane line alpha 0.5',zorder=3)
        A.set_aspect('equal'); A.grid(alpha=0.3)
        if row==0:
            A.set_title(title+'\nslide max %.0f cm, mean %.1f cm | rung %.0f-%.0f cm'%(abs(s).max(),abs(s).mean(),w.min(),w.max()),fontsize=12)
            z=zooms[k]; A.add_patch(plt.Rectangle((z[0],z[2]),z[1]-z[0],z[3]-z[2],fill=False,ls=':',color='k'))
            if k==0: A.legend(loc='upper right',fontsize=9)
        else:
            z=zooms[k]; A.set_xlim(z[0],z[1]); A.set_ylim(z[2],z[3]); A.set_title('zoom (every rung shown)',fontsize=11)
        A.set_xlabel('x [m]'); A.set_ylabel('y [m]')
fig.suptitle('How sl(i) is paired with sr(i).  Grey rung = straight across, red rung = slides > 5 cm along the track.\n'
             'Lane line alpha 0.5 = (sl+sr)/2: it should stay in the middle of the road.  (calc from the YAML files; version 3 built from your sl curb)',fontsize=13)
fig.tight_layout(); fig.savefig('pairing_comparison.png',dpi=110)
print('ok', abs(slide(slM,srM)).max())
