# Projector pictures of track F from the YAML. Usage: python3 make_projector_F.py <trackparams_F.yaml> <outdir> [scale=1.0] [mx my] [right down]
# right down = shift of the whole picture in m (track and markers together, so the marker coordinates stay the same)
# mx my = marker centres in m from the floor corner (default 0.04 0.04; 0.10 0.09 = closer markers)
# scale < 1 = smaller picture with a black border (e.g. 147/157.5 = 0.9333 if 4->6 measured 157.5 cm instead of 147 cm)
import sys,yaml,numpy as np,matplotlib; matplotlib.use('Agg'); import matplotlib.pyplot as plt
from matplotlib.patches import Polygon,Rectangle
from matplotlib.path import Path; from matplotlib.patches import PathPatch
from scipy.interpolate import CubicSpline
p=yaml.safe_load(open(sys.argv[1]))['/mad/track']['ros__parameters']; OUT=sys.argv[2]+'/'; SC=float(sys.argv[3]) if len(sys.argv)>3 else 1.0; TAG='' if SC==1.0 else '_scale%05.2f'%(100*SC)
so=np.c_[p['sopt1'],p['sopt2']]; FX,FY=2.10,1.55; CAM=(1456/682,1088/682)
x=np.r_[0,np.cumsum(np.linalg.norm(np.diff(so,axis=0),axis=1))]; c=CubicSpline(x,so,bc_type='periodic'); q=np.linspace(0,x[-1],6001); P=c(q); T=c(q,1); T/=np.linalg.norm(T,axis=1)[:,None]; N=np.c_[T[:,1],-T[:,0]]
d2=c(q,2); k=T[:,0]*d2[:,1]-T[:,1]*d2[:,0]; k=np.convolve(np.r_[k[-60:],k,k[:60]],np.ones(121)/121,'same')[60:-60]
off=lambda o:P+o*N    # o > 0: car's right (sr), o < 0: left (sl)
def ring(ax,a,b,col,z):
    A,B=off(a),off(b)[::-1]; ax.add_patch(PathPatch(Path(np.r_[A,B],[1]+[2]*(len(A)-1)+[2]*len(B)),fc=col,ec='none',zorder=z))
def band(ax,a,b,i0,i1,col,z): ax.add_patch(Polygon(np.r_[off(a)[i0:i1+1],off(b)[i0:i1+1][::-1]],fc=col,ec='none',zorder=z,antialiased=True))
def track(ax,s):  # s = px per m
    ax.add_patch(Rectangle((0,0),FX,FY,fc='#0f5132',ec='none',zorder=1)); ring(ax,-.09,.09,'#2a2d31',2)
    for sg in(-1,1):
        st=0.03; j=np.arange(0,int(q[-1]/st))
        for n in j:
            i0,i1=np.searchsorted(q,[n*st,(n+1)*st]); i1=min(i1,6000)
            if abs(k[(i0+i1)//2])>1.5: band(ax,sg*.09,sg*.104,i0,i1,'#d81f2a' if n%2 else '#ffffff',3)
        ring(ax,sg*.084,sg*.09,'#ffffff',4)
    i=0; n=9; w=.18/n
    for r in range(2):
        for m in range(n):
            o0=-.09+m*w; a,b=P[0]+r*w*T[0]+o0*N[0],P[0]+r*w*T[0]+(o0+w)*N[0]; ax.add_patch(Polygon([a,b,b+w*T[0],a+w*T[0]],fc='#ffffff' if (r+m)%2 else '#111111',ec='none',zorder=5))
MX,MY=(float(sys.argv[4]),float(sys.argv[5])) if len(sys.argv)>5 else (.04,.04)
if (MX,MY)!=(.04,.04): TAG+='_markers_%.2f_%.2f'%(MX,MY)
RI,DN=(float(sys.argv[6]),float(sys.argv[7])) if len(sys.argv)>7 else (0.,0.)
if RI or DN: TAG+='_right%.0fmm_down%.0fmm'%(1000*RI,1000*DN)
MK={4:(MX,MY),7:(FX-MX,MY),5:(FX-MX,FY-MY),6:(MX,FY-MY)}
for i,(a,b) in MK.items(): print('marker',i,'centre',(round(a,3),round(b,3)),'gap spot - curb/kerb %.1f cm'%(100*min(np.min(np.maximum(abs(E[:,0]-a),abs(E[:,1]-b))) for E in (off(.104),off(-.104)))-3))
print('4->7 %.2f m, 4->6 %.2f m, diagonal %.3f m'%(FX-2*MX,FY-2*MY,np.hypot(FX-2*MX,FY-2*MY)))
def spots(ax,lab,s):
    for i,(a,b) in MK.items():
        ax.add_patch(Rectangle((a-.03,b-.03),.06,.06,fc='white',ec='none',zorder=6))
        for dx,dy in((.012,0),(0,.012)): ax.plot([a-dx,a+dx],[b-dy,b+dy],color='black',lw=.0015*s*.72/1,zorder=7,solid_capstyle='butt')
        if lab: ax.text(a+(.05 if a<1 else -.05),b,'marker %d'%i,color='yellow',fontsize=.024*s*.72,ha='left' if a<1 else 'right',va='center',zorder=8)
def fig(W,H):
    f=plt.figure(figsize=(W/100,H/100),dpi=100,facecolor='black'); ax=f.add_axes([0,0,1,1]); s=SC*H/FY; w=W/s; h=H/s; ax.set_xlim(FX/2-w/2-RI,FX/2+w/2-RI); ax.set_ylim(FY/2-h/2+DN,FY/2+h/2+DN); ax.axis('off'); return f,ax,s
for W,H,n in((3840,2160,'4K'),(1920,1080,'1080p')):
    f,ax,s=fig(W,H); track(ax,s); spots(ax,False,s); f.savefig(OUT+f'trackF_projector_{n}{TAG}_clean.png',dpi=100,facecolor='black'); plt.close(f)
    f,ax,s=fig(W,H); track(ax,s); spots(ax,True,s); pt=lambda m:m*s*.72
    ax.add_patch(Rectangle((.002,.002),FX-.004,FY-.004,fc='none',ec='red',lw=pt(.004),zorder=9)); ax.plot(*P.T,'--',color='#ffd400',lw=pt(.003),zorder=5)
    ax.plot([0,FX],[0,FY],color='#ff66ff',lw=pt(.0015),zorder=8,alpha=.8); ax.plot([0,FX],[FY,0],color='#ff66ff',lw=pt(.0015),zorder=8,alpha=.8)
    ax.text(FX/2,1.10,'red frame 2.10 x 1.55 m, both diagonals 2.61 m',color='white',fontsize=pt(.032),ha='center',zorder=10,bbox=dict(fc='black',ec='none',alpha=.7)); i=250; ax.annotate('',xy=P[i+350],xytext=P[i],arrowprops=dict(arrowstyle='-|>',color='#ffd400',lw=pt(.006),mutation_scale=pt(.06)),zorder=9)
    f.savefig(OUT+f'trackF_projector_{n}{TAG}_GUIDES.png',dpi=100,facecolor='black'); plt.close(f)
if SC!=1.0 or TAG: sys.exit()
# overview: what fits into what (not for projecting)
f=plt.figure(figsize=(16,9.6),dpi=220,facecolor='white'); ax=f.add_axes([.03,.10,.94,.82]); s=1
PW=FY*16/9; ax.add_patch(Rectangle((FX/2-PW/2,0),PW,FY,fc='#1a1a1a',ec='#444444',lw=1,zorder=0)); track(ax,1)
for i,(a,b) in MK.items(): ax.add_patch(Rectangle((a-.03,b-.03),.06,.06,fc='white',ec='none',zorder=6)); ax.add_patch(Rectangle((a-.02,b-.02),.04,.04,fc='black',zorder=7)); ax.text(a+(.045 if a<1 else -.045),b,str(i),color='white',ha='left' if a<1 else 'right',va='center',fontsize=13,fontweight='bold',zorder=8)
ax.add_patch(Rectangle((FX/2-CAM[0]/2,FY/2-CAM[1]/2),*CAM,fc='none',ec='#d000d0',lw=2.2,ls='--',zorder=9)); ax.add_patch(Rectangle((0,0),FX,FY,fc='none',ec='red',lw=1.6,zorder=8))
def dim(a,b,t,dy=0,dx=0):
    ax.annotate('',xy=b,xytext=a,arrowprops=dict(arrowstyle='<->',color='black',lw=1.3)); ax.text((a[0]+b[0])/2+dx,(a[1]+b[1])/2+dy,t,ha='center',va='center',fontsize=13,bbox=dict(fc='white',ec='none',pad=1.5),rotation=90 if a[0]==b[0] else 0)
dim((0,-.075),(FX,-.075),'floor / track frame 2.10 m'); dim((FX/2-PW/2,-.15),(FX/2+PW/2,-.15),'projector picture 16:9 = %.2f m'%PW)
dim((FX/2-PW/2-.06,0),(FX/2-PW/2-.06,FY),'1.55 m'); dim((1.15,.45),(1.325,.45),''); ax.text(1.235,.49,'18 cm',color='white',ha='center',fontsize=12,zorder=10)
ax.text(FX/2,FY+.075,'Track F on the floor: red = floor 2.10 x 1.55 m, purple = camera view %.2f x %.2f m (calc from 682 px/m, camera exactly centred)'%CAM,ha='center',fontsize=14)
ax.set_xlim(FX/2-PW/2-.12,FX/2+PW/2+.05); ax.set_ylim(-.2,FY+.12); ax.set_aspect('equal'); ax.axis('off'); f.savefig(OUT+'trackF_fit_overview.png',facecolor='white'); f.savefig(OUT+'trackF_fit_overview.pdf',facecolor='white')
