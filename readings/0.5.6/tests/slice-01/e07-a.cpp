#include <cstdio>
int twice(int x) { return 2 * x; }
using F = int (&(int))(int);
int (&pick(int))(int) { return twice; }
int main() { F* f = pick; std::printf("%d\n", f(0)(21)); }
