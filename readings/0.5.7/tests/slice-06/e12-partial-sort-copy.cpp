#include <algorithm>
#include <cstdio>
struct V {
  int v = 0;
  V() = default;
  V& operator=(int x) { v = x; return *this; }
};
struct Lt {
  static int g(int x) { return x; }
  static int g(const V& x) { return x.v; }
  template <class A, class B> bool operator()(const A& a, const B& b) const { return g(a) < g(b); }
};
int main() {
  int a[] = {5, 1, 4, 2, 3};
  V o[3];
  std::partial_sort_copy(a, a + 5, o, o + 3, Lt());
  std::printf("%d %d %d\n", o[0].v, o[1].v, o[2].v);
}
