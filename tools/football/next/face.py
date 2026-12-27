# ملامح وتعابير الوجه من أهداف MakeHuman
from build import *
ET=[('caucasian',.5),('african',.28),('asian',.22)]
def ex(d):
    o={}
    for n,w in d.items():
        l=[n.replace('*',s) for s in('left','right')] if '*' in n else [n]
        for k in l:
            for e,q in ET: o[f'expression/units/{e}/{k}']=o.get(f'expression/units/{e}/{k}',0)+w*q
    return o
EXPR=[('blink',ex({'eye-*-closure':1})),
 ('smile',ex({'mouth-corner-puller':.9,'mouth-upward-retraction':.35,'mouth-part-later':.45,'eye-*-slit':.35,'nose-*-elevation':.2})),
 ('shout',ex({'mouth-open':1,'mouth-corner-puller':.35,'mouth-elevation':.4,'eyebrows-*-up':.5,'eye-*-opened-up':.2})),
 ('effort',ex({'mouth-retraction':.8,'mouth-part-later':.6,'mouth-depression':.25,'eyebrows-*-down':.9,'eye-*-slit':.7,'nose-*-elevation':.5,'neck-platysma':.4})),
 ('sad',ex({'eyebrows-*-inner-up':1,'mouth-depression':.7,'mouth-compression':.3,'eye-*-slit':.4,'eyebrows-*-down':.15})),
 ('brow',ex({'eyebrows-*-up':1,'eyebrows-*-extern-up':.4,'eye-*-opened-up':.9}))]
def delta(mix):
    d=np.zeros_like(v)
    for n,w in mix.items():
        if n not in mt['targets']: print('missing',n); continue
        i,q=target(n); np.add.at(d,i,q*w)
    return d
