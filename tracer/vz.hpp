// Runtime that records a dry run. The instrumenter (src/lib/tracer/instrument.ts)
// adds calls to these helpers to a copy of a program; your own files never change.
// Every event is one JSON line in the file named by VZ_TRACE.
#pragma once
#include <bits/stdc++.h>
#ifdef _WIN32
#include <io.h>
#include <fcntl.h>
#else
#include <unistd.h>
#endif

namespace __vz {
using std::size_t;
using std::string;

// ---------- live heap blocks (so pointers are only followed when safe) ----------
inline bool busy = false;   // true while the tracer itself allocates
inline bool on = false;     // recording
inline bool alive = false;  // tracer still usable (false after exit begins)

template <class T> struct Mal {  // allocator that bypasses operator new
  using value_type = T;
  Mal() = default;
  template <class U> Mal(const Mal<U>&) {}
  T* allocate(size_t n) { return (T*)std::malloc(n * sizeof(T)); }
  void deallocate(T* p, size_t) { std::free(p); }
  template <class U> bool operator==(const Mal<U>&) const { return true; }
  template <class U> bool operator!=(const Mal<U>&) const { return false; }
};
struct Blk { size_t size; int id; };
using Live = std::map<uintptr_t, Blk, std::less<uintptr_t>, Mal<std::pair<const uintptr_t, Blk>>>;
inline Live& live() { static Live* m = new (std::malloc(sizeof(Live))) Live(); return *m; }
inline int nextObj = 1;
struct Busy { bool old; Busy() : old(busy) { busy = true; } ~Busy() { busy = old; } };

inline void* take(size_t n) {
  void* p = std::calloc(1, n ? n : 1);
  if (!p) throw std::bad_alloc();
  if (on && !busy) live()[(uintptr_t)p] = Blk{n, 0};
  return p;
}
inline void give(void* p) {
  if (!p) return;
  if (on && !busy) live().erase((uintptr_t)p);
  std::free(p);
}
}  // namespace __vz

void* operator new(std::size_t n) { return __vz::take(n); }
void* operator new[](std::size_t n) { return __vz::take(n); }
void operator delete(void* p) noexcept { __vz::give(p); }
void operator delete[](void* p) noexcept { __vz::give(p); }
void operator delete(void* p, std::size_t) noexcept { __vz::give(p); }
void operator delete[](void* p, std::size_t) noexcept { __vz::give(p); }

namespace __vz {
constexpr int MAX_SEQ = 64, MAX_ROW = 20, MAX_COL = 28, MAX_STR = 160, MAX_DEPTH = 5, MAX_OBJ = 90;
inline int maxEvents = 1500, events = 0, lastLine = 0;
inline FILE* out = nullptr;
inline string focus;
inline int focusDepth = 0;

// ---------- JSON helpers ----------
inline void jstr(string& o, const char* s, size_t n) {
  o += '"';
  for (size_t i = 0; i < n; i++) {
    unsigned char c = s[i];
    if (c == '"' || c == '\\') { o += '\\'; o += c; }
    else if (c < 32 || c == 127) { char b[8]; std::snprintf(b, 8, "\\u%04x", c); o += b; }
    else o += c;
  }
  o += '"';
}
inline void jstr(string& o, const string& s) { jstr(o, s.data(), s.size()); }

// objects waiting to be written in this event
using ObjFn = void (*)(string&, const void*, int);
struct Pend { const void* p; ObjFn f; int id; };
inline std::vector<Pend>& queue_() { static auto* q = new std::vector<Pend>(); return *q; }
inline std::unordered_map<int, string>& objLast() { static auto* q = new std::unordered_map<int, string>(); return *q; }
inline std::set<int>& queued() { static auto* q = new std::set<int>(); return *q; }

// ---------- type detection ----------
template <class T> using Bare = std::remove_cv_t<std::remove_reference_t<T>>;
struct Probe { template <class T> void operator()(const char*, T&) {} };
template <class T, class = void> struct HasVisit : std::false_type {};
template <class T> struct HasVisit<T, std::void_t<decltype(&T::template __vz_visit<const T, Probe>)>> : std::true_type {};
template <class T, class = void> struct IsRange : std::false_type {};
template <class T> struct IsRange<T, std::void_t<decltype(std::begin(std::declval<const T&>())), decltype(std::end(std::declval<const T&>())), decltype(std::declval<const T&>().size())>> : std::true_type {};
template <class T, class = void> struct IsMap : std::false_type {};
template <class T> struct IsMap<T, std::void_t<typename T::mapped_type>> : std::true_type {};
template <class T, class = void> struct IsSet : std::false_type {};
template <class T> struct IsSet<T, std::void_t<typename T::key_type>> : std::true_type {};
template <class T> struct IsAdapter : std::false_type {};
template <class T, class C> struct IsAdapter<std::stack<T, C>> : std::true_type { static constexpr const char* n = "stack"; };
template <class T, class C> struct IsAdapter<std::queue<T, C>> : std::true_type { static constexpr const char* n = "queue"; };
template <class T, class C, class K> struct IsAdapter<std::priority_queue<T, C, K>> : std::true_type { static constexpr const char* n = "pq"; };
template <class A> struct Open : A { static const typename A::container_type& get(const A& a) { return a.*(&Open::c); } };
template <class T> struct IsDeque : std::false_type {};
template <class T, class A> struct IsDeque<std::deque<T, A>> : std::true_type {};
template <class T> struct IsList : std::false_type {};
template <class T, class A> struct IsList<std::list<T, A>> : std::true_type {};
template <class T> struct IsTuple : std::false_type {};
template <class... T> struct IsTuple<std::tuple<T...>> : std::true_type {};
template <class T> struct IsPair : std::false_type {};
template <class A, class B> struct IsPair<std::pair<A, B>> : std::true_type {};
template <class T> struct IsBits : std::false_type {};
template <size_t N> struct IsBits<std::bitset<N>> : std::true_type {};
template <class T> struct IsSmart : std::false_type {};
template <class T> struct IsSmart<std::shared_ptr<T>> : std::true_type {};
template <class T, class D> struct IsSmart<std::unique_ptr<T, D>> : std::true_type {};
template <class T> struct IsOpt : std::false_type {};
template <class T> struct IsOpt<std::optional<T>> : std::true_type {};
template <class T> constexpr bool IsStr = std::is_same_v<T, std::string> || std::is_same_v<T, std::string_view>;

template <class T> constexpr bool known() {
  using B = Bare<T>;
  if constexpr (std::is_array_v<B>) return known<std::remove_all_extents_t<B>>();
  else if constexpr (std::is_pointer_v<B>) return !std::is_function_v<std::remove_pointer_t<B>>;
  else return std::is_arithmetic_v<B> || std::is_enum_v<B> || IsStr<B> || IsRange<B>::value || IsAdapter<B>::value || IsPair<B>::value ||
              IsTuple<B>::value || IsBits<B>::value || IsSmart<B>::value || IsOpt<B>::value || HasVisit<B>::value;
}

template <class T> void put(string& o, const T& v, int d);

template <class T> void putNum(string& o, T v) {
  if constexpr (std::is_same_v<T, bool>) o += v ? "true" : "false";
  else if constexpr (std::is_same_v<T, char>) { o += "{\"c\":"; jstr(o, &v, 1); o += '}'; }
  else if constexpr (std::is_floating_point_v<T>) {
    char b[48];
    if (std::isnan(v)) o += "{\"n\":\"nan\"}";
    else if (std::isinf(v)) o += v > 0 ? "{\"n\":\"inf\"}" : "{\"n\":\"-inf\"}";
    else { std::snprintf(b, 48, "%.10g", (double)v); o += b; }
  } else if constexpr (sizeof(T) > 8) {
    bool neg = v < 0; unsigned __int128 u = neg ? -(unsigned __int128)v : (unsigned __int128)v; string s;
    do { s += char('0' + (int)(u % 10)); u /= 10; } while (u);
    if (neg) s += '-';
    std::reverse(s.begin(), s.end()); o += "{\"n\":\"" + s + "\"}";
  } else {
    string s = std::is_signed_v<T> ? std::to_string((long long)v) : std::to_string((unsigned long long)v);
    if (s.size() > 15) o += "{\"n\":\"" + s + "\"}"; else o += s;
  }
}

template <class T> void putObj(string& o, const void* p, int d) { put(o, *(const T*)p, d); }

template <class T> bool readable(const T* p) {
  auto a = (uintptr_t)p; auto& L = live(); auto it = L.upper_bound(a);
  if (it == L.begin()) return false;
  --it; return a >= it->first && a + sizeof(T) <= it->first + it->second.size;
}

template <class T> void putPtr(string& o, const T* p) {
  if (!p) { o += "null"; return; }
  if constexpr (std::is_void_v<T> || std::is_function_v<T>) o += "{\"p\":0}";
  else {
    auto a = (uintptr_t)p; auto& L = live(); auto it = L.upper_bound(a);
    if (it == L.begin() || (--it, a + sizeof(T) > it->first + it->second.size) || a < it->first) { o += "{\"p\":0}"; return; }
    if constexpr (HasVisit<Bare<T>>::value) {
      // one id per object: block id plus index inside the block
      if (!it->second.id) { it->second.id = nextObj; nextObj += (int)std::min<size_t>(1 + it->second.size / sizeof(T), 4096); }
      int id = it->second.id + (int)std::min<size_t>((a - it->first) / sizeof(T), 4095);
      o += "{\"p\":" + std::to_string(id) + "}";
      if (queued().size() < (size_t)MAX_OBJ && queued().insert(id).second) queue_().push_back({p, &putObj<Bare<T>>, id});
    } else {
      // pointer into plain memory: show what it points at
      size_t n = (it->first + it->second.size - a) / sizeof(T);
      if (n == 1) { o += "{\"t\":\"ref\",\"a\":["; put(o, *p, 1); o += "]}"; return; }
      o += "{\"t\":\"arr\",\"n\":" + std::to_string(n) + ",\"a\":[";
      for (size_t i = 0; i < n && i < (size_t)MAX_SEQ; i++) { if (i) o += ','; put(o, p[i], 2); }
      o += "]}";
    }
  }
}

template <class It> void putSeq(string& o, const char* t, It b, It e, size_t n, int d) {
  size_t cap = d == 0 ? MAX_SEQ : MAX_COL, i = 0;
  using V = Bare<decltype(*b)>;
  if constexpr (!std::is_arithmetic_v<V>) if (d == 0) cap = 40;
  if (d >= 2) cap = 16;
  o += "{\"t\":\""; o += t; o += "\",\"n\":" + std::to_string(n) + ",\"a\":[";
  for (; b != e && i < cap; ++b, ++i) { if (i) o += ','; put(o, *b, d + 1); }
  o += "]}";
}

struct Fields {
  string& o; int d; bool first = true;
  template <class T> void operator()(const char* n, T& v) {
    if constexpr (known<T>()) { if (!first) o += ','; first = false; o += "[\""; o += n; o += "\","; put(o, v, d + 1); o += ']'; }
  }
};
template <class T, size_t... I> void putTup(string& o, const T& v, int d, std::index_sequence<I...>) {
  bool f = true; ((o += f ? "" : ",", f = false, put(o, std::get<I>(v), d + 1)), ...);
}

template <class T> void put(string& o, const T& v, int d) {
  using B = Bare<T>;
  if (d > MAX_DEPTH) { o += "{\"t\":\"more\"}"; return; }
  if constexpr (std::is_array_v<B>) {
    using E = std::remove_extent_t<B>;
    constexpr size_t N = std::extent_v<B>;
    if constexpr (std::is_same_v<std::remove_cv_t<E>, char>) jstr(o, v, strnlen(v, std::min<size_t>(N, MAX_STR)));
    else {
      size_t cap = std::is_array_v<E> ? MAX_ROW : d ? MAX_COL : MAX_SEQ;
      o += "{\"t\":\"arr\",\"n\":" + std::to_string(N) + ",\"a\":[";
      for (size_t i = 0; i < N && i < cap; i++) { if (i) o += ','; put(o, v[i], d + 1); }
      o += "]}";
    }
  }
  else if constexpr (std::is_arithmetic_v<B> || std::is_same_v<B, __int128> || std::is_same_v<B, unsigned __int128>) putNum<B>(o, v);
  else if constexpr (std::is_enum_v<B>) o += std::to_string((long long)v);
  else if constexpr (IsStr<B>) jstr(o, v.data(), std::min<size_t>(v.size(), MAX_STR));
  else if constexpr (std::is_same_v<B, const char*>) { if (v) jstr(o, v, strnlen(v, MAX_STR)); else o += "null"; }
  else if constexpr (std::is_pointer_v<B>) putPtr(o, v);
  else if constexpr (IsSmart<B>::value) putPtr(o, v.get());
  else if constexpr (IsOpt<B>::value) { if (v) put(o, *v, d); else o += "null"; }
  else if constexpr (IsBits<B>::value) { string s; for (size_t i = std::min<size_t>(v.size(), 64); i-- > 0;) s += v[i] ? '1' : '0'; o += "{\"b\":\"" + s + "\"}"; }
  else if constexpr (IsPair<B>::value) { o += "{\"t\":\"pair\",\"a\":["; put(o, v.first, d + 1); o += ','; put(o, v.second, d + 1); o += "]}"; }
  else if constexpr (IsTuple<B>::value) { o += "{\"t\":\"pair\",\"a\":["; putTup(o, v, d, std::make_index_sequence<std::tuple_size_v<B>>()); o += "]}"; }
  else if constexpr (IsAdapter<B>::value) { auto& c = Open<B>::get(v); putSeq(o, IsAdapter<B>::n, c.begin(), c.end(), c.size(), d); }
  else if constexpr (HasVisit<B>::value) {
    o += "{\"t\":\"obj\",\"f\":["; Fields f{o, d}; v.template __vz_visit<const B, Fields>(v, f); o += "]}";
  }
  else if constexpr (IsMap<B>::value) {
    o += "{\"t\":\"map\",\"n\":" + std::to_string(v.size()) + ",\"m\":["; int i = 0;
    for (auto& kv : v) { if (i >= 40) break; if (i++) o += ','; o += '['; put(o, kv.first, d + 1); o += ','; put(o, kv.second, d + 1); o += ']'; }
    o += "]}";
  }
  else if constexpr (IsRange<B>::value)
    putSeq(o, IsSet<B>::value ? "set" : IsDeque<B>::value ? "deque" : IsList<B>::value ? "list" : "vec", v.begin(), v.end(), v.size(), d);
  else o += "{\"t\":\"more\"}";
}

// ---------- frames and variables ----------
struct Var;
struct Frame;
inline Frame* top = nullptr;
inline Var* globals = nullptr;
inline int nextVar = 1, nextFrame = 1, depth = 0;
inline string& news() { static auto* s = new string(); return *s; }
inline string& gone() { static auto* s = new string(); return *s; }

struct Frame {
  const char* name; int id, line, callLine; bool lam, shown = false; Frame* up; Var* vars = nullptr; string ret;
  Frame(const char* n, int l, bool lambda) : name(n), id(nextFrame++), line(l), callLine(lastLine), lam(lambda), up(top) {
    top = this; depth++;
    if (!focus.empty() && focus == n) focusDepth++;
  }
  void enter();
  ~Frame();
};

struct Var {
  const char* name; int id; const void* p; void (*f)(string&, const void*); string last; bool told = false; Var* next; Var** head; bool reg = false; int idx;
  Var() : name(""), id(0), p(nullptr), f(nullptr), next(nullptr), head(nullptr), idx(0) {}
  template <class T> Var(const char* n, T& v) : Var() { bind(n, v); }
  template <class T> void bind(const char* n, T& v) {
    if constexpr (known<T>()) {
      if (!alive || head) return;
      name = n; id = nextVar++; p = (const void*)std::addressof(v);
      f = [](string& o, const void* q) { put(o, *(const T*)q, 0); };
      head = top ? &top->vars : &globals; next = *head; *head = this;
      if (on && (HasVisit<Bare<T>>::value || std::is_array_v<Bare<T>>)) { Busy b; reg = live().emplace((uintptr_t)p, Blk{sizeof(T), 0}).second; }
    }
  }
  ~Var() {
    if (!head) return;
    if (alive) {
      Busy b;
      if (reg) live().erase((uintptr_t)p);
      if (told) gone() += (gone().empty() ? "" : ",") + std::to_string(id);
    }
    Var** q = head; while (*q && *q != this) q = &(*q)->next;
    if (*q) *q = next;
  }
};
// give uninitialised plain locals a fixed value so a dry run never shows random memory
template <class T> void zero(T& v) { if constexpr (std::is_arithmetic_v<std::remove_all_extents_t<T>> || std::is_pointer_v<std::remove_all_extents_t<T>>) std::memset((void*)&v, 0, sizeof(T)); }

inline bool active() { return on && !busy && (focus.empty() || focusDepth > 0); }

inline long long outPos() {
  std::cout.flush(); std::fflush(stdout);
#ifdef _WIN32
  return _telli64(1);
#else
  return (long long)lseek(1, 0, SEEK_CUR);
#endif
}

inline void collect(string& s, Var* v, int frame) {
  // vars are linked newest first; write oldest first
  std::vector<Var*> a; for (; v; v = v->next) a.push_back(v);
  for (auto it = a.rbegin(); it != a.rend(); ++it) {
    Var* x = *it; string cur; x->f(cur, x->p);
    if (!x->told) { x->told = true; news() += (news().empty() ? "" : ",") + ("[" + std::to_string(x->id) + ",\"" + x->name + "\"," + std::to_string(frame) + "]"); }
    else if (cur == x->last) continue;
    s += (s.empty() ? "" : ",") + ("\"" + std::to_string(x->id) + "\":" + cur);
    x->last.swap(cur);
  }
}

inline void emit(const char* kind, int line, const string& extra) {
  if (!active()) return;
  Busy b;
  if (events++ >= maxEvents) { std::fputs("{\"k\":\"cap\"}\n", out); std::fflush(out); on = false; return; }
  queue_().clear(); queued().clear();
  string s, h;
  collect(s, globals, 0);
  Frame* f = top;
  while (f) { collect(s, f->vars, f->id); if (!f->lam) break; f = f->up; }
  for (size_t i = 0; i < queue_().size(); i++) {
    Pend q = queue_()[i]; string cur; q.f(cur, q.p, 0);
    auto& l = objLast()[q.id];
    if (l != cur) { h += (h.empty() ? "" : ",") + ("\"" + std::to_string(q.id) + "\":" + cur); l = cur; }
  }
  string o = string("{\"k\":\"") + kind + "\",\"l\":" + std::to_string(line) + ",\"d\":" + std::to_string(depth) + ",\"o\":" + std::to_string(outPos()) + ",\"fr\":" + std::to_string(top ? top->id : 0);
  if (!extra.empty()) o += "," + extra;
  if (!news().empty()) { o += ",\"n\":[" + news() + "]"; news().clear(); }
  if (!gone().empty()) { o += ",\"x\":[" + gone() + "]"; gone().clear(); }
  if (!s.empty()) o += ",\"s\":{" + s + "}";
  if (!h.empty()) o += ",\"h\":{" + h + "}";
  o += "}\n";
  std::fwrite(o.data(), 1, o.size(), out);
  if (events % 25 == 0) std::fflush(out);
}

inline void Frame::enter() {
  if (!active()) return;
  shown = true;
  string e; { Busy b; e = "\"fn\":\"" + string(name) + "\",\"cl\":" + std::to_string(callLine); if (lam) e += ",\"lam\":1"; }
  emit("call", line, e);
}
inline Frame::~Frame() {
  if (alive) {
    if (shown && active()) { string e; { Busy b; e = "\"fn\":\"" + string(name) + "\""; if (!ret.empty()) e += ",\"r\":" + ret; } emit("exit", lastLine, e); }
    if (!focus.empty() && focus == name) focusDepth--;
  }
  { Busy b; string().swap(ret); }
  lastLine = callLine; depth--; top = up;
}

inline void vstep(int l) { lastLine = l; emit("step", l, ""); }
inline void vat(int l) { lastLine = l; }
inline bool vcond(int l, bool r) { lastLine = l; emit("cond", l, r ? "\"r\":true" : "\"r\":false"); return r; }
template <class T> T&& vret(int l, T&& v) {
  lastLine = l;
  if (active()) {
    string e;
    { Busy b; if constexpr (known<T>()) { queue_().clear(); queued().clear(); string s; put(s, v, 0); if (top) top->ret = s; e = "\"r\":" + s; } }
    emit("ret", l, e);
  }
  return std::forward<T>(v);
}
inline void vretx(int l) { lastLine = l; emit("ret", l, ""); }

// keeps loop variables visible in the loop header
struct Loop {
  Var v[4]; int k = 0; long long at = -1; bool named = false;
  template <class T> bool reg(const char* n, T& x) { for (int i = 0; i < k; i++) if (v[i].name && !std::strcmp(v[i].name, n)) return true; if (k < 4) { v[k].bind(n, x); v[k].name = n; k++; } return true; }
  void tick(const char* n) { at++; if (!named) { named = true; if (k < 4) v[k++].bind(n, at); } }
};

inline void bye() {
  if (!alive) return;
  alive = false; on = false;
  if (out) { std::fflush(out); std::fclose(out); out = nullptr; }
}
inline void crash(int s) {
  if (out) { std::fprintf(out, "{\"k\":\"crash\",\"l\":%d,\"sig\":%d}\n", lastLine, s); std::fflush(out); }
  std::cout.flush(); std::fflush(stdout); std::_Exit(128 + s);
}
struct Init {
  Init() {
#ifdef _WIN32
    _setmode(1, _O_BINARY);
#endif
    const char* t = std::getenv("VZ_TRACE");
    if (!t) return;
    Busy b;
    out = std::fopen(t, "wb");
    if (!out) return;
    if (const char* m = std::getenv("VZ_MAX")) maxEvents = std::atoi(m);
    if (const char* f = std::getenv("VZ_FOCUS")) focus = f;
    live(); news(); gone(); queue_(); queued(); objLast();
    std::signal(SIGSEGV, crash); std::signal(SIGABRT, crash); std::signal(SIGFPE, crash);
    std::atexit(bye); alive = on = true;
  }
};
inline Init init;
}  // namespace __vz
