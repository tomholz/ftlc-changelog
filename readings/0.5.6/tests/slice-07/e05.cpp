// A vector of an enumeration built from a range of int: no implicit conversion exists.
#include <cstdio>
#include <vector>
enum class E { a, b };
int main() {
  int x[2] = {0, 1};
  std::vector<E> v(x, x + 2);
  std::printf("%d\n", (int)v[1]);
}
