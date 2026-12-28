# يبني الملاعب الأربعة: python3 build.py <مجلد اللعبة a/> <football-assets/stadiums> [رقم]
# المتر وحدة القياس، وY لأعلى، ومركز الملعب في الأصل. الحد الداخلي للمدرجات لا يقل عن 60×41 حتى تبقى حدود الكاميرا صحيحة
import sys, os, json, numpy as np, trimesh
import tex, glb
from trimesh.ray.ray_pyembree import RayMeshIntersector
V = lambda *a: np.array(a, float); UP = V(0, 1, 0); rot = lambda a: V(np.sin(a), 0, np.cos(a))
SUN = {'day': V(-24, 44, 25), 'dusk': V(-14, 46, 26), 'night': V(-10, 48, 20)}
class Geo:
    def __init__(s): s.g = {}; s.crowd = []; s.lamps = []
    def quad(s, node, mat, a, b, c, d, face=None, uv=((0, 0), (1, 0), (1, 1), (0, 1)), n=(1, 1)):
        """a→b على العرض، وd→c فوقهما. face اتجاه الوجه المرئي. n تقسيم لتفصيل الإضاءة"""
        a, b, c, d = map(np.asarray, (a, b, c, d)); uv = np.asarray(uv, float); q = s.g.setdefault(node, {}).setdefault(mat, dict(P=[], uv=[], C=[], N=[], I=[], k=0)); nn = np.cross(b - a, d - a) + np.cross(c - b, a - b) * 0; 
        if np.linalg.norm(nn) < 1e-9: nn = np.cross(c - b, d - b)
        fl = face is not None and nn @ np.asarray(face) < 0; nn = (-nn if fl else nn) / (np.linalg.norm(nn) + 1e-9); mid = (a + b + c + d) / 4; nu, nv = n
        for i in range(nu + 1):
            for j in range(nv + 1):
                f, g = i / nu, j / nv; w = ((1 - f) * (1 - g), f * (1 - g), f * g, (1 - f) * g); p = a * w[0] + b * w[1] + c * w[2] + d * w[3]; q['P'].append(p); q['uv'].append(uv[0] * w[0] + uv[1] * w[1] + uv[2] * w[2] + uv[3] * w[3]); q['C'].append(p + (mid - p) * .14); q['N'].append(nn)
        for i in range(nu):
            for j in range(nv): k = q['k'] + i * (nv + 1) + j; l = k + nv + 1; q['I'] += [k, l + 1, l, k, k + 1, l + 1] if fl else [k, l, l + 1, k, l + 1, k + 1]
        q['k'] += (nu + 1) * (nv + 1)
    def rect(s, node, mat, o, u, v, face, tile=1, tv=None, n=(1, 1)):  # o ركن، u وv ضلعان
        a, b = np.linalg.norm(u) / tile, np.linalg.norm(v) / (tv or tile); s.quad(node, mat, o, o + u, o + u + v, o + v, face, ((0, b), (a, b), (a, 0), (0, 0)), n)
    def box(s, node, mat, c, ax, hx, hy, hz, tile=1, faces='xXyYzZ'):  # ax اتجاه المحور الأول في المستوى
        x = np.asarray(ax, float); x = x / np.linalg.norm(x); z = np.cross(x, UP); z /= np.linalg.norm(z); y = np.cross(z, x); X, Y, Z = x * hx, y * hy, z * hz
        for f, n, u, v in (('X', X, Z, Y), ('x', -X, Z, Y), ('Z', Z, X, Y), ('z', -Z, X, Y), ('Y', Y, X, Z), ('y', -Y, X, Z)):
            if f in faces: s.rect(node, mat, c + n - u - v, 2 * u, 2 * v, n, tile)
    def beam(s, node, mat, a, b, r, tile=2):  # قضيب مربع بين نقطتين
        a, b = np.asarray(a, float), np.asarray(b, float); d = b - a; t = np.cross(d, UP if abs(d[1]) < .95 * np.linalg.norm(d) else V(1, 0, 0)); t /= np.linalg.norm(t); w = np.cross(d, t); w /= np.linalg.norm(w)
        for p, q in ((t, w), (-t, w), (w, t), (-w, t)): s.rect(node, mat, a + p * r - q * r, 2 * r * q, d, p, tile)
# محطة على حافة المدرج: مركز c، واتجاه للخارج n، ونصف قطر R، وإزاحة جانبية off. الموضع عند بعد d من الحافة = c + n(R+d) + t·off
class St:
    def __init__(s, c, n, R=0, off=0): s.c, s.n, s.R, s.off = c, n, R, off; s.t = V(n[2], 0, -n[0])
    def at(s, d, y): return s.c + s.n * (s.R + d) + s.t * s.off + UP * y
AIS = .7
def lerp_st(A, B, f):
    n = A.n * (1 - f) + B.n * f; n /= np.linalg.norm(n); return St(A.c * (1 - f) + B.c * f, n, A.R * (1 - f) + B.R * f, A.off * (1 - f) + B.off * f)
def straight(c, n, half, gap=13.4, step=4.6):  # كتل بين الممرات: [(محطات الكتلة)]، والممرات بينها
    k = max(1, round(2 * half / gap)); t = V(n[2], 0, -n[0]); e = np.linspace(-half, half, k + 1); out = []
    for i in range(k): A, B = St(c + t * e[i], n, 0, AIS), St(c + t * e[i + 1], n, 0, -AIS); m = max(1, round((e[i + 1] - e[i]) / step)); out.append([lerp_st(A, B, j / m) for j in range(m + 1)])
    return out
def bowl(hx, hz, R, gap=13.4, ca=22.5, cs=3):  # حلقة مغلقة بأركان مدورة، تبدأ من منتصف الجهة البعيدة
    out = []; q = [(0, V(0, 0, hz), hx - R), (90, V(hx, 0, 0), hz - R), (180, V(0, 0, -hz), hx - R), (270, V(-hx, 0, 0), hz - R)]
    for deg, c, half in q:
        n = rot(np.radians(deg)); out += straight(c, n, half, gap); cc = V((hx - R) * (1 if deg < 180 else -1), 0, (hz - R) * (1 if deg in (0, 270) else -1)); k = round(90 / ca)
        for i in range(k): A, B = (np.radians(deg + 90 * f / k) for f in (i, i + 1)); S = [St(cc, rot(A + (B - A) * j / cs), R, AIS * (1 - 2 * j / cs)) for j in range(cs + 1)]; out.append(S)
    return out
def side_of(st): return 'NESW'[int(round(np.degrees(np.arctan2(st.n[0], -st.n[2])) / 90)) % 4]  # N الجهة البعيدة عن الكاميرا، S القريبة
def tier(G, blocks, d0, y0, nr, dd, dy, seats, closed, wall='conc', base=0, voms=(), rows=(4, 8), seatpat=None, rail=True, ends=None, stair='stair'):
    """مدرج: لكل صف أرضية ومقاعد، وممرات بدرج، ومداخل، وحاجز أمامي"""
    nb = len(blocks); IN = lambda s: -s.n
    for bi, S in enumerate(blocks):
        sd = side_of(S[len(S) // 2]); nd = 'stand_' + sd; vom = bi in voms; m = len(S) - 1; vj = m // 2; mat = seats[(seatpat(bi, nb) if seatpat else 0) % len(seats)]
        for r in range(nr):
            d, y = d0 + r * dd, y0 + r * dy; u = 0
            for j in range(m):
                A, B = S[j], S[j + 1]; L = np.linalg.norm(A.at(d, 0) - B.at(d, 0)); u1 = u + L / 1.12; f = -A.n - B.n + UP; hole = vom and j == vj and rows[0] <= r < rows[1]
                if hole: u = u1; continue
                G.quad(nd, 'tread', A.at(d, y), B.at(d, y), B.at(d + dd * .62, y), A.at(d + dd * .62, y), UP, ((u, 0), (u1, 0), (u1, .4), (u, .4)))
                G.quad(nd, mat, A.at(d + dd * .5, y + .06), B.at(d + dd * .5, y + .06), B.at(d + dd * 1.02, y + .82), A.at(d + dd * 1.02, y + .82), f, ((u, 1), (u1, 1), (u1, 0), (u, 0))); G.crowd.append((A.at(d + dd * .72, y + .3), B.at(d + dd * .72, y + .3))); u = u1
        if vom:  # مدخل الجمهور
            A, B = S[vj], S[vj + 1]; a, b = rows; ya, yb, da, db = y0 + a * dy, y0 + b * dy, d0 + a * dd, d0 + b * dd; G.quad(nd, 'tread', A.at(da, ya), B.at(da, ya), B.at(db, ya), A.at(db, ya), UP); G.quad(nd, 'dark', A.at(db, ya), B.at(db, ya), B.at(db, yb + .1), A.at(db, yb + .1), IN(A))
            for s, o in ((A, B), (B, A)): G.quad(nd, wall, s.at(da, ya), s.at(db, ya), s.at(db, yb + 1.0), s.at(da, ya + 1.0), o.at(0, 0) - s.at(0, 0))
            G.quad(nd, 'rail', A.at(db, yb + .05), B.at(db, yb + .05), B.at(db, yb + 1.05), A.at(db, yb + 1.05), None, ((0, 1), (2, 1), (2, 0), (0, 0)))
        # الممر بعد هذه الكتلة
        if closed or bi < nb - 1:
            A, B = S[-1], blocks[(bi + 1) % nb][0]
            for r in range(nr): d, y = d0 + r * dd, y0 + r * dy; G.quad(nd, stair, A.at(d, y), B.at(d, y), B.at(d + dd, y + dy), A.at(d + dd, y + dy), UP - A.n, ((0, 1), (1, 1), (1, 0), (0, 0)))
        E = list(zip(S[:-1], S[1:])) + ([(S[-1], blocks[(bi + 1) % nb][0])] if closed or bi < nb - 1 else [])
        for A, B in E:  # الجدار الأمامي والدرابزين
            L = np.linalg.norm(A.at(d0, 0) - B.at(d0, 0)); G.quad(nd, wall, A.at(d0 - .5, base), B.at(d0 - .5, base), B.at(d0 - .5, y0), A.at(d0 - .5, y0), IN(A), ((0, (y0 - base) / 3), (L / 3, (y0 - base) / 3), (L / 3, 0), (0, 0))); G.quad(nd, 'tread', A.at(d0 - .5, y0), B.at(d0 - .5, y0), B.at(d0 + .02, y0), A.at(d0 + .02, y0), UP)
            if rail: G.quad(nd, 'rail', A.at(d0 - .45, y0), B.at(d0 - .45, y0), B.at(d0 - .45, y0 + 1), A.at(d0 - .45, y0 + 1), None, ((0, 1), (L / 1.6, 1), (L / 1.6, 0), (0, 0)))
    if not closed:  # جدارا الطرفين
        for s, o in ((blocks[0][0], blocks[0][-1]), (blocks[-1][-1], blocks[-1][0])):
            nd = 'stand_' + side_of(s); f = s.at(0, 0) - o.at(0, 0); D, Y = d0 + nr * dd, y0 + nr * dy; G.quad(nd, wall, s.at(d0 - .5, 0), s.at(D, 0), s.at(D, Y + 1), s.at(d0 - .5, y0 + 1), f, ((0, Y / 3), (D / 3, Y / 3), (D / 3, 0), (0, (Y - y0) / 3)), (4, 3)); G.quad(nd, wall, s.at(d0 - .5, y0), s.at(D, Y), s.at(D, Y + 1), s.at(d0 - .5, y0 + 1), -f, ((0, .33), (D / 3, .33), (D / 3, 0), (0, 0)), (4, 1))
    return d0 + nr * dd, y0 + nr * dy
def edges(blocks, closed): return [(A, B) for i, S in enumerate(blocks) for A, B in list(zip(S[:-1], S[1:])) + ([(S[-1], blocks[(i + 1) % len(blocks)][0])] if closed or i < len(blocks) - 1 else [])]
def band(G, E, pre, mat, d, y, d1, y1, face, tile=3, tv=None, n=(1, 1), full=False):  # شريط يلتف مع المدرج بين نقطتين (d,y) و(d1,y1)
    U = 0
    for A, B in E:
        L = np.linalg.norm(A.at((d + d1) / 2, 0) - B.at((d + d1) / 2, 0)); H = np.hypot(d1 - d, y1 - y) / (tv or tile); H = 1 if full else H; f = face(A) if callable(face) else face; u1 = U + L / tile; G.quad(pre + side_of(A if abs(A.n[0]) != abs(A.n[2]) else B), mat, A.at(d, y), B.at(d, y), B.at(d1, y1), A.at(d1, y1), f, ((U, H), (u1, H), (u1, 0), (U, 0)), n); U = u1
def dugouts(G, z, tunnel=True):  # دكة البدلاء والنفق في الجهة البعيدة، مواجهة لكاميرا اللعب
    for x in (-13, 13):
        o = V(x, 0, z); L = 4.2; pr = [(0, 0), (0, 1.5), (.35, 2.05), (1.25, 2.15), (1.25, 1.95)]
        for (a, b), (c, d) in zip(pr[:-1], pr[1:]): G.quad('props', 'glass', o + V(-L, b, a), o + V(L, b, a), o + V(L, d, c), o + V(-L, d, c), None)
        for s in (-1, 1): G.quad('props', 'glass', o + V(s * L, 0, 0), o + V(s * L, 0, 1.1), o + V(s * L, 2.1, 1.1), o + V(s * L, 1.6, 0), None)
        for i in range(7): c = o + V(-L + .75 + i * 1.15, .45, .45); G.box('props', 'bench', c, V(1, 0, 0), .24, .06, .22, 1, 'YZxX'); G.quad('props', 'bench', c + V(-.24, 0, -.2), c + V(.24, 0, -.2), c + V(.24, .62, -.26), c + V(-.24, .62, -.26), V(0, 0, 1))
    if tunnel:
        o = V(0, 0, z + .02); G.rect('props', 'dark', o + V(-2.2, 0, 0), V(4.4, 0, 0), V(0, 1.68, 0), V(0, 0, 1)); G.box('props', 'white', o + V(-2.4, .9, .9), V(1, 0, 0), .1, .9, 1.0); G.box('props', 'white', o + V(2.4, .9, .9), V(1, 0, 0), .1, .9, 1.0); G.box('props', 'white', o + V(0, 1.85, .9), V(1, 0, 0), 2.5, .08, 1.0)
def screen(G, c, n, w, h, node='screens'):  # شاشة نتيجة: c المركز، n الاتجاه نحو الملعب
    n = V(n[0], 0, n[2]); n = n / np.linalg.norm(n); t = np.cross(UP, n); t /= np.linalg.norm(t); v = np.cross(n, t); G.quad(node, 'screen', c - t * w / 2 - v * h / 2, c + t * w / 2 - v * h / 2, c + t * w / 2 + v * h / 2, c - t * w / 2 + v * h / 2, n, ((0, 1), (1, 1), (1, 0), (0, 0))); G.box(node, 'steel', c - n * .45, t, w / 2 + .35, h / 2 + .35, .35)
def tower(G, x, z, H, w=6.4, h=4.4):  # برج إنارة شبكي
    f = V(-x, 0, -z) / np.hypot(x, z); t = V(f[2], 0, -f[0]); o = V(x, 0, z); 
    for a, b in ((-1, -1), (1, -1), (1, 1), (-1, 1)): G.beam('towers', 'steel', o + t * a * 1.3 + f * b * 1.3, o + t * a * .6 + f * b * .6 + UP * H, .13)
    k = 9
    for i in range(k):
        r0, r1 = 1.3 - .7 * i / k, 1.3 - .7 * (i + 1) / k; y0, y1 = H * i / k, H * (i + 1) / k
        for a, b in ((t, f), (f, t), (-t, f), (-f, t)): G.quad('towers', 'truss', o + a * r0 - b * r0 + UP * y0, o + a * r0 + b * r0 + UP * y0, o + a * r1 + b * r1 + UP * y1, o + a * r1 - b * r1 + UP * y1, None, ((0, 1), (0, 0), (1, 0), (1, 1)))
    n = f * .9 - UP * .42; n /= np.linalg.norm(n); v = np.cross(t, n); v *= np.sign(v[1]); c = o + UP * (H + h / 2 - .4) + f * .7; G.quad('towers', 'lamp', c - t * w / 2 - v * h / 2, c + t * w / 2 - v * h / 2, c + t * w / 2 + v * h / 2, c - t * w / 2 + v * h / 2, n, ((0, 2), (3, 2), (3, 0), (0, 0))); G.box('towers', 'steel', c - n * .25, t, w / 2 + .2, h / 2 + .2, .2); G.lamps.append([*c.tolist(), 20])
def horizon(G, r=290, h=62, y=-6, k=48):
    for i in range(k): a, b = i / k * 2 * np.pi, (i + 1) / k * 2 * np.pi; p = lambda q, Y: V(np.cos(q) * r, Y, np.sin(q) * r); G.quad('horizon', 'horizon', p(a, y), p(b, y), p(b, y + h), p(a, y + h), -p((a + b) / 2, 0), ((i / k, .99), ((i + 1) / k, .99), ((i + 1) / k, .03), (i / k, .03)))
def plants(G, spots, kind, rng):
    for x, z in spots:
        o = V(x, 0, z)
        if kind == 'palm':
            H = rng.uniform(15, 20.5); lean = V(rng.uniform(-1.2, 1.2), 0, rng.uniform(-1.2, 1.2)); top = o + lean + UP * H; G.beam('plants', 'trunk', o, o + lean * .4 + UP * H * .55, .27); G.beam('plants', 'trunk', o + lean * .4 + UP * H * .55, top, .21)
            for i in range(11): a = i / 11 * 6.283 + rng.uniform(-.2, .2); d = V(np.cos(a), 0, np.sin(a)); s = V(-d[2], 0, d[0]) * 1.0; e = rng.uniform(.2, 1.1); m = top + d * 2 + UP * e; G.quad('plants', 'frond', top - s, m - s, m + s, top + s, None, ((0, 1), (.45, 1), (.45, 0), (0, 0))); G.quad('plants', 'frond', m - s, m + d * 2 - UP * (1.1 + e) - s, m + d * 2 - UP * (1.1 + e) + s, m + s, None, ((.45, 1), (1, 1), (1, 0), (.45, 0)))
        else:
            H, w = rng.uniform(8, 13), rng.uniform(3, 4.4); G.beam('plants', 'trunk', o, o + UP * H * .5, .25)
            for i in range(3): a = i / 3 * np.pi + rng.uniform(0, 1); d = V(np.cos(a), 0, np.sin(a)) * w; G.quad('plants', 'leaf', o - d + UP * H * .28, o + d + UP * H * .28, o + d + UP * H, o - d + UP * H, None, ((0, 1), (1, 1), (1, 0), (0, 0)))
def goals(G):
    for s in (-1, 1):
        X = 52.5 * s; b = lambda *a: G.beam('goals', 'post', *a)
        for z in (-3.72, 3.72): b(V(X, 0, z), V(X, 2.5, z), .06); b(V(X, 2.5, z), V(X + 2.05 * s, 2.5, z), .025); b(V(X + 2.05 * s, 0, z), V(X + 2.05 * s, 2.5, z), .025); G.rect('goals', 'net', V(X, 0, z), V(2.05 * s, 0, 0), V(0, 2.5, 0), None, .2)
        b(V(X, 2.5, -3.78), V(X, 2.5, 3.78), .06); G.rect('goals', 'net', V(X + 2.05 * s, 0, -3.72), V(0, 0, 7.44), V(0, 2.5, 0), None, .2); G.rect('goals', 'net', V(X, 2.5, -3.72), V(0, 0, 7.44), V(2.05 * s, 0, 0), None, .2)
IN = lambda A: -A.n; OUT = lambda A: A.n
def yard(G, r=150): G.rect('yard', 'ground', V(-r, -.06, -r), V(2 * r, 0, 0), V(0, 0, 2 * r), UP, 6, n=(6, 6))
# ───────── 1: الملعب الكبير: طابقان، حلقة مغلقة وسقف كامل
def grand():
    G = Geo(); B = bowl(60, 41, 10); E = edges(B, True); nb = len(B); pat = lambda i, n: 1 if i % 9 == 4 else 0; v1 = [i for i in range(nb) if i % 2 == 0]; v2 = [i for i in range(nb) if i % 2]
    D, Y = tier(G, B, 0, 1.7, 17, .88, .494, ['seatA', 'seatB'], True, 'white', 0, v1, (6, 10), pat); band(G, E, 'stand_', 'dark', D, Y, D, 12.2, IN); band(G, E, 'stand_', 'conc', D, 12.2, 16.5, 12.2, -UP)
    band(G, E, 'stand_', 'white', 16.4, 9.75, 16.4, 11.0, IN); band(G, E, 'led_', 'led', 16.38, 11.0, 16.38, 12.35, IN, 24, None, (1, 1), True)
    D, Y = tier(G, B, 17, 12.4, 18, .9, .7, ['seatA', 'seatB'], True, 'white', 12.35, v2, (7, 11), pat); band(G, E, 'stand_', 'boxes', D, Y, D, Y + 2.9, IN, 8, None, (1, 1), True); band(G, E, 'stand_', 'panel', D, Y + 2.9, D + .4, 34.0, IN)
    IY, OY, DI, DO = 35.4, 34.2, 13, 36; band(G, E, 'roof_', 'skylight', DI, IY, DI + 6, IY - .3, -UP, 6); band(G, E, 'roof_', 'roof', DI + 6, IY - .3, DO, OY, -UP, 6, None, (1, 3)); band(G, E, 'roof_', 'roof', DI, IY + .9, DO, OY + .9, UP, 6); band(G, E, 'roof_', 'white', DI, IY - .5, DI, IY + 1, IN); band(G, E, 'roof_', 'lamp', DI + .1, IY - .55, DI + 1.1, IY - .62, -UP, 1.6, .8, (1, 1), True)
    k = 0
    for S in B:
        A = S[0]; nd = side_of(A); a, b = A.at(DI + .3, IY - .4), A.at(DO - 1, OY - .2); G.quad('roof_' + nd, 'truss', a - UP * 1.4, b - UP * 2.6, b, a, None, ((0, 1), (6, 1), (6, 0), (0, 0))); G.beam('roof_' + nd, 'steel', A.at(DO - 1.2, Y), A.at(DO - 1.2, OY), .32)
    band(G, E, 'facade_', 'louvre', 37, 0, 39, 17, OUT, 4); band(G, E, 'facade_', 'louvre', 39, 17, 36, 35, OUT, 4); band(G, E, 'facade_', 'white', 38.9, 16.4, 39.1, 17.6, OUT)
    for s in (-1, 1): screen(G, V(s * 74.5, 31.6, 0), V(-s, -.16, 0), 15, 6.2)
    for i in range(0, len(E), 6): p = E[i][0].at(DI + .6, IY - 1); G.lamps.append([*p.tolist(), 9])
    dugouts(G, -40.45); yard(G); return G, dict(name='الملعب الكبير', pat=0, roof=[DI, DI, DI, DI], cam=[60, 41, 10], hall=1, fog=1)
# ───────── 2: ملعب الحي القديم: أربع مدرجات منفصلة من الطوب، وأبراج إنارة، وبيوت حوله
def old():
    G = Geo(); rng = np.random.default_rng(4); sides = {'S': (V(0, 0, 41), 0, 51), 'E': (V(60, 0, 0), 90, 33), 'N': (V(0, 0, -41), 180, 51), 'W': (V(-60, 0, 0), 270, 33)}; roofd = {}
    for sd, (c, deg, half) in sides.items():
        n = rot(np.radians(deg)); B = straight(c, n, half, 12.8); E = edges(B, False); nb = len(B); pat = lambda i, k: 1 if abs(i - (k - 1) / 2) < 1 else 0; v = [i for i in range(nb) if i % 2 == (0 if nb < 6 else 1)]
        if sd == 'N':  # المدرج الرئيسي: طابقان وجملون
            D, Y = tier(G, B, 0, 1.6, 12, .86, .46, ['seatA', 'seatB'], False, 'brick', 0, v, (4, 8), pat); band(G, E, 'stand_', 'dark', D, Y, D, 9.6, IN); band(G, E, 'stand_', 'white', D - .6, 8.4, D - .6, 9.8, IN); band(G, E, 'led_', 'led', D - .62, 8.6, D - .62, 9.6, IN, 24, None, (1, 1), True); band(G, E, 'stand_', 'conc', D - .6, 8.4, D, 8.4, -UP)
            D, Y = tier(G, B, D - .1, 9.8, 12, .88, .66, ['seatA', 'seatB'], False, 'brick', 9.7, (), (4, 8), pat); band(G, E, 'stand_', 'boxes', D, Y, D, Y + 2.6, IN, 8, None, (1, 1), True); RI, RO, YI, YO = 3.5, D + 1, 24.6, 22.6
        elif sd == 'S': D, Y = tier(G, B, 0, 1.6, 22, .86, .49, ['seatA', 'seatB'], False, 'brick', 0, v, (7, 11), pat); RI, RO, YI, YO = 6, D + 1, 21, 18.5
        else: D, Y = tier(G, B, 0, 1.6, 19, .86, .49, ['seatA', 'seatB'], False, 'brick', 0, v, (6, 10), pat); RI, RO, YI, YO = 4, D + 1, 18.6, 16.4
        band(G, E, 'stand_', 'brick', D, Y, D, YO, IN, 3, None, (1, 2)); band(G, E, 'facade_', 'brick', D + .6, 0, D + .6, YO, OUT); roofd[sd] = RI
        S = [B[0][0], *[b[0] for b in B[1:]], B[-1][-1]]; band(G, E, 'roof_', 'roof', RI, YI, RO, YO, -UP, 5, None, (1, 3)); band(G, E, 'roof_', 'tiles', RI, YI + .5, RO, YO + .5, UP, 3); band(G, E, 'roof_', 'white', RI, YI - .7, RI, YI + .8, IN)
        for i, s in enumerate(S):
            G.quad('roof_' + sd, 'truss', s.at(RI, YI - 1.5), s.at(RO, YO - 1.5), s.at(RO, YO), s.at(RI, YI), None, ((0, 1), (6, 1), (6, 0), (0, 0)))
            if 0 < i < len(S) - 1: d = 9.6; yb = 1.6 + int(d / .86) * .49; G.beam('roof_' + sd, 'white', s.at(d, 0 if sd != 'N' else 5), s.at(d, YI - (YI - YO) * (d - RI) / (RO - RI)), .16)
        for s in (S[0], S[-1]): G.quad('roof_' + sd, 'panel', s.at(RI, YI - .2), s.at(RO, YO - .2), s.at(RO, YO + .5), s.at(RI, YI + .5), None)
        if sd == 'N':
            f = V(0, 0, 1); o = V(0, YI + .8, -41 - RI + .05); 
            for a, b, c2 in ((V(-9, 0, 0), V(9, 0, 0), V(0, 5, 0)),): G.quad('roof_N', 'white', o + a, o + b, o + c2, o + c2, f); G.quad('roof_N', 'tiles', o + a + V(-.5, -.3, .1), o + c2 + V(0, .3, .1), o + c2 + V(0, .3, -9), o + a + V(-.5, -.3, -9), V(-1, 1, 0)); G.quad('roof_N', 'tiles', o + c2 + V(0, .3, .1), o + b + V(.5, -.3, .1), o + b + V(.5, -.3, -9), o + c2 + V(0, .3, -9), V(1, 1, 0))
            G.quad('roof_N', 'clock', o + V(-1.3, .7, .06), o + V(1.3, .7, .06), o + V(1.3, 3.3, .06), o + V(-1.3, 3.3, .06), f, ((0, 1), (1, 1), (1, 0), (0, 0)))
    for x in (-1, 1):
        for z in (-1, 1): tower(G, x * 70, z * 51, 38)
    screen(G, V(-65, 9.5, -47.5), V(1, -.05, .72), 9, 5)
    for x in (-1, 1): G.beam('screens', 'steel', V(-65 + x * 2.4, 0, -47.8 - x * 3.4), V(-65 + x * 2.4, 7, -47.8 - x * 3.4), .2)
    # صفوف البيوت في الأركان وخلف المدرجات
    def houses(x, z, ax, k, sgn):
        t = V(np.cos(ax), 0, np.sin(ax)); f = V(-np.sin(ax), 0, np.cos(ax)) * sgn; w, d = 7, 8
        for i in range(k): o = V(x, 0, z) + t * i * w; h = 6.4 + rng.uniform(-.3, .5); G.quad('town', 'house', o, o + t * w, o + t * w + UP * h, o + UP * h, f, ((0, 1), (1, 1), (1, 0), (0, 0))); r = -f * d / 2 + UP * (h + 3.2); G.quad('town', 'tiles', o + UP * h + f * .3, o + t * w + UP * h + f * .3, o + t * w + r, o + r, f + UP, ((0, 2), (3, 2), (3, 0), (0, 0))); G.box('town', 'brick', o + t * .5 + r + UP * .3, t, .4, .9, .3, 2, 'xXzZY')
        for e, s in ((V(x, 0, z), -1), (V(x, 0, z) + t * k * w, 1)): G.quad('town', 'brick', e, e - f * d, e - f * d + UP * 6.4, e + UP * 6.4, t * s, ((0, 3), (4, 3), (4, 0), (0, 0))); G.quad('town', 'brick', e + UP * 6.4, e - f * d + UP * 6.4, e - f * d / 2 + UP * 9.8, e - f * d / 2 + UP * 9.8, t * s)
    for sx in (-1, 1):
        for zc, dr in ((-96, 1), (96, -1)): houses(sx * 62 - (28 if sx > 0 else 21), zc, 0, 7, dr)
        for zc in (-84, 42): houses(sx * 104, zc, np.pi / 2, 6, sx)
    plants(G, [(sx * rng.uniform(82, 96), sz * rng.uniform(52, 82)) for sx in (-1, 1) for sz in (-1, 1) for _ in range(7)], 'tree', rng); horizon(G); dugouts(G, -40.45); yard(G)
    return G, dict(name='ملعب الحي القديم', pat=1, roof=[roofd[k] for k in 'NESW'], cam=[60, 41, 0], hall=0, fog=0)
# ───────── 3: ملعب الساحل: حوض مفتوح مدور، أشرعة على الجهة الرئيسية، نخيل وجبال وبحر
def coast():
    G = Geo(); rng = np.random.default_rng(9); hx, hz, R = 64, 45, 24; B = bowl(hx, hz, R, 13, 15, 3); E = edges(B, True); nb = len(B); v = [i for i in range(nb) if i % 2]
    pat = lambda i, n: [0, 0, 1, 0, 0, 2][i % 6]; D, Y = tier(G, B, 0, 1.6, 25, .88, .47, ['seatA', 'seatB', 'seatC'], True, 'stone', 0, v, (9, 13), pat)
    band(G, E, 'stand_', 'stone', D, Y, D, Y + 1.1, IN); band(G, E, 'stand_', 'stone', D, Y + 1.1, D + 3.4, Y + 1.1, UP, 3); band(G, E, 'facade_', 'stone', D + 3.6, 0, D + 3.6, Y + 1.1, OUT); band(G, E, 'facade_', 'rail', D + 3.4, Y + 1.1, D + 3.4, Y + 2.1, None, 1.6, None, (1, 1), True)
    for A, C in E:  # رواق الأقواس حول الحافة عدا الجهة الرئيسية
        s = side_of(A)
        if A.n[2] > -.55 and C.n[2] > -.55: L = np.linalg.norm(A.at(D + 3, 0) - C.at(D + 3, 0)); k = max(1, round(L / 4.6)); G.quad('arcade_' + s, 'arch', A.at(D + 3, Y + 1.1), C.at(D + 3, Y + 1.1), C.at(D + 3, Y + 6), A.at(D + 3, Y + 6), None, ((0, 1), (k, 1), (k, 0), (0, 0)))
    # الأشرعة: سطح مشدود من صارٍ مرتفع إلى حافتين منخفضتين
    ns, w = 9, 13.2; Yr = Y + 2
    for i in range(ns):
        xc = (i - (ns - 1) / 2) * w; k = 8; P = np.zeros((k + 1, k + 1, 3))
        for a in range(k + 1):
            for b in range(k + 1):
                f, g = a / k * 2 - 1, b / k; ridge = 23.5 - 5.5 * g + 4 * np.sin(g * np.pi) * .6; sag = (abs(f) ** 1.45) * (6.6 - 2.4 * g); P[a, b] = V(xc + f * w / 2, ridge - sag, -hz - 1.5 - g * (D + 1.5) + (1 - g) * 3.0 * (1 - abs(f) ** 1.5))
        for a in range(k):
            for b in range(k): q = [P[a, b], P[a + 1, b], P[a + 1, b + 1], P[a, b + 1]]; uv = ((a / k, b / k), ((a + 1) / k, b / k), ((a + 1) / k, (b + 1) / k), (a / k, (b + 1) / k)); G.quad('roof_N', 'sail', *q, UP, uv); G.quad('roof_N', 'sailin', *q, -UP, uv)
        m = V(xc - w / 2, 0, -hz - D - 2.2); G.beam('roof_N', 'white', m + UP * Yr, m + UP * 29, .22); G.beam('roof_N', 'white', m + UP * 28.6, P[0, 0], .05); G.beam('roof_N', 'white', m + UP * 28.6, P[k // 2, 0] - V(w / 2, 0, 0) * 0, .05)
        G.lamps.append([xc, 21.6, -hz - 2.5, 8])
    m = V(ns * w / 2, 0, -hz - D - 2.2); G.beam('roof_N', 'white', m + UP * Yr, m + UP * 29, .22); G.beam('roof_N', 'white', m + UP * 28.6, P[k, 0], .05)
    for x in (-1, 1):
        for z in (-1, 1): tower(G, x * 84, z * 63, 33, 7, 4)
    screen(G, V(hx + D + 1.4, Y + 6.4, 0), V(-1, -.12, 0), 14, 6.4)
    pl = []
    for i in range(46):
        a = i / 46 * 2 * np.pi; n = V(np.cos(a), 0, np.sin(a)); r = rng.uniform(5, 13); x, z = np.clip(n[0] * 1.6, -1, 1) * (hx - R) + n[0] * (R + D + r), np.clip(n[2] * 1.6, -1, 1) * (hz - R) + n[2] * (R + D + r)
        if z > -52: pl.append((x, z))
    plants(G, pl, 'palm', rng); horizon(G, h=70, y=-3); dugouts(G, -44.45); yard(G); return G, dict(name='ملعب الساحل', pat=2, roof=[-2, 99, 99, 99], cam=[60, 41, 11], hall=0, fog=0)
# ───────── 4: ملعب الليلة الزرقاء: مقاعد زرقاء، وممرات خرسانية عريضة، وحاجز أبيض منخفض، وصفوف قريبة من العشب
def blue():
    global AIS
    keep, AIS = AIS, 1.2; G = Geo(); B = bowl(60, 41, 10, 15); AIS = keep; E = edges(B, True); nb = len(B); v1 = [i for i in range(nb) if i % 3 == 1]; v2 = [i for i in range(nb) if i % 2]
    band(G, E, 'stand_', 'smooth', -.35, 0, -.1, 1.3, IN, 4); band(G, E, 'stand_', 'smooth', -.1, 1.3, .5, 1.42, UP, 4)
    D, Y = tier(G, B, 1.0, 2.2, 18, .86, .5, ['seatA'], True, 'smooth', 1.4, v1, (11, 15), None, True, None, 'stairg'); band(G, E, 'stand_', 'dark', D, Y, D, 13.0, IN); band(G, E, 'stand_', 'conc', D, 13.0, 17.0, 13.0, -UP)
    band(G, E, 'stand_', 'smooth', 16.9, 10.9, 16.9, 11.9, IN, 4); band(G, E, 'led_', 'led', 16.88, 11.9, 16.88, 13.15, IN, 24, None, (1, 1), True)
    D, Y = tier(G, B, 17.5, 13.2, 17, .9, .7, ['seatA'], True, 'smooth', 13.15, v2, (7, 11), None, True, None, 'stairg'); band(G, E, 'stand_', 'boxes', D, Y, D, Y + 2.9, IN, 8, None, (1, 1), True); band(G, E, 'stand_', 'panel', D, Y + 2.9, D + .4, 34.0, IN)
    IY, OY, DI, DO = 35.4, 34.2, 13, 36; band(G, E, 'roof_', 'skylight', DI, IY, DI + 9, IY - .4, -UP, 6); band(G, E, 'roof_', 'roof', DI + 9, IY - .4, DO, OY, -UP, 6, None, (1, 3)); band(G, E, 'roof_', 'roof', DI, IY + .9, DO, OY + .9, UP, 6); band(G, E, 'roof_', 'smooth', DI, IY - .5, DI, IY + 1, IN); band(G, E, 'roof_', 'lamp', DI + .1, IY - .55, DI + 1.1, IY - .62, -UP, 1.6, .8, (1, 1), True)
    for S in B:
        A = S[0]; nd = side_of(A); a, b = A.at(DI + .3, IY - .4), A.at(DO - 1, OY - .2); G.quad('roof_' + nd, 'truss', a - UP * 1.4, b - UP * 2.6, b, a, None, ((0, 1), (6, 1), (6, 0), (0, 0))); G.beam('roof_' + nd, 'steel', A.at(DO - 1.2, Y), A.at(DO - 1.2, OY), .32)
        g = [S[-1].at(.55, 1.42), S[-1].at(.55, 1.42) + (B[(B.index(S) + 1) % nb][0].at(.55, 1.42) - S[-1].at(.55, 1.42))]; G.quad('stand_' + side_of(S[-1]), 'rail', g[0], g[1], g[1] + UP * 1.5, g[0] + UP * 1.5, None, ((0, 1), (1.6, 1), (1.6, 0), (0, 0)))  # بوابة عند أسفل كل ممر
    band(G, E, 'facade_', 'louvre', 37, 0, 39, 17, OUT, 4); band(G, E, 'facade_', 'louvre', 39, 17, 36, 35, OUT, 4); band(G, E, 'facade_', 'white', 38.9, 16.4, 39.1, 17.6, OUT)
    for s in (-1, 1): screen(G, V(s * 74.5, 31.6, 0), V(-s, -.16, 0), 15, 6.2)
    for i in range(0, len(E), 6): p = E[i][0].at(DI + .6, IY - 1); G.lamps.append([*p.tolist(), 9])
    dugouts(G, -40.45); yard(G); return G, dict(name='ملعب الليلة الزرقاء', pat=0, roof=[DI, DI, DI, DI], cam=[60, 41, 10], hall=1, fog=1)
def clock():
    from PIL import Image, ImageDraw
    im = Image.new('RGB', (128, 128), (240, 238, 230)); d = ImageDraw.Draw(im); d.ellipse([4, 4, 124, 124], fill=(250, 249, 244), outline=(30, 32, 44), width=7)
    for i in range(12): a = i / 12 * 6.283; d.line([64 + np.cos(a) * 46, 64 + np.sin(a) * 46, 64 + np.cos(a) * 54, 64 + np.sin(a) * 54], fill=(30, 32, 44), width=4)
    d.line([64, 64, 64, 24], fill=(30, 32, 44), width=5); d.line([64, 64, 92, 74], fill=(30, 32, 44), width=6); return im
def mats(i):
    from PIL import Image
    S = [('#b91d26', '#f1eff0', '#b91d26'), ('#1f5a3c', '#d8b04a', '#1f5a3c'), ('#1f7fa6', '#f2efe6', '#d9774a'), ('#1d2a86', '#f2efe6', '#1d2a86')][i]; sail = Image.new('RGB', (64, 64), (246, 243, 236)); d = tex.ImageDraw.Draw(sail); [d.line([k, 0, k, 64], fill=(222, 218, 208)) for k in range(0, 64, 16)]
    A = [tex.seat(c) for c in S]; pc = [(120, 124, 130), (112, 106, 100), (196, 182, 158), (124, 126, 132)][i]
    M = dict(seatA=dict(im=A[0]), seatB=dict(im=A[1]), seatC=dict(im=A[2]), tread=dict(im=tex.conc()), conc=dict(im=tex.conc()), stair=dict(im=tex.stair()), stairg=dict(im=tex.stairg()), smooth=dict(im=tex.smooth()), white=dict(im=tex.panel((222, 224, 228))), panel=dict(im=tex.panel((150, 154, 162))), louvre=dict(im=tex.corr((186, 192, 202))), brick=dict(im=tex.brick()), stone=dict(im=tex.conc((222, 205, 176))), dark=dict(color=(.035, .035, .045)), steel=dict(color=(.42, .44, .48)), ground=dict(im=tex.conc(pc)), boxes=dict(im=tex.boxes(), glow=1), rail=dict(im=tex.rail(), alpha=1, two=1), truss=dict(im=tex.truss(), alpha=1, two=1), roof=dict(im=tex.corr((168, 172, 180))), skylight=dict(im=tex.corr((226, 234, 240)), glow=1), tiles=dict(im=tex.tiles((74, 82, 92) if i == 1 else (150, 84, 60))), lamp=dict(im=tex.lamp(), glow=1), led=dict(color=(.55, .06, .07), glow=1), screen=dict(color=(.05, .06, .1), glow=1), glass=dict(color=(.62, .72, .78), two=1), bench=dict(color=(.72, .07, .1)), arch=dict(im=tex.arch(), alpha=1, two=1), sail=dict(im=sail), sailin=dict(im=sail), frond=dict(im=tex.frond(), alpha=1, two=1), leaf=dict(im=tex.leaf(), alpha=1, two=1), trunk=dict(color=(.24, .17, .11)), house=dict(im=tex.house()), clock=dict(im=clock()), post=dict(color=(.95, .95, .95), rough=.35), net=dict(im=tex.net(), alpha=1, two=1), pitch=dict(im=tex.pitch(i), fmt='JPEG'))
    if i in (1, 2): M['horizon'] = dict(im=tex.horizon(['', 'town', 'coast'][i]), alpha=1, two=1)
    return M
SEE = {'rail', 'truss', 'glass', 'frond', 'leaf', 'horizon', 'net', 'arch', 'screen', 'led', 'lamp'}; THIN = {'skylight'}
def bake(G):
    """لكل رأس: R شمس النهار، G الغروب، B كشافات الليل، A انفتاح السماء. وخريطة ظل للعشب"""
    rng = np.random.default_rng(1); P, I, k = [], [], 0; Pt, It, kt = [], [], 0
    for nd, g in G.g.items():
        for m, q in g.items():
            if m in SEE: continue
            p, i = np.array(q['P']), np.array(q['I']).reshape(-1, 3); P.append(p); I.append(i + k); k += len(p)
            if m not in THIN and nd not in ('plants',): Pt.append(p); It.append(i + kt); kt += len(p)
    mk = lambda P, I: RayMeshIntersector(trimesh.Trimesh(np.concatenate(P), np.concatenate(I), process=False)); full, sunm = mk(P, I), mk(Pt, It)
    def hit(R, o, d): return np.concatenate([R.intersects_any(o[i:i + 400000], d[i:i + 400000]) for i in range(0, len(o), 400000)])
    def sun(o, n, dirn, k=10, sp=.035):
        d = dirn / np.linalg.norm(dirn); D = d + rng.normal(0, sp, (len(o), k, 3)); D /= np.linalg.norm(D, axis=2, keepdims=True); O = np.repeat(o, k, 0); return 1 - hit(sunm, O, D.reshape(-1, 3)).reshape(-1, k).mean(1)
    LP = np.array([l[:3] for l in G.lamps]); 
    def light(o, n, two):
        h = 48; D = rng.normal(0, 1, (len(o), h, 3)); D /= np.linalg.norm(D, axis=2, keepdims=True); D = D + n[:, None] * 1.0; D /= np.linalg.norm(D, axis=2, keepdims=True) + 1e-9; open_ = 1 - hit(full, np.repeat(o, h, 0), D.reshape(-1, 3)).reshape(-1, h) ; sky = (open_ * np.clip(D[..., 1] * 1.6 + .25, 0, 1)).mean(1)
        idx = np.arange(0, len(LP), max(1, len(LP) // 8)); vis = np.zeros(len(o))
        for j in idx: d = LP[j] - o; d /= np.linalg.norm(d, axis=1, keepdims=True); c = np.clip((d * n).sum(1), 0, 1) if not two else 1; vis += (1 - hit(sunm, o + d * .3, d)) * (c > .02)
        return np.stack([sun(o, n, SUN['day']), sun(o, n, SUN['dusk']), .35 + .65 * np.clip(vis / len(idx) * 1.6, 0, 1), np.clip(np.where(n[:, 1] < -.4, .62, .22) + 1.05 * sky, 0, 1)], 1)
    n = 0
    for nd, g in G.g.items():
        for m, q in g.items():
            C, N = np.array(q['C']), np.array(q['N']); two = m in SEE; n += len(q['I']) // 3
            q['L'] = np.ones((len(C), 4)) if nd == 'horizon' or m in ('lamp', 'led', 'screen') else light(C + N * .06, np.where(two, UP, N) if two else N, two)
    cr = np.array(G.crowd).reshape(-1, 3); G.crowdL = light(cr + UP * .75, np.tile(UP, (len(cr), 1)), True); G.crowdP = cr
    X, Z = np.meshgrid(np.linspace(-60, 60, 180), np.linspace(-41, 41, 124)); o = np.stack([X.ravel(), np.full(X.size, .05), Z.ravel()], 1); day = sun(o, None, SUN['day'], 24, .03); h = 96; D = rng.normal(0, 1, (h, 3)); D[:, 1] = np.abs(D[:, 1]) + .15; D /= np.linalg.norm(D, axis=1, keepdims=True); ao = 1 - hit(full, np.repeat(o, h, 0), np.tile(D, (len(o), 1))).reshape(-1, h).mean(1); ao /= ao.max()
    from PIL import Image, ImageFilter
    im = Image.fromarray(np.uint8(np.stack([day, ao, ao], 1).reshape(124, 180, 3) * 255)).filter(ImageFilter.GaussianBlur(.8)); return im, n
if __name__ == '__main__':
    game, lib = sys.argv[1:3]; only = [int(a) - 1 for a in sys.argv[3:]] or [0, 1, 2, 3]
    for i in only:
        G, ex = [grand, old, coast, blue][i](); im, n = bake(G); nodes = {nd: {m: q for m, q in g.items()} for nd, g in G.g.items()}; nodes['crowd'] = {'': dict(P=G.crowdP, uv=None, L=G.crowdL, I=None)}; M = mats(i)
        # لون الخط: المصابيح ومقاس وهجها، وحدود الكاميرا
        ex.update(id=i + 1, lamps=[[round(v, 2) for v in l] for l in G.lamps], license='CC0 1.0', author='Safara'); pl = [('pitch_light', glb.png(im), 'image/png')]
        os.makedirs(game, exist_ok=True); glb.write(f'{game}/st{i + 1}.glb', nodes, M, ex, pl); T = Geo(); goals(T); T.quad('pitch', 'pitch', V(-60, 0, 41), V(60, 0, 41), V(60, 0, -41), V(-60, 0, -41), UP, ((0, 1), (1, 1), (1, 0), (0, 0)))
        L = {k: v for k, v in nodes.items() if k != 'crowd'}; L.update(T.g); L['crowd'] = nodes['crowd']; tri = sum(len(q['I']) // 3 for g in L.values() for q in g.values() if q['I'] is not None); d = f'{lib}/stadium_0{i + 1}'; os.makedirs(d, exist_ok=True); glb.write(f'{d}/stadium_0{i + 1}.glb', L, M, ex, pl)
        seats = np.linalg.norm(G.crowdP[1::2] - G.crowdP[::2], axis=1).sum() / .56; ys = sum(len(q['P']) for g in nodes.values() for q in g.values()); json.dump(dict(id=i + 1, name=ex['name'], triangles=tri, vertices=ys, seats=int(seats), materials=len({m for g in L.values() for m in g}), nodes=list(L), size_game=os.path.getsize(f'{game}/st{i + 1}.glb'), size_library=os.path.getsize(f'{d}/stadium_0{i + 1}.glb'), license='CC0 1.0'), open(f'{d}/info.json', 'w'), ensure_ascii=False, indent=1); print(ex['name'], 'tri', tri, 'verts', ys, 'seats', int(seats), 'KB', os.path.getsize(f'{game}/st{i + 1}.glb') // 1024)
