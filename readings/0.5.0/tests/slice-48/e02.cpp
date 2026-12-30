#include <cstdio>
#include <map>
#include <unordered_map>
struct P { int a; double b; }; struct Q { P p; int c[3]; };
template <class M> int t() {
  int bad = 0; M m;
  for (int r = 0; r < 3; r++) {
    for (int i = 0; i < 50; i++) { auto& v = m[i]; auto* c = (const unsigned char*)&v; if constexpr (sizeof(v) == 4) for (unsigned k = 0; k < 4; k++) bad += c[k] != 0; else bad += v.p.a != 0 || v.p.b != 0 || v.c[2] != 0; __builtin_memset((void*)&v, 0x5a, sizeof v); }
    m.clear();
  }
  return bad;
}
int main() { printf("%d %d %d %d\n", t<std::map<int, int>>(), t<std::map<int, Q>>(), t<std::unordered_map<int, int>>(), t<std::unordered_map<int, Q>>()); }
