import gzip,json,os,struct,numpy as np
A=os.environ['ARA3D_DATA'].rstrip('/')+'/'  # مجلد assets من حزمة ara3d-data@1.4.0
T={'Uint32Array':'<u4','Uint8Array':'u1','Float32Array':'<f4','Uint16Array':'<u2','Int16Array':'<i2','Int32Array':'<i4','Int8Array':'i1'}
def pack(f):
    d=gzip.open(A+f).read(); n=struct.unpack('<I',d[4:8])[0]; h=json.loads(d[8:8+n]); o=8+n
    return h['meta'],{a['name']:np.frombuffer(d,T[a['type']],a['length'],o+a['offset']) for a in h['arrays']}
