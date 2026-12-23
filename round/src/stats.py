from study import *
import json
stats={}
cuts=chosen()
for test in ['validation','axial','tilted','shadow','small','fine']:
    rows=read(test)
    stats[test]={}
    for name,q in cuts.items():
        records=[r for r in rows if key(r)==q]
        stats[test][name]={k:float(np.mean([r[k] for r in records])) for k in rows[0]}
        for k in ['B','S','score']:
            x=np.array([r[k] for r in records])
            baseline=np.array([r[k] for r in rows if key(r)==base])
            diff=x-baseline
            factor=2.093 if len(records)==20 else 2.365
            stats[test][name][k+'CI']=float(factor*diff.std(ddof=1)/math.sqrt(len(records)))
        print(test,name,' '.join(f'{k}={stats[test][name][k]:.6f}' for k in ['B','S','BCI','SCI','down','blocked','residual','score','B60','Swide']))
a=read('finalists')
for k in ['B','S','score']:
    best=max(a,key=lambda r:r[k])
    def bound(r):
        b=r['B']+r['residual']
        s=math.sqrt(r['S']**2+2*math.sqrt(2)*r['residual']+1e-12)
        return {'B':b,'S':s,'score':math.sqrt(b*s)}[k]
    other=max(bound(r) for r in a if r!=best)
    print('Sample maximum',k,key(best),best[k],other)
    stats['bound'+k]=[best[k],other]
stats['unique']=len({key(r) for name in ['grid','extend','refine','finalists'] for r in read(name)})
stats['tolerance']={k:[min(r[k] for r in read('tolerance')),max(r[k] for r in read('tolerance'))] for k in ['B','S','score']}
print(stats['unique'],stats['tolerance'])
for name,q in cuts.items():
    patch=np.array([r['S'] for r in read('patch') if key(r)==q])
    stats['validation'][name]['patch']=float(patch.mean())
    print(name,patch.mean(),patch.std(ddof=1)/math.sqrt(len(patch)))
for name,q in list(cuts.items())[:3]:
    values=np.array([r['S'] for r in read('dense') if key(r)==q])
    baseline=np.array([r['S'] for r in read('dense') if key(r)==base])
    stats['validation'][name]['dense']=float(values.mean())
    print(name,values.mean(),(values-baseline).mean(),2.201*(values-baseline).std(ddof=1)/math.sqrt(len(values)))
stats['sensitivity']={k:[min(r[k] for r in read('sensitivity')),max(r[k] for r in read('sensitivity'))] for k in ['B','S','score']}
Path('results/summary.json').write_text(json.dumps(stats,indent=2))
