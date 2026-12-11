import math, os, subprocess, concurrent.futures as cf
import sys; Z=int(sys.argv[1])
def tile(lon,lat):
    n=2**Z; x=(lon+180)/360*n; y=(1-math.asinh(math.tan(math.radians(lat)))/math.pi)/2*n; return x,y
x0,y0=tile(-6.7,36.55); x1,y1=tile(-4.5,35.35)
xs=range(int(x0),int(x1)+1); ys=range(int(y0),int(y1)+1)
print(len(xs),len(ys),xs,ys)
def get(xy):
    x,y=xy; p=f'tiles/{Z}_{x}_{y}.png'
    if not os.path.exists(p): subprocess.run(['curl','-s','-o',p,f'https://s3.amazonaws.com/elevation-tiles-prod/terrarium/{Z}/{x}/{y}.png'])
with cf.ThreadPoolExecutor(8) as ex: list(ex.map(get,[(x,y) for x in xs for y in ys]))
open(f'tiles/range{Z}.txt','w').write(f'{Z} {xs.start} {xs.stop} {ys.start} {ys.stop}')
