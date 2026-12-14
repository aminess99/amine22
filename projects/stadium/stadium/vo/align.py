import json,numpy as np
from faster_whisper import WhisperModel
m=WhisperModel('small',device='cpu',compute_type='int8',cpu_threads=4)
S=json.load(open('sections.json')); out={}
for k,txt in S:
    f='s0_hook.wav' if k=='s0' else f'{k}.wav'
    import subprocess
    a=np.frombuffer(subprocess.check_output(['ffmpeg','-v','error','-i',f,'-ac','1','-ar','16000','-f','f32le','-']),np.float32)
    segs,_=m.transcribe(a,language='ar',word_timestamps=True,vad_filter=False,beam_size=1)
    words=[(w.start,w.end,w.word) for s in segs for w in s.words]
    out[k]=words; print(k,len(words),flush=True)
json.dump(out,open('words.json','w'),ensure_ascii=False)
