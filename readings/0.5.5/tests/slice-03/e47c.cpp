#include <cstdio>
#include <array>
#include <expected>
#include <tuple>
#include <variant>
struct S;
using A = std::array<S, 3>;
using V = std::variant<S, int>;
typedef std::tuple<S, int> T;
typedef std::expected<S, int> E;
struct S { int a[3]; };
int main() { A a{}; a[2].a[1] = 4; V v = S{{1, 2, 3}}; T t{S{{4, 5, 6}}, 7}; E e = S{{7, 8, 9}}; std::printf("%d %d %d %d %d\n", (int)sizeof a, a[2].a[1], std::get<0>(v).a[0], std::get<0>(t).a[1], e->a[2]); }
