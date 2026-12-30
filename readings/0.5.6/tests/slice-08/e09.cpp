#include <type_traits>
#include <cstdio>
template <class F> constexpr int call(F f) { return f() ? 1 : 2; }
int main() { constexpr int a = call(std::is_constant_evaluated); std::printf("%d %d\n", a, (int)noexcept(std::is_constant_evaluated())); }
