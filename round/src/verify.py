"""Check stored results, analytic spot kernel, and replay the final comparison."""
from study import *
from tempfile import TemporaryDirectory
import json
stats=json.loads(Path('results/summary.json').read_text())
for test in ['grid','extend','refine','finalists','validation','small','shadow','fine','tilted','axial','sensitivity','tolerance']:
    a=read(test)
    assert a
    for r in a:
        assert abs(1-sum(r[k] for k in ['B','blocked','down','residual']))<5e-10
        assert abs(r['score']**2-r['B']*r['S'])<5e-10
        assert r['min_g']>.01
print('Energy sums, girdle thicknesses and scores passed.')
# Integrate the spot product independently on a sphere with uniform z and longitude.
z,w=np.polynomial.legendre.leggauss(200)
phi=np.arange(360)*np.pi/180
x=np.outer(np.sqrt(1-z*z),np.cos(phi))
for k in [100,365]:
    for angle in [0,2,6,15,32,90,180]:
        t=np.deg2rad(angle)
        d2=np.cos(t)*z[:,None]+np.sin(t)*x
        num=np.mean(w @ np.exp(k*(z[:,None]+d2-2)))*2*k
        h=np.cos(t/2)
        formula=np.exp(2*k*(h-1))/h if np.cos(t)>=1-72/k else 0
        assert abs(num-formula)<1e-10
print('Spot kernel passed independent numerical integration.')
q=chosen()['bright']
f=read('finalists')
b=max(r['B'] for r in f if key(r)==q)
u=max(r['B']+r['residual'] for r in f if key(r)!=q)
assert b>u
eps=math.sqrt(math.log(2*len(f)/.05)/(2*131072))
print('Brightness leader',q,'sample lower',b,'competitor upper',u,'95% model gap bound',u-b+2*eps)
with TemporaryDirectory() as tmp:
    path=Path(tmp)/'replay.csv'
    with path.open('w') as stream:
        subprocess.run(['./search','131072','874','1','100','1e-8','9','2','12','1'],
                       input=''.join(' '.join(map(str,key(r)))+'\n' for r in f),text=True,stdout=stream,check=True)
    with path.open() as stream:
        out=list(csv.DictReader(stream))
    assert len(out)==len(f)
    for x,y in zip(f,out):
        assert max(abs(x[k]-float(y[k])) for k in x)<1e-8
print('Finalist replay passed.')
