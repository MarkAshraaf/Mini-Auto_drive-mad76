import csv,sys,re,yaml,numpy as np,collections
import matplotlib; matplotlib.use('Agg'); import matplotlib.pyplot as plt
L=open(sys.argv[1]).read().strip(); S=sys.argv[2]
rd=lambda k:np.array([[float(x) for x in r] for r in csv.reader(open(f'{L}_{k}.csv'))])
loc,inp,ref=rd('loc'),rd('inp'),rd('ref')
rows=list(csv.DictReader(open(f'{L}_vis.csv'))); t=np.array([float(r['t']) for r in rows]); f=np.array([r['carid']=='0' for r in rows])
X=np.array([[float(r['t']),float(r['s1']),float(r['s2']),float(r['psi'])] for r in rows if r['carid']=='0'])
p=list(yaml.safe_load(open('/home/maaziz/src/mad2/mad_ws/src/mbmadvisionaruco/data/trackparams.yaml')).values())[0]['ros__parameters']; SO=np.c_[p['sopt1'],p['sopt2']]
dev=np.min(np.linalg.norm(X[:,None,1:3]-SO[None],axis=2),axis=1)*100
print('distance to ideal line cm: median %.1f p95 %.1f'%(np.median(dev),np.percentile(dev,95)))
print('time | found%% | prob mean | pedals mean/max | steering mean | pos | moved m | off line cm')
for s in range(0,60,4):
    m=(t>=s)&(t<s+4); a=loc[(loc[:,0]>=s)&(loc[:,0]<s+4)]; b=inp[(inp[:,0]>=s)&(inp[:,0]<s+4)]; x=X[(X[:,0]>=s)&(X[:,0]<s+4)]
    print('%2d-%2d | %3.0f | %.2f | %.2f/%.2f | %+.2f | %s | %.2f | %.1f'%(s,s+4,100*f[m].mean(),a[:,1].mean(),b[:,1].mean(),b[:,1].max(),b[:,2].mean(),('(%.2f,%.2f)'%tuple(x[-1,1:3])) if len(x) else '-',np.linalg.norm(np.diff(x[:,1:3],axis=0),axis=1).sum() if len(x)>1 else 0,dev[(X[:,0]>=s)&(X[:,0]<s+4)].mean() if len(x) else -1))
pr=np.interp(inp[:,0],loc[:,0],loc[:,1])
for n,m in (('prob=1',pr>.999),('0<prob<1',(pr>.001)&(pr<=.999)),('prob=0',pr<=.001)):
    if m.sum(): print('%-9s share %3.0f %%: pedals mean %.3f, zero-gas share %3.0f %%, steering mean %+.2f abs %.2f'%(n,100*m.mean(),inp[m,1].mean(),100*(inp[m,1]<.001).mean(),inp[m,2].mean(),abs(inp[m,2]).mean()))
g=collections.Counter(); k=0
for q in f:
    if q: 
        if k: g[min(k,12)]+=1
        k=0
    else: k+=1
print('lost-run lengths (frames: count, 12=12+):',dict(sorted(g.items())))
# spatial found rate by standing spots/cells using interpolated pos
xi=np.interp(t,X[:,0],X[:,1]); yi=np.interp(t,X[:,0],X[:,2]); near=np.array([np.min(abs(X[:,0]-q)) for q in t])<.3
C=collections.defaultdict(list)
for a,b,c,d in zip(xi,yi,f,near):
    if d: C[(round(a/.1),round(b/.1))].append(c)
print('found % per 10 cm cell (n>=40):',{(k[0]/10,k[1]/10):(round(100*np.mean(v)),len(v)) for k,v in sorted(C.items()) if len(v)>=40})
fig,ax=plt.subplots(2,1,figsize=(13,10),gridspec_kw={'height_ratios':[1.2,1]})
for kk,c in [('sl','b'),('sr','orange'),('sopt','g')]: ax[0].plot(p[kk+'1'],p[kk+'2'],c,lw=1)
sc=ax[0].scatter(X[:,1],X[:,2],c=X[:,0],s=6,cmap='plasma'); ax[0].plot(X[0,1],X[0,2],'ko'); ax[0].set_aspect('equal'); ax[0].grid(alpha=.3); plt.colorbar(sc,ax=ax[0],label='t [s]'); ax[0].set_title(L+': car 0 path (black = start)')
ax[1].plot(loc[:,0],loc[:,1],'b',lw=.8,label='locate prob'); ax[1].plot(inp[:,0],inp[:,1]*5,'g',lw=.8,label='pedals x5'); ax[1].plot(inp[:,0],inp[:,2],'r',lw=.8,label='steering'); ax[1].plot(t[~f],np.full((~f).sum(),-1.1),'k|',ms=6,label='car 0 not found'); ax[1].legend(ncol=4); ax[1].set_xlabel('t [s]'); ax[1].grid(alpha=.3)
fig.tight_layout(); fig.savefig(S+'/r1.png',dpi=75)
for q in ('madpc',):pass
for pi in ('madp02cam','madp02'):
    T=open(f'{L}_cpu_{pi}.txt').read(); sm=T.split('=== sample')[1:]; co=collections.defaultdict(list); pc=collections.defaultdict(float)
    for s_ in sm:
        for c,i in re.findall(r'%Cpu(\d)\s*:.*?([\d.]+) id',s_): co[c].append(100-float(i))
        for l in s_.splitlines():
            w=l.split()
            if len(w)>=12 and w[0].isdigit(): pc[w[11]]+=float(w[8])
    print(pi,'samples',len(sm),'core busy %',{c:round(np.mean(v)) for c,v in co.items()},'| process avg %',{k:round(v/len(sm),1) for k,v in sorted(pc.items(),key=lambda z:-z[1])[:9]})
