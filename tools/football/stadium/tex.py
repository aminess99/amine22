# خامات الملاعب: كلها مرسومة هنا، بلا صور خارجية
import numpy as np
from PIL import Image, ImageDraw, ImageFilter
R = np.random.default_rng(7)
def hexc(h): return tuple(int(h[i:i + 2], 16) for i in (1, 3, 5))
def mul(c, k): return tuple(int(max(0, min(255, v * k))) for v in c)
def noise(w, h, base, amp, blur=0):
    n = R.normal(0, 1, (h, w)); n = np.asarray(Image.fromarray(np.uint8(np.clip(n * 40 + 128, 0, 255))).filter(ImageFilter.GaussianBlur(blur)), float) if blur else n * 40 + 128
    n = (n - n.mean()) / (n.std() + 1e-6); return Image.fromarray(np.uint8(np.clip(np.array(base)[None, None] + (n * amp)[..., None], 0, 255)))
def seat(col):  # مقعدان متجاوران، يُرى الظهر ثم القاعدة
    c = hexc(col); im = Image.new('RGB', (128, 64), (92, 91, 96)); d = ImageDraw.Draw(im)
    for x in (4, 68):
        d.rounded_rectangle([x, 2, x + 56, 40], 9, fill=mul(c, .8)); d.rounded_rectangle([x + 2, 3, x + 54, 34], 8, fill=c); d.rounded_rectangle([x + 9, 6, x + 47, 12], 3, fill=mul(c, 1.25)); d.rounded_rectangle([x + 3, 38, x + 53, 56], 5, fill=mul(c, 1.08)); d.rectangle([x + 3, 54, x + 53, 59], fill=mul(c, .5))
    return im
def conc(b=(148, 146, 144)):
    im = noise(128, 128, b, 7, 1.2); d = ImageDraw.Draw(im, 'RGBA'); d.line([0, 0, 128, 0], fill=(40, 40, 44, 110), width=2); d.line([0, 0, 0, 128], fill=(40, 40, 44, 90), width=2); return im
def stair():
    im = noise(64, 64, (176, 174, 170), 5); d = ImageDraw.Draw(im)
    for y in (0, 32): d.rectangle([0, y, 64, y + 5], fill=(214, 178, 62)); d.rectangle([0, y + 20, 64, y + 31], fill=(118, 117, 118))
    return im
def stairg():  # درج خرساني عريض: سطح فاتح وحافة ظل
    im = noise(128, 64, (168, 166, 160), 5, .8); d = ImageDraw.Draw(im, 'RGBA')
    for y in (0, 32): d.rectangle([0, y, 128, y + 1], fill=(205, 203, 197, 255)); d.rectangle([0, y + 19, 128, y + 31], fill=(96, 95, 94, 150)); d.rectangle([0, y + 19, 128, y + 20], fill=(70, 70, 72, 160))
    return im
def smooth():  # حاجز أبيض أملس بفواصل خفيفة
    im = noise(128, 64, (222, 223, 222), 2, 2); d = ImageDraw.Draw(im); d.line([0, 0, 0, 64], fill=(168, 170, 172), width=1); d.line([0, 1, 128, 1], fill=(240, 240, 238), width=2); return im
def rail():
    im = Image.new('RGBA', (128, 64), (225, 227, 232, 0)); d = ImageDraw.Draw(im); q = (226, 228, 233, 255); d.rectangle([0, 1, 128, 7], fill=q); d.rectangle([0, 34, 128, 37], fill=q); d.rectangle([0, 0, 6, 64], fill=q)
    for i in range(1, 12): d.rectangle([i * 11, 8, i * 11 + 2, 64], fill=q)
    return im
def brick():
    im = noise(128, 128, (128, 62, 46), 8); d = ImageDraw.Draw(im)
    for r in range(16):
        for k in range(-1, 5):
            x = k * 32 + (r % 2) * 16; c = mul((146, 70, 52), R.uniform(.72, 1.14)); d.rectangle([x + 1, r * 8 + 1, x + 30, r * 8 + 6], fill=c)
        d.line([0, r * 8 + 7, 128, r * 8 + 7], fill=(160, 146, 130))
    return im
def panel(c=(208, 211, 216)):
    im = noise(128, 128, c, 3, 2); d = ImageDraw.Draw(im)
    for i in range(0, 128, 32): d.line([i, 0, i, 128], fill=mul(c, .72), width=2); d.line([i + 2, 0, i + 2, 128], fill=mul(c, 1.12))
    d.line([0, 1, 128, 1], fill=mul(c, .66), width=3); return im
def corr(c):
    a = np.zeros((32, 64, 3)); x = np.arange(64); a[:] = (np.array(c)[None] * (.86 + .2 * np.sin(x / 64 * 2 * np.pi * 4))[:, None])[None]; return Image.fromarray(np.uint8(np.clip(a, 0, 255)))
def truss(c=(222, 224, 230)):
    im = Image.new('RGBA', (128, 64), c + (0,)); d = ImageDraw.Draw(im); q = c + (255,); d.rectangle([0, 0, 128, 7], fill=q); d.rectangle([0, 56, 128, 63], fill=q)
    d.line([0, 60, 64, 3], fill=q, width=6); d.line([64, 3, 128, 60], fill=q, width=6); d.rectangle([61, 0, 67, 63], fill=q); return im
def boxes():  # مقصورات زجاجية مضاءة من الداخل
    im = Image.new('RGB', (256, 64), (38, 40, 48)); d = ImageDraw.Draw(im)
    for i in range(4):
        w = int(R.integers(150, 235)); d.rectangle([i * 64 + 4, 6, i * 64 + 59, 54], fill=(w, int(w * .86), int(w * .62))); d.rectangle([i * 64 + 4, 38, i * 64 + 59, 54], fill=(74, 62, 54))
        for k in range(3): x = i * 64 + 12 + k * 16 + int(R.integers(-3, 4)); d.ellipse([x, 24, x + 7, 31], fill=(50, 40, 38)); d.rectangle([x - 2, 31, x + 9, 46], fill=mul((90, 90, 110), R.uniform(.4, 1.2)))
        d.rectangle([i * 64 + 30, 6, i * 64 + 32, 54], fill=(38, 40, 48))
    return im
def arch(c=(231, 214, 184)):  # رواق أقواس
    im = Image.new('RGBA', (256, 256), c + (255,)); im.paste(noise(256, 256, c, 5, 1).convert('RGBA')); d = ImageDraw.Draw(im); 
    d.rectangle([40, 120, 216, 256], fill=(0, 0, 0, 0)); d.pieslice([34, 40, 222, 216], 180, 360, fill=(0, 0, 0, 0)); d.rectangle([34, 118, 222, 132], fill=(0, 0, 0, 0))
    d.arc([22, 28, 234, 228], 180, 360, fill=(176, 92, 60, 255), width=9); d.rectangle([0, 0, 256, 10], fill=(196, 120, 84, 255)); d.rectangle([0, 16, 256, 20], fill=(70, 120, 150, 255)); return im
def frond():
    im = Image.new('RGBA', (128, 64), (62, 96, 40, 0)); d = ImageDraw.Draw(im)
    for i in range(46):
        x = 2 + i * 2.7; l = 30 * np.sin(min(1, (i + 4) / 14) * np.pi / 2) * (1 - (i / 48) ** 3); c = mul((74, 112, 46), R.uniform(.65, 1.25)) + (255,)
        for s in (-1, 1): d.line([x, 32, x + 11, 32 + s * l], fill=c, width=2)
    d.line([0, 32, 126, 32], fill=(120, 110, 60, 255), width=3); return im
def leaf():
    im = Image.new('RGBA', (128, 128), (50, 80, 38, 0)); d = ImageDraw.Draw(im)
    for i in range(700):
        a, r = R.uniform(0, 6.283), 60 * R.uniform(0, 1) ** .5; x, y = 64 + np.cos(a) * r * .92, 62 + np.sin(a) * r; s = R.uniform(2, 6); d.ellipse([x - s, y - s, x + s, y + s], fill=mul((66, 100, 44), R.uniform(.5, 1.3) * (1.15 - y / 210)) + (255,))
    return im
def house():
    im = Image.new('RGB', (256, 128)); im.paste(brick().resize((128, 128)), (0, 0)); im.paste(brick().resize((128, 128)), (128, 0)); d = ImageDraw.Draw(im)
    for x in (18, 78, 146, 206):
        for y in (16, 70): d.rectangle([x - 3, y - 3, x + 31, y + 37], fill=(228, 224, 214)); d.rectangle([x, y, x + 28, y + 34], fill=(62, 74, 90) if R.random() < .6 else (222, 186, 112)); d.line([x + 14, y, x + 14, y + 34], fill=(228, 224, 214), width=2); d.line([x, y + 17, x + 28, y + 17], fill=(228, 224, 214), width=2)
    return im
def tiles(c=(92, 74, 70)):
    im = noise(64, 64, c, 6); d = ImageDraw.Draw(im)
    for y in range(0, 64, 8): d.line([0, y, 64, y], fill=mul(c, .6), width=2)
    return im
def lamp():
    im = Image.new('RGB', (64, 64), (60, 62, 70)); d = ImageDraw.Draw(im)
    for x in (3, 34):
        for y in (3, 34): d.ellipse([x, y, x + 26, y + 26], fill=(255, 250, 236)); 
    return im
def horizon(kind):  # صورة بانورامية تلتف حول الملعب
    W, H = 2048, 128; im = Image.new('RGBA', (W, H), (0, 0, 0, 0)); d = ImageDraw.Draw(im); x = np.arange(W) / W * 2 * np.pi
    def ridge(base, amp, seed, col, f=(2, 5, 11, 23, 47)):
        r = np.random.default_rng(seed); y = base + sum(amp / (k ** .8) * np.sin(k * x + r.uniform(0, 6.28)) for k in f); c = np.array(im); yy = np.arange(H)[:, None]; m = yy >= (H - y)[None]; t = np.clip((yy - (H - y)[None]) / 40, 0, 1)[..., None]; C = np.array(col)[None, None] * (1.12 - .25 * t); c[m] = np.concatenate([np.broadcast_to(C, (H, W, 3)), np.full((H, W, 1), 255)], 2)[m]; return Image.fromarray(np.uint8(np.clip(c, 0, 255)))
    if kind == 'coast':
        im = ridge(52, 20, 3, (142, 156, 178)); im = ridge(34, 13, 5, (112, 128, 138)); im = ridge(17, 5, 9, (96, 112, 84), (3, 7, 19, 41, 83)); d = ImageDraw.Draw(im)
        for i in range(240): a = int(R.integers(0, W)); h = int(R.integers(5, 15)); w = int(R.integers(5, 13)); c = mul((236, 226, 208), R.uniform(.82, 1.02)) + (255,); d.rectangle([a, H - 9 - h, a + w, H - 6], fill=c); d.rectangle([a + 2, H - 6 - h, a + 3, H - 4 - h], fill=(90, 100, 120, 255))
    else:
        for c, lo, hi, n in (((128, 140, 158), 26, 74, 130), ((104, 112, 128), 14, 44, 190), ((94, 82, 80), 8, 20, 300)):
            for i in range(n):
                a, h, w = int(R.integers(0, W)), int(R.integers(lo, hi)), int(R.integers(9, 30)); q = mul(c, R.uniform(.86, 1.12)); d.rectangle([a, H - h, a + w, H], fill=q + (255,))
                for y in range(H - h + 4, H - 3, 5):
                    for z in range(a + 3, a + w - 2, 5):
                        if R.random() < .5: d.rectangle([z, y, z + 1, y + 2], fill=mul(q, .72 if R.random() < .75 else 1.35) + (255,))
    im = np.array(im); im[:, :3][im[:, :3, 3] == 0] = im[:, -3:][im[:, :3, 3] == 0]; return Image.fromarray(im)
def pitch(pat):  # للمكتبة فقط: اللعبة ترسم العشب والخطوط داخل بطاقة الرسوم
    S = 16; W, H = 120 * S, 82 * S; X, Z = np.meshgrid((np.arange(W) + .5) / S - 60, (np.arange(H) + .5) / S - 41); st = np.floor((X + 52.5) / 5.25) % 2
    if pat == 1: st = (st + np.floor((Z + 34) / 5.667)) % 2
    if pat == 2: st = np.floor(np.hypot(X, Z) / 5.25) % 2
    g = np.array([[64, 112, 36], [82, 138, 46]])[st.astype(int)] * (1 + R.normal(0, .09, (H, W, 1))); bx = lambda x, z, a, b: np.abs(np.hypot(np.maximum(np.abs(x) - a, 0), np.maximum(np.abs(z) - b, 0)) + np.minimum(np.maximum(np.abs(x) - a, np.abs(z) - b), 0)); A, B = np.abs(X), np.abs(Z)
    D = np.minimum.reduce([bx(X, Z, 52.5, 34), np.where(B < 34, A, 9), np.abs(np.hypot(X, Z) - 9.15), bx(A - 44.25, Z, 8.25, 20.16), bx(A - 49.75, Z, 2.75, 9.16), np.where(A < 36, np.abs(np.hypot(A - 41.5, Z) - 9.15), 9), np.hypot(A - 41.5, Z) - .06, np.hypot(X, Z) - .06, np.where((A < 52.5) & (B < 34), np.abs(np.hypot(A - 52.5, B - 34) - 1), 9)]); L = np.clip((.062 - D) * S + .5, 0, 1)[..., None]
    return Image.fromarray(np.uint8(np.clip(g * (1 - L) + 236 * L, 0, 255)))
def net():
    im = Image.new('RGBA', (64, 64), (255, 255, 255, 0)); ImageDraw.Draw(im).rectangle([0, 0, 63, 63], outline=(255, 255, 255, 255), width=5); return im
