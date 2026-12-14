import requests,json,os,time,subprocess
UA={'User-Agent':'EducationalVideoResearch/1.0 (low-volume, non-automated-bulk)'}
API='https://commons.wikimedia.org/w/api.php'
def get(url,**kw):
    while True:
        r=requests.get(url,headers=UA,timeout=300,**kw)
        if r.status_code==200: return r
        w=int(r.headers.get('Retry-After','0') or 0) or 120
        print(r.status_code,'wait',w,url[:80],flush=True); time.sleep(min(max(w,60),660))
want=[l.strip() for f in ['list1.txt','list2.txt'] for l in open(f) if l.strip()]
M=json.load(open('meta.json'))
import re,html
for t in want:
    if t not in M:
        r=get(API,params={'action':'query','format':'json','titles':t,'prop':'imageinfo','iiprop':'url|size|extmetadata|mime'}).json()
        pg=list(r['query']['pages'].values())[0]
        if 'imageinfo' not in pg: print('missing',t); continue
        ii=pg['imageinfo'][0]; m=ii['extmetadata']; g=lambda k: re.sub(r'\s+',' ',re.sub('<[^>]+>','',html.unescape(m.get(k,{}).get('value','')))).strip()
        M[t]=dict(lic=g('LicenseShortName'),artist=g('Artist'),url=ii['url'].split('?')[0],w=ii['width'],h=ii['height'],page=ii.get('descriptionurl'),mime=ii['mime'],file='dl/'+re.sub(r'[^A-Za-z0-9._-]+','_',t[5:]))
        json.dump(M,open('meta.json','w'),ensure_ascii=False,indent=1); time.sleep(20)
    fn=M[t]['file']
    if os.path.exists(fn) and os.path.getsize(fn)>1000: continue
    r=get(M[t]['url']); open(fn,'wb').write(r.content); print('ok',fn,len(r.content),flush=True); time.sleep(30)
print('ALL DONE')
