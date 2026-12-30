#include <cstdio>
struct D { int* n; constexpr D(int* p) : n(p) { ++*n; } constexpr ~D() { --*n; } };
template <class T> struct Box {
  static constexpr int get(T x) { int c = 0; { D d(&c); if (x > 3) return 100 + c; } D e(&c); for (;;) { D f(&c); if (x) return c; } }
  static auto make(T x) { int c = 0; D d(&c); if (x > 3) throw c; return c; }
};
int main() {
  int live = 0;
  {
    D a(&live), b(&live);
    try {
      D t(&live);
      constexpr int k = Box<int>::get(5);
      static_assert(Box<long>::get(1) == 2);
      std::printf("%d %d\n", k, live);
      std::printf("%d %d\n", Box<int>::make(1), live);
      Box<int>::make(9);
    } catch (int e) { std::printf("%d %d\n", e, live); }
  }
  std::printf("%d\n", live);
}
