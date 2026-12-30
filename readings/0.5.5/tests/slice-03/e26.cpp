#include <cstdio>
struct V { int n; };
template <V... vs> constexpr int sum() { return (0 + ... + vs.n); }
template <int... Is> int f() { return sum<V{Is}...>(); }
template <int... Is> int g() { return sum<V{Is * 2}..., V{100}>(); }
int main() { std::printf("%d %d\n", f<1, 2, 3>(), g<1, 2, 3>()); }
