# خامة عشب تتكرر بلا فواصل: شفرات مرسومة من الأسفل إلى الأعلى. R الإضاءة، G اختلاف اللون، B الارتفاع.   python3 grass.py <a/grass.webp>
import sys, numpy as np
from PIL import Image, ImageDraw, ImageFilter
R = np.random.default_rng(3); N = 512; K = 2; S = N * K; im = Image.new('RGB', (S, S), (46, 110, 20)); d = ImageDraw.Draw(im); n = 62000
def field(m):  # ضوضاء ناعمة تلتف على نفسها
    f = np.fft.rfft2(R.normal(0, 1, (S, S))); y, x = np.fft.fftfreq(S)[:, None] * S, np.fft.rfftfreq(S)[None] * S; a = np.fft.irfft2(f * np.exp(-((x * x + y * y) / m ** 2)), s=(S, S)); return (a - a.mean()) / a.std()
cl, dr, an = field(9), field(14), field(4); P = R.uniform(0, S, (n, 2)); h = np.linspace(0, 1, n) ** .8
for i in range(n):
    x, y = P[i]; xi, yi = int(x) % S, int(y) % S; a = an[yi, xi] * .9 + R.normal(0, .75) + 1.57; l = (9 + 15 * R.random()) * (.75 + .45 * h[i]); v = 40 + 150 * h[i] ** 1.3 + 16 * cl[yi, xi] + R.normal(0, 15) + 26 * np.cos(a - .8); c = (int(np.clip(v, 12, 250)), int(np.clip(118 + 26 * dr[yi, xi] + R.normal(0, 26), 0, 255)), int(255 * h[i])); ex, ey = x + np.cos(a) * l, y - np.sin(a) * l
    for ox in (0, S if x < 26 else -S if x > S - 26 else 0):
        for oy in (0, S if y < 26 else -S if y > S - 26 else 0):
            d.line([x + ox, y + oy, ex + ox, ey + oy], fill=c, width=2 if R.random() < .55 else 3)
            if ox == oy == 0: continue
im = im.resize((N, N), Image.BOX); a = np.asarray(im, float); a[..., 0] = (a[..., 0] - a[..., 0].mean()) / a[..., 0].std() * 36 + 128; im = Image.fromarray(np.uint8(np.clip(a, 0, 255))); im.save(sys.argv[1], quality=82); print(im.size)
