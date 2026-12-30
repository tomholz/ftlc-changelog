#include <cstdio>
#include <type_traits>
struct A { static constexpr int n = 3; static int m; static int f() { return 4; } };
int A::m = 1;
A g;
template <const int* P> int at() { return *P; }
int main() {
    A a;
    std::printf("%d %d %d\n", std::is_same_v<decltype(a.m), int>, std::is_same_v<decltype(a.n), const int>, at<&g.m>());
}
