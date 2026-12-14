import glob,numpy as np,csv,os
R='/home/maaziz/src/mad-thesis/results/runs/'
L=lambda f,c:np.loadtxt(f,delimiter=',',usecols=c)
print('steady part x 0.9..1.6, locate prob=1; steer + = left')
print('%-42s vmax  v   ey[mm] psi[deg] steer[-] | ref on lane2 %%(x.5-1.6) ey there'%'run')
for f in sorted(glob.glob(R+'*_vis.csv')):
    n=os.path.basename(f)[:-8]
    if 'trackG' not in n: continue
    try:
        V=np.array([[float(r[k]) for k in('t','s1','s2','psi')] for r in csv.DictReader(open(f)) if r['carid'] in('0','0.0')])
        ref=L(f.replace('_vis','_ref'),(0,1,2,4)); inp=L(f.replace('_vis','_inp'),(0,2)); loc=L(f.replace('_vis','_loc'),(0,1))
    except Exception as e: print(n,'skip',e); continue
    if len(V)<200: continue
    v=np.r_[0,np.hypot(*np.diff(V[:,1:3],axis=0).T)/np.maximum(np.diff(V[:,0]),.005)]
    near=lambda A,c:A[np.clip(np.searchsorted(A[:,0],V[:,0]),0,len(A)-1),c]
    st,ry,rv,pr=near(inp,1),near(ref,2),near(ref,3),near(loc,1)
    top=(V[:,2]>1.1)&(v>.05); ry_on1=abs(ry-1.296)<.01; lane2=ry>1.33
    m=top&(V[:,1]>.9)&(V[:,1]<1.6)&ry_on1&(pr>=1)
    t=top&(V[:,1]>.5)&(V[:,1]<1.6)
    if m.sum()<20: continue
    q=t&lane2
    print('%-42s %.2f %.2f %5.0f  %5.1f   %+.3f | %4.0f %%  %s'%(n[:42],rv[m].max(),np.median(v[m]),np.median(V[m,2]-1.296)*1000,np.degrees(np.median(V[m,3])),np.median(st[m]),100*lane2[t].mean(),'%.0f mm, x %.2f-%.2f'%(1000*np.median(V[q,2]-1.296),V[q,1].min(),V[q,1].max()) if q.sum() else '-'))
