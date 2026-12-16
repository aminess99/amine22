#!/usr/bin/env python3
"""Generate an illustrative image with MUSE Image (meta/muse-image) through OpenRouter.

    python3 tools/muse.py OUT.webp "prompt in English" [WIDTHxHEIGHT]

The proxy injects the real OpenRouter key (the 'Bearer x' here is a placeholder).
Every AI image used in a video gets the on-screen tag «ذكاء اصطناعي» and is listed as illustrative in the description.
Never for real people's faces or for logos.
"""
import base64
import json
import sys

import requests

out, prompt = sys.argv[1], sys.argv[2]
size = sys.argv[3] if len(sys.argv) > 3 else "1792x1024"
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
