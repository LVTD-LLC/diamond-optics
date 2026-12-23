from study import *
import json

def geometry(name,q):
    vertices,faces=[],[]
    for line in Path(name+'.obj').read_text().splitlines():
        if line.startswith('v '):vertices.append(list(map(float,line.split()[1:])))
        if line.startswith('f '):faces.append([int(i)-1 for i in line.split()[1:]])
    verts=np.array(vertices)
    normals=[]
    with open('results/'+name+'-facets.csv','w') as f:
        print('face,group,angle_from_girdle_deg,outward_azimuth_deg,offset_mm,area_mm2',file=f)
        for i,face in enumerate(faces):
            v=verts[face]
            cross=np.cross(v,np.roll(v,-1,axis=0)).sum(axis=0)
            area=np.linalg.norm(cross)/2
            normal=cross/(2*area)
            group='Table' if i==0 else ('Girdle' if i>7*q[0] else ['Crown main','Star','Pavilion main','Upper half','Lower half','Upper half','Lower half'][(i-1)%7])
            angle=math.degrees(math.acos(min(1.,abs(normal[2]))))
            azimuth=math.degrees(math.atan2(normal[1],normal[0]))%360 if i else 0
            offset=v[0]@normal
            assert np.max(abs(v@normal-offset))<1e-8 and np.max(verts@normal-offset)<1e-8
            print(f'{i+1},{group},{angle:.7f},{azimuth:.7f},{offset:.9f},{area:.9f}',file=f)
            normals.append(normal.tolist())
    return dict(v=vertices,f=faces,n=normals)
if __name__=='__main__':
    meshes={name:geometry(name,q) for name,q in chosen().items()}
    Path('results/meshes.json').write_text(json.dumps(meshes,separators=(',',':')))
