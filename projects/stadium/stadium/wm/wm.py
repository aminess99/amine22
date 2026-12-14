import requests,sys,json,re,html
UA={'User-Agent':'video-research-bot/1.0 (educational explainer)'}
API='https://commons.wikimedia.org/w/api.php'
def search(q,n=12,video=False):
    p={'action':'query','format':'json','generator':'search','gsrsearch':q+(' filetype:video' if video else ' filetype:bitmap'),'gsrnamespace':6,'gsrlimit':n,
       'prop':'imageinfo','iiprop':'url|size|extmetadata|mime|mediatype','iiurlwidth':1920}
    import time
    for k in range(4):
        rr=requests.get(API,params=p,headers=UA,timeout=60)
        try: r=rr.json(); break
        except Exception: time.sleep(3+k*3)
    else: return []
    out=[]
    for pg in sorted(r.get('query',{}).get('pages',{}).values(),key=lambda x:x.get('index',0)):
        ii=pg['imageinfo'][0]; m=ii.get('extmetadata',{})
        g=lambda k: re.sub('<[^>]+>','',html.unescape(m.get(k,{}).get('value','')))[:60]
        out.append(dict(title=pg['title'],w=ii['width'],h=ii['height'],lic=g('LicenseShortName'),artist=g('Artist'),date=g('DateTimeOriginal')[:10],url=ii['url'],thumb=ii.get('thumburl'),dur=ii.get('duration')))
    return out
if __name__=='__main__':
    video=sys.argv[1]=='v'
    for q in sys.argv[2:]:
        print('###',q)
        for o in search(q,video=video): print(f"  {o['title'][5:70]:66} {o['w']}x{o['h']} {o['lic']:14} {o['date']} {o['artist'][:25]}")
