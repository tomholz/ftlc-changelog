#include <cstdio>
struct S { int n; char a[]; };
static constexpr S s = {3, {'a', 'b', 'c'}};
constexpr int k = s.a[1];
int main() { std::printf("%d\n", k); }
