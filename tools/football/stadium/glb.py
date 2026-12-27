# كاتب GLB قياسي صغير: كل خامة شبكة، وكل مجموعة عقدة باسمها
import io, json, struct, numpy as np
def png(im, fmt='PNG', **k): b = io.BytesIO(); im.save(b, fmt, **k); return b.getvalue()
def write(path, nodes, mats, extras, images=()):
    # nodes: {اسم: {خامة: dict(P, uv, L, I) أو خطوط}}   mats: {اسم: dict(im, alpha, two, glow, color)}
    B = bytearray(); V, A, M, N, T, IM, MT = [], [], [], [], [], [], []
    def view(b, target=None):
        while len(B) % 4: B.append(0)
        V.append({'buffer': 0, 'byteOffset': len(B), 'byteLength': len(b), **({'target': target} if target else {})}); B.extend(b); return len(V) - 1
    def acc(a, ct, ty, target=34962, norm=False, mm=False):
        a = np.ascontiguousarray(a); q = {'bufferView': view(a.tobytes(), target), 'componentType': ct, 'count': len(a), 'type': ty}
        if norm: q['normalized'] = True
        if mm: q['min'] = a.min(0).tolist(); q['max'] = a.max(0).tolist()
        A.append(q); return len(A) - 1
    used = [m for m in mats if any(m in g for g in nodes.values())]; mi = {m: i for i, m in enumerate(used)}; mim = {}
    for m in used:
        o = mats[m]; pb = {'metallicFactor': 0, 'roughnessFactor': o.get('rough', .9)}; q = {'name': m, 'pbrMetallicRoughness': pb}
        if 'im' in o:
            key = id(o['im'])
            if key not in mim: b = png(o['im']) if o.get('fmt') != 'JPEG' else png(o['im'], 'JPEG', quality=88); IM.append({'name': m, 'mimeType': 'image/jpeg' if o.get('fmt') == 'JPEG' else 'image/png', 'bufferView': view(b)}); T.append({'source': len(IM) - 1, 'sampler': 0}); mim[key] = len(T) - 1
            pb['baseColorTexture'] = {'index': mim[key]}
        if 'color' in o: pb['baseColorFactor'] = [*o['color'], 1]
        if o.get('alpha'): q['alphaMode'] = 'MASK'; q['alphaCutoff'] = .4
        if o.get('two'): q['doubleSided'] = True
        if o.get('glow'): q['emissiveFactor'] = [1, 1, 1]; 'im' in o and q.update(emissiveTexture={'index': mim[id(o['im'])]})
        MT.append(q)
    for n, g in nodes.items():
        pr = []
        for m, d in g.items():
            at = {'POSITION': acc(np.asarray(d['P'], '<f4'), 5126, 'VEC3', mm=True)}
            if d.get('uv') is not None: at['TEXCOORD_0'] = acc(np.asarray(d['uv'], '<f4'), 5126, 'VEC2')
            if d.get('L') is not None: at['_LIGHT'] = acc(np.uint8(np.clip(d['L'], 0, 1) * 255 + .5), 5121, 'VEC4', norm=True)
            q = {'attributes': at}
            if d.get('I') is not None: q['indices'] = acc(np.asarray(d['I'], '<u2' if len(d['P']) < 65536 else '<u4'), 5123 if len(d['P']) < 65536 else 5125, 'SCALAR', 34963)
            if m in mi: q['material'] = mi[m]
            else: q['mode'] = 1
            pr.append(q)
        M.append({'name': n, 'primitives': pr}); N.append({'name': n, 'mesh': len(M) - 1})
    for name, b, mt in images: IM.append({'name': name, 'mimeType': mt, 'bufferView': view(b)})
    while len(B) % 4: B.append(0)
    J = {'asset': {'version': '2.0', 'generator': 'safara stadium builder', 'copyright': 'Safara, CC0 1.0'}, 'scene': 0, 'scenes': [{'name': extras['name'], 'nodes': list(range(len(N))), 'extras': extras}], 'nodes': N, 'meshes': M, 'materials': MT, 'accessors': A, 'bufferViews': V, 'buffers': [{'byteLength': len(B)}]}
    if IM: J.update(images=IM, textures=T, samplers=[{'magFilter': 9729, 'minFilter': 9987, 'wrapS': 10497, 'wrapT': 10497}])
    j = json.dumps(J, ensure_ascii=False, separators=(',', ':')).encode(); j += b' ' * (-len(j) % 4)
    open(path, 'wb').write(struct.pack('<III', 0x46546C67, 2, 28 + len(j) + len(B)) + struct.pack('<II', len(j), 0x4E4F534A) + j + struct.pack('<II', len(B), 0x004E4942) + bytes(B))
