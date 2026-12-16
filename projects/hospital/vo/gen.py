import json,sys,requests,os
INS="Moroccan Darija documentary narrator for a YouTube explainer: warm, confident, curious male voice, clear articulation, steady medium-fast pace, natural Moroccan accent, engaging storytelling energy, short pauses between sentences. Keep exactly the same tone, pitch and energy throughout."
import concurrent.futures as cf
def one(kt):
    k,txt=kt
    if len(sys.argv)>1 and k not in sys.argv[1:]: return
    r=requests.post('https://openrouter.ai/api/v1/audio/speech',headers={'Authorization':'Bearer x'},json={"model":"google/gemini-3.8-flash-tts","voice":"Charon","response_format":"wav","instructions":INS,"input":txt},timeout=600)
    if r.status_code!=200: print(k,r.status_code,r.text[:300],flush=True); return
    open(f'{k}_raw.wav','wb').write(r.content); print(k,'ok',len(r.content),flush=True)
list(cf.ThreadPoolExecutor(5).map(one, json.load(open('sections.json'))))
