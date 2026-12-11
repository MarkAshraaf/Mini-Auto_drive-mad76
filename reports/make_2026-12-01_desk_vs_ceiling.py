# Figures for 2026-12-01_desk_vs_ceiling.html (data: results/runs)
import csv,os,yaml,numpy as np,matplotlib; matplotlib.use('Agg'); import matplotlib.pyplot as plt
H=os.path.expanduser('~/src/mad-thesis'); R=H+'/results/runs/'; O=H+'/reports/fig_2026-12-01/'
DESK,C21,C24='#257de0','#f47230','#00b894'; INK,MUT,GRID='#191919','#666666','#e4e4e4'
plt.rcParams.update({'font.family':'DejaVu Sans','font.size':9,'axes.edgecolor':'#bbbbbb','text.color':INK,'axes.labelcolor':MUT,'xtick.color':MUT,'ytick.color':INK})
def clean(a,g='x'):
    for s in ('top','right','left'): a.spines[s].set_visible(False)
    a.grid(axis=g,color=GRID,lw=.8); a.set_axisbelow(True); a.tick_params(length=0)
D=[('A  800x600, undistortion on',97.9,DESK),('B  800x600, undistortion off',97.5,DESK),('C  1456x1088, full search *',100,DESK),('D  + ROI',99.7,DESK),('E  + gray NV21 + ROI',100,DESK),('Ceiling, 24 mm marker (R4)',93.8,C24),('Ceiling, 21 mm marker (R3)',76.5,C21)]
f,a=plt.subplots(figsize=(7.4,2.75)); y=np.arange(len(D))[::-1]
a.barh(y,[d[1] for d in D],height=.58,color=[d[2] for d in D]); a.set_yticks(y,[d[0] for d in D]); a.set_xlim(0,112); a.set_xticks([0,20,40,60,80,100]); a.set_xlabel('frames with car 0 found [%]'); clean(a)
for yy,d in zip(y,D): a.text(d[1]+1,yy,'%.1f %%'%d[1],va='center',fontweight='bold',fontsize=9)
f.tight_layout(); f.savefig(O+'detection.svg'); 
def gaps(L,t0,t1):
    rows=[r for r in csv.DictReader(open(R+L+'_vis.csv')) if t0<=float(r['t'])<t1]; k=0; g=[]
    for r in rows:
        if r['carid']=='0':
            if k: g.append(k)
            k=0
        else: k+=1
    m=(t1-t0)/60; g=np.array(g); return [(g==1).sum()/m,(g==2).sum()/m,(g>=3).sum()/m]
g24,g21=gaps('R4_24mm_gas_car0_1201_1743',12,52),gaps('R3_21mm_car0_1201_1818',0,60); print('gaps/min 24:',np.round(g24),'21:',np.round(g21))
f,a=plt.subplots(figsize=(3.5,2.6)); x=np.arange(3); w=.36
for o,v,c,l in ((-w/2-.02,g21,C21,'21 mm'),(w/2+.02,g24,C24,'24 mm')):
    a.bar(x+o,v,w,color=c,label=l)
    for i,z in enumerate(v): a.text(i+o,z+4,'%.0f'%z,ha='center',fontsize=8.5)
a.set_xticks(x,['1 frame','2 frames','3 or more']); a.set_ylabel('gaps per minute'); a.legend(frameon=False); clean(a,'y'); a.set_ylim(0,285); f.tight_layout(); f.savefig(O+'gaps.svg')
p=list(yaml.safe_load(open(os.path.expanduser('~/src/mad2/mad_ws/src/mbmadvisionaruco/data/trackparams.yaml'))).values())[0]['ros__parameters']
def P(L,n,t0,t1): return np.array([[float(r['s1']),float(r['s2'])] for r in csv.DictReader(open(R+L+n)) if r['carid']=='0' and t0<=float(r['t'])<t1])
f,ax=plt.subplots(1,3,figsize=(10.2,2.7),sharey=True)
for a,(t,X,c) in zip(ax,(('Desk, run E, 21 mm',P('E_1456_roi_nv21','_detections.csv',0,60),DESK),('Ceiling, 24 mm (R4, 12-52 s)',P('R4_24mm_gas_car0_1201_1743','_vis.csv',12,52),C24),('Ceiling, 21 mm (R3, 60 s)',P('R3_21mm_car0_1201_1818','_vis.csv',0,60),C21))):
    a.fill(p['sl1'],p['sl2'],color='#f3f3f3',lw=0); a.fill(p['sr1'],p['sr2'],color='white',lw=0)
    a.plot(p['sopt1'],p['sopt2'],color='#888888',lw=1.2); a.plot(X[:,0],X[:,1],'.',ms=1.6,color=c); a.set_aspect('equal'); a.set_title(t,fontsize=9.5,color=INK,loc='left'); a.set_xlabel('s1 [m]'); clean(a,'both'); a.set_xlim(-.1,.86)
ax[0].set_ylabel('s2 [m]'); f.tight_layout(); f.savefig(O+'paths.svg')
