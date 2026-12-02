"""
Generate the fixed Darija test sentences with the TTS API and score them.

Scores per model:
  - CER: character error rate of a Whisper transcript vs the input text (intelligibility, lower = better)
  - seconds of audio generated and request time

Usage:
  HABIBI_API_KEY=... python evaluate.py --name A_base --api https://...modal.run \
      --ref ref.wav --ref-text "..." [--endpoint /tts-clone] [--extra model=MAR_FT]
"""

import argparse
import json
import os
import re
import time

import requests
import soundfile as sf


def norm(t):
    t = re.sub(r"[ً-ْـ]", "", t)  # harakat, tatweel
    t = re.sub(r"[إأآا]", "ا", t).replace("ى", "ي").replace("ة", "ه")
    t = re.sub(r"[^\w\s]", " ", t)
    return re.sub(r"\s+", " ", t).strip()


def cer(ref, hyp):
    r, h = norm(ref), norm(hyp)
    d = list(range(len(h) + 1))
    for i in range(1, len(r) + 1):
        prev, d[0] = d[0], i
        for j in range(1, len(h) + 1):
            cur = d[j]
            d[j] = min(d[j] + 1, d[j - 1] + 1, prev + (r[i - 1] != h[j - 1]))
            prev = cur
    return d[len(h)] / max(1, len(r))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--name", required=True)
    ap.add_argument("--api", required=True)
    ap.add_argument("--ref", required=True)
    ap.add_argument("--ref-text", required=True)
    ap.add_argument("--sentences", default=os.path.join(os.path.dirname(__file__), "test_sentences_mar.txt"))
    ap.add_argument("--out", default="eval")
    ap.add_argument("--extra", nargs="*", default=[], help="extra form fields key=value")
    ap.add_argument("--whisper-model", default="large-v3-turbo")
    args = ap.parse_args()

    from faster_whisper import WhisperModel

    out = os.path.join(args.out, args.name)
    os.makedirs(out, exist_ok=True)
    sentences = [s.strip() for s in open(args.sentences, encoding="utf-8") if s.strip()]
    extra = dict(kv.split("=", 1) for kv in args.extra)
    key = os.environ["HABIBI_API_KEY"]

    for i, text in enumerate(sentences):
        path = os.path.join(out, f"{i:02d}.wav")
        if os.path.exists(path):
            continue
        t0 = time.time()
        with open(args.ref, "rb") as f:
            r = requests.post(
                args.api.rstrip("/") + "/tts-clone",
                headers={"x-api-key": key},
                data={"text": text, "dialect": "MAR", "ref_text": args.ref_text, **extra},
                files={"ref_audio": f},
                timeout=600,
            )
        r.raise_for_status()
        open(path, "wb").write(r.content)
        print(f"{i:02d} {time.time() - t0:.1f}s")

    model = WhisperModel(args.whisper_model, device="cpu", compute_type="int8")
    rows, total_audio = [], 0.0
    for i, text in enumerate(sentences):
        audio, sr = sf.read(os.path.join(out, f"{i:02d}.wav"), dtype="float32")
        total_audio += len(audio) / sr
        import numpy as np
        from scipy.signal import resample_poly

        a16 = resample_poly(audio, 16000, sr).astype(np.float32)
        segs, _ = model.transcribe(a16, language="ar", beam_size=5)
        hyp = " ".join(s.text for s in segs)
        rows.append({"i": i, "text": text, "asr": hyp, "cer": round(cer(text, hyp), 3)})

    mean_cer = sum(r["cer"] for r in rows) / len(rows)
    report = {"name": args.name, "mean_cer": round(mean_cer, 4), "audio_seconds": round(total_audio, 1), "rows": rows}
    json.dump(report, open(os.path.join(out, "report.json"), "w", encoding="utf-8"), ensure_ascii=False, indent=1)
    print(f"{args.name}: mean CER = {mean_cer:.3f} over {len(rows)} sentences, {total_audio:.0f}s audio")


if __name__ == "__main__":
    main()
