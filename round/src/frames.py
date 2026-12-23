from study import chosen, subprocess, os, Path
os.environ['OMP_NUM_THREADS']=os.getenv('RENDER_THREADS','10')
Path('frames').mkdir(exist_ok=True)
for name,q in chosen().items():
    if name not in ['balance','ref','bright']:continue
    for start,end in [(20,20),(0,19),(21,40)]:
        if all(Path(f'frames/{name}-{mode}{i}.webp').exists() for i in range(start,end+1) for mode in 'ds'): continue
        subprocess.run(['./render','frames/'+name,'480','2',str(start),str(end)],input=' '.join(map(str,q)),text=True,check=True)
