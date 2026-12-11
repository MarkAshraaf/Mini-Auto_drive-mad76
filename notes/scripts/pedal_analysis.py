#!/usr/bin/env python3
"""Pedal / speed smoothness analysis of a record_full.py run (2026-12-09). Read only.
Usage: python3 pedal_analysis.py <run label> [<run label> ...]   (run in results/runs)"""
import sys, csv, numpy as np
def load(L,k):
    with open(f'{L}_{k}.csv') as f:
        r=list(csv.reader(f))
    if r and not r[0][0].replace('.','',1).replace('-','',1).isdigit(): r=r[1:]
    return np.array(r,float) if k!='vis' else r
for L in sys.argv[1:]:
    inp=load(L,'inp'); loc=load(L,'loc'); ref=load(L,'ref')
    vis=[x for x in csv.reader(open(f'{L}_vis.csv'))][1:]
    fr={}
    for t,seq,cam,pub,cid,s1,s2,psi in vis:
        fr.setdefault(seq,[float(t),None])
        if cid=='0': fr[seq][1]=(float(s1),float(s2))
    V=sorted(fr.values()); vt=np.array([v[0] for v in V]); vok=np.array([v[1] is not None for v in V])
    P=np.array([v[1] if v[1] else (np.nan,np.nan) for v in V]); px=np.interp(vt,vt[vok],P[vok,0]); py=np.interp(vt,vt[vok],P[vok,1])
    t,ped,st=inp[:,0],inp[:,1],inp[:,2]; dt=np.diff(t)
    mov=ped>0.0  # while driving
    dp=np.abs(np.diff(ped)); ds=np.abs(np.diff(st))
    lt,lp,lv=loc[:,0],loc[:,1],loc[:,2]
    print(f'=== {L}')
    print(f'  carinputs: {len(t)} msgs in {t[-1]-t[0]:.1f} s = {len(t)/(t[-1]-t[0]):.1f}/s; gaps > 60 ms: {(dt>0.06).sum()}, max gap {1000*dt.max():.0f} ms')
    print(f'  pedals: mean {ped[mov].mean():.3f}  std {ped[mov].std():.3f}  min {ped.min():.3f} max {ped.max():.3f}; drops to 0 while driving: {((ped[1:]==0)&(ped[:-1]>0)).sum()}')
    print(f'  pedal step |dp| per msg: median {np.median(dp):.4f}  p95 {np.percentile(dp,95):.4f}  max {dp.max():.3f}; steps > 0.02: {(dp>0.02).sum()}, > 0.05: {(dp>0.05).sum()}')
    print(f'  steering step |ds|: median {np.median(ds):.3f} p95 {np.percentile(ds,95):.3f} max {ds.max():.2f}; steps > 0.3: {(ds>0.3).sum()}')
    vm=lv[lp>0.999]; print(f'  locate v (prob=1): mean {vm.mean():.3f} std {vm.std():.3f} min {vm.min():.2f} max {vm.max():.2f}; prob<1: {(lp<0.999).mean()*100:.1f} %  ref v {np.median(ref[:,4]):.2f}')
    # jerks: big pedal steps -> what happened just before (vision miss? locate prob<1?) and where
    J=np.where(dp>0.02)[0]
    near_miss=0; near_prob=0; where=[]
    for j in J:
        tj=t[j+1]
        w=(vt>tj-0.1)&(vt<=tj); near_miss+= (~vok[w]).any()
        w2=(lt>tj-0.1)&(lt<=tj); near_prob+= (lp[w2]<0.999).any()
        k=np.argmin(abs(vt-tj)); where.append((round(px[k],2),round(py[k],2)))
    if len(J):
        print(f'  pedal steps > 0.02: {len(J)}; with a vision miss in the 100 ms before: {near_miss} ({100*near_miss/len(J):.0f} %), with locate prob<1 before: {near_prob} ({100*near_prob/len(J):.0f} %)')
        # region histogram
        reg={'top straight (s2>1.2)':0,'bottom (s2<0.35)':0,'left/right side (s1<0.3 or >1.8)':0,'inner hairpins':0}
        for x,y in where:
            if y>1.2: reg['top straight (s2>1.2)']+=1
            elif y<0.35: reg['bottom (s2<0.35)']+=1
            elif x<0.3 or x>1.8: reg['left/right side (s1<0.3 or >1.8)']+=1
            else: reg['inner hairpins']+=1
        print('  where:',reg)
    # baseline: how often is there a vision miss in any 100 ms window
    base=np.mean([(~vok[(vt>x-0.1)&(vt<=x)]).any() for x in t[::5]])
    print(f'  (baseline: any 100 ms window contains a vision miss in {100*base:.0f} % of cases)')
