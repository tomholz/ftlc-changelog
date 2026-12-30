#include <cstdio>
struct P { int a, b; };
template <P p> int f(int k) {
  struct L {
    struct M { int get(int k) { return p.a * 10 + p.b + k; } };
    int call(int k) { return [](auto j) { return p.a + j; }(k); }
  };
  return typename L::M{}.get(k) + L{}.call(k);
}
int main() { std::printf("%d %d\n", f<P{1, 2}>(100), f<P{3, 4}>(200)); }
