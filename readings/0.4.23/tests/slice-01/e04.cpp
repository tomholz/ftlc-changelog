#include <cstdio>
template <class T> struct Outer {
  struct Inner { static const int value = sizeof(T) + 1; };
};
using O = Outer<int>;
using C = Outer<char>;
int main() {
  int x(O::Inner::value);
  const long y(C::Inner::value);
  std::printf("%d %ld\n", x, y);
}
