/* مكتبة صغيرة يعتمد عليها الكود المترجم: أعداد ونصوص ومصفوفات وقواميس بسلوك JavaScript نفسه.
   الغياب (undefined) في العدد NaN، وفي غيره مؤشر فارغ. الأجسام بعدّاد مراجع، والمحرك في خيط واحد. */
#pragma once
#include <cmath>
#include <cstdint>
#include <cstring>
#include <functional>
#include <initializer_list>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>
#include <algorithm>
typedef double Num;
static const Num NaN_ = __builtin_nan("");
template <class T> struct Und { static T v() { return T(); } };
template <> struct Und<Num> { static Num v() { return NaN_; } };
template <> struct Und<float> { static float v() { return __builtin_nanf(""); } };
template <class T> inline T und() { return Und<T>::v(); }
/* منطقي بثلاث حالات: لا، نعم، غائب */
struct Bool { int8_t v = 2; Bool() {} Bool(bool b) : v(b) {} Bool(Num d) : v(d != 0 && d == d) {} Bool(int d) : v(d != 0) {} operator bool() const { return v == 1; } }; inline bool operator==(Bool a, bool b) { return a.v == (int8_t)b; } inline bool operator!=(Bool a, bool b) { return a.v != (int8_t)b; } inline bool operator==(bool b, Bool a) { return a.v == (int8_t)b; } inline bool operator!=(bool b, Bool a) { return a.v != (int8_t)b; } inline bool operator==(Bool a, Bool b) { return a.v == b.v; } inline bool operator!=(Bool a, Bool b) { return a.v != b.v; }
/* ---------- نصوص: كل نص نسخة واحدة في الذاكرة، والمقارنة بالمؤشر ---------- */
struct StrO { std::string s; bool ascii; };
const StrO* strIntern(const char* p, size_t n);
struct Str {
  const StrO* p = nullptr; Str() {} Str(const char* c) : p(strIntern(c, strlen(c))) {} Str(const std::string& s) : p(strIntern(s.data(), s.size())) {} explicit Str(const StrO* q) : p(q) {}
  bool operator==(const Str& o) const { return p == o.p; } bool operator!=(const Str& o) const { return p != o.p; } const std::string& s() const { static const std::string e; return p ? p->s : e; } const char* c() const { return s().c_str(); }
  Num len() const; Num code(Num i) const; Str slice(Num a, Num b = NaN_) const; Str chr(Num i) const { return i == i ? slice(i, i + 1) : Str(); } bool starts(Str o) const { return s().compare(0, o.s().size(), o.s()) == 0; } bool ends(Str o) const { const auto &a = s(), &b = o.s(); return a.size() >= b.size() && !a.compare(a.size() - b.size(), b.size(), b); } bool includes(Str o) const { return s().find(o.s()) != std::string::npos; } Num indexOf(Str o) const { auto k = s().find(o.s()); return k == std::string::npos ? -1 : (Num)k; }
  Str trim() const; Str replace(Str a, Str b) const; Str padStart(Num n, Str f) const; Str upper() const;
};
Str numStr(Num d); Str fixedStr(Num d, Num n); Num strNum(Str s); Num parseInt_(Str s, Num base = 10); inline Num parseInt_(Num d, Num = 10) { return trunc(d); } Str radixStr(Num d, Num base);
inline Str toS(Str s) { return s.p ? s : Str("undefined"); } inline Str toS(Num d) { return numStr(d); } inline Str toS(Bool b) { return Str(b ? "true" : "false"); } inline Str toS(bool b) { return Str(b ? "true" : "false"); } inline Str toS(int d) { return numStr(d); } inline Str toS(float d) { return numStr(d); }
inline Num toN(Num d) { return d; } inline Num toN(Str s) { return strNum(s); } inline Num toN(Bool b) { return b.v == 2 ? NaN_ : (Num)b.v; } inline Num toN(bool b) { return b; }
template <class... T> Str cat(const T&... a) { std::string r; ((r += toS(a).s()), ...); return Str(r); }
/* ---------- مراجع ---------- */
struct Obj { int refs_ = 0; };
template <class T> struct Ref {
  T* p = nullptr; Ref() {} Ref(std::nullptr_t) {} Ref(T* q) : p(q) { if (p) p->refs_++; } Ref(const Ref& o) : p(o.p) { if (p) p->refs_++; } Ref(Ref&& o) noexcept : p(o.p) { o.p = nullptr; } ~Ref() { drop(p); }
  static void drop(T* q) { if (q && --q->refs_ == 0) delete q; }
  Ref& operator=(const Ref& o) { T* q = p; p = o.p; if (p) p->refs_++; drop(q); return *this; } Ref& operator=(Ref&& o) noexcept { if (this != &o) { T* q = p; p = o.p; o.p = nullptr; drop(q); } return *this; }
  T* operator->() const { return p; } T& operator*() const { return *p; } explicit operator bool() const { return p; } bool operator==(const Ref& o) const { return p == o.p; } bool operator!=(const Ref& o) const { return p != o.p; }
};
/* دالة محفوظة: النسخ تشترك في الحالة نفسها كما في JavaScript */
template <class S> struct Fun; template <class R, class... A> struct Fun<R(A...)> { struct O : Obj { std::function<R(A...)> f; }; Ref<O> r; Fun() {} Fun(std::nullptr_t) {} template <class F, class = std::enable_if_t<!std::is_same_v<std::decay_t<F>, Fun> && std::is_invocable_v<std::decay_t<F>&, A...>>> Fun(F&& f) : r(new O()) { r->f = std::forward<F>(f); } R operator()(A... a) const { return r->f(std::forward<A>(a)...); } explicit operator bool() const { return r.p; } bool operator==(const Fun& o) const { return r == o.r; } bool operator!=(const Fun& o) const { return r != o.r; } };
template <class T> inline Ref<T> mk() { return Ref<T>(new T()); }
template <class... T> struct TupO; template <class A, class B> struct TupO<A, B> : Obj { A _0 = und<A>(); B _1 = und<B>(); }; template <class A, class B, class C> struct TupO<A, B, C> : Obj { A _0 = und<A>(); B _1 = und<B>(); C _2 = und<C>(); }; template <class A, class B, class C, class D> struct TupO<A, B, C, D> : Obj { A _0 = und<A>(); B _1 = und<B>(); C _2 = und<C>(); D _3 = und<D>(); };
template <class A, class B, class C, class D, class E> struct TupO<A, B, C, D, E> : Obj { A _0 = und<A>(); B _1 = und<B>(); C _2 = und<C>(); D _3 = und<D>(); E _4 = und<E>(); }; template <class A, class B, class C, class D, class E, class F> struct TupO<A, B, C, D, E, F> : Obj { A _0 = und<A>(); B _1 = und<B>(); C _2 = und<C>(); D _3 = und<D>(); E _4 = und<E>(); F _5 = und<F>(); };
template <class... T> using Tup = Ref<TupO<T...>>;
/* ---------- هل القيمة صادقة؟ هل هي غائبة؟ ---------- */
inline bool tr(Num d) { return d != 0 && d == d; } inline bool tr(bool b) { return b; } inline bool tr(Bool b) { return b.v == 1; } inline bool tr(Str s) { return s.p && !s.p->s.empty(); } inline bool tr(int d) { return d; } inline bool tr(float d) { return d != 0 && d == d; } template <class T> inline bool tr(const Ref<T>& r) { return r.p; } template <class T> inline bool tr(const Fun<T>& f) { return (bool)f; }
inline bool isU(Num d) { return d != d; } inline bool isU(bool) { return false; } inline bool isU(Bool b) { return b.v == 2; } inline bool isU(Str s) { return !s.p; } inline bool isU(float d) { return d != d; } inline bool isU(int) { return false; } template <class T> inline bool isU(const Ref<T>& r) { return !r.p; } template <class T> inline bool isU(const Fun<T>& f) { return !f; }
/* ---------- نداء دالة بعدد المعاملات الذي تقبله ---------- */
template <class F, class A, class B, class C> inline decltype(auto) cb3(F& f, A&& a, B&& b, C&& c) { if constexpr (std::is_invocable_v<F&, A, B, C>) return f(a, b, c); else if constexpr (std::is_invocable_v<F&, A, B>) return f(a, b); else if constexpr (std::is_invocable_v<F&, A>) return f(a); else return f(); }
template <class E> struct Pair_;
/* ---------- مصفوفة ---------- */
template <class T> struct ArrO : Obj { std::vector<T> v; };
template <class T> struct Arr {
  Ref<ArrO<T>> r; Arr() {} Arr(std::nullptr_t) {} Arr(const std::initializer_list<T>& l) : r(new ArrO<T>()) { r->v = l; } explicit Arr(std::vector<T>&& w) : r(new ArrO<T>()) { r->v = std::move(w); }
  std::vector<T>& v() const { return r->v; } bool operator==(const Arr& o) const { return r == o.r; } bool operator!=(const Arr& o) const { return r != o.r; } explicit operator bool() const { return r.p; }
  Num len() const { return (Num)r->v.size(); } size_t n() const { return r->v.size(); } void setLen(Num k) const { r->v.resize((size_t)k, und<T>()); }
  T operator[](Num i) const { if (!(i >= 0 && i < (Num)r->v.size())) return und<T>(); size_t k = (size_t)i; return (Num)k == i ? r->v[k] : und<T>(); } T operator[](int i) const { return (size_t)(unsigned)i < r->v.size() ? r->v[(size_t)i] : und<T>(); }
  T& w(Num i) const { if (!(i >= 0 && i < 1e8)) { static T none; none = und<T>(); return none; } /* كما في JS: لا يلمس العناصر */ size_t k = (size_t)i; if (k >= r->v.size()) r->v.resize(k + 1, und<T>()); return r->v[k]; }
  T at(Num i) const { return (*this)[i < 0 ? i + len() : i]; } Num push(const T& x) const { r->v.push_back(x); return len(); } Num pushA(const Arr& b) const { for (size_t i = 0, m = b.n(); i < m; i++) r->v.push_back(T(b.v()[i])); return len(); } Num unshift(const T& x) const { r->v.insert(r->v.begin(), x); return len(); }
  T pop() const { if (r->v.empty()) return und<T>(); T x = r->v.back(); r->v.pop_back(); return x; } T shift() const { if (r->v.empty()) return und<T>(); T x = r->v.front(); r->v.erase(r->v.begin()); return x; }
  Arr slice(Num a = 0, Num b = NaN_) const { Num m = len(); if (b != b) b = m; if (a < 0) a = std::max(0., m + a); if (b < 0) b = std::max(0., m + b); a = std::min(a, m); b = std::min(b, m); std::vector<T> o; if (b > a) o.assign(r->v.begin() + (size_t)a, r->v.begin() + (size_t)b); return Arr(std::move(o)); }
  Arr splice(Num a, Num c = 1e9, const std::vector<T>& ins = {}) const { Num m = len(); if (a < 0) a = std::max(0., m + a); a = std::min(a, m); c = std::max(0., std::min(c, m - a)); auto it = r->v.begin() + (size_t)a; std::vector<T> o(it, it + (size_t)c); r->v.erase(it, it + (size_t)c); r->v.insert(r->v.begin() + (size_t)a, ins.begin(), ins.end()); return Arr(std::move(o)); }
  Num indexOf(const T& x) const { for (size_t i = 0; i < n(); i++) if (r->v[i] == x) return (Num)i; return -1; } bool includes(const T& x) const { return indexOf(x) >= 0; }
  template <class F> Arr filter(F f) const { std::vector<T> o; for (size_t i = 0; i < n(); i++) { T x = r->v[i]; if (tr(cb3(f, x, (Num)i, *this))) o.push_back(x); } return Arr(std::move(o)); } Arr filterT() const { std::vector<T> o; for (size_t i = 0; i < n(); i++) if (tr(r->v[i])) o.push_back(r->v[i]); return Arr(std::move(o)); }
  template <class R, class F> Arr<R> map(F f) const { std::vector<R> o; o.reserve(n()); for (size_t i = 0; i < n(); i++) { T x = r->v[i]; o.push_back(R(cb3(f, x, (Num)i, *this))); } return Arr<R>(std::move(o)); }
  template <class F> void each(F f) const { for (size_t i = 0; i < n(); i++) { T x = r->v[i]; cb3(f, x, (Num)i, *this); } }
  template <class F> T find(F f) const { for (size_t i = 0; i < n(); i++) { T x = r->v[i]; if (tr(cb3(f, x, (Num)i, *this))) return x; } return und<T>(); } template <class F> T findLast(F f) const { for (size_t i = n(); i-- > 0;) { T x = r->v[i]; if (tr(cb3(f, x, (Num)i, *this))) return x; } return und<T>(); }
  template <class F> Num findIndex(F f) const { for (size_t i = 0; i < n(); i++) { T x = r->v[i]; if (tr(cb3(f, x, (Num)i, *this))) return (Num)i; } return -1; } template <class F> bool some(F f) const { return findIndex(f) >= 0; } template <class F> bool every(F f) const { for (size_t i = 0; i < n(); i++) { T x = r->v[i]; if (!tr(cb3(f, x, (Num)i, *this))) return false; } return true; } bool everyT() const { for (auto& x : r->v) if (!tr(x)) return false; return true; } bool someT() const { for (auto& x : r->v) if (tr(x)) return true; return false; }
  template <class R, class F> R reduce(F f, R a) const { for (size_t i = 0; i < n(); i++) { T x = r->v[i]; if constexpr (std::is_invocable_v<F&, R, T, Num>) a = R(f(a, x, (Num)i)); else a = R(f(a, x)); } return a; } template <class F> T reduce1(F f) const { T a = (*this)[0]; for (size_t i = 1; i < n(); i++) a = T(f(a, T(r->v[i]))); return a; }
  /* فرز مستقر: إدراج ثنائي للقصير كما في V8، ودمج للطويل */
  template <class F> const Arr& sort(F f) const { auto& a = r->v; size_t m = a.size(); if (m <= 32) for (size_t s = 1; s < m; s++) { T p = a[s]; size_t l = 0, h = s; while (l < h) { size_t k = (l + h) / 2; if (f(p, T(a[k])) < 0) h = k; else l = k + 1; } for (size_t q = s; q > l; q--) a[q] = std::move(a[q - 1]); a[l] = p; } else std::stable_sort(a.begin(), a.end(), [&](const T& x, const T& y) { return f(x, y) < 0; }); return *this; }
  const Arr& fill(const T& x, Num a = 0, Num b = NaN_) const { if (b != b) b = len(); for (size_t i = (size_t)a; i < (size_t)b && i < n(); i++) r->v[i] = x; return *this; } const Arr& reverse() const { std::reverse(r->v.begin(), r->v.end()); return *this; }
  Arr copy() const { return Arr(std::vector<T>(r->v)); } Arr cat(const Arr& b) const { Arr o = copy(); o.pushA(b); return o; } Arr catE(const T& b) const { Arr o = copy(); o.push(b); return o; } void set(const Arr& b, Num at = 0) const { for (size_t i = 0; i < b.n(); i++) r->v[(size_t)at + i] = b.v()[i]; } template <class Q> void set(const Arr<Q>& b, Num at = 0) const { for (size_t i = 0; i < b.n(); i++) r->v[(size_t)at + i] = (T)b.v()[i]; }
  Str join(Str s = Str(",")) const { std::string o; for (size_t i = 0; i < n(); i++) { if (i) o += s.s(); if (!isU(r->v[i])) o += toS(T(r->v[i])).s(); } return Str(o); } template <class R> Arr<R> flat() const { std::vector<R> o; for (auto& x : r->v) for (auto& y : x.r->v) o.push_back(y); return Arr<R>(std::move(o)); } template <class R> Arr<R> entries() const { std::vector<R> o; for (size_t i = 0; i < n(); i++) o.push_back(Pair_<R>::of((Num)i, r->v[i])); return Arr<R>(std::move(o)); }
};
template <class T> inline bool tr(const Arr<T>& a) { return a.r.p; } template <class T> inline bool isU(const Arr<T>& a) { return !a.r.p; }
template <class T> inline Arr<T> arrN(Num n, T x = und<T>()) { return Arr<T>(std::vector<T>((size_t)n, x)); }
template <class T, class F> inline Arr<T> gen(Num n, F f) { std::vector<T> o; for (Num i = 0; i < n; i++) { if constexpr (std::is_invocable_v<F&, Num, Num>) o.push_back(T(f(NaN_, i))); else if constexpr (std::is_invocable_v<F&, Num>) o.push_back(T(f(NaN_))); else o.push_back(T(f())); } return Arr<T>(std::move(o)); }
Arr<Str> strSplit(Str s, Str sep); Arr<Str> strChars(Str s);
/* زوج [مفتاح، قيمة] حسب نوع العنصر: مصفوفة متجانسة أو صف */
template <class E> struct Pair_; template <class T> struct Pair_<Arr<T>> { template <class A, class B> static Arr<T> of(const A& a, const B& b) { return Arr<T>({T(a), T(b)}); } }; template <class A, class B> struct Pair_<Tup<A, B>> { static Tup<A, B> of(const A& a, const B& b) { auto t = ::mk<TupO<A, B>>(); t->_0 = a; t->_1 = b; return t; } };
/* ---------- قاموس مرتب بترتيب الإضافة، والمفاتيح الرقمية أولاً وتصاعدياً ---------- */
inline bool keyLess(Num a, Num b) { return a < b; } int keyInt(Str s); inline int keyInt(Num d) { return (int)d; }
template <class K, class V> struct DictO : Obj { std::vector<std::pair<K, V>> v; };
template <class K, class V> struct DictK {
  Ref<DictO<K, V>> r; DictK() {} DictK(std::nullptr_t) {} explicit operator bool() const { return r.p; } bool operator==(const DictK& o) const { return r == o.r; } bool operator!=(const DictK& o) const { return r != o.r; } static DictK make() { DictK d; d.r = ::mk<DictO<K, V>>(); return d; }
  int ix(const K& k) const { auto& v = r->v; for (size_t i = 0; i < v.size(); i++) if (v[i].first == k) return (int)i; return -1; } bool has(const K& k) const { return ix(k) >= 0; } V operator[](const K& k) const { int i = ix(k); return i < 0 ? und<V>() : r->v[(size_t)i].second; }
  V& w(const K& k) const { int i = ix(k); if (i >= 0) return r->v[(size_t)i].second; auto& v = r->v; int q = keyInt(k); size_t p = v.size(); if (q >= 0) { p = 0; while (p < v.size()) { int z = keyInt(v[p].first); if (z < 0 || z > q) break; p++; } } return v.insert(v.begin() + (long)p, {k, und<V>()})->second; } const DictK& put(const K& k, const V& x) const { w(k) = x; return *this; }
  bool del(const K& k) const { int i = ix(k); if (i >= 0) r->v.erase(r->v.begin() + i); return true; } Num size() const { return (Num)r->v.size(); } void clear() const { r->v.clear(); }
  Arr<K> keys() const { std::vector<K> o; for (auto& e : r->v) o.push_back(e.first); return Arr<K>(std::move(o)); } Arr<V> values() const { std::vector<V> o; for (auto& e : r->v) o.push_back(e.second); return Arr<V>(std::move(o)); } template <class E> Arr<E> entries() const { std::vector<E> o; for (auto& e : r->v) o.push_back(Pair_<E>::of(e.first, e.second)); return Arr<E>(std::move(o)); }
  DictK copy() const { DictK d = make(); d.r->v = r->v; return d; } const DictK& merge(const DictK& o) const { if (o.r.p) for (auto& e : o.r->v) w(e.first) = e.second; return *this; }
};
template <class V> using Dict = DictK<Str, V>; template <class V> using NDict = DictK<Num, V>;
template <class K, class V> inline bool tr(const DictK<K, V>& a) { return a.r.p; } template <class K, class V> inline bool isU(const DictK<K, V>& a) { return !a.r.p; }
/* Map: كالقاموس بترتيب الإضافة فقط */
template <class K, class V> struct MapK { Ref<DictO<K, V>> r; MapK() {} static MapK make() { MapK d; d.r = ::mk<DictO<K, V>>(); return d; } explicit operator bool() const { return r.p; } int ix(const K& k) const { auto& v = r->v; for (size_t i = 0; i < v.size(); i++) if (v[i].first == k) return (int)i; return -1; } bool has(const K& k) const { return ix(k) >= 0; } V get(const K& k) const { int i = ix(k); return i < 0 ? und<V>() : r->v[(size_t)i].second; } const MapK& set(const K& k, const V& x) const { int i = ix(k); if (i >= 0) r->v[(size_t)i].second = x; else r->v.push_back({k, x}); return *this; } bool del(const K& k) const { int i = ix(k); if (i < 0) return false; r->v.erase(r->v.begin() + i); return true; } Num size() const { return (Num)r->v.size(); } void clear() const { r->v.clear(); } Arr<V> values() const { std::vector<V> o; for (auto& e : r->v) o.push_back(e.second); return Arr<V>(std::move(o)); } Arr<K> keys() const { std::vector<K> o; for (auto& e : r->v) o.push_back(e.first); return Arr<K>(std::move(o)); } };
template <class K, class V> inline bool tr(const MapK<K, V>& a) { return a.r.p; } template <class K, class V> inline bool isU(const MapK<K, V>& a) { return !a.r.p; }
template <class T> struct SetK { Ref<ArrO<T>> r; SetK() {} static SetK make() { SetK s; s.r = ::mk<ArrO<T>>(); return s; } static SetK of(const Arr<T>& a) { SetK s = make(); for (size_t i = 0; i < a.n(); i++) s.add(a.v()[i]); return s; } explicit operator bool() const { return r.p; } bool has(const T& x) const { for (auto& y : r->v) if (y == x) return true; return false; } const SetK& add(const T& x) const { if (!has(x)) r->v.push_back(x); return *this; } bool del(const T& x) const { for (size_t i = 0; i < r->v.size(); i++) if (r->v[i] == x) { r->v.erase(r->v.begin() + (long)i); return true; } return false; } void clear() const { r->v.clear(); } Num size() const { return (Num)r->v.size(); } Arr<T> arr() const { return Arr<T>(std::vector<T>(r->v)); } };
template <class T> inline bool tr(const SetK<T>& a) { return a.r.p; } template <class T> inline bool isU(const SetK<T>& a) { return !a.r.p; }
/* ---------- حساب ---------- */
inline int32_t i32(Num d) { if (d >= -2147483648. && d <= 2147483647.) return (int32_t)d; if (d != d || std::isinf(d)) return 0; Num m = fmod(trunc(d), 4294967296.); if (m < 0) m += 4294967296.; return (int32_t)(uint32_t)m; } inline uint32_t u32(Num d) { return (uint32_t)i32(d); }
inline Num imul(Num a, Num b) { return (Num)(int32_t)(u32(a) * u32(b)); }
extern Num (*rand_)(); /* Math.random */
inline Num rint_(Num d) { return floor(d + .5); } inline Num sign_(Num d) { return d > 0 ? 1 : d < 0 ? -1 : d; }
inline Num max_(Num a, Num b) { return a != a || b != b ? NaN_ : a > b ? a : b; } inline Num min_(Num a, Num b) { return a != a || b != b ? NaN_ : a < b ? a : b; } template <class... T> inline Num max_(Num a, Num b, T... c) { return max_(max_(a, b), c...); } template <class... T> inline Num min_(Num a, Num b, T... c) { return min_(min_(a, b), c...); } inline Num max_(Num a) { return a; } inline Num min_(Num a) { return a; }
inline Num maxA(const Arr<Num>& a) { Num m = -INFINITY; for (Num x : a.v()) m = max_(m, x); return m; } inline Num minA(const Arr<Num>& a) { Num m = INFINITY; for (Num x : a.v()) m = min_(m, x); return m; }
#ifdef SAFE_MATH /* للمقارنة رقماً برقم مع نسخة JavaScript: الدوال نفسها على الجهتين */
Num t_sin(Num), t_cos(Num), t_tan(Num), t_atan(Num), t_atan2(Num, Num), t_exp(Num), t_log(Num), t_pow(Num, Num), t_asin(Num), t_acos(Num);
#define M_FN(n) t_##n
#else
#define M_FN(n) std::n
#endif
inline Num sin_(Num a) { return M_FN(sin)(a); } inline Num cos_(Num a) { return M_FN(cos)(a); } inline Num tan_(Num a) { return M_FN(tan)(a); } inline Num atan_(Num a) { return M_FN(atan)(a); } inline Num atan2_(Num a, Num b) { return M_FN(atan2)(a, b); } inline Num exp_(Num a) { return M_FN(exp)(a); } inline Num log_(Num a) { return M_FN(log)(a); } inline Num pow_(Num a, Num b) { return M_FN(pow)(a, b); } inline Num asin_(Num a) { return M_FN(asin)(a); } inline Num acos_(Num a) { return M_FN(acos)(a); }
inline Num hypA_(const Num* a, int n) { Num s = 0; for (int i = 0; i < n; i++) s += a[i] * a[i]; return sqrt(s); } template <class... T> inline Num hypot_(T... a) { const Num v[] = {(Num)a...}; return hypA_(v, (int)sizeof...(a)); } inline Num hypotA(const Arr<Num>& a) { return hypA_(a.v().data(), (int)a.n()); }
