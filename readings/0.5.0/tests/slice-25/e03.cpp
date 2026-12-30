#include <cstdio>
struct R { int v; R operator<=>(int) const { return *this; } };
template <class T> concept Less = requires(T a) { a < 1; };
int main() { std::printf("%d\n", int(Less<R>)); }
