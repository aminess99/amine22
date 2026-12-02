"""
Prepare a single-speaker TTS fine-tuning dataset from long recordings.

Steps:
  1. (optional) remove background music with Demucs (keeps the vocals stem)
  2. transcribe with faster-whisper (Arabic) to get timed segments
  3. merge segments into 3-12 s clips, cut them as 24 kHz mono WAV
  4. write metadata.csv  (audio_file|text, absolute paths) for F5-TTS
     and review.tsv (clip, duration, text) for manual correction

Usage:
  python prepare_dataset.py --inputs raw/*.wav --out dataset [--no-demucs]
"""

import argparse
import csv
import os
import subprocess
import sys

import soundfile as sf


def separate_vocals(path, workdir):
    name = os.path.splitext(os.path.basename(path))[0]
    out = os.path.join(workdir, "htdemucs", name, "vocals.wav")
    if not os.path.exists(out):
        subprocess.run(
            [sys.executable, "-m", "demucs", "--two-stems", "vocals", "-n", "htdemucs", "-o", workdir, path],
            check=True,
        )
    return out


def resample_24k_mono(src, dst):
    subprocess.run(["ffmpeg", "-v", "error", "-y", "-i", src, "-ac", "1", "-ar", "24000", dst], check=True)


def word_clips(segments, min_len=3.0, max_len=12.0, pause=0.3):
    """Build clips from word timestamps: cut at pauses/punctuation once a clip is long enough."""
    words = [w for s in segments for w in (s.words or []) if w.word.strip()]
    clips, cur = [], []
    for i, w in enumerate(words):
        cur.append(w)
        dur = cur[-1].end - cur[0].start
        nxt = words[i + 1] if i + 1 < len(words) else None
        gap = (nxt.start - w.end) if nxt else 99
        punct = w.word.strip()[-1:] in ".,!?،؟؛"
        if (dur >= min_len and (gap >= pause or punct)) or dur >= max_len or nxt is None:
            clips.append({"start": cur[0].start, "end": cur[-1].end, "text": "".join(x.word for x in cur).strip()})
            cur = []
    return [c for c in clips if 1.5 <= c["end"] - c["start"] <= max_len + 1]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--inputs", nargs="+", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--no-demucs", action="store_true")
    ap.add_argument("--whisper-model", default="large-v3-turbo")
    ap.add_argument("--device", default="cpu")
    args = ap.parse_args()

    from faster_whisper import WhisperModel

    out = os.path.abspath(args.out)
    wav_dir = os.path.join(out, "wavs")
    work = os.path.join(out, "_work")
    os.makedirs(wav_dir, exist_ok=True)
    os.makedirs(work, exist_ok=True)

    model = WhisperModel(
        args.whisper_model, device=args.device, compute_type="int8" if args.device == "cpu" else "float16"
    )

    rows = []
    for path in args.inputs:
        name = os.path.splitext(os.path.basename(path))[0]
        src = path if args.no_demucs else separate_vocals(path, work)
        clean = os.path.join(work, f"{name}_24k.wav")
        if not os.path.exists(clean):
            resample_24k_mono(src, clean)

        clean16 = os.path.join(work, f"{name}_16k.wav")
        if not os.path.exists(clean16):
            subprocess.run(["ffmpeg", "-v", "error", "-y", "-i", clean, "-ac", "1", "-ar", "16000", clean16], check=True)
        audio16, _ = sf.read(clean16, dtype="float32")
        segments, _ = model.transcribe(audio16, language="ar", vad_filter=True, beam_size=5, word_timestamps=True)
        audio, sr = sf.read(clean)
        for i, c in enumerate(word_clips(list(segments))):
            s = max(0, int((c["start"] - 0.1) * sr))
            e = min(len(audio), int((c["end"] + 0.15) * sr))
            clip = os.path.join(wav_dir, f"{name}_{i:04d}.wav")
            sf.write(clip, audio[s:e], sr)
            rows.append((clip, round((e - s) / sr, 2), c["text"]))
        print(f"{name}: {sum(1 for r in rows if os.path.basename(r[0]).startswith(name))} clips")

    with open(os.path.join(out, "metadata.csv"), "w", encoding="utf-8", newline="") as f:
        f.write("audio_file|text\n")
        for clip, _, text in rows:
            f.write(f"{clip}|{text.replace('|', ' ')}\n")
    with open(os.path.join(out, "review.tsv"), "w", encoding="utf-8", newline="") as f:
        w = csv.writer(f, delimiter="\t")
        w.writerow(["clip", "seconds", "text"])
        for clip, dur, text in rows:
            w.writerow([os.path.basename(clip), dur, text])
    total = sum(r[1] for r in rows)
    print(f"done: {len(rows)} clips, {total / 60:.1f} minutes -> {out}")


if __name__ == "__main__":
    main()
