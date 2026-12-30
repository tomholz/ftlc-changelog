#include <array>
#include <cstdio>
#include <utility>
template <class T> struct Never { static_assert(sizeof(T) == 0, "instantiated"); using type = void; };
template <class T> struct Box { int v; };
template <class T> typename Never<T>::type swap(Box<T>& a, Box<T>& b);
int main() {
  std::array<Box<int>, 1> a{{{1}}}, b{{{2}}};
  using std::swap;
  swap(a, b);
  std::printf("%d %d\n", a[0].v, b[0].v);
}
