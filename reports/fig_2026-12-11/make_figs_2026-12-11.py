# Figures for 2026-12-11 report (measured values from results/runs/*_console.txt and pedal_analysis.py)
import matplotlib; matplotlib.use('Agg'); import matplotlib.pyplot as plt, numpy as np, shutil
runs=[('H0\nreference\n0.3',93.8,81,'ref'),('H1\nzoom off\n0.3',94.8,84,'uwe'),('H4\nUwe values\n0.3',94.8,84,'uwe'),
      ('H3a\n0.2',95.6,86,'uwe'),('H3b2\n0.5',93.1,79,'uwe'),('H2a2\n4 cars\n0.3',95.0,84,'uwe'),('H2b\n4 cars, car\ndict off 0.3',89.4,68,'uwe'),
      ('I1\npaper sq.\n0.3',99.0,97,'new'),('I2\npaper sq.\n0.5',99.1,97,'new'),('I4\npaper sq.\n4 cars 0.3',99.0,97,'new')]
col={'ref':'#7a7a7a','uwe':'#b9b9b9','new':'#2a78d6'}
fig,ax=plt.subplots(1,2,figsize=(12,3.8))
for a,idx,title,lo in [(ax[0],1,'Car 0 found [% of frames]',85),(ax[1],2,'Locate prob = 1 [% of time] (no braking)',60)]:
    x=np.arange(len(runs)); v=[r[idx] for r in runs]
    a.bar(x,v,color=[col[r[3]] for r in runs],width=0.7)
    for xi,vi in zip(x,v): a.text(xi,vi+0.3 if lo==85 else vi+0.8,f'{vi:g}',ha='center',fontsize=7.5)
    a.set_xticks(x); a.set_xticklabels([r[0] for r in runs],fontsize=6.5); a.set_ylim(lo,101 if lo==85 else 102); a.set_title(title,fontsize=10)
    a.spines[['top','right']].set_visible(False); a.axvline(6.5,color='k',lw=.6,ls=':')
fig.text(0.5,-0.02,'grey = reference (dark) and tests of U. Ingelfinger\'s suggestions;  blue = our paper-square method.  Note: y-axes do not start at 0.',ha='center',fontsize=8); plt.tight_layout(); plt.savefig('results_bars.png',dpi=150,bbox_inches='tight')
shutil.copy('/home/maaziz/src/mad-thesis/results/runs/I1_vs_H0_pedals.png','pedals_H0_I1.png'); print('ok')
