# Test 30 s — Ibn Sina hook re-directed with the new skills

Source: the first 27.5 s of `vo/s0_raw.wav` (stops before «ولكن»), then a 2.5 s hold on the question.
Goal: compare with the same 30 s in `out_hf/hospital_final.mp4`.

## Brief (motion-art-direction step 1)
- Audience: Moroccan YouTube viewers, curious, mobile + TV.
- One message: "The new Ibn Sina tower opens this month… and they call it Africa's biggest hospital."
- Mood: serious, confident, documentary.
- Tone cell: **calm–sharp** → personality **Corporate** (no overshoot: serious/financial content).

## Motion-language spec (one choice per row)
| Property | Choice |
|---|---|
| Easing (enter) | `expo.out` ≈ cubic-bezier(0.16, 1, 0.3, 1) |
| Easing (exit) | `power3.in`, 0.2 s + blur 6 px (owner rule: exit faster than entrance) |
| Easing (move / camera) | `power2.inOut`; slow push-ins `sine.inOut` |
| Base unit | 0.4 s (enter 0.4, hero 0.8, micro 0.2) |
| Transition family | hard cut on the word + 0.4 s crossfade at match cuts only. No whips, circles or wipes |
| Stagger | 60 ms (RTL, right to left) |
| Intensity | travel ≤ 40 px, scale 0.96 → 1, overshoot 0 % (numbers: 6 % pop, owner rule) |
| Hold | ≥ 0.3 s stillness after each beat; each text ≥ 1.5 s on screen |

Owner's 3 text effects stay: A tag rise+fade, B number count-up + small pop, C words one by one with the key word marked yellow.

## Look (explainer-video "a film, not slides")
- Ground comes from the subject: **warm paper #EFECE6 + ink #12161D** for documents and photos;
  the real night footage carries its own dark. No navy board, no glow, no grid.
- Accent: owner yellow **#F5B800** as a marker behind the key word (ink text on top: readable on paper and on footage).
- Subject fills the frame; ≤ 6 words on screen per beat; no chrome (no chapter pins, no ECG overlay, no logo).
- One wow moment: the triptych of the 3 real vertical videos at «4 سنين من بعد».

## Hierarchy per beat (hero / support / texture)
| Time | Hero | Support | Texture |
|---|---|---|---|
| 0–5.0 | King launch photo, push into the design board | date «5 ماي 2022» | slow paper vignette drift |
| 5.0–8.2 | official render (match-cut from the board), push into the tower | «برج أبيض» + 33 count | — |
| 8.2–11.1 | 3 real vertical clips, full height, RTL reveal | «4 سنين من بعد…» | — |
| 11.1–17.7 | minister photo | date + quote, word by word, «الشهر» marked | — |
| 17.7–24.6 | 2 real night clips, full height | 1.089 سرير / +6 مليار درهم | — |
| 24.6–30.0 | «أكبر مستشفى فإفريقيا» big on paper | «؟» lands on the bass hit | — |
