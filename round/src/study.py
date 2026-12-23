"""Run from diamond/ after make. Results retain all designs, in input order."""
from itertools import product
from pathlib import Path
import subprocess,os,csv,math,sys
import numpy as np
os.environ.setdefault('OMP_NUM_THREADS','12')
base=(8,.57,34.5,40.75,.50,.75,.040)
def run(name,designs,args):
    designs=list(dict.fromkeys(designs))
    print(name,len(designs),args,flush=True)
    file=Path('results',name+'.csv')
    with file.open('w') as f:
        subprocess.run(['./search',*map(str,args)],input=''.join(' '.join(map(str,d))+'\n' for d in designs),
                       stdout=f,text=True,check=True)
    return read(name)
def read(name):
    with open('results/'+name+'.csv') as f:
        return [dict(zip(r.keys(),map(float,r.values()))) for r in csv.DictReader(f)]
def key(r):
    return int(r['n']),*(r[x] for x in 'tcpslg')
def leaders(data,number):
    for metric in ['score','B','S']:
        for row in sorted(data,key=lambda d:-d[metric])[:number]:
            yield key(row)
def grid():
    yield base
    yield from product([7,8,9,10,12],[.50,.54,.57,.60,.64],[27,29.5,32,34.5,37,39.5,42],
                   [38,39,39.75,40.25,40.75,41.25,41.75,42.5,43.5],[.4,.5,.6],[.70,.78,.86],[.04])
if 'grid' in sys.argv:
    run('grid',grid(),[4096,871,1,32,1e-4,9,2,12,0])
def extend():
    yield from leaders(read('grid'),50)
    for n,t,c,p,s,l,g in product([11,12,13,14,15,16],[.44,.48,.52,.56],[23,25,27,29,31,33],
                        [41.75,42.25,42.75,43.25,43.75,44.25],[.38,.50,.62],[.68,.80,.88],[.04]):
        if .55<=g+(.5*(1-t)*math.tan(math.radians(c))+.5*math.tan(math.radians(p)))<=.68:
            yield n,t,c,p,s,l,g
    yield from product([12,14,16],[.54,.60,.66],[35,38,41],[40.75,41.5,42.25,43],[.38,.5],[.82,.88],[.04])
if 'extend' in sys.argv:
    run('extend',extend(),[6144,872,1,38,1e-5,9,2,12,0])
def refine():
    yield base
    for name in ['grid','extend']:
        data=read(name)
        yield from leaders(data,40)
        for n in {int(r['n']) for r in data}:
            yield from leaders([r for r in data if r['n']==n],2)
    yield from product([13,15],[.50,.54,.58,.62],[24,25,26,27,28,29],
            [42.8,43.0,43.2,43.4,43.6],[.34,.46,.58],[.76,.82,.88],[.04])
if 'refine' in sys.argv:
    run('refine',refine(),[12288,873,1,55,1e-6,9,2,12,1])
def finalists():
    yield base
    data=read('refine')
    yield from leaders(data,24)
    for n in sorted({int(r['n']) for r in data}):
        yield from leaders([r for r in data if r['n']==n],1)
if 'finalists' in sys.argv:
    run('finalists',finalists(),[131072,874,1,100,1e-8,9,2,12,1])
def chosen():
    a=read('finalists')
    assert len(a)==95
    return dict(zip(['ref','balance','bright','flash','eight'],[base]+[key(max(a,key=lambda r:r[u])) for u in ['score','B','S']]+[key(max((r for r in a if r['n']==8),key=lambda r:r['score']))]))
if 'validate' in sys.argv:
    cuts=chosen()
    print(cuts,flush=True)
    for name,q in cuts.items():
        with open(name+'.obj','w') as f:
            subprocess.run(['./check'],input=' '.join(map(str,q)),text=True,stdout=f,check=True)
    run('validation',cuts.values(),[32768,9101,20,120,1e-9,9,2,12,1])
    for name,tilt,step,block in [('axial',0,0,12),('tilted',19,2,12),('shadow',9,2,20),('small',9,2,7),('fine',9,.5,12)]:
        run(name,cuts.values(),[16384,10220,8,110,1e-8,tilt,step,block,1])
    n,t,c,p,s,l,g=cuts['balance']
    run('tolerance',product([n],[t-.01,t,t+.01],[c-.5,c,c+.5],[p-.2,p,p+.2],[s],[l],[g]),[65536,11110,1,100,1e-8,9,2,12,1])
if 'patch' in sys.argv:
    with open('results/patch.csv','w') as f:
        subprocess.run(['./patch'],input=''.join(' '.join(map(str,d))+'\n' for d in chosen().values()),text=True,stdout=f,check=True)
if 'dense' in sys.argv:
    with open('results/dense.csv','w') as f:
        subprocess.run(['./patch','dense'],input=''.join(' '.join(map(str,d))+'\n' for d in list(chosen().values())[:3]),text=True,stdout=f,check=True)
if 'sensitivity' in sys.argv:
    n,t,c,p,s,l,g=chosen()['bright']
    run('sensitivity',product([n],[t-.01,t,t+.01],[c-.5,c,c+.5],[p-.2,p,p+.2],[s],[l],[g]),[65536,11110,1,100,1e-8,9,2,12,1])
