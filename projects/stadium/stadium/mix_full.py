import json,subprocess
P=json.load(open('../hfs/full_plan.json'));SEC=P['SEC'];DUR=P['DUR'];VOEND=P['VOEND']
ORDER=['s1','s2','s3','s4','s5','s6','s7']
SF='../sfx/mixkit/'
beds=[('music/m829.mp3',0,SEC['s2']+1,0,0.30),
      ('music/m587.mp3',SEC['s2']-1,SEC['s4']+1,0,0.28),
      ('music/m680.mp3',SEC['s4']-1,SEC['s5']+1,0,0.28),
      ('music/m614.mp3',SEC['s5']-1,SEC['s7']+1,0,0.32),
      ('music/m679.mp3',SEC['s7']-1,DUR,30,0.32)]
W=SF+'02_transitions/cinematic_whoosh_fast__mixkit-1492.wav'; Ws=SF+'02_transitions/fast_small_sweep__mixkit-166.wav'
sfx=[]
secstarts={round(v,2) for v in SEC.values()}
for sid,t0,tin in P['cuts']:
    if t0<=0: continue
    if tin in('whip','push'):
        big=any(abs(t0-s)<0.05 for s in secstarts)
        sfx.append((W if big else Ws,t0-(0.35 if big else 0.18),0.42 if big else 0.22))
    elif tin=='zoom': sfx.append((SF+'02_transitions/tunnel_reverb_woosh__mixkit-1486.wav',t0-0.3,0.25))
cut={c[0]:c[1] for c in P['cuts']}
sfx+=[(SF+'04_moussem/horse_gallop_dirt__mixkit-77.wav',SEC['s2']+0.1,0.28),
      (SF+'03_ui/explainer_pops_whoosh__mixkit-3005.wav',cut['s1map']+2.6,0.3),
      (SF+'03_ui/interface_click_tone__mixkit-2568.wav',cut['s2sub']+4.26,0.5),
      (SF+'01_hook/crowd_chanting_at_stadium__mixkit-438.wav',SEC['s3']+0.2,0.16),
      (SF+'06_comparison/subtle_drum_impact__mixkit-549.wav',cut['s3chart']+1.6,0.55),
      (SF+'06_comparison/short_bass_hit__mixkit-2299.wav',cut['s3answer']+9.6,0.5),
      (SF+'05_construction/construction_machinery_ambience__mixkit-803.wav',cut['s4build'],0.14),
      (SF+'07_cost/clinking_coins__mixkit-1993.wav',SEC['s5']+0.4,0.4),
      (SF+'06_comparison/drum_deep_impact__mixkit-563.wav',cut['s5warn'],0.5),
      (SF+'07_cost/low_drone_hum__mixkit-2745.wav',cut['s5warn'],0.2),
      (SF+'08_empty_stadium/wind_blowing_ambience__mixkit-2658.wav',cut['s5empty'],0.22),
      (SF+'06_comparison/short_bass_hit__mixkit-2299.wav',cut['s6fifa']+1.76,0.4),
      (SF+'01_hook/stadium_joy_shouting_crowd__mixkit-3022.wav',cut['s6fans'],0.16),
      (SF+'03_ui/modern_technology_select__mixkit-3124.wav',cut['s7cta']+4.94,0.35)]
inp=[];fl=[];n=0
def add(f,extra=[]):
    global n; inp.extend(extra+['-i',f]); n+=1; return n-1
vo=[]
for k in ORDER:
    i=add(f'vo/{k}.wav'); ms=int(SEC[k]*1000); tr=',atrim=0:17.38,afade=t=out:st=17.2:d=0.18' if k=='s7' else ''
    fl.append(f'[{i}:a]aresample=48000,aformat=channel_layouts=stereo{tr},adelay={ms}|{ms}[v{k}]'); vo.append(f'[v{k}]')
fl.append(''.join(vo)+f'amix=inputs={len(vo)}:normalize=0,apad=whole_dur={DUR},asplit=2[vo][vosc]')
mus=[]
for j,(f,a,b,off,g) in enumerate(beds):
    i=add(f,['-ss',str(off)]); L=b-a; ms=int(a*1000)
    fo=f'afade=t=out:st={L-1.6:.2f}:d=1.6' if j<len(beds)-1 else f'afade=t=out:st={L-2.2:.2f}:d=2.2'
    fl.append(f'[{i}:a]aresample=48000,aformat=channel_layouts=stereo,atrim=0:{L:.2f},afade=t=in:d=1.2,{fo},volume={g},adelay={ms}|{ms}[m{j}]'); mus.append(f'[m{j}]')
fl.append(''.join(mus)+f'amix=inputs={len(mus)}:normalize=0,apad=whole_dur={DUR}[mus]')
fl.append('[mus][vosc]sidechaincompress=threshold=0.02:ratio=8:attack=30:release=450[mduck]')
sx=[]
for j,(f,a,g) in enumerate(sfx):
    i=add(f); ms=max(0,int(a*1000))
    fl.append(f'[{i}:a]aresample=48000,aformat=channel_layouts=stereo,atrim=0:6,afade=t=out:st=4.5:d=1.5,volume={g},adelay={ms}|{ms}[x{j}]'); sx.append(f'[x{j}]')
fl.append(''.join(sx)+f'amix=inputs={len(sx)}:normalize=0,apad=whole_dur={DUR}[sfx]')
fl.append(f'[vo][mduck][sfx]amix=inputs=3:normalize=0,atrim=0:{DUR:.3f},loudnorm=I=-14:TP=-1.5:LRA=11[out]')
cmd=['ffmpeg','-y','-v','error']+inp+['-filter_complex',';'.join(fl),'-map','[out]','-ar','48000','../hfs/full/assets/audio.wav']
subprocess.run(cmd,check=True); print('ok sfx',len(sfx))
