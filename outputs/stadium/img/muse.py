import requests,sys,base64,json
name,prompt=sys.argv[1],sys.argv[2]
r=requests.post('https://openrouter.ai/api/v1/images',headers={'Authorization':'Bearer x'},json={"model":"meta/muse-image","prompt":prompt,"size":"1792x1024"},timeout=600)
print(r.status_code)
if r.status_code!=200: print(r.text[:800]); sys.exit(1)
j=r.json(); d=j['data'][0]
if 'b64_json' in d and d['b64_json']: open(name,'wb').write(base64.b64decode(d['b64_json']))
else: open(name,'wb').write(requests.get(d['url']).content)
print({k:v for k,v in j.items() if k!='data'})
