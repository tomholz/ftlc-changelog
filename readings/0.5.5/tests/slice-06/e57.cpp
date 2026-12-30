// std class templates named with an incomplete class in an alias at namespace scope; the class is completed later.
#include <array>
#include <atomic>
#include <cstdio>
#include <tuple>
#include <variant>
struct X;
using A = std::array<X, 2>;
using T = std::tuple<X, char>;
using V = std::variant<int, X>;
typedef std::atomic<X> At;
struct X { int a = 4; int b = 5; };
int main() { A a{}; T t{}; V v{X{}}; At at{X{}}; std::printf("%d %d %d %d %d\n", a[1].b, std::get<0>(t).a, (int)v.index(), at.load().b, (int)sizeof(T)); }
