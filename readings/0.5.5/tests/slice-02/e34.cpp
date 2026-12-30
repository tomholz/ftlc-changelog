#include <cstdio>
struct A { int v; constexpr A(int x) : v(x) {} constexpr ~A() { if (!__builtin_is_constant_evaluated()) puts("bye"); } };
constexpr A arr[2] = {A(1), A(2)};
static_assert(arr[1].v == 2);
int main() { printf("%d\n", arr[0].v); }
