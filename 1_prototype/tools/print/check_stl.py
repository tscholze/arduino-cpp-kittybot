"""Checks STLs: closed mesh and size within 165 x 165 x 180 mm. Usage: check_stl.py STL_DIR"""
import struct,sys,os,collections
d=sys.argv[1]
for f in sorted(os.listdir(d)):
    if not f.endswith('.stl'): continue
    b=open(os.path.join(d,f),'rb').read(); n=struct.unpack_from('<I',b,80)[0]
    E=collections.Counter(); lo=[1e9]*3; hi=[-1e9]*3
    for i in range(n):
        v=struct.unpack_from('<9f',b,84+i*50+12)
        p=[tuple(round(c,4) for c in v[3*j:3*j+3]) for j in range(3)]
        for j in range(3):
            for k in range(3): lo[k]=min(lo[k],p[j][k]); hi[k]=max(hi[k],p[j][k])
            a,c=p[j],p[(j+1)%3]; E[(a,c)]+=1
    bad=sum(1 for (a,c),m in E.items() if E.get((c,a),0)!=m)
    s=[hi[k]-lo[k] for k in range(3)]
    print(f'{f:30s} {n:6d} triangles  open/bad edges={bad:<4d} {s[0]:6.1f} x {s[1]:6.1f} x {s[2]:6.1f} mm  fits={"yes" if max(s[0],s[1])<=165 and s[2]<=180 else "NO"}')
