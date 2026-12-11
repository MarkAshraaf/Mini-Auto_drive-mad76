"""Same numbers for several runs. Usage (in results/runs): python3 compare_runs.py <run>[:t0-t1] ..."""
import csv,sys,yaml,os,numpy as np
p=list(yaml.safe_load(open(os.path.expanduser('~/src/mad2/mad_ws/src/mbmadvisionaruco/data/trackparams.yaml'))).values())[0]['ros__parameters']; SO=np.c_[p['sopt1'],p['sopt2']]
for a in sys.argv[1:]:
    L,_,w=a.partition(':'); t0,t1=[float(x) for x in w.split('-')] if w else (0,60)
    rd=lambda k:(lambda q:q[(q[:,0]>=t0)&(q[:,0]<t1)])(np.array([[float(x) for x in r] for r in csv.reader(open(f'{L}_{k}.csv'))]))
    loc,inp=rd('loc'),rd('inp'); rows=[r for r in csv.DictReader(open(f'{L}_vis.csv')) if t0<=float(r['t'])<t1]
    f=np.array([r['carid']=='0' for r in rows]); X=np.array([[float(r['t']),float(r['s1']),float(r['s2'])] for r in rows if r['carid']=='0'])
    k=mx=0; runs=[]
    for q in f:
        if q:
            if k: runs.append(k)
            k=0
        else: k+=1; mx=max(mx,k)
    d=np.min(np.linalg.norm(X[:,None,1:]-SO[None],axis=2),axis=1)*100; n=10; D=np.linalg.norm(X[n:,1:]-X[:-n,1:],axis=1)/(X[n:,0]-X[:-n,0])
    other=sum(r['carid'] not in('0','-1') for r in rows)
    print(f"{L} [{t0:.0f}-{t1:.0f} s]: found {100*f.mean():.1f} % of {len(f)} rows, gaps {len(runs)} (single {sum(r==1 for r in runs)}, >=3 frames {sum(r>=3 for r in runs)}), longest {mx}; other ids {other}; off line median {np.median(d):.1f} p95 {np.percentile(d,95):.1f} cm; speed median {np.median(D):.2f} p5 {np.percentile(D,5):.2f} p95 {np.percentile(D,95):.2f}; standing<0.02 {100*np.mean(D<.02):.0f} %; path {np.linalg.norm(np.diff(X[:,1:],axis=0),axis=1).sum():.1f} m; prob=1 {100*(loc[:,1]>.999).mean():.0f} % prob=0 {100*(loc[:,1]<.001).mean():.0f} %; gas mean {inp[:,1].mean():.2f} max {inp[:,1].max():.2f}")
