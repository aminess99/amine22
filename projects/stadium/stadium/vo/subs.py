import json,re
W=json.load(open('words.json')); S=dict(json.load(open('sections.json')))
def chunks(line,maxw=7):
    toks=line.split(); out=[]; cur=[]
    for t in toks:
        cur.append(t)
        if (len(cur)>=maxw) or (re.search(r'[،:.؟…]$',t) and len(cur)>=3):
            out.append(' '.join(cur)); cur=[]
    if cur:
        if out and len(cur)<=2: out[-1]+=' '+' '.join(cur)
        else: out.append(' '.join(cur))
    return out
res={}
for k,txt in S.items():
    ws=W[k]; L=lambda s: len(re.sub(r'\s','',s))
    tot=sum(L(w[2]) for w in ws); acc=0; fr=[]
    for w in ws: fr.append(acc/tot); acc+=L(w[2])
    ch=[c for line in txt.split('\n') for c in chunks(line)]
    ctot=sum(L(c) for c in ch); cacc=0; out=[]
    for c in ch:
        f0=cacc/ctot; cacc+=L(c); f1=cacc/ctot
        i0=min(range(len(ws)),key=lambda i:abs(fr[i]-f0))
        i1=max(0,min(range(len(ws)),key=lambda i:abs(fr[i]-f1))-1) if f1<0.999 else len(ws)-1
        i1=max(i1,i0)
        out.append([round(ws[i0][0],2),round(ws[i1][1],2),c])
    for a,b in zip(out,out[1:]):
        if a[1]>b[0]: a[1]=b[0]-0.02
    res[k]=out
json.dump(res,open('subs.json','w'),ensure_ascii=False,indent=0)
for c in res['s1']: print(c)
