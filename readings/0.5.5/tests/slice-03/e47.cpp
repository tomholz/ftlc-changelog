#include <cstdio>
#include <optional>
#include <utility>
struct S;
using O = std::optional<S>;
typedef std::pair<S, int> P;
struct S { int a[3]; };
int main() { O o = S{{1, 2, 3}}; P p{{{4, 5, 6}}, 7}; std::printf("%d %d\n", o->a[1], p.first.a[2]); }
