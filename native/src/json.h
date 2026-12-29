/* JSON: قراءة وكتابة، وتحويل مباشر إلى سجلات اللعبة. منه الإعدادات والحفظ والأوصاف */
#pragma once
#include "js.h"
struct J; struct JP;
struct J { enum K : uint8_t { Null, Bool_, Num_, Str_, Arr_, Obj_ } k = Null; bool b = false; Num n = 0; std::string s; std::vector<J> a; std::vector<JP> o;
  bool ok = true; inline const J* get(const char* q) const; J(); J(const J&); J(J&&) noexcept; J& operator=(const J&); J& operator=(J&&) noexcept; ~J(); };
struct JP { std::string first; J second; }; inline const J* J::get(const char* q) const { for (auto& e : o) if (e.first == q) return &e.second; return nullptr; }
J parseJ(const char* p, size_t n); std::string strJ(const std::string& s); void numJ(std::string& o, Num v);
template <class S> void readJ(Ref<S>& r, const J& j); template <class T> void readJ(Arr<T>& r, const J& j); template <class V> void readJ(DictK<Str, V>& r, const J& j); template <class V> void readJ(DictK<Num, V>& r, const J& j); template <class... A> void readJ(Tup<A...>& r, const J& j); template <class T> void readJ(SetK<T>&, const J&) {} template <class K, class V> void readJ(MapK<K, V>&, const J&) {}
inline void readJ(Num& v, const J& j) { v = j.k == J::Num_ ? j.n : j.k == J::Bool_ ? (Num)j.b : NaN_; } inline void readJ(Bool& v, const J& j) { v = j.k == J::Bool_ ? Bool(j.b) : j.k == J::Num_ ? Bool(j.n != 0) : und<Bool>(); } inline void readJ(Str& v, const J& j) { v = j.k == J::Str_ ? Str(j.s) : j.k == J::Num_ ? toS(j.n) : und<Str>(); }
inline void readJ(float& v, const J& j) { v = (float)j.n; } inline void readJ(int16_t& v, const J& j) { v = (int16_t)j.n; } inline void readJ(int32_t& v, const J& j) { v = (int32_t)j.n; } inline void readJ(uint8_t& v, const J& j) { v = (uint8_t)j.n; }
/* السجل الموجود يُحدَّث: الحقول الغائبة من الملف تبقى كما هي */
struct ReadF_ { const J* j; template <class T> void operator()(const char* k, T& v) { if (const J* q = j->get(k)) readJ(v, *q); } };
template <class S> void readJ(Ref<S>& r, const J& j) { if (j.k != J::Obj_) { r = und<Ref<S>>(); return; } if (!r.p) r = mk<S>(); r->jf(ReadF_{&j}); }
template <class T> void readJ(Arr<T>& r, const J& j) { if (j.k != J::Arr_) { r = und<Arr<T>>(); return; } std::vector<T> v(j.a.size(), und<T>()); for (size_t i = 0; i < v.size(); i++) readJ(v[i], j.a[i]); r = Arr<T>(std::move(v)); }
template <class V> void readJ(DictK<Str, V>& r, const J& j) { if (j.k != J::Obj_) { r = und<DictK<Str, V>>(); return; } if (!r) r = DictK<Str, V>::make(); for (auto& e : j.o) { V v = und<V>(); if (r.has(Str(e.first))) v = r[Str(e.first)]; readJ(v, e.second); r.w(Str(e.first)) = v; } }
template <class V> void readJ(DictK<Num, V>& r, const J& j) { if (j.k != J::Obj_) { r = und<DictK<Num, V>>(); return; } if (!r) r = DictK<Num, V>::make(); for (auto& e : j.o) { V v = und<V>(); readJ(v, e.second); r.w(atof(e.first.c_str())) = v; } }
template <class T> T fromJ(Str s) { T v = und<T>(); J j = parseJ(s.c(), s.s().size()); if (j.ok) readJ(v, j); return v; }
template <class T> bool mergeJ(T& v, const std::string& s) { J j = parseJ(s.c_str(), s.size()); if (!j.ok) return false; readJ(v, j); return true; }
/* الكتابة */
inline void outJ(std::string& o, Num v) { numJ(o, v); } inline void outJ(std::string& o, Bool v) { o += isU(v) ? "null" : tr(v) ? "true" : "false"; } inline void outJ(std::string& o, Str v) { o += isU(v) ? std::string("null") : strJ(v.s()); } inline void outJ(std::string& o, float v) { numJ(o, v); } inline void outJ(std::string& o, int16_t v) { numJ(o, v); } inline void outJ(std::string& o, int32_t v) { numJ(o, v); } inline void outJ(std::string& o, uint8_t v) { numJ(o, v); }
template <class S> void outJ(std::string& o, const Ref<S>& r); template <class T> void outJ(std::string& o, const Arr<T>& r); template <class K, class V> void outJ(std::string& o, const DictK<K, V>& r); template <class T> void outJ(std::string& o, const SetK<T>&) { o += "null"; } template <class K, class V> void outJ(std::string& o, const MapK<K, V>&) { o += "null"; }
struct OutF_ { std::string* o; bool first = true; template <class T> void operator()(const char* k, T& v) { if (isU(v)) return; *o += first ? "\"" : ",\""; first = false; *o += k; *o += "\":"; outJ(*o, v); } };
template <class S> void outJ(std::string& o, const Ref<S>& r) { if (!r.p) { o += "null"; return; } o += "{"; bool first = true; r->jf([&](const char* k, auto& v) { if (isU(v)) return; o += first ? "\"" : ",\""; first = false; o += k; o += "\":"; outJ(o, v); }); o += "}"; }
template <class T> void outJ(std::string& o, const Arr<T>& r) { if (isU(r)) { o += "null"; return; } o += "["; bool f = true; for (auto x : r.v()) { if (!f) o += ","; f = false; outJ(o, T(x)); } o += "]"; }
template <class K, class V> void outJ(std::string& o, const DictK<K, V>& r) { if (!r) { o += "null"; return; } o += "{"; bool f = true; for (auto& e : r.r->v) { if (isU(e.second)) continue; if (!f) o += ","; f = false; o += strJ(toS(e.first).s()); o += ":"; outJ(o, e.second); } o += "}"; }
template <class T> Str toJ(const T& v) { std::string o; outJ(o, v); return Str(o); }
