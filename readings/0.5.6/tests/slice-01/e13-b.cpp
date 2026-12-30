#include <cstdio>
struct A { static constexpr int n = 3; static int f() { return 4; } };
int g(A& a) { static_assert(a.n == 3); int arr[a.n]; return sizeof(arr) / sizeof(int) + a.f(); }
int main() { A a; std::printf("%d\n", g(a)); }
