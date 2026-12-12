import numpy as np,wave,json
out_all={}
for k in ['s0','s1','s2','s3','s4','s5','s6','s7']:
    w=wave.open(f'{k}_raw.wav');sr=w.getframerate();x=np.frombuffer(w.readframes(w.getnframes()),np.int16)
    H=int(0.01*sr); n=len(x)//H
    e=np.sqrt((x[:n*H].astype(float).reshape(n,H)**2).mean(1))/32768
    sil=e<0.006
    # find silent runs
    runs=[];i=0
    while i<n:
        if sil[i]:
            j=i
            while j<n and sil[j]: j+=1
            runs.append((i,j)); i=j
        else: i+=1
    segs=[];pos=0;keep=[]
    out=[];longs=[]
    for a,b in runs:
        d=(b-a)*0.01
        if a==0: pos=max(0,b-3); continue
        if b>=n: break
        if d<0.15: continue
        out.append(x[pos*H:(a+3)*H])
        g=0.26 if d>=0.42 else 0.12
        if d>=0.42: longs.append(len(np.concatenate(out))/sr)
        out.append(np.zeros(int(g*sr),np.int16)); pos=b-3
    end=n
    while end>0 and sil[end-1]: end-=1
    out.append(x[pos*H:(end+5)*H])
    y=np.concatenate(out)
    o=wave.open(f'{k}.wav','wb');o.setnchannels(1);o.setsampwidth(2);o.setframerate(sr);o.writeframes(y.tobytes())
    out_all[k]={'dur':round(len(y)/sr,3),'breaks':[round(t,3) for t in longs],'raw':round(len(x)/sr,2)}
    print(k,out_all[k]['raw'],'->',out_all[k]['dur'],'breaks',len(longs))
json.dump(out_all,open('timing.json','w'),indent=1)
print('total',sum(v['dur'] for v in out_all.values()))
