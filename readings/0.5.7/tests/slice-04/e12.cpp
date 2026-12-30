// A type trait in a default member initializer of a class that is a friend of the class asked about.
#include <cstdio>
#include <type_traits>
class Q { Q(int) {} friend struct A; public: Q() {} };
struct A { bool b = std::is_constructible_v<Q, int>; bool c = std::is_convertible_v<int, Q>; int n = 1; };
int main() { A a{}; std::printf("%d %d %d\n", a.b, a.c, a.n); }
