# Clip downloader (runs on the user's own computer)

Goal: download the source clips listed in `tools/clip_downloader/clips.csv`, convert them, and push them
to branch `ccr-8e01db91-bo1ke5` so the cloud session can cut them into the video "واش المغرب غادي يصنع الدبابة ديالو؟".
Talk to the user in Arabic.

## Steps
1. Make sure you are on branch `ccr-8e01db91-bo1ke5` and up to date: `git fetch origin ccr-8e01db91-bo1ke5 && git checkout ccr-8e01db91-bo1ke5 && git pull`.
2. Install the tools if missing: `python -m pip install -U yt-dlp imageio-ffmpeg` (uses the user's Python; ask before installing Python itself).
3. If the user gave new links, put them in the `url` column of `clips.csv` (and `start`/`end` like `0:35` when they named a moment).
4. Run `python tools/clip_downloader/download.py` (or with names, e.g. `python tools/clip_downloader/download.py signing k2`).
5. Show the user the summary: each clip's title, channel, licence and size from `remotion/public/tank/clip_src/sources.json`.
6. Commit only `remotion/public/tank/clip_src/` and `tools/clip_downloader/clips.csv`, then push:
   `git add remotion/public/tank/clip_src tools/clip_downloader/clips.csv && git commit -m "Add source clips" && git push origin ccr-8e01db91-bo1ke5`
7. Tell the user to write «الكليبات جاهزة» in the cloud session.

## Rules
- Never commit a file over 95 MB (GitHub limit): ask the user for a shorter start/end instead.
- If YouTube asks to confirm you are not a bot, stop and ask the user. Only with their yes, rerun with their browser's cookies:
  `YTDLP_COOKIES_FROM_BROWSER=chrome` (Windows PowerShell: `$env:YTDLP_COOKIES_FROM_BROWSER="chrome"`), choosing the browser they use.
- Do not touch any other file of the repository, and do not change the video project itself.
