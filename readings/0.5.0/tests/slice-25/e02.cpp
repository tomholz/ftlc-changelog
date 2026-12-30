#include <cstdio>
#include <compare>
struct R { int v; std::strong_ordering operator<=>(int o) const { return v <=> o; } };
struct S { int v; R operator<=>(const S& o) const { return R{v - o.v}; } };
template <class T> concept Less = requires(T a, T b) { a < b; };
int main() { std::printf("%d\n", int(Less<S>)); }
