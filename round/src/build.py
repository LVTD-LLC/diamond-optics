from pathlib import Path
import base64,json,sys
def webp(name,k,i):
    p=Path(f'frames/{name}-{k}{i}.webp')
    if not p.exists() and 'preview' in sys.argv:p=Path(f'frames/{name}-{k}20.webp')
    return 'data:image/webp;base64,'+base64.b64encode(p.read_bytes()).decode()
frames={name:{k:[webp(name,k,i) for i in range(41)] for k in 'sd'} for name in ['ref','balance','bright']}
meshes=json.loads(Path('results/meshes.json').read_text())
files={name:dict(obj=Path(name+'.obj').read_text(),csv=Path('results/'+name+'-facets.csv').read_text()) for name in meshes}
s=Path('lab/template.html').read_text()
for tag,data in [('STATS',json.loads(Path('results/summary.json').read_text())),('MODELS',meshes),('FILES',files),('IMAGES',frames)]:
    s=s.replace('__'+tag+'__',json.dumps(data,separators=(',',':')))
Path('compare.html').write_text(s)
