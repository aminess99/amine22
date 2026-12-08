"""Download short source clips listed in clips.csv and convert them for the Remotion project.

Usage (from the repository root):
    python tools/clip_downloader/download.py            # every row that has a url
    python tools/clip_downloader/download.py signing    # only some rows, by name

For each row with a url it:
  1. downloads the video (<=1080p) with yt-dlp; only start-end if they are given (e.g. 0:35, 1:10),
  2. re-encodes it to H.264 1080p 30fps, WITHOUT audio, small enough for GitHub,
  3. saves remotion/public/tank/clip_src/<name>.mp4,
  4. records title, channel, url, license and dates in remotion/public/tank/clip_src/sources.json.
A whole video longer than 6 minutes is cut to its first 6 minutes: give start/end for long videos.
"""
import csv, json, os, shutil, subprocess, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
OUT = os.path.join(ROOT, 'remotion', 'public', 'tank', 'clip_src')
MAX_WHOLE = 360  # seconds


def ffmpeg_bin():
    exe = shutil.which('ffmpeg')
    if exe:
        return exe
    try:
        import imageio_ffmpeg
        return imageio_ffmpeg.get_ffmpeg_exe()
    except ImportError:
        sys.exit('ffmpeg not found: run  python -m pip install -U yt-dlp imageio-ffmpeg')


def secs(x):
    x = (x or '').strip()
    if not x:
        return None
    s = 0.0
    for part in x.split(':'):
        s = s * 60 + float(part)
    return s


def main(only):
    os.makedirs(OUT, exist_ok=True)
    ff = ffmpeg_bin()
    meta_path = os.path.join(OUT, 'sources.json')
    meta = json.load(open(meta_path, encoding='utf-8')) if os.path.exists(meta_path) else {}
    cookies = os.environ.get('YTDLP_COOKIES_FROM_BROWSER')  # e.g. chrome; only if the user chose it
    rows = list(csv.DictReader(open(os.path.join(HERE, 'clips.csv'), encoding='utf-8')))
    for r in rows:
        name, url = r['name'].strip(), (r['url'] or '').strip()
        if not url or (only and name not in only):
            continue
        a, b = secs(r.get('start')), secs(r.get('end'))
        print(f'\n=== {name}: {url}')
        base = [sys.executable, '-m', 'yt_dlp', '--no-playlist', '--ffmpeg-location', ff]
        if cookies:
            base += ['--cookies-from-browser', cookies]
        info = json.loads(subprocess.run(base + ['-J', url], capture_output=True, text=True, check=True).stdout)
        dur = info.get('duration') or 0
        if a is None and b is None and dur > MAX_WHOLE:
            a, b = 0, MAX_WHOLE
            print(f'  long video ({dur}s): keeping only the first {MAX_WHOLE}s; set start/end to choose')
        with tempfile.TemporaryDirectory() as tmp:
            cmd = base + ['-f', 'bv*[height<=1080][ext=mp4]/bv*[height<=1080]/b[height<=1080]/b',
                          '-o', os.path.join(tmp, 'src.%(ext)s')]
            if a is not None or b is not None:
                cmd += ['--download-sections', f'*{a or 0}-{b if b is not None else "inf"}', '--force-keyframes-at-cuts']
            subprocess.run(cmd + [url], check=True)
            src = os.path.join(tmp, [f for f in os.listdir(tmp) if f.startswith('src.')][0])
            dst = os.path.join(OUT, name + '.mp4')
            subprocess.run([ff, '-y', '-hide_banner', '-loglevel', 'error', '-i', src, '-an',
                            '-vf', 'scale=1920:1080:force_original_aspect_ratio=decrease,pad=1920:1080:(ow-iw)/2:(oh-ih)/2,fps=30',
                            '-c:v', 'libx264', '-preset', 'medium', '-crf', '21', '-pix_fmt', 'yuv420p', '-movflags', '+faststart', dst], check=True)
        mb = os.path.getsize(dst) / 1e6
        meta[name] = {
            'url': url, 'title': info.get('title'), 'channel': info.get('channel') or info.get('uploader'),
            'license': info.get('license') or 'Standard (not Creative Commons)', 'upload_date': info.get('upload_date'),
            'source_duration': dur, 'section': [a, b], 'height': info.get('height'), 'purpose': r.get('purpose'), 'mb': round(mb, 1),
        }
        json.dump(meta, open(meta_path, 'w', encoding='utf-8'), ensure_ascii=False, indent=2)
        print(f'  saved {dst} ({mb:.1f} MB) · license: {meta[name]["license"]}')
        if mb > 95:
            print('  WARNING: over 95 MB, GitHub will refuse it: give a shorter start/end and run again')


if __name__ == '__main__':
    main(set(sys.argv[1:]))
