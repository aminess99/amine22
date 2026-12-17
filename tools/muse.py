#!/usr/bin/env python3
"""Generate an illustrative image with MUSE Image (meta/muse-image) through OpenRouter.

    python3 tools/muse.py OUT.webp "prompt in English" [WIDTHxHEIGHT] [--ma]

The proxy injects the real OpenRouter key (the 'Bearer x' here is a placeholder).
Every AI image used in a video gets the on-screen tag «ذكاء اصطناعي» and is listed as illustrative in the description.
Never for real people's faces or for logos.
"""
import base64
import json
import sys

import requests

# --ma : make people, places and objects read as real, contemporary Morocco (not a tourist cliché)
MA_STYLE = ("Set in contemporary Morocco, photorealistic documentary photo. People are Moroccan (North African / Amazigh / Arab features, "
            "varied ages and skin tones), dressed as Moroccans really dress today: a mix of modern clothes, djellabas, hijabs in muted colours, "
            "some women without headscarf. Show ONLY the people, place and objects the prompt describes: no doctors, nurses or "
            "hospital elements unless the prompt asks for them. Real Moroccan details: "
            "Arabic and French signage (no real brand names), zellige tiles, plastered walls, "
            "red-white Moroccan flags only when relevant, Rabat blue petit taxis in street scenes. Natural light, no orientalist clichés, "
            "no camels or desert unless asked, no text overlays, no logos, no watermark.")
args = [a for a in sys.argv[1:] if a != "--ma"]
out, prompt = args[0], args[1]
size = args[2] if len(args) > 2 else "1792x1024"
if "--ma" in sys.argv:
    prompt = prompt.rstrip(". ") + ". " + MA_STYLE
r = requests.post("https://openrouter.ai/api/v1/images", headers={"Authorization": "Bearer x"},
                  json={"model": "meta/muse-image", "prompt": prompt, "size": size}, timeout=600)
print(r.status_code)
if r.status_code != 200:
    print(r.text[:800])
    sys.exit(1)
j = r.json()
d = j["data"][0]
if d.get("b64_json"):
    open(out, "wb").write(base64.b64decode(d["b64_json"]))
else:
    open(out, "wb").write(requests.get(d["url"], timeout=120).content)
print(json.dumps({k: v for k, v in j.items() if k != "data"}))
