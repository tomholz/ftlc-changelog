extern int put(int);
static __attribute__((noinline)) int unused(int x) { return x; }
static int emit(int kind, int v) {
  if (kind == 2) return put(v);
  int s = v;
  s += put(v + 1) * put(kind); s ^= put(v + 2) * put(s); s += put(v + 3) * put(kind ^ s); s ^= put(v + 4) * put(s + kind);
  s += put(v + 5) * put(kind); s ^= put(v + 6) * put(s); s += put(v + 7) * put(kind ^ s); s ^= put(v + 8) * put(s + kind);
  s += put(v + 9) * put(kind); s ^= put(v + 10) * put(s); s += put(v + 11) * put(kind ^ s); s ^= put(v + 12) * put(s + kind);
  return s;
}
int a(int x) { if (__builtin_expect(x == 77, 0)) return emit(2, x); return emit(x, 3); }
int b(int x) { if (__builtin_expect(x == 78, 0)) return emit(2, x); return emit(x, 4); }
int c(int x) { if (__builtin_expect(x == 79, 0)) return emit(2, x); return emit(x, 5); }
