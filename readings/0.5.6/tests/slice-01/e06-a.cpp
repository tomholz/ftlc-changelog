#include <cstdio>
template <int N> struct S { static constexpr int v = N; };
constexpr int a[] = {10, 20};
int main() { std::printf("%d\n", S<a[2 > 1]>::v); }
