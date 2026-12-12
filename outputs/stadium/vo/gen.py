import json,sys,requests,os
INS="Moroccan Darija documentary narrator for a YouTube explainer: warm, confident, curious male voice, clear articulation, steady medium-fast pace, natural Moroccan accent, engaging storytelling energy, short pauses between sentences. Keep exactly the same tone, pitch and energy throughout."
for k,txt in json.load(open('sections.json')):
    if len(sys.argv)>1 and k not in sys.argv[1:]: continue
    r=requests.post('https://openrouter.ai/api/v1/audio/speech',headers={'Authorization':'Bearer x'},json={"model":"google/gemini-3.8-flash-tts","voice":"Charon","response_format":"wav","instructions":INS,"input":txt},timeout=600)
    if r.status_code!=200: print(k,r.status_code,r.text[:300]); continue
    open(f'{k}_raw.wav','wb').write(r.content); print(k,'ok',len(r.content),flush=True)
