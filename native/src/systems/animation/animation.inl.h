/* مولّد بأداة native/jsc من public/football: لا تعدّله هنا */
#pragma once
namespace g {
inline Arr<Num> mul3(Arr<Num> o, Arr<Num> a, Arr<Num> b) {
  for (Num r = 0.; r < 3.; r++) {
    Num x = a[r * 3.];
    Num y = a[r * 3. + 1.];
    Num z = a[r * 3. + 2.];
    o.w(r * 3.) = x * b[0] + y * b[3] + z * b[6];
    o.w(r * 3. + 1.) = x * b[1] + y * b[4] + z * b[7];
    o.w(r * 3. + 2.) = x * b[2] + y * b[5] + z * b[8];
  }
  return o;
}
inline Arr<Num> RX(Num a) {
  Num c = cos_(a);
  Num s = sin_(a);
  _x.w(0) = 1.;
  _x.w(1) = (_x.w(2) = (_x.w(3) = (_x.w(6) = 0.)));
  _x.w(4) = c;
  _x.w(5) = -s;
  _x.w(7) = s;
  _x.w(8) = c;
  return _x;
}
inline Arr<Num> RY(Num a) {
  Num c = cos_(a);
  Num s = sin_(a);
  _y.w(4) = 1.;
  _y.w(1) = (_y.w(3) = (_y.w(5) = (_y.w(7) = 0.)));
  _y.w(0) = c;
  _y.w(2) = s;
  _y.w(6) = -s;
  _y.w(8) = c;
  return _y;
}
inline Arr<Num> RZ(Num a) {
  Num c = cos_(a);
  Num s = sin_(a);
  _z.w(8) = 1.;
  _z.w(2) = (_z.w(5) = (_z.w(6) = (_z.w(7) = 0.)));
  _z.w(0) = c;
  _z.w(1) = -s;
  _z.w(3) = s;
  _z.w(4) = c;
  return _z;
}
inline Ref<LoadBody> loadBody(Str js, Str mvj, Arr<int16_t> mv, Str moj, Arr<int16_t> mo) {
  Ref<LoadBody> h = fromJ<Ref<LoadBody>>(js);
  h->moves = readMoves(mvj, mv);
  h->motion = und<Ref<MotionDB>>();
  Ref<MotionDB> D = MotionDB::make(moj, mo);
  if (tr(D->ok)) { h->motion = D; }
  return h;
}
inline Num s01(Num v) {
  v = max_(0., min_(1., v));
  return v * v * (3. - 2. * v);
}
inline Str vary(Str name, Num i, Ref<MmWish2> s, Ref<MmWish> S, Bool own) {
  if (!tr(VARY[name])) {
    S->vb = sE;
    return name;
  }
  if ((S->vb != name) || (s->at < S->va - .02)) {
    Arr<Str> L = VARY[name](s, S, own);
    S->vc = (isU(S->vc) ? i : S->vc + 1.);
    S->vn = L[fmod(S->vc, L.len())];
    S->vb = name;
  }
  S->va = s->at;
  return S->vn;
}
inline void feel(Ref<Ent> p, Num v, Num s) {
  if (tr(p)) {
    p->emo = ({
      auto _o2 = mk<Emo>();
      _o2->v = v;
      _o2->t = time + s;
      _o2;
    });
  }
}
}  // namespace g
