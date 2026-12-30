#include <cstdio>
#include <type_traits>
template <bool B, typename std::enable_if_t<B, int>> int f() { return 1; }
template <class T, typename std::enable_if_t<(sizeof(T) > 1), T>> struct Z { static constexpr int n = 2; };
int main() { std::printf("%d %d\n", f<true, 0>(), Z<int, 3>::n); }
