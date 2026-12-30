#include <compare>
#include <cstdio>
struct O { int r; operator std::weak_ordering() const { return r <=> 0; } operator int() const { return -r; } };
struct M { int v; O operator<=>(const M& o) const { return {v - o.v}; } bool operator==(const M&) const = default; };
struct S { M m; std::weak_ordering operator<=>(const S&) const = default; };
int main() { S a{{1}}, b{{2}}; printf("%d %d\n", a < b, a > b); }
