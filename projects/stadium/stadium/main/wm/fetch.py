import requests,json,sys,os,re,html,time
UA={'User-Agent':'video-research-bot/1.0 (educational explainer)'}
titles=[l.strip() for l in open(sys.argv[1]) if l.strip()]
meta={}
for i in range(0,len(titles),8):
    p={'action':'query','format':'json','titles':'|'.join(titles[i:i+8]),'prop':'imageinfo','iiprop':'url|size|extmetadata|mime','iiurlwidth':2560}
    time.sleep(3)
    for k in range(5):
        rr=requests.post('https://commons.wikimedia.org/w/api.php',data=p,headers=UA,timeout=60)
        try: r=rr.json(); break
        except Exception: print('retry',rr.status_code,rr.text[:100]); time.sleep(5+5*k)
    for pg in r['query']['pages'].values():
        if 'imageinfo' not in pg: print('MISSING',pg['title']); continue
        ii=pg['imageinfo'][0]; m=ii['extmetadata']; g=lambda k: re.sub(r'\s+',' ',re.sub('<[^>]+>','',html.unescape(m.get(k,{}).get('value','')))).strip()
        meta[pg['title']]=dict(lic=g('LicenseShortName'),artist=g('Artist'),url=ii['url'].split('?')[0],thumb=ii.get('thumburl',ii['url']).split('?')[0],w=ii['width'],h=ii['height'],page=ii.get('descriptionurl'),mime=ii['mime'])
os.makedirs('dl',exist_ok=True)
for t,mm in meta.items():
    fn='dl/'+re.sub(r'[^A-Za-z0-9._-]+','_',t[5:])
    if mm['mime'].startswith('video'): src=mm['url']
    else: src=mm['url']
    if not os.environ.get('NODL') and not os.path.exists(fn):
        for k in range(3):
            rr=requests.get(src,headers=UA,timeout=300)
            if rr.status_code==200: open(fn,'wb').write(rr.content); break
            print('dl fail',rr.status_code); time.sleep(5)
    mm['file']=fn; print(t,'->',fn,mm['lic'],mm['artist'][:40])
old=json.load(open('meta.json')) if os.path.exists('meta.json') else {}
old.update(meta); json.dump(old,open('meta.json','w'),ensure_ascii=False,indent=1)
