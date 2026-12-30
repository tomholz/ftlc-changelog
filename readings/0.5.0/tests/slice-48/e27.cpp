#include <cstdio>
#include <vector>
int other;
struct T { int v; T(int x) : v(x) {} T(T& o) : v(o.v) { other++; } T(const T& o) : v(o.v) {} T& operator=(const T& o) { v = o.v; return *this; } ~T() {} };
int main() {
  std::vector<T> v; v.reserve(4); const T x(5);
  v.insert(v.begin(), x); v.insert(v.end(), x); v.insert(v.begin(), 2, x);
  int a = other; other = 0;
  v.insert(v.begin(), x); int b = other; other = 0;
  v.insert(v.begin(), 20, x);
  printf("copies made through T(T&): %d %d %d\n", a, b, other);
}
