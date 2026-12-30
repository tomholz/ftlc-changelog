#include <cstdio>
struct [[acme::aligned(64)]] A { int a; };
struct B { char c; [[acme::no_unique_address]] int i; };
static int n;
[[acme::const]] int next();
int next() { return ++n; }
int main() {
  int a = next(), b = next();
  std::printf("%d %d %d\n", (int)alignof(A), a, b);
}
