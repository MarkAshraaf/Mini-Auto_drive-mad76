import glob,yaml,numpy as np,csv,os
R='/home/maaziz/src/mad-thesis/results/runs/'
p=yaml.safe_load(open('/home/maaziz/src/mad2/mad_ws/src/mbmadvisionaruco/data/trackparams_G.yaml'))
p=list(p.values())[0]['ros__parameters']
g=lambda k:np.c_[p[k+'1'],p[k+'2']]
sl,sr,so=g('sl'),g('sr'),g('sopt'); n=len(so)
top=(so[:,1]>1.2)&(so[:,0]>.5)&(so[:,0]<1.6)
print('YAML top: sopt y',so[top,1].min(),so[top,1].max(),'sl',sl[top,1].mean(),'sr',sr[top,1].mean(),'x-dir',np.sign(np.diff(so[top,0]).mean()))
def off(P):
    d=np.hypot(P[:,None,0]-so[None,:,0],P[:,None,1]-so[None,:,1]); i=d.argmin(1)
    t=so[(i+1)%n]-so[i-1]; t/=np.hypot(*t.T)[:,None]; e=P-so[i]
    return t[:,0]*e[:,1]-t[:,1]*e[:,0]
print('offset + = left of driving direction [mm]')
print('%-44s %5s|%6s %6s %6s %6s| ref   | whole-lap median|abs| ; by x on top straight'%('run','n','med','std','p5','p95'))
for f in sorted(glob.glob(R+'*_vis.csv')):
    nme=os.path.basename(f)[:-8]
    if 'trackG' not in nme: continue
    try: V=np.array([[float(r['t']),float(r['s1']),float(r['s2']),float(r['psi'])] for r in csv.DictReader(open(f)) if r['carid'] in('0','0.0')])
    except Exception as ex: print(nme,ex); continue
    if len(V)<200: continue
    v=np.r_[0,np.hypot(*np.diff(V[:,1:3],axis=0).T)/np.maximum(np.diff(V[:,0]),.005)]
    P=V[:,1:3]; m=(P[:,1]>1.1)&(P[:,0]>.5)&(P[:,0]<1.6)&(v>.05)
    if m.sum()<30: continue
    e=off(P)*1000; a=e[m]
    try:
        rf=np.loadtxt(f.replace('_vis','_ref'),delimiter=',',usecols=(1,2)); rm=(rf[:,1]>1.1)&(rf[:,0]>.5)&(rf[:,0]<1.6); ro='%5.0f'%(np.median(off(rf[rm]))*1000)
    except Exception: ro='  -  '
    bx=[np.median(e[m&(P[:,0]>=x)&(P[:,0]<x+.22)]) if (m&(P[:,0]>=x)&(P[:,0]<x+.22)).sum()>3 else np.nan for x in np.arange(.5,1.6,.22)]
    print('%-44s %5d|%6.0f %6.0f %6.0f %6.0f| %s | %4.0f | %s'%(nme[:44],m.sum(),np.median(a),a.std(),*np.percentile(a,[5,95]),ro,np.median(abs(e[v>.05])),' '.join('%4.0f'%b for b in bx)))
