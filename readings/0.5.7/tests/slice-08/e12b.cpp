#include <algorithm>
#include <cstdio>
struct X {};
template <class T> constexpr bool cl = requires(T t) { std::ranges::clamp(t, t, t); };
int main() { std::printf("%d %d\n", cl<int>, cl<X>); }
