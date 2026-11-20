import numpy as np, matplotlib; matplotlib.use('Agg'); import matplotlib.pyplot as plt
R='/home/maaziz/src/mad-thesis/results/runs/'; BLUE='#2a78d6'; INK='#333333'; MUTED='#888888'
runs=[('A','A_800_undist_on','800x600, colour,\nundistortion on'),('B','B_800_undist_off','800x600, colour,\nundistortion off'),
      ('C','C_1456_undist_off','1456x1088, colour,\nfull-image search'),('D','D_1456_roi','1456x1088, colour,\nROI tracking'),
      ('E','E_1456_roi_nv21','1456x1088, grayscale (NV21),\nROI tracking')]
plt.rcParams.update({'font.size':8,'axes.edgecolor':MUTED,'axes.labelcolor':INK,'xtick.color':INK,'ytick.color':INK})
fig,axs=plt.subplots(1,5,figsize=(11,2.6),sharey=True)
for ax,(k,f,t) in zip(axs,runs):
    a=np.loadtxt(R+f+'_detections.csv',delimiter=',',skiprows=1); a=a[a[:,1]==0]
    ax.plot(a[:,2],a[:,3],'.',ms=1.2,color=BLUE)
    ax.plot([0,.8,.8,0,0],[0,0,.45,.45,0],'--',lw=0.6,color=MUTED)
    ax.set_aspect('equal'); ax.set_xlim(-0.06,0.84); ax.set_ylim(-0.03,0.48)
    ax.set_title(f"Run {k}\n{t}",fontsize=7.5,color=INK); ax.set_xlabel('s1 [m]')
    for s in ('top','right'): ax.spines[s].set_visible(False)
axs[0].set_ylabel('s2 [m]')
fig.tight_layout(); fig.savefig('fig/tracks.png',dpi=200)
vals={'msg':[38.0,40.0,14.2,22.8,37.7],'vis':[17.4,14.0,41.1,13.9,13.0],'lat':[8.9,5.4,71.6,62.5,5.7]}
specs=[('msg','Vision messages per second',40,'target 40 fps'),('vis','Vision processing time, avg [ms]',25,'deadline 25 ms'),
       ('lat','Camera -> vision delay, avg [ms]',None,None)]
fig,axs=plt.subplots(1,3,figsize=(11,2.6))
for ax,(key,title,lim,limlab) in zip(axs,specs):
    v=vals[key]; x=np.arange(5)
    ax.bar(x,v,width=0.6,color=BLUE)
    for i,y in enumerate(v): ax.text(i,y+max(v)*0.02,f"{y:g}",ha='center',va='bottom',fontsize=7.5,color=INK)
    if lim: ax.axhline(lim,ls='--',lw=0.8,color=MUTED); ax.text(2.5,lim,limlab,fontsize=7,color=MUTED,ha='center',va='bottom')
    ax.set_xticks(x,[r[0] for r in runs]); ax.set_title(title,fontsize=8.5,color=INK)
    ax.set_ylim(0,max(v)*1.18); ax.grid(axis='y',lw=0.4,color='#e5e5e5'); ax.set_axisbelow(True)
    for s in ('top','right'): ax.spines[s].set_visible(False)
fig.tight_layout(); fig.savefig('fig/bars.png',dpi=200)
