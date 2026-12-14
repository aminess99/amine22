import requests,json,sys,os,re,html,time,hashlib,urllib.parse
UA={'User-Agent':'StadiumVideoBot/1.0 (educational video research)'}
titles=list(dict.fromkeys(l.strip() for f in sys.argv[1:] for l in open(f) if l.strip()))
meta=json.load(open('meta.json')) if os.path.exists('meta.json') else {}
need=[t for t in titles if t not in meta]
for i in range(0,len(need)):
    p={'action':'query','format':'json','titles':need[i],'prop':'imageinfo','iiprop':'url|size|extmetadata|mime'}
    time.sleep(2)
    for k in range(4):
        rr=requests.get('https://commons.wikimedia.org/w/api.php',params=p,headers=UA,timeout=60)
        try: r=rr.json(); break
        except Exception: print('api',rr.status_code,rr.headers.get('retry-after'),rr.text[:80]); time.sleep(20)
    else: continue
    for pg in r['query']['pages'].values():
        if 'imageinfo' not in pg: print('MISSING',pg['title']); continue
        ii=pg['imageinfo'][0]; m=ii['extmetadata']; g=lambda k: re.sub(r'\s+',' ',re.sub('<[^>]+>','',html.unescape(m.get(k,{}).get('value','')))).strip()
        meta[pg['title']]=dict(lic=g('LicenseShortName'),artist=g('Artist'),url=ii['url'].split('?')[0],w=ii['width'],h=ii['height'],page=ii.get('descriptionurl'),mime=ii['mime'])
json.dump(meta,open('meta.json','w'),ensure_ascii=False,indent=1)
for t in titles:
    mm=meta.get(t)
    if not mm: continue
    name=t[5:].replace(' ','_'); h=hashlib.md5(name.encode()).hexdigest(); q=urllib.parse.quote(name)
    base=f'https://upload.wikimedia.org/wikipedia/commons'
    if mm['mime'].startswith('video'):
        fn='dl/'+re.sub(r'[^A-Za-z0-9._-]+','_',name)+'.720p.webm'
        srcs=[f'{base}/transcoded/{h[0]}/{h[:2]}/{q}/{q}.720p.vp9.webm',f'{base}/transcoded/{h[0]}/{h[:2]}/{q}/{q}.720p.webm',f'{base}/transcoded/{h[0]}/{h[:2]}/{q}/{q}.1080p.vp9.webm']
    else:
        fn='dl/'+re.sub(r'[^A-Za-z0-9._-]+','_',name)
        if not fn.lower().endswith(('.jpg','.jpeg','.png')): fn+='.jpg'
        srcs=[f'{base}/thumb/{h[0]}/{h[:2]}/{q}/1920px-{q}' + ('.jpg' if not q.lower().endswith(('.jpg','.jpeg','.png')) else '')] if mm['w']>1920 else [mm['url']]
    mm['file']=fn
    if os.path.exists(fn) and os.path.getsize(fn)>1000: continue
    done=False
    for tries in range(40):
        for s in srcs:
            rr=requests.get(s,headers=UA,timeout=300)
            print(rr.status_code,t,len(rr.content),flush=True)
            if rr.status_code==200: open(fn,'wb').write(rr.content); done=True; break
            if rr.status_code==429: time.sleep(max(20,int(rr.headers.get('retry-after','20')))+5)
            else: time.sleep(3)
        if done: break
    time.sleep(8)
json.dump(meta,open('meta.json','w'),ensure_ascii=False,indent=1)
