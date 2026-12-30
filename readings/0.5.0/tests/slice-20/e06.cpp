#include <cstdio>
#include <compare>
struct Ord { int v; std::strong_ordering operator<=>(int o) const { return v <=> o; } };
struct A { int x; Ord operator<=>(const A& o) const { return {x - o.x}; } };
int main() { A a{1}, b{2}; std::printf("%d\n", a < b); }
