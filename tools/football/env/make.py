# صور الكرة والعشب وأسطح الملعب. كلها محسوبة هنا بالأرقام: لا صورة من الخارج.   python3 make.py <مجلد a> [ball|turf|surf]
import sys, numpy as np
from PIL import Image, ImageDraw
from scipy.ndimage import gaussian_filter as G
OUT = sys.argv[1]; WHAT = sys.argv[2:] or ['ball', 'turf', 'surf']; R = np.random.default_rng(11)
def save(a, name, q, **k): Image.fromarray(np.uint8(np.clip(a, 0, 255) + .5)).save(f'{OUT}/{name}', quality=q, method=6, **k); print(name)
def noise(n, m, m2=None):  # ضوضاء ناعمة تلتف على نفسها
    f = np.fft.rfft2(R.normal(0, 1, (n, n))); y, x = np.fft.fftfreq(n)[:, None] * n, np.fft.rfftfreq(n)[None] * n; a = np.fft.irfft2(f * np.exp(-(x * x / m ** 2 + y * y / (m2 or m) ** 2)), s=(n, n)); return (a - a.mean()) / a.std()
def normals(h, k):  # من الارتفاع إلى اتجاه السطح، ملتفاً. الأخضر إلى أعلى الصورة
    return -(np.roll(h, -1, 1) - np.roll(h, 1, 1)) * k, (np.roll(h, -1, 0) - np.roll(h, 1, 0)) * k

def ball():
    """كرة من 32 قطعة: 12 خماسية و20 سداسية، والخياطة على حدودها. الألوان والرسم من تصميم صافرة."""
    W, H, K = 2048, 1024, 2; w, h = W * K, H * K; P = (1 + 5 ** .5) / 2
    V = np.array([v for a in (-1, 1) for b in (-P, P) for v in ([0, a, b], [a, b, 0], [b, 0, a])], float); V /= np.linalg.norm(V[0])
    F = np.array([(V[i] + V[j] + V[k]) for i in range(12) for j in range(i) for k in range(j) if min(V[i] @ V[j], V[j] @ V[k], V[i] @ V[k]) > .4]); F /= np.linalg.norm(F, axis=1)[:, None]; assert len(F) == 20
    out = np.zeros((H, W, 3), np.float32); nn = np.zeros((H, W, 3), np.float32); ph = np.arange(w) / w * 2 * np.pi; B = 128
    # الارتفاع عند أي اتجاه: قطعة منفوخة قليلاً، وخياطة غائرة، وحبيبات دقيقة
    def field(d):
        a = d @ V.T; f = d @ F.T; s = np.concatenate([a / 2.32744, f / 2.26728], -1); o = np.partition(s, -2, -1); gap = (o[..., -1] - o[..., -2]) * 2.3; pent = a.max(-1) / 2.32744 >= f.max(-1) / 2.26728; return a, gap, pent
    def height(d, gap):
        u = d * 118; peb = np.cos(u[..., 0]) * np.cos(u[..., 1] * 1.03) + np.cos(u[..., 1] * .97 + 1) * np.cos(u[..., 2]) + np.cos(u[..., 2] * 1.05 + 2) * np.cos(u[..., 0] * .95); return -.0125 * np.exp(-(gap / .0105) ** 2) + .006 * np.minimum(1, gap / .09) ** .6 + .00042 * peb * np.minimum(1, gap / .02)
    for y0 in range(0, h, B):
        th = (np.arange(y0, y0 + B) + .5) / h * np.pi; T, Q = np.meshgrid(th, ph, indexing='ij'); d = np.stack([-np.cos(Q) * np.sin(T), np.cos(T), np.sin(Q) * np.sin(T)], -1); a, gap, pent = field(d); e = .0011
        eu = np.stack([np.sin(Q), 0 * Q, np.cos(Q)], -1); ev = np.cross(eu, d) ; ev *= np.sign(ev[..., 1:2] + 1e-9)
        def hh(q): q = q / np.linalg.norm(q, axis=-1, keepdims=True); return height(q, field(q)[1])
        nu = -(hh(d + eu * e) - hh(d - eu * e)) / (2 * e); nv = -(hh(d + ev * e) - hh(d - ev * e)) / (2 * e)
        i = a.argmax(-1); c = V[i]; s0 = np.take_along_axis(a, i[..., None], -1)[..., 0]; ang = np.arccos(np.clip(s0, -1, 1))
        # زاوية حول مركز الخماسي، تبدأ من أحد جيرانه: بتلات حمراء تخرج من كل خماسي وتلتف
        nb = np.array([V[[j for j in range(12) if .4 < V[k] @ V[j] < .5][0]] for k in range(12)]); X = nb - (nb * V).sum(1)[:, None] * V; X /= np.linalg.norm(X, axis=1)[:, None]; Y = np.cross(V, X); az = np.arctan2((d * Y[i]).sum(-1), (d * X[i]).sum(-1))
        sm = lambda x, k: np.clip(x / k + .5, 0, 1); tw = az + (ang - .36) * 1.9; k = np.abs(((tw * 5 / (2 * np.pi)) % 1) - .5) * 2; wide = np.clip(1 - (ang - .33) / .155, 0, 1); petal = sm(wide ** .7 * .62 - (1 - k), .02) * (ang > .3)
        col = np.full(d.shape, 0.); col[:] = (246, 246, 243); col = col * (1 - petal[..., None]) + np.array((226, 44, 40)) * petal[..., None]
        edge = sm(wide ** .7 * .62 + .075 * np.minimum(1, wide * 5) - (1 - k), .02) * (1 - petal) * (ang > .3); col = col * (1 - edge[..., None]) + np.array((255, 150, 40)) * edge[..., None]
        p = pent[..., None]; ring = (np.abs(ang - .2) < .012)[..., None]; col = np.where(p, np.array((24, 27, 62)), col); col = np.where(p & ring, np.array((255, 255, 255)), col); core = (ang < .085 + .03 * np.cos(5 * az))[..., None]; col = np.where(p & core, np.array((226, 44, 40)), col)
        se = np.exp(-(gap / .0075) ** 2)[..., None]; col = col * (1 - .72 * se) * (1 - .10 * np.exp(-(gap / .03) ** 2)[..., None]); rough = .42 + .3 * se[..., 0] + .08 * pent
        n = np.stack([128 + 127 * np.clip(nu * 1.15, -1, 1), 128 + 127 * np.clip(nv * 1.15, -1, 1), rough * 255], -1)
        for dst, src in ((out, col), (nn, n)): dst[y0 // K:(y0 + B) // K] = src.reshape(B // K, K, W, K, 3).mean((1, 3))
    save(out, 'ball.webp', 90); save(nn, 'ball_n.webp', 92)

def turf():
    """عشب يتكرر بلا فواصل: كل شفرة لها وجهان وعرق، فتخرج اللون واتجاه السطح والارتفاع معاً. R الإضاءة، G اختلاف اللون، B الارتفاع"""
    N, S = 2048, 4096; n = 120000; a = Image.new('RGB', (S, S), (30, 118, 0)); b = Image.new('RGB', (S, S), (128, 128, 60)); da, db = ImageDraw.Draw(a), ImageDraw.Draw(b); cl, dr, an = noise(S, 26), noise(S, 14), noise(S, 5); P = R.uniform(0, S, (n, 2)); hs = np.linspace(0, 1, n) ** .8
    for i in range(n):
        x, y = P[i]; X, Y = int(x) % S, int(y) % S; h = hs[i]; t = an[Y, X] * .95 + R.normal(0, .7) + 1.57; L = (34 + 62 * R.random()) * (.75 + .5 * h); w = (3.3 + 2.2 * R.random()) * (.8 + .4 * h); bend = R.normal(0, .45); c0, s0 = np.cos(t), -np.sin(t); c1, s1 = np.cos(t + bend), -np.sin(t + bend); mx, my = x + c0 * L * .55, y + s0 * L * .55; ex, ey = mx + c1 * L * .45, my + s1 * L * .45
        v = 34 + 150 * h ** 1.25 + 15 * cl[Y, X] + R.normal(0, 14); hu = 118 + 24 * dr[Y, X] + R.normal(0, 24); px, py = -s0, c0
        if R.random() < .035: hu += 85; v += 12  # شفرة جافة
        off = [(ox, oy) for ox in ((0, S) if x < 110 else (0, -S) if x > S - 110 else (0,)) for oy in ((0, S) if y < 110 else (0, -S) if y > S - 110 else (0,))]
        for ox, oy in off:
            for sg in (-1, 1):
                q = [(x + ox, y + oy), (x + ox + px * w * sg, y + oy + py * w * sg), (mx + ox + px * w * .8 * sg, my + oy + py * w * .8 * sg), (ex + ox, ey + oy), (mx + ox, my + oy)]; k = v * (1.08 if sg * (px + py) < 0 else .86); da.polygon(q, fill=tuple(int(np.clip(z, 0, 255)) for z in (k, hu, 255 * h))); db.polygon(q, fill=tuple(int(np.clip(z, 0, 255)) for z in (128 + 74 * px * sg + 26 * c1, 128 - 74 * py * sg - 26 * s1, 90 + 165 * h)))
    A = np.asarray(a.resize((N, N), Image.BOX), float).copy(); B = np.asarray(b.resize((N, N), Image.BOX), float).copy(); r = A[..., 0]; low = np.asarray(Image.fromarray(np.float32(r)).resize((512, 512), Image.BOX)); A[..., 0] = np.clip((r - r.mean()) / low.std() * 31 + 128, 4, 252)
    hf = A[..., 2]; ao = np.clip(.62 + (hf - G(hf, 12, mode='wrap')) / 255 * 1.5, .25, 1); B[..., 2] = ao * 255
    save(A, 'turf.webp', 84); save(B, 'turf_n.webp', 84)

def surf():
    """أسطح الملعب: إسمنت بمسام وشقوق صب، ومعدن مشطوب بخطوط تضليع ومسامير. الأحمر والأخضر اتجاه السطح، والأزرق الخشونة"""
    n = 1024; h = noise(n, 5) * .5 + noise(n, 22) * .55 + noise(n, 90) * .45 + noise(n, 260) * .25; pit = np.maximum(0, noise(n, 60) - 2.1) * 2.6; y = np.arange(n)[:, None]; x = np.arange(n)[None]
    joint = np.exp(-((y % 512 - 256) / 3.2) ** 2) * 3 + np.exp(-((x - 512) / 3.2) ** 2) * 3; H = h - pit - joint; a, b = normals(H, .17); save(np.stack([128 + 127 * np.clip(a, -1, 1), 128 + 127 * np.clip(b, -1, 1), np.clip(.84 + .05 * noise(n, 8) + .06 * noise(n, 60), .6, 1) * 255], -1), 'conc_n.webp', 88)
    br = noise(n, 6, 240) * .25; rib = -np.exp(-((x % 128 - 64) / 5.) ** 2) * 5 * np.ones((n, 1)); rv = sum(np.exp(-(((x - cx) ** 2 + (y - cy) ** 2) / 34.)) for cx in range(24, n, 128) for cy in range(64, n, 256)) * 3.2; a, b = normals(br + rib + rv, .2); save(np.stack([128 + 127 * np.clip(a, -1, 1), 128 + 127 * np.clip(b, -1, 1), np.clip(.4 + .07 * noise(n, 6, 240) + .06 * noise(n, 12), .15, .8) * 255], -1), 'metal_n.webp', 88)

for k in WHAT: globals()[k]()
