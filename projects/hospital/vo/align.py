import json, subprocess, numpy as np
from faster_whisper import WhisperModel
m = WhisperModel('small', device='cpu', compute_type='int8', cpu_threads=4)
out = {}
for k, txt in json.load(open('sections.json')):
    a = np.frombuffer(subprocess.check_output(['ffmpeg', '-v', 'error', '-i', f'{k}_raw.wav', '-ac', '1', '-ar', '16000', '-f', 'f32le', '-']), np.float32)
    segs, _ = m.transcribe(a, language='ar', word_timestamps=True, vad_filter=False, beam_size=1)
    out[k] = [(round(w.start, 2), round(w.end, 2), w.word) for s in segs for w in s.words]
    print(k, len(out[k]), flush=True)
json.dump(out, open('words.json', 'w'), ensure_ascii=False)
