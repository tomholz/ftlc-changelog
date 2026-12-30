#include <cstdio>
struct X { char c[4]; };
template <class T, int N> struct M { static constexpr int k = 0; };
template <class T> struct M<T, sizeof(X)> { static constexpr int k = 1; };
struct C {
  struct X { char c[8]; };
  static int four() { return M<int, 4>::k; }
  static int eight() { return M<int, 8>::k; }
};
int main() { std::printf("%d %d\n", C::four(), C::eight()); }
